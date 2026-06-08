/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "ChatLink.h"
#include "SpellMgr.h"
#include "ObjectMgr.h"
#include "SpellInfo.h"
#include "DBCStores.h"
#include "AchievementMgr.h"
#include "World.h"
#include "Guild.h"

#include <ace/OS_NS_string.h>

#include <cstddef>
#include <cstring>
#include <ctime>
#include <sstream>

// Supported shift-links (client generated and server side)
// |color|Hachievement:achievement_id:player_guid:0:0:0:0:0:0:0:0|h[name]|h|r
//                                                                        - client, item icon shift click, not used in server currently
// |color|Harea:area_id|h[name]|h|r
// |color|Hcreature:creature_guid|h[name]|h|r
// |color|Hcreature_entry:creature_id|h[name]|h|r
// |color|Henchant:recipe_spell_id|h[prof_name: recipe_name]|h|r          - client, at shift click in recipes list dialog
// |color|Hgameevent:id|h[name]|h|r
// |color|Hgameobject:go_guid|h[name]|h|r
// |color|Hgameobject_entry:go_id|h[name]|h|r
// |color|Hglyph:glyph_slot_id:glyph_prop_id|h[%s]|h|r                    - client, at shift click in glyphs dialog, GlyphSlot.dbc, GlyphProperties.dbc
// |color|Hitem:item_id:perm_ench_id:gem1:gem2:gem3:0:0:0:0:reporter_level|h[name]|h|r
//                                                                        - client, item icon shift click
// |color|Hitemset:itemset_id|h[name]|h|r
// |color|Hplayer:name|h[name]|h|r                                        - client, in some messages, at click copy only name instead link
// |color|Hquest:quest_id:quest_level|h[name]|h|r                         - client, quest list name shift-click
// |color|Hskill:skill_id|h[name]|h|r
// |color|Hspell:spell_id|h[name]|h|r                                     - client, spellbook spell icon shift-click
// |color|Htalent:talent_id, rank|h[name]|h|r                              - client, talent icon shift-click
// |color|Htaxinode:id|h[name]|h|r
// |color|Htele:id|h[name]|h|r
// |color|Htitle:id|h[name]|h|r
// |color|Htrade:spell_id:cur_value:max_value:unk3int:unk3str|h[name]|h|r - client, spellbook profession icon shift-click

namespace {

template<size_t N>
size_t tokenizeChatMessage(char *message, ptrdiff_t (&offsets)[N])
{
    std::memset(offsets, -1, sizeof(offsets));

    ptrdiff_t *offsetPtr = offsets;
    char const delimiter = '|';

    for (size_t i = 0; message[i] != '\0'; ++i)
    {
        if (message[i] != delimiter || message[i + 1] == '\0')
            continue;

        if (message[i + 1] != delimiter)
        {
            *(offsetPtr++) = i + 1;
            message[i] = '\0';
        }

        ++i;
    }

    return static_cast<size_t>(offsetPtr - offsets);
}

template<size_t N>
size_t tokenizeChatLink(char *message, char * (&tokens)[N])
{
    std::memset(tokens, 0, sizeof(tokens));

    char const delimiter[] = ":";
    char *savePtr = NULL;
    size_t tokenCount = 0;

    tokens[tokenCount] = ACE_OS::strtok_r(message, delimiter, &savePtr);
    while (tokens[tokenCount] && ++tokenCount < N)
        tokens[tokenCount] = ACE_OS::strtok_r(NULL, delimiter, &savePtr);

    return tokenCount;
}

uint32 readUInt32(char const *from, int base = 10)
{
    char *invalid;
    ACE_INT64 value = ACE_OS::strtoll(from, &invalid, base);

    if (*invalid != '\0'
            || value < std::numeric_limits<uint32>::min()
            || value > std::numeric_limits<uint32>::max())
    {
        std::ostringstream ss;
        ss << from << " can not be converted to uint32 with base " << base;
        throw Trinity::ChatMessage::LexicalCastError(ss.str());
    }

    return static_cast<uint32>(value);
}

uint64 readUInt64(char const *from, int base = 10)
{
    char *invalid;
    ACE_UINT64 value = ACE_OS::strtoull(from, &invalid, base);

    // It is highly unlikely that max(uint64) is a valid input
    if (*invalid != '\0' || value == ACE_UINT64_MAX)
    {
        std::ostringstream ss;
        ss << from << " can not be converted to uint64 with base " << base;
        throw Trinity::ChatMessage::LexicalCastError(ss.str());
    }

    return static_cast<uint64>(value);
}

int32 readInt32(char const *from, int base = 10)
{
    char *invalid;
    ACE_INT64 value = ACE_OS::strtoll(from, &invalid, base);

    if (*invalid != '\0'
            || value < std::numeric_limits<int32>::min()
            || value > std::numeric_limits<int32>::max())
    {
        std::ostringstream ss;
        ss << from << " can not be converted to int32 with base " << base;
        throw Trinity::ChatMessage::LexicalCastError(ss.str());
    }

    return static_cast<int32>(value);
}

} // namespace

namespace Trinity {

namespace Detail {

ChatMessage::Error::Code ItemLink::validate(Player const &player, ChatLink const &link)
{
    if (link.tokenCount != TokenCount)
        return ChatMessage::Error::WrongLinkTokenCount;

    uint32 itemId = readUInt32(link.tokens[1]);
    ItemTemplate const *item = sObjectMgr->GetItemTemplate(itemId);
    if (!item)
        return ChatMessage::Error::WrongLinkId;

    if (link.color != ItemQualityColors[item->Quality])
        return ChatMessage::Error::WrongColor;

    for (size_t i = 2; i < 7; ++i)
    {
        uint32 enchantId = readUInt32(link.tokens[i]);
        if (enchantId && !sSpellItemEnchantmentStore.LookupEntry(enchantId))
            return ChatMessage::Error::WrongItemEnchant;
    }

    if (int32 randomEnchantId = readInt32(link.tokens[7]))
    {
        if (randomEnchantId > 0)
        {
            if (!sItemRandomPropertiesStore.LookupEntry(randomEnchantId))
                return ChatMessage::Error::WrongItemProperty;
        }
        else if (!sItemRandomSuffixStore.LookupEntry(-randomEnchantId))
        {
            return ChatMessage::Error::WrongItemSuffix;
        }
    }

    if (readUInt32(link.tokens[9]) != player.getLevel())
        return ChatMessage::Error::WrongItemLinkerLevel;

    uint32 reforgeId = readUInt32(link.tokens[10]);
    if (reforgeId && !sItemReforgeStore.LookupEntry(reforgeId))
        return ChatMessage::Error::WrongItemReforge;

    return ChatMessage::Error::None;
}

ChatMessage::Error::Code QuestLink::validate(Player const &, Trinity::ChatLink const &link)
{
    if (link.tokenCount != TokenCount)
        return ChatMessage::Error::WrongLinkTokenCount;

    if (!sObjectMgr->GetQuestTemplate(readUInt32(link.tokens[1])))
        return ChatMessage::Error::WrongLinkId;

    // Racial quest's level can be -1 (i.e. Encrypted Tablet).
    int32 questLevel = readInt32(link.tokens[2]);
    if ((questLevel < 0 && questLevel != -1) || questLevel >= STRONG_MAX_LEVEL)
        return ChatMessage::Error::WrongQuestLevel;

    return ChatMessage::Error::None;
}

ChatMessage::Error::Code TradeLink::validate(Player const &player, ChatLink const &link)
{
    if (link.tokenCount != TokenCount)
        return ChatMessage::Error::WrongLinkTokenCount;

    if (link.color != CHAT_LINK_COLOR_TRADE)
        return ChatMessage::Error::WrongColor;

    if (!sSpellMgr->GetSpellInfo(readUInt32(link.tokens[1])))
        return ChatMessage::Error::WrongLinkId;

    // Current and maximum skill levels
    for (uint8 i = 2; i < 4; ++i)
        readUInt32(link.tokens[i]);

    if (readUInt64(link.tokens[4], 16) != player.GetGUID())
        return ChatMessage::Error::WrongPlayerGuid;

    return ChatMessage::Error::None;
}

ChatMessage::Error::Code TalentLink::validate(Player const &, ChatLink const &link)
{
    if (link.tokenCount != TokenCount)
        return ChatMessage::Error::WrongLinkTokenCount;

    if (link.color != CHAT_LINK_COLOR_TALENT)
        return ChatMessage::Error::WrongColor;

    uint32 talentId = readUInt32(link.tokens[1]);
    TalentEntry const* talentInfo = sTalentStore.LookupEntry(talentId);
    if (!talentInfo)
        return ChatMessage::Error::WrongLinkId;

    if (!sSpellMgr->GetSpellInfo(talentInfo->RankID[0]))
        return ChatMessage::Error::WrongTalentRankSpell;

    // Just make sure that rank is a valid integer
    readInt32(link.tokens[2]);

    return ChatMessage::Error::None;
}

ChatMessage::Error::Code SpellLink::validate(Player const &, ChatLink const &link)
{
    if (link.tokenCount != TokenCount)
        return ChatMessage::Error::WrongLinkTokenCount;

    if (link.color != CHAT_LINK_COLOR_SPELL)
        return ChatMessage::Error::WrongColor;

    if (!sSpellMgr->GetSpellInfo(readUInt32(link.tokens[1])))
        return ChatMessage::Error::WrongLinkId;

    return ChatMessage::Error::None;
}

ChatMessage::Error::Code EnchantLink::validate(Player const &, ChatLink const &link)
{
    if (link.tokenCount != TokenCount)
        return ChatMessage::Error::WrongLinkTokenCount;

    if (link.color != CHAT_LINK_COLOR_ENCHANT)
        return ChatMessage::Error::WrongColor;

    if (!sSpellMgr->GetSpellInfo(readUInt32(link.tokens[1])))
        return ChatMessage::Error::WrongLinkId;

    return ChatMessage::Error::None;
}

ChatMessage::Error::Code AchievementLink::validate(Player const &player, ChatLink const &link)
{
    if (link.tokenCount != TokenCount)
        return ChatMessage::Error::WrongLinkTokenCount;

    if (link.color != CHAT_LINK_COLOR_ACHIEVEMENT)
        return ChatMessage::Error::WrongColor;

    uint32 achievementId = readUInt32(link.tokens[1]);
    if (!sAchievementMgr->GetAchievement(achievementId))
        return ChatMessage::Error::WrongLinkId;

    ObjectGuid guid(readUInt64(link.tokens[2], 16));

    switch (guid.GetHigh())
    {
        case HighGuid::Player:
        {
            if (guid != player.GetGUID())
                return ChatMessage::Error::WrongPlayerGuid;
            if (player.HasAchieved(achievementId) != !!readUInt32(link.tokens[3]))
                return ChatMessage::Error::WrongAchievementState;
            break;
        }
        case HighGuid::Guild:
        {
            Guild const * const guild = player.GetGuild();
            if (!guild || guild->GetGUID() != guid)
                return ChatMessage::Error::WrongAchievementGuild;
            if (guild->HasAchieved(achievementId) != !!readUInt32(link.tokens[3]))
                return ChatMessage::Error::WrongAchievementState;
            break;
        }
        default:
            return ChatMessage::Error::WrongAchievementGuid;
    }

    // month
    if (readUInt32(link.tokens[4]) > 12)
        return ChatMessage::Error::WrongAchievementMonth;

    // day (todo: check february here)
    if (readUInt32(link.tokens[5]) > 31)
        return ChatMessage::Error::WrongAchievementDay;

    time_t sinceEpoch = std::time(NULL);
    tm localTime = *std::localtime(&sinceEpoch);

    int32 year = readInt32(link.tokens[6]);
    if ((year < 0 && year != -1) || year > (localTime.tm_year + 1900 - 2000))
        return ChatMessage::Error::WrongAchievementYear;

    for (size_t i = 7; i < link.tokenCount; ++i)
        readUInt32(link.tokens[i]);

    return ChatMessage::Error::None;
}

ChatMessage::Error::Code GlyphLink::validate(Player const &, ChatLink const &link)
{
    if (link.tokenCount != TokenCount)
        return ChatMessage::Error::WrongLinkTokenCount;

    if (link.color != CHAT_LINK_COLOR_GLYPH)
        return ChatMessage::Error::WrongColor;

    uint32 glyphId = readUInt32(link.tokens[1]);
    GlyphPropertiesEntry const *glyph = sGlyphPropertiesStore.LookupEntry(glyphId);
    if (!glyph)
        return ChatMessage::Error::WrongLinkId;

    if (!sSpellMgr->GetSpellInfo(glyph->SpellId))
        return ChatMessage::Error::WrongGlyphSpell;

    return ChatMessage::Error::None;
}

} // namespace Trinity::Detail

ChatMessage::ValidateFnType ChatMessage::getLinkValidator(char const linkType[])
{
    if (strcmp(linkType, "item") == 0)
        return Detail::ItemLink::validate;
    else if (strcmp(linkType, "quest") == 0)
        return Detail::QuestLink::validate;
    else if (strcmp(linkType, "trade") == 0)
        return Detail::TradeLink::validate;
    else if (strcmp(linkType, "talent") == 0)
        return Detail::TalentLink::validate;
    else if (strcmp(linkType, "spell") == 0)
        return Detail::SpellLink::validate;
    else if (strcmp(linkType, "enchant") == 0)
        return Detail::EnchantLink::validate;
    else if (strcmp(linkType, "achievement") == 0)
        return Detail::AchievementLink::validate;
    else if (strcmp(linkType, "glyph") == 0)
        return Detail::GlyphLink::validate;
    else
        return NULL;
}

char const * ChatMessage::Error::toString(ChatMessage::Error::Code errorCode)
{
    switch (errorCode)
    {
        case None:
            return "no error";
        case MessageTooLong:
            return "message is too long";
        case WrongLinkSequence:
            return "link sequences are not ordered properly";
        case WrongColor:
            return "different color expected for this link type";
        case WrongLinkTokenCount:
            return "different token count is expected for this link type";
        case WrongLinkType:
            return "unknown link type";
        case WrongLinkId:
            return "no data in DBC for this link entry";
        case WrongLinkText:
            return "malformed link text";
        case WrongPlayerGuid:
            return "player's guid in link differs from message sender's guid";
        case WrongItemEnchant:
            return "no data in DBC for given item enchant";
        case WrongItemProperty:
            return "no data in DBC for given item property";
        case WrongItemSuffix:
            return "no data in DBC for given item suffix";
        case WrongItemLinkerLevel:
            return "player's level in link differs from message sender's level";
        case WrongItemReforge:
            return "no data in DBC for given item reforge";
        case WrongQuestLevel:
            return "malformed quest level";
        case WrongTalentRankSpell:
            return "talent does not have a valid first rank spell";
        case WrongAchievementGuid:
            return "guid passed in link is neither player, nor guild";
        case WrongAchievementGuild:
            return "guild guid in link is different from sender's guild guid";
        case WrongAchievementState:
            return "achievement completion state is not synced with message sender";
        case WrongAchievementMonth:
            return "malformed achievement completion month";
        case WrongAchievementDay:
            return "malformed achievement completion day";
        case WrongAchievementYear:
            return "malformed achievement completion year";
        case WrongGlyphSpell:
            return "glyph does not have a valid spell";
    }

    return NULL;
}

ChatMessage::Error::Code ChatMessage::check(Player const &player, std::string const &message)
{
    if (message.length() > 255)
        return Error::MessageTooLong;

    if (sWorld->getIntConfig(CONFIG_CHAT_STRICT_LINK_CHECKING_SEVERITY) == 0)
        return Error::None;

    char buffer[256];
    std::strcpy(buffer, message.c_str());

    ptrdiff_t offsets[128];

    // Message is valid if it does not have any chat links at all
    if (tokenizeChatMessage(buffer, offsets) == 0)
        return Error::None;

    char const sequence[] = "cHhhr";
    char const *sequenceIterator = sequence;
    uint32 color = 0;

    for (size_t i = 0; offsets[i] != -1; ++i)
    {
        char *data = buffer + offsets[i];
        if (*data != *sequenceIterator++)
            return Error::WrongLinkSequence;

        switch (*data++)
        {
            case 'c':
            {
                color = readUInt32(data, 16);
                break;
            }
            case 'H':
            {
                char *tokens[12];

                size_t tokenCount = tokenizeChatLink(data, tokens);
                if (tokenCount == 12 || tokenCount < 2)
                    return Error::WrongLinkTokenCount;

                ValidateFnType linkValidator = getLinkValidator(tokens[0]);
                if (!linkValidator)
                    return Error::WrongLinkType;

                Error::Code checkResult = linkValidator(player, ChatLink(color, tokens, tokenCount));
                if (checkResult != Error::None)
                    return checkResult;
                break;
            }
            case 'h':
            {
                // if h is next element in sequence, this one must contain the linked text
                if (*sequenceIterator == 'h')
                {
                    size_t length = std::strlen(data);
                    if (length < 3 || data[0] != '[' || data[length - 1] != ']')
                        return Error::WrongLinkText;
                }
                else if (*data != '\0')
                {
                    return Error::WrongLinkSequence;
                }
                break;
            }
            case 'r':
            {
                // Sequence is correct, reset to check for a new one
                if (*sequenceIterator == '\0')
                {
                    color = 0;
                    sequenceIterator = sequence;
                }
                break;
            }
        }
    }

    // check if every opened sequence was also closed properly
    if (sequence != sequenceIterator)
        return Error::WrongLinkSequence;

    return Error::None;
}

} // namespace Trinity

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

#ifndef TRINITYCORE_CHATLINK_H
#define TRINITYCORE_CHATLINK_H

#include "Define.h"
#include <string>
#include <stdexcept>

class Player;

namespace Trinity {

struct ChatLink
{
    ChatLink(uint32 newColor, char const * const *newTokens, size_t newTokenCount)
        : color(newColor)
        , tokens(newTokens)
        , tokenCount(newTokenCount)
    { }

    uint32 color;
    char const * const *tokens;
    size_t tokenCount;
};

class ChatMessage
{
public:
    class LexicalCastError : public std::logic_error
    {
    public:
        explicit LexicalCastError(std::string const &message)
            : std::logic_error(message)
        { }
    };

    struct Error
    {
        enum Code
        {
            None,

            MessageTooLong,
            WrongLinkSequence,
            WrongColor,
            WrongLinkTokenCount,
            WrongLinkType,
            WrongLinkId,
            WrongLinkText,
            WrongPlayerGuid,

            WrongItemEnchant,
            WrongItemProperty,
            WrongItemSuffix,
            WrongItemLinkerLevel,
            WrongItemReforge,

            WrongQuestLevel,

            WrongTalentRankSpell,

            WrongAchievementGuid,
            WrongAchievementGuild,
            WrongAchievementState,
            WrongAchievementMonth,
            WrongAchievementDay,
            WrongAchievementYear,

            WrongGlyphSpell
        };

        static char const * toString(Code errorCode);
    };

    static Error::Code check(Player const &player, std::string const &message);

private:
    typedef Error::Code (*ValidateFnType)(Player const &, ChatLink const &);

    static ValidateFnType getLinkValidator(char const linkType[]);
};

namespace Detail {

struct ItemLink
{
    enum { TokenCount = 11 };

    // |color|Hitem:item_id:perm_ench_id:gem1:gem2:gem3:gem4:random_property:0:reporter_level:reforge_id|h[name]|h|r
    static ChatMessage::Error::Code validate(Player const &player, ChatLink const &link);
};

struct QuestLink
{
    enum { TokenCount = 3 };

    // |color|Hquest:quest_id:quest_level|h[name]|h|r
    static ChatMessage::Error::Code validate(Player const &player, ChatLink const &link);
};

struct TradeLink
{
    enum { TokenCount = 6 };

    // |color|Htrade:spell_id:cur_value:max_value:player_guid:base64_data|h[name]|h|r
    static ChatMessage::Error::Code validate(Player const &player, ChatLink const &link);
};

struct TalentLink
{
    enum { TokenCount = 3 };

    // |color|Htalent:talent_id:rank|h[name]|h|r
    static ChatMessage::Error::Code validate(Player const &player, ChatLink const &link);
};

struct SpellLink
{
    enum { TokenCount = 2 };

    // |color|Hspell:spell_id|h[name]|h|r
    static ChatMessage::Error::Code validate(Player const &player, ChatLink const &link);
};

struct EnchantLink
{
    enum { TokenCount = 2 };

    // |color|Henchant:recipe_spell_id|h[prof_name: recipe_name]|h|r
    static ChatMessage::Error::Code validate(Player const &player, ChatLink const &link);
};

struct AchievementLink
{
    enum { TokenCount = 11 };

    // |color|Hachievement:achievement_id:player_guid:finished:month:day:year:criteria1:criteria2:criteria3:criteria4|h[name]|h|r
    static ChatMessage::Error::Code validate(Player const &player, ChatLink const &link);
};

struct GlyphLink
{
    enum { TokenCount = 2 };

    // |color|Hglyph:glyph_id|h[name]|h|r
    static ChatMessage::Error::Code validate(Player const &player, ChatLink const &link);
};

} // namespace Trinity::Detail

} // namespace Trinity

#endif // TRINITYCORE_CHATLINK_H

/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2005-2009 MaNGOS <http://getmangos.com/>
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

#include "AccountMgr.h"
#include "CalendarMgr.h"
#include "Chat.h"
#include "Config.h"
#include "DatabaseEnv.h"
#include "Group.h"
#include "Guild.h"
#include "GuildFinderMgr.h"
#include "GuildMgr.h"
#include "Language.h"
#include "Log.h"
#include "ReputationMgr.h"
#include "ScriptMgr.h"
#include "SocialMgr.h"
#include "Opcodes.h"

#define MAX_GUILD_BANK_TAB_TEXT_LEN 500
#define EMBLEM_PRICE 10 * GOLD

namespace {

std::string UnknownRankName = "<unknown>";

uint32 const professionSkills[MAX_PROFESSIONS] = { 182, 164, 202, 186, 197, 773, 165, 171, 755, 393, 333 };

uint8 _GetSkillIdIndexForGuild(uint32 skillId)
{
    uint8 i = 0;
    for (; i < MAX_PROFESSIONS; ++i)
        if (professionSkills[i] == skillId)
            return i;

    return i;
}

char const * _GetGuildEventString(GuildEvents event)
{
    switch (event)
    {
        case GE_PROMOTION:
            return "Member promotion";
        case GE_DEMOTION:
            return "Member demotion";
        case GE_MOTD:
            return "Guild MOTD";
        case GE_JOINED:
            return "Member joined";
        case GE_LEFT:
            return "Member left";
        case GE_REMOVED:
            return "Member removed";
        case GE_LEADER_IS:
            return "Leader is";
        case GE_LEADER_CHANGED:
            return "Leader changed";
        case GE_DISBANDED:
            return "Guild disbanded";
        case GE_TABARDCHANGE:
            return "Tabard change";
        case GE_RANK_UPDATED:
            return "Rank updated";
        case GE_RANK_CREATED:
            return "Rank created";
        case GE_RANK_DELETED:
            return "Rank deleted";
        case GE_RANK_ORDER_CHANGED:
            return "Rank order changed";
        case GE_FOUNDER:
            return "Founder";
        case GE_SIGNED_ON:
            return "Member signed on";
        case GE_SIGNED_OFF:
            return "Member signed off";
        case GE_GUILDBANKBAGSLOTS_CHANGED:
            return "Bank bag slots changed";
        case GE_BANK_TAB_PURCHASED:
            return "Bank tab purchased";
        case GE_BANK_TAB_UPDATED:
            return "Bank tab updated";
        case GE_BANK_MONEY_SET:
            return "Bank money set";
        case GE_BANK_TEXT_CHANGED:
            return "Bank tab text changed";
        case GE_SIGNED_ON_MOBILE:
            return "Signed on Mobile";
        case GE_SIGNED_OFF_MOBILE:
            return "Signed off Mobile";
        default:
            return "<None>";
    }
}

uint32 _GetGuildBankTabPrice(uint8 tabId)
{
    switch (tabId)
    {
        case 0: return 100;
        case 1: return 250;
        case 2: return 500;
        case 3: return 1000;
        case 4: return 2500;
        case 5: return 5000;
        default: return 0;
    }
}

} // namespace

void Guild::SendCommandResult(WorldSession* session, GuildCommandType type, GuildCommandError errCode, std::string const& param)
{
    Opcodes opcode = SMSG_GUILD_COMMAND_RESULT;

    switch (type)
    {
        case GUILD_COMMAND_CREATE:
        case GUILD_COMMAND_INVITE:
        case GUILD_COMMAND_QUIT:
        case GUILD_COMMAND_REMOVE:
        case GUILD_COMMAND_GUILD_CHAT:
        case GUILD_COMMAND_FOUNDER:
        case GUILD_COMMAND_MOVE_ITEM:
        case GUILD_COMMAND_SWAP_ITEM:
        case GUILD_COMMAND_DEPOSIT_MONEY:
            opcode = SMSG_GUILD_COMMAND_RESULT_2;
            break;
        default:
            break;
    }

    WorldPacket data(opcode, 8 + param.size() + 1);
    data << uint32(type);
    data << param;
    data << uint32(errCode);
    session->SendPacket(&data);

    TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_COMMAND_RESULT [%s]: Guild: %u, Type: %u, code: %u, param: %s",
         session->GetPlayerInfo().c_str(), session->GetPlayer()->GetGuildId(), type, errCode, param.c_str());
}

void Guild::SendSaveEmblemResult(WorldSession* session, GuildEmblemError errCode)
{
    WorldPacket data(MSG_SAVE_GUILD_EMBLEM, 4);
    data << uint32(errCode);
    session->SendPacket(&data);

    TC_LOG_DEBUG("guild.network.server", "MSG_SAVE_GUILD_EMBLEM [%s] Guild: %u, Code: %u",
        session->GetPlayerInfo().c_str(), session->GetPlayer()->GetGuildId(), errCode);
}

// LogHolder
Guild::LogHolder::~LogHolder()
{
    // Cleanup
    for (GuildLog::iterator itr = m_log.begin(); itr != m_log.end(); ++itr)
        delete (*itr);
}

// Adds event loaded from database to collection
void Guild::LogHolder::LoadEvent(LogEntry* entry)
{
    if (m_nextGUID == uint32(GUILD_EVENT_LOG_GUID_UNDEFINED))
        m_nextGUID = entry->GetGUID();
    m_log.push_front(entry);
}

// Adds new event happened in game.
// If maximum number of events is reached, oldest event is removed from collection.
void Guild::LogHolder::AddEvent(SQLTransaction& trans, LogEntry* entry)
{
    // Check max records limit
    if (m_log.size() >= m_maxRecords)
    {
        LogEntry* oldEntry = m_log.front();
        delete oldEntry;
        m_log.pop_front();
    }
    // Add event to list
    m_log.push_back(entry);
    // Save to DB
    entry->SaveToDB(trans);
}

// Writes information about all events into packet.
void Guild::LogHolder::WritePacket(WorldPacket& data) const
{
    ByteBuffer buffer;
    data.WriteBits(m_log.size(), 23);
    for (GuildLog::const_iterator itr = m_log.begin(); itr != m_log.end(); ++itr)
        (*itr)->WritePacket(data, buffer);

    data.FlushBits();
    data.append(buffer);
}

uint32 Guild::LogHolder::GetNextGUID()
{
    // Next guid was not initialized. It means there are no records for this holder in DB yet.
    // Start from the beginning.
    if (m_nextGUID == uint32(GUILD_EVENT_LOG_GUID_UNDEFINED))
        m_nextGUID = 0;
    else
        m_nextGUID = (m_nextGUID + 1) % m_maxRecords;
    return m_nextGUID;
}

// EventLogEntry
void Guild::EventLogEntry::SaveToDB(SQLTransaction& trans) const
{
    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_GUILD_EVENTLOG);
    stmt->setUInt32(0, m_guildId);
    stmt->setUInt32(1, m_guid);
    CharacterDatabase.ExecuteOrAppend(trans, stmt);

    uint8 index = 0;
    stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_GUILD_EVENTLOG);
    stmt->setUInt32(index++, m_guildId);
    stmt->setUInt32(index++, m_guid);
    stmt->setUInt8(index++, uint8(m_eventType));

    if (m_playerGuid1 != 0)
        stmt->setUInt32(index++, m_playerGuid1);
    else
        stmt->setNull(index++);

    if (m_playerGuid2 != 0)
        stmt->setUInt32(index++, m_playerGuid2);
    else
        stmt->setNull(index++);

    stmt->setUInt8(index++, m_newRank);
    stmt->setUInt64(index++, m_timestamp);

    CharacterDatabase.ExecuteOrAppend(trans, stmt);
}

void Guild::EventLogEntry::WritePacket(WorldPacket& data, ByteBuffer& content) const
{
    ObjectGuid guid1 = ObjectGuid(HighGuid::Player, m_playerGuid1);
    ObjectGuid guid2 = ObjectGuid(HighGuid::Player, m_playerGuid2);

    data.WriteBit(guid1.bit(2));
    data.WriteBit(guid1.bit(4));
    data.WriteBit(guid2.bit(7));
    data.WriteBit(guid2.bit(6));
    data.WriteBit(guid1.bit(3));
    data.WriteBit(guid2.bit(3));
    data.WriteBit(guid2.bit(5));
    data.WriteBit(guid1.bit(7));
    data.WriteBit(guid1.bit(5));
    data.WriteBit(guid1.bit(0));
    data.WriteBit(guid2.bit(4));
    data.WriteBit(guid2.bit(2));
    data.WriteBit(guid2.bit(0));
    data.WriteBit(guid2.bit(1));
    data.WriteBit(guid1.bit(1));
    data.WriteBit(guid1.bit(6));

    content.WriteByteSeq(guid2.bit(3));
    content.WriteByteSeq(guid2.bit(2));
    content.WriteByteSeq(guid2.bit(5));

    // New Rank
    content << uint8(m_newRank);

    content.WriteByteSeq(guid2.bit(4));
    content.WriteByteSeq(guid1.bit(0));
    content.WriteByteSeq(guid1.bit(4));

    // Event timestamp
    content << uint32(::time(NULL) - m_timestamp);

    content.WriteByteSeq(guid1.bit(7));
    content.WriteByteSeq(guid1.bit(3));
    content.WriteByteSeq(guid2.bit(0));
    content.WriteByteSeq(guid2.bit(6));
    content.WriteByteSeq(guid2.bit(7));
    content.WriteByteSeq(guid1.bit(5));

    // Event type
    content << uint8(m_eventType);

    content.WriteByteSeq(guid2.bit(1));
    content.WriteByteSeq(guid1.bit(2));
    content.WriteByteSeq(guid1.bit(6));
    content.WriteByteSeq(guid1.bit(1));
}

// BankEventLogEntry
void Guild::BankEventLogEntry::SaveToDB(SQLTransaction& trans) const
{
    uint8 index = 0;

    PreparedStatement *stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_GUILD_BANK_EVENTLOG);
    stmt->setUInt32(index, m_guildId);
    stmt->setUInt32(++index, m_guid);
    stmt->setUInt8(++index, m_bankTabId);
    stmt->setUInt8(++index, uint8(m_eventType));
    stmt->setUInt32(++index, m_playerGuid);
    stmt->setUInt64(++index, m_itemOrMoney);
    stmt->setUInt16(++index, m_itemStackCount);
    stmt->setUInt8(++index, m_destTabId);
    stmt->setUInt64(++index, m_timestamp);

    CharacterDatabase.ExecuteOrAppend(trans, stmt);
}

void Guild::BankEventLogEntry::WritePacket(WorldPacket& data, ByteBuffer& content) const
{
    ObjectGuid logGuid = ObjectGuid(HighGuid::Player, m_playerGuid);

    bool hasItem = m_eventType == GUILD_BANK_LOG_DEPOSIT_ITEM || m_eventType == GUILD_BANK_LOG_WITHDRAW_ITEM ||
                   m_eventType == GUILD_BANK_LOG_MOVE_ITEM || m_eventType == GUILD_BANK_LOG_MOVE_ITEM2;

    bool itemMoved = (m_eventType == GUILD_BANK_LOG_MOVE_ITEM || m_eventType == GUILD_BANK_LOG_MOVE_ITEM2);

    bool hasStack = (hasItem && m_itemStackCount > 1) || itemMoved;

    data.WriteBit(IsMoneyEvent());
    data.WriteBit(logGuid.bit(4));
    data.WriteBit(logGuid.bit(1));
    data.WriteBit(hasItem);
    data.WriteBit(hasStack);
    data.WriteBit(logGuid.bit(2));
    data.WriteBit(logGuid.bit(5));
    data.WriteBit(logGuid.bit(3));
    data.WriteBit(logGuid.bit(6));
    data.WriteBit(logGuid.bit(0));
    data.WriteBit(itemMoved);
    data.WriteBit(logGuid.bit(7));

    content.WriteByteSeq(logGuid.bit(6));
    content.WriteByteSeq(logGuid.bit(1));
    content.WriteByteSeq(logGuid.bit(5));
    if (hasStack)
        content << uint32(m_itemStackCount);

    content << uint8(m_eventType);
    content.WriteByteSeq(logGuid.bit(2));
    content.WriteByteSeq(logGuid.bit(4));
    content.WriteByteSeq(logGuid.bit(0));
    content.WriteByteSeq(logGuid.bit(7));
    content.WriteByteSeq(logGuid.bit(3));
    if (hasItem)
        content << uint32(m_itemOrMoney);

    content << uint32(time(NULL) - m_timestamp);

    if (IsMoneyEvent())
        content << uint64(m_itemOrMoney);

    if (itemMoved)
        content << uint8(m_destTabId);
}

void Guild::NewsLogEntry::SaveToDB(SQLTransaction& trans) const
{
    uint8 index = 0;
    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_GUILD_NEWS);
    stmt->setUInt32(index++, m_guildId);
    stmt->setUInt32(index++, GetGUID());
    stmt->setUInt8(index++, GetType());

    if (m_playerGuid != 0)
        stmt->setUInt32(index++, m_playerGuid);
    else
        stmt->setNull(index++);

    stmt->setUInt32(index++, GetFlags());
    stmt->setUInt32(index++, GetValue());
    stmt->setUInt64(index++, GetTimestamp());

    CharacterDatabase.ExecuteOrAppend(trans, stmt);
}

void Guild::NewsLogEntry::WritePacket(WorldPacket& data, ByteBuffer& /*content*/) const
{
    data.WriteBits(0, 26); // Not yet implemented used for guild achievements
    ObjectGuid guid(HighGuid::Player, GetPlayerGuid());

    data.WriteBit(guid.bit(7));
    data.WriteBit(guid.bit(0));
    data.WriteBit(guid.bit(6));
    data.WriteBit(guid.bit(5));
    data.WriteBit(guid.bit(4));
    data.WriteBit(guid.bit(3));
    data.WriteBit(guid.bit(1));
    data.WriteBit(guid.bit(2));

    data.FlushBits();

    data.WriteByteSeq(guid.bit(5));

    data << uint32(GetFlags());   // 1 sticky
    data << uint32(GetValue());
    data << uint32(0);            // always 0

    data.WriteByteSeq(guid.bit(7));
    data.WriteByteSeq(guid.bit(6));
    data.WriteByteSeq(guid.bit(2));
    data.WriteByteSeq(guid.bit(3));
    data.WriteByteSeq(guid.bit(0));
    data.WriteByteSeq(guid.bit(4));
    data.WriteByteSeq(guid.bit(1));

    data << uint32(GetGUID());
    data << uint32(GetType());
    data.AppendPackedTime(GetTimestamp());
}

// RankInfo
void Guild::RankInfo::LoadFromDB(Field* fields)
{
    m_rankId            = fields[1].GetUInt8();
    m_name              = fields[2].GetString();
    m_rights            = fields[3].GetUInt32();
    m_bankMoneyPerDay   = fields[4].GetUInt32();
    m_order             = fields[5].GetUInt8();
    if (m_rankId == GUILD_RANK_GUILDMASTER)                     // Prevent loss of leader rights
        m_rights |= GR_RIGHT_ALL;
}

void Guild::RankInfo::SaveToDB(SQLTransaction& trans) const
{
    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_GUILD_RANK);
    stmt->setUInt32(0, m_guildId);
    stmt->setUInt8 (1, m_rankId);
    stmt->setString(2, m_name);
    stmt->setUInt32(3, m_rights);
    stmt->setUInt8 (4, m_order);
    CharacterDatabase.ExecuteOrAppend(trans, stmt);
}

void Guild::RankInfo::CreateMissingTabsIfNeeded(uint8 tabs, SQLTransaction& trans, bool logOnCreate /* = false */)
{
    for (uint8 i = 0; i < tabs; ++i)
    {
        GuildBankRightsAndSlots& rightsAndSlots = m_bankTabRightsAndSlots[i];
        if (rightsAndSlots.GetTabId() == i)
            continue;

        rightsAndSlots.SetTabId(i);
        if (m_rankId == GUILD_RANK_GUILDMASTER)
            rightsAndSlots.SetGuildMasterValues();

        if (logOnCreate)
            TC_LOG_ERROR("guild.rank.loading", "Guild %u has broken Tab %u for rank %u. Created default tab.", m_guildId, i, m_rankId);

        PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_GUILD_BANK_RIGHT);
        stmt->setUInt32(0, m_guildId);
        stmt->setUInt8(1, i);
        stmt->setUInt8(2, m_rankId);
        stmt->setUInt8(3, rightsAndSlots.GetRights());
        stmt->setUInt32(4, rightsAndSlots.GetSlots());
        trans->Append(stmt);
    }
}

void Guild::RankInfo::SetName(std::string const& name)
{
    if (m_name == name)
        return;

    TC_LOG_TRACE("guild.rank.set.name", "Guild: %u, Rank: %u, OldName: %s, NewName: %s", m_guildId, m_rankId, m_name.c_str(), name.c_str());
    m_name = name;

    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_GUILD_RANK_NAME);
    stmt->setString(0, m_name);
    stmt->setUInt8 (1, m_rankId);
    stmt->setUInt32(2, m_guildId);
    CharacterDatabase.Execute(stmt);
}

void Guild::RankInfo::SetRights(uint32 rights)
{
    if (m_rankId == GUILD_RANK_GUILDMASTER)                     // Prevent loss of leader rights
        rights = GR_RIGHT_ALL;

    if (m_rights == rights)
        return;

    TC_LOG_TRACE("guild.rank.set.rights", "Guild: %u, Rank: %u, OldRights: %u, NewRights: %u", m_guildId, m_rankId, m_rights, rights);
    m_rights = rights;

    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_GUILD_RANK_RIGHTS);
    stmt->setUInt32(0, m_rights);
    stmt->setUInt8 (1, m_rankId);
    stmt->setUInt32(2, m_guildId);
    CharacterDatabase.Execute(stmt);
}

void Guild::RankInfo::SetBankMoneyPerDay(uint32 money)
{
    if (m_rankId == GUILD_RANK_GUILDMASTER)                     // Prevent loss of leader rights
        money = uint32(GUILD_WITHDRAW_MONEY_UNLIMITED);

    if (m_bankMoneyPerDay == money)
        return;

    TC_LOG_TRACE("guild.rank.set.money", "Guild: %u, Rank: %u, OldMoney: %u, NewMoney: %u", m_guildId, m_rankId, m_bankMoneyPerDay, money);
    m_bankMoneyPerDay = money;

    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_GUILD_RANK_BANK_MONEY);
    stmt->setUInt32(0, money);
    stmt->setUInt8 (1, m_rankId);
    stmt->setUInt32(2, m_guildId);
    CharacterDatabase.Execute(stmt);
}

void Guild::RankInfo::SetBankTabSlotsAndRights(GuildBankRightsAndSlots rightsAndSlots, bool saveToDB)
{
    if (m_rankId == GUILD_RANK_GUILDMASTER)                     // Prevent loss of leader rights
        rightsAndSlots.SetGuildMasterValues();

    GuildBankRightsAndSlots& guildBR = m_bankTabRightsAndSlots[rightsAndSlots.GetTabId()];
    guildBR = rightsAndSlots;

    TC_LOG_TRACE("guild.rank.set.tab", "Guild: %u, Rank: %u, Tab: %u, Rights: %u, Slots: %u",
        m_guildId, m_rankId, guildBR.GetTabId(), guildBR.GetRights(), guildBR.GetSlots());

    if (saveToDB)
    {
        PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_GUILD_BANK_RIGHT);
        stmt->setUInt32(0, m_guildId);
        stmt->setUInt8 (1, guildBR.GetTabId());
        stmt->setUInt8 (2, m_rankId);
        stmt->setUInt8 (3, guildBR.GetRights());
        stmt->setUInt32(4, guildBR.GetSlots());
        CharacterDatabase.Execute(stmt);
    }
}

// BankTab
void Guild::BankTab::LoadFromDB(Field* fields)
{
    m_name = fields[2].GetString();
    m_icon = fields[3].GetString();
    m_text = fields[4].GetString();
}

bool Guild::BankTab::LoadItemFromDB(Field* fields)
{
    uint8 slotId = fields[11].GetUInt8();
    uint32 itemGuid = fields[12].GetUInt32();
    uint32 itemEntry = fields[13].GetUInt32();
    if (slotId >= GUILD_BANK_MAX_SLOTS)
    {
        TC_LOG_ERROR("guild.bank.item.loading", "Guild: %u, Invalid slot for item (GUID: %u, id: %u) in guild bank, skipped.",
            m_guildId, itemGuid, itemEntry);
        return false;
    }

    ItemTemplate const* proto = sObjectMgr->GetItemTemplate(itemEntry);
    if (!proto)
    {
        TC_LOG_ERROR("guild.bank.item.loading", "Guild: %u, Unknown item (GUID: %u, id: %u) in guild bank, skipped.",
            m_guildId, itemGuid, itemEntry);
        return false;
    }

    Item* pItem = NewItemOrBag(proto);
    if (!pItem->LoadFromDB(itemGuid, ObjectGuid::Empty, fields, itemEntry))
    {
        TC_LOG_ERROR("guild.bank.item.loading", "Guild: %u, Item (GUID %u, id: %u) not found in item_instance, deleting from guild bank!",
            m_guildId, itemGuid, itemEntry);

        PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_GUILD_BANK_ITEM);
        stmt->setUInt32(0, itemGuid);
        CharacterDatabase.Execute(stmt);

        delete pItem;
        return false;
    }

    pItem->AddToWorld();
    m_items[slotId] = pItem;
    return true;
}

// Deletes contents of the tab from the world (and from DB if necessary)
void Guild::BankTab::Delete(SQLTransaction& trans, bool removeItemsFromDB)
{
    for (uint8 slotId = 0; slotId < GUILD_BANK_MAX_SLOTS; ++slotId)
        if (Item* pItem = m_items[slotId])
        {
            pItem->RemoveFromWorld();
            if (removeItemsFromDB)
                pItem->DeleteFromDB(trans);
            delete pItem;
            pItem = NULL;
        }
}

void Guild::BankTab::SetInfo(std::string const& name, std::string const& icon)
{
    if (m_name == name && m_icon == icon)
        return;

    TC_LOG_TRACE("guild.bank.tab.set.info", "Guild: %u, Tab: %u, Name: %s, Icon: %s",
        m_guildId, m_tabId, name.c_str(), m_icon.c_str());

    m_name = name;
    m_icon = icon;

    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_GUILD_BANK_TAB_INFO);
    stmt->setString(0, m_name);
    stmt->setString(1, m_icon);
    stmt->setUInt32(2, m_guildId);
    stmt->setUInt8 (3, m_tabId);
    CharacterDatabase.Execute(stmt);
}

void Guild::BankTab::SetText(std::string const& text)
{
    if (m_text == text)
        return;

    TC_LOG_TRACE("guild.bank.tab.set.text", "Guild: %u, Tab: %u, Text: %s",
        m_guildId, m_tabId, text.c_str());

    m_text = text;
    utf8truncate(m_text, MAX_GUILD_BANK_TAB_TEXT_LEN);          // DB and client size limitation

    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_GUILD_BANK_TAB_TEXT);
    stmt->setString(0, m_text);
    stmt->setUInt32(1, m_guildId);
    stmt->setUInt8 (2, m_tabId);
    CharacterDatabase.Execute(stmt);
}

// Sets/removes contents of specified slot.
// If newItem == NULL contents are removed.
void Guild::BankTab::SetItem(SQLTransaction &trans, uint8 slotId, Item *newItem)
{
    PreparedStatement *stmt;

    if (Item const * const oldItem = m_items[slotId])
    {
        stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_GUILD_BANK_ITEM);
        stmt->setUInt32(0, oldItem->GetGUID().GetCounter());
        CharacterDatabase.ExecuteOrAppend(trans, stmt);
    }

    m_items[slotId] = newItem;

    if (newItem)
    {
        stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_GUILD_BANK_ITEM);
        stmt->setUInt32(0, m_guildId);
        stmt->setUInt8(1, m_tabId);
        stmt->setUInt8(2, slotId);
        stmt->setUInt32(3, newItem->GetGUID().GetCounter());
        CharacterDatabase.ExecuteOrAppend(trans, stmt);
    }
}

void Guild::BankTab::SendText(Guild const* guild, WorldSession* session) const
{
    WorldPacket data(SMSG_GUILD_BANK_QUERY_TEXT_RESULT, 1 + m_text.size() + 1);
    data.WriteBits(m_text.length(), 14);
    data << uint32(m_tabId);
    data.WriteString(m_text);

    if (session)
    {
        TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_BANK_QUERY_TEXT_RESULT [%s]: Guild: %u, Tabid: %u, Text: %s",
            session->GetPlayerInfo().c_str(), m_guildId, m_tabId, m_text.c_str());
        session->SendPacket(&data);
    }
    else
    {
        TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_BANK_QUERY_TEXT_RESULT [Broadcast]: Guild: %u, Tabid: %u, Text: %s",
            m_guildId, m_tabId, m_text.c_str());
        guild->BroadcastPacket(&data);
    }
}

// Member
bool Guild::Member::ModifyProfessionSpells(uint32 skillId, uint32 index, bool add /* = true */)
{
    bool ret = false;
    for (size_t i = 0; i < MAX_PRIMARY_PROFESSIONS; ++i)
    {
        Profession& prof = m_professions[i];
        if (prof.skillId != skillId)
            continue;

        TC_LOG_TRACE("guild.member.profession", "Guild: %u, Guid: %u, Name: %s, SpellIndex: %u, Add: %u",
                     m_guildId, m_guid.GetCounter(), m_name.c_str(), index, add);

        ret = prof.spells.test(index) != add;
        prof.spells.set(index, add);
    }

    return ret;
}

void Guild::Member::SetStats(Player* player)
{
    m_name      = player->GetName();
    m_level     = player->getLevel();
    m_class     = player->getClass();
    m_zoneId    = player->GetZoneId();
    m_accountId = player->GetSession()->GetAccountId();
    m_achievementPoints = player->GetAchievementPoints();
    m_totalReputation = player->GetReputation(GUILD_FACTION);

    TC_LOG_TRACE("guild.member.stats.online", "Guild: %u, Guid: %u, Name: %s, Level: %u, Class: %u, Zone: %u, AccountId: %u, Reputation: %u",
                 m_guildId, m_guid.GetCounter(), m_name.c_str(), m_level, m_class, m_zoneId, m_accountId, m_totalReputation);

    std::vector<uint32> primaryProfs(player->knownPrimaryProfessions());

    for (size_t i = 0; i < MAX_PRIMARY_PROFESSIONS; ++i)
    {
        uint32 const skillId = primaryProfs[i];
        uint32 const skillValue = player->GetBaseSkillValue(skillId);
        uint32 const rank = player->GetPureMaxSkillValue(skillId) / 75;

        setProfession(i, skillValue, skillId, rank);
    }

    // Will be done at member login/logout if profession data was changed
    saveProfessionsIfNeeded();
}

void Guild::Member::SetStats(std::string const& name, uint8 level, uint8 _class, uint32 zoneId, uint32 accountId, uint32 reputation)
{
    m_name      = name;
    m_level     = level;
    m_class     = _class;
    m_zoneId    = zoneId;
    m_accountId = accountId;
    m_totalReputation = reputation;

    TC_LOG_TRACE("guild.member.stats.offline", "Guild: %u, Guid: %u, Name: %s, Level: %u, Class: %u, Zone: %u, AccountId: %u, Reputation: %u",
                 m_guildId, m_guid.GetCounter(), m_name.c_str(), m_level, m_class, m_zoneId, m_accountId, m_totalReputation);
}

void Guild::Member::SetPublicNote(std::string const& publicNote)
{
    if (m_publicNote == publicNote)
        return;

    m_publicNote = publicNote;

    TC_LOG_TRACE("guild.member.note.public", "Guild: %u, Guid: %u, Name: %s, Public Note: %s",
                 m_guildId, m_guid.GetCounter(), m_name.c_str(), m_publicNote.c_str());

    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_GUILD_MEMBER_PNOTE);
    stmt->setString(0, publicNote);
    stmt->setUInt32(1, m_guid.GetCounter());
    CharacterDatabase.Execute(stmt);
}

void Guild::Member::SetOfficerNote(std::string const& officerNote)
{
    if (m_officerNote == officerNote)
        return;

    m_officerNote = officerNote;

    TC_LOG_TRACE("guild.member.note.public", "Guild: %u, Guid: %u, Name: %s, Officer Note: %s",
                 m_guildId, m_guid.GetCounter(), m_name.c_str(), m_publicNote.c_str());

    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_GUILD_MEMBER_OFFNOTE);
    stmt->setString(0, officerNote);
    stmt->setUInt32(1, m_guid.GetCounter());
    CharacterDatabase.Execute(stmt);
}

void Guild::Member::ChangeRank(uint8 newRank)
{
    TC_LOG_TRACE("guild.member.rank", "Guild: %u, Guid: %u, Name: %s, OldRank: %u, NewRank: %u",
                 m_guildId, m_guid.GetCounter(), m_name.c_str(), m_rankId, newRank);

    m_rankId = newRank;

    // Update rank information in player's field, if he is online.
    if (Player* player = FindPlayer())
        player->SetRank(newRank);

    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_GUILD_MEMBER_RANK);
    stmt->setUInt8 (0, newRank);
    stmt->setUInt32(1, m_guid.GetCounter());
    CharacterDatabase.Execute(stmt);
}

void Guild::Member::AddReputation(uint32& reputation)
{
    uint32 weekReputationCap = sWorld->getIntConfig(CONFIG_GUILD_WEEKLY_REP_CAP);
    if (m_weekReputation == weekReputationCap)
    {
        reputation = 0;
        return;
    }

    // Ignoring world reputation rates on purpose
    // reputation = int32(floor((float)reputation * sWorld->getRate(RATE_REPUTATION_GAIN) + 0.5f));

    if (m_weekReputation + reputation > weekReputationCap)
        reputation = weekReputationCap - m_weekReputation;

    m_weekReputation += reputation;
    m_totalReputation += reputation;
    uint32 low = m_guid.GetCounter();

    TC_LOG_TRACE("guild.member.reputation", "Guild: %u, Guid: %u, Name: %s, Reputation: %u, Week: %u, Total: %u",
        m_guildId, low, m_name.c_str(), reputation, m_weekReputation, m_totalReputation);

    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_GUILD_MEMBER_WEEKLY);
    stmt->setUInt32(0, low);
    stmt->setUInt64(1, m_weekActivity);
    stmt->setUInt32(2, m_weekReputation);
    CharacterDatabase.Execute(stmt);
}

void Guild::Member::AddActivity(uint64 activity)
{
    m_totalActivity += activity;
    m_weekActivity += activity;
    uint32 low = m_guid.GetCounter();

    TC_LOG_TRACE("guild.member.activity", "Guild: %u, Guid: %u, Name: %s, Activity: %" PRIu64 ", Week: %" PRIu64 ", Total: %" PRIu64,
        m_guildId, low, m_name.c_str(), activity, m_weekActivity, m_totalActivity);

    SQLTransaction trans = CharacterDatabase.BeginTransaction();
    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_GUILD_MEMBER_ACTIVITY);
    stmt->setUInt64(0, m_totalActivity);
    stmt->setUInt32(1, low);
    trans->Append(stmt);

    stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_GUILD_MEMBER_WEEKLY);
    stmt->setUInt32(0, low);
    stmt->setUInt64(1, m_weekActivity);
    stmt->setUInt32(2, m_weekReputation);
    trans->Append(stmt);

    CharacterDatabase.CommitTransaction(trans);
}

void Guild::Member::RestoreSavedData(uint32 reputation, uint64 activity, uint32 weekReputation, uint64 weekActivity,
                      uint8 tab0, uint8 tab1, uint8 tab2, uint8 tab3, uint8 tab4, uint8 tab5,
                      uint8 tab6, uint8 tab7, uint32 money)
{
    m_totalReputation = reputation;
    m_totalActivity = activity;
    m_weekReputation = weekReputation;
    m_weekActivity = weekActivity;
    m_bankWithdraw[0] = tab0;
    m_bankWithdraw[1] = tab1;
    m_bankWithdraw[2] = tab2;
    m_bankWithdraw[3] = tab3;
    m_bankWithdraw[4] = tab4;
    m_bankWithdraw[5] = tab5;
    m_bankWithdraw[6] = tab6;
    m_bankWithdraw[7] = tab7;
    m_bankWithdraw[8] = money;
}

void Guild::HandleSwitchRank(WorldSession* session, uint32 oldId, uint32 newId)
{
    // Only Guild Master can reorder ranks but can not reorder his own rank
    if (!_IsLeader(session->GetPlayer()) || newId >= _GetRanksSize()
        || oldId == GUILD_RANK_GUILDMASTER || newId == GUILD_RANK_GUILDMASTER)
    {
        return;
    }

    RankInfo& oldRank = m_ranks[oldId];
    RankInfo& newRank = m_ranks[newId];

    TC_LOG_DEBUG("guild.rank.switch", "Guild: %u, Rank1: %s (Order: %u), Rank2: %s (Order: %u)",
        m_id, oldRank.GetName().c_str(), oldId, newRank.GetName().c_str(), newId);

    oldRank.SetOrder(newId);
    newRank.SetOrder(oldId);
    std::swap(oldRank, newRank);

    SQLTransaction trans = CharacterDatabase.BeginTransaction();
    trans->PAppend("UPDATE guild_rank SET `order` = %u WHERE guildid=%u AND `rid` = %u", newRank.GetOrder(), m_id, newRank.GetId());
    trans->PAppend("UPDATE guild_rank SET `order` = %u WHERE guildid=%u AND `rid` = %u", oldRank.GetOrder(), m_id, oldRank.GetId());
    CharacterDatabase.CommitTransaction(trans);

    _BroadcastEvent(GE_RANK_ORDER_CHANGED, ObjectGuid::Empty);
    SendCommandResult(session, GUILD_COMMAND_SWITCH_RANK, ERR_GUILD_COMMAND_SUCCESS);
}

void Guild::Member::SaveToDB(SQLTransaction& trans) const
{
    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_GUILD_MEMBER);
    stmt->setUInt32(0, m_guildId);
    stmt->setUInt32(1, m_guid.GetCounter());
    stmt->setUInt8 (2, m_rankId);
    stmt->setString(3, m_publicNote);
    stmt->setString(4, m_officerNote);
    stmt->setUInt32(5, professionSkillValue(0));
    stmt->setUInt32(6, professionSkillId(0));
    stmt->setUInt32(7, professionRank(0));
    stmt->setUInt32(8, professionSkillValue(1));
    stmt->setUInt32(9, professionSkillId(1));
    stmt->setUInt32(10, professionRank(1));
    stmt->setUInt64(11, m_totalActivity);
    CharacterDatabase.ExecuteOrAppend(trans, stmt);
}

// Loads member's data from database.
// If member has broken fields (level, class) returns false.
// In this case member has to be removed from guild.
bool Guild::Member::LoadFromDB(Field* fields)
{
    m_publicNote  = fields[3].GetString();
    m_officerNote = fields[4].GetString();

    for (uint8 i = 0; i <= GUILD_BANK_MAX_TABS; ++i)
        m_bankWithdraw[i] = fields[5 + i].GetUInt32();

    SetStats(fields[14].GetString(),
             fields[15].GetUInt8(),                         // characters.level
             fields[16].GetUInt8(),                         // characters.class
             fields[17].GetUInt16(),                        // characters.zone
             fields[18].GetUInt32(),                        // characters.account
             fields[22].GetUInt32());
    m_logoutTime = fields[19].GetUInt32();                  // characters.logout_time
    m_totalActivity = fields[20].GetUInt64();
    m_weekActivity = fields[21].GetUInt64();
    m_weekReputation = fields[23].GetUInt32();

    for (size_t i = 0; i < MAX_PRIMARY_PROFESSIONS; ++i)
    {
        m_professions[i].skillValue = fields[24 + 3 * i].GetUInt32();
        m_professions[i].skillId    = fields[25 + 3 * i].GetUInt32();
        m_professions[i].rank       = fields[26 + 3 * i].GetUInt32();
    }

    if (!CheckStats())
        return false;

    if (!m_zoneId)
        m_zoneId = Player::GetZoneIdFromDB(m_guid);

    ResetFlags();
    return true;
}

// Validate player fields. Returns false if corrupted fields are found.
bool Guild::Member::CheckStats() const
{
    uint32 low = m_guid.GetCounter();
    if (m_level < 1)
    {
        TC_LOG_ERROR("guild.member.checkstats", "Guild: %u, Member: %u (%s) has a broken data: Level", m_guildId, low, m_name.c_str());
        return false;
    }

    if (m_class < CLASS_WARRIOR || m_class >= MAX_CLASSES)
    {
        TC_LOG_ERROR("guild.member.checkstats", "Guild: %u, Member: %u (%s) has a broken data: Class", m_guildId, low, m_name.c_str());
        return false;
    }

    // Prevent possible data loses
    if (m_totalActivity < m_weekActivity)
        TC_LOG_ERROR("guild.member.checkstats", "Guild: %u, Member: %u (%s) has a broken data: Activity: %" PRIu64 " (total: %" PRIu64 ")", m_guildId, low, m_name.c_str(), m_weekActivity, m_totalActivity);

    if (m_totalReputation < m_weekReputation)
        TC_LOG_ERROR("guild.member.checkstats", "Guild: %u, Member: %u (%s) has a broken data: Reputation %u (total: %u)", m_guildId, low, m_name.c_str(), m_weekReputation, m_totalReputation);

    return true;
}

// Decreases amount of money/slots left for today.
// If (tabId == GUILD_BANK_MAX_TABS) decrease money amount.
// Otherwise decrease remaining items amount for specified tab.
void Guild::Member::UpdateBankWithdrawValue(SQLTransaction& trans, uint8 tabId, uint32 amount)
{
    uint32 low = m_guid.GetCounter();
    TC_LOG_TRACE("guild.member.withdraw.set", "Guild: %u, Member: %u (%s) Tab: %u, Amount: %u",
        m_guildId, low, m_name.c_str(), tabId, amount);

    m_bankWithdraw[tabId] += amount;

    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_GUILD_MEMBER_WITHDRAW);
    stmt->setUInt32(0, low);
    for (uint8 i = 0; i <= GUILD_BANK_MAX_TABS;)
    {
        uint32 const withdraw = m_bankWithdraw[i++];
        stmt->setUInt32(i, withdraw);
    }

    CharacterDatabase.ExecuteOrAppend(trans, stmt);
}

void Guild::Member::ResetValues(bool weekly /* = false*/)
{
    TC_LOG_TRACE("guild.member.withdraw.reset", "Guild: %u, Member: %u (%s) Reset Values",
        m_guildId, m_guid.GetCounter(), m_name.c_str());

    for (uint8 tabId = 0; tabId <= GUILD_BANK_MAX_TABS; ++tabId)
        m_bankWithdraw[tabId] = 0;

    if (weekly)
    {
        m_weekActivity = 0;
        m_weekReputation = 0;
    }
}

// Get amount of money/slots left for today.
// If (tabId == GUILD_BANK_MAX_TABS) return money amount.
// Otherwise return remaining items amount for specified tab.
uint32 Guild::Member::GetBankWithdrawValue(uint8 tabId) const
{
    uint32 amount = m_bankWithdraw[tabId];
    // Guild master has unlimited amount.
    if (IsRank(GUILD_RANK_GUILDMASTER))
        amount = tabId == GUILD_BANK_MAX_TABS ? GUILD_WITHDRAW_MONEY_UNLIMITED : GUILD_WITHDRAW_SLOT_UNLIMITED;

    TC_LOG_TRACE("guild.member.withdraw.get", "Guild: %u, Member: %u (%s) Tab: %u, Value: %u",
        m_guildId, m_guid.GetCounter(), m_name.c_str(), tabId, amount);

    return amount;
}

void Guild::Member::saveProfessionsIfNeeded()
{
    for (size_t i = 0; i < MAX_PRIMARY_PROFESSIONS; ++i)
    {
        Profession &prof = m_professions[i];
        if (!prof.needSave)
            continue;

        PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_GUILD_MEMBER_PROFESSION0 + i);
        stmt->setUInt32(0, prof.skillValue);
        stmt->setUInt32(1, prof.skillId);
        stmt->setUInt32(2, prof.rank);
        stmt->setUInt32(3, m_guid.GetCounter());
        CharacterDatabase.Execute(stmt);

        prof.needSave = false;
    }
}

// EmblemInfo
void EmblemInfo::ReadPacket(WorldPacket& recv)
{
    recv >> m_style >> m_color >> m_borderStyle >> m_borderColor >> m_backgroundColor;
}

void EmblemInfo::LoadFromDB(Field* fields)
{
    m_style             = fields[3].GetUInt8();
    m_color             = fields[4].GetUInt8();
    m_borderStyle       = fields[5].GetUInt8();
    m_borderColor       = fields[6].GetUInt8();
    m_backgroundColor   = fields[7].GetUInt8();
}

void EmblemInfo::WritePacket(WorldPacket& data) const
{
    data << uint32(m_style);
    data << uint32(m_color);
    data << uint32(m_borderStyle);
    data << uint32(m_borderColor);
    data << uint32(m_backgroundColor);
}

void EmblemInfo::SaveToDB(uint32 guildId) const
{
    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_GUILD_EMBLEM_INFO);
    stmt->setUInt32(0, m_style);
    stmt->setUInt32(1, m_color);
    stmt->setUInt32(2, m_borderStyle);
    stmt->setUInt32(3, m_borderColor);
    stmt->setUInt32(4, m_backgroundColor);
    stmt->setUInt32(5, guildId);
    CharacterDatabase.Execute(stmt);
}

// MoveItemData
bool Guild::MoveItemData::CheckItem(uint32& splitedAmount)
{
    ASSERT(m_pItem);
    if (splitedAmount > m_pItem->GetCount())
        return false;
    if (splitedAmount == m_pItem->GetCount())
        splitedAmount = 0;
    return true;
}

bool Guild::MoveItemData::CanStore(Item* pItem, bool swap, bool sendError)
{
    m_vec.clear();
    InventoryResult msg = CanStore(pItem, swap);
    if (sendError && msg != EQUIP_ERR_OK)
        m_pPlayer->SendEquipError(msg, pItem);
    return (msg == EQUIP_ERR_OK);
}

bool Guild::MoveItemData::CloneItem(uint32 count)
{
    ASSERT(m_pItem);
    m_pClonedItem = m_pItem->CloneItem(count);
    if (!m_pClonedItem)
    {
        m_pPlayer->SendEquipError(EQUIP_ERR_ITEM_NOT_FOUND, m_pItem);
        return false;
    }
    return true;
}

void Guild::MoveItemData::LogAction(MoveItemData* pFrom) const
{
    ASSERT(pFrom->GetItem());

    sScriptMgr->OnGuildItemMove(m_pGuild, m_pPlayer, pFrom->GetItem(),
        pFrom->IsBank(), pFrom->GetContainer(), pFrom->GetSlotId(),
        IsBank(), GetContainer(), GetSlotId());
}

void Guild::MoveItemData::CopySlots(SlotIds& ids) const
{
    for (ItemPosCountVec::const_iterator itr = m_vec.begin(); itr != m_vec.end(); ++itr)
        ids.insert(uint8(itr->pos));
}

// PlayerMoveItemData
bool Guild::PlayerMoveItemData::InitItem()
{
    m_pItem = m_pPlayer->GetItemByPos(m_container, m_slotId);
    if (m_pItem)
    {
        // Anti-WPE protection. Do not move non-empty bags to bank.
        if (m_pItem->IsNotEmptyBag())
        {
            m_pPlayer->SendEquipError(EQUIP_ERR_DESTROY_NONEMPTY_BAG, m_pItem);
            m_pItem = NULL;
        }
        // Bound items cannot be put into bank.
        else if (!m_pItem->CanBeTraded())
        {
            m_pPlayer->SendEquipError(EQUIP_ERR_CANT_SWAP, m_pItem);
            m_pItem = NULL;
        }
    }
    return (m_pItem != NULL);
}

void Guild::PlayerMoveItemData::RemoveItem(SQLTransaction& trans, MoveItemData* /*pOther*/, uint32 splitedAmount)
{
    if (splitedAmount)
    {
        m_pItem->SetCount(m_pItem->GetCount() - splitedAmount);
        m_pItem->SetState(ITEM_CHANGED, m_pPlayer);
        m_pPlayer->SaveInventoryAndGoldToDB(trans);
    }
    else
    {
        m_pPlayer->MoveItemFromInventory(m_container, m_slotId, true);
        m_pItem->DeleteFromInventoryDB(trans);
        m_pItem = NULL;
    }
}

Item* Guild::PlayerMoveItemData::StoreItem(SQLTransaction& trans, Item* pItem)
{
    ASSERT(pItem);
    m_pPlayer->MoveItemToInventory(m_vec, pItem, true);
    m_pPlayer->SaveInventoryAndGoldToDB(trans);
    return pItem;
}

void Guild::PlayerMoveItemData::LogBankEvent(SQLTransaction& trans, MoveItemData* pFrom, uint32 count) const
{
    ASSERT(pFrom);
    // Bank -> Char
    m_pGuild->_LogBankEvent(trans, GUILD_BANK_LOG_WITHDRAW_ITEM, pFrom->GetContainer(), m_pPlayer->GetGUID().GetCounter(),
        pFrom->GetItem()->GetEntry(), count);
}

InventoryResult Guild::PlayerMoveItemData::CanStore(Item* pItem, bool swap)
{
    return m_pPlayer->CanStoreItem(m_container, m_slotId, m_vec, pItem, swap);
}

// BankMoveItemData
bool Guild::BankMoveItemData::InitItem()
{
    m_pItem = m_pGuild->_GetItem(m_container, m_slotId);
    return (m_pItem != NULL);
}

bool Guild::BankMoveItemData::HasStoreRights(MoveItemData* pOther) const
{
    ASSERT(pOther);
    // Do not check rights if item is being swapped within the same bank tab
    if (pOther->IsBank() && pOther->GetContainer() == m_container)
        return true;
    return m_pGuild->_MemberHasTabRights(m_pPlayer->GetGUID(), m_container, GUILD_BANK_RIGHT_DEPOSIT_ITEM);
}

bool Guild::BankMoveItemData::HasWithdrawRights(MoveItemData* pOther) const
{
    ASSERT(pOther);
    // Do not check rights if item is being swapped within the same bank tab
    if (pOther->IsBank() && pOther->GetContainer() == m_container)
        return true;

    int32 slots = 0;
    if (Member const* member = m_pGuild->GetMember(m_pPlayer->GetGUID()))
        slots = m_pGuild->_GetMemberRemainingSlots(member, m_container);

    return slots != 0;
}

void Guild::BankMoveItemData::RemoveItem(SQLTransaction& trans, MoveItemData* pOther, uint32 splitedAmount)
{
    ASSERT(m_pItem);
    if (splitedAmount)
    {
        m_pItem->SetCount(m_pItem->GetCount() - splitedAmount);
        m_pItem->FSetState(ITEM_CHANGED);
        m_pItem->SaveToDB(trans);
    }
    else
    {
        m_pGuild->_RemoveItem(trans, m_container, m_slotId);
        m_pItem = NULL;
    }
    // Decrease amount of player's remaining items (if item is moved to different tab or to player)
    if (!pOther->IsBank() || pOther->GetContainer() != m_container)
        m_pGuild->_UpdateMemberWithdrawSlots(trans, m_pPlayer->GetGUID(), m_container);
}

Item* Guild::BankMoveItemData::StoreItem(SQLTransaction& trans, Item* pItem)
{
    if (!pItem)
        return NULL;

    BankTab* pTab = m_pGuild->GetBankTab(m_container);
    if (!pTab)
        return NULL;

    Item* pLastItem = pItem;
    for (ItemPosCountVec::const_iterator itr = m_vec.begin(); itr != m_vec.end(); )
    {
        ItemPosCount pos(*itr);
        ++itr;

        TC_LOG_DEBUG("guild.bank.item.store", "Guild: %u, Tab: %u, Slot: %u, Item: %u, Count: %u",
            m_pGuild->GetId(), m_container, m_slotId, pItem->GetEntry(), pItem->GetCount());

        pLastItem = _StoreItem(trans, pTab, pItem, pos, itr != m_vec.end());
    }
    return pLastItem;
}

void Guild::BankMoveItemData::LogBankEvent(SQLTransaction& trans, MoveItemData* pFrom, uint32 count) const
{
    ASSERT(pFrom->GetItem());
    if (pFrom->IsBank())
        // Bank -> Bank
        m_pGuild->_LogBankEvent(trans, GUILD_BANK_LOG_MOVE_ITEM, pFrom->GetContainer(), m_pPlayer->GetGUID().GetCounter(),
            pFrom->GetItem()->GetEntry(), count, m_container);
    else
        // Char -> Bank
        m_pGuild->_LogBankEvent(trans, GUILD_BANK_LOG_DEPOSIT_ITEM, m_container, m_pPlayer->GetGUID().GetCounter(),
            pFrom->GetItem()->GetEntry(), count);
}

void Guild::BankMoveItemData::LogAction(MoveItemData* pFrom) const
{
    MoveItemData::LogAction(pFrom);
    if (!pFrom->IsBank() && m_pPlayer->GetSession()->HasPermission(rbac::RBAC_PERM_LOG_GM_TRADE)) /// @todo Move this to scripts
    {
        std::stringstream escapeCmd;
        escapeCmd << "Deposit item: ";
        escapeCmd << pFrom->GetItem()->GetEntry();
        escapeCmd << " count: ";
        escapeCmd << pFrom->GetItem()->GetCount();
        escapeCmd << " to guildid: ";
        escapeCmd << m_pGuild->GetId();

        PreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_INS_GM_LOG);
        stmt->setUInt8(0, realmID);
        stmt->setUInt32(1, m_pPlayer->GetSession()->GetAccountId());
        stmt->setUInt32(2, m_pPlayer->GetGUID().GetCounter());
        stmt->setString(3, escapeCmd.str());
        stmt->setFloat(4, m_pPlayer->GetPositionX());
        stmt->setFloat(5, m_pPlayer->GetPositionY());
        stmt->setFloat(6, m_pPlayer->GetPositionZ());
        stmt->setUInt16(7, m_pPlayer->GetMapId());
        stmt->setUInt16(8, m_pPlayer->GetZoneId());
        stmt->setUInt16(9, m_pPlayer->GetAreaId());
        stmt->setUInt8(10, 0);
        stmt->setUInt32(11, 0);
        LoginDatabase.Execute(stmt);
    }
}

Item* Guild::BankMoveItemData::_StoreItem(SQLTransaction& trans, BankTab* tab, Item* item, ItemPosCount& pos, bool clone) const
{
    uint8 slotId = uint8(pos.pos);
    uint32 count = pos.count;

    if (Item* itemDest = tab->GetItem(slotId))
    {
        itemDest->SetCount(itemDest->GetCount() + count);
        itemDest->FSetState(ITEM_CHANGED);
        itemDest->SaveToDB(trans);
        if (!clone)
        {
            item->RemoveFromWorld();
            item->DeleteFromDB(trans);
            delete item;
        }
        return itemDest;
    }

    if (clone)
        item = item->CloneItem(count);
    else
        item->SetCount(count);

    if (item && slotId < GUILD_BANK_MAX_SLOTS)
    {
        item->SetGuidValue(ITEM_FIELD_CONTAINED, ObjectGuid::Empty);
        item->SetOwnerGUID(ObjectGuid::Empty);
        item->FSetState(ITEM_NEW);

        // Not in inventory and can be saved standalone
        item->SaveToDB(trans);

        // Must be done after item_instance entry exists
        tab->SetItem(trans, slotId, item);

        return item;
    }

    return NULL;
}

// Tries to reserve space for source item.
// If item in destination slot exists it must be the item of the same entry
// and stack must have enough space to take at least one item.
// Returns false if destination item specified and it cannot be used to reserve space.
bool Guild::BankMoveItemData::_ReserveSpace(uint8 slotId, Item* pItem, Item* pItemDest, uint32& count)
{
    uint32 requiredSpace = pItem->GetMaxStackCount();
    if (pItemDest)
    {
        // Make sure source and destination items match and destination item has space for more stacks.
        if (pItemDest->GetEntry() != pItem->GetEntry() || pItemDest->GetCount() >= pItem->GetMaxStackCount())
            return false;
        requiredSpace -= pItemDest->GetCount();
    }
    // Let's not be greedy, reserve only required space
    requiredSpace = std::min(requiredSpace, count);

    // Reserve space
    ItemPosCount pos(slotId, requiredSpace);
    if (!pos.isContainedIn(m_vec))
    {
        m_vec.push_back(pos);
        count -= requiredSpace;
    }
    return true;
}

void Guild::BankMoveItemData::CanStoreItemInTab(Item* pItem, uint8 skipSlotId, bool merge, uint32& count)
{
    for (uint8 slotId = 0; (slotId < GUILD_BANK_MAX_SLOTS) && (count > 0); ++slotId)
    {
        // Skip slot already processed in CanStore (when destination slot was specified)
        if (slotId == skipSlotId)
            continue;

        Item* pItemDest = m_pGuild->_GetItem(m_container, slotId);
        if (pItemDest == pItem)
            pItemDest = NULL;

        // If merge skip empty, if not merge skip non-empty
        if ((pItemDest != NULL) != merge)
            continue;

        _ReserveSpace(slotId, pItem, pItemDest, count);
    }
}

InventoryResult Guild::BankMoveItemData::CanStore(Item* pItem, bool swap)
{
    TC_LOG_DEBUG("guild.bank.item.store", "CanStore(), Guild: %u, Tab: %u, Slot: %u, Item: %u, Count: %u",
        m_pGuild->GetId(), m_container, m_slotId, pItem->GetEntry(), pItem->GetCount());

    uint32 count = pItem->GetCount();
    // Soulbound items cannot be moved
    if (pItem->IsSoulBound())
        return EQUIP_ERR_DROP_BOUND_ITEM;

    // Make sure destination bank tab exists
    if (m_container >= m_pGuild->_GetPurchasedTabsSize())
        return EQUIP_ERR_WRONG_BAG_TYPE;

    // Slot explicitely specified. Check it.
    if (m_slotId != NULL_SLOT)
    {
        Item* pItemDest = m_pGuild->_GetItem(m_container, m_slotId);
        // Ignore swapped item (this slot will be empty after move)
        if ((pItemDest == pItem) || swap)
            pItemDest = NULL;

        if (!_ReserveSpace(m_slotId, pItem, pItemDest, count))
            return EQUIP_ERR_CANT_STACK;

        if (count == 0)
            return EQUIP_ERR_OK;
    }

    // Slot was not specified or it has not enough space for all the items in stack
    // Search for stacks to merge with
    if (pItem->GetMaxStackCount() > 1)
    {
        CanStoreItemInTab(pItem, m_slotId, true, count);
        if (count == 0)
            return EQUIP_ERR_OK;
    }

    // Search free slot for item
    CanStoreItemInTab(pItem, m_slotId, false, count);
    if (count == 0)
        return EQUIP_ERR_OK;

    return EQUIP_ERR_BANK_FULL;
}

// Guild
#ifdef _MSC_VER
#pragma warning(disable:4355)
#endif
Guild::Guild():
    m_id(0), m_leaderGuid(), m_createdDate(0), m_accountsNumber(0),
    m_bankMoney(0), m_lastXPSave(0), m_lastAchievementSave(0),
    m_eventLog(NULL), m_newsLog(NULL), m_achievementMgr(this),
    _level(1), _experience(0), _todayExperience(0),
    _cashFlow(0), m_needSaveProgress(false), _completedChallenges(), _professionSpellsValid()
{
#ifdef _MSC_VER
#pragma warning(default:4355)
#endif
    memset(&m_bankEventLog, 0, (GUILD_BANK_MAX_TABS + 1) * sizeof(LogHolder*));
}

Guild::~Guild()
{
    SQLTransaction temp;
    _DeleteBankItems(temp);

    // Cleanup
    delete m_eventLog;
    m_eventLog = NULL;
    delete m_newsLog;
    m_newsLog = NULL;

    for (uint8 tabId = 0; tabId <= GUILD_BANK_MAX_TABS; ++tabId)
    {
        delete m_bankEventLog[tabId];
        m_bankEventLog[tabId] = NULL;
    }

    for (Members::iterator itr = m_members.begin(); itr != m_members.end(); ++itr)
    {
        delete itr->second;
        itr->second = NULL;
    }
}

// Creates new guild with default data and saves it to database.
bool Guild::Create(Player* pLeader, std::string const& name)
{
    // Check if guild with such name already exists
    if (sGuildMgr->GetGuildByName(name))
        return false;

    WorldSession* pLeaderSession = pLeader->GetSession();
    if (!pLeaderSession)
        return false;

    m_id = sGuildMgr->GenerateGuildId();
    m_leaderGuid = pLeader->GetGUID();
    m_name = name;
    m_info = "";
    m_motd = "No message set.";
    m_bankMoney = 0;
    m_createdDate = ::time(NULL);
    _level = 1;
    _experience = 0;
    _todayExperience = 0;
    _cashFlow = 0;
    _CreateLogHolders();
    for (uint8 i = 0; i < MAX_CHALLENGE_TYPES; ++i)
      _completedChallenges[i] = 0;

    for (uint8 i = 0; i < MAX_PROFESSIONS; ++i)
        _professionSpellsValid[i] = false;

    TC_LOG_DEBUG("guild.create", "Guild: %u [%s] for leader %s (%u)",
                 m_id, name.c_str(), pLeader->GetName().c_str(), m_leaderGuid.GetCounter());

    SQLTransaction trans = CharacterDatabase.BeginTransaction();

    uint8 index = 0;
    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_GUILD);
    stmt->setUInt32(  index, m_id);
    stmt->setString(++index, name);
    stmt->setUInt32(++index, m_leaderGuid.GetCounter());
    stmt->setString(++index, m_info);
    stmt->setString(++index, m_motd);
    stmt->setUInt64(++index, uint32(m_createdDate));
    stmt->setUInt32(++index, m_emblemInfo.GetStyle());
    stmt->setUInt32(++index, m_emblemInfo.GetColor());
    stmt->setUInt32(++index, m_emblemInfo.GetBorderStyle());
    stmt->setUInt32(++index, m_emblemInfo.GetBorderColor());
    stmt->setUInt32(++index, m_emblemInfo.GetBackgroundColor());
    stmt->setUInt64(++index, m_bankMoney);
    trans->Append(stmt);

    // Create default ranks
    _CreateDefaultGuildRanks(trans, pLeaderSession->GetSessionDbLocaleIndex());

    CharacterDatabase.DirectCommitTransaction(trans);

    // Add guildmaster
    bool ret = AddMember(m_leaderGuid, GUILD_RANK_GUILDMASTER);
    if (ret)
    {
        _BroadcastEvent(GE_FOUNDER, ObjectGuid::Empty);
        sScriptMgr->OnGuildCreate(this, pLeader, name);
    }

    return ret;
}

// Disbands guild and deletes all related data from database
void Guild::Disband()
{
    TC_LOG_DEBUG("guild.disband", "Guild: %u, (%s)", m_id, m_name.c_str());

    // Call scripts before guild data removed from database
    sScriptMgr->OnGuildDisband(this);

    _BroadcastEvent(GE_DISBANDED, ObjectGuid::Empty);
    // Remove all members
    while (!m_members.empty())
    {
        Members::const_iterator itr = m_members.begin();
        DeleteMember(itr->second->GetGUID(), true);
    }

    SQLTransaction trans = CharacterDatabase.BeginTransaction();

    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_GUILD);
    stmt->setUInt32(0, m_id);
    trans->Append(stmt);

    // Free bank tab used memory and delete items stored in them
    _DeleteBankItems(trans, true);

    CharacterDatabase.CommitTransaction(trans);

    sGuildFinderMgr->DeleteGuild(m_id);
    sGuildMgr->RemoveGuild(m_id);
}

void Guild::SaveToDB()
{
    TC_LOG_TRACE("guild.save", "Guild: %u (%s)", m_id, m_name.c_str());

    m_needSaveProgress = false;

    SQLTransaction trans = CharacterDatabase.BeginTransaction();

    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_GUILD_EXPERIENCE);
    stmt->setUInt32(0, GetLevel());
    stmt->setUInt64(1, GetExperience());
    stmt->setUInt64(2, GetTodayExperience());
    stmt->setUInt64(3, _cashFlow);
    stmt->setUInt64(4, _completedChallenges[1] + (_completedChallenges[2] << 8) + (_completedChallenges[3] << 16));
    stmt->setUInt32(5, GetId());
    trans->Append(stmt);

    m_achievementMgr.SaveToDB(trans);

    CharacterDatabase.CommitTransaction(trans);
}

void Guild::UpdateMemberData(Player* player, uint8 dataid, uint32 value)
{
    if (Member* member = GetMember(player->GetGUID()))
    {
        TC_LOG_TRACE("guild.member.updatedata", "Guild: %u, Member: %u (%s), Type: %u, Value: %u",
                     m_id, player->GetGUID().GetCounter(), player->GetName().c_str(), dataid, value);

        switch (dataid)
        {
            case GUILD_MEMBER_DATA_ZONEID:
                member->SetZoneId(value);
                break;
            case GUILD_MEMBER_DATA_ACHIEVEMENT_POINTS:
                member->SetAchievementPoints(value);
                break;
            case GUILD_MEMBER_DATA_LEVEL:
                member->SetLevel(value);
                break;
            case GUILD_MEMBER_DATA_PROFESSION_LEARNED:
                for (size_t i = 0; i < MAX_PRIMARY_PROFESSIONS; ++i)
                {
                    if (member->professionSkillId(i) == 0
                            || member->professionSkillId(i) == value)
                    {
                        uint32 const rank = player->GetPureMaxSkillValue(value) / 75;
                        member->setProfession(i, 1, value, rank);
                        break;
                    }
                }
                break;
            case GUILD_MEMBER_DATA_PROFESSION_UNLEARNED:
                for (size_t i = 0; i < MAX_PRIMARY_PROFESSIONS; ++i)
                {
                    if (member->professionSkillId(i) != value)
                        continue;
                    member->setProfession(i, 0, 0, 0);
                    break;
                }
                break;
            case GUILD_MEMBER_DATA_PROFESSION_SKILL_UPDATE:
                for (size_t i = 0; i < MAX_PRIMARY_PROFESSIONS; ++i)
                {
                    if (member->professionSkillId(i) != value)
                        continue;
                    uint32 const skillValue = player->GetBaseSkillValue(value);
                    uint32 const rank = member->professionRank(i);
                    member->setProfession(i, skillValue, value, rank);
                    break;
                }
                break;
            case GUILD_MEMBER_DATA_PROFESSION_SPELL_REMOVED:
            {
                GuildProfessionSpell const* spell = sGuildMgr->GetGuildProfessionSpell(value);
                if (!spell || spell->index == -1)
                    return;

                if (member->ModifyProfessionSpells(spell->skill, spell->index, false))
                    _professionSpellsValid[_GetSkillIdIndexForGuild(spell->skill)] = false;
                break;
            }
            case GUILD_MEMBER_DATA_PROFESSION_SPELL_ADDED:
            {
                GuildProfessionSpell const* spell = sGuildMgr->GetGuildProfessionSpell(value);
                if (!spell || spell->index == -1)
                    return;

                if (member->ModifyProfessionSpells(spell->skill, spell->index, true))
                    _professionSpellsValid[_GetSkillIdIndexForGuild(spell->skill)] = false;
                break;
            }
            case GUILD_MEMBER_DATA_PROFESSION_SPELL_UPDATE:
            {
                PlayerSpellMap const& spells = player->GetSpellMap();
                for (PlayerSpellMap::const_iterator itr = spells.begin(); itr != spells.end(); ++itr)
                {
                    GuildProfessionSpell const* spell = sGuildMgr->GetGuildProfessionSpell(value);
                    if (!spell || spell->index == -1)
                        continue;

                    member->ModifyProfessionSpells(spell->skill, spell->index, true);
                }

                for (size_t i = 0; i < MAX_PRIMARY_PROFESSIONS; ++i)
                {
                    if (uint32 skill = member->professionSkillId(i))
                        _professionSpellsValid[_GetSkillIdIndexForGuild(skill)] = false;
                }
            }
            break;
            default:
                TC_LOG_ERROR("guild.member.updatedata", "Guild: %u, Member: %u (%s), Type: %u, Value: %u (wrong Type)",
                             m_id, player->GetGUID().GetCounter(), player->GetName().c_str(), dataid, value);
                return;
        }
    }
}

void Guild::OnPlayerStatusChange(Player* player, uint32 flag, bool state)
{
    if (Member* member = GetMember(player->GetGUID()))
    {
        TC_LOG_TRACE("guild.member.onlinestatus", "Guild: %u, Member: %u (%s), Flag: %u, Add: %u",
                     m_id, member->GetGUID().GetCounter(), member->GetName().c_str(), flag, state);

        if (state)
            member->AddFlag(flag);
        else
            member->RemFlag(flag);
    }
}

bool Guild::SetName(std::string const& name)
{
    if (m_name == name || name.empty() || name.length() > 24 || sObjectMgr->IsReservedName(name) || !ObjectMgr::IsValidCharterName(name))
        return false;

    TC_LOG_TRACE("guild.name", "Guild: %u, OldName: %s, NewName: %s", m_id, m_name.c_str(), name.c_str());

    m_name = name;
    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_GUILD_NAME);
    stmt->setString(0, m_name);
    stmt->setUInt32(1, GetId());
    CharacterDatabase.Execute(stmt);

    ObjectGuid guid = GetGUID();
    WorldPacket data(SMSG_GUILD_RENAMED, 24 + 8 + 1);
    data.WriteBit(guid.bit(5));
    data.WriteBits(name.length(), 8);
    data.WriteBit(guid.bit(4));
    data.WriteBit(guid.bit(0));
    data.WriteBit(guid.bit(6));
    data.WriteBit(guid.bit(3));
    data.WriteBit(guid.bit(1));
    data.WriteBit(guid.bit(7));
    data.WriteBit(guid.bit(2));

    data.WriteByteSeq(guid.bit(3));
    data.WriteByteSeq(guid.bit(2));
    data.WriteByteSeq(guid.bit(7));
    data.WriteByteSeq(guid.bit(1));
    data.WriteByteSeq(guid.bit(0));
    data.WriteByteSeq(guid.bit(6));
    data.WriteString(name);
    data.WriteByteSeq(guid.bit(4));
    data.WriteByteSeq(guid.bit(5));

    BroadcastPacket(&data);
    return true;
}

void Guild::HandleRoster(WorldSession* session)
{
    ByteBuffer memberData(100);
    // Guess size
    WorldPacket data(SMSG_GUILD_ROSTER, 100);
    data.WriteBits(m_motd.length(), 11);
    data.WriteBits(m_members.size(), 18);

    for (Members::const_iterator itr = m_members.begin(); itr != m_members.end(); ++itr)
    {
        Member* member = itr->second;

        size_t pubNoteLength = member->GetPublicNote().length();
        size_t offNoteLength = member->GetOfficerNote().length();

        ObjectGuid guid = member->GetGUID();
        data.WriteBit(guid.bit(3));
        data.WriteBit(guid.bit(4));
        data.WriteBit(0); // Has Authenticator
        data.WriteBit(0); // Can Scroll of Ressurect
        data.WriteBits(pubNoteLength, 8);
        data.WriteBits(offNoteLength, 8);
        data.WriteBit(guid.bit(0));
        data.WriteBits(member->GetName().length(), 7);
        data.WriteBit(guid.bit(1));
        data.WriteBit(guid.bit(2));
        data.WriteBit(guid.bit(6));
        data.WriteBit(guid.bit(5));
        data.WriteBit(guid.bit(7));

        memberData << uint8(member->GetClass());
        memberData << uint32(member->GetTotalReputation());
        memberData.WriteByteSeq(guid.bit(0));
        memberData << uint64(member->GetWeekActivity());
        memberData << uint32(member->GetRankId());
        memberData << uint32(member->GetAchievementPoints());

        for (size_t i = 0; i < MAX_PRIMARY_PROFESSIONS; ++i)
        {
            memberData << uint32(member->professionRank(i));
            memberData << uint32(member->professionSkillValue(i));
            memberData << uint32(member->professionSkillId(i));
        }

        memberData.WriteByteSeq(guid.bit(2));
        memberData << uint8(member->GetFlags());
        memberData << uint32(member->GetZoneId());
        memberData << uint64(member->GetTotalActivity());
        memberData.WriteByteSeq(guid.bit(7));
        memberData << uint32(sWorld->getIntConfig(CONFIG_GUILD_WEEKLY_REP_CAP) - member->GetWeekReputation());

        if (pubNoteLength)
            memberData.WriteString(member->GetPublicNote());

        memberData.WriteByteSeq(guid.bit(3));
        memberData << uint8(member->GetLevel());
        memberData << int32(0);                                     // unk
        memberData.WriteByteSeq(guid.bit(5));
        memberData.WriteByteSeq(guid.bit(4));
        memberData << uint8(0);                                     // unk
        memberData.WriteByteSeq(guid.bit(1));
        memberData << float(member->IsOnline() ? 0.0f : float(::time(NULL) - member->GetLogoutTime()) / DAY);

        if (offNoteLength)
            memberData.WriteString(member->GetOfficerNote());

        memberData.WriteByteSeq(guid.bit(6));
        memberData.WriteString(member->GetName());
    }

    size_t infoLength = m_info.length();
    data.WriteBits(infoLength, 12);

    data.FlushBits();
    data.append(memberData);

    if (infoLength)
        data.WriteString(m_info);

    data.WriteString(m_motd);
    data << uint32(m_accountsNumber);
    data << uint32(sWorld->getIntConfig(CONFIG_GUILD_WEEKLY_REP_CAP));
    data.AppendPackedTime(m_createdDate);
    data << uint32(0);

    TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_ROSTER [%s] Guild: %u",
        session->GetPlayerInfo().c_str(), m_id);
    session->SendPacket(&data);
}

void Guild::HandleQuery(WorldSession* session)
{
    WorldPacket data(SMSG_GUILD_QUERY_RESPONSE, 8 * 32 + 200);      // Guess size

    data << uint64(GetGUID());
    data << m_name;

    // Rank name
    for (uint8 i = 0; i < GUILD_RANKS_MAX_COUNT; ++i)               // Always show 10 ranks
    {
        if (i < _GetRanksSize())
            data << m_ranks[i].GetName();
        else
            data << uint8(0);                                       // Empty string
    }

    // Rank order of creation
    for (uint8 i = 0; i < GUILD_RANKS_MAX_COUNT; ++i)
    {
        if (i < _GetRanksSize())
            data << uint32(i);
        else
            data << uint32(0);
    }

    // Rank order of "importance" (sorting by rights)
    for (uint8 i = 0; i < GUILD_RANKS_MAX_COUNT; ++i)
    {
        if (i < _GetRanksSize())
            data << uint32(m_ranks[i].GetId());
        else
            data << uint32(0);
    }

    m_emblemInfo.WritePacket(data);
    data << uint32(_GetRanksSize());                                // Number of ranks used

    session->SendPacket(&data);
    TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_QUERY_RESPONSE [%s] Guild: %u",
        session->GetPlayerInfo().c_str(), m_id);
}

void Guild::SendGuildRankInfo(WorldSession* session) const
{
    ByteBuffer rankData(100);
    WorldPacket data(SMSG_GUILD_RANK, 100);

    data.WriteBits(_GetRanksSize(), 18);

    for (uint8 i = 0; i < _GetRanksSize(); i++)
    {
        RankInfo const* rankInfo = GetRankInfo(i);
        if (!rankInfo)
            continue;

        data.WriteBits(rankInfo->GetName().length(), 7);

        rankData << uint32(rankInfo->GetId());

        for (uint8 j = 0; j < GUILD_BANK_MAX_TABS; ++j)
        {
            uint32 const rights = rankInfo->GetBankTabRights(j);

            rankData << uint32(rankInfo->GetBankTabSlotsPerDay(j))
                     << int32(rights == GUILD_BANK_RIGHT_FULL ? INT64_C(-1) : rights);
        }

        uint32 money = rankInfo->GetBankMoneyPerDay();
        if (money != GUILD_WITHDRAW_MONEY_UNLIMITED)
            money /= GOLD;

        rankData << uint32(money);
        rankData << uint32(rankInfo->GetRights());

        rankData.WriteString(rankInfo->GetName());
        rankData << uint32(i);
    }

    data.FlushBits();
    data.append(rankData);
    session->SendPacket(&data);
    TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_RANK [%s] Guild: %u",
        session->GetPlayerInfo().c_str(), m_id);
}

void Guild::HandleSetMOTD(WorldSession* session, std::string const& motd)
{
    if (m_motd == motd)
        return;

    // Player must have rights to set MOTD
    if (!_HasRankRight(session->GetPlayer(), GR_RIGHT_SETMOTD))
        SendCommandResult(session, GUILD_COMMAND_EDIT_MOTD, ERR_GUILD_PERMISSIONS);
    else
    {
        TC_LOG_TRACE("guild.motd", "Guild: %u, OldMOTD: %s, NewMOTD: %s", m_id, m_motd.c_str(), motd.c_str());

        m_motd = motd;

        sScriptMgr->OnGuildMOTDChanged(this, motd);

        PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_GUILD_MOTD);
        stmt->setString(0, motd);
        stmt->setUInt32(1, m_id);
        CharacterDatabase.Execute(stmt);

        _BroadcastEvent(GE_MOTD, ObjectGuid::Empty, motd.c_str());
    }
}

void Guild::HandleSetInfo(WorldSession* session, std::string const& info)
{
    if (m_info == info)
        return;

    // Player must have rights to set guild's info
    if (_HasRankRight(session->GetPlayer(), GR_RIGHT_MODIFY_GUILD_INFO))
    {
        TC_LOG_TRACE("guild.info", "Guild: %u, OldInfo: %s, NewInfo: %s", m_id, m_info.c_str(), info.c_str());

        m_info = info;

        sScriptMgr->OnGuildInfoChanged(this, info);

        PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_GUILD_INFO);
        stmt->setString(0, info);
        stmt->setUInt32(1, m_id);
        CharacterDatabase.Execute(stmt);
    }
}

void Guild::HandleSetEmblem(WorldSession* session, const EmblemInfo& emblemInfo)
{
    Player* player = session->GetPlayer();
    if (!_IsLeader(player))
        SendSaveEmblemResult(session, ERR_GUILDEMBLEM_NOTGUILDMASTER); // "Only guild leaders can create emblems."
    else if (!player->HasEnoughMoney(uint64(EMBLEM_PRICE)))
        SendSaveEmblemResult(session, ERR_GUILDEMBLEM_NOTENOUGHMONEY); // "You can't afford to do that."
    else
    {
        TC_LOG_TRACE("guild.emblem", "Guild: %u, Set Emblem", m_id);

        player->ModifyMoney(-int64(EMBLEM_PRICE));

        m_emblemInfo = emblemInfo;
        m_emblemInfo.SaveToDB(m_id);

        SendSaveEmblemResult(session, ERR_GUILDEMBLEM_SUCCESS); // "Guild Emblem saved."
        UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BUY_GUILD_TABARD, 1, 0, 0, NULL, player);

        HandleQuery(session);
    }
}

void Guild::HandleSetNewGuildMaster(WorldSession* session, std::string const& name)
{
    Player* player = session->GetPlayer();
    // Only the guild master can throne a new guild master
    if (!_IsLeader(player))
    {
        SendCommandResult(session, GUILD_COMMAND_CHANGE_LEADER, ERR_GUILD_PERMISSIONS);
        return;
    }

    // Old GM must be a guild member
    Member* oldGuildMaster = GetMember(player->GetGUID());
    Member* newGuildMaster = GetMember(name);

    if (!oldGuildMaster || !newGuildMaster || oldGuildMaster == newGuildMaster)
        return;

    TC_LOG_DEBUG("guild.guildmaster", "Guild: %u, OldGM: %s, NewGM: %s",
        m_id, oldGuildMaster->GetName().c_str(), newGuildMaster->GetName().c_str());
    _SetLeaderGUID(newGuildMaster);
    oldGuildMaster->ChangeRank(_GetRankIdByRankOrder(GUILD_RANK_OFFICER));
    _BroadcastEvent(GE_LEADER_CHANGED, ObjectGuid::Empty, player->GetName().c_str(), name.c_str());
}

void Guild::HandleSetBankTabInfo(WorldSession* /*session*/, uint8 tabId, std::string const& name, std::string const& icon)
{
    // TODO: Check if member has permission to change tab info
    // if (!_GetRankBankTabRights(rankId, tabId) & GUILD_BANK_RIGHT_UPDATE_TEXT)
    //     return; ??

    BankTab* tab = GetBankTab(tabId);
    if (!tab)
        return;

    char aux[2];
    sprintf(aux, "%u", tabId);

    tab->SetInfo(name, icon);
    _BroadcastEvent(GE_BANK_TAB_UPDATED, ObjectGuid::Empty, aux, name.c_str(), icon.c_str());
}

void Guild::HandleSetMemberNote(WorldSession* session, std::string const& note, ObjectGuid memberGuid, bool isPublic)
{
    // Player must have rights to set public/officer note
    if (!_HasRankRight(session->GetPlayer(), isPublic ? GR_RIGHT_EPNOTE : GR_RIGHT_EOFFNOTE))
        return;

    if (Member* member = GetMember(memberGuid))
    {
        if (isPublic)
            member->SetPublicNote(note);
        else
            member->SetOfficerNote(note);

        ObjectGuid guid = memberGuid;
        uint32 size = note.size();

        TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_MEMBER_UPDATE_NOTE [Broadcast]: Guild: %u, Target: %u, Note: %s, Public: %u",
            m_id, memberGuid.GetCounter(), note.c_str(), isPublic);
        WorldPacket data(SMSG_GUILD_MEMBER_UPDATE_NOTE, 11 + size);
        data.WriteBit(guid.bit(7));
        data.WriteBit(guid.bit(2));
        data.WriteBit(guid.bit(3));
        data.WriteBits(size, 8);
        data.WriteBit(guid.bit(5));
        data.WriteBit(guid.bit(0));
        data.WriteBit(guid.bit(6));
        data.WriteBit(guid.bit(4));
        data.WriteBit(isPublic);
        data.WriteBit(guid.bit(1));

        data.FlushBits();

        data.WriteByteSeq(guid.bit(3));
        data.WriteByteSeq(guid.bit(0));
        data.WriteByteSeq(guid.bit(2));
        data.WriteByteSeq(guid.bit(5));
        data << note;
        data.WriteByteSeq(guid.bit(7));
        data.WriteByteSeq(guid.bit(6));
        data.WriteByteSeq(guid.bit(1));
        data.WriteByteSeq(guid.bit(4));
        BroadcastPacket(&data);
    }
}

void Guild::HandleSetRankInfo(WorldSession* session, uint8 rankId, std::string const& name, uint32 rights, uint32 moneyPerDay, const GuildBankRightsAndSlotsVec& rightsAndSlots)
{
    // Only leader can modify ranks
    if (!_IsLeader(session->GetPlayer()))
    {
        SendCommandResult(session, GUILD_COMMAND_CHANGE_RANK, ERR_GUILD_PERMISSIONS);
        return;
    }

    RankInfo* rankInfo = GetRankInfo(rankId);
    if (!rankInfo)
        return;

    TC_LOG_DEBUG("guild.rank", "Guild: %u, Rank: %u, Name: '%s', Rights: 0x%08X, Money: %u",
        m_id, rankId, name.c_str(), rights, moneyPerDay);

    rankInfo->SetName(name);
    rankInfo->SetRights(rights);
    rankInfo->SetBankMoneyPerDay(moneyPerDay);

    for (GuildBankRightsAndSlotsVec::const_iterator itr = rightsAndSlots.begin(); itr != rightsAndSlots.end(); ++itr)
        if (itr->GetTabId() < _GetPurchasedTabsSize())
            rankInfo->SetBankTabSlotsAndRights(*itr, true);

    SendCommandResult(session, GUILD_COMMAND_CHANGE_RANK, ERR_GUILD_COMMAND_SUCCESS);

    rankId = _GetRankIdByRankOrder(rankId);
    char aux[2];
    sprintf(aux, "%u", rankId);
    _BroadcastEvent(GE_RANK_UPDATED, ObjectGuid::Empty, aux);
}

void Guild::HandleBuyBankTab(WorldSession* session, uint8 tabId, bool voucher)
{
    Player* player = session->GetPlayer();
    if (!player)
        return;

    Member const* member = GetMember(player->GetGUID());
    if (!member)
        return;

    if (_GetPurchasedTabsSize() >= GUILD_BANK_MAX_TABS)
        return;

    if (!voucher)
    {
        if (tabId != _GetPurchasedTabsSize())
            return;

        uint32 tabCost = _GetGuildBankTabPrice(tabId) * GOLD;
        if (!tabCost)
            return;

        if (!player->HasEnoughMoney(uint64(tabCost)))                   // Should not happen, this is checked by client
            return;

        player->ModifyMoney(-int64(tabCost));
    }
    else if (tabId - _GetPurchasedTabsSize() != GUILD_BANK_VOUCHER_OFFSET)
    {
        SendCommandResult(session, GUILD_COMMAND_VIEW_TAB, ERR_GUILD_BANK_VOUCHER_FAILED);
        return;
    }

    TC_LOG_DEBUG("guild.tab.buy", "Guild: %u, Tab: %u", m_id, tabId);

    _CreateNewBankTab();
    _BroadcastEvent(GE_BANK_TAB_PURCHASED, ObjectGuid::Empty);
    SendPermissions(session); /// Hack to force client to update permissions
    UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BUY_GUILD_BANK_SLOTS, tabId, 0, 0, NULL, player);
}

void Guild::HandleInviteMember(WorldSession* session, std::string const& name)
{
    if (GetMembersCount() >= MAX_MEMBERS)
    {
        // TODO: is there any error to be reported?
        return;
    }

    Player* invitee = sObjectAccessor->FindPlayerByName(name);
    if (!invitee)
    {
        SendCommandResult(session, GUILD_COMMAND_INVITE, ERR_GUILD_PLAYER_NOT_FOUND_S, name);
        return;
    }

    Player* player = session->GetPlayer();
    // Do not show invitations from ignored players
    if (invitee->GetSocial()->HasIgnore(player->GetGUID().GetCounter()))
        return;

    // Invited player has auto decline invitations
    if (invitee->HasFlag(PLAYER_FLAGS, PLAYER_FLAGS_AUTO_DECLINE_GUILD))
        return;

    if (!sWorld->getBoolConfig(CONFIG_ALLOW_TWO_SIDE_INTERACTION_GUILD) && invitee->GetTeam() != player->GetTeam())
    {
        SendCommandResult(session, GUILD_COMMAND_INVITE, ERR_GUILD_NOT_ALLIED, name);
        return;
    }

    // Invited player cannot be in another guild
    if (invitee->GetGuildId())
    {
        SendCommandResult(session, GUILD_COMMAND_INVITE, ERR_ALREADY_IN_GUILD_S, name);
        return;
    }

    // Invited player cannot be invited
    if (invitee->GetGuildIdInvited())
    {
        SendCommandResult(session, GUILD_COMMAND_INVITE, ERR_ALREADY_INVITED_TO_GUILD_S, name);
        return;
    }
    // Inviting player must have rights to invite
    if (!_HasRankRight(player, GR_RIGHT_INVITE))
    {
        SendCommandResult(session, GUILD_COMMAND_INVITE, ERR_GUILD_PERMISSIONS);
        return;
    }

    SendCommandResult(session, GUILD_COMMAND_INVITE, ERR_GUILD_COMMAND_SUCCESS, name);

    TC_LOG_DEBUG("guild.member.invite.send", "Guild: %u, Player %s invited %s to join his Guild",
        m_id, player->GetName().c_str(), name.c_str());

    invitee->SetGuildIdInvited(m_id);
    _LogEvent(GUILD_EVENT_LOG_INVITE_PLAYER, player->GetGUID().GetCounter(), invitee->GetGUID().GetCounter());

    WorldPacket data(SMSG_GUILD_INVITE, 100);
    data << uint32(GetLevel());
    data << uint32(m_emblemInfo.GetBorderStyle());
    data << uint32(m_emblemInfo.GetBorderColor());
    data << uint32(m_emblemInfo.GetStyle());
    data << uint32(m_emblemInfo.GetBackgroundColor());
    data << uint32(m_emblemInfo.GetColor());

    ObjectGuid oldGuildGuid;
    ObjectGuid newGuildGuid = GetGUID();
    std::string oldGuildName = "";

    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_OLD_GUILD_FROM_MEMBER_SAVED_DATA);
    stmt->setUInt32(0, invitee->GetGUID().GetCounter());
    if (PreparedQueryResult result = CharacterDatabase.Query(stmt))
    {
        Field* fields = result->Fetch();
        oldGuildGuid = ObjectGuid(HighGuid::Guild, fields[0].GetUInt32());
        oldGuildName = fields[1].GetString();
    }

    data.WriteBit(newGuildGuid.bit(3));
    data.WriteBit(newGuildGuid.bit(2));
    data.WriteBits(oldGuildName.size(), 8);
    data.WriteBit(newGuildGuid.bit(1));
    data.WriteBit(oldGuildGuid.bit(6));
    data.WriteBit(oldGuildGuid.bit(4));
    data.WriteBit(oldGuildGuid.bit(1));
    data.WriteBit(oldGuildGuid.bit(5));
    data.WriteBit(oldGuildGuid.bit(7));
    data.WriteBit(oldGuildGuid.bit(2));
    data.WriteBit(newGuildGuid.bit(7));
    data.WriteBit(newGuildGuid.bit(0));
    data.WriteBit(newGuildGuid.bit(6));
    data.WriteBits(m_name.size(), 8);
    data.WriteBit(oldGuildGuid.bit(3));
    data.WriteBit(oldGuildGuid.bit(0));
    data.WriteBit(newGuildGuid.bit(5));
    data.WriteBits(player->GetName().size(), 7);
    data.WriteBit(newGuildGuid.bit(4));

    data.FlushBits();

    data.WriteByteSeq(newGuildGuid.bit(1));
    data.WriteByteSeq(oldGuildGuid.bit(3));
    data.WriteByteSeq(newGuildGuid.bit(6));
    data.WriteByteSeq(oldGuildGuid.bit(2));
    data.WriteByteSeq(oldGuildGuid.bit(1));
    data.WriteByteSeq(newGuildGuid.bit(0));
    data.WriteString(oldGuildName);
    data.WriteByteSeq(newGuildGuid.bit(7));
    data.WriteByteSeq(newGuildGuid.bit(2));

    data.WriteString(player->GetName());

    data.WriteByteSeq(oldGuildGuid.bit(7));
    data.WriteByteSeq(oldGuildGuid.bit(6));
    data.WriteByteSeq(oldGuildGuid.bit(5));
    data.WriteByteSeq(oldGuildGuid.bit(0));
    data.WriteByteSeq(newGuildGuid.bit(4));

    data.WriteString(m_name);

    data.WriteByteSeq(newGuildGuid.bit(5));
    data.WriteByteSeq(newGuildGuid.bit(3));
    data.WriteByteSeq(oldGuildGuid.bit(4));
    invitee->SendDirectMessage(&data);
    TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_INVITE [%s] Guild: %u",
        invitee->GetName().c_str(), m_id);
}

void Guild::HandleAcceptMember(WorldSession* session)
{
    Player* player = session->GetPlayer();
    if (!sWorld->getBoolConfig(CONFIG_ALLOW_TWO_SIDE_INTERACTION_GUILD) &&
        player->GetTeam() != sObjectMgr->GetPlayerTeamByGUID(GetLeaderGUID()))
        return;

    TC_LOG_DEBUG("guild.member.invite.accept", "Guild: %u, member: %u (%s)",
        m_id, player->GetGUID().GetCounter(), player->GetName().c_str());

    AddMember(player->GetGUID());
}

void Guild::HandleLeaveMember(WorldSession* session)
{
    Player* player = session->GetPlayer();
    bool disband = false;

    // If leader is leaving
    if (_IsLeader(player))
    {
        if (m_members.size() > 1)
            // Leader cannot leave if he is not the last member
            SendCommandResult(session, GUILD_COMMAND_QUIT, ERR_GUILD_LEADER_LEAVE);
        else if (GetLevel() >= sWorld->getIntConfig(CONFIG_GUILD_UNDELETABLE_LEVEL))
            SendCommandResult(session, GUILD_COMMAND_QUIT, ERR_GUILD_UNDELETABLE_DUE_TO_LEVEL);
        else
        {
            // Guild is disbanded if leader leaves.
            Disband();
            disband = true;
        }
    }
    else
    {
        TC_LOG_DEBUG("guild.member.leave", "Guild: %u, member: %u (%s)",
            m_id, player->GetGUID().GetCounter(), player->GetName().c_str());

        DeleteMember(player->GetGUID(), false, false);

        _LogEvent(GUILD_EVENT_LOG_LEAVE_GUILD, player->GetGUID().GetCounter());
        _BroadcastEvent(GE_LEFT, player->GetGUID(), player->GetName().c_str());

        SendCommandResult(session, GUILD_COMMAND_QUIT, ERR_GUILD_COMMAND_SUCCESS, m_name);
    }

    sCalendarMgr->RemovePlayerGuildEventsAndSignups(player->GetGUID(), GetId());

    if (disband)
        delete this;
}

void Guild::HandleRemoveMember(WorldSession* session, ObjectGuid guid)
{
    Player* player = session->GetPlayer();

    // Player must have rights to remove members
    if (!_HasRankRight(player, GR_RIGHT_REMOVE))
        SendCommandResult(session, GUILD_COMMAND_REMOVE, ERR_GUILD_PERMISSIONS);
    else if (Member* member = GetMember(guid))
    {
        std::string name = member->GetName();

        // Guild masters cannot be removed
        if (member->IsRank(GUILD_RANK_GUILDMASTER))
            SendCommandResult(session, GUILD_COMMAND_REMOVE, ERR_GUILD_LEADER_LEAVE);
        // Do not allow to remove player with the same rank or higher
        else
        {
            Member const* memberMe = GetMember(player->GetGUID());
            if (!memberMe || _IsRankNotLower(member->GetRankId(), memberMe->GetRankId()))
                SendCommandResult(session, GUILD_COMMAND_REMOVE, ERR_GUILD_RANK_TOO_HIGH_S, name);
            else
            {
                TC_LOG_DEBUG("guild.member.remove", "Guild: %u, member: %u (%s)",
                    m_id, member->GetGUID().GetCounter(), member->GetName().c_str());

                // After call to DeleteMember pointer to member becomes invalid
                DeleteMember(guid, false, true);
                _LogEvent(GUILD_EVENT_LOG_UNINVITE_PLAYER, player->GetGUID().GetCounter(), guid.GetCounter());
                _BroadcastEvent(GE_REMOVED, ObjectGuid::Empty, name.c_str(), player->GetName().c_str());
                SendCommandResult(session, GUILD_COMMAND_REMOVE, ERR_GUILD_COMMAND_SUCCESS, name);
            }
        }
    }
}

void Guild::HandleUpdateMemberRank(WorldSession* session, ObjectGuid guid, bool demote)
{
    Player* player = session->GetPlayer();
    GuildCommandType type = demote ? GUILD_COMMAND_DEMOTE : GUILD_COMMAND_PROMOTE;
    // Player must have rights to promote
    if (!_HasRankRight(player, demote ? GR_RIGHT_DEMOTE : GR_RIGHT_PROMOTE))
        SendCommandResult(session, type, ERR_GUILD_PERMISSIONS);
    // Promoted player must be a member of guild
    else if (Member* member = GetMember(guid))
    {
        std::string name = member->GetName();
        // Player cannot promote himself
        if (member->IsSamePlayer(player->GetGUID()))
        {
            SendCommandResult(session, type, ERR_GUILD_NAME_INVALID);
            return;
        }

        Member const* memberMe = GetMember(player->GetGUID());
        uint8 targetRankId = _GetRankOrderByRankId(member->GetRankId());
        uint8 sourceRankId = _GetRankOrderByRankId(memberMe->GetRankId());
        uint32 newRankId = targetRankId;

        if (demote)
        {
            // Player can demote only lower rank members
            if (targetRankId >= sourceRankId)
            {
                SendCommandResult(session, type, ERR_GUILD_RANK_TOO_HIGH_S, name);
                return;
            }
            // Lowest rank cannot be demoted
            if (targetRankId == _GetLowestRankId())
            {
                SendCommandResult(session, type, ERR_GUILD_RANK_TOO_LOW_S, name);
                return;
            }
            ++newRankId;
        }
        else
        {
             // Allow to promote only to lower rank than member's rank
            if (targetRankId <= sourceRankId + 1)
            {
                SendCommandResult(session, type, ERR_GUILD_RANK_TOO_HIGH_S, name);
                return;
            }
            --newRankId;
        }

        std::string issuerName = player->GetName();
        std::string oldRankName = _GetRankName(targetRankId);
        std::string newRankName = _GetRankName(newRankId);

        TC_LOG_DEBUG("guild.member.rank.update", "Guild: %u, Issuer: %s, Action: %s, member: %s, "
            "oldRank: %s (order: %u), rank: %s (order: %u)",
            m_id, issuerName.c_str(), demote ? "demote" : "promote",
            name.c_str(), oldRankName.c_str(), targetRankId, newRankName.c_str(), newRankId);

        targetRankId = _GetRankIdByRankOrder(newRankId);
        member->ChangeRank(targetRankId);
        _LogEvent(demote ? GUILD_EVENT_LOG_DEMOTE_PLAYER : GUILD_EVENT_LOG_PROMOTE_PLAYER, player->GetGUID().GetCounter(), member->GetGUID().GetCounter(), targetRankId);
        _BroadcastEvent(demote ? GE_DEMOTION : GE_PROMOTION, ObjectGuid::Empty, issuerName.c_str(), name.c_str(), newRankName.c_str());
    }
}

void Guild::HandleSetMemberRank(WorldSession* session, ObjectGuid targetGuid, uint32 newRankId)
{
    Player* player = session->GetPlayer();
    ObjectGuid setterGuid = player->GetGUID();
    Member const* memberMe = GetMember(setterGuid);
    Member* member = GetMember(targetGuid);

    if (!member || !memberMe)
        return;

    GuildRankRights rights = GR_RIGHT_PROMOTE;
    GuildCommandType type = GUILD_COMMAND_PROMOTE;
    uint8 targetRankId = _GetRankOrderByRankId(member->GetRankId());
    uint8 sourceRankId = _GetRankOrderByRankId(memberMe->GetRankId());

    //std::string issuerName = player->GetName();
    //std::string oldRankName = _GetRankName(targetRankId);
    //std::string newRankName = _GetRankName(newRankId);
    TC_LOG_DEBUG("guild.member.rank.set", "Guild: %u, Action: %s, Issuer: %s (Rank: %s - Order: %u), "
        "Member: %s, OldRank: %s (Order: %u), Rank: %s (Order: %u)",
        m_id, newRankId > targetRankId ? "demote" : "promote",
        memberMe->GetName().c_str(), _GetRankName(sourceRankId).c_str(), sourceRankId,
        member->GetName().c_str(), _GetRankName(targetRankId).c_str(), targetRankId,
        _GetRankName(newRankId).c_str(), newRankId);

    if (newRankId > targetRankId)
    {
        rights = GR_RIGHT_DEMOTE;
        type = GUILD_COMMAND_DEMOTE;
    }

    if (!_HasRankRight(player, rights))
    {
        SendCommandResult(session, type, ERR_GUILD_PERMISSIONS);
        return;
    }

    // Player cannot promote himself
    if (member->IsSamePlayer(setterGuid))
    {
        SendCommandResult(session, type, ERR_GUILD_NAME_INVALID);
        return;
    }

    // probably wrong check
    if (targetRankId <= sourceRankId)
    {
        SendCommandResult(session, type, ERR_GUILD_RANK_TOO_HIGH_S, member->GetName());
        return;
    }

    if (newRankId > _GetLowestRankId())
    {
        SendCommandResult(session, type, ERR_GUILD_RANK_TOO_LOW_S, member->GetName());
        return;
    }
    
    // newRank cannot be lower than or equal to our current rank
    if (newRankId <= sourceRankId)
    {
        SendCommandResult(session, type, ERR_GUILD_RANK_TOO_HIGH_S, member->GetName());
        return;
    }

    targetRankId = _GetRankIdByRankOrder(newRankId);
    member->ChangeRank(targetRankId);
    SendGuildRanksUpdate(setterGuid, targetGuid, targetRankId, type == GUILD_COMMAND_PROMOTE);
}

void Guild::HandleAddNewRank(WorldSession* session, std::string const& name, bool fromOpcode /* = true */)
{
    uint8 size = _GetRanksSize();
    if (size >= GUILD_RANKS_MAX_COUNT)
        return;

    // Only leader can add new rank
    if (fromOpcode && !_IsLeader(session->GetPlayer()))
        return;

    if (_CreateRank(name, GR_RIGHT_GCHATLISTEN | GR_RIGHT_GCHATSPEAK))
    {
        TC_LOG_DEBUG("guild.rank.create", "Guild: %u, Rank: %s (Order: %u)", m_id, name.c_str(), ++size);
        SendCommandResult(session, GUILD_COMMAND_ADD_RANK, ERR_GUILD_COMMAND_SUCCESS);
        _BroadcastEvent(GE_RANK_CREATED, ObjectGuid::Empty);
    }
}

void Guild::HandleRemoveRank(WorldSession* session, uint8 rankOrderId, bool fromOpcode /* = true */)
{
    // Cannot remove rank if total count is minimum allowed by the client or is not leader
    uint8 size = _GetRanksSize();
    if (size <= GUILD_RANKS_MIN_COUNT || rankOrderId >= size)
        return;

    if (fromOpcode && !_IsLeader(session->GetPlayer()))
        return;

    uint8 rankId = _GetRankIdByRankOrder(rankOrderId);
    // Do not allow to delete a rank if there is any member in that rank
    for (Members::const_iterator itr = m_members.begin(); itr != m_members.end(); ++itr)
        if (itr->second->IsRank(rankId))
            return;

    TC_LOG_DEBUG("guild.rank.remove", "Guild: %u, Rank: %s (Order: %u)", m_id, m_ranks[rankOrderId].GetName().c_str(), rankOrderId);

    // Delete bank rights for rank
    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_GUILD_BANK_RIGHTS_FOR_RANK);
    stmt->setUInt32(0, m_id);
    stmt->setUInt8(1, rankId);
    CharacterDatabase.Execute(stmt);

    // Delete rank
    stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_GUILD_RANK);
    stmt->setUInt32(0, m_id);
    stmt->setUInt8(1, rankId);
    CharacterDatabase.Execute(stmt);

    m_ranks.erase(m_ranks.begin() + rankOrderId);

    // No need to reorder if we delete the last rank
    if (rankOrderId < --size)
    {
        // Reorder ranks
        PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_GUILD_RANK_ORDER);
        stmt->setUInt32(0, m_id);
        stmt->setUInt8(1, rankOrderId);
        CharacterDatabase.Execute(stmt);

        for (Ranks::iterator itr = m_ranks.begin() + rankOrderId; itr != m_ranks.end(); ++itr)
            itr->SetOrder(itr->GetOrder() - 1);
    }

    // Forces CMSG_GUILD_RANK_QUERY and CMSG_GUILD_ROSTER
    _BroadcastEvent(GE_RANK_DELETED, ObjectGuid::Empty, std::to_string(rankId).c_str());
}

void Guild::HandleMemberDepositMoney(WorldSession* session, uint64 amount, bool cashFlow /*=false*/)
{
    Player* player = session->GetPlayer();

    TC_LOG_DEBUG("guild.bank.money.deposit", "Guild: %u, Member: %u (%s), Money: %" PRIu64 ", CashFlow: %u",
        m_id, player->GetGUID().GetCounter(), player->GetName().c_str(), amount, cashFlow);

    // Call script after validation and before money transfer.
    sScriptMgr->OnGuildMemberDepositMoney(this, player, amount);

    SQLTransaction trans = CharacterDatabase.BeginTransaction();
    _ModifyBankMoney(trans, amount, true, cashFlow);
    if (!cashFlow)
    {
        player->ModifyMoney(-int64(amount));
        player->SaveGoldToDB(trans);
        _LogBankEvent(trans, GUILD_BANK_LOG_DEPOSIT_MONEY, uint8(0), player->GetGUID().GetCounter(), amount);
    }

    CharacterDatabase.CommitTransaction(trans);

    if (player->GetSession()->HasPermission(rbac::RBAC_PERM_LOG_GM_TRADE))
    {
        std::stringstream escapeCmd;
        escapeCmd << "Deposit gold: ";
        escapeCmd << amount;
        escapeCmd << " to guildid: ";
        escapeCmd << m_id;

        PreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_INS_GM_LOG);
        stmt->setUInt8(0, realmID);
        stmt->setUInt32(1, session->GetAccountId());
        stmt->setUInt32(2, player->GetGUID().GetCounter());
        stmt->setString(3, escapeCmd.str());
        stmt->setFloat(4, player->GetPositionX());
        stmt->setFloat(5, player->GetPositionY());
        stmt->setFloat(6, player->GetPositionZ());
        stmt->setUInt16(7, player->GetMapId());
        stmt->setUInt16(8, player->GetZoneId());
        stmt->setUInt16(9, player->GetAreaId());
        stmt->setUInt8(10, 0);
        stmt->setUInt32(11, 0);
        LoginDatabase.Execute(stmt);
    }
}

bool Guild::HandleMemberWithdrawMoney(WorldSession* session, uint64 amount, bool repair)
{
    // clamp amount to MAX_MONEY_AMOUNT, Players can't hold more than that anyway
    amount = std::min(amount, uint64(MAX_MONEY_AMOUNT));

    if (m_bankMoney < amount)                               // Not enough money in bank
        return false;

    Player* player = session->GetPlayer();

    Member* member = GetMember(player->GetGUID());
    if (!member)
        return false;

    if (uint64(_GetMemberRemainingMoney(member)) < amount)   // Check if we have enough slot/money today
        return false;

    TC_LOG_DEBUG("guild.bank.money.withdraw", "Guild: %u, Member: %u (%s), Money: %" PRIu64 ", Repair: %u",
        m_id, player->GetGUID().GetCounter(), player->GetName().c_str(), amount, repair);

    // Call script after validation and before money transfer.
    sScriptMgr->OnGuildMemberWitdrawMoney(this, player, amount, repair);

    SQLTransaction trans = CharacterDatabase.BeginTransaction();
    // Add money to player (if required)
    if (!repair)
    {
        if (!player->ModifyMoney(amount))
            return false;

        player->SaveGoldToDB(trans);
    }
    else
        UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_SPENT_GOLD_GUILD_REPAIRS, amount, 0, 0, NULL, player);

    // Update remaining money amount
    member->UpdateBankWithdrawValue(trans, GUILD_BANK_MAX_TABS, amount);
    // Remove money from bank
    _ModifyBankMoney(trans, amount);

    // Log guild bank event
    _LogBankEvent(trans, repair ? GUILD_BANK_LOG_REPAIR_MONEY : GUILD_BANK_LOG_WITHDRAW_MONEY, uint8(0), player->GetGUID().GetCounter(), amount);
    CharacterDatabase.CommitTransaction(trans);

    return true;
}

void Guild::HandleMemberLogout(WorldSession* session)
{
    Player* player = session->GetPlayer();

    TC_LOG_DEBUG("guild.member.logout", "Guild: %u, Member: %u (%s)",
        m_id, player->GetGUID().GetCounter(), player->GetName().c_str());

    if (Member* member = GetMember(player->GetGUID()))
    {
        member->SetStats(player);
        member->UpdateLogoutTime();
        member->ResetFlags();
    }
    _BroadcastEvent(GE_SIGNED_OFF, player->GetGUID(), player->GetName().c_str());
}

void Guild::HandleDisband(WorldSession* session)
{
    // Only leader can disband guild
    if (_IsLeader(session->GetPlayer()))
    {
        Disband();
        delete this;
    }
}

void Guild::HandleGuildPartyRequest(WorldSession* session)
{
    Player* player = session->GetPlayer();
    Group* group = player->GetGroup();

    // Make sure player is a member of the guild and that he is in a group.
    if (!IsMember(player->GetGUID()) || !group)
        return;

    float  multiplier = 0.0f;
    Map* map = player->GetMap();
    uint32 required = Group::GetRequiredMembersToBeGuildGroup(map);
    uint32 present = group->GetNumberOfGuildMembers(player->GetGuildId(), player->GetMapId(), player->GetInstanceId());
    if (map->IsDungeon())
    {
        if (present >= required)
            multiplier = 0.5f * (present - required + 1);
    }
    else
        multiplier = 1.0f;

    TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_PARTY_STATE_RESPONSE [%s]: Guild: %u required: %u present: %u multiplier: %f",
        player->GetSession()->GetPlayerInfo().c_str(), m_id, required, present, multiplier);

    WorldPacket data(SMSG_GUILD_PARTY_STATE_RESPONSE, 13);
    data.WriteBit(required && present >= required); // Is guild group
    data.FlushBits();
    data << float(multiplier);                             // Guild XP multiplier
    data << uint32(present);                               // Current guild members
    data << uint32(required);                              // Needed guild members

    session->SendPacket(&data);
}

void Guild::SendEventLog(WorldSession* session) const
{
    WorldPacket data(SMSG_GUILD_EVENT_LOG_QUERY_RESULT, 1 + m_eventLog->GetSize() * (1 + 8 + 4));
    m_eventLog->WritePacket(data);
    session->SendPacket(&data);
    TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_EVENT_LOG_QUERY_RESULT [%s] Guild: %u",
        session->GetPlayerInfo().c_str(), m_id);
}

void Guild::SendNewsUpdate(WorldSession* session) const
{
    uint32 size = m_newsLog->GetSize();
    GuildLog* logs = m_newsLog->GetGuildLog();

    if (!logs)
        return;

    WorldPacket data(SMSG_GUILD_NEWS_UPDATE, (21 + size * (26 + 8)) / 8 + (8 + 6 * 4) * size);
    data.WriteBits(size, 21);

    for (GuildLog::const_iterator itr = logs->begin(); itr != logs->end(); ++itr)
    {
        data.WriteBits(0, 26); // Not yet implemented used for guild achievements
        ObjectGuid guid(HighGuid::Player, ((NewsLogEntry*)(*itr))->GetPlayerGuid());

        data.WriteBit(guid.bit(7));
        data.WriteBit(guid.bit(0));
        data.WriteBit(guid.bit(6));
        data.WriteBit(guid.bit(5));
        data.WriteBit(guid.bit(4));
        data.WriteBit(guid.bit(3));
        data.WriteBit(guid.bit(1));
        data.WriteBit(guid.bit(2));
    }

    data.FlushBits();

    for (GuildLog::const_iterator itr = logs->begin(); itr != logs->end(); ++itr)
    {
        NewsLogEntry* news = (NewsLogEntry*)(*itr);
        ObjectGuid guid(HighGuid::Player, news->GetPlayerGuid());
        data.WriteByteSeq(guid.bit(5));

        data << uint32(news->GetFlags());   // 1 sticky
        data << uint32(news->GetValue());
        data << uint32(0);

        data.WriteByteSeq(guid.bit(7));
        data.WriteByteSeq(guid.bit(6));
        data.WriteByteSeq(guid.bit(2));
        data.WriteByteSeq(guid.bit(3));
        data.WriteByteSeq(guid.bit(0));
        data.WriteByteSeq(guid.bit(4));
        data.WriteByteSeq(guid.bit(1));

        data << uint32(news->GetGUID());
        data << uint32(news->GetType());
        data.AppendPackedTime(news->GetTimestamp());
    }

    session->SendPacket(&data);
    TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_NEWS_UPDATE [%s] Guild: %u",
        session->GetPlayerInfo().c_str(), m_id);
}

void Guild::SendBankLog(WorldSession* session, uint8 tabId) const
{
    // GUILD_BANK_MAX_TABS send by client for money log
    if (tabId < _GetPurchasedTabsSize() || tabId == GUILD_BANK_MAX_TABS)
    {
        bool hasCashFlow = GetLevel() >= 5 && tabId == GUILD_BANK_MAX_TABS;
        LogHolder const* log = m_bankEventLog[tabId];
        WorldPacket data(SMSG_GUILD_BANK_LOG_QUERY_RESULT, log->GetSize() * (4 * 4 + 1) + 1 + 1);
        data.WriteBit(hasCashFlow);
        log->WritePacket(data);
        data << uint32(tabId);
        if (hasCashFlow)
            data << uint64(_cashFlow);
        session->SendPacket(&data);
        TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_BANK_LOG_QUERY_RESULT [%s] Guild: %u, TabId: %u",
            session->GetPlayerInfo().c_str(), m_id, tabId);
    }
}

void Guild::SendBankTabText(WorldSession* session, uint8 tabId) const
{
    if (BankTab const* tab = GetBankTab(tabId))
        tab->SendText(this, session);
}

void Guild::SendPermissions(WorldSession* session) const
{
    Member const* member = GetMember(session->GetPlayer()->GetGUID());
    if (!member)
        return;

    uint8 rankId = _GetRankOrderByRankId(member->GetRankId());

    WorldPacket data(SMSG_GUILD_PERMISSIONS_QUERY_RESULTS, 4 * 15 + 1);
    data << uint32(rankId);
    data << uint32(_GetPurchasedTabsSize());
    data << uint32(_GetRankRights(rankId));
    data << uint32(_GetMemberRemainingMoney(member));
    data.WriteBits(GUILD_BANK_MAX_TABS, 23);
    for (uint8 tabId = 0; tabId < GUILD_BANK_MAX_TABS; ++tabId)
    {
        data << uint32(_GetRankBankTabRights(rankId, tabId));
        data << uint32(_GetMemberRemainingSlots(member, tabId));
    }

    session->SendPacket(&data);
    TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_PERMISSIONS_QUERY_RESULTS [%s] Guild: %u, Rank: %u",
        session->GetPlayerInfo().c_str(), m_id, rankId);
}

void Guild::SendMoneyInfo(WorldSession* session) const
{
    Member const* member = GetMember(session->GetPlayer()->GetGUID());
    if (!member)
        return;

    uint32 amount = _GetMemberRemainingMoney(member);
    WorldPacket data(SMSG_GUILD_BANK_MONEY_WITHDRAWN, 8);
    data << int64(amount == GUILD_WITHDRAW_MONEY_UNLIMITED ? INT64_C(-1) : amount);
    session->SendPacket(&data);
    TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_BANK_MONEY_WITHDRAWN [%s] Guild: %u, Money: %u",
        session->GetPlayerInfo().c_str(), m_id, amount);
}

void Guild::SendLoginInfo(WorldSession* session)
{
    Player* player = session->GetPlayer();
    Member* member = GetMember(player->GetGUID());
    if (!member)
        return;

    /*
        Login sequence:
          SMSG_GUILD_EVENT - GE_MOTD
          SMSG_GUILD_RANK
          SMSG_GUILD_EVENT - GE_SIGNED_ON
          -- learn perks
          SMSG_GUILD_REPUTATION_WEEKLY_CAP
          SMSG_GUILD_ACHIEVEMENT_DATA
          SMSG_GUILD_MEMBER_DAILY_RESET // bank withdrawal reset
    */

    WorldPacket data(SMSG_GUILD_EVENT, 1 + 1 + m_motd.size() + 1);
    data << uint8(GE_MOTD);
    data << uint8(1);
    data << m_motd;
    session->SendPacket(&data);

    TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_EVENT [%s] Guild: %u, MOTD",
        session->GetPlayerInfo().c_str(), m_id);

    SendGuildRankInfo(session);
    _BroadcastEvent(GE_SIGNED_ON, player->GetGUID(), player->GetName().c_str());

    // Send to self separately, player is not in world yet and is not found by _BroadcastEvent
    data.Initialize(SMSG_GUILD_EVENT, 1 + 1 + player->GetName().size() + 8);
    data << uint8(GE_SIGNED_ON);
    data << uint8(1);
    data << player->GetName();
    data << uint64(player->GetGUID());
    session->SendPacket(&data);

    data.Initialize(SMSG_GUILD_MEMBER_DAILY_RESET, 0);  // tells the client to request bank withdrawal limit
    session->SendPacket(&data);

    if (!sWorld->getBoolConfig(CONFIG_GUILD_LEVELING_ENABLED))
        return;

    for (uint32 i = 0; i < sGuildPerkSpellsStore.GetNumRows(); ++i)
        if (GuildPerkSpellsEntry const* entry = sGuildPerkSpellsStore.LookupEntry(i))
            if (entry->Level <= GetLevel())
                player->learnSpell(entry->SpellId, true);

    SendGuildReputationWeeklyCap(session, member->GetWeekReputation());

    m_achievementMgr.SendAllAchievementData(player);

    member->SetStats(player);
    member->AddFlag(GUILDMEMBER_STATUS_ONLINE);
}

// Loading methods
bool Guild::LoadFromDB(Field* fields)
{
    m_id            = fields[0].GetUInt32();
    m_name          = fields[1].GetString();
    m_leaderGuid    = ObjectGuid(HighGuid::Player, fields[2].GetUInt32());
    m_emblemInfo.LoadFromDB(fields);
    m_info          = fields[8].GetString();
    m_motd          = fields[9].GetString();
    m_createdDate   = time_t(fields[10].GetUInt32());
    m_bankMoney     = fields[11].GetUInt64();
    _level          = fields[12].GetUInt32();
    _experience     = fields[13].GetUInt64();
    _todayExperience = fields[14].GetUInt64();
    _cashFlow       = fields[15].GetUInt64();
    uint32 challenges = fields[16].GetUInt32();
    _completedChallenges[0] = 0;
    _completedChallenges[1] = challenges & 0x000000FF;
    _completedChallenges[2] = (challenges & 0x0000FF00) >> 8;
    _completedChallenges[3] = (challenges & 0x00FF0000) >> 16;

    uint8 purchasedTabs = uint8(fields[17].GetUInt64());
    if (purchasedTabs > GUILD_BANK_MAX_TABS)
        purchasedTabs = GUILD_BANK_MAX_TABS;

    m_bankTabs.resize(purchasedTabs);
    for (uint8 i = 0; i < purchasedTabs; ++i)
        m_bankTabs[i] = new BankTab(m_id, i);

    if (_level == 0)
        _level = 1;

    _CreateLogHolders();
    return true;
}

void Guild::LoadRankFromDB(Field* fields)
{
    RankInfo rankInfo(m_id);

    rankInfo.LoadFromDB(fields);

    m_ranks.push_back(rankInfo);
}

bool Guild::LoadMemberFromDB(Field* fields)
{
    uint32 lowguid = fields[1].GetUInt32();
    Member *member = new Member(m_id, ObjectGuid(HighGuid::Player, lowguid), fields[2].GetUInt8());
    if (!member->LoadFromDB(fields))
    {
        _DeleteMemberFromDB(lowguid);
        delete member;
        return false;
    }
    m_members[lowguid] = member;
    if (uint64 activity = member->GetWeekActivity())
        CanAddXPToGuild(member->GetGUID(), activity); // Update top 20 week xp
    return true;
}

void Guild::LoadBankRightFromDB(Field* fields)
{
    uint8 tabId = fields[1].GetUInt8();
    if (tabId >= _GetPurchasedTabsSize())
        return;

    GuildBankRightsAndSlots rightsAndSlots(tabId, fields[3].GetUInt8(), fields[4].GetUInt32());

    uint8 const rankId = _GetRankOrderByRankId(fields[2].GetUInt8());
    if (RankInfo* rankInfo = GetRankInfo(rankId))
        rankInfo->SetBankTabSlotsAndRights(rightsAndSlots, false);
}

bool Guild::LoadEventLogFromDB(Field* fields)
{
    if (m_eventLog->CanInsert())
    {
        m_eventLog->LoadEvent(new EventLogEntry(
            m_id,                                       // guild id
            fields[1].GetUInt32(),                      // guid
            time_t(fields[6].GetUInt32()),              // timestamp
            GuildEventLogTypes(fields[2].GetUInt8()),   // event type
            fields[3].GetUInt32(),                      // player guid 1
            fields[4].GetUInt32(),                      // player guid 2
            fields[5].GetUInt8()));                     // rank
        return true;
    }
    return false;
}

bool Guild::LoadBankEventLogFromDB(Field* fields)
{
    uint8 dbTabId = fields[1].GetUInt8();
    bool isMoneyTab = (dbTabId == GUILD_BANK_MONEY_LOGS_TAB);
    if (dbTabId < _GetPurchasedTabsSize() || isMoneyTab)
    {
        uint8 tabId = isMoneyTab ? uint8(GUILD_BANK_MAX_TABS) : dbTabId;
        LogHolder* pLog = m_bankEventLog[tabId];
        if (pLog->CanInsert())
        {
            uint32 guid = fields[2].GetUInt32();
            GuildBankEventLogTypes eventType = GuildBankEventLogTypes(fields[3].GetUInt8());
            if (BankEventLogEntry::IsMoneyEvent(eventType))
            {
                if (!isMoneyTab)
                {
                    TC_LOG_ERROR("guild.bank.log", "Guild: %u, MoneyEvent(LogGuid: %u) does not belong to money tab (%u), ignoring...", m_id, guid, dbTabId);
                    return false;
                }
            }
            else if (isMoneyTab)
            {
                TC_LOG_ERROR("guild.bank.log", "Guild: %u, non-money event (LogGuid: %u) belongs to money tab, ignoring...", m_id, guid);
                return false;
            }
            pLog->LoadEvent(new BankEventLogEntry(
                m_id,                                   // guild id
                guid,                                   // guid
                time_t(fields[8].GetUInt32()),          // timestamp
                dbTabId,                                // tab id
                eventType,                              // event type
                fields[4].GetUInt32(),                  // player guid
                fields[5].GetUInt64(),                  // item or money
                fields[6].GetUInt16(),                  // itam stack count
                fields[7].GetUInt8()));                 // dest tab id
        }
    }
    return true;
}

void Guild::LoadGuildNewsLogFromDB(Field* fields)
{
    if (!m_newsLog->CanInsert())
        return;

    m_newsLog->LoadEvent(new NewsLogEntry(
    m_id,                                       // guild id
    fields[1].GetUInt32(),                      // guid
    fields[6].GetUInt32(),                      // timestamp //64 bits?
    GuildNews(fields[2].GetUInt8()),            // type
    ObjectGuid(HighGuid::Player, fields[3].GetUInt32()),                      // player guid
    fields[4].GetUInt32(),                      // Flags
    fields[5].GetUInt32()));                    // value
}

void Guild::LoadBankTabFromDB(Field* fields)
{
    uint8 tabId = fields[1].GetUInt8();
    if (tabId >= _GetPurchasedTabsSize())
        TC_LOG_ERROR("guild.tab.loading", "Guild: %u, Invalid tab (tabId: %u) in guild bank, skipped.", m_id, tabId);
    else
        m_bankTabs[tabId]->LoadFromDB(fields);
}

bool Guild::LoadBankItemFromDB(Field* fields)
{
    uint8 tabId = fields[10].GetUInt8();
    if (tabId >= _GetPurchasedTabsSize())
    {
        TC_LOG_ERROR("guild.bank.item.loading", "Guild: %u, Invalid tab for item (GUID: %u, id: %u) in guild bank, skipped.",
            m_id, fields[12].GetUInt32(), fields[13].GetUInt32());
        return false;
    }
    return m_bankTabs[tabId]->LoadItemFromDB(fields);
}

// Validates guild data loaded from database. Returns false if guild should be deleted.
bool Guild::Validate(bool fromCommand)
{
    // Validate ranks data
    // GUILD RANKS represent a sequence starting from 0 = GUILD_MASTER (ALL PRIVILEGES) to max 9 (lowest privileges).
    // The lower rank id is considered higher rank - so promotion does rank-- and demotion does rank++
    // Between ranks in sequence cannot be gaps - so 0, 1, 2, 4 is impossible
    // Min ranks count is 2 and max is 10.
    bool broken_ranks = false;

    uint8 size = _GetRanksSize();
    if (size < GUILD_RANKS_MIN_COUNT || size > GUILD_RANKS_MAX_COUNT)
    {
        TC_LOG_ERROR("guild.validate", "Guild %u has invalid number of ranks, creating new...", m_id);
        broken_ranks = true;
    }
    else
    {
        uint8 tabSize = _GetPurchasedTabsSize();
        SQLTransaction trans = CharacterDatabase.BeginTransaction();
        for (uint8 rankId = 0; rankId < size; ++rankId)
        {
            RankInfo* rankInfo = GetRankInfo(rankId);
            if (rankInfo->GetId() == GUILD_RANK_NONE || (rankId == 0 && rankInfo->GetId() != GUILD_RANK_GUILDMASTER) || rankId != rankInfo->GetOrder())
            {
                TC_LOG_ERROR("guild.validate", "Guild %u has broken rank id %u (Order: %u), creating default set of ranks...", m_id, rankInfo->GetId(), rankId);
                broken_ranks = true;
                break;
            }

            rankInfo->CreateMissingTabsIfNeeded(tabSize, trans, true);
        }
        CharacterDatabase.CommitTransaction(trans);
    }

    if (broken_ranks)
    {
        m_ranks.clear();
        _CreateDefaultGuildRanks(DEFAULT_LOCALE_ID);
    }

    // Validate members' data
    uint8 i = 0;
    typedef std::map<uint8, uint8> ranksByIdContainer;
    ranksByIdContainer ranks;
    for (Ranks::const_iterator itr = m_ranks.begin(); itr != m_ranks.end(); ++itr, ++i)
        ranks[itr->GetId()] = i;

    uint8 lowestRankId = _GetRankIdByRankOrder(_GetLowestRankId());
    for (Members::iterator itr = m_members.begin(); itr != m_members.end(); ++itr)
    {
        uint8 rank = itr->second->GetRankId();
        if (ranks.find(rank) == ranks.end())
        {
            TC_LOG_ERROR("guild.validate", "Guild: %u, Member: %u (%s), Wrong rank %u, changed to %u",
                m_id, itr->second->GetGUID().GetCounter(), itr->second->GetName().c_str(), rank, lowestRankId);
            itr->second->ChangeRank(lowestRankId);
        }
    }

    // Repair the structure of the guild.
    // If the guildmaster doesn't exist or isn't member of the guild
    // attempt to promote another member.
    if (Member* leader = GetMember(m_leaderGuid))
    {
        if (!leader->IsRank(GUILD_RANK_GUILDMASTER))
        {
            TC_LOG_ERROR("guild.validate", "Guild: %u, Leader: %u (%s), wrong RankId: %u, marked as Guild Master",
                m_id, leader->GetGUID().GetCounter(), leader->GetName().c_str(), leader->GetRankId());

            leader->ChangeRank(GUILD_RANK_GUILDMASTER);
        }
    }
    else
    {
        TC_LOG_ERROR("guild.validate", "Guild: %u, Leader: %u is not member", m_id, m_leaderGuid.GetCounter());

        DeleteMember(m_leaderGuid);
        if (m_members.empty())
        {
            Disband();
            return false;
        }
    }

    _UpdateAccountsNumber();

    if (broken_ranks && fromCommand) // Force clients to ask for permissions by sending fake Create rank event
        _BroadcastEvent(GE_RANK_CREATED, ObjectGuid::Empty);

    return true;
}

// Broadcasts
void Guild::BroadcastToGuild(WorldSession* session, bool officerOnly, std::string const& msg, uint32 language) const
{
    if (session && session->GetPlayer() && _HasRankRight(session->GetPlayer(), officerOnly ? GR_RIGHT_OFFCHATSPEAK : GR_RIGHT_GCHATSPEAK))
    {
        WorldPacket data;
        ChatHandler::FillMessageData(&data, session, officerOnly ? CHAT_MSG_OFFICER : CHAT_MSG_GUILD, language, NULL, ObjectGuid::Empty, msg.c_str(), NULL);
        for (Members::const_iterator itr = m_members.begin(); itr != m_members.end(); ++itr)
            if (Player* player = itr->second->FindPlayer())
                if (player->GetSession() && _HasRankRight(player, officerOnly ? GR_RIGHT_OFFCHATLISTEN : GR_RIGHT_GCHATLISTEN) &&
                    !player->GetSocial()->HasIgnore(session->GetPlayer()->GetGUID().GetCounter()))
                    player->SendDirectMessage(&data);
    }
}

void Guild::BroadcastAddonToGuild(WorldSession* session, bool officerOnly, std::string const& msg, std::string const& prefix) const
{
    if (session && session->GetPlayer() && _HasRankRight(session->GetPlayer(), officerOnly ? GR_RIGHT_OFFCHATSPEAK : GR_RIGHT_GCHATSPEAK))
    {
        WorldPacket data;
        ChatHandler::FillMessageData(&data, session, officerOnly ? CHAT_MSG_OFFICER : CHAT_MSG_GUILD, uint32(CHAT_MSG_ADDON), NULL, ObjectGuid::Empty, msg.c_str(), NULL, prefix.c_str());
        for (Members::const_iterator itr = m_members.begin(); itr != m_members.end(); ++itr)
            if (Player* player = itr->second->FindPlayer())
                if (player->GetSession() && _HasRankRight(player, officerOnly ? GR_RIGHT_OFFCHATLISTEN : GR_RIGHT_GCHATLISTEN) &&
                    !player->GetSocial()->HasIgnore(session->GetPlayer()->GetGUID().GetCounter()) &&
                    player->GetSession()->IsAddonRegistered(prefix))
                        player->SendDirectMessage(&data);
    }
}

void Guild::BroadcastPacketToRank(WorldPacket* packet, uint8 rankId) const
{
    for (Members::const_iterator itr = m_members.begin(); itr != m_members.end(); ++itr)
        if (itr->second->IsRank(rankId))
            if (Player* player = itr->second->FindPlayer())
                player->SendDirectMessage(packet);
}

void Guild::BroadcastPacket(WorldPacket* packet) const
{
    for (Members::const_iterator itr = m_members.begin(); itr != m_members.end(); ++itr)
        if (Player* player = itr->second->FindPlayer())
            player->SendDirectMessage(packet);
}

void Guild::MassInviteToEvent(WorldSession* session, uint32 minLevel, uint32 maxLevel, uint32 minRank)
{
    TC_LOG_DEBUG("guild.calendar.invite", "Guild: %u, MinLevel: %u, MaxLevel: %u, MinRank: %u",
        m_id, minLevel, maxLevel, minRank);

    uint32 count = 0;

    WorldPacket data(SMSG_CALENDAR_FILTER_GUILD);
    data << uint32(count); // count placeholder

    for (Members::const_iterator itr = m_members.begin(); itr != m_members.end(); ++itr)
    {
        // not sure if needed, maybe client checks it as well
        if (count >= CALENDAR_MAX_INVITES)
        {
            if (Player* player = session->GetPlayer())
                sCalendarMgr->SendCalendarCommandResult(player->GetGUID(), CALENDAR_ERROR_INVITES_EXCEEDED);
            return;
        }

        Member* member = itr->second;
        uint32 level = Player::GetLevelFromDB(member->GetGUID());

        if (member->GetGUID() != session->GetPlayer()->GetGUID() && level >= minLevel && level <= maxLevel && _IsRankNotLower(member->GetRankId(), minRank))
        {
            data << member->GetGUID().WriteAsPacked();
            data << uint8(0); // unk
            ++count;
        }
    }

    data.put<uint32>(0, count);

    TC_LOG_DEBUG("guild.network.server", "SMSG_CALENDAR_FILTER_GUILD [%s] Guild: %u",
        session->GetPlayerInfo().c_str(), m_id);

    session->SendPacket(&data);
}

// Members handling
bool Guild::AddMember(ObjectGuid guid, uint8 rankId)
{
    Player* player = ObjectAccessor::FindPlayer(guid);
    // Player cannot be in guild
    if (player)
    {
        if (player->GetGuildId() != 0)
            return false;
    }
    else if (Player::GetGuildIdFromDB(guid) != 0)
        return false;

    // Remove all player signs from another petitions
    // This will prevent attempt to join many guilds and corrupt guild data integrity
    Player::RemovePetitionsAndSigns(guid);

    uint32 lowguid = guid.GetCounter();

    // If rank was not passed, assign lowest possible rank
    if (rankId == GUILD_RANK_NONE)
        rankId = _GetRankIdByRankOrder(_GetLowestRankId());

    Member* member = new Member(m_id, guid, rankId);

    // If it's joining the same guild, restore all the data.
    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_GUILD_MEMBER_SAVED_DATA);
    stmt->setUInt32(0, lowguid);

    if (PreparedQueryResult result = CharacterDatabase.Query(stmt))
    {
        Field* fields = result->Fetch();
        uint32 id = fields[0].GetUInt32();

        if (id == GetId() && time(NULL) < fields[1].GetUInt32())
        {
            member->RestoreSavedData(
                fields[2].GetUInt32(), fields[3].GetUInt64(),
                fields[4].GetUInt32(), fields[5].GetUInt64(),
                fields[6].GetUInt32(), fields[7].GetUInt32(), fields[8].GetUInt32(),
                fields[9].GetUInt32(), fields[10].GetUInt32(), fields[11].GetUInt32(),
                fields[12].GetUInt32(), fields[13].GetUInt32(), fields[14].GetUInt32());
        }

        PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_GUILD_MEMBER_SAVED_DATA);
        stmt->setUInt32(0, lowguid);
        CharacterDatabase.Execute(stmt);
    }

    std::string name;
    if (player)
    {
        m_members[lowguid] = member;
        player->SetInGuild(m_id);
        player->SetGuildIdInvited(0);
        player->SetReputation(GUILD_FACTION, member->GetTotalReputation());
        player->SetRank(rankId);
        player->SetGuildLevel(GetLevel());
        SendLoginInfo(player->GetSession());
        UpdateMemberData(player, GUILD_MEMBER_DATA_PROFESSION_SPELL_UPDATE, 0);
        name = player->GetName();
    }
    else
    {
        member->ResetFlags();

        bool ok = false;
        // Player must exist
        PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_CHAR_DATA_FOR_GUILD);
        stmt->setUInt32(0, lowguid);
        if (PreparedQueryResult result = CharacterDatabase.Query(stmt))
        {
            Field* fields = result->Fetch();
            name = fields[0].GetString();
            member->SetStats(
                name,
                fields[1].GetUInt8(),
                fields[2].GetUInt8(),
                fields[3].GetUInt16(),
                fields[4].GetUInt32(),
                0);

            ok = member->CheckStats();
        }

        if (!ok)
        {
            delete member;
            return false;
        }
        m_members[lowguid] = member;
    }

    SQLTransaction trans;
    member->SaveToDB(trans);

    _UpdateAccountsNumber();
    _LogEvent(GUILD_EVENT_LOG_JOIN_GUILD, lowguid);
    _BroadcastEvent(GE_JOINED, guid, name.c_str());
    sGuildFinderMgr->RemoveAllMembershipRequestsFromPlayer(lowguid);

    TC_LOG_DEBUG("guild.member.add", "Guild: %u, Member: %u (%s)",
        m_id, member->GetGUID().GetCounter(), member->GetName().c_str());

    // Call scripts if member was succesfully added (and stored to database)
    sScriptMgr->OnGuildAddMember(this, player, rankId);

    return true;
}

void Guild::DeleteMember(ObjectGuid guid, bool isDisbanding, bool isKicked, bool canDeleteGuild)
{
    uint32 lowguid = guid.GetCounter();
    Player* player = ObjectAccessor::FindPlayer(guid);

    // Guild master can be deleted when loading guild and guid doesn't exist in characters table
    // or when he is removed from guild by gm command
    if (m_leaderGuid == guid && !isDisbanding)
    {
        Member* oldLeader = NULL;
        Member* newLeader = NULL;
        for (Guild::Members::iterator i = m_members.begin(); i != m_members.end(); ++i)
        {
            if (i->first == lowguid)
                oldLeader = i->second;
            else if (!newLeader || _GetRankOrderByRankId(newLeader->GetRankId()) > _GetRankOrderByRankId(i->second->GetRankId()))
                newLeader = i->second;
        }

        if (!newLeader)
        {
            Disband();
            if (canDeleteGuild)
                delete this;
            return;
        }

        _SetLeaderGUID(newLeader);

        // If player not online data in data field will be loaded from guild tabs no need to update it !!
        if (Player* newLeaderPlayer = newLeader->FindPlayer())
            newLeaderPlayer->SetRank(GUILD_RANK_GUILDMASTER);

        // If leader does not exist (at guild loading with deleted leader) do not send broadcasts
        if (oldLeader)
        {
            _BroadcastEvent(GE_LEADER_CHANGED, ObjectGuid::Empty, oldLeader->GetName().c_str(), newLeader->GetName().c_str());
            _BroadcastEvent(GE_LEFT, guid, oldLeader->GetName().c_str());
        }
    }

    TC_LOG_DEBUG("guild.member.delete", "Guild: %u, Member: %u", m_id, guid.GetCounter());

    // Call script on remove before member is actually removed from guild (and database)
    sScriptMgr->OnGuildRemoveMember(this, player, isDisbanding, isKicked);

    // If player not online data in data field will be loaded from guild tabs no need to update it !!
    if (player)
    {
        player->SetInGuild(0);
        player->SetRank(0);
        player->SetGuildLevel(0);

        for (uint32 i = 0; i < sGuildPerkSpellsStore.GetNumRows(); ++i)
            if (GuildPerkSpellsEntry const* entry = sGuildPerkSpellsStore.LookupEntry(i))
                if (entry->Level <= GetLevel())
                    player->removeSpell(entry->SpellId, false, false);
    }

    if (Member* member = GetMember(guid))
    {
        // Clean profession spells
        for (size_t i = 0; i < MAX_PRIMARY_PROFESSIONS; ++i)
        {
            if (uint32 skill = member->professionSkillId(i))
                _professionSpellsValid[_GetSkillIdIndexForGuild(skill)] = false;
        }

        // Save data
        PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_GUILD_MEMBER_SAVED_DATA);
        stmt->setUInt32(0, lowguid);
        stmt->setUInt32(1, GetId());
        stmt->setUInt32(2, time(NULL) + MONTH);
        stmt->setUInt32(3, member->GetTotalReputation());
        stmt->setUInt64(4, member->GetTotalActivity());
        stmt->setUInt32(5, member->GetWeekReputation());
        stmt->setUInt64(6, member->GetWeekActivity());
        if (member->IsRank(GUILD_RANK_GUILDMASTER))
        {
            for (uint8 i = 0; i <= GUILD_BANK_MAX_TABS; ++i)
                stmt->setUInt32(7 + i, 0);
        }
        else
            for (uint8 i = 0; i <= GUILD_BANK_MAX_TABS; ++i)
                stmt->setUInt32(7 + i, member->GetBankWithdrawValue(i));

        CharacterDatabase.Execute(stmt);

        delete member;
    }

    m_members.erase(lowguid);
    _DeleteMemberFromDB(lowguid);
    if (!isDisbanding)
        _UpdateAccountsNumber();
}

bool Guild::ChangeMemberRank(ObjectGuid guid, uint8 newRank)
{
    if (newRank <= _GetLowestRankId())                    // Validate rank (allow only existing ranks)
    {
        if (Member* member = GetMember(guid))
        {
            if (newRank)
                member->ChangeRank(_GetRankIdByRankOrder(newRank));
            else
                _SetLeaderGUID(member);

            return true;
        }
    }
    return false;
}

bool Guild::IsMember(ObjectGuid guid) const
{
    Members::const_iterator itr = m_members.find(guid.GetCounter());
    return itr != m_members.end();
}

// Bank (items move)
void Guild::SwapItems(Player* player, uint8 tabId, uint8 slotId, uint8 destTabId, uint8 destSlotId, uint32 splitedAmount)
{
    if (tabId >= _GetPurchasedTabsSize() || slotId >= GUILD_BANK_MAX_SLOTS ||
        destTabId >= _GetPurchasedTabsSize() || destSlotId >= GUILD_BANK_MAX_SLOTS)
        return;

    if (tabId == destTabId && slotId == destSlotId)
        return;

    BankMoveItemData from(this, player, tabId, slotId);
    BankMoveItemData to(this, player, destTabId, destSlotId);
    _MoveItems(&from, &to, splitedAmount);
}

void Guild::SwapItemsWithInventory(Player* player, bool toChar, uint8 tabId, uint8 slotId, uint8 playerBag, uint8 playerSlotId, uint32 splitedAmount)
{
    if ((slotId >= GUILD_BANK_MAX_SLOTS && slotId != NULL_SLOT) || tabId >= _GetPurchasedTabsSize())
        return;

    BankMoveItemData bankData(this, player, tabId, slotId);
    PlayerMoveItemData charData(this, player, playerBag, playerSlotId);
    if (toChar)
        _MoveItems(&bankData, &charData, splitedAmount);
    else
        _MoveItems(&charData, &bankData, splitedAmount);
}

// Bank tabs
void Guild::SetBankTabText(uint8 tabId, std::string const& text)
{
    if (BankTab* pTab = GetBankTab(tabId))
    {
        pTab->SetText(text);
        pTab->SendText(this, NULL);
    }
}

// Private methods
void Guild::_CreateLogHolders()
{
    m_eventLog = new LogHolder(sWorld->getIntConfig(CONFIG_GUILD_EVENT_LOG_COUNT));
    m_newsLog = new LogHolder(sWorld->getIntConfig(CONFIG_GUILD_NEWS_LOG_COUNT));
    for (uint8 tabId = 0; tabId <= GUILD_BANK_MAX_TABS; ++tabId)
        m_bankEventLog[tabId] = new LogHolder(sWorld->getIntConfig(CONFIG_GUILD_BANK_EVENT_LOG_COUNT));
}

void Guild::_CreateNewBankTab()
{
    uint8 tabId = _GetPurchasedTabsSize();                      // Next free id
    m_bankTabs.push_back(new BankTab(m_id, tabId));

    SQLTransaction trans = CharacterDatabase.BeginTransaction();

    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_GUILD_BANK_TAB);
    stmt->setUInt32(0, m_id);
    stmt->setUInt8 (1, tabId);
    trans->Append(stmt);

    stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_GUILD_BANK_TAB);
    stmt->setUInt32(0, m_id);
    stmt->setUInt8 (1, tabId);
    trans->Append(stmt);

    ++tabId;
    for (Ranks::iterator itr = m_ranks.begin(); itr != m_ranks.end(); ++itr)
        (*itr).CreateMissingTabsIfNeeded(tabId, trans, false);

    CharacterDatabase.CommitTransaction(trans);
}

void Guild::_CreateDefaultGuildRanks(SQLTransaction &trans, LocaleConstant loc)
{
    auto stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_GUILD_RANKS);
    stmt->setUInt32(0, m_id);
    trans->Append(stmt);

    stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_GUILD_BANK_RIGHTS);
    stmt->setUInt32(0, m_id);
    trans->Append(stmt);

    _CreateRank(trans, sObjectMgr->GetTrinityString(LANG_GUILD_MASTER, loc), GR_RIGHT_ALL);
    _CreateRank(trans, sObjectMgr->GetTrinityString(LANG_GUILD_OFFICER, loc), GR_RIGHT_ALL);
    _CreateRank(trans, sObjectMgr->GetTrinityString(LANG_GUILD_VETERAN, loc), GR_RIGHT_GCHATLISTEN | GR_RIGHT_GCHATSPEAK);
    _CreateRank(trans, sObjectMgr->GetTrinityString(LANG_GUILD_MEMBER, loc), GR_RIGHT_GCHATLISTEN | GR_RIGHT_GCHATSPEAK);
    _CreateRank(trans, sObjectMgr->GetTrinityString(LANG_GUILD_INITIATE, loc), GR_RIGHT_GCHATLISTEN | GR_RIGHT_GCHATSPEAK);
}

void Guild::_CreateDefaultGuildRanks(LocaleConstant loc)
{
    auto trans = CharacterDatabase.BeginTransaction();
    _CreateDefaultGuildRanks(trans, loc);
    CharacterDatabase.CommitTransaction(trans);
}

bool Guild::_CreateRank(SQLTransaction &trans, std::string const &name, uint32 rights)
{
    uint8 newRankId = _GetRanksSize();
    if (newRankId >= GUILD_RANKS_MAX_COUNT)
        return false;

    std::set<uint8> ranks;
    for (uint8 i = 0; i <= newRankId; ++i)
        ranks.insert(i);

    for (Guild::Ranks::iterator itr = m_ranks.begin(); itr != m_ranks.end(); ++itr)
        ranks.erase(itr->GetId());

    // Ranks represent sequence 0, 1, 2, ... where 0 means guildmaster
    RankInfo info(m_id, *ranks.begin(), name, rights, 0, newRankId);
    m_ranks.push_back(info);

    info.CreateMissingTabsIfNeeded(_GetPurchasedTabsSize(), trans);
    info.SaveToDB(trans);

    return true;
}

bool Guild::_CreateRank(std::string const& name, uint32 rights)
{
    auto trans = CharacterDatabase.BeginTransaction();

    if (_CreateRank(trans, name, rights)) {
        CharacterDatabase.CommitTransaction(trans);
        return true;
    }

    return false;
}

// Updates the number of accounts that are in the guild
// Player may have many characters in the guild, but with the same account
void Guild::_UpdateAccountsNumber()
{
    // We use a set to be sure each element will be unique
    std::set<uint32> accountsIdSet;
    for (Members::const_iterator itr = m_members.begin(); itr != m_members.end(); ++itr)
        accountsIdSet.insert(itr->second->GetAccountId());

    m_accountsNumber = accountsIdSet.size();
}

// Detects if player is the guild master.
// Check both leader guid and player's rank (otherwise multiple feature with
// multiple guild masters won't work)
bool Guild::_IsLeader(Player* player) const
{
    if (player->GetGUID() == m_leaderGuid)
        return true;
    if (const Member* member = GetMember(player->GetGUID()))
        return member->IsRank(GUILD_RANK_GUILDMASTER);
    return false;
}

void Guild::_DeleteBankItems(SQLTransaction& trans, bool removeItemsFromDB)
{
    for (uint8 tabId = 0; tabId < _GetPurchasedTabsSize(); ++tabId)
    {
        m_bankTabs[tabId]->Delete(trans, removeItemsFromDB);
        delete m_bankTabs[tabId];
        m_bankTabs[tabId] = NULL;
    }
    m_bankTabs.clear();
}

bool Guild::_ModifyBankMoney(SQLTransaction& trans, uint64 amount, bool add /* = false */, bool cashFlow /* = false */)
{
    if (add)
    {
        m_bankMoney += amount;
        if (cashFlow)
        {
            m_needSaveProgress = true;
            _cashFlow += amount;
        }
    }
    else
    {
        // Check if there is enough money in bank.
        if (m_bankMoney < amount)
            return false;
        m_bankMoney -= amount;
    }

    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_GUILD_BANK_MONEY);
    stmt->setUInt64(0, m_bankMoney);
    stmt->setUInt32(1, m_id);
    trans->Append(stmt);

    std::string aux = ByteArrayToHexStr(reinterpret_cast<uint8*>(&m_bankMoney), 8, true);
    _BroadcastEvent(GE_BANK_MONEY_SET, ObjectGuid::Empty, aux.c_str());

    return true;
}

void Guild::_SetLeaderGUID(Member* pLeader)
{
    if (!pLeader)
        return;

    m_leaderGuid = pLeader->GetGUID();
    pLeader->ChangeRank(GUILD_RANK_GUILDMASTER);

    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_GUILD_LEADER);
    stmt->setUInt32(0, m_leaderGuid.GetCounter());
    stmt->setUInt32(1, m_id);
    CharacterDatabase.Execute(stmt);
}

std::string const & Guild::_GetRankName(uint8 rankId) const
{
    RankInfo const * const rankInfo = GetRankInfo(rankId);
    return rankInfo ? rankInfo->GetName() : UnknownRankName;
}

uint32 Guild::_GetRankRights(uint8 rankId) const
{
    if (const RankInfo* rankInfo = GetRankInfo(rankId))
        return rankInfo->GetRights();
    return 0;
}

uint32 Guild::_GetRankBankMoneyPerDay(uint8 rankId) const
{
    if (const RankInfo* rankInfo = GetRankInfo(rankId))
        return rankInfo->GetBankMoneyPerDay();
    return 0;
}

uint32 Guild::_GetRankBankTabSlotsPerDay(uint8 rankId, uint8 tabId) const
{
    if (tabId < _GetPurchasedTabsSize())
        if (const RankInfo* rankInfo = GetRankInfo(rankId))
            return rankInfo->GetBankTabSlotsPerDay(tabId);
    return 0;
}

uint8 Guild::_GetRankBankTabRights(uint8 rankId, uint8 tabId) const
{
    if (const RankInfo* rankInfo = GetRankInfo(rankId))
        return rankInfo->GetBankTabRights(tabId);
    return 0;
}

uint32 Guild::_GetMemberRemainingSlots(Member const* member, uint8 tabId) const
{
    if (member)
    {
        uint8 rankId = _GetRankOrderByRankId(member->GetRankId());
        if (rankId == GUILD_RANK_GUILDMASTER)
            return GUILD_WITHDRAW_SLOT_UNLIMITED;
        if ((_GetRankBankTabRights(rankId, tabId) & GUILD_BANK_RIGHT_VIEW_TAB) != 0)
        {
            uint32 const perDay = _GetRankBankTabSlotsPerDay(rankId, tabId);
            uint32 const withdrawValue = member->GetBankWithdrawValue(tabId);

            if (perDay > withdrawValue)
                return perDay - withdrawValue;
        }
    }
    return 0;
}

uint32 Guild::_GetMemberRemainingMoney(Member const* member) const
{
    if (member)
    {
        uint8 rankId = _GetRankOrderByRankId(member->GetRankId());
        if (rankId == GUILD_RANK_GUILDMASTER)
            return GUILD_WITHDRAW_MONEY_UNLIMITED;

        if ((_GetRankRights(rankId) & (GR_RIGHT_WITHDRAW_REPAIR | GR_RIGHT_WITHDRAW_GOLD)) != 0)
        {
            uint32 const perDay = _GetRankBankMoneyPerDay(rankId);
            uint32 const withdrawValue = member->GetBankWithdrawValue(GUILD_BANK_MAX_TABS);

            if (perDay > withdrawValue)
                return perDay - withdrawValue;
        }
    }
    return 0;
}

void Guild::_UpdateMemberWithdrawSlots(SQLTransaction& trans, ObjectGuid guid, uint8 tabId)
{
    if (Member* member = GetMember(guid))
    {
        uint8 rankId = _GetRankOrderByRankId(member->GetRankId());
        if (rankId != GUILD_RANK_GUILDMASTER
                && member->GetBankWithdrawValue(tabId) < _GetRankBankTabSlotsPerDay(rankId, tabId))
        {
            member->UpdateBankWithdrawValue(trans, tabId, 1);
        }
    }
}

bool Guild::_MemberHasTabRights(ObjectGuid guid, uint8 tabId, uint32 rights) const
{
    if (const Member* member = GetMember(guid))
    {
        // Leader always has full rights
        if (member->IsRank(GUILD_RANK_GUILDMASTER) || m_leaderGuid == guid)
            return true;
        return (_GetRankBankTabRights(_GetRankOrderByRankId(member->GetRankId()), tabId) & rights) == rights;
    }
    return false;
}

// Add new event log record
void Guild::_LogEvent(GuildEventLogTypes eventType, uint32 playerGuid1, uint32 playerGuid2, uint8 newRank)
{
    SQLTransaction trans = CharacterDatabase.BeginTransaction();
    m_eventLog->AddEvent(trans, new EventLogEntry(m_id, m_eventLog->GetNextGUID(), eventType, playerGuid1, playerGuid2, newRank));
    CharacterDatabase.CommitTransaction(trans);

    sScriptMgr->OnGuildEvent(this, uint8(eventType), playerGuid1, playerGuid2, newRank);
}

// Add new bank event log record
void Guild::_LogBankEvent(SQLTransaction& trans, GuildBankEventLogTypes eventType, uint8 tabId, uint32 lowguid, uint64 itemOrMoney, uint16 itemStackCount, uint8 destTabId)
{
    if (tabId > GUILD_BANK_MAX_TABS)
        return;

    // not logging moves within the same tab
    if (eventType == GUILD_BANK_LOG_MOVE_ITEM && tabId == destTabId)
        return;

    uint8 dbTabId = tabId;
    if (BankEventLogEntry::IsMoneyEvent(eventType))
    {
        tabId = GUILD_BANK_MAX_TABS;
        dbTabId = GUILD_BANK_MONEY_LOGS_TAB;
    }
    LogHolder* pLog = m_bankEventLog[tabId];
    pLog->AddEvent(trans, new BankEventLogEntry(m_id, pLog->GetNextGUID(), eventType, dbTabId, lowguid, itemOrMoney, itemStackCount, destTabId));

    sScriptMgr->OnGuildBankEvent(this, uint8(eventType), tabId, lowguid, itemOrMoney, itemStackCount, destTabId);
}

Item* Guild::_GetItem(uint8 tabId, uint8 slotId) const
{
    if (const BankTab* tab = GetBankTab(tabId))
        return tab->GetItem(slotId);
    return NULL;
}

void Guild::_RemoveItem(SQLTransaction& trans, uint8 tabId, uint8 slotId)
{
    if (BankTab* pTab = GetBankTab(tabId))
        pTab->SetItem(trans, slotId, NULL);
}

void Guild::_MoveItems(MoveItemData* pSrc, MoveItemData* pDest, uint32 splitedAmount)
{
    // 1. Initialize source item
    if (!pSrc->InitItem())
        return; // No source item

    // 2. Check source item
    if (!pSrc->CheckItem(splitedAmount))
        return; // Source item or splited amount is invalid
    /*
    if (pItemSrc->GetCount() == 0)
    {
        TC_LOG_FATAL("guild", "Guild::SwapItems: Player %s(GUIDLow: %u) tried to move item %u from tab %u slot %u to tab %u slot %u, but item %u has a stack of zero!",
            player->GetName(), player->GetGUID().GetCounter(), pItemSrc->GetEntry(), tabId, slotId, destTabId, destSlotId, pItemSrc->GetEntry());
        //return; // Commented out for now, uncomment when it's verified that this causes a crash!!
    }
    // */

    // 3. Check destination rights
    if (!pDest->HasStoreRights(pSrc))
        return; // Player has no rights to store item in destination

    // 4. Check source withdraw rights
    if (!pSrc->HasWithdrawRights(pDest))
        return; // Player has no rights to withdraw items from source

    // 5. Check split
    if (splitedAmount)
    {
        // 5.1. Clone source item
        if (!pSrc->CloneItem(splitedAmount))
            return; // Item could not be cloned

        // 5.2. Move splited item to destination
        _DoItemsMove(pSrc, pDest, true, splitedAmount);
    }
    else // 6. No split
    {
        // 6.1. Try to merge items in destination (pDest->GetItem() == NULL)
        if (!_DoItemsMove(pSrc, pDest, false)) // Item could not be merged
        {
            // 6.2. Try to swap items
            // 6.2.1. Initialize destination item
            if (!pDest->InitItem())
                return;

            // 6.2.2. Check rights to store item in source (opposite direction)
            if (!pSrc->HasStoreRights(pDest))
                return; // Player has no rights to store item in source (opposite direction)

            if (!pDest->HasWithdrawRights(pSrc))
                return; // Player has no rights to withdraw item from destination (opposite direction)

            // 6.2.3. Swap items (pDest->GetItem() != NULL)
            _DoItemsMove(pSrc, pDest, true);
        }
    }
    // 7. Send changes
    _SendBankContentUpdate(pSrc, pDest);
}

bool Guild::_DoItemsMove(MoveItemData* pSrc, MoveItemData* pDest, bool sendError, uint32 splitedAmount)
{
    Item* pDestItem = pDest->GetItem();
    bool swap = (pDestItem != NULL);

    Item* pSrcItem = pSrc->GetItem(splitedAmount);
    // 1. Can store source item in destination
    if (!pDest->CanStore(pSrcItem, swap, sendError))
        return false;

    // 2. Can store destination item in source
    if (swap)
        if (!pSrc->CanStore(pDestItem, true, true))
            return false;

    // GM LOG (@todo move to scripts)
    pDest->LogAction(pSrc);
    if (swap)
        pSrc->LogAction(pDest);

    SQLTransaction trans = CharacterDatabase.BeginTransaction();
    // 3. Log bank events
    pDest->LogBankEvent(trans, pSrc, pSrcItem->GetCount());
    if (swap)
        pSrc->LogBankEvent(trans, pDest, pDestItem->GetCount());

    // 4. Remove item from source
    pSrc->RemoveItem(trans, pDest, splitedAmount);

    // 5. Remove item from destination
    if (swap)
        pDest->RemoveItem(trans, pSrc);

    // 6. Store item in destination
    pDest->StoreItem(trans, pSrcItem);

    // 7. Store item in source
    if (swap)
        pSrc->StoreItem(trans, pDestItem);

    CharacterDatabase.CommitTransaction(trans);
    return true;
}

void Guild::_SendBankContentUpdate(MoveItemData* pSrc, MoveItemData* pDest) const
{
    ASSERT(pSrc->IsBank() || pDest->IsBank());

    uint8 tabId = 0;
    SlotIds slots;
    if (pSrc->IsBank()) // B ->
    {
        tabId = pSrc->GetContainer();
        slots.insert(pSrc->GetSlotId());
        if (pDest->IsBank()) // B -> B
        {
            // Same tab - add destination slots to collection
            if (pDest->GetContainer() == pSrc->GetContainer())
                pDest->CopySlots(slots);
            else // Different tabs - send second message
            {
                SlotIds destSlots;
                pDest->CopySlots(destSlots);
                _SendBankContentUpdate(pDest->GetContainer(), destSlots);
            }
        }
    }
    else if (pDest->IsBank()) // C -> B
    {
        tabId = pDest->GetContainer();
        pDest->CopySlots(slots);
    }

    _SendBankContentUpdate(tabId, slots);
}

void Guild::_SendBankContentUpdate(uint8 tabId, SlotIds slots) const
{
    if (BankTab const* tab = GetBankTab(tabId))
    {
        ByteBuffer tabData;
        WorldPacket data(SMSG_GUILD_BANK_LIST, 1200);
        data.WriteBit(0);
        data.WriteBits(slots.size(), 20);                                           // Item count
        data.WriteBits(0, 22);                                                      // Tab count

        for (SlotIds::const_iterator itr = slots.begin(); itr != slots.end(); ++itr)
        {
            data.WriteBit(0);

            Item const* tabItem = tab->GetItem(*itr);
            uint32 enchantCount = 0;
            if (tabItem)
            {
                for (uint32 enchSlot = 0; enchSlot < MAX_ENCHANTMENT_SLOT; ++enchSlot)
                {
                    if (uint32 enchantId = tabItem->GetEnchantmentId(EnchantmentSlot(enchSlot)))
                    {
                        tabData << uint32(enchantId);
                        tabData << uint32(enchSlot);
                        ++enchantCount;
                    }
                }
            }

            data.WriteBits(enchantCount, 23);                                       // enchantment count

            tabData << uint32(0);
            tabData << uint32(0);
            tabData << uint32(0);
            tabData << uint32(tabItem ? tabItem->GetCount() : 0);                   // ITEM_FIELD_STACK_COUNT
            tabData << uint32(*itr);
            tabData << uint32(0);
            tabData << uint32(tabItem ? tabItem->GetEntry() : 0);
            tabData << uint32(tabItem ? tabItem->GetItemRandomPropertyId() : 0);
            tabData << uint32(tabItem ? abs(tabItem->GetSpellCharges()) : 0);       // Spell charges
            tabData << uint32(tabItem ? tabItem->GetItemSuffixFactor() : 0);        // SuffixFactor
        }

        data.FlushBits();

        data << uint64(m_bankMoney);
        if (!tabData.empty())
            data.append(tabData);

        data << uint32(tabId);

        size_t rempos = data.wpos();
        data << uint32(0);                                      // Item withdraw amount, will be filled later

        for (Members::const_iterator itr = m_members.begin(); itr != m_members.end(); ++itr)
            if (_MemberHasTabRights(itr->second->GetGUID(), tabId, GUILD_BANK_RIGHT_VIEW_TAB))
                if (Player* player = itr->second->FindPlayer())
                {
                    data.put<uint32>(rempos, uint32(_GetMemberRemainingSlots(itr->second, tabId)));
                    player->SendDirectMessage(&data);
                }

        TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_BANK_LIST [Broadcast] Guild: %u", m_id);
    }
}

void Guild::_BroadcastEvent(GuildEvents guildEvent, ObjectGuid guid, const char* param1, const char* param2, const char* param3) const
{
    uint8 count = !param3 ? (!param2 ? (!param1 ? 0 : 1) : 2) : 3;

    WorldPacket data(SMSG_GUILD_EVENT, 1 + 1 + count + (guid ? 8 : 0));
    data << uint8(guildEvent);
    data << uint8(count);

    if (param3)
        data << param1 << param2 << param3;
    else if (param2)
        data << param1 << param2;
    else if (param1)
        data << param1;

    if (guid)
        data << uint64(guid);

    BroadcastPacket(&data);

    TC_LOG_DEBUG("guild.network.send", "SMSG_GUILD_EVENT [Broadcast] Guild: %u, Event: %s (%u)",
        m_id, _GetGuildEventString(guildEvent), guildEvent);
}

void Guild::SendBankList(WorldSession* session, uint8 tabId, bool withContent, bool withTabInfo) const
{
    Member const* member = GetMember(session->GetPlayer()->GetGUID());
    if (!member) // Shouldn't happen, just in case
        return;

    ByteBuffer tabData;
    WorldPacket data(SMSG_GUILD_BANK_LIST, 500);
    data.WriteBit(0);
    uint32 itemCount = 0;
    if (withContent && _MemberHasTabRights(session->GetPlayer()->GetGUID(), tabId, GUILD_BANK_RIGHT_VIEW_TAB))
        if (BankTab const* tab = GetBankTab(tabId))
            for (uint8 slotId = 0; slotId < GUILD_BANK_MAX_SLOTS; ++slotId)
                if (tab->GetItem(slotId))
                    ++itemCount;

    data.WriteBits(itemCount, 20);
    data.WriteBits(withTabInfo ? _GetPurchasedTabsSize() : 0, 22);
    if (withContent && _MemberHasTabRights(session->GetPlayer()->GetGUID(), tabId, GUILD_BANK_RIGHT_VIEW_TAB))
    {
        if (BankTab const* tab = GetBankTab(tabId))
        {
            for (uint8 slotId = 0; slotId < GUILD_BANK_MAX_SLOTS; ++slotId)
            {
                if (Item* tabItem = tab->GetItem(slotId))
                {
                    data.WriteBit(0);

                    uint32 enchants = 0;
                    for (uint32 ench = 0; ench < MAX_ENCHANTMENT_SLOT; ++ench)
                    {
                        if (uint32 enchantId = tabItem->GetEnchantmentId(EnchantmentSlot(ench)))
                        {
                            tabData << uint32(enchantId);
                            tabData << uint32(ench);
                            ++enchants;
                        }
                    }

                    data.WriteBits(enchants, 23);

                    tabData << uint32(0);
                    tabData << uint32(0);
                    tabData << uint32(0);
                    tabData << uint32(tabItem->GetCount());                 // ITEM_FIELD_STACK_COUNT
                    tabData << uint32(slotId);
                    tabData << uint32(0);
                    tabData << uint32(tabItem->GetEntry());
                    tabData << uint32(tabItem->GetItemRandomPropertyId());
                    tabData << uint32(abs(tabItem->GetSpellCharges()));     // Spell charges
                    tabData << uint32(tabItem->GetItemSuffixFactor());      // SuffixFactor
                }
            }
        }
    }

    if (withTabInfo)
    {
        for (uint8 i = 0; i < _GetPurchasedTabsSize(); ++i)
        {
            data.WriteBits(m_bankTabs[i]->GetIcon().length(), 9);
            data.WriteBits(m_bankTabs[i]->GetName().length(), 7);
        }
    }

    data.FlushBits();

    if (withTabInfo)
    {
        for (uint8 i = 0; i < _GetPurchasedTabsSize(); ++i)
        {
            data.WriteString(m_bankTabs[i]->GetIcon());
            data << uint32(i);
            data.WriteString(m_bankTabs[i]->GetName());
        }
    }

    data << uint64(m_bankMoney);
    if (!tabData.empty())
        data.append(tabData);

    data << uint32(tabId);
    data << uint32(_GetMemberRemainingSlots(member, tabId));

    session->SendPacket(&data);

    TC_LOG_DEBUG("guild.network.send", "SMSG_GUILD_BANK_LIST [%s] Guild: %u",
        session->GetPlayerInfo().c_str(), m_id);
}

void Guild::SendGuildRanksUpdate(ObjectGuid setterGuid, ObjectGuid targetGuid, uint32 rank, bool promote) const
{
    ObjectGuid tarGuid = targetGuid;
    ObjectGuid setGuid = setterGuid;

    WorldPacket data(SMSG_GUILD_RANKS_UPDATE, 100);
    data.WriteBit(setGuid.bit(7));
    data.WriteBit(setGuid.bit(2));
    data.WriteBit(tarGuid.bit(2));
    data.WriteBit(setGuid.bit(1));
    data.WriteBit(tarGuid.bit(1));
    data.WriteBit(tarGuid.bit(7));
    data.WriteBit(tarGuid.bit(0));
    data.WriteBit(tarGuid.bit(5));
    data.WriteBit(tarGuid.bit(4));
    data.WriteBit(promote);
    data.WriteBit(setGuid.bit(5));
    data.WriteBit(setGuid.bit(0));
    data.WriteBit(tarGuid.bit(6));
    data.WriteBit(setGuid.bit(3));
    data.WriteBit(setGuid.bit(6));
    data.WriteBit(tarGuid.bit(3));
    data.WriteBit(setGuid.bit(4));

    data.FlushBits();

    data << uint32(rank);
    data.WriteByteSeq(setGuid.bit(3));
    data.WriteByteSeq(tarGuid.bit(7));
    data.WriteByteSeq(setGuid.bit(6));
    data.WriteByteSeq(setGuid.bit(2));
    data.WriteByteSeq(tarGuid.bit(5));
    data.WriteByteSeq(tarGuid.bit(0));
    data.WriteByteSeq(setGuid.bit(7));
    data.WriteByteSeq(setGuid.bit(5));
    data.WriteByteSeq(tarGuid.bit(2));
    data.WriteByteSeq(tarGuid.bit(1));
    data.WriteByteSeq(setGuid.bit(0));
    data.WriteByteSeq(setGuid.bit(4));
    data.WriteByteSeq(setGuid.bit(1));
    data.WriteByteSeq(tarGuid.bit(3));
    data.WriteByteSeq(tarGuid.bit(6));
    data.WriteByteSeq(tarGuid.bit(4));
    BroadcastPacket(&data);

    TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_RANKS_UPDATE [Broadcast] Guild: %u, Target: %u, Issuer: %u, RankId: %u Promote: %u",
        m_id, targetGuid.GetCounter(), setterGuid.GetCounter(), rank, promote);
}

void Guild::GiveXP(Player* source, uint32 xp, uint32 reputation)
{
    if (!source || !sWorld->getBoolConfig(CONFIG_GUILD_LEVELING_ENABLED))
        return;

    ObjectGuid guid = source->GetGUID();
    Member* member = GetMember(guid);
    if (!member)
        return;

    uint32 repOld = source->GetReputation(GUILD_FACTION);
    member->AddReputation(reputation);
    if (reputation)
    {
        source->GetReputationMgr().SetReputation(sFactionStore.LookupEntry(GUILD_FACTION), repOld + reputation);
        SendGuildReputationWeeklyCap(source->GetSession(), member->GetWeekReputation());
    }

    member->AddActivity(xp);

    if (GetLevel() >= sWorld->getIntConfig(CONFIG_GUILD_MAX_LEVEL))
        xp = 0;

    if (GetLevel() < GUILD_EXPERIENCE_UNCAPPED_LEVEL)
        xp = std::min(xp, sWorld->getIntConfig(CONFIG_GUILD_DAILY_XP_CAP) - uint32(_todayExperience));

    if (xp)
    {
        WorldPacket data(SMSG_GUILD_XP_GAIN, 8);
        data << uint64(xp);
        source->SendDirectMessage(&data);
    }
    AddGuildXP(xp);
}

void Guild::AddGuildXP(uint32 xp, bool addTodayXp /* = true */)
{
    TC_LOG_DEBUG("guild.xp", "Guild: %u, XP: %u, TodayXp: %u", m_id, xp, addTodayXp);

    if (!xp)
        return;

    _experience += xp;
    if (addTodayXp)
        _todayExperience += xp;

    uint32 oldLevel = GetLevel();

    // Ding, mon!
    while (GetExperience() >= sGuildMgr->GetXPForGuildLevel(GetLevel()) && GetLevel() < sWorld->getIntConfig(CONFIG_GUILD_MAX_LEVEL))
    {
        _experience -= sGuildMgr->GetXPForGuildLevel(GetLevel());
        ++_level;

        // Find all guild perks to learn
        std::vector<uint32> perksToLearn;
        for (uint32 i = 0; i < sGuildPerkSpellsStore.GetNumRows(); ++i)
            if (GuildPerkSpellsEntry const* entry = sGuildPerkSpellsStore.LookupEntry(i))
                if (entry->Level > oldLevel && entry->Level <= GetLevel())
                    perksToLearn.push_back(entry->SpellId);

        // Notify all online players that guild level changed and learn perks
        for (Members::const_iterator itr = m_members.begin(); itr != m_members.end(); ++itr)
        {
            if (Player* player = itr->second->FindPlayer())
            {
                player->SetGuildLevel(GetLevel());
                for (size_t i = 0; i < perksToLearn.size(); ++i)
                    player->learnSpell(perksToLearn[i], true);
            }
        }

        AddGuildNews(GUILD_NEWS_LEVEL_UP, ObjectGuid::Empty, 0, _level);
        UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_REACH_GUILD_LEVEL, GetLevel(), 0, 0, NULL, NULL);
        m_needSaveProgress = true;
        ++oldLevel;
    }
}

void Guild::SendGuildXP(WorldSession* session) const
{
    uint64 totalActivity = 0;
    uint64 weekActivity = 0;

    if (Member const* member = GetMember(session->GetPlayer()->GetGUID()))
    {
        totalActivity = member->GetTotalActivity();
        weekActivity = member->GetWeekActivity();
    }

    WorldPacket data(SMSG_GUILD_XP, 40);
    data << uint64(totalActivity);
    data << uint64(sGuildMgr->GetXPForGuildLevel(GetLevel()) - GetExperience());    // XP missing for next level
    data << uint64(GetTodayExperience());
    data << uint64(weekActivity);
    data << uint64(GetExperience());
    session->SendPacket(&data);

    TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_XP [%s] Guild: %u",
        session->GetPlayerInfo().c_str(), m_id);
}

void Guild::SendGuildReputationWeeklyCap(WorldSession* session, uint32 reputation) const
{
    uint32 cap = sWorld->getIntConfig(CONFIG_GUILD_WEEKLY_REP_CAP) - reputation;
    WorldPacket data(SMSG_GUILD_REPUTATION_WEEKLY_CAP, 4);
    data << uint32(cap);
    session->SendPacket(&data);
    TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_REPUTATION_WEEKLY_CAP [%s] Guild: %u, Left: %u",
        session->GetPlayerInfo().c_str(), m_id, cap);
}

void Guild::ResetTimes(bool weekly)
{
    TC_LOG_DEBUG("guild.reset", "Guild: %u, week: %u", m_id, weekly);

    _todayExperience = 0;
    for (Members::const_iterator itr = m_members.begin(); itr != m_members.end(); ++itr)
    {
        itr->second->ResetValues(weekly);
        if (Player* player = itr->second->FindPlayer())
        {
            //SendGuildXP(player->GetSession());
            WorldPacket data(SMSG_GUILD_MEMBER_DAILY_RESET, 0);  // tells the client to request bank withdrawal limit
            player->SendDirectMessage(&data);

            TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_MEMBER_DAILY_RESET [%s] Guild: %u",
                player->GetSession()->GetPlayerInfo().c_str(), m_id);
        }
    }

    if (weekly)
    {
        if (_cashFlow)
        {
            SQLTransaction trans = CharacterDatabase.BeginTransaction();
            _LogBankEvent(trans, GUILD_BANK_LOG_CASH_FLOW_DEPOSIT, 0, 0, _cashFlow);
            CharacterDatabase.CommitTransaction(trans);
            _cashFlow = 0;
        }
        ClearActivityStore();
    }
}

void Guild::AddGuildNews(uint8 type, ObjectGuid guid, uint32 flags, uint32 value)
{
    uint32 lowGuid = guid.GetCounter();

    TC_LOG_DEBUG("guild.news.add", "Guild: %u, Guid: %u, Type: %u, Flags: %u, Value: %u",
        m_id, lowGuid, type, flags, value);

    NewsLogEntry* news = new NewsLogEntry(m_id, m_newsLog->GetNextGUID(), GuildNews(type), lowGuid, flags, value);

    SQLTransaction trans = CharacterDatabase.BeginTransaction();
    m_newsLog->AddEvent(trans, news);
    CharacterDatabase.CommitTransaction(trans);

    WorldPacket data(SMSG_GUILD_NEWS_UPDATE, 7 + 32);
    data.WriteBits(1, 21); // size, we are only sending 1 news here
    ByteBuffer buffer;
    news->WritePacket(data, buffer);

    BroadcastPacket(&data);

    TC_LOG_DEBUG("guild.newwork.server", "SMSG_GUILD_NEWS_UPDATE [Broadcast] Guild: %u", m_id);
}

bool Guild::CanAddXPToGuild(ObjectGuid guid, uint64 activity)
{
    ActivityContainer::iterator itr = _activityStore.find(guid);
    if (itr != _activityStore.end())
    {
        TC_LOG_DEBUG("guild.xp.check", "Guild: %u: Member: %u, Activity: %" PRIu64 ". Updated",
            m_id, guid.GetCounter(), activity);
        itr->second = activity;
        return true;
    }

    uint64 lowestActivity = _activityStore.size();
    if (!lowestActivity || lowestActivity < GUILD_MAX_WEEK_ACTIVITY_CONTRIBUTORS)
    {
        TC_LOG_DEBUG("guild.xp.check", "Guild: %u: Member: %u, Activity: %" PRIu64 ". Added",
            m_id, guid.GetCounter(), activity);

        _activityStore[guid] = activity;
        return true;
    }

    // Search for the lowest top 20 week activity member
    lowestActivity = sWorld->getIntConfig(CONFIG_GUILD_DAILY_XP_CAP);
    ActivityContainer::iterator lowest = _activityStore.begin();
    for (ActivityContainer::iterator itr = _activityStore.begin(); itr != _activityStore.end(); ++itr)
        if (itr->second < lowestActivity)
            lowest = itr;

    if (lowest->second < activity) // need replacement
    {
        TC_LOG_DEBUG("guild.xp.check", "Guild: %u: Member: %u, Activity: %" PRIu64 ". Added as replacement of %u",
            m_id, guid.GetCounter(), activity, lowest->first);

        _activityStore.erase(lowest);
        _activityStore[guid] = activity;
        return true;
    }

    TC_LOG_DEBUG("guild.xp.check", "Guild: %u: Member: %u, Activity: %" PRIu64 ". Not in top 20 (%" PRIu64 ")",
        m_id, guid.GetCounter(), activity, lowest->second);

    return false;
}

void Guild::ClearActivityStore()
{
    _activityStore.clear();
}

uint32 Guild::GetWeekActivityPosition(ObjectGuid guid, bool useActivityStore /*= true*/) const
{
    Member const* member = GetMember(guid);
    if (!member)
        return 0;

    uint32 position = 0;
    uint64 activity = member->GetWeekActivity();

    if (useActivityStore)
    {
        for (ActivityContainer::const_iterator itr = _activityStore.begin(); itr != _activityStore.end(); ++itr)
            if (itr->second >= activity)
                ++position;
    }
    else
    {
        for (Members::const_iterator itr = m_members.begin(); itr != m_members.end(); ++itr)
            if (itr->second->GetWeekActivity() >= activity)
                ++position;
    }

    return position;
}

bool Guild::HasAchieved(uint32 achievementId) const
{
    return m_achievementMgr.HasAchieved(achievementId);
}

void Guild::UpdateAchievementCriteria(AchievementCriteriaTypes type, uint64 miscValue1, uint64 miscValue2, uint64 miscValue3, Unit* unit, Player* player)
{
    m_achievementMgr.UpdateAchievementCriteria(type, miscValue1, miscValue2, miscValue3, unit, player);
    m_needSaveProgress = true;
}

void Guild::HandleNewsSetSticky(WorldSession* session, uint32 newsId, bool sticky)
{
    GuildLog* logs = m_newsLog->GetGuildLog();
    GuildLog::iterator itr = logs->begin();
    while (itr != logs->end() && (*itr)->GetGUID() != newsId)
        ++itr;

    if (itr == logs->end())
    {
        TC_LOG_DEBUG("guild.news.sticky", "Guild: %u, Member: [%s] requested unknown newsId %u, Sticky: %u",
            m_id, session->GetPlayerInfo().c_str(), newsId, sticky);
        return;
    }

    NewsLogEntry* news = (NewsLogEntry*)(*itr);
    news->SetSticky(sticky);

    TC_LOG_DEBUG("guild.news.sticky", "Guild: %u, Member: [%s] changed newsId %u sticky to %u",
        m_id, session->GetPlayerInfo().c_str(), newsId, sticky);

    WorldPacket data(SMSG_GUILD_NEWS_UPDATE, 7 + 32);
    data.WriteBits(1, 21);
    ByteBuffer buffer;
    news->WritePacket(data, buffer);
    session->SendPacket(&data);
}

struct _ChallengeData
{
    uint32 xp;
    uint32 gold;
    uint32 extra;
    uint8 count;
};

static _ChallengeData const _Challenges[4] =
{
    { 0, 0, 0, 0 },
    { 300000, 250, 125, 7 },
    { 3000000, 1000, 500, 1 },
    { 1500000, 500, 250, 3 }
};

void Guild::SendCompletedChallenges(WorldSession* session) const
{
    TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_CHALLENGE_UPDATED [%s] Guild: %u",
        session->GetPlayerInfo().c_str(), m_id);

    WorldPacket data(SMSG_GUILD_CHALLENGE_UPDATED, 4 * (4 + 4 + 4 + 4 + 4));

    for (uint8 i = 0; i < MAX_CHALLENGE_TYPES; ++i)
        data << uint32(_Challenges[i].xp);

    for (uint8 i = 0; i < MAX_CHALLENGE_TYPES; ++i)
        data << uint32(_Challenges[i].gold);

    for (uint8 i = 0; i < MAX_CHALLENGE_TYPES; ++i)
        data << uint32(_Challenges[i].count);

    for (uint8 i = 0; i < MAX_CHALLENGE_TYPES; ++i)
        data << uint32(_Challenges[i].extra);

    // Current count
    for (uint8 i = 0; i < 4; ++i)
        data << uint32(_completedChallenges[i]);

    session->SendPacket(&data);
}

void Guild::CompleteChallengeByType(uint8 type)
{
    if (!type || type >= MAX_CHALLENGE_TYPES)
        return;

    _ChallengeData const& challenge = _Challenges[type];
    uint8& done = _completedChallenges[type];

    if (done >= challenge.count)
        return;

    // Increase challenge count
    ++done;

    TC_LOG_DEBUG("guild.challenge", "Guild: %u, Type: %u, Count: %u",
        m_id, type, done);

    // Give XP (does not count to total XP of the day)
    AddGuildXP(challenge.xp, false);

    // Give Gold
    SQLTransaction trans = CharacterDatabase.BeginTransaction();
    _ModifyBankMoney(trans, challenge.gold, true);
    CharacterDatabase.CommitTransaction(trans);

    m_needSaveProgress = false;

    // Update Achievements
    UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_COMPLETE_GUILD_CHALLENGE_TYPE, 1, 0, 0, NULL, NULL);
    UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_COMPLETE_GUILD_CHALLENGE, 1, 0, 0, NULL, NULL);

    // Notify Challenge has been completed
    TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_CHALLENGE_COMPLETED [Broadcast]");
    WorldPacket data(SMSG_GUILD_CHALLENGE_COMPLETED, 20);
    data << uint32(0) // Unknown
         << uint32(challenge.gold)
         << uint32(done)
         << uint32(challenge.xp)
         << uint32(challenge.count);
    BroadcastPacket(&data);
}

void Guild::HandleQueryMembersForRecipe(WorldSession* session, uint32 spellId, uint32 skillId)
{
    GuildProfessionSpell const* spell = sGuildMgr->GetGuildProfessionSpell(spellId);
    if (!spell || spell->skill != skillId)
        return;

    GuidList members;

    for (Members::const_iterator itr = m_members.begin(); itr != m_members.end(); ++itr)
    {
        Member* member = itr->second;

        // Check if they have the skillId required
        size_t index = 0;
        for (; index < MAX_PRIMARY_PROFESSIONS; ++index)
            if (member->professionSkillId(index) == skillId)
                break;

        if (index == MAX_PRIMARY_PROFESSIONS)
            continue;

        // Check if they have the required spell
        GuildProfessionSpellsContainer const& spells = member->professionSpells(index);
        if (!spells.test(spell->index))
            continue;

        members.push_back(ObjectGuid(HighGuid::Player, itr->first));
    }

    uint32 count = members.size();

    TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_MEMBERS_FOR_RECIPE [%s] Guild: %u, Spell: %u Skill: %u, Count: %u",
        session->GetPlayerInfo().c_str(), m_id, spellId, skillId, count);

    WorldPacket data(SMSG_GUILD_MEMBERS_FOR_RECIPE, 200);
    data.WriteBits(count, 26);
    for (GuidList::const_iterator itr = members.begin(); itr != members.end(); ++itr)
    {
        ObjectGuid guid = *itr;

        data.WriteBit(guid.bit(2));
        data.WriteBit(guid.bit(3));
        data.WriteBit(guid.bit(1));
        data.WriteBit(guid.bit(6));
        data.WriteBit(guid.bit(0));
        data.WriteBit(guid.bit(7));
        data.WriteBit(guid.bit(4));
        data.WriteBit(guid.bit(5));
    }

    for (GuidList::const_iterator itr = members.begin(); itr != members.end(); ++itr)
    {
        ObjectGuid guid = *itr;
        data.WriteByteSeq(guid.bit(1));
        data.WriteByteSeq(guid.bit(5));
        data.WriteByteSeq(guid.bit(6));
        data.WriteByteSeq(guid.bit(7));
        data.WriteByteSeq(guid.bit(2));
        data.WriteByteSeq(guid.bit(3));
        data.WriteByteSeq(guid.bit(0));
        data.WriteByteSeq(guid.bit(4));
    }

    data << uint32(spellId);
    data << uint32(skillId);
    session->SendPacket(&data);
}

void Guild::HandleQueryMemberRecipes(WorldSession* session, ObjectGuid memberguid, uint32 memberskillId)
{
    TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_MEMBER_RECIPES [%s] Guild: %u",
        session->GetPlayerInfo().c_str(), m_id);

    WorldPacket data(SMSG_GUILD_MEMBER_RECIPES, 9 + 4 + 300 + 4 + 4);

    Member* member = GetMember(memberguid);
    if (!member)
        return;

    size_t index = 0;
    for (; index < MAX_PRIMARY_PROFESSIONS; ++index)
        if (member->professionSkillId(index) == memberskillId)
            break;

    if (index == MAX_PRIMARY_PROFESSIONS)
        return;

    ObjectGuid guid = memberguid;

    data.WriteBit(guid.bit(0));
    data.WriteBit(guid.bit(3));
    data.WriteBit(guid.bit(7));
    data.WriteBit(guid.bit(4));
    data.WriteBit(guid.bit(6));
    data.WriteBit(guid.bit(2));
    data.WriteBit(guid.bit(1));
    data.WriteBit(guid.bit(5));

    data.FlushBits();

    data.WriteByteSeq(guid.bit(0));
    data.WriteByteSeq(guid.bit(1));
    data.WriteByteSeq(guid.bit(7));
    data.WriteByteSeq(guid.bit(4));
    data.WriteByteSeq(guid.bit(5));

    data << uint32(member->professionSkillValue(index));
    GuildProfessionSpellsContainer const& spells = member->professionSpells(index);
    for (uint32 i = 0; i < MAX_SKILL_INDEX; ++i)
        data.WriteBit(spells.test(i));
    for (uint32 i = MAX_SKILL_INDEX; i < MAX_SKILL_INDEX_TO_SEND; ++i)
        data.WriteBit(0);

    data.WriteByteSeq(guid.bit(3));
    data.WriteByteSeq(guid.bit(6));
    data.WriteByteSeq(guid.bit(2));

    data << uint32(memberskillId);
    data << uint32(member->professionRank(index));
    session->SendPacket(&data);
}

void Guild::HandleQueryGuildRecipes(WorldSession* session)
{
    TC_LOG_DEBUG("guild.network.server", "SMSG_GUILD_RECIPES [%s] Guild: %u",
        session->GetPlayerInfo().c_str(), m_id);

    WorldPacket data(SMSG_GUILD_RECIPES, 3346);
    data.WriteBits(MAX_PROFESSIONS, 16);

    for (uint8 i = 0; i < MAX_PROFESSIONS; ++i)
    {
        data << uint32(professionSkills[i]);
        GuildProfessionSpellsContainer const* spells = _GetProfessionSpellsBySkill(professionSkills[i]);
        for (uint32 i = 0; i < MAX_SKILL_INDEX; ++i)
            data.WriteBit(spells->test(i));
        for (uint32 i = MAX_SKILL_INDEX; i < MAX_SKILL_INDEX_TO_SEND; ++i)
            data.WriteBit(0);
    }
    session->SendPacket(&data);
}

GuildProfessionSpellsContainer const* Guild::_GetProfessionSpellsBySkill(uint32 skillId)
{
    uint8 index = _GetSkillIdIndexForGuild(skillId);

    if (index == MAX_PROFESSIONS)
        return NULL;

    if (!_professionSpellsValid[index])
        _CalculateProfessionSpells(index);

    return &_professionSpells[index];
}

void Guild::_CalculateProfessionSpells(uint32 index)
{
    uint32 skillId = professionSkills[index];
    _professionSpellsValid[index] = true;

    GuildProfessionSpellsContainer& spells = _professionSpells[index];

    spells.reset();
    for (Members::iterator itr = m_members.begin(); itr != m_members.end(); ++itr)
    {
        size_t i = 0;
        for (; i < MAX_PRIMARY_PROFESSIONS; ++i)
            if (itr->second->professionSkillId(i) == skillId)
                break;

        if (i == MAX_PRIMARY_PROFESSIONS)
            continue;

        GuildProfessionSpellsContainer const& memberspells = itr->second->professionSpells(i);
        spells |= memberspells;
    }
}

void Guild::HandleGuildDethrone(WorldSession* session)
{
    Player* player = session->GetPlayer();
    std::string const& name = player->GetName();
    ObjectGuid guid = player->GetGUID();
    ObjectGuid leader = GetLeaderGUID();

    Member* newLeader = GetMember(guid);
    if (!newLeader || _GetRankOrderByRankId(newLeader->GetRankId()) > GUILD_DETHRONE_MAX_RANK)
        return;

    Member* dethroned = GetMember(leader);
    if (!dethroned)
        return;

    uint32 offline = (dethroned->GetLogoutTime() / DAY);

    if (offline < GUILD_DETHRONE_MAX_OFFLINE_TIME)
        return;

    TC_LOG_DEBUG("guild.dethrone", "Guild: %u, Guid: %u, NewLeader: %s, OldLeader: %s",
        GetId(), guid.GetCounter(), newLeader->GetName().c_str(), dethroned->GetName().c_str());

    _SetLeaderGUID(newLeader);
    dethroned->ChangeRank(_GetRankIdByRankOrder(GUILD_RANK_OFFICER));
    _BroadcastEvent(GE_LEADER_IS, guid, name.c_str(), name.c_str());
}

std::string Guild::GetGuildInfo() const
{
    Member const* member = GetMember(m_leaderGuid);
    std::string name = member ? member->GetName() : "Not found";

    std::ostringstream o;
    o << "Id: " << GetId() << ", Name '" << GetName() << "'"
      << "\nLeader: " << name << "(" << m_leaderGuid.GetCounter() << ")"
      << "\nRanks: " << uint32(_GetRanksSize());

    uint32 i = 0;
    for (Ranks::const_iterator itr = m_ranks.begin(); itr != m_ranks.end(); ++itr, ++i)
        o << "\n[" << i << "] '" << itr->GetName() << "', Id: " << uint32(itr->GetId());

    o << "\nPlayers with Rank 0:";

    uint8 count = 0;
    for (Members::const_iterator itr = m_members.begin(); itr != m_members.end(); ++itr)
    {
        member = itr->second;
        if (member->IsRank(GUILD_RANK_GUILDMASTER))
        {
            ++count;
            o << "\n* " << member->GetName() << "(" << member->GetGUID().GetCounter() << ")";
        }
    }

    if (!count)
        o << "\nNone";

    return o.str();
}

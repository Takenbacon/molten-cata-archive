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

#include "ArenaTeamMgr.h"
#include "Chat.h"
#include "DatabaseEnv.h"
#include "Language.h"
#include "LexicalCast.h"
#include "ObjectDefines.h"
#include "ObjectMgr.h"
#include "RBAC.h"
#include "ScriptMgr.h"

#include <array>

struct player_commandscript final : public CommandScript
{
    player_commandscript()
        : CommandScript("player_commandscript")
    { }

    std::vector<ChatCommand> GetCommands() const final
    {
        static std::vector<ChatCommand> playerCommandTable =
        {
            { "pvpinfo", rbac::RBAC_PERM_COMMAND_PLAYER_PVPINFO,  true, &HandlePlayerPvpInfo, "", },
        };

        static std::vector<ChatCommand> CommandTable =
        {
            { "player", rbac::RBAC_PERM_COMMAND_PLAYER,  true, NULL, "", playerCommandTable },
        };

        return CommandTable;
    }

    static bool HandlePlayerPvpInfo(ChatHandler *handler, char const *args)
    {
        static char const * const brackets[MAX_ARENA_SLOT] = {
            "2v2",
            "3v3",
            "5v5",
        };

        ObjectGuid targetGuid;
        std::string targetName;

        if (args)
        {
            if (auto const lowGuid = Trinity::lexicalCast<uint32>(args))
            {
                targetGuid = ObjectGuid(HighGuid::Player, lowGuid);
                if (!sObjectMgr->GetPlayerNameByGUID(targetGuid, targetName))
                    return false;
            }
        }

        if (targetGuid == 0
                && !handler->extractPlayerTarget((char*)args, nullptr, &targetGuid, &targetName))
        {
            return false;
        }

        std::array<int32, MAX_ARENA_SLOT> rating[2];

        rating[0].fill(sWorld->getIntConfig(CONFIG_ARENA_START_MATCHMAKER_RATING));
        rating[1].fill(-1);

        // We have to query data from DB as there is no way to get online
        // player's MMR if he is not in any team at the moment.
        auto stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_CHAR_PVP_INFO);
        stmt->setUInt32(0, targetGuid.GetCounter());

        if (auto result = CharacterDatabase.Query(stmt))
        {
            do
            {
                auto const field = result->Fetch();

                // field[2] is int64 because of COALESCE function.
                auto const slot = field[0].GetUInt8();
                auto const matchMaking = field[1].GetUInt16();
                auto const personal = static_cast<int32>(field[2].GetInt64());

                rating[0][slot] = matchMaking;
                rating[1][slot] = personal;
            }
            while (result->NextRow());
        }

        handler->PSendSysMessage(LANG_PLR_PVPINFO_HEADER, targetName.c_str());
        for (auto i = 0; i < MAX_ARENA_SLOT; ++i)
        {
            handler->PSendSysMessage(LANG_PLR_PVPINFO_LINE, brackets[i],
                                     rating[0][i], rating[1][i]);
        }

        return true;
    }
};

void AddSC_player_commandscript()
{
    new player_commandscript();
}

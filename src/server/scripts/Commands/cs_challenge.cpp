#include "Chat.h"
#include "BattlegroundMgr.h"
#include "BattlegroundQueue.h"
#include "DisableMgr.h"
#include "Group.h"
#include "Language.h"
#include "SocialMgr.h"

class challenge_commandscript : public CommandScript
{
public:
    challenge_commandscript() : CommandScript("challenge_commandscript") { }    
    
    std::vector<ChatCommand> GetCommands() const override
    {
        static std::vector<ChatCommand> CommandTable =
        {
            { "challenge",          rbac::RBAC_PERM_COMMAND_CHALLENGE_CHALLENGE,            false, &HandleRequestChallenge, "" },
            { "challengeplayers",   rbac::RBAC_PERM_COMMAND_CHALLENGE_CHALLENGE_PLAYERS,    false, &HandleChallengePlayer,  "" },
        };
        return CommandTable;
    }
    
    static bool HandleRequestChallenge(ChatHandler* handler, const char* args)
    {
        if (!*args)
            return false;
        
        Player *player = handler->GetSession()->GetPlayer();
        
        char* opponentName = strtok((char*)args, " ");
        Player* opponent;
        if (!ChatHandler(player->GetSession()).extractPlayerTarget(opponentName, &opponent))
        {
            handler->SendSysMessage(LANG_PLAYER_NOT_FOUND);
            handler->SetSentErrorMessage(true);
            return false;
        }
        if (opponent == player)
        {
            handler->SendSysMessage("You can't challenge yourself.");
            return true;
        }
        if (player->IsInCombat())
        {
            handler->SendSysMessage("You can't challenge someone while in combat!");
            return true;
        }
        if (opponent->IsGameMaster())
        {
            handler->SendSysMessage("You can't challenge Game masters.");
            return true;
        }
        if (opponent->isDND())
        {
            handler->SendSysMessage("Your chosen opponent currently doesn't want to be disturbed (/DnD is active).");
            return true;
        }
        if (opponent->GetMap()->GetId() == 530 && (opponent->GetZoneId() == 4080 || opponent->GetZoneId() == 3455))
        {
            handler->SendSysMessage("Your chosen opponent is currently on Isle of Quel Danas.");
            return true;
        }
        if (!player->IsAlive() || !opponent->IsAlive())
        {
            handler->SendSysMessage("Your or your chosen opponent aren't alive, plase resurrect before challenging someone.");
            return true;
        }  
        if (player->IsInSameGroupWith(opponent))
        {
            handler->SendSysMessage("You and your challenged target are in the same group.");
            return true;
        }
        if (player->InBattlegroundQueue() || opponent->InBattlegroundQueue())
        {
            handler->SendSysMessage("Your group or your opponents group are in a Bg / Arena Queue.");
            return true;
        }        
        if (opponent->GetSocial()->HasIgnore(player->GetGUID().GetCounter()))
        {
            handler->SendSysMessage("You can't challenge someone that has you on his ignore list.");
            return true;
        }
        if (opponent->InBattleground())
        {
            handler->SendSysMessage("Your chosen opponent is currently in Arena / Battleground.");
            return true;
        }
        
        if (player->GetGroup() && opponent->GetGroup())
        {
            if (player->GetGroup()->GetMembersCount() > 5 || opponent->GetGroup()->GetMembersCount() > 5)
            {
                handler->SendSysMessage("The maximum group size for Challenges is 5 players.");
                return true;
            }

            if (player->GetGroup()->GetMembersCount() != opponent->GetGroup()->GetMembersCount())
            {
                handler->SendSysMessage("Your opponents group is not of the same size as yours.");
                return true;
            }
        }
        if (player->GetGroup() && !opponent->GetGroup())
        {
            handler->SendSysMessage("You are in a group but your chosen opponent isn't.");
            return true;
        }
        if (!player->GetGroup() && opponent->GetGroup())
        {
            handler->SendSysMessage("You are not in a group but your chosen opponent is.");
            return true;
        }
        
        ChatHandler(opponent->GetSession()).PSendSysMessage("Player %s is challenging you / your group to a wargame", player->GetName().c_str());

        createChallenge(player, opponent);
        return true;
    }

    static bool HandleChallengePlayer(ChatHandler* handler, const char* args)
    {
        if (!*args)
            return false;

        char* playerOneName = strtok((char*)args, " ");
        Player* playerOne = NULL;
        char* playerTwoName = strtok(NULL, " ");
        Player* playerTwo = NULL;

        char* arenaName = strtok(NULL, " ");
        BattlegroundTypeId bgType = BATTLEGROUND_AA;
        if (arenaName)
        {
            if (strstr(arenaName, "nagrand") != NULL)
                bgType = BATTLEGROUND_NA;
            else if (strstr(arenaName, "blade") != NULL || strstr(arenaName, "blades") != NULL || strstr(arenaName, "edge") != NULL)
                bgType = BATTLEGROUND_BE;
            else if (strstr(arenaName, "ruins") != NULL || strstr(arenaName, "lordaeron") != NULL)
                bgType = BATTLEGROUND_RL;
            else if (strstr(arenaName, "dalaran") != NULL)
                bgType = BATTLEGROUND_DS;
            else if (strstr(arenaName, "ring") != NULL || strstr(arenaName, "rov") != NULL)
                bgType = BATTLEGROUND_RV;
            else
            {
                handler->SendSysMessage("Could not determine the arena map to fight on. Challenge not created.");
                handler->SetSentErrorMessage(true);
                return false;
            }
        }

        if (!handler->extractPlayerTarget(playerOneName, &playerOne) || !handler->extractPlayerTarget(playerTwoName, &playerTwo))
        {
            handler->SendSysMessage(LANG_PLAYER_NOT_FOUND);
            handler->SetSentErrorMessage(true);
            return false;
        }

        if (playerOne == playerTwo)
        {
            handler->SendSysMessage("You can't challenge players with themselfs.");
            return true;
        }
        if (playerOne->IsInSameGroupWith(playerTwo))
        {
            handler->SendSysMessage("Both targets are in the same group.");
            return true;
        }
        if (playerOne->InBattlegroundQueue() || playerTwo->InBattlegroundQueue())
        {
            handler->SendSysMessage("One of the selected groups is in a Bg / Arena Queue.");
            return true;
        }
        if (playerOne->InBattleground() || playerTwo->InBattleground())
        {
            handler->SendSysMessage("One of the selected groups is currently in Arena / Battleground.");
            return true;
        }

        if (playerOne->GetGroup() && playerTwo->GetGroup())
        {
            int32 playeroneGroup = playerOne->GetGroup()->GetMembersCount();
            int32 playertwoGroup = playerTwo->GetGroup()->GetMembersCount();
            if (playeroneGroup > 40 || playertwoGroup > 40)
            {
                handler->SendSysMessage("The maximum group size for Challenges is 5 players.");
                return true;
            }

            if (abs(playeroneGroup - playertwoGroup) > 0)
            {
                handler->SendSysMessage("The selected groups are not of the same size.");
                return true;
            }
        }
        if (playerOne->GetGroup() && !playerTwo->GetGroup())
        {
            handler->SendSysMessage("One of the groups is not a group.");
            return true;
        }
        if (!playerOne->GetGroup() && playerTwo->GetGroup())
        {
            handler->SendSysMessage("One of the groups is not a group.");
            return true;
        }

        ChatHandler(playerOne->GetSession()).PSendSysMessage("Player %s is challenging you / your group to a wargame", playerTwo->GetName().c_str());
        ChatHandler(playerTwo->GetSession()).PSendSysMessage("Player %s is challenging you / your group to a wargame", playerOne->GetName().c_str());

        //bool spectatable = !(handler->GetSession()->GetPlayer()->DoesntWantToBeSpectated());

        createChallenge(playerOne, playerTwo, bgType /*, spectatable*/);
        return true;
    }

    static void createChallenge(Player* playerOne, Player* playerTwo, BattlegroundTypeId bgTypeId = BATTLEGROUND_AA, bool spectateable = true)
    {                
        Battleground* bg = sBattlegroundMgr->GetBattlegroundTemplate(bgTypeId);
        if (!bg)
        {
            //sLog->outError(LOG_FILTER_BATTLEGROUND, "Battleground: template bg (all arenas) not found");
            return;
        }

        uint8 arenaType = ARENA_TYPE_2v2;
        uint8 playercount = 1;
        if (playerOne->GetGroup() && playerTwo->GetGroup())
        {
            switch (playerOne->GetGroup()->GetMembersCount())
            {
                case 3:
                    arenaType = ARENA_TYPE_3v3;
                    break;
                case 4:
                case 5:
                    arenaType = ARENA_TYPE_5v5;
                    break;
            }
            if (playerOne->GetGroup()->GetMembersCount() > 5)
                arenaType = ARENA_TYPE_5v5;

            playercount = playerOne->GetGroup()->GetMembersCount();
            for (GroupReference* itr = playerOne->GetGroup()->GetFirstMember(); itr != NULL; itr = itr->next())
            {
                Player *member = itr->GetSource();
                if (!member)
                    continue;
                
                uint32 queueSlot = member->AddBattlegroundQueueId(BattlegroundMgr::BGQueueTypeId(bg->GetTypeID(), arenaType));
                WorldPacket data;
                sBattlegroundMgr->BuildBattlegroundStatusPacket(&data, bg, member, queueSlot, STATUS_WAIT_QUEUE, 0, 0, arenaType);
                member->GetSession()->SendPacket(&data);
            }
            for (GroupReference* itr = playerTwo->GetGroup()->GetFirstMember(); itr != NULL; itr = itr->next())
            {
                Player *member = itr->GetSource();
                if (!member)
                    continue;
                
                uint32 queueSlot = member->AddBattlegroundQueueId(BattlegroundMgr::BGQueueTypeId(bg->GetTypeID(), arenaType));
                WorldPacket data;
                sBattlegroundMgr->BuildBattlegroundStatusPacket(&data, bg, member, queueSlot, STATUS_WAIT_QUEUE, 0, 0, arenaType);
                member->GetSession()->SendPacket(&data);
            }
        }
        else
        {
            // Add challenger
            uint32 queueSlot = playerOne->AddBattlegroundQueueId(BattlegroundMgr::BGQueueTypeId(bg->GetTypeID(), arenaType));
            WorldPacket data;
            sBattlegroundMgr->BuildBattlegroundStatusPacket(&data, bg, playerOne, queueSlot, STATUS_WAIT_QUEUE, 0, 0, arenaType);
            playerOne->GetSession()->SendPacket(&data);
            // Add challenged person
            queueSlot = playerTwo->AddBattlegroundQueueId(BattlegroundMgr::BGQueueTypeId(bg->GetTypeID(), arenaType));
            WorldPacket data2;
            sBattlegroundMgr->BuildBattlegroundStatusPacket(&data2, bg, playerTwo, queueSlot, STATUS_WAIT_QUEUE, 0, 0, arenaType);
            playerTwo->GetSession()->SendPacket(&data2);
        }
        
        if (!GetBattlegroundBracketByLevel(bg->GetMapId(), playerOne->getLevel()))
            return;

        PvPDifficultyEntry const* bracketEntry = GetBattlegroundBracketById(bg->GetMapId(), BG_BRACKET_ID_LAST);
        bg = sBattlegroundMgr->CreateNewBattleground(bgTypeId, bracketEntry, arenaType);
        //bg->SetChallengeType(playercount);

        BattlegroundQueue &bgQueue = sBattlegroundMgr->GetBattlegroundQueue(BattlegroundMgr::BGQueueTypeId(bg->GetTypeID(), arenaType));
        if (playerOne->GetGroup())
        {
            for (GroupReference* itr = playerOne->GetGroup()->GetFirstMember(); itr != NULL; itr = itr->next())
            {
                Player *member = itr->GetSource();
                if (!member)
                    continue;

                AddGroupQueueInfo(bg, HORDE, member, &bgQueue, arenaType);
            }
            for (GroupReference* itr = playerTwo->GetGroup()->GetFirstMember(); itr != NULL; itr = itr->next())
            {
                Player *member = itr->GetSource();
                if (!member)
                    continue;

                AddGroupQueueInfo(bg, ALLIANCE, member, &bgQueue, arenaType);
            }
        }
        else
        {
            AddGroupQueueInfo(bg, HORDE, playerOne, &bgQueue, arenaType);
            AddGroupQueueInfo(bg, ALLIANCE, playerTwo, &bgQueue, arenaType);
        }
        //bg->m_spectateable = spectateable;
        bg->StartBattleground();
    }

    static void AddGroupQueueInfo(Battleground* bg, uint32 Team, Player* plr, BattlegroundQueue* bgQueue, uint8 arenaType)
    {
        uint32 const inviteAcceptWaitTime = bg->isArena()
            ? INVITE_ACCEPT_WAIT_TIME_ARENA
            : INVITE_ACCEPT_WAIT_TIME_BG;

        GroupQueueInfo* ginfo            = new GroupQueueInfo;
        ginfo->BgTypeId                  = bg->GetTypeID();
        ginfo->ArenaType                 = arenaType;
        ginfo->ArenaTeamId               = 0;
        ginfo->IsRated                   = false;
        ginfo->IsInvitedToBGInstanceGUID = 0;
        ginfo->JoinTime                  = getMSTime();
        ginfo->RemoveInviteTime = getMSTime() + inviteAcceptWaitTime;
        ginfo->Team                      = Team;
        ginfo->ArenaTeamRating           = 0;
        ginfo->ArenaMatchmakerRating     = 0;
        ginfo->OpponentsTeamRating       = 0;
        ginfo->OpponentsMatchmakerRating = 0;
        ginfo->Players.clear();
        ginfo->IsTeamChanged = true;

        bg->SetArenaMatchmakerRating(Team, 0);

        PlayerQueueInfo& pl_info = bgQueue->m_QueuedPlayers[plr->GetGUID()];
        pl_info.LastOnlineTime   = getMSTime();
        pl_info.GroupInfo        = ginfo;
        ginfo->Players[plr->GetGUID()] = &pl_info;
        bgQueue->m_QueuedGroups[BG_BRACKET_ID_LAST][Team == HORDE ? BG_QUEUE_ALLIANCE : BG_QUEUE_HORDE].push_back(ginfo);

        plr->AddBattlegroundQueueJoinTime(ginfo->BgTypeId, ginfo->JoinTime);

        bgQueue->InviteGroupToBG(ginfo, bg, ginfo->Team);
    }

};

void AddSC_challenge_commandscript()
{
    new challenge_commandscript();
}
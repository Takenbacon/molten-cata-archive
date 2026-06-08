/*
 * Copyright (C) 2008-2010 TrinityCore <http://www.trinitycore.org/>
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

#include "Battleground.h"
#include "BattlegroundMgr.h"
#include "ArenaTeam.h"
#include "ArenaTeamMgr.h"
#include "ScriptPCH.h"
#include "Chat.h"
#include "GameEventMgr.h"

#define GOSSIP_SENDER_TELEPORT             11
#define GOSSIP_SENDER_PLAYER               12
#define ARENA_TYPE_3v3_SOLO                100

class npc_arenaspectate : public CreatureScript
{
public:
    npc_arenaspectate() : CreatureScript("npc_arenaspectate") { }

    bool OnGossipHello(Player *pPlayer, Creature *pCreature)
    {
        /*if (!sWorld->getBoolConfig(CONFIG_SPECTATOR_ENABLED))
        {
            pPlayer->CLOSE_GOSSIP_MENU();
            pPlayer->GetSession()->SendNotification("Arena Spectating is currently disabled");
            return false;
        }*/

        if (pPlayer->InBattlegroundQueue())
        {
            pPlayer->CLOSE_GOSSIP_MENU();
            pPlayer->GetSession()->SendNotification("Please leave any type of Battleground / Arena Queues");
            return false;
        }

        /*if (pPlayer->_NeedsTeleportToNextMall)
        {
            pPlayer->CLOSE_GOSSIP_MENU();
            pCreature->MonsterWhisper("You can't teleport atm", pPlayer->GetGUID());
            return true;
        }*/

        //if (pPlayer->m_inSpectatorQueue)
        //{
        //    pPlayer->GetSession()->SendNotification("You can't join another game while in the spectator queue");
        //    return true;
        //}

        pPlayer->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Spectate 2vs2 Rated Games above " + IntToStr(GetRatingForBracket(2)) + " MMR(Current open Games :" + IntToStr(sBattlegroundMgr->RatedGamesAboveRating(GetRatingForBracket(2), 2)) +")" , ARENA_TYPE_2v2, 0);
        pPlayer->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Spectate 3vs3 Rated Games above " + IntToStr(GetRatingForBracket(3)) + " MMR(Current open Games :" + IntToStr(sBattlegroundMgr->RatedGamesAboveRating(GetRatingForBracket(3), 3)) +")", ARENA_TYPE_3v3, 0);
        pPlayer->PlayerTalkClass->GetGossipMenu().AddMenuItem(3, GOSSIP_ICON_CHAT, "Spectate game of specific person (Enter player name)", GOSSIP_SENDER_PLAYER, 0, "", 0, true);
        pPlayer->PlayerTalkClass->SendGossipMenu(130303, pCreature->GetGUID());
        pPlayer->Dismount();
        pPlayer->RemoveAurasByType(SPELL_AURA_MOUNTED);
        return true;
    }

    bool OnGossipSelect(Player* pPlayer, Creature* pCreature, uint32 uiSender, uint32 action)
    {
        switch (uiSender)
        {
            case GOSSIP_SENDER_PLAYER:
                pPlayer->CLOSE_GOSSIP_MENU();
                break;
            case GOSSIP_SENDER_TELEPORT:
                pPlayer->CLOSE_GOSSIP_MENU();
                TeleportToGame(pPlayer, pCreature, action);
                break;
            case ARENA_TYPE_2v2:
            case ARENA_TYPE_3v3:
            case ARENA_TYPE_3v3_SOLO:
                pPlayer->PlayerTalkClass->ClearMenus();
                SendGamesWindow(pPlayer, pCreature, uiSender, action);
                break;
        }

        return true;
    }

     bool OnGossipSelectCode(Player* player, Creature* creature, uint32 sender, uint32 action, const char* code)
     {
         Player* findPlayer;
         if (!ChatHandler(player->GetSession()).extractPlayerTarget((char*)code, &findPlayer))
         {
             player->CLOSE_GOSSIP_MENU();
             return true;
         }

         if (findPlayer)
         {
             /*if (findPlayer->DoesntWantToBeSpectated())
             {
                 player->GetSession()->SendNotification("The Player you entered does not want to be spectated");
                 player->CLOSE_GOSSIP_MENU();
                 return true;
             }
             if (player->m_inSpectatorQueue)
             {
                 player->GetSession()->SendNotification("You are already in the queue for a game");
                 return true;
             }*/

             if (findPlayer->InArena())
             {                 
                 Battleground* bg = sBattlegroundMgr->GetBattleground(findPlayer->GetBattlegroundId(), findPlayer->GetBattlegroundTypeId());
                 /*if (!bg->m_spectateable)
                 {
                     player->GetSession()->SendNotification("The player's game can't be spectated");
                     player->CLOSE_GOSSIP_MENU();
                     return true;
                 }*/
                 switch (bg->GetStatus())
                 {
                    case STATUS_WAIT_JOIN:
                    {
                         player->GetSession()->SendNotification("The Player's game didn't start yet, please try again in a few seconds");//you will be ported into the game as soon as it starts");
                         player->CLOSE_GOSSIP_MENU();
                         //player->m_inSpectatorQueue = true;
                         //player->m_spectatorTypeId = bg->GetTypeID();
                         //player->m_spectatorInstanceId = bg->GetInstanceID();
                         //player->m_spectatorGuid = findPlayer->GetGUID();
                         //player->m_spectatorZoneId = findPlayer->GetZoneId();
                         //bg->m_queuedSpectators.push_back(player->GetGUID());
                         return true;
                    }
                    case STATUS_WAIT_LEAVE:
                    {
                        player->GetSession()->SendNotification("The Player's game already ended");
                        return true;
                    }
                    case STATUS_IN_PROGRESS:
                    {
                        player->SetBattlegroundId(findPlayer->GetBattlegroundId(), findPlayer->GetBattlegroundTypeId());
                        HandleSpectatorTeleport(player, bg);
                        break;
                    }
                }
                 
             }
             else
             {
                 player->GetSession()->SendNotification("The Player you entered is currently not in arena");
                 player->CLOSE_GOSSIP_MENU();
                 return true;
             }
         }
         else
         {
             player->GetSession()->SendNotification("No player called like this is currently online");
             player->CLOSE_GOSSIP_MENU();
             return true;
         }

         return true;
     }

    uint32 GetRatingForBracket(uint8 type)
    {
        if (type == 2)
            return 0;
        else
            return 0;
    }

    void HandleSpectatorTeleport(Player* player, Battleground* bg)
    {
        player->SetBattlegroundEntryPoint();
        player->RemovePet(PET_REMOVE_DISMISS);
        if (player->GetGroup())
            player->RemoveFromGroup();
        else
            player->UninviteFromGroup();
        // Teleport player to middle of Arena
        // bg->HandlePlayerUnderMap(player);
        float x, y, z, o;
        bg->GetTeamStartLoc(player->GetBGTeam(), x, y, z, o);
        player->TeleportTo(bg->GetMapId(), x, y, z, o);
        // Enable spectator flag & let all people appear friendly
        player->SetSpectator(true);
    }   

    void SendGamesWindow(Player* pPlayer, Creature* pCreature, uint32 type, uint32 action)
    {
        bool soloGames = type > ARENA_TYPE_5v5;
        switch (type)
        {
            case ARENA_TYPE_3v3_SOLO:
                type = ARENA_TYPE_3v3;
                break;
        }
        bool anyGames = false;
        uint32 space = 12;
        uint32 newGames = 0;
        std::list<Battleground*> spectatorGames;
        for (BattlegroundMgr::BattlegroundDataContainer::iterator it = sBattlegroundMgr->bgDataStore.begin(); it != sBattlegroundMgr->bgDataStore.end(); ++it)
        {
            for (BattlegroundContainer::const_iterator itr = it->second.m_Battlegrounds.begin(); itr != it->second.m_Battlegrounds.end(); ++itr)
            {
                Battleground* bg = itr->second;
                if (!bg || !bg->isArena())
                    continue;

                if (!bg->isRated() || bg->GetArenaType() != type || /*bg->DoesntWantToBeSpectated() ||*/ bg->GetStatus() != STATUS_IN_PROGRESS /*|| !bg->m_spectateable*/)
                    continue;

                uint32 team1mmr = bg->GetArenaMatchmakerRating(ALLIANCE);
                uint32 team2mmr = bg->GetArenaMatchmakerRating(HORDE);
                if (team1mmr > GetRatingForBracket(type) && team2mmr > GetRatingForBracket(type))
                {
                    if (spectatorGames.empty())
                        spectatorGames.push_back(bg);
                    else
                    {
                        std::list<Battleground*>::iterator itrx = spectatorGames.begin();
                        bool inserted = false;
                        while (itrx != spectatorGames.end())
                        {
                            Battleground* bgC = *itrx;
                            if (!bg)
                                continue;
                            uint32 teammmrsum = bgC->GetArenaMatchmakerRating(ALLIANCE) + bgC->GetArenaMatchmakerRating(HORDE);
                            if (!inserted && team1mmr + team2mmr >= teammmrsum)
                            {
                                spectatorGames.insert(itrx, bg);
                                inserted = true;
                            }
                            ++itrx;
                        }
                        if (!inserted)
                            spectatorGames.push_back(bg);
                    }
                    anyGames = true;
                }
            }
        }

        for (std::list<Battleground*>::iterator itrB = spectatorGames.begin(); itrB != spectatorGames.end() && space > 0; ++itrB)
        {
            Battleground* bg = *itrB;
            if (!bg)
                continue;

            if (action > 0 && newGames < action)
            {
                newGames++;
                continue;
            }
                
            std::string teamA;
            std::string teamB;
            for (Battleground::BattlegroundPlayerMap::const_iterator itr2 = bg->GetPlayers().begin(); itr2 != bg->GetPlayers().end(); ++itr2)
            {
                Player* plr = ObjectAccessor::FindPlayer(itr2->first);
                if (!plr)
                    continue;

                if (plr->GetBGTeam() == ALLIANCE)
                {
                    teamA.append(SpecName(plr));
                    teamA.append(ClassName(plr));
                    teamA.append(" ");
                }
                else if (plr->GetBGTeam() == HORDE)
                {
                    teamB.append(SpecName(plr));
                    teamB.append(ClassName(plr));
                    teamB.append(" ");
                }
            }
                
            if (!newGames || newGames == action)
            {
                pPlayer->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, teamA + " (" + IntToStr(bg->GetArenaMatchmakerRating(ALLIANCE)) + ") VS " +
                    teamB + " (" + IntToStr(bg->GetArenaMatchmakerRating(HORDE)) + ")",
                    GOSSIP_SENDER_TELEPORT, bg->GetInstanceID());
                space--;
            }
        }
        if (!space)
            pPlayer->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT,"Next Page" ,type, action + 12);
        if (action >= 12)
            pPlayer->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT,"Previous page" ,type, action - 12);
        pPlayer->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT,"Refresh" ,type, action);
        pPlayer->SEND_GOSSIP_MENU(anyGames ? DEFAULT_GOSSIP_MESSAGE : 130304 ,pCreature->GetGUID());
    }

    std::string ClassName(Player* player)
    {
        switch (player->getClass())
        {
            case CLASS_WARRIOR:
                return "Warr";
                break;
            case CLASS_PALADIN:
                return "Pala";
                break;
            case CLASS_HUNTER:
                return "Hunter";
                break;
            case CLASS_ROGUE:
                return "Rogue";
                break;
            case CLASS_PRIEST:
                return "Priest";
                break;
            case CLASS_DEATH_KNIGHT:
                return "Dk";
                break;
            case CLASS_SHAMAN:
                return "Shaman";
                break;
            case CLASS_MAGE:
                return "Mage";
                break;
            case CLASS_WARLOCK:
                return "Warlock";
                break;
            case CLASS_DRUID:
                return "Druid";
                break;
        }
        return "";
    }

    std::string SpecName(Player* player)
    {
        uint8 currspec = uint8(player->GetActiveSpec());
        switch (player->GetPrimaryTalentTree(currspec))
        {
            case TALENT_TREE_WARRIOR_ARMS:
                return "A";
            case TALENT_TREE_WARRIOR_FURY:
                return "F";
            case TALENT_TREE_WARRIOR_PROTECTION:
                return "P";
            case TALENT_TREE_PALADIN_HOLY:
                return "H";
            case TALENT_TREE_PALADIN_PROTECTION:
                return "P";
            case TALENT_TREE_PALADIN_RETRIBUTION:
                return "R";
            case TALENT_TREE_HUNTER_BEAST_MASTERY:
                return "B";
            case TALENT_TREE_HUNTER_MARKSMANSHIP:
                return "M";
            case TALENT_TREE_HUNTER_SURVIVAL:
                return "S";
            case TALENT_TREE_ROGUE_ASSASSINATION:
                return "A";
            case TALENT_TREE_ROGUE_COMBAT:
                return "C";
            case TALENT_TREE_ROGUE_SUBTLETY:
                return "S";
            case TALENT_TREE_PRIEST_DISCIPLINE:
                return "D";
            case TALENT_TREE_PRIEST_HOLY:
                return "H";
            case TALENT_TREE_PRIEST_SHADOW:
                return "S";
            case TALENT_TREE_DEATH_KNIGHT_BLOOD:
                return "B";
            case TALENT_TREE_DEATH_KNIGHT_FROST:
                return "F";
            case TALENT_TREE_DEATH_KNIGHT_UNHOLY:
                return "U";
            case TALENT_TREE_SHAMAN_ELEMENTAL:
                return "EL";
            case TALENT_TREE_SHAMAN_ENHANCEMENT:
                return "EN";
            case TALENT_TREE_SHAMAN_RESTORATION:
                return "R";
            case TALENT_TREE_MAGE_ARCANE:
                return "A";
            case TALENT_TREE_MAGE_FIRE:
                return "FI";
            case TALENT_TREE_MAGE_FROST:
                return "FR";
            case TALENT_TREE_WARLOCK_AFFLICTION:
                return "A";
            case TALENT_TREE_WARLOCK_DEMONOLOGY:
                return "Demo";
            case TALENT_TREE_WARLOCK_DESTRUCTION:
                return "D";
            case TALENT_TREE_DRUID_BALANCE:
                return "B";
            case TALENT_TREE_DRUID_FERAL_COMBAT:
                return "F";
            case TALENT_TREE_DRUID_RESTORATION:
                return "R";
        }
        return "";
    }

    void TeleportToGame(Player *player, Creature *_Creature, uint32 action)
    {
        if (player->InBattlegroundQueue())
        {
            player->GetSession()->SendNotification("Please leave all battleground/arena queue's before spectating.");
            player->CLOSE_GOSSIP_MENU();
            return;
        }
        else if (player->IsMounted())
        {
            player->GetSession()->SendNotification("Please dismount before spectating.");
            player->CLOSE_GOSSIP_MENU();
            return;
        }        
        Battleground* bg = sBattlegroundMgr->GetBattleground(action, static_cast<BattlegroundTypeId>(0));
        if (bg && bg->isArena() && bg->isRated() && bg->GetStatus() != STATUS_WAIT_LEAVE)
        {
            player->SetBattlegroundId(action, bg->GetTypeID());
            HandleSpectatorTeleport(player, bg);
        }
    }
    std::string IntToStr(int number)
    {
        std::stringstream ss;
        ss << number;
        return ss.str();
    }
};

void AddSC_npc_arenaspectate()
{
    new npc_arenaspectate();
}

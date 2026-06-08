/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2006-2009 ScriptDev2 <https://scriptdev2.svn.sourceforge.net/>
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

/* ScriptData
SDName: Westfall
SD%Complete: 90
SDComment: Quest support: 155, 1651
SDCategory: Westfall
EndScriptData */

/* ContentData
npc_daphne_stilwell
npc_defias_traitor
EndContentData */

#include "GossipDef.h"
#include "GridNotifiers.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptedEscortAI.h"
#include "ScriptedGossip.h"
#include "ScriptMgr.h"
#include "ObjectVisitors.hpp"

/*######
## npc_daphne_stilwell
######*/

enum DaphneStilwell
{
    // Yells
    SAY_DS_START        = 0,
    SAY_DS_DOWN_1       = 1,
    SAY_DS_DOWN_2       = 2,
    SAY_DS_DOWN_3       = 3,
    SAY_DS_PROLOGUE     = 4,

    // Spells
    SPELL_SHOOT         = 6660,

    // Quests
    QUEST_TOME_VALOR    = 1651,

    // Creatures
    NPC_DEFIAS_RAIDER   = 6180,

    // Equips
    EQUIP_ID_RIFLE      = 2511
};

class npc_daphne_stilwell : public CreatureScript
{
public:
    npc_daphne_stilwell() : CreatureScript("npc_daphne_stilwell") { }

    bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
    {
        if (quest->GetQuestId() == QUEST_TOME_VALOR)
        {
            creature->AI()->Talk(SAY_DS_START);

            if (npc_escortAI* pEscortAI = CAST_AI(npc_daphne_stilwell::npc_daphne_stilwellAI, creature->AI()))
                pEscortAI->Start(true, true, player->GetGUID());
        }

        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_daphne_stilwellAI(creature);
    }

    struct npc_daphne_stilwellAI : public npc_escortAI
    {
        npc_daphne_stilwellAI(Creature* creature) : npc_escortAI(creature) { }

        uint32 uiWPHolder;
        uint32 uiShootTimer;

        void Reset() override
        {
            if (HasEscortState(STATE_ESCORT_ESCORTING))
            {
                switch (uiWPHolder)
                {
                    case 7:
                        Talk(SAY_DS_DOWN_1);
                        break;
                    case 8:
                        Talk(SAY_DS_DOWN_2);
                        break;
                    case 9:
                        Talk(SAY_DS_DOWN_3);
                        break;
                }
            }
            else
                uiWPHolder = 0;

            uiShootTimer = 0;
        }

        void WaypointReached(uint32 waypointId) override
        {
            Player* player = GetPlayerForEscort();
            if (!player)
                return;

            uiWPHolder = waypointId;

            switch (waypointId)
            {
                case 4:
                    SetEquipmentSlots(false, EQUIP_NO_CHANGE, EQUIP_NO_CHANGE, EQUIP_ID_RIFLE);
                    me->SetSheath(SHEATH_STATE_RANGED);
                    me->HandleEmoteCommand(EMOTE_STATE_USE_STANDING_NO_SHEATHE);
                    break;
                case 7:
                    me->SummonCreature(NPC_DEFIAS_RAIDER, -11450.836f, 1569.755f, 54.267f, 4.230f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000);
                    me->SummonCreature(NPC_DEFIAS_RAIDER, -11449.697f, 1569.124f, 54.421f, 4.206f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000);
                    me->SummonCreature(NPC_DEFIAS_RAIDER, -11448.237f, 1568.307f, 54.620f, 4.206f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000);
                    break;
                case 8:
                    me->SetSheath(SHEATH_STATE_RANGED);
                    me->SummonCreature(NPC_DEFIAS_RAIDER, -11450.836f, 1569.755f, 54.267f, 4.230f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000);
                    me->SummonCreature(NPC_DEFIAS_RAIDER, -11449.697f, 1569.124f, 54.421f, 4.206f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000);
                    me->SummonCreature(NPC_DEFIAS_RAIDER, -11448.237f, 1568.307f, 54.620f, 4.206f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000);
                    me->SummonCreature(NPC_DEFIAS_RAIDER, -11448.037f, 1570.213f, 54.961f, 4.283f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000);
                    break;
                case 9:
                    me->SetSheath(SHEATH_STATE_RANGED);
                    me->SummonCreature(NPC_DEFIAS_RAIDER, -11450.836f, 1569.755f, 54.267f, 4.230f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000);
                    me->SummonCreature(NPC_DEFIAS_RAIDER, -11449.697f, 1569.124f, 54.421f, 4.206f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000);
                    me->SummonCreature(NPC_DEFIAS_RAIDER, -11448.237f, 1568.307f, 54.620f, 4.206f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000);
                    me->SummonCreature(NPC_DEFIAS_RAIDER, -11448.037f, 1570.213f, 54.961f, 4.283f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000);
                    me->SummonCreature(NPC_DEFIAS_RAIDER, -11449.018f, 1570.738f, 54.828f, 4.220f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000);
                    break;
                case 10:
                    SetRun(false);
                    break;
                case 11:
                    Talk(SAY_DS_PROLOGUE);
                    break;
                case 13:
                    SetEquipmentSlots(true);
                    me->SetSheath(SHEATH_STATE_UNARMED);
                    me->HandleEmoteCommand(EMOTE_STATE_USE_STANDING_NO_SHEATHE);
                    break;
                case 17:
                    player->GroupEventHappens(QUEST_TOME_VALOR, me);
                    break;
            }
        }

        void AttackStart(Unit* who) override
        {
            if (!who)
                return;

            if (me->Attack(who, false))
            {
                me->AddThreat(who, 0.0f);
                me->SetInCombatWith(who);
                who->SetInCombatWith(me);

                me->GetMotionMaster()->MoveChase(who, 30.0f);
            }
        }

        void JustSummoned(Creature* summoned) override
        {
            summoned->AI()->AttackStart(me);
        }

        void Update(const uint32 diff)
        {
            npc_escortAI::UpdateAI(diff);

            if (!UpdateVictim())
                return;

            if (uiShootTimer <= diff)
            {
                uiShootTimer = 1500;

                if (!me->IsWithinDist(me->GetVictim(), ATTACK_DISTANCE))
                    DoCastVictim(SPELL_SHOOT);
            } else uiShootTimer -= diff;
        }
    };
};

/*######
## npc_defias_traitor
######*/
enum DefiasSays
{
    SAY_START                   = 0,
    SAY_PROGRESS                = 1,
    SAY_END                     = 2,
    SAY_AGGRO                   = 3
};


#define QUEST_DEFIAS_BROTHERHOOD    155

class npc_defias_traitor : public CreatureScript
{
public:
    npc_defias_traitor() : CreatureScript("npc_defias_traitor") { }

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_DEFIAS_BROTHERHOOD)
        {
            if (npc_escortAI* pEscortAI = CAST_AI(npc_defias_traitor::npc_defias_traitorAI, creature->AI()))
                pEscortAI->Start(true, true, player->GetGUID());

            creature->AI()->Talk(SAY_START, player->GetGUID());
        }

        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_defias_traitorAI(creature);
    }

    struct npc_defias_traitorAI : public npc_escortAI
    {
        npc_defias_traitorAI(Creature* creature) : npc_escortAI(creature) { Reset(); }

        void WaypointReached(uint32 waypointId) override
        {
            Player* player = GetPlayerForEscort();
            if (!player)
                return;

            switch (waypointId)
            {
                case 35:
                    SetRun(false);
                    break;
                case 36:
                    Talk(SAY_PROGRESS, player->GetGUID());
                    break;
                case 44:
                    Talk(SAY_END, player->GetGUID());
                    player->GroupEventHappens(QUEST_DEFIAS_BROTHERHOOD, me);
                    break;
            }
        }

        void EnterCombat(Unit* who) override
        {
            Talk(SAY_AGGRO, who->GetGUID());
        }

        void Reset() override { }
    };
};

enum homelessStormwindCitizen
{
    QUEST_MURDER_WAS_THE_CASE_THAT_THEY_GAVE_ME  = 26209,
    QUEST_CREDIT_ENTRY                      = 42414,
};

class npc_homeless_stormwind_citizen : public CreatureScript
{
public:
    npc_homeless_stormwind_citizen() : CreatureScript("npc_homeless_stormwind_citizen") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_homeless_stormwind_citizenAI(creature);
    }

    struct npc_homeless_stormwind_citizenAI : public ScriptedAI
    {
        npc_homeless_stormwind_citizenAI(Creature* creature) : ScriptedAI(creature) { Reset(); }

        bool feedingStarted;

        void Reset()
        {
            feedingStarted = false;
            me->RestoreFaction();
            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
        }

        void MoveInLineOfSight(Unit* who)
        {
            if (who->GetEntry() == 42617 && !feedingStarted && who->GetDistance(me) < 7.0f)
            {
                feedingStarted = true;
                float x,y,z;
                who->GetClosePoint(x,y,z, 1.0f, 0.0f, me->GetAngle(who));
                me->GetMotionMaster()->MovePoint(1, x,y,z);
            }

            ScriptedAI::MoveInLineOfSight(who);
        }

        void MovementInform(uint32 type, uint32 id)
        {
            if(type == POINT_MOTION_TYPE && id == 1)
            {
                std::list<Player*> players;
                Trinity::AnyPlayerInObjectRangeCheck checker(me, 10.0f);
                Trinity::PlayerListSearcher<Trinity::AnyPlayerInObjectRangeCheck> searcher(me, players, checker);
                Trinity::VisitNearbyWorldObjects(me, 10.0f, searcher);

                for (std::list<Player*>::iterator itr = players.begin(); itr != players.end(); ++itr)
                    (*itr)->KilledMonsterCredit(42617);

                me->SetStandState(UNIT_STAND_STATE_SIT);
                me->ForcedDespawn(5000);
            }
        }
    };

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF+1:
            case GOSSIP_ACTION_INFO_DEF+2:
            {
                player->CLOSE_GOSSIP_MENU();
                if (urand(0,1))
                {
                    // Must have first completed to trigger second
                    QuestStatusMap::iterator itr = player->getQuestStatusMap().find(QUEST_MURDER_WAS_THE_CASE_THAT_THEY_GAVE_ME);
                    if (itr == player->getQuestStatusMap().end())
                        return false;

                    for (uint32 i = 0; i < 4; ++i)
                    {
                        if (itr->second.CreatureOrGOCount[i] == 0)
                        {
                            creature->AI()->Talk(i);
                            creature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                            creature->ForcedDespawn(10000);
                            player->KilledMonsterCredit(QUEST_CREDIT_ENTRY + i);
                            break;
                        }
                    }
                }
                else
                {
                    creature->setFaction(14);
                    creature->AI()->AttackStart(player);
                }
                break;
            }
        }
        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (player->GetQuestStatus(QUEST_MURDER_WAS_THE_CASE_THAT_THEY_GAVE_ME) == QUEST_STATUS_INCOMPLETE)
        {
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Did you see who killed the Furlbrows?", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF+1);
            player->ADD_GOSSIP_ITEM_EXTENDED(GOSSIP_ICON_CHAT, "Maybe a couple of copper will loosen your tongue? Now tell me, did you see who killed the Furlbrows?", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF+2, "Are you sure you want to give this hobo money?", 2, false);
        }

        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());

        return true;
    }
};

enum oldHouse
{
    NPC_GLUBTOK             = 42492,
    NPC_SHADOWY_APARITION   = 42515,
    SPELL_SUMMON_GLUBTOK    = 79263,
    SPELL_SUMMON_APARITION  = 79265,
};
class npc_two_shoed_lous_old_house : public CreatureScript
{
public:
    npc_two_shoed_lous_old_house() : CreatureScript("npc_two_shoed_lous_old_house") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_two_shoed_lous_old_houseAI(creature);
    }

    struct npc_two_shoed_lous_old_houseAI : public ScriptedAI
    {
        npc_two_shoed_lous_old_houseAI(Creature* creature) : ScriptedAI(creature) { Reset(); }

        uint32 eventId;
        uint32 eventTimer;

        void Reset()
        {
            eventId = 0;
            eventTimer = 3000;
        }

        void DoTalk(uint32 entry, uint8 id)
        {
            if (Creature* target = GetClosestCreatureWithEntry(me, entry, 50.f))
                target->AI()->Talk(id);
        }

        void UpdateAI(uint32 diff)
        {
            if (eventId)
            {
                if (eventTimer <= diff)
                {
                    switch(eventId)
                    {
                        case 1:
                            DoTalk(NPC_GLUBTOK, 0);
                            eventTimer = 5000;
                            break;
                        case 2:
                            DoTalk(NPC_SHADOWY_APARITION, 0);
                            eventTimer = 10000;
                            break;
                        case 3:
                            DoTalk(NPC_GLUBTOK, 1);
                            eventTimer = 5000;
                            break;
                        case 4:
                            DoTalk(NPC_SHADOWY_APARITION, 1);
                            eventTimer = 7000;
                            break;
                        case 5:
                            DoTalk(NPC_SHADOWY_APARITION, 2);
                            eventTimer = 9000;
                            break;
                        case 6:
                            DoTalk(NPC_GLUBTOK, 2);
                            eventTimer = 4000;
                            break;
                        case 7:
                            DoTalk(NPC_SHADOWY_APARITION, 3);
                            eventTimer = 6000;
                            break;
                        case 8:
                            DoTalk(NPC_GLUBTOK, 3);
                            eventTimer = 5000;
                            break;
                        case 9:
                            DoTalk(NPC_GLUBTOK, 4);
                            eventTimer = 4000;
                            break;
                        case 10:
                            DoTalk(NPC_SHADOWY_APARITION, 4);
                            eventTimer = 6000;
                            break;
                        case 11:
                            DoTalk(NPC_SHADOWY_APARITION, 5);
                            eventTimer = 3000;
                            break;
                        case 12:
                            {
                                if (Player * player = me->GetCharmerOrOwnerPlayerOrPlayerItself())
                                    player->AreaExploredOrEventHappens(26228);

                                if (Creature* aparition = GetClosestCreatureWithEntry(me, NPC_SHADOWY_APARITION, 50.f))
                                    aparition->ForcedDespawn(1000);
                                if (Creature* aparition = GetClosestCreatureWithEntry(me, NPC_GLUBTOK, 50.f))
                                    aparition->ForcedDespawn(2000);

                                me->ForcedDespawn(1000);
                            }
                            break;
                    }
                    ++eventId;
                }
                else
                    eventTimer -= diff;
            }
        }

        void PassengerBoarded(Unit* unit, int8 /*seat*/, bool apply)
        {
            if (apply)
            {
                // Already summoned - do not re-summon
                if (Creature* aparition = GetClosestCreatureWithEntry(me, NPC_GLUBTOK, 50.f))
                    return;

                DoCast(SPELL_SUMMON_GLUBTOK);
                DoCast(SPELL_SUMMON_APARITION);
                eventId = 1;
            }
        }
    };
};

enum lous_parting
{
    LOUS_PARTING_QUEST      = 26232,
    LOUS_PARTING_CREDIT     = 42417,
    NPC_THUG                = 42387,
};

class npc_lous_parting_thoughts_trigger : public CreatureScript
{
public:
    npc_lous_parting_thoughts_trigger() : CreatureScript("npc_lous_parting_thoughts_trigger") { }

    struct npc_lous_parting_thoughts_triggerAI : public ScriptedAI
    {
        npc_lous_parting_thoughts_triggerAI(Creature* creature) : ScriptedAI(creature) { }

        bool isEventStarted;
        uint8 eventCounter;
        uint32 checkTimer;
        ObjectGuid playerGUID;
        ObjectGuid thugGUID[4];

        void Reset() override
        {
            isEventStarted = false;
            eventCounter = 0;
            checkTimer = 1000;
            playerGUID.Clear();
            for (uint8 i = 0; i < 4; ++i)
                thugGUID[i].Clear();
        }

        void MoveInLineOfSight(Unit* who)
        {
            if (who->GetDistance2d(me) > 8.5f)
                return;

            if (Player * const player = who->ToPlayer())
            {
                if (player->GetQuestStatus(LOUS_PARTING_QUEST) != QUEST_STATUS_INCOMPLETE || isEventStarted)
                    return;

                StartEvent(player->GetGUID());
            }
        }

        void StartEvent(ObjectGuid guid)
        {
            playerGUID = guid;
            isEventStarted = true;

            std::list<Creature*> thugList;
            {
                GetCreatureListWithEntryInGrid(thugList, me, NPC_THUG, 10.f);
                if (thugList.size() != 4)
                {
                    // Event must start only when all 4 thugs are found
                    Reset();
                    return;
                }
                int32 counter = 0;
                for (auto itr : thugList)
                    thugGUID[counter++] = itr->GetGUID();
            }
        }

        void ThugEvent(uint32 id, uint32 talkId)
        {
            if (id == 3) // Simple talk event finished
            {
                bool isAlive = false;
                for (int i = 0; i < 4; ++i)
                {
                    if (Creature* const thug = me->GetCreature(*me, thugGUID[i]))
                    {
                        if (!talkId)
                        {
                            thug->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                            if (Player * const player = me->GetPlayer(*me, playerGUID))
                                thug->AI()->AttackStart(player);
                        }
                        else if (thug->IsAlive())
                        {
                            isAlive = true;
                            break;
                        }
                    }
                }
                if (talkId && !isAlive)
                {
                    if (Player * const player = me->GetPlayer(*me, playerGUID))
                    {
                        player->RewardPlayerAndGroupAtEvent(LOUS_PARTING_CREDIT, player);
                        Reset();
                    }
                }
            }
            else if (Creature* const thug = me->GetCreature(*me, thugGUID[id]))
                thug->AI()->Talk(talkId);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!isEventStarted)
                return;

            if (checkTimer <= diff)
            {
                switch (eventCounter)
                {
                case 0:
                    ThugEvent(0, 0);
                    checkTimer = 5000;
                    break;
                case 1:
                    ThugEvent(1, 1);
                    checkTimer = 5000;
                    break;
                case 2:
                    ThugEvent(1, 2);
                    checkTimer = 10000;
                    break;
                case 3:
                    ThugEvent(2, 3);
                    checkTimer = 4000;
                    break;
                case 4:
                    ThugEvent(0, 4);
                    checkTimer = 6000;
                    break;
                case 5:
                    ThugEvent(0, 5);
                    checkTimer = 4000;
                    break;
                case 6:
                    ThugEvent(0, 6);
                    checkTimer = 2000;
                    break;
                case 7:
                    ThugEvent(3, 0);
                    checkTimer = 5000;
                    break;
                case 8:
                    {
                        ThugEvent(3, 1);
                        checkTimer = 5000;
                        return; // Don't increase counter to repeat-check if all thugs are dead and send credit
                    }
                }
                ++eventCounter;
            }
            else
                checkTimer -= diff;
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_lous_parting_thoughts_triggerAI(creature);
    }
};

void AddSC_westfall()
{
    new npc_daphne_stilwell();
    new npc_defias_traitor();
    new npc_homeless_stormwind_citizen();
    new npc_two_shoed_lous_old_house();
    new npc_lous_parting_thoughts_trigger();
}

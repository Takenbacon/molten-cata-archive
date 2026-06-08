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
SDName: Mulgore
SD%Complete: 100
SDComment: Support for quest: 11129, 861
SDCategory: Mulgore
EndScriptData */

/* ContentData
npc_skorn_whitecloud
npc_kyle_frenzied
EndContentData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "Player.h"
#include "SpellInfo.h"
#include "MovementGenerator.h"

/*######
# npc_skorn_whitecloud
######*/

#define GOSSIP_SW "Tell me a story, Skorn."

class npc_skorn_whitecloud : public CreatureScript
{
public:
    npc_skorn_whitecloud() : CreatureScript("npc_skorn_whitecloud") { }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
    {
        player->PlayerTalkClass->ClearMenus();
        if (action == GOSSIP_ACTION_INFO_DEF)
            player->SEND_GOSSIP_MENU(523, creature->GetGUID());

        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (!player->GetQuestRewardStatus(770))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SW, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);

        player->SEND_GOSSIP_MENU(522, creature->GetGUID());

        return true;
    }

};

/*#####
# npc_kyle_frenzied
######*/

enum KyleFrenzied
{
    EMOTE_SEE_LUNCH         = 0,
    EMOTE_EAT_LUNCH         = 1,
    EMOTE_DANCE             = 2,

    SPELL_LUNCH             = 42222,
    GO_LUNCH                = 186265,

    NPC_KYLE_FRENZIED       = 23616,
    NPC_KYLE_FRIENDLY       = 23622,

    EVENT_MOVE_TO_FOOD      = 1,
    EVENT_EAT,
    EVENT_FRIENDLY,
    EVENT_DANCE,
    EVENT_RESET,
};

class npc_kyle_frenzied : public CreatureScript
{
public:
    npc_kyle_frenzied() : CreatureScript("npc_kyle_frenzied") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_kyle_frenziedAI (creature);
    }

    struct npc_kyle_frenziedAI : public ScriptedAI
    {
        npc_kyle_frenziedAI(Creature* creature) : ScriptedAI(creature), EventActive(false) { }

        void InitializeAI() override { }

        void Reset()
        {
            me->UpdateEntry(NPC_KYLE_FRENZIED);
            EventActive = false;
            PlayerGUID.Clear();
            LunchGUID.Clear();
            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
            me->ClearUnitState(UNIT_STATE_NOT_MOVE);
            me->GetMotionMaster()->GetMotionSlot(MOTION_SLOT_IDLE)->Reset(me);
            std::list<GameObject*> list;
            me->GetGameObjectListWithEntryInGrid(list, GO_LUNCH, 200.0f);
            for (auto& go : list)
                go->Delete();
        }

        void SpellHit(Unit* caster, SpellInfo const* Spell)
        {
            if (!EventActive && Spell->Id == SPELL_LUNCH)
            {
                if (Player* player = caster->ToPlayer())
                {
                    PlayerGUID = player->GetGUID();
                    me->GetMotionMaster()->MoveDistract(5000);
                    EventActive = true;
                    me->AddUnitState(UNIT_STATE_NOT_MOVE);
                    me->SetFacingToObject(player);
                    events.ScheduleEvent(EVENT_MOVE_TO_FOOD, 4000);
                    events.ScheduleEvent(EVENT_RESET, 50000);
                    Talk(EMOTE_SEE_LUNCH, PlayerGUID);
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_CREATURE_SPECIAL);
                }

            }
        }

        void UpdateAI(uint32 diff)
        {
            if (EventActive)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MOVE_TO_FOOD:
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                            if (Player* player = ObjectAccessor::GetPlayer(*me, PlayerGUID))
                            {
                                if (GameObject* go = player->FindNearestGameObject(GO_LUNCH, 100.0f))
                                {
                                    LunchGUID = go->GetGUID();
                                    me->GetMotionMaster()->MoveSplinePoint(go->GetPositionX(), go->GetPositionY(), go->GetPositionZ(), 0.0f, false, false, (Unit*)0, 0.0f, false, true);
                                }
                            }

                            events.ScheduleEvent(EVENT_EAT, me->GetSplineDuration() + 500);
                            break;
                        case EVENT_EAT:
                            if (Player* player = ObjectAccessor::GetPlayer(*me, PlayerGUID))
                                player->TalkedToCreature(me->GetEntry(), me->GetGUID());
                            Talk(EMOTE_EAT_LUNCH, PlayerGUID);
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_USE_STANDING);
                            events.ScheduleEvent(EVENT_FRIENDLY, 5000);
                            break;
                        case EVENT_FRIENDLY:
                            DespawnGO(LunchGUID);
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                            me->UpdateEntry(NPC_KYLE_FRIENDLY);
                            events.ScheduleEvent(EVENT_DANCE, 3000);
                            break;
                        case EVENT_DANCE:
                            Talk(EMOTE_DANCE);
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_DANCESPECIAL);
                            events.RescheduleEvent(EVENT_RESET, 15000);
                            break;
                        case EVENT_RESET:
                            Reset();
                            break;
                    }
                }
            }
        }

    private:
        bool EventActive;
        ObjectGuid PlayerGUID;
        ObjectGuid LunchGUID;
        EventMap events;
    };
};

void AddSC_mulgore()
{
    new npc_skorn_whitecloud();
    new npc_kyle_frenzied();
}

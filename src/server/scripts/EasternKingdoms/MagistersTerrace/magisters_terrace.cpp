/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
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

#include "ScriptedGossip.h"
#include "magisters_terrace.h"
#include "../SunwellPlateau/sunwell_plateau.h"

/*######
## npc_kalecgos
######*/

#define GOSSIP_ITEM_KAEL_1      "Who are you?"
#define GOSSIP_ITEM_KAEL_2      "What can we do to assist you?"
#define GOSSIP_ITEM_KAEL_3      "What brings you to the Sunwell?"
#define GOSSIP_ITEM_KAEL_4      "You're not alone here?"
#define GOSSIP_ITEM_KAEL_5      "What would Kil'jaeden want with a mortal woman?"

Position const afKaelLandPoint = {225.045f, -276.236f, -5.434f, 0.0f};

class npc_kalecgos : public CreatureScript
{
public:
    npc_kalecgos() : CreatureScript("npc_kalecgos") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        if (creature->GetMapId() == 580)
            return GetSunwellPlateauAI<ai_impl>(creature);

        return new npc_kalecgosAI(creature);
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();

        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF:
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_KAEL_2, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
                player->SEND_GOSSIP_MENU(12500, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF + 1:
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_KAEL_3, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
                player->SEND_GOSSIP_MENU(12502, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF + 2:
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_KAEL_4, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 3);
                player->SEND_GOSSIP_MENU(12606, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF + 3:
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_KAEL_5, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 4);
                player->SEND_GOSSIP_MENU(12607, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF + 4:
                player->SEND_GOSSIP_MENU(12608, creature->GetGUID());
                break;
        }

        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_KAEL_1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
        player->SEND_GOSSIP_MENU(12498, creature->GetGUID());

        return true;
    }

    class ai_impl : public ScriptedAI
    {
    public:
        ai_impl(Creature* pCreature) : ScriptedAI(pCreature), eventCount(0) {}

        void InitializeAI()
        {
            events.ScheduleEvent(1, 2500);
            me->SetCanFly(true);
            me->SetDisableGravity(true);
            me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_HOVER);
        }

        void ExecuteEvent()
        {
            switch (eventCount)
            {
            case 0:
                me->GetMotionMaster()->MoveSplinePoint(aKalecWps[1], 18.f, true, true, NULL, 5.046326f);
                events.ScheduleEvent(1, me->GetSplineDuration() + 3500);
                break;
            case 1:
                Talk(0);
                events.ScheduleEvent(1, 6000);
                break;
            case 2:
                me->GetMotionMaster()->MoveSplinePoint(aKalecWps[2], 18.f, true, true, NULL, 5.615744f);
                events.ScheduleEvent(1, me->GetSplineDuration());
                break;
            case 3:
                DoCast(46650);
                events.ScheduleEvent(1, 4000);
                break;
            case 4:
                me->GetMotionMaster()->MoveSplinePoint(aKalecWps[3], 24.f, true, true, NULL, 6.110538f);
                me->DespawnOrUnsummon(me->GetSplineDuration());
                break;
            default:
                break;
            }
            ++eventCount;
        }

        void UpdateAI(uint32 uiDiff)
        {
            events.Update(uiDiff);

            if (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent();
        }

    private:
        EventMap events;
        uint8 eventCount;
    };

    struct npc_kalecgosAI : public ScriptedAI
    {
        npc_kalecgosAI(Creature* creature) : ScriptedAI(creature)
        {
            m_uiTransformTimer = 60000;
        }

        uint32 m_uiTransformTimer;

        enum Spells
        {
            SPELL_TRANSFORM_TO_KAEL     = 44670,
            NPC_KAEL                    = 24848     // Human form entry
        };

        void InitializeAI() override
        {
            me->GetMotionMaster()->MoveLand(0, afKaelLandPoint);
            if (InstanceScript* instance = me->GetInstanceScript())
                instance->SetData(DATA_CINEMATIC, IN_PROGRESS);
        }

        void UpdateAI(uint32 uiDiff) override
        {
            if (m_uiTransformTimer)
            {
                if (m_uiTransformTimer <= uiDiff)
                {
                    if (InstanceScript* instance = me->GetInstanceScript())
                    {
                        instance->SetData(DATA_CINEMATIC, DONE);
                        instance->DoGivePlayersQuestCredit(11490, 25042);   // The Scryer's Scryer
                    }

                    // Transform and update entry, now ready for quest/read gossip
                    DoCast(me, SPELL_TRANSFORM_TO_KAEL, false);
                    me->UpdateEntry(NPC_KAEL);

                    m_uiTransformTimer = 0;
                }
                else
                    m_uiTransformTimer -= uiDiff;
            }
        }
    };
};

void AddSC_magisters_terrace()
{
    new npc_kalecgos();
}

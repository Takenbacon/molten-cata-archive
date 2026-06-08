/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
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

#include "ScriptedCreature.h"
#include "sunwell_plateau.h"

/*######
## npc_prophet_velen
######*/

enum ProphetSpeeches
{
    PROPHET_SAY1 = -1580099,
    PROPHET_SAY2 = -1580100,
    PROPHET_SAY3 = -1580101,
    PROPHET_SAY4 = -1580102,
    PROPHET_SAY5 = -1580103,
    PROPHET_SAY6 = -1580104,
    PROPHET_SAY7 = -1580105,
    PROPHET_SAY8 = -1580106
};

enum LiadrinnSpeeches
{
    LIADRIN_SAY1 = -1580107,
    LIADRIN_SAY2 = -1580108,
    LIADRIN_SAY3 = -1580109
};

/*######
## npc_captain_selana
######*/

#define CS_GOSSIP1 "Give me a situation report, Captain."
#define CS_GOSSIP2 "What went wrong?"
#define CS_GOSSIP3 "Why did they stop?"
#define CS_GOSSIP4 "Your insight is appreciated."

enum PurificationIds
{
    GO_QUEL_DELAR               = 201794,
    NPC_SUNWELL_VISUAL_BUNNY    = 37000,
    NPC_SUNWELL_HONOR_GUARD     = 37781,
    NPC_ROMMATH                 = 37763,
    NPC_GALIROS                 = 38056,
    NPC_THERON                  = 37764,
    NPC_AURIC                   = 37765,
};

class npc_grand_magister_rommath : public CreatureScript
{
public:
    npc_grand_magister_rommath() : CreatureScript("npc_grand_magister_rommath") { }

    CreatureAI *GetAI(Creature *creature) const
    {
        return new npc_grand_magister_rommathAI(creature);
    }

    struct npc_grand_magister_rommathAI : public NullCreatureAI
    {
        npc_grand_magister_rommathAI(Creature *c) : NullCreatureAI(c)
        {
            announced = false;
            started = false;
            me->SetReactState(REACT_AGGRESSIVE);
        }

        EventMap events;
        bool announced;
        bool started;
        ObjectGuid playerGUID;

        void MoveInLineOfSight(Unit* who)
        {
            if (!announced && who->GetTypeId() == TYPEID_PLAYER && who->GetPositionZ() < 30.0f)
            {
                announced = true;
                playerGUID = who->GetGUID();

                if (Creature* galiros = me->FindNearestCreature(NPC_GALIROS, 100.0f, true))
                    galiros->AI()->Talk(0, who);
            }
        }

        void DoAction(int32 a)
        {
            if (a == -1)
            {
                me->setActive(true);

                me->SummonGameObject(GO_QUEL_DELAR, 1688.24f, 621.769f, 29.1745f, 0.523177f, 0.0f, 0.0f, 0.0f, 0.0f, 86400);
                me->SummonCreature(NPC_SUNWELL_VISUAL_BUNNY, 1688.24f, 621.769f, 29.1745f, 0.523177f, TEMPSUMMON_MANUAL_DESPAWN);

                events.ScheduleEvent(1, 1000);
                events.ScheduleEvent(2, 4000);
                events.ScheduleEvent(3, 10000);
                events.ScheduleEvent(4, 17000);
                events.ScheduleEvent(5, 20000);
                events.ScheduleEvent(6, 28000);
                events.ScheduleEvent(7, 37000);
                events.ScheduleEvent(8, 44000);
                events.ScheduleEvent(9, 52000);
                events.ScheduleEvent(10, 60000);
                events.ScheduleEvent(11, 66000);
                events.ScheduleEvent(12, 76000);
                events.ScheduleEvent(13, 80000);
            }
        }

        void UpdateAI(uint32 diff)
        {
            if (!me->isActiveObject())
                return;

            events.Update(diff);

            switch (events.ExecuteEvent())
            {
                case 1:
                    if (Creature* c = me->FindNearestCreature(NPC_SUNWELL_HONOR_GUARD, 60.0f, true))
                        c->AI()->Talk(0);
                    break;
                case 2:
                    if (Creature* c = me->FindNearestCreature(NPC_THERON, 60.0f, true))
                        c->AI()->Talk(0);
                    break;
                case 3:
                    if (Creature* theron = me->FindNearestCreature(NPC_THERON, 60.0f, true))
                        theron->GetMotionMaster()->MoveSplinePath(1, false, true);

                    if (Creature* auric = me->FindNearestCreature(NPC_AURIC, 60.0f, true))
                        auric->GetMotionMaster()->MoveSplinePath(1, false, true);

                    me->GetMotionMaster()->MoveSplinePath(1, false, true);
                    break;
                case 4:
                    Talk(0);
                    break;
                case 5:
                    if (Creature* theron = me->FindNearestCreature(NPC_THERON, 60.0f, true))
                        theron->AI()->Talk(1);
                    break;
                case 6:
                    if (Creature* theron = me->FindNearestCreature(NPC_THERON, 60.0f, true))
                        theron->AI()->Talk(2, ObjectAccessor::GetPlayer(*me, playerGUID));
                    break;
                case 7:
                    Talk(1, playerGUID);
                    break;
                case 8:
                    Talk(2);
                    break;
                case 9:
                    Talk(3);
                    break;
                case 10:
                    if (Creature* auric = me->FindNearestCreature(NPC_AURIC, 60.0f, true))
                        auric->AI()->Talk(0);
                    break;
                case 11:
                    if (Creature* auric = me->FindNearestCreature(NPC_AURIC, 60.0f, true))
                        auric->AI()->Talk(1);
                    break;
                case 12:
                    if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                        Talk(player->GetTeamId() == TEAM_ALLIANCE ? 5 : 4, player);
                    break;
                case 13:
                    if (Creature* bunny = me->FindNearestCreature(NPC_SUNWELL_VISUAL_BUNNY, 60.0f, true))
                        bunny->DespawnOrUnsummon();

                    if (GameObject* go = me->FindNearestGameObject(GO_QUEL_DELAR, 60.0f))
                        go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                    if (Creature* theron = me->FindNearestCreature(NPC_THERON, 60.0f, true))
                        theron->GetMotionMaster()->MoveTargetedHome(false);

                    if (Creature* auric = me->FindNearestCreature(NPC_AURIC, 60.0f, true))
                        auric->GetMotionMaster()->MoveTargetedHome(false);

                    me->GetMotionMaster()->MoveTargetedHome(false);
                    me->setActive(false);
                    break;
            }
        }
    };
};

class spell_cleanse_quel_delar : public SpellScriptLoader
{
public:
    spell_cleanse_quel_delar() : SpellScriptLoader("spell_cleanse_quel_delar") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void OnEffect(SpellEffIndex effIndex)
        {
            if (Unit* caster = GetCaster())
                if (Creature* c = caster->FindNearestCreature(NPC_ROMMATH, 50.0f, true))
                    c->AI()->DoAction(-1);
        }

        void Register()
        {
            OnEffectLaunch += SpellEffectFn(spell_script_impl::OnEffect, EFFECT_0, SPELL_EFFECT_SEND_EVENT);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_script_impl();
    }
};

void AddSC_sunwell_plateau() 
{
    new npc_grand_magister_rommath();
    new spell_cleanse_quel_delar();
}

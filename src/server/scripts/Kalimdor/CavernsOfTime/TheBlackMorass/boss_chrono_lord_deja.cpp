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

#include "ScriptedCreature.h"
#include "the_black_morass.h"

class boss_chrono_lord_deja : public CreatureScript
{
public:
    boss_chrono_lord_deja() : CreatureScript("boss_chrono_lord_deja") { }

    struct boss_chrono_lord_dejaAI : public BossAI
    {
        boss_chrono_lord_dejaAI(Creature* creature) : BossAI(creature, BOSS_CHRONO_LORD_DEJA) { }

        enum Deja
        {
            SAY_ENTER                   = 0,
            SAY_AGGRO                   = 1,
            SAY_BANISH                  = 2,
            SAY_SLAY                    = 3,
            SAY_DEATH                   = 4,

            SPELL_ARCANE_BLAST          = 31457,
            H_SPELL_ARCANE_BLAST        = 38538,
            SPELL_ARCANE_DISCHARGE      = 31472,
            H_SPELL_ARCANE_DISCHARGE    = 38539,
            SPELL_TIME_LAPSE            = 31467,
            SPELL_ATTRACTION            = 38540,

            EVENT_ARCANE_BLAST          = 1,
            EVENT_TIME_LAPSE            = 2,
            EVENT_ARCANE_DISCHARGE      = 3,
            EVENT_ATTRACTION            = 4
        };

        void InitializeAI() override
        {
            Talk(SAY_ENTER);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_TIME_LAPSE, urand(10000, 15000));
            events.ScheduleEvent(EVENT_ARCANE_DISCHARGE, urand(20000, 30000));
            events.ScheduleEvent(IsHeroic() ? EVENT_ATTRACTION : EVENT_ARCANE_BLAST, urand(16000, 21000));

            Talk(SAY_AGGRO);
            _EnterCombat();
        }

        void MoveInLineOfSight(Unit* who) override

        {
            //Despawn Time Keeper
            if (who->GetTypeId() == TYPEID_UNIT && who->GetEntry() == NPC_TIME_KEEPER && me->IsWithinDistInMap(who, 20.0f))
            {
                Talk(SAY_BANISH);
                me->Kill(who);
                return;
            }

            BossAI::MoveInLineOfSight(who);
        }

        void KilledUnit(Unit* who) override
        {
            if (who->GetTypeId() == TYPEID_PLAYER)
                Talk(SAY_SLAY);
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(SAY_DEATH);
            _JustDied();
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_ARCANE_BLAST:
                        DoCastVictim(IsHeroic() ? H_SPELL_ARCANE_BLAST : SPELL_ARCANE_BLAST);
                        if (!IsHeroic())
                            events.ScheduleEvent(EVENT_ARCANE_BLAST, urand(15000, 25000));
                        break;
                    case EVENT_TIME_LAPSE:
                        Talk(SAY_BANISH);
                        DoCast(me, SPELL_TIME_LAPSE);
                        events.ScheduleEvent(EVENT_TIME_LAPSE, urand(15000, 25000));
                        break;
                    case EVENT_ARCANE_DISCHARGE:
                        DoCast(SelectTarget(SELECT_TARGET_RANDOM), IsHeroic() ? H_SPELL_ARCANE_DISCHARGE : SPELL_ARCANE_DISCHARGE);
                        events.ScheduleEvent(EVENT_ARCANE_DISCHARGE, urand(20000, 30000));
                        break;
                    case EVENT_ATTRACTION: // Heroic
                        DoCast(me, SPELL_ATTRACTION);
                        events.ScheduleEvent(EVENT_ARCANE_BLAST, 4000);
                        events.ScheduleEvent(EVENT_ATTRACTION, urand(20000, 25000));
                        break;
                    default:
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

        void EnterEvadeMode() override
        {
            if (!me->IsAlive())
                return;

            me->RemoveAllAurasExcept(SPELL_RIFT_CHANNEL);

            me->DeleteThreatList();
            me->CombatStop(true);
            me->LoadCreaturesAddon();
            me->SetLootRecipient(NULL);
            me->ResetPlayerDamageReq();
            me->SetLastHitLocation(me->GetHomePosition());

            if (me->IsInEvadeMode() && !me->GetEvadeTimer())
                return;

            me->StopMoving();
            me->GetMotionMaster()->MoveIdle();
            me->GetMotionMaster()->Clear();
            me->InterruptNonMeleeSpells(true);
            float x, y, z, o;
            me->GetHomePosition(x, y, z, o);
            me->NearTeleportTo(x, y, z, o);
            me->SetHealth(me->GetMaxHealth());
            JustReachedHome();
            Reset();
        }

        void JustReachedHome() override
        {
            if (Creature* rift = me->FindNearestCreature(NPC_TIME_RIFT, 30.0f))
                DoCast(rift, SPELL_RIFT_CHANNEL, true);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_chrono_lord_dejaAI>(creature);
    }
};

void AddSC_boss_chrono_lord_deja()
{
    new boss_chrono_lord_deja();
}

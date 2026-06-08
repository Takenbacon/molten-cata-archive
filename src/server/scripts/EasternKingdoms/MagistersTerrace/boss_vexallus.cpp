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
#include "magisters_terrace.h"

class boss_vexallus : public CreatureScript
{
public:
    boss_vexallus() : CreatureScript("boss_vexallus") { }

    struct boss_vexallusAI : public BossAI
    {
        boss_vexallusAI(Creature* creature) : BossAI(creature, DATA_VEXALLUS)
        {
            _intervalHealthAmount = 1;
            _enraged = false;
        }

        enum Vexallus
        {
            SAY_AGGRO                       = 0,
            SAY_ENERGY,
            SAY_OVERLOAD,
            SAY_KILL,
            EMOTE_DISCHARGE_ENERGY,

            SPELL_CHAIN_LIGHTNING           = 44318,
            SPELL_OVERLOAD                  = 44352,
            SPELL_ARCANE_SHOCK              = 44319,

            SPELL_SUMMON_PURE_ENERGY        = 44322, // mod scale -10
            H_SPELL_SUMMON_PURE_ENERGY1     = 46154, // mod scale -5
            H_SPELL_SUMMON_PURE_ENERGY2     = 46159, // mod scale -5

            EVENT_CHAIN_LIGHTNING           = 1,
            EVENT_ARCANE_SHOCK,

            INTERVAL_MODIFIER               = 15,
            INTERVAL_SWITCH                 = 6
        };

        void Reset() override
        {
            _Reset();
            _intervalHealthAmount = 1;
            _enraged = false;
        }

        void KilledUnit(Unit* /*victim*/) override
        {
            Talk(SAY_KILL);
        }
        
        void EnterCombat(Unit* /*who*/) override
        {
            Talk(SAY_AGGRO);
            _EnterCombat();

            events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 8000);
            events.ScheduleEvent(EVENT_ARCANE_SHOCK, 5000);
        }

        void JustSummoned(Creature* summoned) override
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                summoned->GetMotionMaster()->MoveFollow(target, 0, 0);

            summons.Summon(summoned);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            // increase amount, unless we're at 10%, then we switch and return
            if (!_enraged && HealthBelowPct(20))
            {
                _enraged = true;
                events.Reset();
                DoCast(me, SPELL_OVERLOAD, true);
            }

            // 85%, 70%, 55%, 40%, 25%, 10%
            if (HealthBelowPct(100 - INTERVAL_MODIFIER * _intervalHealthAmount))
            {
                ++_intervalHealthAmount;

                Talk(SAY_ENERGY);
                Talk(EMOTE_DISCHARGE_ENERGY);

                if (IsHeroic())
                {
                    DoCast(me, H_SPELL_SUMMON_PURE_ENERGY1, true);
                    DoCast(me, H_SPELL_SUMMON_PURE_ENERGY2), true;
                }
                else
                    DoCast(me, SPELL_SUMMON_PURE_ENERGY, true);
            }
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_CHAIN_LIGHTNING:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true), SPELL_CHAIN_LIGHTNING);
                    events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 8000);
                    break;
                case EVENT_ARCANE_SHOCK:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 20.0f, true), SPELL_ARCANE_SHOCK);
                    events.ScheduleEvent(EVENT_ARCANE_SHOCK, 8000);
                    break;
            }
        }

    private:
        uint32 _intervalHealthAmount;
        bool _enraged;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_vexallusAI>(creature);
    };
};

class npc_pure_energy : public CreatureScript
{
    public:
        npc_pure_energy() : CreatureScript("npc_pure_energy") { }

        struct npc_pure_energyAI : public ScriptedAI
        {
            npc_pure_energyAI(Creature* creature) : ScriptedAI(creature)
            {
                me->SetDisplayId(me->GetCreatureTemplate()->Modelid1);
            }

            enum NpcPureEnergy
            {
                SPELL_ENERGY_BOLT               = 46156,
                SPELL_ENERGY_FEEDBACK           = 44335,
                SPELL_PURE_ENERGY_PASSIVE       = 44326
            };

            void JustDied(Unit* killer) override
            {
                killer->CastSpell(killer, SPELL_ENERGY_FEEDBACK, true);
                me->RemoveAurasDueToSpell(SPELL_PURE_ENERGY_PASSIVE);
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_pure_energyAI(creature);
        };
};

class npc_brightscale_wyrm : public CreatureScript
{
public:
    npc_brightscale_wyrm() : CreatureScript("npc_brightscale_wyrm") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void JustDied(Unit* killer) override
        {
            DoCast(me, 44406, true);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    };
};

void AddSC_boss_vexallus()
{
    new boss_vexallus();
    new npc_pure_energy();
    new npc_brightscale_wyrm();
}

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
#include "steam_vault.h"

enum SteamRigger
{
    SAY_MECHANICS               = 0,
    SAY_AGGRO                   = 1,
    SAY_SLAY                    = 2,
    SAY_DEATH                   = 3,

    SPELL_SUPER_SHRINK_RAY      = 31485,
    SPELL_SAW_BLADE             = 31486,
    SPELL_ELECTRIFIED_NET       = 35107,
    SPELL_BERSERK               = 26662,

    EVENT_SHRINK                = 0,
    EVENT_SAW_BLADE             = 2,
    EVENT_ELECTRIFIED_NET       = 3,
    EVENT_SUMMON_LEPER_H        = 4,
    EVENT_BERSERK               = 5,

    SPELL_DISPEL_MAGIC          = 17201,
    SPELL_REPAIR                = 31532,
    SPELL_REPAIR_H              = 37936,

    NPC_STREAMRIGGER_MECHANIC   = 17951,
    NPC_COILFANG_LEPER          = 21338
};

class boss_mekgineer_steamrigger : public CreatureScript
{
public:
    boss_mekgineer_steamrigger() : CreatureScript("boss_mekgineer_steamrigger") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_mekgineer_steamriggerAI>(creature);
    }

    struct boss_mekgineer_steamriggerAI : public BossAI
    {
        boss_mekgineer_steamriggerAI(Creature* creature) : BossAI(creature, DATA_MEKGINEER_STEAMRIGGER)
        {
            healthStep = 0;
        }
        
        uint8 healthStep;

        void Reset() override
        {
            healthStep = 0;
            _Reset();
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(SAY_DEATH);

            _JustDied();
        }

        void KilledUnit(Unit* /*victim*/) override
        {
            Talk(SAY_SLAY);
        }

        void SummonMechanics()
        {
            Talk(SAY_MECHANICS);

            for (uint8 i = 0, j = urand(0, 2) + 3; i < j; i++)
                me->SummonCreature(NPC_STREAMRIGGER_MECHANIC, me->GetRandomNearPosition(frand(5.0f, 7.0f)), TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 240000);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if ((healthStep == 0 && me->HealthBelowPctDamaged(75, damage)) ||
                (healthStep == 1 && me->HealthBelowPctDamaged(50, damage)) ||
                (healthStep == 2 && me->HealthBelowPctDamaged(25, damage)))
            {
                healthStep++;
                SummonMechanics();
            }
        }

        void EnterCombat(Unit* /*who*/) override
        {
            Talk(SAY_AGGRO);

            events.ScheduleEvent(EVENT_SHRINK, 20000);
            events.ScheduleEvent(EVENT_SAW_BLADE, 15000);
            events.ScheduleEvent(EVENT_ELECTRIFIED_NET, 10000);
            events.ScheduleEvent(EVENT_BERSERK, 300000);
            if (IsHeroic())
                events.ScheduleEvent(EVENT_SUMMON_LEPER_H, 7000);

            _EnterCombat();
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_SHRINK:
                    DoCastVictim(SPELL_SUPER_SHRINK_RAY);
                    events.ScheduleEvent(EVENT_SHRINK, 20000);
                    break;
                case EVENT_SAW_BLADE:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1))
                        DoCast(target, SPELL_SAW_BLADE);
                    else
                        DoCastVictim(SPELL_SAW_BLADE);
                    events.ScheduleEvent(EVENT_SAW_BLADE, 15000);
                    break;
                case EVENT_ELECTRIFIED_NET:
                    DoCastVictim(SPELL_ELECTRIFIED_NET);
                    events.ScheduleEvent(EVENT_ELECTRIFIED_NET, 10000);
                    break;
                case EVENT_SUMMON_LEPER_H:
                    if (Creature* leper = me->SummonCreature(NPC_COILFANG_LEPER, me->GetRandomNearPosition(15.0f), TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 240000))
                        if (Unit* victim = SelectTarget(SELECT_TARGET_RANDOM))
                            leper->AI()->AttackStart(victim);
                    events.ScheduleEvent(EVENT_SUMMON_LEPER_H, 7000);
                    break;
                case EVENT_BERSERK:
                    DoCast(SPELL_BERSERK);
                    break;
            }
        }
    };
};

class npc_steamrigger_mechanic : public CreatureScript
{
public:
    npc_steamrigger_mechanic() : CreatureScript("npc_steamrigger_mechanic") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<npc_steamrigger_mechanicAI>(creature);
    }

    struct npc_steamrigger_mechanicAI : public ScriptedAI
    {
        npc_steamrigger_mechanicAI(Creature* creature) : ScriptedAI(creature)
        {
            Repair_Timer = 2000;
            instance = creature->GetInstanceScript();
            me->SetReactState(REACT_DEFENSIVE);
        }

        InstanceScript* instance;
        uint32 Repair_Timer;

        void Reset() override
        {
            Repair_Timer = 2000;
        }

        void UpdateAI(uint32 diff) override
        {
            if (Repair_Timer <= diff)
            {
                if (instance->GetBossState(DATA_MEKGINEER_STEAMRIGGER) == IN_PROGRESS)
                    if (Creature* mekgineer = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_MEKGINEER_STEAMRIGGER)))
                        if (me->IsWithinDistInMap(mekgineer, 13.0f))
                            if (!me->HasUnitState(UNIT_STATE_CASTING))
                                DoCast(me, IsHeroic() ? SPELL_REPAIR_H : SPELL_REPAIR, true);

                Repair_Timer = 5000;
            }
            else
                Repair_Timer -= diff;

            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }
    };
};

void AddSC_boss_mekgineer_steamrigger()
{
    new boss_mekgineer_steamrigger();
    new npc_steamrigger_mechanic();
}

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

#include "ScriptMgr.h"
#include "ScriptedSmoothEscortAI.h"
#include "hyjal_summit.h"

const float PathWP[8][3] =
{
    { 5492.91f, -2404.61f, 1462.63f },
    { 5531.76f, -2460.87f, 1469.55f },
    { 5554.58f, -2514.66f, 1476.12f },
    { 5554.16f, -2567.23f, 1479.90f },
    { 5540.67f, -2625.99f, 1480.89f },
    { 5508.16f, -2659.20f, 1480.15f },
    { 5489.62f, -2704.05f, 1482.18f },
    { 5457.04f, -2726.26f, 1485.10f },
};

class boss_kazrogal : public CreatureScript
{
    public:
        boss_kazrogal() : CreatureScript("boss_kazrogal") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public SmoothEscortAI
        {
            creature_script_impl(Creature* creature)
                : SmoothEscortAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                EVENT_RESET_ANTISPAM    = 1,
                EVENT_CLEAVE            = 2,
                EVENT_WARSTOMP          = 3,
                EVENT_MARK              = 4,
                EVENT_CRIPPLE           = 5,

                SPELL_CLEAVE            = 31436,
                SPELL_WARSTOMP          = 31480,
                SPELL_MARK              = 31447,
                SPELL_CRIPPLE           = 31477,

                SAY_ONSLAY              = 0,
                SAY_MARK                = 1,
                SAY_ONAGGRO             = 2,

                SOUND_ONDEATH           = 11018,
            };

            InstanceScript* instance;
            EventMap events;
            uint32 markTimer;
            bool slayAntiSpam;

            void InitializeAI() override
            {
                ASSERT(instance);

                for (uint8 i = 0; i < 8; ++i)
                    AddWaypoint(i, PathWP[i][0], PathWP[i][1], PathWP[i][2]);

                Start(true);
                Reset();
            }

            void Reset() override
            {
                events.Reset();
                markTimer = 45000;
                slayAntiSpam = false;
                instance->SetBossState(BOSS_KAZROGAL, NOT_STARTED);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                Talk(SAY_ONAGGRO);
                instance->SetBossState(BOSS_KAZROGAL, IN_PROGRESS);
                events.ScheduleEvent(EVENT_CRIPPLE, 3000);
                events.ScheduleEvent(EVENT_CLEAVE, 5000);
                events.ScheduleEvent(EVENT_WARSTOMP, 15000);
                events.ScheduleEvent(EVENT_MARK, markTimer);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_ONSLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* killer) override
            {
                DoPlaySoundToSet(me, SOUND_ONDEATH);
                events.Reset();
                instance->SetBossState(BOSS_KAZROGAL, DONE);
            }

            void UpdateAI(uint32 diff) override
            {
                SmoothEscortAI::UpdateAI(diff);

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CRIPPLE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true, -SPELL_CRIPPLE))
                                    DoCast(target, SPELL_CRIPPLE);

                                events.ScheduleEvent(EVENT_CRIPPLE, urand(7500, 15000));
                            }
                            break;
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_CLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, urand(5000, 10000));
                            break;
                        case EVENT_WARSTOMP:
                            DoCastVictim(SPELL_WARSTOMP);
                            events.ScheduleEvent(60000, 15000);
                            break;
                        case EVENT_MARK:
                            {
                                Talk(SAY_MARK);
                                DoCastAOE(SPELL_MARK);

                                if (markTimer > 5000)
                                    markTimer -= 5000;

                                events.ScheduleEvent(EVENT_MARK, markTimer);
                            }
                            break;
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_mark_of_kazrogal : public SpellScriptLoader
{
    public:
        spell_mark_of_kazrogal() : SpellScriptLoader("spell_mark_of_kazrogal") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            class MarkTargetFilter
            {
                public:
                    bool operator()(WorldObject* target) const
                    {
                        if (Unit* unit = target->ToUnit())
                            return unit->getPowerType() != POWER_MANA;

                        return false;
                    }
            };

            void FilterTargets(WorldObjectList& targets)
            {
                if (!targets.empty())
                {
                    WorldObjectList tempTargets = targets;
                    targets.remove_if(MarkTargetFilter());

                    if (targets.empty())
                    {
                        targets.swap(tempTargets);

                        if (targets.size() > 1)
                            Trinity::Containers::RandomResizeList(targets, 1);
                    }
                }
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_MARK_DAMAGE = 31463,
            };

            void OnPeriodic(AuraEffect const* aurEff)
            {
                Unit* target = GetTarget();

                if (target && (target->getPowerType() != POWER_MANA || target->GetPower(POWER_MANA) < int32(aurEff->GetAmount())))
                {
                    target->CastSpell(target, SPELL_MARK_DAMAGE, true, NULL, aurEff);
                    SetDuration(0);
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_MANA_LEECH);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_kazrogal()
{
    new boss_kazrogal();

    new spell_mark_of_kazrogal();
}

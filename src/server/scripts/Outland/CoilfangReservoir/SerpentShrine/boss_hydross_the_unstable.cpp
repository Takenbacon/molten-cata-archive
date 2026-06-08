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

#include "ScriptMgr.h"
#include "serpent_shrine.h"

enum
{
    ACTION_PURE     = -1,
    ACTION_TAINTED  = -2,
};

const Position BeamHealperSP[2] = 
{
    { -215.7533f, -375.3428f, 38.40299f, 5.009095f },
    { -264.1653f, -357.1713f, 38.80691f, 2.844887f },
};

const Position CleansingFieldHelperSP = { -239.7149f, -366.4398f, -0.7445137f, 1.239184f };

const float ElementalOffset[4][2]=
{
    { 6.93400300f, -11.255012f },
    { -6.9340030f, 11.2550120f },
    { -12.577011f, -4.7270200f },
    { 12.5770110f, 4.72702000f },
};

class boss_hydross_the_unstable : public CreatureScript
{
    public:
        boss_hydross_the_unstable() : CreatureScript("boss_hydross_the_unstable") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_HYDROSS_THE_UNSTABLE) { }

            enum
            {
                EVENT_CAST_MARK             = 1,
                EVENT_CAST_DAMAGE           = 2,
                EVENT_ENRAGE                = 3,

                SPELL_WATER_TOMB            = 38235,
                SPELL_VILE_SLUDGE           = 38246,
                SPELL_ENRAGE                = 27680,
                SPELL_ELEMENTAL_SPAWNIN     = 25035,
                SPELL_BLUE_BEAM             = 38015,
                SPELL_MARK_OF_HYDROSS1      = 38215,
                SPELL_MARK_OF_HYDROSS2      = 38216,
                SPELL_MARK_OF_HYDROSS3      = 38217,
                SPELL_MARK_OF_HYDROSS4      = 38218,
                SPELL_MARK_OF_HYDROSS5      = 38231,
                SPELL_MARK_OF_HYDROSS6      = 40584,
                SPELL_MARK_OF_CORRUPTION1   = 38219,
                SPELL_MARK_OF_CORRUPTION2   = 38220,
                SPELL_MARK_OF_CORRUPTION3   = 38221,
                SPELL_MARK_OF_CORRUPTION4   = 38222,
                SPELL_MARK_OF_CORRUPTION5   = 38230,
                SPELL_MARK_OF_CORRUPTION6   = 40583,

                MODEL_CORRUPTED             = 20609,
                MODEL_CLEAN                 = 20162,

                NPC_PURE_SPAWN              = 22035,
                NPC_TAINTED_SPAWN           = 22036,
                NPC_CLEANSING_FIELD_HELPER  = 21934,
                NPC_BEAM_HELPER             = 21933,

                SAY_AGGRO                   = 0,
                SAY_SWITCH_TO_CLEAN         = 1,
                SAY_CLEAN_SLAY              = 2,
                SAY_CLEAN_DEATH             = 3,
                SAY_SWITCH_TO_CORRUPT       = 4,
                SAY_CORRUPT_SLAY            = 5,
                SAY_CORRUPT_DEATH           = 6,
            };

            ObjectGuid beamGUID[2];
            uint32 lastMarkSpellId;
            uint8 markCounter;
            bool corruptedForm;
            bool canChangeForm;

            void InitializeAI()
            {
                Reset();

                for (uint8 i = 0; i < 2; ++i)
                {
                    if (Creature* beam = me->SummonCreature(NPC_BEAM_HELPER, BeamHealperSP[i]))
                    {
                        beamGUID[i] = beam->GetGUID();
                        beam->CastSpell((Unit*)NULL, SPELL_BLUE_BEAM, false);
                    }
                }

                if (Creature* helper = me->SummonCreature(NPC_CLEANSING_FIELD_HELPER, CleansingFieldHelperSP))
                    helper->CastSpell(helper, 37935, false);
            }

            void Reset() override
            {
                _Reset();
                markCounter = 0;
                lastMarkSpellId = 0;
                corruptedForm = false;
                canChangeForm = false;

                me->SetDisplayId(MODEL_CLEAN);
                me->SetMeleeDamageSchool(SPELL_SCHOOL_FROST);
                me->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_FROST, true);
                me->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_NATURE, false);
            }

            void JustReachedHome() override
            {
                for (uint8 i = 0; i < 2; ++i)
                    if (Creature* beam = ObjectAccessor::GetCreature(*me, beamGUID[i]))
                        beam->CastSpell((Unit*)NULL, SPELL_BLUE_BEAM, false);
            }

            void EnterEvadeMode() override
            {
                canChangeForm = false;
                BossAI::EnterEvadeMode();
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_PURE:
                        {
                            if (!canChangeForm)
                                return;

                            Talk(SAY_SWITCH_TO_CLEAN);
                            me->SetDisplayId(MODEL_CLEAN);
                            me->SetMeleeDamageSchool(SPELL_SCHOOL_FROST);
                            me->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_FROST, true);
                            me->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_NATURE, false);
                            DoResetThreat();

                            static const uint32 CorruptionMarkId[6] =
                            {
                                SPELL_MARK_OF_CORRUPTION1,
                                SPELL_MARK_OF_CORRUPTION2,
                                SPELL_MARK_OF_CORRUPTION3,
                                SPELL_MARK_OF_CORRUPTION4,
                                SPELL_MARK_OF_CORRUPTION5,
                                SPELL_MARK_OF_CORRUPTION6,
                            };

                            markCounter = 0;
                            corruptedForm = false;

                            for (uint8 i = 0; i < 4; ++i)
                                me->SummonCreature(NPC_PURE_SPAWN, me->GetPositionX() + ElementalOffset[i][0], me->GetPositionY() + ElementalOffset[i][1],
                                me->GetPositionZ(), me->GetOrientation(), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);

                            for (uint8 i = 0; i < 2; ++i)
                                if (Creature* beam = ObjectAccessor::GetCreature(*me, beamGUID[i]))
                                    beam->CastSpell((Unit*)NULL, SPELL_BLUE_BEAM, false);
                        }
                        break;
                    case ACTION_TAINTED:
                        {
                            if (!canChangeForm)
                                return;

                            Talk(SAY_SWITCH_TO_CORRUPT);
                            me->SetDisplayId(MODEL_CORRUPTED);
                            me->SetMeleeDamageSchool(SPELL_SCHOOL_NATURE);
                            me->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_NATURE, true);
                            me->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_FROST, false);
                            me->RemoveAura(SPELL_BLUE_BEAM);
                            DoResetThreat();

                            static const uint32 HydrossMarkId[6] =
                            {
                                SPELL_MARK_OF_HYDROSS1,
                                SPELL_MARK_OF_HYDROSS2,
                                SPELL_MARK_OF_HYDROSS3,
                                SPELL_MARK_OF_HYDROSS4,
                                SPELL_MARK_OF_HYDROSS5,
                                SPELL_MARK_OF_HYDROSS6,
                            };

                            markCounter = 0;
                            corruptedForm = true;

                            for (uint8 i = 0; i < 4; ++i)
                                me->SummonCreature(NPC_TAINTED_SPAWN, me->GetPositionX() + ElementalOffset[i][0], me->GetPositionY() + ElementalOffset[i][1],
                                me->GetPositionZ(), me->GetOrientation(), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);
                        }
                        break;
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_PURE_SPAWN:
                        summoned->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_FROST, true);
                        summoned->CastSpell(summoned, SPELL_ELEMENTAL_SPAWNIN, true);
                        break;
                    case NPC_TAINTED_SPAWN:
                        summoned->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_NATURE, true);
                        summoned->CastSpell(summoned, SPELL_ELEMENTAL_SPAWNIN, true);
                        break;
                    case NPC_BEAM_HELPER:
                    case NPC_CLEANSING_FIELD_HELPER:
                        return;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                canChangeForm = true;
                events.ScheduleEvent(EVENT_CAST_DAMAGE, 7500);
                events.ScheduleEvent(EVENT_CAST_MARK, 15000);
                events.ScheduleEvent(EVENT_ENRAGE, 600000);
            }

            void KilledUnit(Unit* /*victim*/) override
            {
                Talk(corruptedForm ? SAY_CORRUPT_SLAY : SAY_CLEAN_SLAY);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(corruptedForm ? SAY_CORRUPT_DEATH : SAY_CLEAN_DEATH);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CAST_DAMAGE:
                            {
                                int32 damageSpellId = corruptedForm ? SPELL_VILE_SLUDGE : SPELL_WATER_TOMB;

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true, -damageSpellId))
                                    DoCast(target, damageSpellId);

                                events.ScheduleEvent(EVENT_CAST_DAMAGE, 7500);
                            }
                            break;
                        case EVENT_CAST_MARK:
                            {
                                static const uint32 CorruptionMarkId[6]=
                                {
                                    SPELL_MARK_OF_CORRUPTION1,
                                    SPELL_MARK_OF_CORRUPTION2,
                                    SPELL_MARK_OF_CORRUPTION3,
                                    SPELL_MARK_OF_CORRUPTION4,
                                    SPELL_MARK_OF_CORRUPTION5,
                                    SPELL_MARK_OF_CORRUPTION6,
                                };

                                static const uint32 HydrossMarkId[6] =
                                {
                                    SPELL_MARK_OF_HYDROSS1,
                                    SPELL_MARK_OF_HYDROSS2,
                                    SPELL_MARK_OF_HYDROSS3,
                                    SPELL_MARK_OF_HYDROSS4,
                                    SPELL_MARK_OF_HYDROSS5,
                                    SPELL_MARK_OF_HYDROSS6,
                                };

                                instance->DoRemoveAurasDueToSpellOnPlayers(lastMarkSpellId);
                                lastMarkSpellId = corruptedForm ? CorruptionMarkId[markCounter] : HydrossMarkId[markCounter];
                                DoCastAOE(lastMarkSpellId);

                                if (markCounter < 5)
                                    ++markCounter;

                                events.ScheduleEvent(EVENT_CAST_MARK, 15000);
                            }
                            break;
                        case EVENT_ENRAGE:
                            DoCast(me, SPELL_ENRAGE);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_hydross_cleansing_field : public SpellScriptLoader
{
    public:
        spell_hydross_cleansing_field() : SpellScriptLoader("spell_hydross_cleansing_field") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (target->GetEntry() == 21216 && target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_PURE);
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (target->GetEntry() == 21216 && target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_TAINTED);
            }

            void Register() override
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_hydross_the_unstable()
{
    new boss_hydross_the_unstable();

    new spell_hydross_cleansing_field();
}

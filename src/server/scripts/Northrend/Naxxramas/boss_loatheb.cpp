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
#include "CreatureTextMgr.h"
#include "naxxramas.h"

enum
{
    TYPE_ACHIEVEMENT_SPORE_LOSER= 21822183,
};

class boss_loatheb : public CreatureScript
{
    public:
        boss_loatheb() : CreatureScript("boss_loatheb") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_loathebAI(creature);
        }

        struct boss_loathebAI : public BossAI
        {
            boss_loathebAI(Creature* creature) : BossAI(creature, BOSS_LOATHEB) { }

            enum
            {
                EVENT_NECROTIC_AURA         = 1,
                EVENT_DEATHBLOOM            = 2,
                EVENT_INEVITABLE_DOOM       = 3,
                EVENT_SPORE                 = 4,
                EVENT_NECROTIC_AURA_FADING  = 5,
                EVENT_BERSERK               = 6,

                SPELL_NECROTIC_AURA         = 55593,
                SPELL_WARN_NECROTIC_AURA    = 59481,
                SPELL_SUMMON_SPORE          = 29234,
                SPELL_DEATHBLOOM            = 29865,
                SPELL_INEVITABLE_DOOM       = 29204,
                SPELL_BERSERK               = 27680,

                NPC_SPORE                   = 16286,

                SAY_NECROTIC_AURA_FADING    = 2,
            };

            bool sporeLoserData;
            uint8 doomCounter;

            void Reset() override
            {
                _Reset();
                doomCounter = 0;
                sporeLoserData = true;
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/) override
            {
                if (summoned->GetEntry() == NPC_SPORE)
                    sporeLoserData = false;
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == TYPE_ACHIEVEMENT_SPORE_LOSER)
                    return uint32(sporeLoserData);

                return 0;
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_NECROTIC_AURA, 17000);
                events.ScheduleEvent(EVENT_DEATHBLOOM, 5000);
                events.ScheduleEvent(EVENT_SPORE, Is25ManRaid() ? 18000 : 36000);
                events.ScheduleEvent(EVENT_INEVITABLE_DOOM, 90000);
                events.ScheduleEvent(EVENT_BERSERK, 360000);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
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
                        case EVENT_NECROTIC_AURA:
                            DoCastAOE(SPELL_NECROTIC_AURA);
                            DoCast(me, SPELL_WARN_NECROTIC_AURA);
                            events.ScheduleEvent(EVENT_NECROTIC_AURA, 20000);
                            events.ScheduleEvent(EVENT_NECROTIC_AURA_FADING, 14000);
                            break;
                        case EVENT_DEATHBLOOM:
                            DoCastAOE(SPELL_DEATHBLOOM);
                            events.ScheduleEvent(EVENT_DEATHBLOOM, 30000);
                            break;
                        case EVENT_INEVITABLE_DOOM:
                            doomCounter++;
                            DoCastAOE(SPELL_INEVITABLE_DOOM);
                            events.ScheduleEvent(EVENT_INEVITABLE_DOOM, std::max(90000 - doomCounter * 15000, 15000));
                            break;
                        case EVENT_SPORE:
                            DoCast(me, SPELL_SUMMON_SPORE, false);
                            events.ScheduleEvent(EVENT_SPORE, Is25ManRaid() ? 18000 : 36000);
                            break;
                        case EVENT_NECROTIC_AURA_FADING:
                            Talk(SAY_NECROTIC_AURA_FADING);
                            break;
                        case EVENT_BERSERK:
                            DoCast(me, SPELL_BERSERK, true);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class achievement_spore_loser : public AchievementCriteriaScript
{
    public:
        achievement_spore_loser() : AchievementCriteriaScript("achievement_spore_loser") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            return target && target->GetAI()->GetData(TYPE_ACHIEVEMENT_SPORE_LOSER);
        }
};

class spell_loatheb_necrotic_aura_warning : public SpellScriptLoader
{
    public:
        spell_loatheb_necrotic_aura_warning() : SpellScriptLoader("spell_loatheb_necrotic_aura_warning") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SAY_NECROTIC_AURA_APPLIED = 0,
                SAY_NECROTIC_AURA_REMOVED = 1,
            };

            void HandleEffectApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (Creature* creature = target->ToCreature())
                        sCreatureTextMgr->SendChat(creature, SAY_NECROTIC_AURA_APPLIED);
            }

            void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (Creature* creature = target->ToCreature())
                        sCreatureTextMgr->SendChat(creature, SAY_NECROTIC_AURA_REMOVED);
            }

            void Register() override
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::HandleEffectApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::HandleEffectRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_loatheb()
{
    new boss_loatheb();

    new achievement_spore_loser();

    new spell_loatheb_necrotic_aura_warning();
}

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
#include "ahnkahet.h"

enum Nadox
{
    SAY_AGGRO                   = 0,
    SAY_SLAY,
    SAY_DEATH,
    SAY_EGG_SAC,
    EMOTE_HATCHES,

    // Elder Nadox
    SPELL_BROOD_PLAGUE          = 56130,
    H_SPELL_BROOD_RAGE          = 59465,
    SPELL_ENRAGE                = 26662, // Enraged if too far away from home
    SPELL_EGG_OPEN_VISUAL       = 56335,
    SPELL_SUMMON_SWARMERS       = 56119, // 2x 30178  -- 2x every 10secs
    SPELL_SUMMON_SWARM_GUARD    = 56120, // 1x 30176
    SPELL_GUARDIAN_AURA         = 56151,

    // Adds
    SPELL_SWARM_BUFF            = 56281,
    SPELL_SPRINT                = 56354,

    EVENT_PLAGUE                = 1,
    EVENT_RAGE,
    EVENT_SUMMON_SWARMER,
    EVENT_CHECK_ENRAGE,
    EVENT_SPRINT,
    DATA_RESPECT_YOUR_ELDERS,

    ENTRY_SWARM_EGG             = 30172,
    ENTRY_GUARDIAN_EGG          = 30173,

    ENTRY_GUARDIAN              = 30176,

    HATCH_SWARM_EGG             = true,
    HATCH_GUARDIAN_EGG          = false
};

class boss_elder_nadox : public CreatureScript
{
    public:
        boss_elder_nadox() : CreatureScript("boss_elder_nadox") { }

        struct boss_elder_nadoxAI : public BossAI
        {
            boss_elder_nadoxAI(Creature* creature) : BossAI(creature, DATA_ELDER_NADOX)
            {
                Initialize();
            }

            void Initialize()
            {
                GuardianSummoned = false;
                GuardianDied = false;
            }

            void Reset() override
            {
                _Reset();
                Initialize();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);

                events.ScheduleEvent(EVENT_PLAGUE, 13 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_SUMMON_SWARMER, 10 * IN_MILLISECONDS);

                if (IsHeroic())
                {
                    events.ScheduleEvent(EVENT_RAGE, 12 * IN_MILLISECONDS);
                    events.ScheduleEvent(EVENT_CHECK_ENRAGE, 5 * IN_MILLISECONDS);
                }
            }

            void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
            {
                if (summon->GetEntry() == NPC_AHNKAHAR_GUARDIAN)
                    GuardianDied = true;
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == DATA_RESPECT_YOUR_ELDERS)
                    return !GuardianDied ? 1 : 0;

                return 0;
            }

            void KilledUnit(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_SLAY);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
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
                        case EVENT_PLAGUE:
                            DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 100.f, true), SPELL_BROOD_PLAGUE, true);
                            events.ScheduleEvent(EVENT_PLAGUE, 15 * IN_MILLISECONDS);
                            break;
                        case EVENT_RAGE:
                            DoCast(H_SPELL_BROOD_RAGE);
                            events.ScheduleEvent(EVENT_RAGE, urand(10 * IN_MILLISECONDS, 50 * IN_MILLISECONDS));
                            break;
                        case EVENT_SUMMON_SWARMER:
                            HatchEgg();

                            if (!urand(0, 2) ) // 33% chance of dialog
                                Talk(SAY_EGG_SAC);

                            events.ScheduleEvent(EVENT_SUMMON_SWARMER, 10 * IN_MILLISECONDS);
                            break;
                        case EVENT_CHECK_ENRAGE:
                            if (!me->HasAura(SPELL_ENRAGE) && me->GetPositionZ() < 24.0f)
                            {
                                DoCast(me, SPELL_ENRAGE, true);
                                events.ScheduleEvent(EVENT_CHECK_ENRAGE, 5 * IN_MILLISECONDS);
                            }
                            break;
                    }
                }

                if (!GuardianSummoned && me->HealthBelowPct(50))
                {
                    Talk(EMOTE_HATCHES, me);
                    HatchEgg(HATCH_GUARDIAN_EGG);
                    GuardianSummoned = true;
                }

                DoMeleeAttackIfReady();
            }

            void HatchEgg(bool isSwarmerOrGuardian = HATCH_SWARM_EGG)
            {
                std::list<Creature*> eggs;

                me->GetCreatureListWithEntryInGrid(eggs, isSwarmerOrGuardian ? ENTRY_SWARM_EGG : ENTRY_GUARDIAN_EGG, 40.0f);

                if (!eggs.empty())
                    if (Creature* egg = Trinity::Containers::SelectRandomContainerElement(eggs))
                    {
                        egg->CastSpell(egg, SPELL_EGG_OPEN_VISUAL, true);
                        egg->CastSpell(egg, isSwarmerOrGuardian ? SPELL_SUMMON_SWARMERS : SPELL_SUMMON_SWARM_GUARD, true);
                    }
            }

            void JustSummoned(Creature* summoned) override
            {
                summons.Summon(summoned);

                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM))
                    summoned->AI()->AttackStart(target);

                if (summoned->GetEntry() == ENTRY_GUARDIAN)
                    summoned->CastSpell(summoned, SPELL_GUARDIAN_AURA, true);
            }

        private:
            bool GuardianSummoned;
            bool GuardianDied;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetAhnKahetAI<boss_elder_nadoxAI>(creature);
        }
};

class npc_ahnkahar_nerubian : public CreatureScript
{
public:
    npc_ahnkahar_nerubian() : CreatureScript("npc_ahnkahar_nerubian") { }

    struct npc_ahnkahar_nerubianAI : public ScriptedAI
    {
        npc_ahnkahar_nerubianAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            events.Reset();
            events.ScheduleEvent(EVENT_SPRINT, 13 * IN_MILLISECONDS);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                if (eventId == EVENT_SPRINT)
                {
                    DoCast(me, SPELL_SPRINT);
                    events.ScheduleEvent(EVENT_SPRINT, 20 * IN_MILLISECONDS);
                }
            }

            DoMeleeAttackIfReady();
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_ahnkahar_nerubianAI(creature);
    }
};

class npc_ahnkahar_egg : public CreatureScript
{
public:
    npc_ahnkahar_egg() : CreatureScript("npc_ahnkahar_egg") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

        void InitializeAI() override
        {
            me->AddUnitState(UNIT_STATE_ROOT);
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC);
        }

        void JustSummoned(Creature* summoned) override
        {
            if (instance && instance->GetGuidData(DATA_ELDER_NADOX))
                if (Creature* nadox = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ELDER_NADOX)))
                    nadox->AI()->JustSummoned(summoned);
        }

        void SummonedCreatureDies(Creature* summoned, Unit* killer) override
        {
            if (instance && instance->GetGuidData(DATA_ELDER_NADOX))
                if (Creature* nadox = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ELDER_NADOX)))
                    nadox->AI()->SummonedCreatureDies(summoned, killer);
        }

        void SummonedCreatureDespawn(Creature* summoned) override
        {
            if (instance && instance->GetGuidData(DATA_ELDER_NADOX))
                if (Creature* nadox = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ELDER_NADOX)))
                    nadox->AI()->SummonedCreatureDespawn(summoned);
        }

    private:
        InstanceScript* instance;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

// 56159 - Swarm
class spell_ahn_kahet_swarm : public SpellScriptLoader
{
    public:
        spell_ahn_kahet_swarm() : SpellScriptLoader("spell_ahn_kahet_swarm") { }

        class spell_ahn_kahet_swarm_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ahn_kahet_swarm_SpellScript);

        public:
            spell_ahn_kahet_swarm_SpellScript()
            {
                _targetCount = 0;
            }

        private:
            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_SWARM_BUFF))
                    return false;
                return true;
            }

            void CountTargets(WorldObjectList& targets)
            {
                _targetCount = targets.size();
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                if (_targetCount)
                {
                    if (Aura* aura = GetCaster()->GetAura(SPELL_SWARM_BUFF))
                    {
                        aura->SetStackAmount(_targetCount);
                        aura->RefreshDuration();
                    }
                    else
                        GetCaster()->CastCustomSpell(SPELL_SWARM_BUFF, SPELLVALUE_AURA_STACK, _targetCount, GetCaster(), TRIGGERED_FULL_MASK);
                }
                else
                    GetCaster()->RemoveAurasDueToSpell(SPELL_SWARM_BUFF);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ahn_kahet_swarm_SpellScript::CountTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
                OnEffectHit += SpellEffectFn(spell_ahn_kahet_swarm_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }

            uint32 _targetCount;
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_ahn_kahet_swarm_SpellScript();
        }
};

class achievement_respect_your_elders : public AchievementCriteriaScript
{
    public:
        achievement_respect_your_elders() : AchievementCriteriaScript("achievement_respect_your_elders") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
        {
            return target && target->GetAI()->GetData(DATA_RESPECT_YOUR_ELDERS);
        }
};

void AddSC_boss_elder_nadox()
{
    new boss_elder_nadox();
    new npc_ahnkahar_nerubian();
    new npc_ahnkahar_egg();
    new spell_ahn_kahet_swarm();
    new achievement_respect_your_elders();
}

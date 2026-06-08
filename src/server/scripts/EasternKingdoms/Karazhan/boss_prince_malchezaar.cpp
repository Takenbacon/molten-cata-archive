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
#include "karazhan.h"

enum
{
    TYPE_INFERNAL   = 1,

    DATA_ACTIVE     = 1,
    DATA_INACTIVE   = 2,
};

const Position InfernalTargetSP[12]=
{
    { -10931.500f, -1983.719971f, 275.614014f, 3.22886f },
    { -10984.400f, -2016.319946f, 275.165985f, 3.17650f },
    { -11001.400f, -1991.329956f, 275.118988f, 4.97419f },
    { -10929.599f, -1958.099976f, 275.467987f, 4.71239f },
    { -10942.500f, -2014.209961f, 275.737000f, 5.91667f },
    { -10951.900f, -1957.369995f, 275.309998f, 5.89921f },
    { -10976.400f, -1961.859985f, 275.127991f, 5.39307f },
    { -10924.400f, -2005.020020f, 275.794006f, 6.05629f },
    { -10975.599f, -1984.060059f, 275.296997f, 2.91470f },
    { -10962.099f, -2014.650024f, 275.511993f, 0.62831f },
    { -10911.000f, -1987.619995f, 275.881012f, 1.01229f },
    { -10953.400f, -1983.329956f, 275.446014f, 5.00910f },
};

const Position InfernalRelaySP[12] =
{
    { -10833.099f, -2151.580078f, 380.859985f, 4.62512f },
    { -10893.501f, -2081.340088f, 342.294006f, 5.18363f },
};

class boss_malchezaar : public CreatureScript
{
    public:
        boss_malchezaar() : CreatureScript("boss_malchezaar") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_MALCHEZZAR) { }

            enum
            {
                EVENT_ENFEEBLE              = 1,
                EVENT_SHADOW_NOVA           = 2,
                EVENT_SW_PAIN               = 3,
                EVENT_SUNDER_ARMOR          = 4,
                EVENT_TRASH                 = 5,
                EVENT_AMPLIFY_DAMAGE        = 6,
                EVENT_SW_PAIN_PHASE_3       = 7,
                EVENT_SHADOW_NOVA_PHASE_3   = 8,
                EVENT_INFERNAL              = 9,
                EVENT_INFERNAL_PHASE_3      = 10,
                EVENT_UPDATE_AXE_TARGETS    = 11,

                SAY_AGGRO                   = 0,
                SAY_AXE_TOSS1               = 1,
                SAY_AXE_TOSS2               = 2,
                // SAY_SPECIAL1                = 3, Not used, needs to be implemented, but I don't know where it should be used.
                // SAY_SPECIAL2                = 4, Not used, needs to be implemented, but I don't know where it should be used.
                // SAY_SPECIAL3                = 5, Not used, needs to be implemented, but I don't know where it should be used.
                SAY_SLAY                    = 6,
                SAY_SUMMON                  = 7,
                SAY_DEATH                   = 8,

                TOTAL_INFERNAL_POINTS       = 18,

                SPELL_ENFEEBLE              = 30843, //Enfeeble during phase 1 and 2
                SPELL_SHADOWNOVA            = 30852, //Shadownova used during all phases
                SPELL_SW_PAIN               = 30854, //Shadow word pain during phase 1 and 3 (different targeting rules though)
                SPELL_THRASH                = 3391,  //Extra attack chance during phase 2
                SPELL_SUNDER_ARMOR          = 30901, //Sunder armor during phase 2
                SPELL_THRASH_AURA           = 12787, //Passive proc chance for thrash
                SPELL_EQUIP_AXES            = 30857, //Visual for axe equiping
                SPELL_AMPLIFY_DAMAGE        = 39095, //Amplifiy during phase 3

                NETHERSPITE_INFERNAL        = 17646, //The netherspite infernal creature
                MALCHEZARS_AXE              = 17650, //Malchezar's axes (creatures), summoned during phase 3

                SPELL_INFERNAL_RELAY        = 30834,

                EQUIP_ID_AXE                = 33542, //Axes info
            };

            ObjectGuid infernalRelayGUID[2];
            std::set<Unit*> axeTargets;
            std::array<ObjectGuid, 2> axeGUID;
            uint32 phase;

            void InitializeAI()
            {
                Reset();

                for (uint8 i = 0; i < 2; ++i)
                    if (Creature* relay = me->SummonCreature(17645, InfernalRelaySP[i]))
                        infernalRelayGUID[i] = relay->GetGUID();
            }

            void Reset() override
            {
                _Reset();
                phase = 1;
                axeTargets.clear();
                me->SetCanDualWield(false);
                SetEquipmentSlots(false, EQUIP_UNEQUIP, EQUIP_UNEQUIP, EQUIP_NO_CHANGE);
                DespawnCreatureContainer(axeGUID);

                for (uint8 i = 0; i < 12; ++i)
                    me->SummonCreature(17644, InfernalTargetSP[i]);
            }

            void JustSummoned(Creature* summoned)
            {
                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                switch (summoned->GetEntry())
                {
                    case 17645:
                    case MALCHEZARS_AXE:
                        return;
                }

                summons.Summon(summoned);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_SW_PAIN, 20000);
                events.ScheduleEvent(EVENT_ENFEEBLE, 30000);
                events.ScheduleEvent(EVENT_INFERNAL, 45000);
            }

            void KilledUnit(Unit* /*victim*/) override
            {
                Talk(SAY_SLAY);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                axeTargets.clear();
                DespawnCreatureContainer(axeGUID);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING | UNIT_STATE_STUNNED))
                    return;

                if (phase == 1 && HealthBelowPct(60))
                {
                    phase = 2;
                    Talk(SAY_AXE_TOSS1);
                    DoCast(me, SPELL_EQUIP_AXES);
                    SetEquipmentSlots(false, EQUIP_ID_AXE, EQUIP_ID_AXE, EQUIP_NO_CHANGE);
                    me->SetAttackTime(OFF_ATTACK, (me->GetAttackTime(BASE_ATTACK) * 150) / 100);
                    me->SetCanDualWield(true);
                    events.CancelEvent(EVENT_SW_PAIN);
                    events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(5000, 10000));
                    events.ScheduleEvent(EVENT_TRASH, urand(5000, 10000));
                    return;
                }
                else if (phase == 2 && HealthBelowPct(30))
                {
                    phase = 3;
                    Talk(SAY_AXE_TOSS2);
                    me->SetCanDualWield(false);
                    SetEquipmentSlots(false, EQUIP_UNEQUIP, EQUIP_UNEQUIP, EQUIP_NO_CHANGE);

                    for (uint8 i = 0; i < 2; ++i)
                        if (Creature* axe = me->SummonCreature(MALCHEZARS_AXE, *me))
                            axeGUID[i] = axe->GetGUID();

                    events.Reset();
                    events.ScheduleEvent(EVENT_UPDATE_AXE_TARGETS, 0);
                    events.ScheduleEvent(EVENT_AMPLIFY_DAMAGE, 5000);
                    events.ScheduleEvent(EVENT_INFERNAL_PHASE_3, 15000);
                    events.ScheduleEvent(EVENT_SW_PAIN_PHASE_3, urand(5000, 20000));
                    events.ScheduleEvent(EVENT_SHADOW_NOVA_PHASE_3, urand(10000, 30000));
                    return;
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ENFEEBLE:
                            DoCastAOE(SPELL_ENFEEBLE);
                            events.ScheduleEvent(EVENT_SHADOW_NOVA, 4000);
                            break;
                        case EVENT_SHADOW_NOVA:
                            DoCastAOE(SPELL_SHADOWNOVA);
                            events.ScheduleEvent(EVENT_ENFEEBLE, 30000);
                            break;
                        case EVENT_SW_PAIN:
                            DoCastVictim(SPELL_SW_PAIN);
                            events.ScheduleEvent(EVENT_SW_PAIN, 20000);
                            break;
                        case EVENT_SUNDER_ARMOR:
                            DoCastVictim(SPELL_SUNDER_ARMOR);
                            events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(10000, 18000));
                            break;
                        case EVENT_TRASH:
                            DoCastVictim(SPELL_THRASH);
                            events.ScheduleEvent(EVENT_TRASH, urand(10000, 20000));
                            break;
                        case EVENT_SW_PAIN_PHASE_3:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true))
                                    DoCast(target, SPELL_SW_PAIN);

                                events.ScheduleEvent(EVENT_SW_PAIN_PHASE_3, 20000);
                            }
                            break;
                        case EVENT_AMPLIFY_DAMAGE:
                            DoCastAOE(SPELL_AMPLIFY_DAMAGE);
                            events.ScheduleEvent(EVENT_AMPLIFY_DAMAGE, urand(20000, 30000));
                            break;
                        case EVENT_INFERNAL:
                            {
                                if (Creature* relay = ObjectAccessor::GetCreature(*me, infernalRelayGUID[0]))
                                    relay->CastSpell((Unit*)NULL, SPELL_INFERNAL_RELAY, false);

                                events.ScheduleEvent(EVENT_INFERNAL, 45000);
                            }
                            break;
                        case EVENT_INFERNAL_PHASE_3:
                            {
                                if (Creature* relay = ObjectAccessor::GetCreature(*me, infernalRelayGUID[1]))
                                    relay->CastSpell((Unit*)NULL, 30835, false);

                                events.ScheduleEvent(EVENT_INFERNAL_PHASE_3, 15000);
                            }
                            break;
                        case EVENT_UPDATE_AXE_TARGETS:
                            {
                                std::list<Unit*> targets;
                                std::list<Unit*> additionalTargets;

                                auto const& threatlist = me->getThreatManager().getThreatList();

                                for (auto ref : threatlist)
                                {
                                    if (Unit* target = ref->getTarget())
                                    {
                                        if (target == me->GetVictim() || axeTargets.find(target) != axeTargets.end())
                                            additionalTargets.push_back(target);
                                        else
                                            targets.push_back(target);
                                    }
                                }

                                size_t size = targets.size();
                                auto itr = targets.begin();

                                if (size < 2)
                                {
                                    size_t deficite = 2 - size;

                                    if (additionalTargets.size() > deficite)
                                        Trinity::Containers::RandomResizeList(additionalTargets, deficite);

                                    targets.splice(itr, additionalTargets);
                                }

                                axeTargets.clear();

                                for (uint8 i = 0; i < 2; ++i)
                                {
                                    if (Creature* axe = ObjectAccessor::GetCreature(*me, axeGUID[i]))
                                    {
                                        if (itr == targets.end())
                                            itr = targets.begin();

                                        axe->getThreatManager().resetAllAggro();
                                        axe->AddThreat((*itr), std::numeric_limits<float>::max());
                                        axeTargets.insert((*itr));
                                        ++itr;
                                    }
                                }

                                events.ScheduleEvent(EVENT_UPDATE_AXE_TARGETS, urand(10000, 20000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_malchezaar_infernal_target : public CreatureScript
{
    public:
        npc_malchezaar_infernal_target() : CreatureScript("npc_malchezaar_infernal_target") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetKarazhanAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , summons(creature)
                , state(DATA_INACTIVE)
            { }

            SummonList summons;
            uint8 state;

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_INFERNAL)
                {
                    state = data;

                    if (state == DATA_ACTIVE)
                        DoCast(30836);
                }
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == TYPE_INFERNAL)
                    return state;

                return 0;
            }

            void SummonedCreatureDespawn(Creature* summoned) override
            {
                state = DATA_INACTIVE;
                summons.Despawn(summoned);
            }

            void JustSummoned(Creature* summoned)
            {
                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void OnDespawn() override
            {
                summons.DespawnAll();
            }
        };
};

class condition_malchezaar_infernal_relay_selector : public ConditionScript
{
    public:
        condition_malchezaar_infernal_relay_selector() : ConditionScript("condition_malchezaar_infernal_relay_selector") { }

    private:
        bool OnConditionCheck(Condition* condition, ConditionSourceInfo& sourceInfo)
        {

            const Creature* target = sourceInfo.mConditionTargets[0] ? sourceInfo.mConditionTargets[0]->ToCreature() : NULL;
            return target && target->IsAIEnabled() && target->AI()->GetData(TYPE_INFERNAL) == DATA_INACTIVE;
        }
};

class spell_malchezaar_enfeeble : public SpellScriptLoader
{
    public:
        spell_malchezaar_enfeeble() : SpellScriptLoader("spell_malchezaar_enfeeble") { }

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            WorldObjectList m_targets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    targets.remove_if(ExcludeTargetCheck(caster->GetVictim()));

                if (m_targets.size() > 5)
                    Trinity::Containers::RandomResizeList(m_targets, 5);

                m_targets = targets;
            }

            void FillTargetsSubsequential(WorldObjectList& targets)
            {
                targets.swap(m_targets);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FillTargetsSubsequential, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

        public:
            aura_script_impl()
                : savedHealth(0)
            { }

        private:
            uint32 savedHealth;

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                {
                    savedHealth = target->GetHealth();
                    target->SetHealth(1);
                }
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                    target->SetHealth(savedHealth);
            }

            void Register() override
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_MOD_HEALING_PCT, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_MOD_HEALING_PCT, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_malchezaar_infernal_relay : public SpellScriptLoader
{
    public:
        spell_malchezaar_infernal_relay() : SpellScriptLoader("spell_malchezaar_infernal_relay") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->SetData(TYPE_INFERNAL, DATA_ACTIVE);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_malchezaar()
{
    new boss_malchezaar();
    new npc_malchezaar_infernal_target();

    new condition_malchezaar_infernal_relay_selector();

    new spell_malchezaar_enfeeble();
    new spell_malchezaar_infernal_relay();
}
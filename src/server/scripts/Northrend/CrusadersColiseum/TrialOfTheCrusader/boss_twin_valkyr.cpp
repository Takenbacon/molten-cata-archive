/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2006-2010 ScriptDev2 <https://scriptdev2.svn.sourceforge.net/>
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
#include "trial_of_the_crusader.h"

enum Texts
{
    SAY_AGGRO                           = 0,
    SAY_NIGHT                           = 1,
    SAY_LIGHT                           = 2,
    EMOTE_VORTEX                        = 3,
    EMOTE_TWIN_PACT                     = 4,
    SAY_TWIN_PACT                       = 5,
    SAY_KILL_PLAYER                     = 6,
    SAY_BERSERK                         = 7,
    SAY_DEATH                           = 8,
};

enum Equipment
{
    EQUIP_MAIN_1                        = 9423,
    EQUIP_MAIN_2                        = 37377,
};

enum Summons
{
    NPC_BULLET_CONTROLLER               = 34743,

    NPC_BULLET_DARK                     = 34628,
    NPC_BULLET_LIGHT                    = 34630,
    NPC_BULLET_STALKER_DARK             = 34704,
    NPC_BULLET_STALKER_LIGHT            = 34720,
};

enum BossSpells
{
    SPELL_LIGHT_TWIN_SPIKE              = 66075,
    SPELL_LIGHT_SURGE                   = 65766,
    SPELL_LIGHT_SHIELD                  = 65858,
    SPELL_LIGHT_TWIN_PACT               = 65876,
    SPELL_LIGHT_VORTEX                  = 66046,
    SPELL_LIGHT_VORTEX_DAMAGE           = 66048,
    SPELL_LIGHT_TOUCH                   = 67297,
    SPELL_LIGHT_ESSENCE                 = 65686,
    SPELL_EMPOWERED_LIGHT               = 65748,
    SPELL_TWIN_EMPATHY_LIGHT            = 66133,
    SPELL_UNLEASHED_LIGHT               = 65795,

    SPELL_DARK_TWIN_SPIKE               = 66069,
    SPELL_DARK_SURGE                    = 65768,
    SPELL_DARK_SHIELD                   = 65874,
    SPELL_DARK_TWIN_PACT                = 65875,
    SPELL_DARK_VORTEX                   = 66058,
    SPELL_DARK_VORTEX_DAMAGE            = 66059,
    SPELL_DARK_TOUCH                    = 67282,
    SPELL_DARK_ESSENCE                  = 65684,
    SPELL_EMPOWERED_DARK                = 65724,
    SPELL_TWIN_EMPATHY_DARK             = 66132,
    SPELL_UNLEASHED_DARK                = 65808,

    SPELL_CONTROLLER_PERIODIC           = 66149,
    SPELL_POWER_TWINS                   = 65879,
    SPELL_BERSERK                       = 64238,
    SPELL_POWERING_UP                   = 67590,
    SPELL_SURGE_OF_SPEED                = 65828,

    SPELL_BULLET_AGGRO                  = 68497,
};

enum Events
{
    EVENT_TWIN_SPIKE                    = 1,
    EVENT_TOUCH                         = 2,
    EVENT_SPECIAL_ABILITY               = 3,
    EVENT_BERSERK                       = 4,
};

enum stages
{
    STAGE_DARK_VORTEX                   = 0,
    STAGE_DARK_PACT                     = 1,
    STAGE_LIGHT_VORTEX                  = 2,
    STAGE_LIGHT_PACT                    = 3,
    MAX_STAGES                          = 4,
};

enum
{
    ACTION_VORTEX                       = -1,
    ACTION_PACT                         = -2,
    ACTION_ENABLE_POWER_OF_THE_TWINS    = -3,
    ACTION_DISABLE_POWER_OF_THE_TWINS   = -4,
};

#define SPELL_DARK_ESSENCE_HELPER RAID_MODE<uint32>(65684, 67176, 67177, 67178)
#define SPELL_DARK_ESSENCE_EFFECT_HELPER RAID_MODE<uint32>(65827, 67179, 67180, 67181)
#define SPELL_EMPOWERED_DARKNESS_HELPER RAID_MODE<uint32>(65724, 67213, 67214, 67215)

#define SPELL_LIGHT_ESSENCE_HELPER RAID_MODE<uint32>(65686, 67222, 67223, 67224)
#define SPELL_LIGHT_ESSENCE_EFFECT_HELPER RAID_MODE<uint32>(65811, 67511, 67512, 67513)
#define SPELL_EMPOWERED_LIGHT_HELPER RAID_MODE<uint32>(65748, 67216, 67217, 67218)

#define SPELL_TOUCH_OF_LIGHT_HELPER RAID_MODE<uint32>(65950, 67296, 67297, 67298)
#define SPELL_TOUCH_OF_DARKNESS_HELPER RAID_MODE<uint32>(66001, 67281, 67282, 67283)

#define SPELL_POWERING_UP_HELPER RAID_MODE<uint32>(67590, 67602, 67603, 67604)

const Position EssenceSP[] =
{
    // Dark essence
    { 589.7430f, 163.0955f, 394.7754f, 0 },
    { 542.6441f, 117.3194f, 394.7847f, 0 },
    // Light essence
    { 588.2083f, 115.6667f, 394.5307f, 0 },
    { 536.5504f, 164.5504f, 394.7856f, 0 },
};

const Position ArenaCenterPos = { 563.672974f, 139.570999f, 393.837006f, 4.71062f };

struct boss_twin_baseAI : public BossAI
{
    boss_twin_baseAI(Creature* creature, AuraStateType auraStateId, uint32 weaponId, uint32 sisterId, uint32 emphatySpellId,
        uint32 oppositeEssenceSpellId, uint32 surgeSpellId, uint32 vortexSpellId, uint32 shieldSpellId, uint32 twinPactSpellId,
        uint32 spikeSpellId, uint32 touchSpellId)
        : BossAI(creature, BOSS_VALKIRIES)
        , m_auraStateId(auraStateId)
        , m_weaponId(weaponId)
        , m_sisterId(sisterId)
        , m_emphatySpellId(emphatySpellId)
        , m_oppositeEssenceSpellId(oppositeEssenceSpellId)
        , m_surgeSpellId(surgeSpellId)
        , m_vortexSpellId(vortexSpellId)
        , m_shieldSpellId(shieldSpellId)
        , m_twinPactSpellId(twinPactSpellId)
        , m_spikeSpellId(spikeSpellId)
        , m_touchSpellId(touchSpellId)
    { }

    AuraStateType m_auraStateId;
    uint32 m_weaponId;
    uint32 m_sisterId;
    uint32 m_emphatySpellId;
    uint32 m_oppositeEssenceSpellId;
    uint32 m_surgeSpellId;
    uint32 m_vortexSpellId;
    uint32 m_shieldSpellId;
    uint32 m_twinPactSpellId;
    uint32 m_spikeSpellId;
    uint32 m_touchSpellId;

    // Called when sister pointer needed
    Creature* GetSister()
    {
        return ObjectAccessor::GetCreature((*me), instance->GetGuidData(m_sisterId));
    }

    void Reset() override
    {
        summons.DespawnAll();
        me->ModifyAuraState(m_auraStateId, true);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_PASSIVE);
    }

    void EnterEvadeMode() override
    {
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_DARK_ESSENCE_HELPER);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_POWERING_UP_HELPER);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_LIGHT_ESSENCE_HELPER);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_POWERING_UP_HELPER);
        instance->SetBossState(BOSS_VALKIRIES, FAIL);
    }

    void OnDespawn() override
    {
        summons.DespawnAll();
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_VORTEX:
                Talk(EMOTE_VORTEX);
                DoCastAOE(m_vortexSpellId);
                break;
            case ACTION_PACT:
                {
                    Talk(EMOTE_TWIN_PACT);
                    Talk(SAY_TWIN_PACT);

                    if (Creature* sister = GetSister())
                        sister->CastSpell(sister, SPELL_POWER_TWINS, false);

                    DoCast(me, m_shieldSpellId);
                    DoCast(me, m_twinPactSpellId);
                }
                break;
            case ACTION_READY_TO_FIGHT:
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                me->SetReactState(REACT_AGGRESSIVE);
                break;
            case ACTION_ENABLE_POWER_OF_THE_TWINS:
                SetEquipmentSlots(false, m_weaponId, m_weaponId, EQUIP_UNEQUIP);
                me->SetCanDualWield(true);
                break;
            case ACTION_DISABLE_POWER_OF_THE_TWINS:
                SetEquipmentSlots(false, m_weaponId, EQUIP_UNEQUIP, EQUIP_UNEQUIP);
                me->SetCanDualWield(false);
                break;
        }
    }

    void EnterCombat(Unit* /*who*/) override
    {
        _EnterCombat();

        if (Creature* sister = GetSister())
            if (!sister->IsInCombat())
                sister->SetInCombatWithZone();

        Talk(SAY_AGGRO);
        DoCast(me, m_surgeSpellId);
        events.ScheduleEvent(EVENT_TWIN_SPIKE, 20000);
        events.ScheduleEvent(EVENT_BERSERK, IsHeroic() ? 360000 : 600000);

        if (IsHeroic())
            events.ScheduleEvent(EVENT_TOUCH, urand(10000, 15000));
    }

    void KilledUnit(Unit* who) override
    {
        if (who->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_KILL_PLAYER);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
    {
        if (Creature* sister = GetSister())
        {
            if (sister->GetHealth() <= damage)
                me->Kill(sister);
            else if (sister->IsAlive())
            {
                sister->ModifyHealth(-int32(damage));
                sister->LowerPlayerDamageReq(damage);
            }
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);

        if (Creature* sister = GetSister())
        {
            if (!sister->IsAlive())
            {
                _JustDied();
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_DARK_ESSENCE_HELPER);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_POWERING_UP_HELPER);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_LIGHT_ESSENCE_HELPER);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_POWERING_UP_HELPER);
            }
            else
            {
                me->Kill(sister);
                events.Reset();
                summons.DespawnAll();
            }
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_TWIN_SPIKE:
                DoCastVictim(m_spikeSpellId);
                events.ScheduleEvent(EVENT_TWIN_SPIKE, 20000);
                break;
            case EVENT_TOUCH:
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 200.0f, true, m_oppositeEssenceSpellId))
                        me->CastCustomSpell(m_touchSpellId, SPELLVALUE_MAX_TARGETS, 1, target, false);

                    events.ScheduleEvent(EVENT_TOUCH, urand(10000, 15000));
                }
                break;
            case EVENT_BERSERK:
                DoCast(me, SPELL_BERSERK);
                Talk(SAY_BERSERK);
                break;
        }
    }
};

class boss_fjola : public CreatureScript
{
    public:
        boss_fjola() : CreatureScript("boss_fjola") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public boss_twin_baseAI
        {
            creature_script_impl(Creature* creature)
                : boss_twin_baseAI(creature, AURA_STATE_UNKNOWN22, EQUIP_MAIN_1, NPC_DARKBANE, SPELL_TWIN_EMPATHY_DARK, SPELL_DARK_ESSENCE_HELPER,
                    SPELL_LIGHT_SURGE, SPELL_LIGHT_VORTEX, SPELL_LIGHT_SHIELD, SPELL_LIGHT_TWIN_PACT, SPELL_LIGHT_TWIN_SPIKE, SPELL_LIGHT_TOUCH)
            { }

            uint8 stage[4];
            uint8 currentstage;

            void InitializeAI()
            {
                Reset();
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                me->SummonCreature(NPC_LIGHT_ESSENCE, EssenceSP[0]);
                me->SummonCreature(NPC_LIGHT_ESSENCE, EssenceSP[1]);
            }

            void Reset() override
            {
                boss_twin_baseAI::Reset();
                SetEquipmentSlots(false, EQUIP_MAIN_1, EQUIP_UNEQUIP, EQUIP_NO_CHANGE);
                instance->DoStopTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT,  EVENT_START_TWINS_FIGHT);

                currentstage = 0;

                for (uint8 i = 0; i < 4; ++i)
                    stage[i] = i;

                std::random_shuffle(stage, stage + 4);
            }

            void JustSummoned(Creature* summoned) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_BULLET_DARK:
                    case NPC_BULLET_LIGHT:
                        summoned->CastSpell(summoned, SPELL_BULLET_AGGRO, false);
                        break;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void EnterCombat(Unit* who) override
            {
                boss_twin_baseAI::EnterCombat(who);
                instance->DoStartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT,  EVENT_START_TWINS_FIGHT);
                events.ScheduleEvent(EVENT_SPECIAL_ABILITY, 45000);

                if (Creature* controller = me->SummonCreature(NPC_BULLET_CONTROLLER, ArenaCenterPos, TEMPSUMMON_MANUAL_DESPAWN))
                    controller->CastSpell(controller, SPELL_CONTROLLER_PERIODIC, false, NULL, NULL, me->GetGUID());
            }

            void ExecuteEvent(uint32 eventId) override
            {
                if (eventId == EVENT_SPECIAL_ABILITY)
                {
                    if (currentstage == MAX_STAGES)
                    {
                        currentstage = 0;
                        std::random_shuffle(stage, stage + 4);
                    }

                    switch (stage[currentstage])
                    {
                        case STAGE_DARK_VORTEX:
                            {
                                if (Creature* sister = GetSister())
                                    if (sister->IsAIEnabled())
                                        sister->AI()->DoAction(ACTION_VORTEX);
                            }
                            break;
                        case STAGE_DARK_PACT:
                            {
                                if (Creature* sister = GetSister())
                                    if (sister->IsAIEnabled())
                                        sister->AI()->DoAction(ACTION_PACT);
                            }
                            break;
                        case STAGE_LIGHT_VORTEX:
                            DoAction(ACTION_VORTEX);
                            break;
                        case STAGE_LIGHT_PACT:
                            DoAction(ACTION_PACT);
                            break;
                    }

                    ++currentstage;
                    events.ScheduleEvent(EVENT_SPECIAL_ABILITY, 45000);
                }
                else
                    boss_twin_baseAI::ExecuteEvent(eventId);
            }
        };
};

class boss_eydis : public CreatureScript
{
    public:
        boss_eydis() : CreatureScript("boss_eydis") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public boss_twin_baseAI
        {
            creature_script_impl(Creature* creature)
                : boss_twin_baseAI(creature, AURA_STATE_UNKNOWN19, EQUIP_MAIN_2, NPC_LIGHTBANE, SPELL_TWIN_EMPATHY_LIGHT, SPELL_LIGHT_ESSENCE_HELPER,
                    SPELL_DARK_SURGE, SPELL_DARK_VORTEX, SPELL_DARK_SHIELD, SPELL_DARK_TWIN_PACT, SPELL_DARK_TWIN_SPIKE, SPELL_DARK_TOUCH)
            { }

            void InitializeAI()
            {
                Reset();
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                me->SummonCreature(NPC_DARK_ESSENCE, EssenceSP[2]);
                me->SummonCreature(NPC_DARK_ESSENCE, EssenceSP[3]);
            }

            void Reset() override
            {
                boss_twin_baseAI::Reset();
                SetEquipmentSlots(false, EQUIP_MAIN_2, EQUIP_UNEQUIP, EQUIP_NO_CHANGE);
            }
        };
};

class npc_valkyr_twins_essence_of_twin : public CreatureScript
{
    public:
        npc_valkyr_twins_essence_of_twin() : CreatureScript("npc_valkyr_twins_essence_of_twin") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void OnSpellClick(Unit* clicker, bool& /*result*/) override
            {
                switch (me->GetEntry())
                {
                    case NPC_LIGHT_ESSENCE:
                        clicker->RemoveAura(SPELL_DARK_ESSENCE_HELPER);
                        clicker->RemoveAura(SPELL_DARK_ESSENCE_EFFECT_HELPER);
                        clicker->RemoveAura(SPELL_EMPOWERED_DARKNESS_HELPER);
                        clicker->RemoveAura(SPELL_TOUCH_OF_LIGHT_HELPER);
                        break;
                    case NPC_DARK_ESSENCE:
                        clicker->RemoveAura(SPELL_LIGHT_ESSENCE_HELPER);
                        clicker->RemoveAura(SPELL_LIGHT_ESSENCE_EFFECT_HELPER);
                        clicker->RemoveAura(SPELL_EMPOWERED_LIGHT_HELPER);
                        clicker->RemoveAura(SPELL_TOUCH_OF_DARKNESS_HELPER);
                        break;
                }
            }
        };
};

class spell_valkyr_twins_powering_up : public SpellScriptLoader
{
    public:
        spell_valkyr_twins_powering_up() : SpellScriptLoader("spell_valkyr_twins_powering_up") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandleEffectApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                {
                    if (GetStackAmount() == 100)
                    {
                        if (target->GetDummyAuraEffect(SPELLFAMILY_GENERIC, 2206, EFFECT_1))
                            target->CastSpell(target, SPELL_EMPOWERED_DARK, true);

                        if (target->GetDummyAuraEffect(SPELLFAMILY_GENERIC, 2845, EFFECT_1))
                            target->CastSpell(target, SPELL_EMPOWERED_LIGHT, true);

                        Remove();
                    }
                }
            }

            void Register() override
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::HandleEffectApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_valkyr_twins_power_of_the_twins : public SpellScriptLoader
{
    public:
        spell_valkyr_twins_power_of_the_twins() : SpellScriptLoader("spell_valkyr_twins_power_of_the_twins") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandleEffectApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_ENABLE_POWER_OF_THE_TWINS);
            }

            void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_DISABLE_POWER_OF_THE_TWINS);
            }

            void Register() override
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::HandleEffectApply, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::HandleEffectRemove, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);

            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_valkyr_twins_bullet_controller_periodic : public SpellScriptLoader
{
    public:
        spell_valkyr_twins_bullet_controller_periodic() : SpellScriptLoader("spell_valkyr_twins_bullet_controller_periodic") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandlePeriodic(AuraEffect const* aurEff)
            {
                PreventDefaultAction();
                Unit* caster = GetCaster();
                Unit* target = GetTarget();

                if (caster && target)
                {
                    target->CastCustomSpell(66152, SPELLVALUE_MAX_TARGETS, urand(1, 6), NULL, true, NULL, NULL, caster->GetGUID());
                    target->CastCustomSpell(66153, SPELLVALUE_MAX_TARGETS, urand(1, 6), NULL, true, NULL, NULL, caster->GetGUID());
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_valkyr_twins_bullet_aggro : public SpellScriptLoader
{
    public:
        spell_valkyr_twins_bullet_aggro() : SpellScriptLoader("spell_valkyr_twins_bullet_aggro") { }

    public:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            class BulletCheck
            {
                public:
                    explicit BulletCheck(Unit* caster, uint32 targetEntry)
                        : m_caster(caster)
                        , m_targetEntry(targetEntry)
                    { }

                    bool operator()(WorldObject* object) const
                    {
                        return object->GetEntry() != m_targetEntry || m_caster->GetDistance2d(object) < 50.f;
                    }

                private:
                    Unit* m_caster;
                    uint32 m_targetEntry;
            };

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    uint32 targetEntry = caster->GetEntry() == NPC_BULLET_LIGHT ? NPC_BULLET_STALKER_LIGHT : NPC_BULLET_STALKER_DARK;
                    targets.remove_if(BulletCheck(caster, targetEntry));

                    if (!targets.empty())
                    {
                        if (auto target = Trinity::Containers::SelectRandomContainerElement(targets))
                        {
                            caster->GetMotionMaster()->MoveSplinePoint(*target, 0.f, false, true);
                            caster->m_Events.AddEvent(new DelayEventCastSpell(caster, GetSpellInfo()->Id), caster->m_Events.CalculateTime(caster->GetSplineDuration()), 0, DEFAULT_BASIC_EVENT_ID);
                        }
                    }
                }
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_valkyr_twins_bullet_searcher : public SpellScriptLoader
{
    public:
        spell_valkyr_twins_bullet_searcher(const char* scriptName, uint32 unleashedEnergySpellId)
            : SpellScriptLoader(scriptName)
            , m_unleashedEnergySpellId(unleashedEnergySpellId)
        { }

    private:
        uint32 m_unleashedEnergySpellId;

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl(uint32 unleashedEnergySpellId)
                : m_unleashedEnergySpellId(unleashedEnergySpellId)
            { }

        private:
            uint32 m_unleashedEnergySpellId;

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Creature* caster = GetCreatureCaster())
                {
                    caster->StopMoving();
                    caster->RemoveAllAuras();
                    caster->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                    caster->CastSpell((Unit*)NULL, m_unleashedEnergySpellId, false);
                    caster->DespawnOrUnsummon(1000);
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl(m_unleashedEnergySpellId);
        }
};

class spell_valkyr_twins_essence : public SpellScriptLoader
{
    public:
        spell_valkyr_twins_essence(const char* scriptName, uint32 oppositeEssenceSpellId)
            : SpellScriptLoader(scriptName)
            , m_oppositeEssenceSpellId(oppositeEssenceSpellId)
        { }

    private:
        uint32 m_oppositeEssenceSpellId;

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl(uint32 oppositeEssenceSpellId)
                : m_oppositeEssenceSpellId(oppositeEssenceSpellId)
            { }

        private:
            uint32 m_oppositeEssenceSpellId;

            void ExtraEffect()
            {
                if (Unit* caster = GetCaster())
                {
                    uint32 oppositeEssenceSpellId = sSpellMgr->GetSpellIdForDifficulty(m_oppositeEssenceSpellId, caster);
                    caster->RemoveAura(oppositeEssenceSpellId);
                }
            }

            void Register() override
            {
                BeforeCast += SpellCastFn(spell_script_impl::ExtraEffect);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl(m_oppositeEssenceSpellId);
        }

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void ExtraEffect(AuraEffect* /*aurEff*/, DamageInfo & dmgInfo, uint32& /*absorbAmount*/)
            {
                if (Unit* owner = GetUnitOwner())
                {
                    if (const SpellInfo* damageSpell = dmgInfo.GetSpellInfo())
                    {
                        int32 stacksCount = damageSpell->Effects[EFFECT_0].CalcValue() / 1000;

                        // Twin Vortex part
                        uint32 lightVortex = sSpellMgr->GetSpellIdForDifficulty(SPELL_LIGHT_VORTEX_DAMAGE, owner);
                        uint32 darkVortex = sSpellMgr->GetSpellIdForDifficulty(SPELL_DARK_VORTEX_DAMAGE, owner);

                        if (lightVortex && darkVortex && stacksCount && (damageSpell->Id == darkVortex || damageSpell->Id == lightVortex))
                            owner->CastCustomSpell(SPELL_POWERING_UP, SPELLVALUE_AURA_STACK, stacksCount, owner);

                        // Picking floating balls
                        uint32 unleashedDark = sSpellMgr->GetSpellIdForDifficulty(SPELL_UNLEASHED_DARK, owner);
                        uint32 unleashedLight = sSpellMgr->GetSpellIdForDifficulty(SPELL_UNLEASHED_LIGHT, owner);

                        if (unleashedDark && unleashedLight && stacksCount && (damageSpell->Id == unleashedDark || damageSpell->Id == unleashedLight))
                            owner->CastCustomSpell(SPELL_POWERING_UP, SPELLVALUE_AURA_STACK, stacksCount, owner);
                    }
                }
            }

            void Register() override
            {
                OnEffectAbsorb += AuraEffectAbsorbFn(aura_script_impl::ExtraEffect, EFFECT_0);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_twin_valkyr()
{
    new boss_fjola();
    new boss_eydis();
    new npc_valkyr_twins_essence_of_twin();

    new spell_valkyr_twins_powering_up();
    new spell_valkyr_twins_power_of_the_twins();
    new spell_valkyr_twins_bullet_controller_periodic();
    new spell_valkyr_twins_bullet_aggro();
    new spell_valkyr_twins_bullet_searcher("spell_valkyr_twins_bullet_searcher_dark", SPELL_UNLEASHED_DARK);
    new spell_valkyr_twins_bullet_searcher("spell_valkyr_twins_bullet_searcher_light", SPELL_UNLEASHED_LIGHT);
    new spell_valkyr_twins_essence("spell_valkyr_twins_light_essence", SPELL_DARK_ESSENCE);
    new spell_valkyr_twins_essence("spell_valkyr_twins_dark_essence", SPELL_LIGHT_ESSENCE);
}

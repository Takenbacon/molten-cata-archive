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
#include "icecrown_citadel.h"

enum Texts
{
    // Blood Queen Lana'Thel
    SAY_INTRO_1                         = 0,
    SAY_INTRO_2                         = 1,

    // Prince Keleseth
    SAY_KELESETH_INVOCATION             = 0,
    EMOTE_KELESETH_INVOCATION           = 1,
    SAY_KELESETH_SPECIAL                = 2,
    SAY_KELESETH_KILL                   = 3,
    EMOTE_KELESETH_BERSERK              = 4,
    SAY_KELESETH_DEATH                  = 5,

    // Prince Taldaram
    SAY_TALDARAM_INVOCATION             = 0,
    EMOTE_TALDARAM_INVOCATION           = 1,
    SAY_TALDARAM_SPECIAL                = 2,
    EMOTE_TALDARAM_FLAME                = 3,
    SAY_TALDARAM_KILL                   = 4,
    EMOTE_TALDARAM_BERSERK              = 5,
    EMOTE_TALDARAM_DEATH                = 6,

    // Prince Valanar
    SAY_VALANAR_INVOCATION              = 0,
    EMOTE_VALANAR_INVOCATION            = 1,
    SAY_VALANAR_SPECIAL                 = 2,
    EMOTE_VALANAR_SHOCK_VORTEX          = 3,
    SAY_VALANAR_KILL                    = 4,
    SAY_VALANAR_BERSERK                 = 5,
    SAY_VALANAR_DEATH                   = 6,
};

enum Spells
{
    SPELL_FEIGN_DEATH                   = 71598,
    SPELL_OOC_INVOCATION_VISUAL         = 70934,
    SPELL_INVOCATION_VISUAL_ACTIVE      = 71596,

    // Heroic mode
    SPELL_SHADOW_PRISON                 = 72998,
    SPELL_SHADOW_PRISON_DAMAGE          = 72999,
    SPELL_SHADOW_PRISON_DUMMY           = 73001,

    // Prince Keleseth
    SPELL_INVOCATION_OF_BLOOD_KELESETH  = 70981,
    SPELL_SHADOW_RESONANCE              = 71943,
    SPELL_SHADOW_LANCE                  = 71405,
    SPELL_EMPOWERED_SHADOW_LANCE        = 71815,

    // Dark Nucleus
    SPELL_SHADOW_RESONANCE_AURA         = 72980,
    SPELL_SHADOW_RESONANCE_RESIST       = 71822,

    // Prince Taldaram
    SPELL_INVOCATION_OF_BLOOD_TALDARAM  = 70982,
    SPELL_GLITTERING_SPARKS             = 71806,
    SPELL_CONJURE_FLAME                 = 71718,
    SPELL_CONJURE_EMPOWERED_FLAME       = 72040,

    // Ball of Flame
    SPELL_FLAME_SPHERE_SPAWN_EFFECT     = 55891, // cast from creature_template_addon (needed cast before entering world)
    SPELL_BALL_OF_FLAMES_VISUAL         = 71706,
    SPELL_BALL_OF_FLAMES                = 71714,
    SPELL_FLAMES                        = 71393,
    SPELL_FLAME_SPHERE_DEATH_EFFECT     = 55947,

    // Ball of Inferno Flame
    SPELL_BALL_OF_FLAMES_PROC           = 71756,
    SPELL_BALL_OF_FLAMES_PERIODIC       = 71709,

    // Prince Valanar
    SPELL_INVOCATION_OF_BLOOD_VALANAR   = 70952,
    SPELL_KINETIC_BOMB_TARGET           = 72053,
    SPELL_KINETIC_BOMB                  = 72080,
    SPELL_SHOCK_VORTEX                  = 72037,
    SPELL_EMPOWERED_SHOCK_VORTEX        = 72039,

    // Kinetic Bomb
    SPELL_UNSTABLE                      = 72059,
    SPELL_KINETIC_BOMB_VISUAL           = 72054,
    SPELL_KINETIC_BOMB_EXPLOSION        = 72052,
    SPELL_KINETIC_BOMB_KNOCKBACK        = 72087,

    // Shock Vortex
    SPELL_SHOCK_VORTEX_PERIODIC         = 71945,
    SPELL_SHOCK_VORTEX_DUMMY            = 72633,
};

enum Events
{
    EVENT_INVOCATION_OF_BLOOD           = 3,
    EVENT_BERSERK                       = 4,

    // Keleseth
    EVENT_SHADOW_RESONANCE              = 5,
    EVENT_SHADOW_LANCE                  = 6,

    // Taldaram
    EVENT_GLITTERING_SPARKS             = 7,
    EVENT_CONJURE_FLAME                 = 8,

    // Valanar
    EVENT_KINETIC_BOMB                  = 9,
    EVENT_SHOCK_VORTEX                  = 10,
    EVENT_BOMB_DESPAWN                  = 11,
    EVENT_CONTINUE_FALLING              = 12,
    EVENT_KINETIC_BOOM                  = 13,
};

enum Actions
{
    ACTION_STAND_UP                     = 1,
    ACTION_STAND_UP_ROAR                = 2,
    ACTION_CAST_INVOCATION              = 3,
    ACTION_REMOVE_INVOCATION            = 4,
    ACTION_KINETIC_BOMB_JUMP            = 5,
    ACTION_FLAME_BALL_CHASE             = 6,
};

enum
{
    UNIMPOVERED_HEALTH                  = 1,
};

Position const introFinalPos = { 4660.490f, 2769.200f, 430.0000f, 0.f };

Position const triggerPos = { 4680.231f, 2769.134f, 379.9256f, 3.121708f };

Position const triggerEndPos = { 4680.180f, 2769.150f, 365.5000f, 3.121708f };

class boss_blood_council_controller : public CreatureScript
{
    public:
        boss_blood_council_controller() : CreatureScript("boss_blood_council_controller") { }

    private:
        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_BLOOD_PRINCE_COUNCIL) { }

            struct InvocationData
            {
                ObjectGuid guid;
                uint32 spellId;
                uint32 textId;
                uint32 visualSpell;

                InvocationData(ObjectGuid _guid, uint32 _spellId, uint32 _textId, uint32 _visualSpell)
                {
                    guid = _guid;
                    spellId = _spellId;
                    textId = _textId;
                    visualSpell = _visualSpell;
                }

                InvocationData() : spellId(0), textId(0), visualSpell(0) { }
            } invocationOrder[3];

            uint32 invocationStage;

            void Reset() override
            {
                events.Reset();
                invocationStage = 0;

                instance->SetBossState(DATA_BLOOD_PRINCE_COUNCIL, NOT_STARTED);
                instance->SetData(DATA_ORB_WHISPERER_ACHIEVEMENT, uint32(true));
            }

            void EnterEvadeMode() override
            {
                if (me->IsInEvadeMode())
                    return;

                BossAI::EnterEvadeMode();

                if (Creature* keleseth = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_PRINCE_KELESETH_GUID)))
                    if (keleseth->IsAIEnabled())
                        keleseth->AI()->EnterEvadeMode();

                if (Creature* taldaram = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_PRINCE_TALDARAM_GUID)))
                    if (taldaram->IsAIEnabled())
                        taldaram->AI()->EnterEvadeMode();

                if (Creature* valanar = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_PRINCE_VALANAR_GUID)))
                    if (valanar->IsAIEnabled())
                        valanar->AI()->EnterEvadeMode();

                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_SHADOW_RESONANCE_RESIST);
            }

            void EnterCombat(Unit* who) override
            {
                _EnterCombat();

                if (Creature* keleseth = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_PRINCE_KELESETH_GUID)))
                    keleseth->SetInCombatWithZone();

                if (Creature* taldaram = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_PRINCE_TALDARAM_GUID)))
                    taldaram->SetInCombatWithZone();

                if (Creature* valanar = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_PRINCE_VALANAR_GUID)))
                    valanar->SetInCombatWithZone();

                invocationOrder[0] = InvocationData(instance->GetGuidData(DATA_PRINCE_VALANAR_GUID), SPELL_INVOCATION_OF_BLOOD_VALANAR, EMOTE_VALANAR_INVOCATION, 71070);

                if (urand(0, 1))
                {
                    invocationOrder[1] = InvocationData(instance->GetGuidData(DATA_PRINCE_TALDARAM_GUID), SPELL_INVOCATION_OF_BLOOD_TALDARAM, EMOTE_TALDARAM_INVOCATION, 71081);
                    invocationOrder[2] = InvocationData(instance->GetGuidData(DATA_PRINCE_KELESETH_GUID), SPELL_INVOCATION_OF_BLOOD_KELESETH, EMOTE_KELESETH_INVOCATION, 71080);
                }
                else
                {
                    invocationOrder[1] = InvocationData(instance->GetGuidData(DATA_PRINCE_KELESETH_GUID), SPELL_INVOCATION_OF_BLOOD_KELESETH, EMOTE_KELESETH_INVOCATION, 71080);
                    invocationOrder[2] = InvocationData(instance->GetGuidData(DATA_PRINCE_TALDARAM_GUID), SPELL_INVOCATION_OF_BLOOD_TALDARAM, EMOTE_TALDARAM_INVOCATION, 71081);
                }

                DoCast(me, SPELL_INVOCATION_OF_BLOOD_VALANAR);
                events.ScheduleEvent(EVENT_INVOCATION_OF_BLOOD, 46500);
            }

            void JustDied(Unit* killer) override
            {
                _JustDied();

                // kill all prices
                for (uint8 i = 0; i < 3; ++i)
                {
                    if (Creature* prince = ObjectAccessor::GetCreature(*me, invocationOrder[i].guid))
                    {
                        // make sure looting is allowed
                        if (me->IsDamageEnoughForLootingAndReward() && invocationStage == i)
                            prince->LowerPlayerDamageReq(prince->GetMaxHealth());

                        killer->Kill(prince);
                    }
                }

                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_SHADOW_RESONANCE_RESIST);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_INVOCATION_OF_BLOOD)
                {
                    Creature* oldPrince = ObjectAccessor::GetCreature(*me, invocationOrder[invocationStage].guid);

                    if (++invocationStage == 3)
                        invocationStage = 0;

                    Creature* newPrince = ObjectAccessor::GetCreature(*me, invocationOrder[invocationStage].guid);

                    if (oldPrince)
                    {
                        oldPrince->AI()->DoAction(ACTION_REMOVE_INVOCATION);

                        if (newPrince)
                            oldPrince->CastSpell(newPrince, invocationOrder[invocationStage].visualSpell, true);
                    }

                    if (newPrince)
                    {
                        newPrince->SetHealth(me->GetHealth());
                        newPrince->AI()->Talk(uint8(invocationOrder[invocationStage].textId));
                    }

                    DoCast(me, invocationOrder[invocationStage].spellId);
                    events.ScheduleEvent(EVENT_INVOCATION_OF_BLOOD, 46500);
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class boss_blood_council_prince_keleseth : public CreatureScript
{
    public:
        boss_blood_council_prince_keleseth() : CreatureScript("boss_blood_council_prince_keleseth") { }

    private:
        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, DATA_BLOOD_PRINCE_COUNCIL)
                , isEmpowered(false)
            { }

            bool isEmpowered;

            void InitializeAI() override
            {
                if (!me->isDead())
                {
                    Reset();
                    DoCast(me, SPELL_FEIGN_DEATH);

                    me->SetHealth(UNIMPOVERED_HEALTH);
                    me->SetReactState(REACT_DEFENSIVE);
                }
            }

            void Reset() override
            {
                events.Reset();
                summons.DespawnAll();

                isEmpowered = false;
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void JustReachedHome() override
            {
                me->SetHealth(UNIMPOVERED_HEALTH);
            }

            void EnterEvadeMode() override
            {
                if (me->IsInEvadeMode())
                    return;

                BossAI::EnterEvadeMode();

                if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BLOOD_PRINCES_CONTROL)))
                    if (controller->IsAIEnabled())
                        controller->AI()->EnterEvadeMode();
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_STAND_UP:
                        me->RemoveAurasDueToSpell(SPELL_FEIGN_DEATH);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_STAND_UP_ROAR), me->m_Events.CalculateTime(1000));
                        break;
                    case ACTION_STAND_UP_ROAR:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
                        break;
                    case ACTION_CAST_INVOCATION:
                        isEmpowered = true;
                        Talk(SAY_KELESETH_INVOCATION);
                        DoCast(me, SPELL_INVOCATION_VISUAL_ACTIVE, true);
                        break;
                    case ACTION_REMOVE_INVOCATION:
                        isEmpowered = false;
                        me->SetHealth(UNIMPOVERED_HEALTH);
                        me->RemoveAurasDueToSpell(SPELL_INVOCATION_VISUAL_ACTIVE);
                        me->RemoveAurasDueToSpell(SPELL_INVOCATION_OF_BLOOD_KELESETH);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BLOOD_PRINCES_CONTROL)))
                    if (!controller->IsInCombat())
                        controller->SetInCombatWithZone();

                if (IsHeroic())
                {
                    me->AddAura(SPELL_SHADOW_PRISON, me);
                    DoCast(me, SPELL_SHADOW_PRISON_DUMMY);
                }

                events.ScheduleEvent(EVENT_BERSERK, 600000);
                events.ScheduleEvent(EVENT_SHADOW_RESONANCE, urand(10000, 15000));
                events.ScheduleEvent(EVENT_SHADOW_LANCE, 2000);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void DamageDealt(Unit* /*target*/, uint32& damage, DamageEffectType damageType, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damageType != SPELL_DIRECT_DAMAGE)
                    return;

                if (damage > RAID_MODE<uint32>(23000, 25000, 23000, 25000))
                    instance->SetData(DATA_ORB_WHISPERER_ACHIEVEMENT, uint32(false));
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!isEmpowered)
                {
                    me->AddThreat(attacker, float(damage));
                    damage = 0;
                }
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_KELESETH_KILL);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
                summons.DespawnAll();

                Talk(SAY_KELESETH_DEATH);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim() || !CheckInRoom())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BERSERK:
                            DoCast(me, SPELL_BERSERK);
                            Talk(EMOTE_KELESETH_BERSERK);
                            break;
                        case EVENT_SHADOW_RESONANCE:
                            Talk(SAY_KELESETH_SPECIAL);
                            DoCast(me, SPELL_SHADOW_RESONANCE);
                            events.ScheduleEvent(EVENT_SHADOW_RESONANCE, urand(10000, 15000));
                            break;
                        case EVENT_SHADOW_LANCE:
                            {
                                if (isEmpowered)
                                    DoCastVictim(SPELL_EMPOWERED_SHADOW_LANCE);
                                else
                                    DoCastVictim(SPELL_SHADOW_LANCE);

                                events.ScheduleEvent(EVENT_SHADOW_LANCE, 2000);
                            }
                            break;
                    }
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class boss_blood_council_prince_taldaram : public CreatureScript
{
    public:
        boss_blood_council_prince_taldaram() : CreatureScript("boss_blood_council_prince_taldaram") { }

    private:
        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, DATA_BLOOD_PRINCE_COUNCIL)
                , isEmpowered(false)
            { }

            bool isEmpowered;

            void InitializeAI() override
            {
                if (!me->isDead())
                {
                    Reset();
                    DoCast(me, SPELL_FEIGN_DEATH);

                    me->SetHealth(UNIMPOVERED_HEALTH);
                    me->SetReactState(REACT_DEFENSIVE);
                }
            }

            void Reset() override
            {
                events.Reset();
                summons.DespawnAll();

                isEmpowered = false;
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void JustReachedHome() override
            {
                me->SetHealth(UNIMPOVERED_HEALTH);
            }

            void EnterEvadeMode() override
            {
                if (me->IsInEvadeMode())
                    return;

                BossAI::EnterEvadeMode();

                if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BLOOD_PRINCES_CONTROL)))
                    if (controller->IsAIEnabled())
                        controller->AI()->EnterEvadeMode();
            }

            void JustSummoned(Creature* summoned) override
            {
                Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, -10.0f, true); // first try at distance

                if (!target)
                    target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true);     // too bad for you raiders, its going to boom

                if (summoned->GetEntry() == NPC_BALL_OF_INFERNO_FLAME && target)
                    Talk(EMOTE_TALDARAM_FLAME, target);

                if (target)
                    summoned->AI()->SetGUID(target->GetGUID());

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_STAND_UP:
                        me->RemoveAurasDueToSpell(SPELL_FEIGN_DEATH);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_STAND_UP_ROAR), me->m_Events.CalculateTime(1000));
                        break;
                    case ACTION_STAND_UP_ROAR:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
                        break;
                    case ACTION_CAST_INVOCATION:
                        Talk(SAY_TALDARAM_INVOCATION);
                        DoCast(me, SPELL_INVOCATION_VISUAL_ACTIVE, true);
                        isEmpowered = true;
                        break;
                    case ACTION_REMOVE_INVOCATION:
                        me->SetHealth(UNIMPOVERED_HEALTH);
                        me->RemoveAurasDueToSpell(SPELL_INVOCATION_VISUAL_ACTIVE);
                        me->RemoveAurasDueToSpell(SPELL_INVOCATION_OF_BLOOD_TALDARAM);
                        isEmpowered = false;
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BLOOD_PRINCES_CONTROL)))
                    if (!controller->IsInCombat())
                        controller->SetInCombatWithZone();

                if (IsHeroic())
                    me->AddAura(SPELL_SHADOW_PRISON, me);

                events.ScheduleEvent(EVENT_BERSERK, 600000);
                events.ScheduleEvent(EVENT_GLITTERING_SPARKS, urand(12000, 15000));
                events.ScheduleEvent(EVENT_CONJURE_FLAME, 20000);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void DamageDealt(Unit* /*target*/, uint32& damage, DamageEffectType damageType, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damageType != SPELL_DIRECT_DAMAGE)
                    return;

                if (damage > RAID_MODE<uint32>(23000, 25000, 23000, 25000))
                    instance->SetData(DATA_ORB_WHISPERER_ACHIEVEMENT, uint32(false));
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!isEmpowered)
                {
                    me->AddThreat(attacker, float(damage));
                    damage = 0;
                }
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_TALDARAM_KILL);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
                summons.DespawnAll();

                Talk(EMOTE_TALDARAM_DEATH);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim() || !CheckInRoom())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BERSERK:
                            DoCast(me, SPELL_BERSERK);
                            Talk(EMOTE_TALDARAM_BERSERK);
                            break;
                        case EVENT_GLITTERING_SPARKS:
                            DoCastVictim(SPELL_GLITTERING_SPARKS);
                            events.ScheduleEvent(EVENT_GLITTERING_SPARKS, urand(15000, 50000));
                            break;
                        case EVENT_CONJURE_FLAME:
                            {
                                Talk(SAY_TALDARAM_SPECIAL);

                                if (isEmpowered)
                                {
                                    DoCast(me, SPELL_CONJURE_EMPOWERED_FLAME);
                                    events.ScheduleEvent(EVENT_CONJURE_FLAME, urand(15000, 25000));
                                }
                                else
                                {
                                    DoCast(me, SPELL_CONJURE_FLAME);
                                    events.ScheduleEvent(EVENT_CONJURE_FLAME, urand(20000, 30000));
                                }
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class boss_blood_council_prince_valanar : public CreatureScript
{
    public:
        boss_blood_council_prince_valanar() : CreatureScript("boss_blood_council_prince_valanar") { }

    private:
        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, DATA_BLOOD_PRINCE_COUNCIL)
                , isEmpowered(false)
            { }

            bool isEmpowered;

            void InitializeAI() override
            {
                if (!me->isDead())
                {
                    Reset();
                    DoCast(me, SPELL_FEIGN_DEATH);

                    me->SetHealth(UNIMPOVERED_HEALTH);
                    me->SetReactState(REACT_DEFENSIVE);
                }
            }

            void Reset() override
            {
                events.Reset();
                summons.DespawnAll();

                isEmpowered = false;
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void JustReachedHome() override
            {
                if (instance->GetData(DATA_COUNCILE_INTRO_DONE))
                    if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BLOOD_PRINCES_CONTROL)))
                        controller->CastSpell(me, SPELL_INVOCATION_OF_BLOOD_VALANAR, false);
            }

            void EnterEvadeMode() override
            {
                if (me->IsInEvadeMode())
                    return;

                BossAI::EnterEvadeMode();

                if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BLOOD_PRINCES_CONTROL)))
                    if (controller->IsAIEnabled())
                        controller->AI()->EnterEvadeMode();
            }

            void JustSummoned(Creature* summoned) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_KINETIC_BOMB_TARGET:
                        summons.Summon(summoned);
                        summoned->CastSpell(summoned, SPELL_KINETIC_BOMB, true, NULL, NULL, me->GetGUID());
                        return;
                    case NPC_SHOCK_VORTEX:
                        summoned->CastSpell(summoned, SPELL_SHOCK_VORTEX_DUMMY, true);
                        summoned->CastSpell(summoned, SPELL_SHOCK_VORTEX_PERIODIC, true);
                        break;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_STAND_UP:
                        {
                            if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BLOOD_PRINCES_CONTROL)))
                                controller->CastSpell(me, SPELL_INVOCATION_OF_BLOOD_VALANAR, false);

                            me->RemoveAurasDueToSpell(SPELL_FEIGN_DEATH);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_STAND_UP_ROAR), me->m_Events.CalculateTime(1000));
                        }
                        break;
                    case ACTION_STAND_UP_ROAR:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
                        break;
                    case ACTION_CAST_INVOCATION:
                        isEmpowered = true;
                        Talk(SAY_VALANAR_INVOCATION);
                        DoCast(me, SPELL_INVOCATION_VISUAL_ACTIVE, true);
                        break;
                    case ACTION_REMOVE_INVOCATION:
                        isEmpowered = false;
                        me->SetHealth(UNIMPOVERED_HEALTH);
                        me->RemoveAurasDueToSpell(SPELL_INVOCATION_VISUAL_ACTIVE);
                        me->RemoveAurasDueToSpell(SPELL_INVOCATION_OF_BLOOD_VALANAR);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BLOOD_PRINCES_CONTROL)))
                    if (!controller->IsInCombat())
                        controller->SetInCombatWithZone();

                if (IsHeroic())
                    me->AddAura(SPELL_SHADOW_PRISON, me);

                events.ScheduleEvent(EVENT_BERSERK, 600000);
                events.ScheduleEvent(EVENT_KINETIC_BOMB, urand(18000, 24000));
                events.ScheduleEvent(EVENT_SHOCK_VORTEX, urand(15000, 20000));
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void DamageDealt(Unit* /*target*/, uint32& damage, DamageEffectType damageType, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damageType != SPELL_DIRECT_DAMAGE)
                    return;

                if (damage > RAID_MODE<uint32>(23000, 25000, 23000, 25000))
                    instance->SetData(DATA_ORB_WHISPERER_ACHIEVEMENT, uint32(false));
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!isEmpowered)
                {
                    me->AddThreat(attacker, float(damage));
                    damage = 0;
                }
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_VALANAR_KILL);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
                summons.DespawnAll();

                Talk(SAY_VALANAR_DEATH);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim() || !CheckInRoom())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BERSERK:
                            Talk(SAY_VALANAR_BERSERK);
                            DoCast(me, SPELL_BERSERK);
                            break;
                        case EVENT_KINETIC_BOMB:
                            {
                                Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.0f, true);

                                if (!target)
                                    target = me->GetVictim();

                                if (target)
                                {
                                    Talk(SAY_VALANAR_SPECIAL);
                                    DoCast(target, SPELL_KINETIC_BOMB_TARGET);
                                }

                                events.ScheduleEvent(EVENT_KINETIC_BOMB, urand(18000, 24000));
                            }
                            break;
                        case EVENT_SHOCK_VORTEX:
                            {
                                if (isEmpowered)
                                {
                                    Talk(EMOTE_VALANAR_SHOCK_VORTEX);
                                    DoCast(me, SPELL_EMPOWERED_SHOCK_VORTEX);
                                    events.ScheduleEvent(EVENT_SHOCK_VORTEX, 30000);
                                }
                                else
                                {
                                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.0f, true))
                                        DoCast(target, SPELL_SHOCK_VORTEX);

                                    events.ScheduleEvent(EVENT_SHOCK_VORTEX, urand(18000, 23000));
                                }
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_blood_council_blood_queen_lana_thel : public CreatureScript
{
    public:
        npc_blood_council_blood_queen_lana_thel() : CreatureScript("npc_blood_council_blood_queen_lana_thel") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                ACTION_INTRO_1   = 1,
                ACTION_INTRO_2   = 2,
            };

            InstanceScript* instance;

            void Reset() override
            {
                me->SetDisableGravity(true);

                if (instance->GetBossState(DATA_BLOOD_PRINCE_COUNCIL) == DONE)
                {
                    instance->SetData(DATA_COUNCILE_INTRO_DONE, uint32(true));
                    me->SetVisible(false);
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_INTRO_1:
                        {
                            // remove Feign Death from princes
                            if (Creature* keleseth = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_PRINCE_KELESETH_GUID)))
                                keleseth->AI()->DoAction(ACTION_STAND_UP);

                            if (Creature* taldaram = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_PRINCE_TALDARAM_GUID)))
                                taldaram->AI()->DoAction(ACTION_STAND_UP);

                            if (Creature* valanar = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_PRINCE_VALANAR_GUID)))
                            {
                                valanar->SetHealth(valanar->GetMaxHealth());
                                valanar->AI()->DoAction(ACTION_STAND_UP);
                            }

                            Talk(SAY_INTRO_2);
                            me->GetMotionMaster()->MoveSplinePoint(introFinalPos);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_2), me->m_Events.CalculateTime(me->GetSplineDuration()), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_INTRO_2:
                        me->SetVisible(false);
                        break;
                }
            }

            void MoveInLineOfSight(Unit* who) override
            {
                if (!instance->GetData(DATA_COUNCILE_INTRO_DONE) && who->GetTypeId() == TYPEID_PLAYER && me->IsWithinDistInMap(who, 35.0f, false))
                {
                    instance->SetData(DATA_COUNCILE_INTRO_DONE, uint32(true));

                    Talk(SAY_INTRO_1);
                    me->SetReactState(REACT_PASSIVE);

                    // summoned a visual trigger
                    if (Creature* summoned = DoSummon(NPC_FLOATING_TRIGGER, triggerPos, 15000, TEMPSUMMON_TIMED_DESPAWN))
                    {
                        summoned->CastSpell(summoned, SPELL_OOC_INVOCATION_VISUAL, true);
                        summoned->GetMotionMaster()->MoveSplinePoint(triggerEndPos, 1.f, false, true);
                    }

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_1), me->m_Events.CalculateTime(14000), true, DEFAULT_BASIC_EVENT_ID);
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_blood_council_ball_of_flame : public CreatureScript
{
    public:
        npc_blood_council_ball_of_flame() : CreatureScript("npc_blood_council_ball_of_flame") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , despawnTimer(0)
            { }

            InstanceScript* instance;
            ObjectGuid targetGUID;
            uint32 despawnTimer;

            void Reset() override
            {
                me->CastSpell(me, SPELL_BALL_OF_FLAMES_VISUAL, true);

                if (me->GetEntry() == NPC_BALL_OF_INFERNO_FLAME)
                {
                    me->CastSpell(me, SPELL_BALL_OF_FLAMES_PROC, true);
                    me->CastSpell(me, SPELL_BALL_OF_FLAMES_PERIODIC, true);
                }
            }

            void MovementInform(uint32 type, uint32 id) override
            {
                if (type == CHASE_MOTION_TYPE && id == targetGUID.GetCounter() && targetGUID)
                {
                    me->RemoveAurasDueToSpell(SPELL_BALL_OF_FLAMES_PERIODIC);
                    DoCast(me, SPELL_FLAMES);
                    despawnTimer = 1000;
                    targetGUID.Clear();
                }
            }

            void SetGUID(ObjectGuid guid, int32 /*type*/) override
            {
                targetGUID = guid;
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_FLAME_BALL_CHASE)
                {
                    if (Player* target = ObjectAccessor::GetPlayer(*me, targetGUID))
                    {
                        // need to clear states now because this call is before AuraEffect is fully removed
                        me->ClearUnitState(UNIT_STATE_CASTING | UNIT_STATE_STUNNED);

                        if (target && me->Attack(target, true))
                            me->GetMotionMaster()->MoveChase(target, 1.0f);
                    }
                }
            }

            void DamageDealt(Unit* /*target*/, uint32& damage, DamageEffectType damageType, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damageType != SPELL_DIRECT_DAMAGE)
                    return;

                if (damage > RAID_MODE<uint32>(23000, 25000, 23000, 25000))
                    instance->SetData(DATA_ORB_WHISPERER_ACHIEVEMENT, uint32(false));
            }

            void UpdateAI(uint32 diff) override
            {
                if (!despawnTimer)
                    return;

                if (despawnTimer <= diff)
                {
                    despawnTimer = 0;
                    DoCast(me, SPELL_FLAME_SPHERE_DEATH_EFFECT);
                }
                else
                    despawnTimer -= diff;
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_blood_council_kinetic_bomb : public CreatureScript
{
    public:
        npc_blood_council_kinetic_bomb() : CreatureScript("npc_blood_council_kinetic_bomb") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , groundZ(creature->GetPositionZ() - 20.f)
            { }

            EventMap events;
            float groundZ;

            void InitializeAI() override
            {
                me->SetReactState(REACT_PASSIVE);
                Reset();
            }

            void Reset() override
            {
                events.Reset();
                me->CastSpell(me, SPELL_UNSTABLE, true);
                me->CastSpell(me, SPELL_KINETIC_BOMB_VISUAL, true);
                events.ScheduleEvent(EVENT_CONTINUE_FALLING, 250);
                events.ScheduleEvent(EVENT_BOMB_DESPAWN, 60000);
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_KINETIC_BOMB_JUMP && !me->HasAura(SPELL_KINETIC_BOMB_KNOCKBACK))
                {
                    me->GetMotionMaster()->MoveSplinePoint(me->GetPositionX(), me->GetPositionY(), groundZ + 20.0f, true, true);

                    events.CancelEvent(EVENT_KINETIC_BOOM);
                    events.RescheduleEvent(EVENT_CONTINUE_FALLING, me->GetSplineDuration());
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (events.Empty())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BOMB_DESPAWN:
                            events.Reset();
                            me->SetVisible(false);
                            me->DespawnOrUnsummon(5000);
                            break;
                        case EVENT_CONTINUE_FALLING:
                            me->GetMotionMaster()->MoveSplinePoint(me->GetPositionX(), me->GetPositionY(), groundZ + 2.5f, true, true);
                            events.ScheduleEvent(EVENT_KINETIC_BOOM, me->GetSplineDuration());
                            break;
                        case EVENT_KINETIC_BOOM:
                            DoCastAOE(SPELL_KINETIC_BOMB_EXPLOSION, true);
                            me->RemoveAurasDueToSpell(SPELL_KINETIC_BOMB_VISUAL);
                            events.RescheduleEvent(EVENT_BOMB_DESPAWN, 1000);
                            break;
                    }
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_blood_council_dark_nucleus : public CreatureScript
{
    public:
        npc_blood_council_dark_nucleus() : CreatureScript("npc_blood_council_dark_nucleus") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            uint32 targetAuraCheck;

            void Reset() override
            {
                targetAuraCheck = 0;
                me->CastSpell(me, SPELL_SHADOW_RESONANCE_AURA, true);
            }

            void AttackStart(Unit* who) override
            {
                if (who != me->GetVictim())
                    DoCast(who, SPELL_SHADOW_RESONANCE_RESIST, true);

                ScriptedAI::AttackStart(who);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damageType, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!attacker || attacker == me || attacker == me->GetVictim() || (damageType != DIRECT_DAMAGE && damageType != SPELL_DIRECT_DAMAGE))
                    return;

                me->DeleteThreatList();
                me->AddThreat(attacker, 500000000.0f);
            }

            void JustDied(Unit* killer) override
            {
                me->DespawnOrUnsummon(500);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (targetAuraCheck <= diff)
                {
                    targetAuraCheck = 1000;

                    if (Unit* victim = me->GetVictim())
                        if (me->GetDistance(victim) < 15.0f && !victim->HasAura(SPELL_SHADOW_RESONANCE_RESIST, me->GetGUID()))
                            DoCast(victim, SPELL_SHADOW_RESONANCE_RESIST, true);
                }
                else
                    targetAuraCheck -= diff;
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class spell_blood_council_glittering_sparks : public SpellScriptLoader
{
    public:
        spell_blood_council_glittering_sparks() : SpellScriptLoader("spell_blood_council_glittering_sparks") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                GetCaster()->CastSpell(GetCaster(), uint32(GetEffectValue()), true);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_blood_council_summon_flame_ball : public SpellScriptLoader
{
    public:
        spell_blood_council_summon_flame_ball() : SpellScriptLoader("spell_blood_council_summon_flame_ball") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                GetCaster()->CastSpell(GetCaster(), uint32(GetEffectValue()), true);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_blood_council_flame_ball_visual : public SpellScriptLoader
{
    public:
        spell_blood_council_flame_ball_visual() : SpellScriptLoader("spell_blood_council_flame_ball_visual") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            bool Load() override
            {
                if (GetCaster()->GetEntry() == NPC_BALL_OF_FLAME || GetCaster()->GetEntry() == NPC_BALL_OF_INFERNO_FLAME)
                    return true;

                return false;
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Creature* target = GetTarget()->ToCreature();

                if (!target)
                    return;

                // SPELL_FLAME_SPHERE_SPAWN_EFFECT
                if (GetSpellInfo()->Id == SPELL_FLAME_SPHERE_SPAWN_EFFECT)
                {
                    target->CastSpell(target, SPELL_BALL_OF_FLAMES, true);
                    target->AI()->DoAction(ACTION_FLAME_BALL_CHASE);
                }
                else // SPELL_FLAME_SPHERE_DEATH_EFFECT
                    target->DespawnOrUnsummon();
            }

            void Register() override
            {
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_blood_council_ball_of_inferno_flame : public SpellScriptLoader
{
    public:
        spell_blood_council_ball_of_inferno_flame() : SpellScriptLoader("spell_blood_council_ball_of_inferno_flame") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModAuraStack()
            {
                if (Aura* aur = GetHitAura())
                    aur->SetStackAmount(uint8(GetSpellInfo()->StackAmount));
            }

            void Register() override
            {
                AfterHit += SpellHitFn(spell_script_impl::ModAuraStack);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

// 72080 - Kinetic Bomb (Valanar)
class spell_blood_council_kinetic_bomb : public SpellScriptLoader
{
    public:
        spell_blood_council_kinetic_bomb() : SpellScriptLoader("spell_blood_council_kinetic_bomb") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void SetDest(SpellDestination& dest)
            {
                Position const offset = { 0.0f, 0.0f, 20.0f, 0.0f };
                dest.RelocateOffset(offset);
            }

            void Register() override
            {
                OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_script_impl::SetDest, EFFECT_0, TARGET_DEST_CASTER);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_blood_council_kinetic_bomb_knockback : public SpellScriptLoader
{
    public:
        spell_blood_council_kinetic_bomb_knockback() : SpellScriptLoader("spell_blood_council_kinetic_bomb_knockback") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void KnockIntoAir()
            {
                if (Creature* target = GetHitCreature())
                    target->AI()->DoAction(ACTION_KINETIC_BOMB_JUMP);
            }

            void Register() override
            {
                BeforeHit += SpellHitFn(spell_script_impl::KnockIntoAir);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_blood_council_kinetic_bomb_absorb : public SpellScriptLoader
{
    public:
        spell_blood_council_kinetic_bomb_absorb() : SpellScriptLoader("spell_blood_council_kinetic_bomb_absorb") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnAbsorb(AuraEffect* aurEff, DamageInfo& dmgInfo, uint32& absorbAmount)
            {
                absorbAmount = CalculatePct(dmgInfo.GetDamage(), aurEff->GetAmount());
                RoundToInterval<uint32>(absorbAmount, 0, dmgInfo.GetDamage());
                dmgInfo.AbsorbDamage(absorbAmount);
            }

            void Register() override
            {
                OnEffectAbsorb += AuraEffectAbsorbFn(aura_script_impl::OnAbsorb, EFFECT_0);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_blood_council_shadow_prison : public SpellScriptLoader
{
    public:
        spell_blood_council_shadow_prison() : SpellScriptLoader("spell_blood_council_shadow_prison") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandleDummyTick(AuraEffect const* aurEff)
            {
                if (GetTarget()->isMoving())
                    GetTarget()->CastSpell(GetTarget(), SPELL_SHADOW_PRISON_DAMAGE, true, NULL, aurEff);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleDummyTick, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_blood_council_shadow_prison_damage : public SpellScriptLoader
{
    public:
        spell_blood_council_shadow_prison_damage() : SpellScriptLoader("spell_blood_council_shadow_prison_damage") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void AddExtraDamage()
            {
                if (Aura* aur = GetHitUnit()->GetAura(GetSpellInfo()->Id))
                    if (AuraEffect const* eff = aur->GetEffect(EFFECT_1))
                        SetHitDamage(GetHitDamage() + eff->GetAmount());
            }

            void Register() override
            {
                OnHit += SpellHitFn(spell_script_impl::AddExtraDamage);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_blood_council_invocation_of_blood : public SpellScriptLoader
{
    public:
        spell_blood_council_invocation_of_blood() : SpellScriptLoader("spell_blood_council_invocation_of_blood") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ExtraEffect()
            {
                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_CAST_INVOCATION);
            }

            void Register() override
            {
                AfterHit += SpellHitFn(spell_script_impl::ExtraEffect);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_blood_prince_council()
{
    new boss_blood_council_controller();
    new boss_blood_council_prince_keleseth();
    new boss_blood_council_prince_taldaram();
    new boss_blood_council_prince_valanar();
    new npc_blood_council_blood_queen_lana_thel();
    new npc_blood_council_ball_of_flame();
    new npc_blood_council_kinetic_bomb();
    new npc_blood_council_dark_nucleus();

    new spell_blood_council_glittering_sparks();
    new spell_blood_council_summon_flame_ball();
    new spell_blood_council_flame_ball_visual();
    new spell_blood_council_ball_of_inferno_flame();
    new spell_blood_council_kinetic_bomb();
    new spell_blood_council_kinetic_bomb_knockback();
    new spell_blood_council_kinetic_bomb_absorb();
    new spell_blood_council_shadow_prison();
    new spell_blood_council_shadow_prison_damage();
    new spell_blood_council_invocation_of_blood();
}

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
#include "Vehicle.h"
#include "GameObjectAI.h"
#include "ruby_sanctum.h"

enum Texts
{
    // Shared
    SAY_REGENERATE                      = 0, // Without pressure in both realms, %s begins to regenerate.

    // Halion
    SAY_INTRO                           = 1, // Meddlesome insects! You are too late. The Ruby Sanctum is lost!
    SAY_AGGRO                           = 2, // Your world teeters on the brink of annihilation. You will ALL bear witness to the coming of a new age of DESTRUCTION!
    SAY_METEOR_STRIKE                   = 3, // The heavens burn!
    SAY_PHASE_TWO                       = 4, // You will find only suffering within the realm of twilight! Enter if you dare!
    SAY_DEATH                           = 5, // Relish this victory, mortals, for it will be your last! This world will burn with the master's return!
    SAY_KILL                            = 6, // Another "hero" falls.
    SAY_BERSERK                         = 7, // Not good enough.
    EMOTE_CORPOREALITY_POT              = 8, // Your efforts force %s further out of the physical realm!
    EMOTE_CORPOREALITY_PIP              = 9, // Your companions' efforts force %s further into the physical realm!

    // Twilight Halion
    SAY_SPHERE_PULSE                    = 1, // Beware the shadow!
    SAY_PHASE_THREE                     = 2, // I am the light and the darkness! Cower, mortals, before the herald of Deathwing!
    EMOTE_CORPOREALITY_TIT              = 3, // Your companions' efforts force %s further into the twilight realm!
    EMOTE_CORPOREALITY_TOT              = 4, // Your efforts force %s further out of the twilight realm!

    EMOTE_WARN_LASER                    = 0, // The orbiting spheres pulse with dark energy!
};

enum Spells
{
    // Halion
    SPELL_FLAME_BREATH                  = 74525,
    SPELL_CLEAVE                        = 74524,
    SPELL_METEOR_STRIKE                 = 74637,
    SPELL_TAIL_LASH                     = 74531,

    SPELL_FIERY_COMBUSTION              = 74562,
    SPELL_MARK_OF_COMBUSTION            = 74567,
    SPELL_FIERY_COMBUSTION_EXPLOSION    = 74607,
    SPELL_FIERY_COMBUSTION_SUMMON       = 74610,

    // Combustion & Consumption
    SPELL_SCALE_AURA                    = 70507, // Aura created in spell_dbc.
    SPELL_COMBUSTION_DAMAGE_AURA        = 74629,
    SPELL_CONSUMPTION_DAMAGE_AURA       = 74803,

    // Twilight Halion
    SPELL_DARK_BREATH                   = 74806,

    SPELL_MARK_OF_CONSUMPTION           = 74795,
    SPELL_SOUL_CONSUMPTION              = 74792,
    SPELL_SOUL_CONSUMPTION_EXPLOSION    = 74799,
    SPELL_SOUL_CONSUMPTION_SUMMON       = 74800,

    // Halion Controller
    SPELL_COSMETIC_FIRE_PILLAR          = 76006,
    SPELL_FIERY_EXPLOSION               = 76010,
    SPELL_CLEAR_DEBUFFS                 = 75396,

    // Meteor Strike
	SPELL_SUMMON_METEOR_STRIKE1			= 74680,
	SPELL_SUMMON_METEOR_STRIKE2			= 74681,
	SPELL_SUMMON_METEOR_STRIKE3			= 74682,
	SPELL_SUMMON_METEOR_STRIKE4			= 74683,
	SPELL_SUMMON_METEOR_FLAME1			= 74687,
	SPELL_SUMMON_METEOR_FLAME2			= 74688,
	SPELL_SUMMON_METEOR_FLAME3			= 74689,
    SPELL_METEOR_STRIKE_COUNTDOWN       = 74641,
    SPELL_METEOR_STRIKE_AOE_DAMAGE      = 74648,
    SPELL_METEOR_STRIKE_FIRE_AURA_1     = 74713,
    SPELL_METEOR_STRIKE_FIRE_AURA_2     = 74718,
    SPELL_BIRTH_NO_VISUAL               = 40031,

    // Living Inferno
    SPELL_BLAZING_AURA                  = 75885,
    SPELL_SPAWN_LIVING_EMBERS           = 75880,
    SPELL_SUMMON_LIVING_EMBER           = 75881,

    // Shadow Orb
    SPELL_TWILIGHT_CUTTER               = 74768, // Unknown dummy effect (EFFECT_0)
    SPELL_TWILIGHT_CUTTER_TRIGGERED     = 74769,
    SPELL_TWILIGHT_PULSE_PERIODIC       = 78861,
    SPELL_TRACK_ROTATION                = 74758,

    // Misc
    SPELL_TWILIGHT_DIVISION             = 75063, // Phase spell from phase 2 to phase 3
    SPELL_LEAVE_TWILIGHT_REALM          = 74812,
    SPELL_TWILIGHT_PHASING              = 74808, // Phase spell from phase 1 to phase 2
    SPELL_SUMMON_TWILIGHT_PORTAL        = 74809, // Summons go 202794
    SPELL_SUMMON_EXIT_PORTALS           = 74805, // Custom spell created in spell_dbc.
    SPELL_TWILIGHT_MENDING              = 75509,
    SPELL_TWILIGHT_REALM                = 74807,
    SPELL_DUSK_SHROUD                   = 75476,
    SPELL_TWILIGHT_PRECISION            = 78243,
    SPELL_COPY_DAMAGE                   = 74810, // Aura not found in DBCs.
};

enum Events
{
    // Halion
    EVENT_ACTIVATE_FIREWALL             = 1,
    EVENT_CLEAVE                        = 2,
    EVENT_BREATH                        = 3,
    EVENT_METEOR_STRIKE                 = 4,
    EVENT_FIERY_COMBUSTION              = 5,
    EVENT_TAIL_LASH                     = 6,

    // Twilight Halion
    EVENT_SOUL_CONSUMPTION              = 8,

    // Halion Controller
    EVENT_START_INTRO                   = 10,
    EVENT_INTRO_PROGRESS_1              = 11,
    EVENT_INTRO_PROGRESS_2              = 12,
    EVENT_INTRO_PROGRESS_3              = 13,
    EVENT_CHECK_CORPOREALITY            = 14,
    EVENT_SHADOW_PULSARS_BEGIN          = 15,
    EVENT_SHADOW_PULSARS_SHOOT          = 16,
    EVENT_TRIGGER_BERSERK               = 17,
    EVENT_TWILIGHT_MENDING              = 18,
};

enum Actions
{
    // Meteor Strike
    ACTION_METEOR_STRIKE_BURN           = -1,
    ACTION_METEOR_STRIKE_AOE            = -2,
    ACTION_SPAWN_METEOR_FLAME           = -3,

    // Halion Controller
    ACTION_MONITOR_CORPOREALITY         = -4,

    // Orb Carrier
    ACTION_SHOOT                        = -5,

    // Living Inferno
    ACTION_SUMMON_LIVING_EMBERS         = -6,

    // Meteor Flame
    ACTION_SUMMON_FLAME                 = -7,
};

enum Phases
{
    PHASE_ALL                           = 0,
    PHASE_INTRO                         = 1,
    PHASE_ONE                           = 2,
    PHASE_TWO                           = 3,
    PHASE_THREE                         = 4,
};

enum Misc
{
    DATA_TWILIGHT_DAMAGE_TAKEN          = 1,
    DATA_MATERIAL_DAMAGE_TAKEN          = 2,
    DATA_STACKS_DISPELLED               = 3,
    DATA_FIGHT_PHASE                    = 4,
    DATA_EVADE_METHOD                   = 5,
};

enum OrbCarrierSeats
{
    SEAT_NORTH                          = 0,
    SEAT_SOUTH                          = 1,
    SEAT_EAST                           = 2,
    SEAT_WEST                           = 3,
};

enum CorporealityEvent
{
    CORPOREALITY_NONE                   = 0,
    CORPOREALITY_TWILIGHT_MENDING       = 1,
    CORPOREALITY_INCREASE               = 2,
    CORPOREALITY_DECREASE               = 3,
};

const Position HalionSpawnPos = { 3156.67f, 533.8108f, 72.98822f, 3.159046f };

uint8 const MAX_CORPOREALITY_STATE = 11;

struct CorporealityEntry
{
    uint32 twilightRealmSpell;
    uint32 materialRealmSpell;
};

CorporealityEntry const _corporealityReference[MAX_CORPOREALITY_STATE] =
{
    { 74836, 74831 },
    { 74835, 74830 },
    { 74834, 74829 },
    { 74833, 74828 },
    { 74832, 74827 },
    { 74826, 74826 },
    { 74827, 74832 },
    { 74828, 74833 },
    { 74829, 74834 },
    { 74830, 74835 },
    { 74831, 74836 },
};

struct generic_halionAI : public BossAI
{
    generic_halionAI(Creature* creature, uint32 bossId)
        : BossAI(creature, bossId)
        , m_canEvade(false)
    { }

    bool m_canEvade;

    void Reset() override
    {
        m_canEvade = false;
        _Reset();
    }

    void JustReachedHome() override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void EnterCombat(Unit* /*who*/) override
    {
        _EnterCombat();
        m_canEvade = false;
        events.ScheduleEvent(EVENT_CLEAVE, urand(8000, 10000));
        events.ScheduleEvent(EVENT_TAIL_LASH, 10000);
        events.ScheduleEvent(EVENT_BREATH, urand(10000, 15000));
    }

    void SetData(uint32 type, uint32 data) override
    {
        if (type == DATA_EVADE_METHOD)
            m_canEvade = (data == 1);
    }

    void SpellHit(Unit* /*who*/, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_TWILIGHT_MENDING)
            Talk(SAY_REGENERATE);
    }

    bool CheckInRoom() override
    {
        // Rough radius, it is not an exactly perfect circle
        if (me->GetDistance2d(HalionControllerSpawnPos.GetPositionX(), HalionControllerSpawnPos.GetPositionY()) > 48.5f)
        {
            if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HALION_CONTROLLER)))
                controller->AI()->EnterEvadeMode();

            return false;
        }

        return true;
    }

    Unit* SelectVictim()
    {
        auto const& tauntAuras = me->GetAuraEffectsByType(SPELL_AURA_MOD_TAUNT);

        if (!tauntAuras.empty())
        {
            // Auras are pushed_back, last caster will be on the end
            for (auto aura = tauntAuras.rbegin(); aura != tauntAuras.rend(); ++aura)
            {
                if (Unit* caster = (*aura)->GetCaster())
                {
                    if (me->CanSeeOrDetect(caster, true) && me->IsValidAttackTarget(caster) && caster->isInAccessiblePlaceFor(me))
                    {
                        if (me->GetReactState() == REACT_PASSIVE)
                            me->SetReactState(REACT_AGGRESSIVE);

                        AttackStart(caster);
                        return caster;
                    }
                }
            }
        }

        auto const& threatlist = me->getThreatManager().getThreatList();

        float threat = std::numeric_limits<float>::lowest();
        Unit* target = NULL;

        for (auto i = threatlist.begin(); i != threatlist.end(); ++i)
        {
            if (Unit* currTarget = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
            {
                if (((*i)->getThreat() > threat) && me->CanSeeOrDetect(currTarget, true) && me->IsValidAttackTarget(currTarget) && currTarget->isInAccessiblePlaceFor(me))
                {
                    threat = (*i)->getThreat();
                    target = currTarget;
                }
            }
        }

        bool targetFound = target;

        if (!targetFound)
        {
            auto const& offlineThreatlist = me->getThreatManager().getOfflineThreatList();

            for (auto i = offlineThreatlist.begin(); i != offlineThreatlist.end(); ++i)
            {
                if (Unit* offlineTarget = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                {
                    if (offlineTarget->IsInWorld() && offlineTarget->IsAlive() && offlineTarget->GetMap() == me->GetMap())
                    {
                        targetFound = true;
                        break;
                    }
                }
            }
        }

        if (target)
        {
            if (me->GetReactState() == REACT_PASSIVE)
                me->SetReactState(REACT_AGGRESSIVE);

            AttackStart(target);
            return target;
        }
        else if (m_canEvade && (threatlist.empty() || events.IsInPhase(PHASE_ONE) || !targetFound))
            EnterEvadeMode();
        else if (me->GetReactState() == REACT_AGGRESSIVE)
        {
            me->SetReactState(REACT_PASSIVE);
            AttackStop();
        }

        return NULL;
    }

    bool UpdateVictim()
    {
        if (!me->IsInCombat())
            return false;

        return SelectVictim();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CLEAVE:
                DoCastVictim(SPELL_CLEAVE);
                events.ScheduleEvent(EVENT_CLEAVE, urand(8000, 10000));
                break;
            case EVENT_TAIL_LASH:
                DoCastAOE(SPELL_TAIL_LASH);
                events.ScheduleEvent(EVENT_TAIL_LASH, 10000);
                break;
            case EVENT_BREATH:
                DoCast(me, me->GetEntry() == NPC_HALION ? SPELL_FLAME_BREATH : SPELL_DARK_BREATH);
                events.ScheduleEvent(EVENT_BREATH, urand(10000, 12000));
                break;
        }
    }
};

class boss_halion : public CreatureScript
{
    public:
        boss_halion() : CreatureScript("boss_halion") { }

    private:
        struct creature_script_impl : public generic_halionAI
        {
            creature_script_impl(Creature* creature) : generic_halionAI(creature, DATA_HALION) { }

            void InitializeAI() override
            {
                Reset();
                me->SetPhaseMask(0x3, true);
            }

            void Reset() override
            {
                generic_halionAI::Reset();
                me->SetReactState(REACT_DEFENSIVE);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            }

            void SetData(uint32 index, uint32 data) override
            {
                switch (index)
                {
                    case DATA_FIGHT_PHASE:
                        events.SetPhase(data);
                        events.ScheduleEvent(EVENT_METEOR_STRIKE, urand(20000, 25000));
                        events.ScheduleEvent(EVENT_FIERY_COMBUSTION, urand(15000, 18000));
                        break;
                    default:
                        generic_halionAI::SetData(index, data);
                }
            }

            void EnterCombat(Unit* who) override
            {
                Talk(SAY_AGGRO);

                events.Reset();
                events.SetPhase(PHASE_ONE);

                generic_halionAI::EnterCombat(who);

                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
                instance->SetBossState(DATA_HALION, IN_PROGRESS);

                events.ScheduleEvent(EVENT_ACTIVATE_FIREWALL, 5000);
                events.ScheduleEvent(EVENT_METEOR_STRIKE, urand(20000, 25000));
                events.ScheduleEvent(EVENT_FIERY_COMBUSTION, urand(15000, 18000));

                if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HALION_CONTROLLER)))
                    controller->AI()->SetData(DATA_FIGHT_PHASE, PHASE_ONE);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (events.IsInPhase(PHASE_ONE) && me->HealthBelowPctDamaged(75, damage) && !me->HasUnitState(UNIT_STATE_CASTING))
                {
                    Talk(SAY_PHASE_TWO);
                    events.Reset();
                    events.SetPhase(PHASE_TWO);
                    me->RemoveAllAurasOnEvade();
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();
                    DoCast(me, SPELL_TWILIGHT_PHASING);
                    return;
                }

                if (events.IsInPhase(PHASE_THREE))
                    if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HALION_CONTROLLER)))
                        controller->AI()->SetData(DATA_MATERIAL_DAMAGE_TAKEN, damage);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();

                Talk(SAY_DEATH);
                me->LowerPlayerDamageReq(me->GetMaxHealth());
                me->SetLootRecipient(instance->GetValidLootRecipient());
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

                if (Creature* twilightHalion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_TWILIGHT_HALION)))
                    if (twilightHalion->IsAlive())
                        twilightHalion->Kill(twilightHalion);

                if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HALION_CONTROLLER)))
                    if (controller->IsAlive())
                        controller->Kill(controller);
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
                        case EVENT_ACTIVATE_FIREWALL:
                            {
                                // Flame ring is activated 5 seconds after starting encounter, DOOR_TYPE_ROOM is only instant.
                                for (uint8 i = DATA_FLAME_RING; i <= DATA_TWILIGHT_FLAME_RING; ++i)
                                    if (GameObject* flameRing = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(i)))
                                        instance->HandleGameObject(instance->GetGuidData(DATA_FLAME_RING), false, flameRing);
                            }
                            break;
                        case EVENT_METEOR_STRIKE:
                            {
                                Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.f, true, -SPELL_TWILIGHT_REALM);

                                if (!target)
                                    target = me->GetVictim();

                                if (target)
                                {
                                    Talk(SAY_METEOR_STRIKE);
                                    me->CastSpell(target, SPELL_METEOR_STRIKE, true, NULL, NULL, me->GetGUID());
                                }

                                events.ScheduleEvent(EVENT_METEOR_STRIKE, 40000);
                            }
                            break;
                        case EVENT_FIERY_COMBUSTION:
                            {
                                Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.f, true, -SPELL_TWILIGHT_REALM);

                                if (!target)
                                    target = me->GetVictim();

                                if (target)
                                    DoCast(target, SPELL_FIERY_COMBUSTION);

                                events.ScheduleEvent(EVENT_FIERY_COMBUSTION, 25000);
                            }
                            break;
                        default:
                            generic_halionAI::ExecuteEvent(eventId);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetRubySanctumAI<creature_script_impl>(creature);
        }
};

class boss_halion_twilight : public CreatureScript
{
    public:
        boss_halion_twilight() : CreatureScript("boss_halion_twilight") { }

    private:
        struct creature_script_impl : public generic_halionAI
        {
            creature_script_impl(Creature* creature) : generic_halionAI(creature, DATA_TWILIGHT_HALION) { }

            void InitializeAI() override
            {
                Reset();

                if (Creature* halion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HALION)))
                {
                    me->SetPhaseMask(0x22, true);
                    DoCast(me, SPELL_DUSK_SHROUD);
                    me->CastSpell(halion, SPELL_COPY_DAMAGE, true);
                    halion->CastSpell(me, SPELL_COPY_DAMAGE, true);
                    me->SetHealth(halion->GetHealth());
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->SetInCombatWithZone();
                }
            }

            void SpellHit(Unit* who, SpellInfo const* spell) override
            {
                switch (spell->Id)
                {
                    case SPELL_TWILIGHT_DIVISION:
                        {
                            if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HALION_CONTROLLER)))
                                controller->AI()->DoAction(ACTION_MONITOR_CORPOREALITY);
                        }
                        break;
                    default:
                        generic_halionAI::SpellHit(who, spell);
                        break;
                }
            }

            void EnterCombat(Unit* who) override
            {
                events.Reset();
                events.SetPhase(PHASE_TWO);

                generic_halionAI::EnterCombat(who);

                events.ScheduleEvent(EVENT_SOUL_CONSUMPTION, 20000);

                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 2);

                if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HALION_CONTROLLER)))
                    controller->AI()->SetData(DATA_FIGHT_PHASE, PHASE_TWO);
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_KILL);

                // Victims should not be in the Twilight Realm
                me->CastSpell(victim, SPELL_LEAVE_TWILIGHT_REALM, true);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->HealthBelowPctDamaged(50, damage) && events.IsInPhase(PHASE_TWO))
                {
                    events.SetPhase(PHASE_THREE);
                    Talk(SAY_PHASE_THREE);
                    me->CastStop();
                    DoCast(me, SPELL_TWILIGHT_DIVISION);
                    me->RemoveAura(SPELL_COPY_DAMAGE);

                    if (Creature* halion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HALION)))
                        halion->RemoveAura(SPELL_COPY_DAMAGE);

                    return;
                }

                if (events.IsInPhase(PHASE_THREE))
                    if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HALION_CONTROLLER)))
                        controller->AI()->SetData(DATA_TWILIGHT_DAMAGE_TAKEN, damage);
            }

            void JustDied(Unit* killer) override
            {
                if (Creature* halion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HALION)))
                {
                    // Ensure looting
                    if (me->IsDamageEnoughForLootingAndReward())
                        halion->LowerPlayerDamageReq(halion->GetMaxHealth());

                    if (halion->IsAlive())
                        killer->Kill(halion);
                }

                if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HALION_CONTROLLER)))
                    if (controller->IsAlive())
                        controller->Kill(controller);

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
                        case EVENT_SOUL_CONSUMPTION:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.0f, true, SPELL_TWILIGHT_REALM))
                                    DoCast(target, SPELL_SOUL_CONSUMPTION);

                                events.ScheduleEvent(EVENT_SOUL_CONSUMPTION, 20000);
                            }
                            break;
                        default:
                            generic_halionAI::ExecuteEvent(eventId);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetRubySanctumAI<creature_script_impl>(creature);
        }
};

class npc_halion_controller : public CreatureScript
{
    public:
        npc_halion_controller() : CreatureScript("npc_halion_controller") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , summons(me)
            {
                me->SetPhaseMask(me->GetPhaseMask() | 0x20, true);
            }

            EventMap events;
            InstanceScript* instance;
            SummonList summons;

            uint32 twilightDamageTaken;
            uint32 materialDamageTaken;
            uint8 materialCorporealityValue;

            void Reset() override
            {
                events.Reset();
                summons.DespawnAll();
                materialCorporealityValue = 5;
                materialDamageTaken = 0;
                twilightDamageTaken = 0;

                DoCast(me, SPELL_CLEAR_DEBUFFS);
            }

            //// @todo Find out a better scaling, if any.
            // [0   , 0.98[: Corporeality goes down
            // [0.98, 0.99]: Do nothing
            // ]0.99, 1.01[: Twilight Mending
            // [1.01, 1.02]: Do nothing
            // ]1.02, +oo [: Corporeality goes up
            void UpdateCorporeality()
            {
                uint8 oldValue = materialCorporealityValue;

                if (twilightDamageTaken == 0 || materialDamageTaken == 0)
                {
                    events.ScheduleEvent(EVENT_TWILIGHT_MENDING, 100);
                    twilightDamageTaken = 0;
                    materialDamageTaken = 0;
                    return;
                }

                float damageRatio = float(materialDamageTaken) / float(twilightDamageTaken);

                CorporealityEvent action = CORPOREALITY_NONE;

                if (damageRatio < 0.98f)                             // [0   , 0.98[: Corporeality goes down
                    action = CORPOREALITY_DECREASE;
                else if (0.99f < damageRatio && damageRatio < 1.01f) // ]0.99, 1.01[: Twilight Mending
                    action = CORPOREALITY_TWILIGHT_MENDING;
                else if (1.02f < damageRatio)                        // ]1.02, +oo [: Corporeality goes up
                    action = CORPOREALITY_INCREASE;

                switch (action)
                {
                    case CORPOREALITY_NONE:
                        {
                            materialDamageTaken = 0;
                            twilightDamageTaken = 0;
                        }
                        return;
                    case CORPOREALITY_INCREASE:
                        {
                            if (materialCorporealityValue >= (MAX_CORPOREALITY_STATE - 1))
                                return;

                            ++materialCorporealityValue;
                        }
                        break;
                    case CORPOREALITY_DECREASE:
                        {
                            if (materialCorporealityValue <= 0)
                                return;

                            --materialCorporealityValue;
                        }
                        break;
                    case CORPOREALITY_TWILIGHT_MENDING:
                        {
                            events.ScheduleEvent(EVENT_TWILIGHT_MENDING, 100);
                            materialDamageTaken = 0;
                            twilightDamageTaken = 0;
                        }
                        return;
                }

                materialDamageTaken = 0;
                twilightDamageTaken = 0;

                instance->DoUpdateWorldState(WORLDSTATE_CORPOREALITY_MATERIAL, materialCorporealityValue * 10);
                instance->DoUpdateWorldState(WORLDSTATE_CORPOREALITY_TWILIGHT, 100 - materialCorporealityValue * 10);

                for (uint8 itr = DATA_HALION; itr <= DATA_TWILIGHT_HALION; itr++)
                {
                    if (Creature* halion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(itr)))
                    {
                        halion->CastSpell(halion, GetSpell(materialCorporealityValue, itr == DATA_TWILIGHT_HALION), true);

                        if (itr == DATA_TWILIGHT_HALION)
                            halion->AI()->Talk(oldValue < materialCorporealityValue ? EMOTE_CORPOREALITY_TOT : EMOTE_CORPOREALITY_TIT, halion);
                        else // if (itr == DATA_HALION)
                            halion->AI()->Talk(oldValue > materialCorporealityValue ? EMOTE_CORPOREALITY_POT : EMOTE_CORPOREALITY_PIP, halion);
                    }
                }
            }

            uint32 GetSpell(uint8 pctValue, bool isTwilight = false) const
            {
                CorporealityEntry entry = _corporealityReference[pctValue];
                return isTwilight ? entry.twilightRealmSpell : entry.materialRealmSpell;
            }

            void JustSummoned(Creature* summoned) override
            {
                summons.Summon(summoned);
            }

            void JustReachedHome() override
            {
                if (Creature* twilightHalion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_TWILIGHT_HALION)))
                    twilightHalion->DespawnOrUnsummon();

                if (Creature* halion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HALION)))
                {
                    halion->AI()->SetData(DATA_EVADE_METHOD, 1);
                    halion->AI()->EnterEvadeMode();
                }

                instance->SetBossState(DATA_HALION, FAIL);
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_INTRO_HALION:
                        events.Reset();
                        events.SetPhase(PHASE_INTRO);
                        events.ScheduleEvent(EVENT_START_INTRO, 2000);
                        break;
                    case ACTION_MONITOR_CORPOREALITY:
                        {
                            for (uint8 itr = DATA_HALION; itr <= DATA_TWILIGHT_HALION; itr++)
                            {
                                Creature* halion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(itr));

                                if (!halion)
                                    continue;

                                halion->CastSpell(halion, GetSpell(materialCorporealityValue, itr == DATA_TWILIGHT_HALION), false);
                                halion->AI()->SetData(DATA_FIGHT_PHASE, PHASE_THREE);

                                if (itr == DATA_TWILIGHT_HALION)
                                    continue;

                                halion->RemoveAurasDueToSpell(SPELL_TWILIGHT_PHASING);
                                halion->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                                halion->SetReactState(REACT_AGGRESSIVE);
                            }

                            // Summon Twilight portals
                            DoCast(me, SPELL_SUMMON_EXIT_PORTALS);

                            instance->DoUpdateWorldState(WORLDSTATE_CORPOREALITY_TOGGLE, 1);
                            // Hardcoding doesn't really matter here.
                            instance->DoUpdateWorldState(WORLDSTATE_CORPOREALITY_MATERIAL, 50);
                            instance->DoUpdateWorldState(WORLDSTATE_CORPOREALITY_TWILIGHT, 50);

                            events.ScheduleEvent(EVENT_CHECK_CORPOREALITY, 7500);
                        }
                        break;
                }
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case DATA_MATERIAL_DAMAGE_TAKEN:
                        materialDamageTaken += data;
                        break;
                    case DATA_TWILIGHT_DAMAGE_TAKEN:
                        twilightDamageTaken += data;
                        break;
                    case DATA_FIGHT_PHASE:
                        {
                            events.SetPhase(data);

                            switch (data)
                            {
                                case PHASE_ONE:
                                    me->SetInCombatWithZone();
                                    break;
                                case PHASE_TWO:
                                    events.ScheduleEvent(EVENT_SHADOW_PULSARS_BEGIN, 16000);
                                    break;
                            }
                        }
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                twilightDamageTaken = 0;
                materialDamageTaken = 0;

                events.ScheduleEvent(EVENT_TRIGGER_BERSERK, 8 * MINUTE * IN_MILLISECONDS);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
                summons.DespawnAll();

                DoCast(me, SPELL_CLEAR_DEBUFFS);
            }

            void UpdateAI(uint32 diff) override
            {
                // The IsInCombat() check is needed because that check should be false when Halion is
                // not engaged, while it would return true without as UpdateVictim() checks for
                // combat state.
                if (!events.IsInPhase(PHASE_INTRO) && me->IsInCombat() && !UpdateVictim())
                {
                    EnterEvadeMode();
                    return;
                }

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_START_INTRO:
                            DoCast(me, SPELL_COSMETIC_FIRE_PILLAR, true);
                            events.ScheduleEvent(EVENT_INTRO_PROGRESS_1, 4000);
                            break;
                        case EVENT_INTRO_PROGRESS_1:
                            {
                                for (uint8 i = DATA_BURNING_TREE_3; i <= DATA_BURNING_TREE_4; ++i)
                                    if (GameObject* tree = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(i)))
                                        instance->HandleGameObject(instance->GetGuidData(i), true, tree);

                                events.ScheduleEvent(EVENT_INTRO_PROGRESS_2, 4000);
                            }
                            break;
                        case EVENT_INTRO_PROGRESS_2:
                            {
                                for (uint8 i = DATA_BURNING_TREE_1; i <= DATA_BURNING_TREE_2; ++i)
                                    if (GameObject* tree = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(i)))
                                        instance->HandleGameObject(instance->GetGuidData(i), true, tree);

                                events.ScheduleEvent(EVENT_INTRO_PROGRESS_3, 4000);
                            }
                            break;
                        case EVENT_INTRO_PROGRESS_3:
                            {
                                DoCast(me, SPELL_FIERY_EXPLOSION);

                                if (TempSummon* halion = me->GetMap()->SummonCreature(NPC_HALION, HalionSpawnPos, NULL, 120000))
                                {
                                    halion->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                                    halion->AI()->Talk(SAY_INTRO);
                                }
                            }
                            break;
                        case EVENT_SHADOW_PULSARS_BEGIN:
                            {
                                if (Creature* twilightHalion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_TWILIGHT_HALION)))
                                    twilightHalion->AI()->Talk(SAY_SPHERE_PULSE);

                                events.ScheduleEvent(EVENT_SHADOW_PULSARS_SHOOT, 1000);
                            }
                            break;
                        case EVENT_SHADOW_PULSARS_SHOOT:
                            {
                                if (Creature* orbCarrier = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ORB_CARRIER)))
                                    orbCarrier->AI()->DoAction(ACTION_SHOOT);

                                events.ScheduleEvent(EVENT_SHADOW_PULSARS_BEGIN, 29000);
                            }
                            break;
                        case EVENT_TWILIGHT_MENDING:
                            {
                                if (ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HALION))) // Just check if physical Halion is spawned
                                    if (Creature* twilightHalion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_TWILIGHT_HALION)))
                                        twilightHalion->CastSpell((Unit*)NULL, SPELL_TWILIGHT_MENDING, true);
                            }
                            break;
                        case EVENT_TRIGGER_BERSERK:
                            {
                                for (uint8 i = DATA_HALION; i <= DATA_TWILIGHT_HALION; i++)
                                    if (Creature* halion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(i)))
                                        halion->CastSpell(halion, SPELL_BERSERK, true);
                            }
                            break;
                        case EVENT_CHECK_CORPOREALITY:
                            UpdateCorporeality();
                            events.ScheduleEvent(EVENT_CHECK_CORPOREALITY, 5000);
                            break;
                    }
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetRubySanctumAI<creature_script_impl>(creature);
        }
};

class npc_halion_orb_carrier : public CreatureScript
{
    public:
        npc_halion_orb_carrier() : CreatureScript("npc_halion_orb_carrier") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            {
                ASSERT(creature->GetVehicleKit());
            }

            InstanceScript* instance;

            void TriggerCutter(Unit* caster, Unit* target)
            {
                caster->CastSpell(caster, SPELL_TWILIGHT_PULSE_PERIODIC, true);
                target->CastSpell(target, SPELL_TWILIGHT_PULSE_PERIODIC, true);
                caster->CastSpell(target, SPELL_TWILIGHT_CUTTER, false);
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_SHOOT)
                {
                    Vehicle* vehicle = me->GetVehicleKit();
                    Unit* southOrb = vehicle->GetPassenger(SEAT_SOUTH);
                    Unit* northOrb = vehicle->GetPassenger(SEAT_NORTH);

                    if (southOrb && northOrb)
                    {
                        if (northOrb->GetTypeId() == TYPEID_UNIT)
                            northOrb->ToCreature()->AI()->Talk(EMOTE_WARN_LASER);

                        TriggerCutter(northOrb, southOrb);
                    }

                    if (!IsHeroic())
                        return;

                    Unit* eastOrb = vehicle->GetPassenger(SEAT_EAST);
                    Unit* westOrb = vehicle->GetPassenger(SEAT_WEST);

                    if (eastOrb && westOrb)
                        TriggerCutter(eastOrb, westOrb);
                }
            }

            void UpdateAI(uint32 /*diff*/) override
            {
                /// According to sniffs this spell is cast every 1 or 2 seconds.
                /// However, refreshing it looks bad, so just cast the spell if
                /// we are not channeling it.
                if (!me->HasUnitState(UNIT_STATE_CASTING))
                    me->CastSpell((Unit*)NULL, SPELL_TRACK_ROTATION, false);

                /// Workaround: This is here because even though the above spell has SPELL_ATTR1_CHANNEL_TRACK_TARGET,
                /// we are having two creatures involded here. This attribute is handled clientside, meaning the client
                /// sends orientation update itself. Here, no packet is sent, and the creature does not rotate. By
                /// forcing the carrier to always be facing the rotation focus, we ensure everything works as it should.
                if (Creature* rotationFocus = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ORB_ROTATION_FOCUS)))
                    me->SetFacingToObject(rotationFocus); // setInFront
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetRubySanctumAI<creature_script_impl>(creature);
        }
};

class npc_halion_meteor_strike_initial : public CreatureScript
{
    public:
        npc_halion_meteor_strike_initial() : CreatureScript("npc_halion_meteor_strike_initial") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            InstanceScript* instance;

            void IsSummonedBy(Unit* summoner) override
            {
                // Let Controller count as summoner
                if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HALION_CONTROLLER)))
                    controller->AI()->JustSummoned(me);

                DoCast(me, SPELL_BIRTH_NO_VISUAL); // Unknown purpose
                me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_METEOR_STRIKE_COUNTDOWN, me->GetGUID()), me->m_Events.CalculateTime(1500));
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_METEOR_STRIKE_AOE)
                {
                    DoCast(SPELL_METEOR_STRIKE_AOE_DAMAGE);
                    DoCast(SPELL_METEOR_STRIKE_FIRE_AURA_1);

                    for (uint32 spellId = SPELL_SUMMON_METEOR_STRIKE1; spellId <= SPELL_SUMMON_METEOR_STRIKE4; ++spellId)
                        DoCast(spellId);
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetRubySanctumAI<creature_script_impl>(creature);
        }
};

class npc_halion_meteor_strike : public CreatureScript
{
    public:
        npc_halion_meteor_strike() : CreatureScript("npc_halion_meteor_strike") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , spawnCount(0)
            { }

            InstanceScript* instance;
            EventMap events;
            uint8 spawnCount;

            void IsSummonedBy(Unit* summoner) override
            {
                // Let Halion Controller count as summoner.
                if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HALION_CONTROLLER)))
                    controller->AI()->JustSummoned(me);

                DoCast(SPELL_METEOR_STRIKE_FIRE_AURA_2);

                uint32 summonSpellId = RAND(SPELL_SUMMON_METEOR_FLAME1, SPELL_SUMMON_METEOR_FLAME2, SPELL_SUMMON_METEOR_FLAME2, SPELL_SUMMON_METEOR_FLAME2, SPELL_SUMMON_METEOR_FLAME3);
                me->m_Events.AddEvent(new DelayEventCastSpell(me, summonSpellId), me->m_Events.CalculateTime(800));
            }

            void JustSummoned(Creature* summoned) override
            {
                if (summoned->GetEntry() == NPC_METEOR_STRIKE_FLAME)
                {
                    summoned->CastSpell(summoned, SPELL_METEOR_STRIKE_FIRE_AURA_2, false);

                    if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HALION_CONTROLLER)))
                        controller->AI()->JustSummoned(summoned);

                    ++spawnCount;

                    if (spawnCount < 15)
                    {
                        uint32 summonSpellId = RAND(SPELL_SUMMON_METEOR_FLAME1, SPELL_SUMMON_METEOR_FLAME2, SPELL_SUMMON_METEOR_FLAME2, SPELL_SUMMON_METEOR_FLAME2, SPELL_SUMMON_METEOR_FLAME3);
                        summoned->m_Events.AddEvent(new DelayEventCastSpell(summoned, summonSpellId, ObjectGuid::Empty, me->GetGUID()), summoned->m_Events.CalculateTime(800));
                    }
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetRubySanctumAI<creature_script_impl>(creature);
        }
};

class npc_halion_living_inferno : public CreatureScript
{
    public:
        npc_halion_living_inferno() : CreatureScript("npc_halion_living_inferno") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                me->SetInCombatWithZone();
                me->CastSpell(me, SPELL_BLAZING_AURA, true);

                // SMSG_SPELL_GO for the living ember stuff isn't even sent to the client - Blizzard on drugs.
                if (me->GetMap()->GetDifficulty() == RAID_DIFFICULTY_25MAN_HEROIC)
                    me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_SPAWN_LIVING_EMBERS), me->m_Events.CalculateTime(3000));

                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HALION_CONTROLLER)))
                        controller->AI()->JustSummoned(me);
            }

            void JustDied(Unit* /*killer*/) override
            {
                me->DespawnOrUnsummon(1);
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetRubySanctumAI<creature_script_impl>(creature);
        }
};

class npc_halion_living_ember : public CreatureScript
{
    public:
        npc_halion_living_ember() : CreatureScript("npc_halion_living_ember") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            uint32 enrageTimer;
            bool hasEnraged;

            void Reset() override
            {
                enrageTimer = 0;
                hasEnraged = false;
            }

            void EnterCombat(Unit* /*who*/) override
            {
                enrageTimer = 120000;
                hasEnraged = false;
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HALION_CONTROLLER)))
                        controller->AI()->JustSummoned(me);
            }

            void JustDied(Unit* /*killer*/) override
            {
                me->DespawnOrUnsummon(1);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim() || me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (!hasEnraged && enrageTimer <= diff)
                {
                    hasEnraged = true;
                    DoCast(me, SPELL_BERSERK);
                }
                else enrageTimer -= diff;

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetRubySanctumAI<creature_script_impl>(creature);
        }
};

class npc_halion_combustion_consumption : public CreatureScript
{
    public:
        npc_halion_combustion_consumption() : CreatureScript("npc_halion_combustion_consumption") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            {
                SetCombatMovement(false);

                switch (creature->GetEntry())
                {
                    case NPC_COMBUSTION:
                        explosionSpell = SPELL_FIERY_COMBUSTION_EXPLOSION;
                        damageSpell = SPELL_COMBUSTION_DAMAGE_AURA;
                        creature->SetPhaseMask(IsHeroic() ? 0x21 : 0x01, true);
                        break;
                    case NPC_CONSUMPTION:
                        explosionSpell = SPELL_SOUL_CONSUMPTION_EXPLOSION;
                        damageSpell = SPELL_CONSUMPTION_DAMAGE_AURA;
                        creature->SetPhaseMask(IsHeroic() ? 0x21 : 0x20, true);
                        break;
                    default: // Should never happen
                        explosionSpell = 0;
                        damageSpell = 0;
                        break;
                }
            }

            InstanceScript* instance;
            uint32 explosionSpell;
            uint32 damageSpell;
            ObjectGuid summonerGuid;

            void IsSummonedBy(Unit* summoner) override
            {
                // Let Halion Controller count as summoner
                if (Creature* controller = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HALION_CONTROLLER)))
                    controller->AI()->JustSummoned(me);

                summonerGuid = summoner->GetGUID();
            }

            void SetData(uint32 type, uint32 stackAmount) override
            {
                if (type == DATA_STACKS_DISPELLED && me->IsSummon() && damageSpell && explosionSpell)
                {
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    {
                        me->CastCustomSpell(SPELL_SCALE_AURA, SPELLVALUE_AURA_STACK, stackAmount, me);
                        DoCast(me, damageSpell);

                        int32 damage = 1200 + (stackAmount * 1290); // Needs more research.
                        summoner->CastCustomSpell(explosionSpell, SPELLVALUE_BASE_POINT0, damage, summoner);
                    }
                }
            }

            void UpdateAI(uint32 /*diff*/) override { }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetRubySanctumAI<creature_script_impl>(creature);
        }
};

class go_twilight_portal : public GameObjectScript
{
    public:
        go_twilight_portal() : GameObjectScript("go_twilight_portal") { }

    private:
        struct go_script_impl : public GameObjectAI
        {
            go_script_impl(GameObject* gameobject)
                : GameObjectAI(gameobject)
                , instance(gameobject->GetInstanceScript())
                , deleted(false)
            {
                switch (gameobject->GetEntry())
                {
                    case GO_HALION_PORTAL_EXIT:
                        gameobject->SetPhaseMask(0x20, true);
                        spellId = gameobject->GetGOInfo()->goober.spellId;
                        break;
                    case GO_HALION_PORTAL_1:
                    case GO_HALION_PORTAL_2: // Not used, not seen in sniffs. Just in case.
                        gameobject->SetPhaseMask(0x1, true);
                        /// Because WDB template has non-existent spell ID, not seen in sniffs either, meh
                        spellId = SPELL_TWILIGHT_REALM;
                        break;
                    default:
                        spellId = 0;
                        break;
                }
            }

            InstanceScript* instance;
            uint32 spellId;
            bool deleted;

            bool GossipHello(Player* player) override
            {
                if (spellId != 0)
                    player->CastSpell(player, spellId, true);

                return true;
            }

            void UpdateAI(uint32 /*diff*/) override
            {
                if (instance->GetBossState(DATA_HALION) == IN_PROGRESS)
                    return;

                if (!deleted)
                {
                    deleted = true;
                    go->Delete();
                }
            }
        };

        GameObjectAI* GetAI(GameObject* gameobject) const override
        {
            return GetRubySanctumAI<go_script_impl>(gameobject);
        }
};

class spell_halion_meteor_strike_marker : public SpellScriptLoader
{
    public:
        spell_halion_meteor_strike_marker() : SpellScriptLoader("spell_halion_meteor_strike_marker") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
                    if (Creature* creCaster = GetCaster()->ToCreature())
                        creCaster->AI()->DoAction(ACTION_METEOR_STRIKE_AOE);
            }

            void Register() override
            {
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_halion_spawn_living_embers : public SpellScriptLoader
{
    public:
        spell_halion_spawn_living_embers() : SpellScriptLoader("spell_halion_spawn_living_embers") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void SelectMeteorFlames(WorldObjectList& targets)
            {
                if (targets.size() > 10)
                    Trinity::Containers::RandomResizeList(targets, 10);
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->CastSpell((Unit*)NULL, SPELL_SUMMON_LIVING_EMBER, true);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::SelectMeteorFlames, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_halion_combustion_consumption : public SpellScriptLoader
{
    public:
        spell_halion_combustion_consumption(char const* scriptName, uint32 spell)
            : SpellScriptLoader(scriptName)
            , m_spellID(spell)
        { }

    private:
        uint32 m_spellID;

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

        public:
            aura_script_impl(uint32 spellID)
                : AuraScript()
                , m_markSpell(spellID)
            { }

        private:
            uint32 m_markSpell;

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_DEATH)
                    return;

                if (GetTarget()->HasAura(m_markSpell))
                    GetTarget()->RemoveAurasDueToSpell(m_markSpell, ObjectGuid::Empty, 0, AURA_REMOVE_BY_EXPIRE);
            }

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                GetTarget()->CastSpell(GetTarget(), m_markSpell, true);
            }

            void AddMarkStack(AuraEffect const* /*aurEff*/)
            {
                GetTarget()->CastSpell(GetTarget(), m_markSpell, true);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::AddMarkStack, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl(m_spellID);
        }
};

class spell_halion_marks : public SpellScriptLoader
{
    public:
        spell_halion_marks(char const* scriptName, uint32 summonSpell, uint32 removeSpell)
            : SpellScriptLoader(scriptName)
            , m_summonSpell(summonSpell)
            , m_removeSpell(removeSpell)
        { }

    private:
        uint32 m_summonSpell;
        uint32 m_removeSpell;

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

        public:
            aura_script_impl(uint32 summonSpell, uint32 removeSpell)
                : AuraScript()
                , m_summonSpellId(summonSpell)
                , m_removeSpellId(removeSpell)
            { }

        private:
            uint32 m_summonSpellId;
            uint32 m_removeSpellId;

            /// We were purged. Force removed stacks to zero and trigger the appropriated remove handler.
            void BeforeDispel(DispelInfo* dispelData)
            {
                // Prevent any stack from being removed at this point.
                dispelData->SetRemovedCharges(0);

                if (Unit* dispelledUnit = GetUnitOwner())
                    if (dispelledUnit->HasAura(m_removeSpellId))
                        dispelledUnit->RemoveAurasDueToSpell(m_removeSpellId, ObjectGuid::Empty, 0, AURA_REMOVE_BY_EXPIRE);
            }

            void OnRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
                    return;

                // Stacks marker
                if (InstanceScript* instance = GetTarget()->GetInstanceScript())
                    GetTarget()->CastCustomSpell(m_summonSpellId, SPELLVALUE_BASE_POINT1, aurEff->GetBase()->GetStackAmount(), GetTarget(), TRIGGERED_FULL_MASK, NULL, NULL, instance->GetGuidData(DATA_HALION));
            }

            void Register() override
            {
                OnDispel += AuraDispelFn(aura_script_impl::BeforeDispel);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl(m_summonSpell, m_removeSpell);
        }
};

class spell_halion_damage_aoe_summon : public SpellScriptLoader
{
    public:
        spell_halion_damage_aoe_summon() : SpellScriptLoader("spell_halion_damage_aoe_summon") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleSummon(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                uint32 entry = uint32(GetSpellInfo()->Effects[effIndex].MiscValue);
                SummonPropertiesEntry const* properties = sSummonPropertiesStore.LookupEntry(uint32(GetSpellInfo()->Effects[effIndex].MiscValueB));
                uint32 duration = uint32(GetSpellInfo()->GetDuration());

                Position pos = caster->GetPosition();

                if (Creature* summon = caster->GetMap()->SummonCreature(entry, pos, properties, duration, caster, GetSpellInfo()->Id))
                    if (summon->IsAIEnabled())
                        summon->AI()->SetData(DATA_STACKS_DISPELLED, GetSpellValue()->EffectBasePoints[EFFECT_1]);
            }

            void Register() override
            {
                OnEffectHit += SpellEffectFn(spell_script_impl::HandleSummon, EFFECT_0, SPELL_EFFECT_SUMMON);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_halion_twilight_realm_handlers : public SpellScriptLoader
{
    public:
        spell_halion_twilight_realm_handlers(const char* scriptName, uint32 beforeHitSpell, bool isApplyHandler)
            : SpellScriptLoader(scriptName)
            , m_beforeHitSpell(beforeHitSpell)
            , m_isApplyHandler(isApplyHandler)
        { }

    private:
        uint32 m_beforeHitSpell;
        bool m_isApplyHandler;

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

        public:
            aura_script_impl(uint32 beforeHitSpell, bool isApplyHandler)
                : AuraScript()
                , m_isApply(isApplyHandler)
                , m_beforeHitSpellId(beforeHitSpell)
            { }

        private:
            bool m_isApply;
            uint32 m_beforeHitSpellId;

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*handle*/)
            {
                GetTarget()->RemoveAurasDueToSpell(SPELL_TWILIGHT_REALM);
                if (InstanceScript* instance = GetTarget()->GetInstanceScript())
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_UNK7);
            }

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*handle*/)
            {
                if (Unit* target = GetTarget())
                {
                    target->RemoveAurasDueToSpell(m_beforeHitSpellId, ObjectGuid::Empty, 0, AURA_REMOVE_BY_ENEMY_SPELL);

                    if (InstanceScript* instance = target->GetInstanceScript())
                        instance->SendEncounterUnit(ENCOUNTER_FRAME_UNK7);
                }
            }

            void Register() override
            {
                if (!m_isApply)
                {
                    AfterEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                    AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                }
                else
                    AfterEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_PHASE, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl(m_beforeHitSpell, m_isApplyHandler);
        }
};

class spell_halion_clear_debuffs : public SpellScriptLoader
{
    public:
        spell_halion_clear_debuffs() : SpellScriptLoader("spell_halion_clear_debuffs") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                if (GetHitUnit()->HasAura(GetSpellInfo()->Effects[effIndex].CalcValue()))
                    GetHitUnit()->RemoveAurasDueToSpell(GetSpellInfo()->Effects[effIndex].CalcValue());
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

class spell_halion_twilight_cutter : public SpellScriptLoader
{
    public:
        spell_halion_twilight_cutter() : SpellScriptLoader("spell_halion_twilight_cutter") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            class TwilightCutterSelector
            {
                public:
                    TwilightCutterSelector(Unit* caster, Unit* target) : _caster(caster), _channelTarget(target) { }

                    bool operator()(WorldObject* unit)
                    {
                        return !unit->IsInBetween(_caster, _channelTarget, 4.0f);
                    }

                private:
                    Unit* _caster;
                    Unit* _channelTarget;
            };

            void RemoveNotBetween(WorldObjectList& unitList)
            {
                if (unitList.empty())
                    return;

                Unit* caster = GetCaster();

                if (Unit* channelTarget = ObjectAccessor::GetUnit(*caster, caster->GetChannelObjectGuid()))
                {
                    unitList.remove_if(TwilightCutterSelector(caster, channelTarget));
                    return;
                }

                // In case cutter caster werent found for some reason
                unitList.clear();
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::RemoveNotBetween, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_halion_twilight_phasing : public SpellScriptLoader
{
    public:
        spell_halion_twilight_phasing() : SpellScriptLoader("spell_halion_twilight_phasing") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void Phase()
            {
                Unit* caster = GetCaster();
                caster->CastSpell(caster->GetPositionX(), caster->GetPositionY(), caster->GetPositionZ(), SPELL_SUMMON_TWILIGHT_PORTAL, true);
                caster->GetMap()->SummonCreature(NPC_TWILIGHT_HALION, HalionSpawnPos);
            }

            void Register() override
            {
                OnHit += SpellHitFn(spell_script_impl::Phase);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

// 74805 - Summon Exit Portals
class spell_halion_summon_exit_portals : public SpellScriptLoader
{
    public:
        spell_halion_summon_exit_portals() : SpellScriptLoader("spell_halion_summon_exit_portals") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void SetDest0(SpellDestination& dest)
            {
                const Position offset = { 0.0f, 20.0f, 0.0f, 0.0f };
                dest.RelocateOffset(offset);
            }

            void SetDest1(SpellDestination& dest)
            {
                const Position offset = { 0.0f, -20.0f, 0.0f, 0.0f };
                dest.RelocateOffset(offset);
            }

            void Register() override
            {
                OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_script_impl::SetDest0, EFFECT_0, TARGET_DEST_CASTER);
                OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_script_impl::SetDest1, EFFECT_1, TARGET_DEST_CASTER);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_halion()
{
    new boss_halion();
    new boss_halion_twilight();
    new npc_halion_controller();
    new npc_halion_meteor_strike_initial();
    new npc_halion_meteor_strike();
    new npc_halion_living_inferno();
    new npc_halion_living_ember();
    new npc_halion_combustion_consumption();
    new npc_halion_orb_carrier();

    new go_twilight_portal();

    new spell_halion_meteor_strike_marker();
    new spell_halion_spawn_living_embers();
    new spell_halion_combustion_consumption("spell_halion_soul_consumption", SPELL_MARK_OF_CONSUMPTION);
    new spell_halion_combustion_consumption("spell_halion_fiery_combustion", SPELL_MARK_OF_COMBUSTION);
    new spell_halion_marks("spell_halion_mark_of_combustion", SPELL_FIERY_COMBUSTION_SUMMON, SPELL_FIERY_COMBUSTION);
    new spell_halion_marks("spell_halion_mark_of_consumption", SPELL_SOUL_CONSUMPTION_SUMMON, SPELL_SOUL_CONSUMPTION);
    new spell_halion_damage_aoe_summon();
    new spell_halion_twilight_realm_handlers("spell_halion_leave_twilight_realm", SPELL_SOUL_CONSUMPTION, false);
    new spell_halion_twilight_realm_handlers("spell_halion_enter_twilight_realm", SPELL_FIERY_COMBUSTION, true);
    new spell_halion_summon_exit_portals();
    new spell_halion_twilight_phasing();
    new spell_halion_twilight_cutter();
    new spell_halion_clear_debuffs();
}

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
    SAY_AGGRO                           = 0, // You are fools to have come to this place! The icy winds of Northrend will consume your souls!
    SAY_UNCHAINED_MAGIC                 = 1, // Suffer, mortals, as your pathetic magic betrays you!
    EMOTE_WARN_BLISTERING_COLD          = 2, // %s prepares to unleash a wave of blistering cold!
    SAY_BLISTERING_COLD                 = 3, // Can you feel the cold hand of death upon your heart?
    SAY_RESPITE_FOR_A_TORMENTED_SOUL    = 4, // Aaah! It burns! What sorcery is this?!
    SAY_AIR_PHASE                       = 5, // Your incursion ends here! None shall survive!
    SAY_PHASE_2                         = 6, // Now feel my master's limitless power and despair!
    EMOTE_WARN_FROZEN_ORB               = 7, // %s fires a frozen orb towards $N!
    SAY_KILL                            = 8, // Perish!
                                             // A flaw of mortality...
    SAY_BERSERK                         = 9, // Enough! I tire of these games!
    SAY_DEATH                           = 10, // Free...at last...
    EMOTE_BERSERK_RAID                  = 11,
};

enum Spells
{
    // Sindragosa
    SPELL_SINDRAGOSA_S_FURY             = 70608,
    SPELL_TANK_MARKER                   = 71039,
    SPELL_FROST_AURA                    = 70084,
    SPELL_PERMAEATING_CHILL             = 70109,
    SPELL_CLEAVE                        = 19983,
    SPELL_TAIL_SMASH                    = 71077,
    SPELL_FROST_BREATH_P1               = 69649,
    SPELL_FROST_BREATH_P2               = 73061,
    SPELL_UNCHAINED_MAGIC               = 69762,
    SPELL_BACKLASH                      = 69770,
    SPELL_ICY_GRIP                      = 70117,
    SPELL_ICY_GRIP_JUMP                 = 70122,
    SPELL_BLISTERING_COLD               = 70123,
    SPELL_FROST_BEACON                  = 70126,
    SPELL_ICE_TOMB_TARGET               = 69712,
    SPELL_ICE_TOMB_DUMMY                = 69675,
    SPELL_ICE_TOMB_UNTARGETABLE         = 69700,
    SPELL_ICE_TOMB_DAMAGE               = 70157,
    SPELL_ASPHYXIATION                  = 71665,
    SPELL_FROST_BOMB_TRIGGER            = 69846,
    SPELL_FROST_BOMB_VISUAL             = 70022,
    SPELL_BIRTH_NO_VISUAL               = 40031,
    SPELL_FROST_BOMB                    = 69845,
    SPELL_MYSTIC_BUFFET                 = 70128,

    // Spinestalker
    SPELL_BELLOWING_ROAR                = 36922,
    SPELL_CLEAVE_SPINESTALKER           = 40505,
    SPELL_TAIL_SWEEP                    = 71370,

    // Rimefang
    SPELL_FROST_BREATH                  = 71386,
    SPELL_FROST_AURA_RIMEFANG           = 71387,
    SPELL_ICY_BLAST                     = 71376,
    SPELL_ICY_BLAST_AREA                = 71380,

    // Frostwarden Handler
    SPELL_FOCUS_FIRE                    = 71350,
    SPELL_ORDER_WHELP                   = 71357,
    SPELL_CONCUSSIVE_SHOCK              = 71337,

    // Frost Infusion
    SPELL_FROST_INFUSION_CREDIT         = 72289,
    SPELL_FROST_IMBUED_BLADE            = 72290,
    SPELL_FROST_INFUSION                = 72292,
};

enum Events
{
    // Sindragosa
    EVENT_BERSERK                       = 1,
    EVENT_CLEAVE                        = 2,
    EVENT_TAIL_SMASH                    = 3,
    EVENT_FROST_BREATH                  = 4,
    EVENT_UNCHAINED_MAGIC               = 5,
    EVENT_ICY_GRIP                      = 6,
    EVENT_BLISTERING_COLD               = 7,
    EVENT_BLISTERING_COLD_YELL          = 8,
    EVENT_AIR_PHASE                     = 9,
    EVENT_ICE_TOMB                      = 10,
    EVENT_FROST_BOMB                    = 11,
    EVENT_LAND                          = 12,
    EVENT_THIRD_PHASE_CHECK             = 22,
    EVENT_AIR_MOVEMENT_FAR              = 23,

    // Spinestalker
    EVENT_BELLOWING_ROAR                = 13,
    EVENT_CLEAVE_SPINESTALKER           = 14,
    EVENT_TAIL_SWEEP                    = 15,

    // Rimefang
    EVENT_FROST_BREATH_RIMEFANG         = 16,
    EVENT_ICY_BLAST                     = 17,
    EVENT_ICY_BLAST_CAST                = 18,

    // Trash
    EVENT_FROSTWARDEN_ORDER_WHELP       = 19,
    EVENT_CONCUSSIVE_SHOCK              = 20,

    // event groups
    EVENT_GROUP_LAND_PHASE              = 1,
};

enum FrostwingData
{
    DATA_MYSTIC_BUFFET_STACK            = 0,
    DATA_FROSTWYRM_OWNER                = 1,
    DATA_WHELP_MARKER                   = 2,
    DATA_LINKED_GAMEOBJECT              = 3,
    DATA_TRAPPED_PLAYER                 = 4,
};

enum MovementPoints
{
    ACTION_AT_POINT_FROSTWYRM_FLY_IN       = 1,
    ACTION_AT_POINT_FROSTWYRM_LAND         = 2,
    ACTION_AT_POINT_AIR_PHASE              = 3,
    ACTION_AT_POINT_TAKEOFF                = 4,
    ACTION_AT_POINT_LAND                   = 5,
    ACTION_AT_POINT_AIR_PHASE_FAR          = 6,
    ACTION_AT_POINT_LAND_GROUND            = 7,
};

enum Shadowmourne
{
    QUEST_FROST_INFUSION                = 24757,
};

const Position RimefangFlyPos = { 4413.309f, 2456.421f, 233.3795f, 2.890186f };

const Position RimefangLandPos = { 4413.309f, 2456.421f, 203.3848f, 2.890186f };

const Position SpinestalkerFlyPos = { 4418.895f, 2514.233f, 230.4864f, 3.396045f };

const Position SpinestalkerLandPos = { 4418.895f, 2514.233f, 203.3848f, 3.396045f };

const Position SindragosaSpawnPos = { 4818.700f, 2483.710f, 287.0650f, 3.089233f };

const Position SindragosaFlyPos = { 4475.190f, 2484.570f, 234.8510f, 3.141593f };

const Position SindragosaLandPos = { 4419.190f, 2484.570f, 203.3848f, 3.141593f };

const Position SindragosaAirPos = { 4475.990f, 2484.430f, 247.9340f, 3.141593f };

const Position SindragosaAirPosFar = { 4525.600f, 2485.150f, 245.0820f, 3.141593f };

const Position SindragosaFlyInPos = { 4419.190f, 2484.360f, 232.5150f, 3.141593f };

class boss_sindragosa : public CreatureScript
{
    public:
        boss_sindragosa() : CreatureScript("boss_sindragosa") { }

    private:
        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, DATA_SINDRAGOSA)
                , summoned(false)
            { }

            uint8 mysticBuffetStack;
            bool isInAirPhase;
            bool isThirdPhase;
            bool summoned;

            void Reset() override
            {
                if (instance->GetBossState(DATA_SINDRAGOSA) == IN_PROGRESS)
                    instance->SetBossState(DATA_SINDRAGOSA, FAIL);

                _Reset();
                mysticBuffetStack = 0;
                isInAirPhase = false;
                isThirdPhase = false;
                me->SetReactState(REACT_DEFENSIVE);
                DoCast(me, SPELL_TANK_MARKER, true);

                if (!summoned)
                {
                    me->SetCanFly(true);
                    me->SetDisableGravity(true);
                    me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                }
                else
                {
                    me->SetCanFly(false);
                    me->SetDisableGravity(false);
                    me->RemoveByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                }
            }

            void EnterEvadeMode() override
            {
                instance->SetBossState(DATA_SINDRAGOSA, FAIL);
                BossAI::EnterEvadeMode();
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_START_FROSTWYRM:
                        {
                            if (!summoned && me->IsAlive())
                            {
                                summoned = true;
                                me->SetCanFly(true);
                                me->SetDisableGravity(true);
                                me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                                me->GetMotionMaster()->MoveSplinePoint(SindragosaFlyPos, 20.f, false, true);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_FROSTWYRM_FLY_IN), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);

                                DoCast(me, SPELL_SINDRAGOSA_S_FURY);
                            }
                        }
                        break;
                    case ACTION_AT_POINT_FROSTWYRM_FLY_IN:
                        me->GetMotionMaster()->MoveLand(ACTION_AT_POINT_FROSTWYRM_LAND, SindragosaLandPos);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_FROSTWYRM_LAND), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_AT_POINT_FROSTWYRM_LAND:
                        me->SetCanFly(false);
                        me->SetDisableGravity(false);
                        me->RemoveByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->SetHomePosition(SindragosaLandPos);
                        me->SetInCombatWithZone();
                        break;
                    case ACTION_AT_POINT_TAKEOFF:
                        me->GetMotionMaster()->MoveSplinePoint(SindragosaAirPos, 12.f, false, true);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_AIR_PHASE), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_AT_POINT_AIR_PHASE:
                        me->SetFacingTo(float(M_PI));
                        DoCastAOE(SPELL_ICE_TOMB_TARGET, true);
                        events.ScheduleEvent(EVENT_AIR_MOVEMENT_FAR, 1);
                        events.ScheduleEvent(EVENT_FROST_BOMB, 9000);
                        break;
                    case ACTION_AT_POINT_AIR_PHASE_FAR:
                        me->SetFacingTo(float(M_PI));
                        events.ScheduleEvent(EVENT_LAND, 30000);
                        break;
                    case ACTION_AT_POINT_LAND:
                        events.ScheduleEvent(EVENT_CLEAVE, urand(13000, 15000), EVENT_GROUP_LAND_PHASE);
                        events.ScheduleEvent(EVENT_TAIL_SMASH, urand(19000, 23000), EVENT_GROUP_LAND_PHASE);
                        events.ScheduleEvent(EVENT_FROST_BREATH, urand(10000, 15000), EVENT_GROUP_LAND_PHASE);
                        events.ScheduleEvent(EVENT_UNCHAINED_MAGIC, urand(12000, 17000), EVENT_GROUP_LAND_PHASE);
                        events.ScheduleEvent(EVENT_ICY_GRIP, urand(35000, 40000), EVENT_GROUP_LAND_PHASE);
                        me->GetMotionMaster()->MoveLand(ACTION_AT_POINT_LAND_GROUND, SindragosaLandPos);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_LAND_GROUND), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_AT_POINT_LAND_GROUND:
                        {
                            isInAirPhase = false;

                            me->SetDisableGravity(false);
                            me->RemoveByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                            me->SetReactState(REACT_DEFENSIVE);
                        }
                        break;
                }
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == DATA_MYSTIC_BUFFET_STACK)
                    return mysticBuffetStack;

                return 0xFFFFFFFF;
            }

            void JustSummoned(Creature* summoned) override
            {
                summons.Summon(summoned);

                if (summoned->GetEntry() == NPC_FROST_BOMB)
                {
                    summoned->CastSpell(summoned, SPELL_FROST_BOMB_VISUAL, true);
                    summoned->CastSpell(summoned, SPELL_BIRTH_NO_VISUAL, true);
                    summoned->m_Events.AddEvent(new DelayEventCastSpell(summoned, SPELL_FROST_BOMB, ObjectGuid::Empty, me->GetGUID()), summoned->m_Events.CalculateTime(5500));
                    summoned->m_Events.AddEvent(new DelayEventRemoveAura(summoned, SPELL_FROST_BOMB_VISUAL), summoned->m_Events.CalculateTime(5500));
                }
            }

            void SummonedCreatureDespawn(Creature* summoned) override
            {
                BossAI::SummonedCreatureDespawn(summoned);

                if (summoned->GetEntry() == NPC_ICE_TOMB)
                    summoned->AI()->JustDied(summoned);
            }

            void SpellHitTarget(Unit* target, SpellInfo const* spell) override
            {
                if (uint32 spellId = sSpellMgr->GetSpellIdForDifficulty(70127, me))
                    if (spellId == spell->Id)
                        if (Aura const* mysticBuffet = target->GetAura(spell->Id))
                            mysticBuffetStack = std::max<uint8>(mysticBuffetStack, mysticBuffet->GetStackAmount());

            }

            void EnterCombat(Unit* victim) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                DoCast(me, SPELL_FROST_AURA);
                DoCast(me, SPELL_PERMAEATING_CHILL);
                events.ScheduleEvent(EVENT_BERSERK, 600000);
                events.ScheduleEvent(EVENT_CLEAVE, 10000, EVENT_GROUP_LAND_PHASE);
                events.ScheduleEvent(EVENT_TAIL_SMASH, 20000, EVENT_GROUP_LAND_PHASE);
                events.ScheduleEvent(EVENT_FROST_BREATH, urand(8000, 12000), EVENT_GROUP_LAND_PHASE);
                events.ScheduleEvent(EVENT_UNCHAINED_MAGIC, urand(9000, 14000), EVENT_GROUP_LAND_PHASE);
                events.ScheduleEvent(EVENT_ICY_GRIP, 33500, EVENT_GROUP_LAND_PHASE);
                events.ScheduleEvent(EVENT_AIR_PHASE, 50000);
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_KILL);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!isThirdPhase && !HealthAbovePct(35))
                {
                    events.CancelEvent(EVENT_AIR_PHASE);
                    events.ScheduleEvent(EVENT_THIRD_PHASE_CHECK, 1000);
                    isThirdPhase = true;
                }
            }

            void JustDied(Unit* /* killer */) override
            {
                _JustDied();
                Talk(SAY_DEATH);

                if (Is25ManRaid() && me->HasAura(SPELL_SHADOWS_FATE))
                    DoCastAOE(SPELL_FROST_INFUSION_CREDIT, true);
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
                            Talk(EMOTE_BERSERK_RAID);
                            Talk(SAY_BERSERK);
                            DoCast(me, SPELL_BERSERK);
                            break;
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_CLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, urand(15000, 20000), EVENT_GROUP_LAND_PHASE);
                            break;
                        case EVENT_TAIL_SMASH:
                            DoCast(me, SPELL_TAIL_SMASH);
                            events.ScheduleEvent(EVENT_TAIL_SMASH, urand(27000, 32000), EVENT_GROUP_LAND_PHASE);
                            break;
                        case EVENT_FROST_BREATH:
                            DoCastVictim(isThirdPhase ? SPELL_FROST_BREATH_P2 : SPELL_FROST_BREATH_P1);
                            events.ScheduleEvent(EVENT_FROST_BREATH, urand(20000, 25000), EVENT_GROUP_LAND_PHASE);
                            break;
                        case EVENT_UNCHAINED_MAGIC:
                            Talk(SAY_UNCHAINED_MAGIC);
                            DoCast(me, SPELL_UNCHAINED_MAGIC);
                            events.ScheduleEvent(EVENT_UNCHAINED_MAGIC, urand(30000, 35000), EVENT_GROUP_LAND_PHASE);
                            break;
                        case EVENT_ICY_GRIP:
                            DoCast(me, SPELL_ICY_GRIP);
                            events.ScheduleEvent(EVENT_BLISTERING_COLD, 1000, EVENT_GROUP_LAND_PHASE);
                            break;
                        case EVENT_BLISTERING_COLD:
                            Talk(EMOTE_WARN_BLISTERING_COLD);
                            DoCast(me, SPELL_BLISTERING_COLD);
                            events.ScheduleEvent(EVENT_BLISTERING_COLD_YELL, 5000, EVENT_GROUP_LAND_PHASE);
                            break;
                        case EVENT_BLISTERING_COLD_YELL:
                            Talk(SAY_BLISTERING_COLD);
                            break;
                        case EVENT_AIR_PHASE:
                            {
                                isInAirPhase = true;
                                Talk(SAY_AIR_PHASE);

                                me->SetReactState(REACT_PASSIVE);
                                AttackStop();

                                me->SetDisableGravity(true);
                                me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);

                                Position pos;
                                pos.Relocate(me);
                                pos.m_positionZ += 17.0f;

                                me->GetMotionMaster()->MoveTakeoff(ACTION_AT_POINT_TAKEOFF, pos);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_TAKEOFF), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);

                                events.CancelEventGroup(EVENT_GROUP_LAND_PHASE);
                                events.ScheduleEvent(EVENT_AIR_PHASE, 110000);
                            }
                            break;
                        case EVENT_AIR_MOVEMENT_FAR:
                            me->GetMotionMaster()->MoveSplinePoint(SindragosaAirPosFar, 12.f, false, true);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_AIR_PHASE_FAR), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                            break;
                        case EVENT_ICE_TOMB:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.f, true, -SPELL_ICE_TOMB_UNTARGETABLE))
                                {
                                    Talk(EMOTE_WARN_FROZEN_ORB, target);
                                    me->CastCustomSpell(SPELL_ICE_TOMB_TARGET, SPELLVALUE_MAX_TARGETS, 1, nullptr, TRIGGERED_FULL_MASK);
                                }

                                events.ScheduleEvent(EVENT_ICE_TOMB, urand(16000, 23000));
                            }
                            break;
                        case EVENT_FROST_BOMB:
                            {
                                float destX, destY, destZ;
                                destX = float(rand_norm()) * 75.0f + 4350.0f;
                                destY = float(rand_norm()) * 75.0f + 2450.0f;
                                destZ = 205.0f; // random number close to ground, get exact in next call
                                me->UpdateGroundPositionZ(destX, destY, destZ);
                                me->CastSpell(destX, destY, destZ, SPELL_FROST_BOMB_TRIGGER, false);
                                events.ScheduleEvent(EVENT_FROST_BOMB, urand(6000, 8000));
                            }
                            break;
                        case EVENT_LAND:
                            events.CancelEvent(EVENT_FROST_BOMB);
                            me->GetMotionMaster()->MoveSplinePoint(SindragosaFlyInPos, 12.f, false, true);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_LAND), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                            break;
                        case EVENT_THIRD_PHASE_CHECK:
                            {
                                if (!isInAirPhase)
                                {
                                    Talk(SAY_PHASE_2);
                                    events.ScheduleEvent(EVENT_ICE_TOMB, urand(7000, 10000));
                                    events.RescheduleEvent(EVENT_ICY_GRIP, urand(35000, 40000));
                                    DoCast(me, SPELL_MYSTIC_BUFFET, true);
                                }
                                else
                                    events.ScheduleEvent(EVENT_THIRD_PHASE_CHECK, 5000);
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

class npc_sindragosa_spinestalker : public CreatureScript
{
    public:
        npc_sindragosa_spinestalker() : CreatureScript("npc_sindragosa_spinestalker") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , summoned(false)
            { }

            EventMap events;
            InstanceScript* instance;
            bool summoned;

            void InitializeAI() override
            {
                // Increase add count
                if (!me->isDead())
                {
                    instance->SetData(DATA_SINDRAGOSA_FROSTWYRMS, me->GetSpawnId());  // this cannot be in Reset because reset also happens on evade
                    Reset();
                }

                me->SetReactState(REACT_DEFENSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }

            void Reset() override
            {
                events.Reset();

                if (!summoned)
                {
                    me->SetCanFly(true);
                    me->SetDisableGravity(true);
                    me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                    me->GetMotionMaster()->MoveSplinePath(1, true, false, 10.f, true, true, true);
                }
            }

            void JustRespawned() override
            {
                ScriptedAI::JustRespawned();
                instance->SetData(DATA_SINDRAGOSA_FROSTWYRMS, me->GetSpawnId());  // this cannot be in Reset because reset also happens on evade
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_START_FROSTWYRM:
                        {
                            if (summoned)
                                return;

                            summoned = true;

                            if (me->isDead())
                                return;

                            me->StopMovingAndDisableMovementGenerators();
                            me->GetMotionMaster()->MoveSplinePoint(SpinestalkerFlyPos, 10.f, false, true);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_FROSTWYRM_FLY_IN), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_AT_POINT_FROSTWYRM_FLY_IN:
                        me->GetMotionMaster()->MoveLand(ACTION_AT_POINT_FROSTWYRM_LAND, SpinestalkerLandPos);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_FROSTWYRM_LAND), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_AT_POINT_FROSTWYRM_LAND:
                        me->SetCanFly(false);
                        me->SetDisableGravity(false);
                        me->RemoveByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->SetFacingTo(SpinestalkerLandPos.GetOrientation());
                        me->SetHomePosition(*me);
                        break;
                }
            }

            void EnterCombat(Unit* /*victim*/) override
            {
                events.ScheduleEvent(EVENT_BELLOWING_ROAR, urand(20000, 25000));
                events.ScheduleEvent(EVENT_CLEAVE_SPINESTALKER, urand(10000, 15000));
                events.ScheduleEvent(EVENT_TAIL_SWEEP, urand(8000, 12000));
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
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
                    switch (eventId)
                    {
                        case EVENT_BELLOWING_ROAR:
                            DoCast(me, SPELL_BELLOWING_ROAR);
                            events.ScheduleEvent(EVENT_BELLOWING_ROAR, urand(25000, 30000));
                            break;
                        case EVENT_CLEAVE_SPINESTALKER:
                            DoCastVictim(SPELL_CLEAVE_SPINESTALKER);
                            events.ScheduleEvent(EVENT_CLEAVE_SPINESTALKER, urand(10000, 15000));
                            break;
                        case EVENT_TAIL_SWEEP:
                            DoCast(me, SPELL_TAIL_SWEEP);
                            events.ScheduleEvent(EVENT_TAIL_SWEEP, urand(22000, 25000));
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

class npc_sindragosa_rimefang : public CreatureScript
{
    public:
        npc_sindragosa_rimefang() : CreatureScript("npc_sindragosa_rimefang") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , summoned(false)
            { }

            EventMap events;
            InstanceScript* instance;
            uint8 icyBlastCounter;
            bool summoned;

            void InitializeAI() override
            {
                // Increase add count
                if (!me->isDead())
                {
                    instance->SetData(DATA_SINDRAGOSA_FROSTWYRMS, me->GetSpawnId());  // this cannot be in Reset because reset also happens on evade
                    Reset();
                }

                me->SetReactState(REACT_DEFENSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }

            void Reset() override
            {
                events.Reset();
                icyBlastCounter = 0;

                if (!summoned)
                {
                    me->SetCanFly(true);
                    me->SetDisableGravity(true);
                    me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                    me->GetMotionMaster()->MoveSplinePath(1, true, false, 10.f, true, true, true);
                }
            }

            void JustRespawned() override
            {
                ScriptedAI::JustRespawned();
                instance->SetData(DATA_SINDRAGOSA_FROSTWYRMS, me->GetSpawnId());  // this cannot be in Reset because reset also happens on evade
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_START_FROSTWYRM:
                        {
                            if (!summoned && me->IsAlive())
                            {
                                summoned = true;
                                me->GetMotionMaster()->MoveSplinePoint(RimefangFlyPos, 10.f, false, true);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_FROSTWYRM_FLY_IN), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                            }
                        }
                        break;
                    case ACTION_AT_POINT_FROSTWYRM_FLY_IN:
                        me->GetMotionMaster()->MoveLand(ACTION_AT_POINT_FROSTWYRM_LAND, RimefangLandPos);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_FROSTWYRM_LAND), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_AT_POINT_FROSTWYRM_LAND:
                        me->SetCanFly(false);
                        me->SetDisableGravity(false);
                        me->RemoveByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->SetFacingTo(RimefangLandPos.GetOrientation());
                        me->SetHomePosition(*me);
                        break;
                }
            }

            void EnterCombat(Unit* /*victim*/) override
            {
                DoCast(me, SPELL_FROST_AURA_RIMEFANG, true);
                events.ScheduleEvent(EVENT_FROST_BREATH_RIMEFANG, urand(12000, 15000));
                events.ScheduleEvent(EVENT_ICY_BLAST, urand(30000, 35000));
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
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
                    switch (eventId)
                    {
                        case EVENT_FROST_BREATH_RIMEFANG:
                            DoCast(me, SPELL_FROST_BREATH);
                            events.ScheduleEvent(EVENT_FROST_BREATH_RIMEFANG, urand(35000, 40000));
                            break;
                        case EVENT_ICY_BLAST:
                            {
                                icyBlastCounter = RAID_MODE<uint8>(5, 7, 6, 8);
                                me->SetReactState(REACT_PASSIVE);
                                me->AttackStop();
                                me->SetCanFly(true);
                                me->GetMotionMaster()->MovePoint(ACTION_AT_POINT_FROSTWYRM_FLY_IN, RimefangFlyPos);
                                float moveTime = me->GetExactDist(&RimefangFlyPos) / (me->GetSpeed(MOVE_FLIGHT)*0.001f);
                                events.ScheduleEvent(EVENT_ICY_BLAST, uint64(moveTime) + urand(60000, 70000));
                                events.ScheduleEvent(EVENT_ICY_BLAST_CAST, uint64(moveTime) + 250);
                            }
                            break;
                        case EVENT_ICY_BLAST_CAST:
                            {
                                if (--icyBlastCounter)
                                {
                                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                                    {
                                        me->SetFacingToObject(target);
                                        DoCast(target, SPELL_ICY_BLAST);
                                    }
                                    events.ScheduleEvent(EVENT_ICY_BLAST_CAST, 3000);
                                }
                                else if (Unit* victim = me->SelectVictim())
                                {
                                    me->SetReactState(REACT_DEFENSIVE);
                                    AttackStart(victim);
                                    me->SetCanFly(false);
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

class npc_sindragosa_ice_tomb : public CreatureScript
{
    public:
        npc_sindragosa_ice_tomb() : CreatureScript("npc_sindragosa_ice_tomb") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature)
            {
                existenceCheckTimer = 0;
                SetCombatMovement(false);
            }

            ObjectGuid _trappedPlayerGUID;
            uint32 existenceCheckTimer;

            void Reset() override
            {
                me->SetReactState(REACT_PASSIVE);
            }

            void SetGUID(ObjectGuid guid, int32 type/* = 0 */) override
            {
                if (type == DATA_TRAPPED_PLAYER)
                {
                    _trappedPlayerGUID = guid;
                    existenceCheckTimer = 1000;
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TRIGGER_ASPHYXIATION), me->m_Events.CalculateTime(20000), true, DEFAULT_BASIC_EVENT_ID);
                }
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_TRIGGER_ASPHYXIATION)
                    if (Player* player = ObjectAccessor::GetPlayer(*me, _trappedPlayerGUID))
                        player->CastSpell(player, SPELL_ASPHYXIATION, true);
            }

            void JustDied(Unit* /*killer*/) override
            {
                if (Player* player = ObjectAccessor::GetPlayer(*me, _trappedPlayerGUID))
                {
                    _trappedPlayerGUID.Clear();
                    player->RemoveAurasDueToSpell(SPELL_ICE_TOMB_DAMAGE);
                    player->RemoveAurasDueToSpell(SPELL_ASPHYXIATION);
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!_trappedPlayerGUID)
                    return;

                if (existenceCheckTimer <= diff)
                {
                    Player* player = ObjectAccessor::GetPlayer(*me, _trappedPlayerGUID);

                    if (!player || player->isDead() || !player->HasAura(SPELL_ICE_TOMB_DAMAGE))
                    {
                        // Remove object
                        JustDied(me);
                        me->DespawnOrUnsummon();
                        return;
                    }

                    existenceCheckTimer = 1000;
                }
                else
                    existenceCheckTimer -= diff;
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_sindragosa_trash : public CreatureScript
{
    public:
        npc_sindragosa_trash() : CreatureScript("npc_sindragosa_trash") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , frostwyrmId(0)
            { }

            EventMap events;
            InstanceScript* instance;
            uint32 frostwyrmId;
            bool isTaunted; // Frostwing Whelp only

            void InitializeAI() override
            {
                frostwyrmId = (me->GetHomePosition().GetPositionY() < 2484.35f) ? DATA_RIMEFANG : DATA_SPINESTALKER;

                // Increase add count
                if (!me->isDead())
                {
                    if (me->GetEntry() == NPC_FROSTWING_WHELP)
                        instance->SetData(frostwyrmId, me->GetSpawnId());  // this cannot be in Reset because reset also happens on evade

                    Reset();
                }
            }

            void Reset() override
            {
                // This is shared AI for handler and whelps
                if (me->GetEntry() == NPC_FROSTWARDEN_HANDLER)
                {
                    events.ScheduleEvent(EVENT_FROSTWARDEN_ORDER_WHELP, 3000);
                    events.ScheduleEvent(EVENT_CONCUSSIVE_SHOCK, urand(8000, 10000));
                }

                isTaunted = false;
            }

            void JustRespawned() override
            {
                ScriptedAI::JustRespawned();

                // Increase add count
                if (me->GetEntry() == NPC_FROSTWING_WHELP)
                    instance->SetData(frostwyrmId, me->GetSpawnId());  // this cannot be in Reset because reset also happens on evade
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == DATA_WHELP_MARKER)
                    isTaunted = data != 0;
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == DATA_FROSTWYRM_OWNER)
                    return frostwyrmId;
                else if (type == DATA_WHELP_MARKER)
                    return uint32(isTaunted);

                return 0;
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
                    switch (eventId)
                    {
                        case EVENT_FROSTWARDEN_ORDER_WHELP:
                            DoCast(me, SPELL_ORDER_WHELP);
                            events.ScheduleEvent(EVENT_FROSTWARDEN_ORDER_WHELP, 3000);
                            break;
                        case EVENT_CONCUSSIVE_SHOCK:
                            DoCast(me, SPELL_CONCUSSIVE_SHOCK);
                            events.ScheduleEvent(EVENT_CONCUSSIVE_SHOCK, urand(10000, 13000));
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

class spell_sindragosa_s_fury : public SpellScriptLoader
{
    public:
        spell_sindragosa_s_fury() : SpellScriptLoader("spell_sindragosa_s_fury") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl()
            {
                targetCount = 0;
            }

        private:
            uint32 targetCount;

            bool Load() override
            {
                // This script should execute only in Icecrown Citadel
                if (InstanceMap* instance = GetCaster()->GetMap()->ToInstanceMap())
                    if (instance->GetInstanceScript())
                        if (instance->GetScriptId() == sObjectMgr->GetScriptId(ICCScriptName))
                            return true;

                return false;
            }

            void SelectDest()
            {
                if (Position* dest = const_cast<WorldLocation*>(GetExplTargetDest()))
                {
                    float destX = float(rand_norm()) * 75.0f + 4350.0f;
                    float destY = float(rand_norm()) * 75.0f + 2450.0f;
                    float destZ = 205.0f; // random number close to ground, get exact in next call
                    GetCaster()->UpdateGroundPositionZ(destX, destY, destZ);
                    dest->Relocate(destX, destY, destZ);
                }
            }

            void CountTargets(WorldObjectList& targets)
            {
                targetCount = targets.size();
            }

            void HandleDummy(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (!GetHitUnit()->IsAlive() || !targetCount)
                    return;

                float resistance = float(GetHitUnit()->GetResistance(SpellSchoolMask(GetSpellInfo()->SchoolMask)));
                uint32 minResistFactor = uint32((resistance / (resistance + 510.0f)) * 10.0f) * 2;
                uint32 randomResist = urand(0, (9 - minResistFactor) * 100) / 100 + minResistFactor;

                uint32 damage = (uint32(GetEffectValue() / targetCount) * randomResist) / 10;

                SpellNonMeleeDamage damageInfo(GetCaster(), GetHitUnit(), GetSpellInfo()->Id, GetSpellInfo()->SchoolMask);
                damageInfo.damage = damage;
                GetCaster()->SendSpellNonMeleeDamageLog(damageInfo);
                GetCaster()->DealSpellDamage(&damageInfo, false);
            }

            void Register() override
            {
                BeforeCast += SpellCastFn(spell_script_impl::SelectDest);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::CountTargets, EFFECT_1, TARGET_UNIT_DEST_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleDummy, EFFECT_1, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_sindragosa_unchained_magic : public SpellScriptLoader
{
    public:
        spell_sindragosa_unchained_magic() : SpellScriptLoader("spell_sindragosa_unchained_magic") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            class UnchainedMagicTargetSelector
            {
                public:
                    UnchainedMagicTargetSelector() { }

                    bool operator()(WorldObject* object) const
                    {
                        if (Player* player = object->ToPlayer())
                        {
                            if (player->getPowerType() != POWER_MANA)
                                return true;

                            if (player->getClass() == CLASS_HUNTER)
                                return true;

                            switch (player->GetActiveTalentTree())
                            {
                                case TALENT_TREE_SHAMAN_ENHANCEMENT:
                                case TALENT_TREE_DRUID_FERAL_COMBAT:
                                case TALENT_TREE_PALADIN_RETRIBUTION:
                                    return true;
                            }

                            return false;
                        }

                        return true;
                    }
            };

            void FilterTargets(WorldObjectList& unitList)
            {
                unitList.remove_if(UnchainedMagicTargetSelector());
                uint32 maxSize = uint32(GetCaster()->GetMap()->GetSpawnMode() & 1 ? 6 : 2);

                if (unitList.size() > maxSize)
                    Trinity::Containers::RandomResizeList(unitList, maxSize);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_sindragosa_frost_breath : public SpellScriptLoader
{
    public:
        spell_sindragosa_frost_breath() : SpellScriptLoader("spell_sindragosa_frost_breath") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleInfusion()
            {
                Player* target = GetHitPlayer();

                if (!target)
                    return;

                // Check difficulty and quest status
                if (!(target->GetRaidDifficulty() & RAID_DIFFICULTY_MASK_25MAN) || target->GetQuestStatus(QUEST_FROST_INFUSION) != QUEST_STATUS_INCOMPLETE)
                    return;

                // Check if player has Shadow's Edge equipped and not ready for infusion
                if (!target->HasAura(SPELL_UNSATED_CRAVING) || target->HasAura(SPELL_FROST_IMBUED_BLADE))
                    return;

                Aura* infusion = target->GetAura(SPELL_FROST_INFUSION, target->GetGUID());

                if (infusion && infusion->GetStackAmount() >= 3)
                {
                    target->RemoveAura(infusion);
                    target->CastSpell(target, SPELL_FROST_IMBUED_BLADE, TRIGGERED_FULL_MASK);
                }
                else
                    target->CastSpell(target, SPELL_FROST_INFUSION, TRIGGERED_FULL_MASK);
            }

            void Register() override
            {
                AfterHit += SpellHitFn(spell_script_impl::HandleInfusion);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_sindragosa_instability : public SpellScriptLoader
{
    public:
        spell_sindragosa_instability() : SpellScriptLoader("spell_sindragosa_instability") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
                    GetTarget()->CastCustomSpell(SPELL_BACKLASH, SPELLVALUE_BASE_POINT0, aurEff->GetAmount(), GetTarget(), true, NULL, aurEff, GetCasterGUID());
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

class spell_sindragosa_frost_beacon : public SpellScriptLoader
{
    public:
        spell_sindragosa_frost_beacon() : SpellScriptLoader("spell_sindragosa_frost_beacon") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void PeriodicTick(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* caster = GetCaster())
                    caster->CastSpell(GetTarget(), SPELL_ICE_TOMB_DAMAGE, true);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::PeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_sindragosa_ice_tomb_selector : public SpellScriptLoader
{
    public:
        spell_sindragosa_ice_tomb_selector() : SpellScriptLoader("spell_sindragosa_ice_tomb_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    if (HostileReference* ref = caster->getThreatManager().getCurrentVictim())
                        targets.remove_if(ExcludeTargetCheck(ref->getTarget()));

                    if (targets.empty())
                    {
                        FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
                        return;
                    }

                    uint8 maxTargetsCount = 0;

                    switch (caster->GetMap()->GetDifficulty())
                    {
                        case RAID_DIFFICULTY_10MAN_NORMAL:
                        case RAID_DIFFICULTY_10MAN_HEROIC:
                            maxTargetsCount = 2;
                            break;
                        case RAID_DIFFICULTY_25MAN_NORMAL:
                            maxTargetsCount = 5;
                            break;
                        case RAID_DIFFICULTY_25MAN_HEROIC:
                            maxTargetsCount = 6;
                            break;
                    }

                    if (targets.size() > maxTargetsCount)
                        Trinity::Containers::RandomResizeList(targets, maxTargetsCount);
                }
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    caster->CastSpell(target, SPELL_ICE_TOMB_DUMMY, TRIGGERED_IGNORE_SET_FACING);
                    caster->CastSpell(target, SPELL_FROST_BEACON, true);
                }
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_sindragosa_ice_tomb_trap : public SpellScriptLoader
{
    public:
        spell_sindragosa_ice_tomb_trap() : SpellScriptLoader("spell_sindragosa_ice_tomb_trap") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            class IceTombEvent : public BasicEvent
            {
                public:
                    IceTombEvent(Unit* target, ObjectGuid casterGUID, aura_script_impl* script)
                        : m_target(target)
                        , m_casterGUID(casterGUID)
                        , m_script(script)
                    { }

                    bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
                    {
                        if (Unit* caster = ObjectAccessor::GetUnit(*m_target, m_casterGUID))
                        {
                            if (TempSummon* summoned = caster->SummonCreature(NPC_ICE_TOMB, *m_target))
                            {
                                summoned->AI()->SetGUID(m_target->GetGUID(), DATA_TRAPPED_PLAYER);

                                if (GameObject* go = summoned->SummonGameObject(GO_ICE_BLOCK, m_target->GetPositionX(), m_target->GetPositionY(), m_target->GetPositionZ(), m_target->GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f, 0))
                                {
                                    go->SetSpellId(SPELL_ICE_TOMB_DAMAGE);
                                    m_script->SetIceTombGuid(go->GetGUID());
                                }
                            }
                        }

                        return true;
                    }

                private:
                    Unit* m_target;
                    ObjectGuid m_casterGUID;
                    aura_script_impl* m_script;
            };

            void SetIceTombGuid(ObjectGuid guid)
            {
                IceTombGUID = guid;
            }

        private:
            ObjectGuid IceTombGUID;

            void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Unit* caster = GetCaster();
                Unit* target = GetTarget();

                if (caster && target)
                {
                    target->StopMoving();
                    float x, y, z, o;
                    target->GetPosition(x, y, z, o);
                    target->GetMap()->GetHeight(x, y, z);
                    target->NearTeleportTo(x, y, z, o);
                    target->m_Events.AddEvent(new IceTombEvent(target, caster->GetGUID(), this), target->m_Events.CalculateTime(500), true, DEFAULT_BASIC_EVENT_ID);
                }
            }

            void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                {
                    target->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);

                    if (GameObject* go = ObjectAccessor::GetGameObject(*target, IceTombGUID))
                        go->Delete();
                }
            }

            void Register() override
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::HandleApply, EFFECT_1, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::HandleRemove, EFFECT_1, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_sindragosa_icy_grip : public SpellScriptLoader
{
    public:
        spell_sindragosa_icy_grip() : SpellScriptLoader("spell_sindragosa_icy_grip") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                GetHitUnit()->CastSpell(GetCaster(), SPELL_ICY_GRIP_JUMP, true);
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

class spell_sindragosa_mystic_buffet : public SpellScriptLoader
{
    public:
        spell_sindragosa_mystic_buffet() : SpellScriptLoader("spell_sindragosa_mystic_buffet") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            class MysticBuffetTargetFilter
            {
                public:
                    explicit MysticBuffetTargetFilter(Unit* caster)
                        : m_caster(caster)
                    { }

                    bool operator()(WorldObject* unit) const
                    {
                        return !unit->IsWithinLOSInMap(m_caster);
                    }

                private:
                    Unit* m_caster;
            };

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove_if(MysticBuffetTargetFilter(GetCaster()));
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_rimefang_icy_blast : public SpellScriptLoader
{
    public:
        spell_rimefang_icy_blast() : SpellScriptLoader("spell_rimefang_icy_blast") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleTriggerMissile(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                if (const Position* pos = GetExplTargetDest())
                    if (TempSummon* summoned = GetCaster()->SummonCreature(NPC_ICY_BLAST, *pos, TEMPSUMMON_TIMED_DESPAWN, 40000))
                        summoned->CastSpell(summoned, SPELL_ICY_BLAST_AREA, true);
            }

            void Register() override
            {
                OnEffectHit += SpellEffectFn(spell_script_impl::HandleTriggerMissile, EFFECT_1, SPELL_EFFECT_TRIGGER_MISSILE);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_frostwarden_handler_order_whelp : public SpellScriptLoader
{
    public:
        spell_frostwarden_handler_order_whelp() : SpellScriptLoader("spell_frostwarden_handler_order_whelp") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            class OrderWhelpTargetSelector
            {
                public:
                    explicit OrderWhelpTargetSelector(Creature* owner) : _owner(owner) { }

                    bool operator()(Creature* creature)
                    {
                        if (!creature->AI()->GetData(DATA_WHELP_MARKER) && creature->AI()->GetData(DATA_FROSTWYRM_OWNER) == _owner->AI()->GetData(DATA_FROSTWYRM_OWNER))
                            return false;
                        return true;
                    }

                private:
                    Creature* _owner;
            };

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove_if(Trinity::ObjectTypeIdCheck(TYPEID_PLAYER, false));
                if (targets.empty())
                    return;

                WorldObject* target = Trinity::Containers::SelectRandomContainerElement(targets);
                targets.clear();
                targets.push_back(target);
            }

            void HandleForcedCast(SpellEffIndex effIndex)
            {
                // caster is Frostwarden Handler, target is player, caster of triggered is whelp
                PreventHitDefaultEffect(effIndex);
                std::list<Creature*> unitList;
                GetCreatureListWithEntryInGrid(unitList, GetCaster(), NPC_FROSTWING_WHELP, 150.0f);

                if (Creature* creature = GetCaster()->ToCreature())
                    unitList.remove_if(OrderWhelpTargetSelector(creature));

                if (unitList.empty())
                    return;

                Trinity::Containers::SelectRandomContainerElement(unitList)->CastSpell(GetHitUnit(), uint32(GetEffectValue()), true);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleForcedCast, EFFECT_0, SPELL_EFFECT_FORCE_CAST);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_frostwarden_handler_focus_fire : public SpellScriptLoader
{
    public:
        spell_frostwarden_handler_focus_fire() : SpellScriptLoader("spell_frostwarden_handler_focus_fire") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                GetCaster()->AddThreat(GetHitUnit(), float(GetEffectValue()));
                GetCaster()->GetAI()->SetData(DATA_WHELP_MARKER, 1);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void PeriodicTick(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* caster = GetCaster())
                {
                    caster->AddThreat(GetTarget(), -float(GetSpellInfo()->Effects[EFFECT_1].CalcValue()));
                    caster->GetAI()->SetData(DATA_WHELP_MARKER, 0);
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::PeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class at_sindragosa_lair : public AreaTriggerScript
{
    public:
        at_sindragosa_lair() : AreaTriggerScript("at_sindragosa_lair") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/) override
        {
            if (InstanceScript* instance = player->GetInstanceScript())
            {
                if (!instance->GetData(DATA_SPINESTALKER))
                    if (Creature* spinestalker = ObjectAccessor::GetCreature(*player, instance->GetGuidData(DATA_SPINESTALKER)))
                        spinestalker->AI()->DoAction(ACTION_START_FROSTWYRM);

                if (!instance->GetData(DATA_RIMEFANG))
                    if (Creature* rimefang = ObjectAccessor::GetCreature(*player, instance->GetGuidData(DATA_RIMEFANG)))
                        rimefang->AI()->DoAction(ACTION_START_FROSTWYRM);

                if (!instance->GetData(DATA_SINDRAGOSA_FROSTWYRMS) && !instance->GetGuidData(DATA_SINDRAGOSA) && instance->GetBossState(DATA_SINDRAGOSA) != DONE)
                {
                    if (player->GetMap()->IsHeroic() && !instance->GetData(DATA_HEROIC_ATTEMPTS))
                        return true;

                    player->GetMap()->LoadGrid(SindragosaSpawnPos.GetPositionX(), SindragosaSpawnPos.GetPositionY());

                    if (Creature* sindragosa = player->GetMap()->SummonCreature(NPC_SINDRAGOSA, SindragosaSpawnPos))
                        sindragosa->AI()->DoAction(ACTION_START_FROSTWYRM);
                }
            }

            return true;
        }
};

class achievement_all_you_can_eat : public AchievementCriteriaScript
{
    public:
        achievement_all_you_can_eat() : AchievementCriteriaScript("achievement_all_you_can_eat") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            return target && target->GetAI()->GetData(DATA_MYSTIC_BUFFET_STACK) <= 5;
        }
};

void AddSC_boss_sindragosa()
{
    new boss_sindragosa();
    new npc_sindragosa_spinestalker();
    new npc_sindragosa_rimefang();
    new npc_sindragosa_ice_tomb();
    new npc_sindragosa_trash();

    new spell_sindragosa_s_fury();
    new spell_sindragosa_unchained_magic();
    new spell_sindragosa_frost_breath();
    new spell_sindragosa_instability();
    new spell_sindragosa_frost_beacon();
    new spell_sindragosa_ice_tomb_selector();
    new spell_sindragosa_ice_tomb_trap();
    new spell_sindragosa_icy_grip();
    new spell_sindragosa_mystic_buffet();
    new spell_rimefang_icy_blast();
    new spell_frostwarden_handler_order_whelp();
    new spell_frostwarden_handler_focus_fire();

    new at_sindragosa_lair();

    new achievement_all_you_can_eat();
}

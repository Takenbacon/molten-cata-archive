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
#include "CellVisitors.hpp"
#include "ulduar.h"

enum
{
    ACTION_ENTER_HARD_MODE          = -1,
    ACTION_GRAVITY_BOMB_CASUALTY    = -2,
    ACTION_TOYS_SUMMONED            = -3,

    DATA_HARD_MODE                  = 1,
    DATA_HEALTH_RECOVERED           = 2,
    DATA_GRAVITY_BOMB_CASUALTY      = 3,
};

const float TrashPos[2][2] =
{
    { 792.366f, -90.2605f },
    { 795.181f, 57.68080f },
};

class boss_xt002 : public CreatureScript
{
    public:
        boss_xt002() : CreatureScript("boss_xt002") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_XT002) { }

            enum
            {
                EVENT_TYMPANIC_TANTRUM          = 1,
                EVENT_SEARING_LIGHT             = 2,
                EVENT_GRAVITY_BOMB              = 3,
                EVENT_HEART_PHASE               = 4,
                EVENT_ENERGY_ORB                = 5,
                EVENT_EXPOSE_HEART              = 6,
                EVENT_DISPOSE_HEART_BEGIN       = 7,
                EVENT_DISPOSE_HEART_DONE        = 8,
                EVENT_ENTER_HARD_MODE           = 9,

                SPELL_TYMPANIC_TANTRUM          = 62776,
                SPELL_SEARING_LIGHT             = 63018,
                SPELL_GRAVITY_BOMB_10           = 63024,
                SPELL_GRAVITY_BOMB_25           = 64234,
                SPELL_HEARTBREAK_10             = 65737,
                SPELL_HEARTBREAK_25             = 64193,
                SPELL_HEART_HEAL_TO_FULL        = 17683,
                SPELL_HEART_OVERLOAD            = 62789,
                SPELL_HEART_LIGHTNING_TETHER    = 64799,
                SPELL_HEART_RIDE_VEHICLE        = 63313,
                SPELL_ENRAGE                    = 26662,
                SPELL_STAND                     = 37752,
                SPELL_SUBMERGE                  = 37751,
                SPELL_EXPOSED_HEART             = 63849,

                NPC_XT002_HEART                 = 33329,

                SAY_AGGRO                       = 0,
                SAY_HEART_OPENED                = 1,
                SAY_HEART_CLOSED                = 2,
                SAY_TYMPANIC_TANTRUM            = 3,
                SAY_SLAY                        = 4,
                SAY_BERSERK                     = 5,
                SAY_DEATH                       = 6,
                SAY_SUMMON                      = 7,
                EMOTE_HEART_OPENED              = 8,
                EMOTE_HEART_CLOSED              = 9,
                EMOTE_TYMPANIC_TANTRUM          = 10,
                EMOTE_SCRAPBOT                  = 11,

                ACHIEV_MUST_DECONSTRUCT_FASTER  = 21027,

                HEART_VEHICLE_SEAT_NORMAL       = 0,
                HEART_VEHICLE_SEAT_EXPOSED      = 1,

                ACTION_BERSERK                  = 1,
                ACTION_MOVE_CENTER_FROM_R       = 2,
                ACTION_MOVE_CENTER_FROM_L       = 3,
                ACTION_AT_CENTER_FROM_R         = 4,
                ACTION_AT_CENTER_FROM_L         = 5,
                ACTION_GYMNASTICS               = 6,
                ACTION_MOVE_TO_TRASH_L          = 7,
                ACTION_MOVE_TO_TRASH_R          = 8,
                ACTION_SMASH_TRASH_L            = 9,
                ACTION_SMASH_TRASH_R            = 10,
            };

            ObjectGuid heartGUID;
            uint8 heartExposedPct;
            bool heartExposed;
            bool gravityBombCasualty;
            bool healthRecovered;
            bool hardMode;

            void Reset() override
            {
                _Reset();
                instance->DoStopTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEV_MUST_DECONSTRUCT_FASTER);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_AGGRESSIVE);
                DoCast(me, SPELL_STAND);
                hardMode = false;
                heartExposed = false;
                healthRecovered = false;
                gravityBombCasualty = false;
                heartExposedPct = 75;
                heartGUID.Clear();
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_CENTER_FROM_L), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_HARD_MODE:
                        return uint32(hardMode);
                    case DATA_HEALTH_RECOVERED:
                        return uint32(healthRecovered);
                    case DATA_GRAVITY_BOMB_CASUALTY:
                        return uint32(gravityBombCasualty);
                }

                return 0;
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_ENTER_HARD_MODE:
                        {
                            hardMode = true;
                            me->SetFullHealth();
                            me->AddLootMode(LOOT_MODE_HARD_MODE_1);
                            DoCast(me, RAID_MODE(SPELL_HEARTBREAK_10, SPELL_HEARTBREAK_25), true);
                            DoCast(me, SPELL_STAND);

                            events.Reset();
                            events.ScheduleEvent(EVENT_ENTER_HARD_MODE, 3000);
                        }
                        break;
                    case ACTION_GRAVITY_BOMB_CASUALTY:
                        gravityBombCasualty = true;
                        break;
                    case ACTION_BERSERK:
                        Talk(SAY_BERSERK);
                        DoCast(me, SPELL_ENRAGE);
                        break;
                    case ACTION_SCRAP_REPAIR:
                        Talk(EMOTE_SCRAPBOT);
                        healthRecovered = true;
                        break;
                    case ACTION_TOYS_SUMMONED:
                        Talk(SAY_SUMMON);
                        break;
                    case ACTION_MOVE_CENTER_FROM_L:
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                        me->GetMotionMaster()->MoveSplinePath(1, false, true, 0.f, false, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_CENTER_FROM_L), me->m_Events.CalculateTime(me->GetSplineDuration() - 250), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_MOVE_CENTER_FROM_R:
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                        me->GetMotionMaster()->MoveSplinePath(3, false, true, 0.f, false, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_CENTER_FROM_R), me->m_Events.CalculateTime(me->GetSplineDuration() - 250), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_AT_CENTER_FROM_L:
                        {
                            if (urand(0, 3))
                            {
                                me->GetMotionMaster()->MoveSplinePath(4, false, true, 0.f, false, false);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SMASH_TRASH_R), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000), true, DEFAULT_BASIC_EVENT_ID);
                            }
                            else
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_GYMNASTICS), me->m_Events.CalculateTime(500), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_AT_CENTER_FROM_R:
                        {
                            if (urand(0, 3))
                            {
                                me->GetMotionMaster()->MoveSplinePath(2, false, true, 0.f, false, false);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SMASH_TRASH_L), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000), true, DEFAULT_BASIC_EVENT_ID);
                            }
                            else
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_GYMNASTICS), me->m_Events.CalculateTime(500), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_GYMNASTICS:
                        me->SetFacingTo(3.176f);
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_DANCE);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, RAND(ACTION_MOVE_TO_TRASH_R, ACTION_MOVE_TO_TRASH_L)), me->m_Events.CalculateTime(30000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_MOVE_TO_TRASH_L:
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                        me->GetMotionMaster()->MoveSplinePath(2, false, true, 0.f, false, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SMASH_TRASH_L), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_MOVE_TO_TRASH_R:
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                        me->GetMotionMaster()->MoveSplinePath(4, false, true, 0.f, false, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SMASH_TRASH_R), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_SMASH_TRASH_L:
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_SPELL_CHANNEL_OMNI);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_CENTER_FROM_L), me->m_Events.CalculateTime(urand(10000, 15000)), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_SMASH_TRASH_R:
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_SPELL_CHANNEL_OMNI);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_CENTER_FROM_R), me->m_Events.CalculateTime(urand(10000, 15000)), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                }
            }

            void EnterCombat(Unit* who) override
            {
                Talk(SAY_AGGRO);
                _EnterCombat();
                events.ScheduleEvent(EVENT_GRAVITY_BOMB, 10000);
                events.ScheduleEvent(EVENT_SEARING_LIGHT, 20000);
                events.ScheduleEvent(EVENT_TYMPANIC_TANTRUM, 60000);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BERSERK), me->m_Events.CalculateTime(600000), true, DEFAULT_BASIC_EVENT_ID);
                instance->DoStartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEV_MUST_DECONSTRUCT_FASTER);
                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);

                if (Creature* heart = me->SummonCreature(NPC_XT002_HEART, *me, TEMPSUMMON_CORPSE_DESPAWN, 2000))
                {
                    heartGUID = heart->GetGUID();
                    heart->SetVisible(false);
                    heart->CastSpell(me, 63852, false);
                }

                for (uint8 i = 0; i < 2; ++i)
                {
                    std::list<Creature*> creatures;

                    CellCoord pair(Trinity::ComputeCellCoord(TrashPos[i][0], TrashPos[i][1]));
                    Cell cell(pair);
                    cell.SetNoCreate();

                    Trinity::AllFriendlyCreaturesInGrid creature_check(me, true);
                    Trinity::CreatureListSearcher<Trinity::AllFriendlyCreaturesInGrid> creature_searcher(me, creatures, creature_check);

                    Trinity::VisitCell(cell, pair, Trinity::makeGridVisitor(creature_searcher), *(me->GetMap()), *me, 50.f);

                    for (auto creature : creatures)
                        if (!creature->IsInCombat() && creature->GetExactDist2dSq(TrashPos[i][0], TrashPos[i][1]) < 900.f)
                            creature->SetInCombatWithZone();
                }
            }

            void KilledUnit(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_SLAY);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (heartExposedPct && !hardMode && !heartExposed && me->HealthBelowPctDamaged(heartExposedPct, damage))
                {
                    heartExposed = true;
                    heartExposedPct -= 25;

                    Talk(SAY_HEART_OPENED);
                    Talk(EMOTE_HEART_OPENED);

                    me->StopMoving();
                    me->AttackStop();
                    me->SetReactState(REACT_PASSIVE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                    DoCast(me, SPELL_SUBMERGE);

                    if (Unit* heart = ObjectAccessor::GetCreature(*me, heartGUID))
                    {
                        heart->SetVisible(true);
                        heart->ChangeSeat(HEART_VEHICLE_SEAT_EXPOSED, true);
                    }

                    events.Reset();
                    events.ScheduleEvent(EVENT_EXPOSE_HEART, 4000);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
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
                        case EVENT_SEARING_LIGHT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                    DoCast(target, SPELL_SEARING_LIGHT);

                                events.ScheduleEvent(EVENT_SEARING_LIGHT, 20000);
                            }
                            break;
                        case EVENT_GRAVITY_BOMB:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                    DoCast(target, RAID_MODE(SPELL_GRAVITY_BOMB_10, SPELL_GRAVITY_BOMB_25));

                                events.ScheduleEvent(EVENT_GRAVITY_BOMB, 20000);
                            }
                            break;
                        case EVENT_TYMPANIC_TANTRUM:
                            Talk(SAY_TYMPANIC_TANTRUM);
                            Talk(EMOTE_TYMPANIC_TANTRUM);
                            DoCast(SPELL_TYMPANIC_TANTRUM);
                            events.ScheduleEvent(EVENT_TYMPANIC_TANTRUM, 60000);
                            break;
                        case EVENT_EXPOSE_HEART:
                            {
                                if (Unit* heart = ObjectAccessor::GetCreature(*me, heartGUID))
                                {
                                    heart->CastSpell(me, SPELL_HEART_LIGHTNING_TETHER, false);
                                    heart->CastSpell(heart, SPELL_HEART_OVERLOAD, false);
                                    heart->CastSpell(heart, SPELL_HEART_HEAL_TO_FULL, true);
                                    heart->CastSpell(heart, SPELL_EXPOSED_HEART, false);
                                    heart->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                                    heart->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_UNK_29);
                                }

                                events.ScheduleEvent(EVENT_DISPOSE_HEART_BEGIN, 30000);
                            }
                            break;
                        case EVENT_DISPOSE_HEART_BEGIN:
                            {
                                if (Unit* heart = ObjectAccessor::GetCreature(*me, heartGUID))
                                {
                                    heart->ChangeSeat(HEART_VEHICLE_SEAT_NORMAL, false);
                                    heart->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                                    heart->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_UNK_29);
                                    heart->RemoveAurasDueToSpell(SPELL_EXPOSED_HEART);
                                    uint32 m_transferHealth = (heart->GetMaxHealth() - heart->GetHealth());
                                    me->ModifyHealth(-((int32)m_transferHealth));
                                }

                                Talk(SAY_HEART_CLOSED);
                                Talk(EMOTE_HEART_CLOSED);
                                events.ScheduleEvent(EVENT_DISPOSE_HEART_DONE, 3000);
                            }
                            break;
                        case EVENT_DISPOSE_HEART_DONE:
                            {
                                if (Unit* heart = ObjectAccessor::GetCreature(*me, heartGUID))
                                    heart->SetVisible(false);

                                heartExposed = false;
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                                me->SetReactState(REACT_AGGRESSIVE);
                                DoCast(me, SPELL_STAND);

                                events.Reset();
                                events.ScheduleEvent(EVENT_SEARING_LIGHT, 10000);
                                events.ScheduleEvent(EVENT_GRAVITY_BOMB, 20000);
                                events.ScheduleEvent(EVENT_TYMPANIC_TANTRUM, urand(32000, 36000));
                            }
                            break;
                        case EVENT_ENTER_HARD_MODE:
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                            me->SetReactState(REACT_AGGRESSIVE);
                            events.ScheduleEvent(EVENT_SEARING_LIGHT, 10000);
                            events.ScheduleEvent(EVENT_GRAVITY_BOMB, 20000);
                            events.ScheduleEvent(EVENT_TYMPANIC_TANTRUM, urand(32000, 36000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_xt002_heart : public CreatureScript
{
    public:
        npc_xt002_heart() : CreatureScript("npc_xt002_heart") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
            }

            void JustDied(Unit* /*killer*/) override
            {
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    summoner->GetAI()->DoAction(ACTION_ENTER_HARD_MODE);
            }
        };
};

class npc_xt002_scrapbot : public CreatureScript
{
    public:
        npc_xt002_scrapbot() : CreatureScript("npc_xt002_scrapbot") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_CHECK_DISTANCE_TO_XT  = 1,

                SPELL_SCRAPBOT_RIDE_VEHICLE = 47020,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
            }

            void IsSummonedBy(Unit* summoner) override
            {
                me->GetMotionMaster()->MoveFollow(summoner, 0.0f, 0.0f, MOTION_SLOT_ACTIVE, 0, true, 5.f);
                events.ScheduleEvent(EVENT_CHECK_DISTANCE_TO_XT, 0);
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_CHECK_DISTANCE_TO_XT)
                {
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    {
                        if (me->IsWithinMeleeRange(summoner))
                        {
                            me->StopMovingAndDisableMovementGenerators();

                            if (Vehicle* vehicle = summoner->GetVehicleKit())
                                if (vehicle->HasEmptySeat(0))
                                    DoCast(summoner, SPELL_SCRAPBOT_RIDE_VEHICLE);

                            summoner->CastSpell(me, 62832, false);
                            me->DespawnOrUnsummon(1000);
                            return;
                        }
                    }

                    events.ScheduleEvent(EVENT_CHECK_DISTANCE_TO_XT, 250);
                }
            }
        };
};

class npc_xt002_boombot : public CreatureScript
{
    public:
        npc_xt002_boombot() : CreatureScript("npc_xt002_boombot") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        enum
        {
            SPELL_BOOM          = 62834,
        };

        class BoomEvent : public BasicEvent
        {
            public:
                BoomEvent(Creature* me) : _me(me) { }

                bool Execute(uint64 /*time*/, uint32 /*diff*/)
                {
                    // This hack is here because we suspect our implementation of spell effect execution on targets
                    // is done in the wrong order. We suspect that EFFECT_0 needs to be applied on all targets,
                    // then EFFECT_1, etc - instead of applying each effect on target1, then target2, etc.
                    // The above situation causes the visual for this spell to be bugged, so we remove the instakill
                    // effect and implement a script hack for that.

                    _me->CastSpell(_me, SPELL_BOOM, false);
                    return true;
                }

            private:
                Creature* _me;
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_CHASE_VICTIM = 1,
                SPELL_AURA_BOOMBOT = 65032,
            };

            EventMap events;
            ObjectGuid targetGUID;
            bool boomed;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset() override
            {
                boomed = false;
                DoCast(SPELL_AURA_BOOMBOT);
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                events.ScheduleEvent(EVENT_CHASE_VICTIM, 0);
            }

            void Boom()
            {
                boomed = true; // Prevent recursive calls
                events.Reset();

                WorldPacket data(SMSG_SPELLINSTAKILLLOG, 8 + 8 + 4);
                data << uint64(me->GetGUID());
                data << uint64(me->GetGUID());
                data << uint32(SPELL_BOOM);
                me->SendMessageToSet(&data, false);

                me->DealDamage(me, me->GetHealth(), NULL, NODAMAGE, SPELL_SCHOOL_MASK_NORMAL, NULL, false);

                // Visual only seems to work if the instant kill event is delayed or the spell itself is delayed
                // Casting done from player and caster source has the same targetinfo flags,
                // so that can't be the issue
                // See BoomEvent class
                // Schedule 1s delayed
                me->m_Events.AddEvent(new BoomEvent(me), me->m_Events.CalculateTime(50));
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!boomed && damage >= (me->GetHealth() - me->GetMaxHealth() * 0.5f))
                {
                    damage = 0;
                    Boom();
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_CHASE_VICTIM)
                {
                    Unit* victim = ObjectAccessor::GetPlayer(*me, targetGUID);

                    if (!victim || !victim->IsAlive())
                    {
                        victim = SelectTarget(SELECT_TARGET_NEAREST, 0, 0.f, true);

                        if (victim)
                        {
                            targetGUID = victim->GetGUID();
                            me->GetMotionMaster()->MoveFollow(victim, 0.0f, 0.0f, MOTION_SLOT_ACTIVE, 0, true, 5.f);
                        }
                    }

                    if (!victim || !me->IsWithinMeleeRange(victim))
                        victim = SelectTarget(SELECT_TARGET_NEAREST, 0, 0.f, true);

                    if (victim && me->IsWithinMeleeRange(victim))
                    {
                        me->StopMovingAndDisableMovementGenerators();
                        Boom();
                        return;
                    }

                    events.ScheduleEvent(EVENT_CHASE_VICTIM, 250);
                }
            }
        };
};

class npc_xt002_pummeller : public CreatureScript
{
    public:
        npc_xt002_pummeller() : CreatureScript("npc_xt002_pummeller") { }
        
    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_ARCING_SMASH  = 1,
                EVENT_TRAMPLE       = 2,
                EVENT_UPPERCUT      = 3,

                SPELL_ARCING_SMASH  = 8374,
                SPELL_TRAMPLE       = 5568,
                SPELL_UPPERCUT      = 10966,
            };

            EventMap events;
            InstanceScript* instance;

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_UPPERCUT, 17000);
                events.ScheduleEvent(EVENT_TRAMPLE, 22000);
                events.ScheduleEvent(EVENT_ARCING_SMASH, 27000);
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
                        case EVENT_UPPERCUT:
                            DoCastVictim(SPELL_UPPERCUT);
                            events.ScheduleEvent(EVENT_UPPERCUT, 17000);
                            break;
                        case EVENT_TRAMPLE:
                            DoCastVictim(SPELL_TRAMPLE);
                            events.ScheduleEvent(EVENT_TRAMPLE, 22000);
                            break;
                        case EVENT_ARCING_SMASH:
                            DoCastVictim(SPELL_ARCING_SMASH);
                            events.ScheduleEvent(EVENT_ARCING_SMASH, 27000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_xt002_life_spark : public CreatureScript
{
    public:
        npc_xt002_life_spark() : CreatureScript("npc_xt002_life_spark") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SPELL_STATIC_CHARGED    = 64227,
                SPELL_SHOCK             = 64230,

                EVENT_SHOCK             = 1,
            };

            EventMap events;

            void InitializeAI() override
            {
                ASSERT(me->IsSummon());
            }

            void Reset() override
            {
                events.Reset();
                DoCast(me, SPELL_STATIC_CHARGED);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_SHOCK, 0);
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

                if (events.ExecuteEvent() == EVENT_SHOCK)
                {
                    DoCastVictim(SPELL_SHOCK);
                    events.ScheduleEvent(EVENT_SHOCK, 2000);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_xt002_void_zone : public CreatureScript
{
    public:
        npc_xt002_void_zone() : CreatureScript("npc_xt002_void_zone") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SPELL_CONSUMPTION = 64208,

                EVENT_CONSUMPTION = 1,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                events.ScheduleEvent(EVENT_CONSUMPTION, 0);
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_CONSUMPTION)
                {
                    me->CastCustomSpell(SPELL_CONSUMPTION, SPELLVALUE_BASE_POINT0, Is25ManRaid() ? 7500 : 5000, (Unit*)NULL, false);
                    events.ScheduleEvent(EVENT_CONSUMPTION, 1000);
                }
            }
        };
};

class spell_xt002_searing_light_spawn_life_spark : public SpellScriptLoader
{
    public:
        spell_xt002_searing_light_spawn_life_spark() : SpellScriptLoader("spell_xt002_searing_light_spawn_life_spark") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_SUMMON_LIFE_SPARK = 64210,
                SPELL_HEARTBREAK_10     = 65737,
                SPELL_HEARTBREAK_25     = 64193,
            };

            void OnRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                Unit* target = GetTarget();
                Unit* caster = GetCaster();

                if (target && caster)
                {
                    uint32 spellEntry = caster->GetMap()->GetDifficulty() == RAID_DIFFICULTY_10MAN_NORMAL ? SPELL_HEARTBREAK_10 : SPELL_HEARTBREAK_25;

                    if (caster->HasAura(spellEntry) && caster->IsInCombat())
                        caster->CastSpell(target, SPELL_SUMMON_LIFE_SPARK, true);
                }
            }

            void Register() override
            {
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_xt002_gravity_bomb_aura : public SpellScriptLoader
{
    public:
        spell_xt002_gravity_bomb_aura() : SpellScriptLoader("spell_xt002_gravity_bomb_aura") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_SUMMON_VOID_ZONE  = 64203,
                SPELL_HEARTBREAK_10     = 65737,
                SPELL_HEARTBREAK_25     = 64193,
            };

            void OnRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                Unit* target = GetTarget();
                Unit* caster = GetCaster();

                if (target && caster)
                {
                    uint32 spellEntry = caster->GetMap()->GetDifficulty() == RAID_DIFFICULTY_10MAN_NORMAL ? SPELL_HEARTBREAK_10 : SPELL_HEARTBREAK_25;

                    if (caster->HasAura(spellEntry) && caster->IsInCombat())
                        caster->CastSpell(target, SPELL_SUMMON_VOID_ZONE, true);
                }
            }

            void OnPeriodic(AuraEffect const* aurEff)
            {
                Unit* caster = GetCaster();
                Unit* target = GetTarget();

                if (target && caster && aurEff->GetAmount() >= int32(target->GetHealth()) && caster->IsAIEnabled())
                    caster->GetAI()->DoAction(ACTION_GRAVITY_BOMB_CASUALTY);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::OnPeriodic, EFFECT_2, SPELL_AURA_PERIODIC_DAMAGE);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_xt002_gravity_bomb_damage : public SpellScriptLoader
{
    public:
        spell_xt002_gravity_bomb_damage() : SpellScriptLoader("spell_xt002_gravity_bomb_damage") { }
        
    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex /*eff*/)
            {
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (target && caster && GetHitDamage() >= int32(target->GetHealth()) && caster->IsAIEnabled())
                    caster->GetAI()->DoAction(ACTION_GRAVITY_BOMB_CASUALTY);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_xt002_heart_overload_trigger : public SpellScriptLoader
{
    public:
        spell_xt002_heart_overload_trigger() : SpellScriptLoader("spell_xt002_heart_overload_trigger") { }
        
    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_ENERGY_ORB = 62790,
            };

            class DistanceCheck
            {
                public:
                    DistanceCheck(Unit* caster)
                        : m_caster(caster)
                    { }

                    bool operator()(WorldObject* target)
                    {
                        return m_caster->GetExactDistSq(target) < 900.f;
                    }

                private:
                    Unit* m_caster;
            };

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    targets.remove_if(DistanceCheck(caster));
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, SPELL_ENERGY_ORB, true);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_xt002_heart_energy_orb : public SpellScriptLoader
{
    public:
        spell_xt002_heart_energy_orb() : SpellScriptLoader("spell_xt002_heart_energy_orb") { }
        
    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_RECHARGE_PUMMELER = 62831,
                SPELL_RECHARGE_SCRAPBOT = 62828,
                SPELL_RECHARGE_BOOMBOT  = 62835,
            };

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    if (InstanceScript* instance = caster->GetInstanceScript())
                    {
                        if (urand(0, 1))
                        {
                            for (uint8 i = 0; i < 5; ++i)
                                target->CastSpell(target, SPELL_RECHARGE_SCRAPBOT, true, NULL, NULL, instance->GetGuidData(BOSS_XT002));

                            target->CastSpell(target, SPELL_RECHARGE_BOOMBOT, true, NULL, NULL, instance->GetGuidData(BOSS_XT002));
                        }
                        else
                            target->CastSpell(target, SPELL_RECHARGE_PUMMELER, true, NULL, NULL, instance->GetGuidData(BOSS_XT002));

                        if (Creature* base = caster->GetVehicleCreatureBase())
                            base->AI()->DoAction(ACTION_TOYS_SUMMONED);
                    }
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_2, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_xt002_submerged : public SpellScriptLoader
{
    public:
        spell_xt002_submerged() : SpellScriptLoader("spell_xt002_submerged") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Creature* target = GetHitCreature())
                    target->SetByteValue(UNIT_FIELD_BYTES_1, 0, UNIT_STAND_STATE_SUBMERGED);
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

class spell_xt002_tympanic_tantrum : public SpellScriptLoader
{
    public:
        spell_xt002_tympanic_tantrum() : SpellScriptLoader("spell_xt002_tympanic_tantrum") { }
        
    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleDamage(SpellEffIndex effIndex)
            {
                if (Unit* target = GetHitUnit())
                {
                    uint32 damagePct = GetSpellInfo()->Effects[effIndex].CalcValue();
                    SetHitDamage(target->CountPctFromMaxHealth(damagePct));
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class achievement_nerf_engineering : public AchievementCriteriaScript
{
    public:
        achievement_nerf_engineering() : AchievementCriteriaScript("achievement_nerf_engineering") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            if (!target || !target->GetAI())
                return false;

            return !(target->GetAI()->GetData(DATA_HEALTH_RECOVERED));
        }
};

class achievement_heartbreaker : public AchievementCriteriaScript
{
    public:
        achievement_heartbreaker() : AchievementCriteriaScript("achievement_heartbreaker") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            if (!target || !target->GetAI())
                return false;

            return target->GetAI()->GetData(DATA_HARD_MODE) != 0;
        }
};

class achievement_nerf_gravity_bombs : public AchievementCriteriaScript
{
    public:
        achievement_nerf_gravity_bombs() : AchievementCriteriaScript("achievement_nerf_gravity_bombs") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            if (!target || !target->GetAI())
                return false;

            return !(target->GetAI()->GetData(DATA_GRAVITY_BOMB_CASUALTY));
        }
};

void AddSC_boss_xt002()
{
    new boss_xt002();
    new npc_xt002_heart();
    new npc_xt002_scrapbot();
    new npc_xt002_pummeller();
    new npc_xt002_boombot();
    new npc_xt002_life_spark();
    new npc_xt002_void_zone();

    new achievement_nerf_engineering();
    new achievement_heartbreaker();
    new achievement_nerf_gravity_bombs();

    new spell_xt002_searing_light_spawn_life_spark();
    new spell_xt002_gravity_bomb_aura();
    new spell_xt002_gravity_bomb_damage();
    new spell_xt002_heart_overload_trigger();
    new spell_xt002_heart_energy_orb();
    new spell_xt002_submerged();
    new spell_xt002_tympanic_tantrum();

}

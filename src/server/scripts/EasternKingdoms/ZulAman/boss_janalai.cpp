/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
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
#include "ScriptedSmoothEscortAI.h"
#include "zulaman.h"

enum
{
    TYPE_EGG_SIDE               = 1,
    TYPE_RIGHT_SIDE_EGGS_COUNT  = 2,
    TYPE_LEFT_SIDE_EGGS_COUNT   = 3,

    SIDE_RIGHT                  = 1,
    SIDE_LEFT                   = 2,

    ACTION_HATCH_EGG            = -1,
};

const Position FireWall[4] =
{
    { -33.4373f, 1177.73f, 18.7947f, 4.6600f },
    { -10.2896f, 1149.98f, 18.7947f, 3.1415f },
    { -53.6238f, 1150.03f, 18.7886f, 0.0000f },
    { -33.8969f, 1122.81f, 18.7948f, 1.5882f },
};

const Position EggSP[36] =
{
    // Right side
    { -31.6647f, 1081.88f, 18.7948f, 6.17846f },
    { -28.4201f, 1082.09f, 18.7948f, 4.01426f },
    { -30.5147f, 1084.72f, 18.7948f, 1.79769f },
    { -26.5745f, 1084.44f, 18.7948f, 2.79253f },
    { -36.2434f, 1088.15f, 18.7948f, 1.72788f },
    { -31.0391f, 1088.33f, 18.7948f, 2.70526f },
    { -33.6638f, 1087.02f, 18.7948f, 0.95993f },
    { -42.8135f, 1085.94f, 18.7948f, 2.04204f },
    { -35.0347f, 1084.92f, 18.7948f, 5.21853f },
    { -41.1770f, 1084.59f, 18.7948f, 1.06465f },
    { -38.8813f, 1084.20f, 18.7948f, 0.57595f },
    { -38.2802f, 1088.14f, 18.7948f, 1.27409f },
    { -40.7069f, 1088.51f, 18.7948f, 0.01745f },
    { -33.5926f, 1090.16f, 18.7948f, 5.13127f },
    { -29.1757f, 1090.27f, 18.7948f, 0.68067f },
    { -40.0005f, 1090.55f, 18.7948f, 1.11701f },
    { -39.7956f, 1081.47f, 18.7948f, 2.74017f },
    { -34.0568f, 1082.02f, 18.7947f, 2.67035f },
    // Left side
    { -29.7244f, 1208.43f, 18.7947f, 4.93928f },
    { -39.3636f, 1209.73f, 18.7947f, 0.59341f },
    { -33.1212f, 1209.77f, 18.7947f, 2.77507f },
    { -36.4398f, 1209.93f, 18.7947f, 0.33161f },
    { -29.8651f, 1211.38f, 18.7947f, 2.94961f },
    { -37.3368f, 1212.53f, 18.7947f, 0.31415f },
    { -34.0586f, 1207.23f, 18.7947f, 4.60767f },
    { -38.9577f, 1207.25f, 18.7947f, 4.06662f },
    { -28.0851f, 1214.22f, 18.7947f, 3.38594f },
    { -27.0043f, 1211.99f, 18.7947f, 3.94444f },
    { -34.4183f, 1213.35f, 18.7947f, 2.26893f },
    { -32.7619f, 1215.33f, 18.7947f, 2.80998f },
    { -39.7272f, 1216.09f, 18.7947f, 5.58505f },
    { -30.4305f, 1216.39f, 18.7947f, 4.90438f },
    { -36.2872f, 1218.10f, 18.7947f, 0.03490f },
    { -38.5764f, 1218.68f, 18.7947f, 4.97419f },
    { -32.0784f, 1218.55f, 18.7947f, 5.65487f },
    { -28.0705f, 1216.81f, 18.7947f, 1.39626f },
};

const float HatcherWP[8][3] =
{
    // Right side
    { -72.3241f, 1145.23f, 5.61372f },
    { -55.4872f, 1146.25f, 18.7053f },
    { -34.1469f, 1128.85f, 18.7113f },
    { -34.2541f, 1092.35f, 18.7113f },
    // Left side
    { -72.2308f, 1155.41f, 5.61476f },
    { -54.3955f, 1154.01f, 18.7053f },
    { -33.0997f, 1173.61f, 18.7098f },
    { -33.3827f, 1206.27f, 18.7098f },
};

const float RoomCenter[2] = {-34.6677f, 1149.56f};

class boss_janalai : public CreatureScript
{
    public:
        boss_janalai() : CreatureScript("boss_janalai") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_JANALAI_EVENT) { }

            enum
            {
                // Jan'alai
                EVENT_FIRE_BOMBS_BEGIN              = 1,
                EVENT_TELEPORT_PLAYERS              = 2,
                EVENT_FIRE_BOMBS_SPAWN              = 3,
                EVENT_FIRE_BOMBS_RETURN_TO_FIGHT    = 4,
                EVENT_FIRE_BOMBS_BOOM               = 5,
                EVENT_FLAME_BREATH                  = 6,
                EVENT_RETURN_TO_FIGHT               = 7,
                EVENT_SUMMON_HATCHER                = 8,
                EVENT_CHECK_ROOM_POSITION           = 9,

                JANALAI_YELL_START                  = 0,
                JANALAI_YELL_SUMMON_HATCHER         = 1,
                JANALAI_YELL_BOMBS                  = 2,
                JANALAI_YELL_HATCHLING              = 3,
                JANALAI_EMOTE_FRENZY                = 4,
                JANALAI_YELL_KILL_PLAYER            = 5,
            };

            ObjectGuid fireWallGUID[4];
            ObjectGuid fireWallGoGUID[4];
            uint8 rightSideeggsToHatchCount;
            uint8 leftSideeggsToHatchCount;
            bool Hatchlings;
            bool Frenzy;

            void InitializeAI()
            {
                memset(&fireWallGUID, 0, sizeof(fireWallGUID));
                memset(&fireWallGoGUID, 0, sizeof(fireWallGoGUID));
                Reset();

                for (int i = 0; i < 4; ++i)
                    if (Creature* fireWall = me->SummonCreature(21252, FireWall[i]))
                        fireWallGUID[i] = fireWall->GetGUID();
            }

            void Reset()
            {
                _Reset();
                Hatchlings = false;
                Frenzy = false;
                DespawnWall();

                for (int i = 0; i < 20; ++i)
                    if (Creature* egg = me->SummonCreature(23817, EggSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000))
                        if (egg->IsAIEnabled())
                            egg->AI()->SetData(TYPE_EGG_SIDE, SIDE_RIGHT);

                for (int i = 20; i < 36; ++i)
                    if (Creature* egg = me->SummonCreature(23817, EggSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000))
                        if (egg->IsAIEnabled())
                            egg->AI()->SetData(TYPE_EGG_SIDE, SIDE_LEFT);
            }

            void JustReachedHome() override
            {
                me->SetReactState(REACT_AGGRESSIVE);
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/)
            {
                if (summoned->GetEntry() == 23817 && summoned->IsAIEnabled())
                {
                    switch (summoned->GetAI()->GetData(TYPE_EGG_SIDE))
                    {
                        case SIDE_RIGHT:
                            {
                                if (rightSideeggsToHatchCount)
                                    --rightSideeggsToHatchCount;
                            }
                            break;
                        case SIDE_LEFT:
                            {
                                if (leftSideeggsToHatchCount)
                                    --leftSideeggsToHatchCount;
                            }
                            break;
                    }
                }
            }

            void DespawnWall()
            {
                for (int i = 0; i < 4; ++i)
                {
                    if (GameObject* go = ObjectAccessor::GetGameObject(*me, fireWallGoGUID[i]))
                    {
                        go->Delete();
                        fireWallGoGUID[i].Clear();
                    }
                }
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 23920:
                        me->CastSpell(summoned, 42628, true);
                        break;
                    case 23818:
                        {
                            if (SmoothEscortAI* escort = dynamic_cast<SmoothEscortAI*>(summoned->GetAI()))
                            {
                                for (int i = 0; i < 4; ++i)
                                    escort->AddWaypoint(i, HatcherWP[i][0], HatcherWP[i][1], HatcherWP[i][2]);

                                escort->AddWaypoint(4, HatcherWP[7][0], HatcherWP[7][1], HatcherWP[7][2]);
                                escort->Start(true);
                                escort->SetData(TYPE_EGG_SIDE, SIDE_RIGHT);
                            }
                        }
                        break;
                    case 24504:
                        {
                            if (SmoothEscortAI* escort = dynamic_cast<SmoothEscortAI*>(summoned->GetAI()))
                            {
                                for (int i = 4; i < 8; ++i)
                                    escort->AddWaypoint(i - 4, HatcherWP[i][0], HatcherWP[i][1], HatcherWP[i][2]);

                                escort->AddWaypoint(4, HatcherWP[3][0], HatcherWP[3][1], HatcherWP[3][2]);
                                escort->Start(true);
                                escort->SetData(TYPE_EGG_SIDE, SIDE_LEFT);
                            }
                        }
                        break;
                    case 21252:
                        return;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case TYPE_RIGHT_SIDE_EGGS_COUNT:
                        return rightSideeggsToHatchCount;
                    case TYPE_LEFT_SIDE_EGGS_COUNT:
                        return leftSideeggsToHatchCount;
                }

                return 0;
            }

            void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {

                if (!Hatchlings && me->GetHealthPct() <= 35.0f)
                {
                    Hatchlings = true;
                    Talk(JANALAI_YELL_HATCHLING);
                    me->CastSpell((Unit*)NULL, 43144, false);
                }

                if (!Frenzy && me->GetHealthPct() <= 20.0f)
                {
                    Frenzy = true;
                    Talk(JANALAI_EMOTE_FRENZY);
                    me->CastSpell((Unit*)NULL, 44779, false);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(JANALAI_YELL_START);
                events.ScheduleEvent(EVENT_CHECK_ROOM_POSITION, 500);
                events.ScheduleEvent(EVENT_FLAME_BREATH, urand(3000, 7000));
                events.ScheduleEvent(EVENT_SUMMON_HATCHER, urand(7000, 14000));
                events.ScheduleEvent(EVENT_FIRE_BOMBS_BEGIN, urand(14000, 21000));
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(JANALAI_YELL_KILL_PLAYER);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                DespawnWall();
            }

            void UpdateAI(uint32 diff)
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
                        case EVENT_FIRE_BOMBS_BEGIN:
                            {
                                for (int i = 0; i < 4; ++i)
                                    if (Creature* summoned = ObjectAccessor::GetCreature(*me, fireWallGUID[i]))
                                        if (summoned->GetEntry() == 21252)
                                            summoned->CastSpell(summoned, 43113, false);

                                for (int i = 0; i < 4; ++i)
                                    if (GameObject* go = me->SummonGameObject(207997, FireWall[i].GetPositionX(), FireWall[i].GetPositionY(), FireWall[i].GetPositionZ(), FireWall[i].GetOrientation(), 0, 0, 0, 0, 0))
                                        fireWallGoGUID[i] = go->GetGUID();

                                me->CastSpell(me, 43098, false);
                                me->SetReactState(REACT_PASSIVE);
                                AttackStop();
                                events.ScheduleEvent(EVENT_TELEPORT_PLAYERS, 1000);
                            }
                            break;
                        case EVENT_TELEPORT_PLAYERS:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true))
                                    me->CastSpell(target, 43097, false);

                                me->CastSpell((Unit*)NULL, 43096, false);
                                events.ScheduleEvent(EVENT_FIRE_BOMBS_SPAWN, 2000);
                            }
                            break;
                        case EVENT_FIRE_BOMBS_SPAWN:
                            Talk(JANALAI_YELL_BOMBS);
                            me->CastSpell(me, 42621, false);
                            events.ScheduleEvent(EVENT_FIRE_BOMBS_RETURN_TO_FIGHT, 5000);
                            break;
                        case EVENT_FIRE_BOMBS_RETURN_TO_FIGHT:
                            me->RemoveAura(42621);
                            me->SetReactState(REACT_AGGRESSIVE);
                            events.ScheduleEvent(EVENT_FIRE_BOMBS_BOOM, 3000);
                            break;
                        case EVENT_FIRE_BOMBS_BOOM:
                            {
                                for (SummonList::iterator itr = summons.begin(); itr != summons.end(); )
                                {
                                    if (Creature* summoned = ObjectAccessor::GetCreature(*me, *itr))
                                    {
                                        if (summoned->GetEntry() == 23920)
                                        {
                                            summoned->CastSpell((Unit*)NULL, 42630, false);
                                            summoned->RemoveAura(42629);
                                            itr = summons.erase(itr);
                                            summoned->DespawnOrUnsummon(2000);
                                            continue;
                                        }
                                    }

                                    ++itr;
                                }

                                DespawnWall();
                                events.ScheduleEvent(EVENT_FIRE_BOMBS_BEGIN, urand(30000, 60000));
                            }
                            break;
                        case EVENT_FLAME_BREATH:
                            {
                                me->SetReactState(REACT_PASSIVE);
                                AttackStop();

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true))
                                {
                                    me->StopMoving();
                                    me->SetFacingTo(me->GetAngle(target));
                                    me->CastSpell(me, 97855, false);
                                }

                                events.ScheduleEvent(EVENT_RETURN_TO_FIGHT, 250);
                                events.ScheduleEvent(EVENT_FLAME_BREATH, urand(7000, 21000));
                            }
                            break;
                        case EVENT_RETURN_TO_FIGHT:
                            me->SetReactState(REACT_AGGRESSIVE);
                            break;
                        case EVENT_SUMMON_HATCHER:
                            Talk(JANALAI_YELL_SUMMON_HATCHER);
                            me->CastSpell((Unit*)NULL, 43962, false);
                            me->CastSpell((Unit*)NULL, 45340, false);
                            events.ScheduleEvent(EVENT_SUMMON_HATCHER, urand(50000, 70000));
                            break;
                        case EVENT_CHECK_ROOM_POSITION:
                            {
                                if (me->GetExactDist2dSq(RoomCenter[0], RoomCenter[1]) > 1600.0f)
                                {
                                    ScriptedAI::EnterEvadeMode();
                                    return;
                                }

                                events.ScheduleEvent(EVENT_CHECK_ROOM_POSITION, 1000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_janalai_egg : public CreatureScript
{
    public:
        npc_janalai_egg() : CreatureScript("npc_janalai_egg") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , sideId(0)
            { }

            uint8 sideId;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_HATCH_EGG)
                    me->CastSpell(me, 42493, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_EGG_SIDE)
                    sideId = data;
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == TYPE_EGG_SIDE)
                    return sideId;

                return 0;
            }
        };
};

class npc_janalai_hatcher : public CreatureScript
{
    public:
        npc_janalai_hatcher() : CreatureScript("npc_janalai_hatcher") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public SmoothEscortAI
        {
            creature_script_impl(Creature* creature)
                : SmoothEscortAI(creature)
                , sideId(0)
                , onNextSide(false)
            { }

            enum
            {
                EVENT_HATCH_EGG = 1,
            };

            EventMap events;
            uint8 sideId;
            bool onNextSide;

            void InitializeAI()
            {
                me->SetReactState(REACT_PASSIVE);
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_EGG_SIDE)
                    sideId = data;
            }

            void WaypointReached(uint32 point)
            {
                switch (point)
                {
                    case 3:
                        events.ScheduleEvent(EVENT_HATCH_EGG, 500);
                        SetEscortPaused(true);
                        break;
                    case 4:
                        events.ScheduleEvent(EVENT_HATCH_EGG, 500);
                        break;
                }
            }

            void UpdateAI(uint32 diff)
            {
                SmoothEscortAI::UpdateAI(diff);

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_HATCH_EGG)
                {
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    {
                        if (summoner->IsAIEnabled())
                        {
                            uint8 eggsCount = 0;

                            switch (sideId)
                            {
                                case SIDE_RIGHT:
                                    eggsCount = summoner->GetAI()->GetData(onNextSide ? TYPE_LEFT_SIDE_EGGS_COUNT : TYPE_RIGHT_SIDE_EGGS_COUNT);
                                    break;
                                case SIDE_LEFT:
                                    eggsCount = summoner->GetAI()->GetData(onNextSide ? TYPE_RIGHT_SIDE_EGGS_COUNT : TYPE_LEFT_SIDE_EGGS_COUNT);
                                    break;
                            }

                            if (!eggsCount && !onNextSide)
                            {
                                onNextSide = true;

                                switch (sideId)
                                {
                                    case SIDE_RIGHT:
                                        eggsCount = summoner->GetAI()->GetData(TYPE_LEFT_SIDE_EGGS_COUNT);
                                        break;
                                    case SIDE_LEFT:
                                        eggsCount = summoner->GetAI()->GetData(TYPE_RIGHT_SIDE_EGGS_COUNT);
                                        break;
                                }

                                if (eggsCount)
                                {
                                    SetEscortPaused(false);
                                    return;
                                }
                            }

                            if (!eggsCount)
                                me->DespawnOrUnsummon(5000);
                            else
                            {
                                me->CastSpell((Unit*)NULL, 42471, false);
                                events.ScheduleEvent(EVENT_HATCH_EGG, urand(4000, 8000));
                            }
                        }
                    }
                }
            }
        };
};

class npc_janalai_hatchling : public CreatureScript
{
    public:
        npc_janalai_hatchling() : CreatureScript("npc_janalai_hatchling") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_FLAME_BUFFET = 1,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_FLAME_BUFFET, urand(3000, 7000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_FLAME_BUFFET)
                {
                    if (me->IsSummon())
                        me->CastSpell(me->GetVictim(), 43299, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());

                    events.ScheduleEvent(EVENT_FLAME_BUFFET, urand(7000, 12000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_fire_bomb_periodic : public SpellScriptLoader
{
    public:
        spell_fire_bomb_periodic() : SpellScriptLoader("spell_fire_bomb_periodic") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void OnPeriodic(AuraEffect const* /*aurEff*/)
            {
                if (Unit* caster = GetCaster())
                    caster->CastSpell((Unit*)NULL, 42622 + urand(0, 5), true);
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_summon_all_players : public SpellScriptLoader
{
    public:
        spell_summon_all_players() : SpellScriptLoader("spell_summon_all_players") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void DoTeleport(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    if (caster->GetExactDist(target) >= 10.0f)
                    {
                        float x, y;
                        caster->GetNearPoint2D(x, y, frand(2.0f, 5.0f), caster->GetOrientation() + frand(-M_PI / 4, M_PI / 4));
                        target->NearTeleportTo(x, y, caster->GetPositionZ(), -caster->GetOrientation());
                    }
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::DoTeleport, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_flame_breath : public SpellScriptLoader
{
    public:
        spell_flame_breath() : SpellScriptLoader("spell_flame_breath") { }

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

        public:
            aura_script_impl()
                : dist(0.0f)
            { }

        private:
            float dist;

            void OnPeriodic(AuraEffect const* /*aurEff*/)
            {
                if (Unit* caster = GetCaster())
                {
                    float x, y;
                    caster->GetNearPoint2D(x, y, dist, caster->GetOrientation());
                    caster->CastSpell(x, y, caster->GetPositionZ(), 97497, true);
                    dist += 4.0f;
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::OnPeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_janalai_hatch_egg : public SpellScriptLoader
{
    public:
        spell_janalai_hatch_egg() : SpellScriptLoader("spell_janalai_hatch_egg") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_HATCH_EGG);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_janalai_fire_bomb : public SpellScriptLoader
{
    public:
        spell_janalai_fire_bomb() : SpellScriptLoader("spell_janalai_fire_bomb") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, 42629, false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_janalai()
{
    new boss_janalai();
    new npc_janalai_egg();
    new npc_janalai_hatcher();
    new npc_janalai_hatchling();

    new spell_fire_bomb_periodic();
    new spell_summon_all_players();
    new spell_flame_breath();
    new spell_janalai_hatch_egg();
    new spell_janalai_fire_bomb();
}

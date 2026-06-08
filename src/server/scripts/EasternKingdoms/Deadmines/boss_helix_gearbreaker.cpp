#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "Vehicle.h"
#include "deadmines.h"

enum
{
    ACTION_EXIT_PLAYER      = -1,
    ACTION_OAF_DIED         = -2,
    ACTION_PLAYER_KILLED    = -3,
    ACTION_YELL_NO          = -4,

    NPC_HELIX_CREW_1        = 49136,
    NPC_HELIX_CREW_2        = 49137,
    NPC_HELIX_CREW_3        = 49138,
    NPC_HELIX_CREW_4        = 49139,
};

const Position OafSP = {-299.693f, -514.074f, 51.012f, 0.789456f};

const Position OafSmashStartPos = {-289.869f, -518.859f, 49.5425f, 1.59f};

const Position OafSmashPos = {-289.5868f, -489.5746f, 49.91263f, 1.54f};

const uint32 HelixCrewEntry[4]=
{
    NPC_HELIX_CREW_1,
    NPC_HELIX_CREW_2,
    NPC_HELIX_CREW_3,
    NPC_HELIX_CREW_4,
};

const Position HelixCrewSP[8]=
{
    {-283.843f, -503.369f, 60.512f, 1.90240f},
    {-285.868f, -503.826f, 60.553f, 5.00909f},
    {-292.678f, -503.727f, 60.273f, 4.46804f},
    {-289.831f, -503.406f, 60.363f, 1.81514f},
    {-291.078f, -504.093f, 60.251f, 4.60766f},
    {-294.163f, -503.232f, 60.125f, 1.86750f},
    {-282.263f, -503.833f, 60.602f, 5.20108f},
    {-287.474f, -503.270f, 60.448f, 1.67551f},
};

class boss_helix_gearbreaker : public CreatureScript
{
    public:
        boss_helix_gearbreaker() : CreatureScript("boss_helix_gearbreaker") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_HELIX_GEARBREAKER) { }

            enum
            {
                EVENT_HELIX_RIDE_1                  = 1,
                EVENT_HELIX_RIDE_2                  = 2,
                EVENT_THROW_BOMB                    = 3,
                EVENT_CHECK_VALID_TARGET            = 4,
                EVENT_SUMMON_HELIX_CREW             = 5,
                EVENT_SUMMON_MORE_HELIX_CREW        = 7,
                EVENT_HELIX_RIDE_PLAYER             = 8,
                EVENT_OAF_SMASH                     = 9,

                SPELL_ATTACK_THROWN                 = 88374,
                SPELL_VEHICLE_SWITCH_TO_SEAT_3      = 84225,
                SPELL_HELIX_RIDE                    = 88337,
                SPELL_RIDE_VEHICLE                  = 52391,
                SPELL_EMOTE_TALK                    = 79506,
                SPELL_SUICIDE                       = 51744,
                SPELL_HOLD_THROWN                   = 88373,
                SPELL_RIDE_FACE_TARGETTING          = 88349,
                SPELL_OAF_GRAB_TARGETTING           = 88289,
                SPELL_THROW_BOMB_TARGETTING         = 88268,
                SPELL_FORCE_CAST_EJECT_PASSENGER_1  = 88353,
                SPELL_BERSERK                       = 47008,
                SPELL_OAFGUARD                      = 90546,

                NPC_LUMBERING_OAF                   = 47297,

                HELIX_YELL_DIED                     = 0,
                HELIX_YELL_KILL_PLAYER              = 1,
                HELIX_YELL_OAF_DIED                 = 2,
                HELIX_YELL_BOOM                     = 3,
                HELIX_YELL_OAF_PUSH                 = 4,
                HELIX_YELL_START                    = 5,

                ENCOUNTER_STATE_NONE                = 0x0,
                ENCOUNTER_STATE_HELIX_DIED          = 0X1,
                ENCOUNTER_STATE_OAF_DIED            = 0X2,
            };

            ObjectGuid oafGUID;
            uint8 encounterState;

            void InitializeAI()
            {
                me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
                me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
                oafGUID.Clear();
                Reset();

                if (me->IsAlive())
                    JustReachedHome();
            }

            void Reset()
            {
                if (Creature* oaf = Unit::GetCreature(*me, oafGUID))
                {
                    oafGUID.Clear();
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, oaf);
                }

                _Reset();
                encounterState = ENCOUNTER_STATE_NONE;
                me->CastSpell(me, SPELL_OAFGUARD, false);
                me->SetReactState(REACT_AGGRESSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                instance->DoRemoveAurasDueToSpellOnPlayers(88337);
            }

            void AddEncounterState(uint32 state)
            {
                encounterState |= state;
            }

            bool HasEncounterState(const uint32 state) const
            {
                return (encounterState & state);
            }

            void JustReachedHome()
            {
                if (Creature* oaf = me->SummonCreature(NPC_LUMBERING_OAF, OafSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60000))
                {
                    oafGUID = oaf->GetGUID();
                    me->CastSpell(oaf, SPELL_RIDE_VEHICLE, true);
                }
            }

            void EnterEvadeMode()
            {
                me->ExitVehicle();
                BossAI::EnterEvadeMode();
            }

            void WillEnterVehicle(Unit* vehicle, Position& enterPos, int8 /*seatId*/)
            {
                if (vehicle->GetTypeId() == TYPEID_PLAYER)
                {
                    Position offset = {0.0f, 0.0f, 0.0f, M_PI};
                    me->m_movementInfo.transport.pos.RelocateOffset(offset);
                    enterPos.RelocateOffset(offset);
                }
            }

            void JustSummoned(Creature* summoned)
            {
                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_EXIT_PLAYER:
                        {
                            if (HasEncounterState(ENCOUNTER_STATE_OAF_DIED))
                            {
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                events.ScheduleEvent(EVENT_HELIX_RIDE_PLAYER, 1000);
                            }
                            else
                            {
                                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                events.ScheduleEvent(EVENT_OAF_SMASH, urand(10000, 20000));

                                if (Creature* oaf = Unit::GetCreature(*me, oafGUID))
                                    if (oaf->IsAlive())
                                        me->CastSpell(oaf, SPELL_RIDE_VEHICLE, true);
                            }
                        }
                        break;
                    case ACTION_OAF_DIED:
                        {
                            AddEncounterState(ENCOUNTER_STATE_OAF_DIED);
                            Talk(HELIX_YELL_OAF_DIED);
                            me->CastSpell(me, SPELL_EMOTE_TALK, true);
                            me->RemoveAura(SPELL_OAFGUARD);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            events.Reset();
                            events.ScheduleEvent(EVENT_HELIX_RIDE_PLAYER, 1500);
                            events.ScheduleEvent(EVENT_THROW_BOMB, urand(2000, 7000));
                            events.ScheduleEvent(EVENT_CHECK_VALID_TARGET, 1000);

                            if (IsHeroic())
                                events.ScheduleEvent(EVENT_SUMMON_MORE_HELIX_CREW, 5000);

                            if (Creature* oaf = Unit::GetCreature(*me, oafGUID))
                            {
                                oafGUID.Clear();
                                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, oaf);
                            }
                        }
                        break;
                    case ACTION_PLAYER_KILLED:
                        Talk(HELIX_YELL_KILL_PLAYER);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(HELIX_YELL_START);
                events.ScheduleEvent(EVENT_THROW_BOMB, urand(2000, 7000));
                //events.ScheduleEvent(EVENT_OAF_SMASH, 5000);
                events.ScheduleEvent(EVENT_HELIX_RIDE_1, 1000);
                events.ScheduleEvent(EVENT_CHECK_VALID_TARGET, 1000);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

                if (Creature* oaf = Unit::GetCreature(*me, oafGUID))
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, oaf);

                if (IsHeroic())
                    events.ScheduleEvent(EVENT_SUMMON_HELIX_CREW, 5000);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(HELIX_YELL_KILL_PLAYER);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage < me->GetHealth())
                {
                    if (!HasEncounterState(ENCOUNTER_STATE_OAF_DIED) && me->HealthBelowPctDamaged(20, damage))
                    {
                        me->SetHealth(me->GetMaxHealth());

                        if (Creature* oaf = Unit::GetCreature(*me, oafGUID))
                        {
                            oaf->SetHealth(oaf->GetMaxHealth());
                            oaf->CastSpell(oaf, SPELL_BERSERK, true);
                        }
                    }
                }
                else
                {
                    if (!HasEncounterState(ENCOUNTER_STATE_HELIX_DIED))
                    {
                        damage = 0;
                        Talk(HELIX_YELL_DIED);
                        AddEncounterState(ENCOUNTER_STATE_HELIX_DIED);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->SetReactState(REACT_PASSIVE);
                        AttackStop();
                        me->ExitVehicle();
                        me->CastSpell(me, SPELL_SUICIDE, true, NULL, NULL, attacker->GetGUID());
                    }
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                instance->DoRemoveAurasDueToSpellOnPlayers(88337);

                if (Creature* oaf = Unit::GetCreature(*me, oafGUID))
                {
                    oafGUID.Clear();
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, oaf);
                }
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdatePlayerVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_HELIX_RIDE_PLAYER:
                            me->CastSpell((Unit*)NULL, SPELL_HELIX_RIDE, true);
                            me->CastSpell((Unit*)NULL, SPELL_RIDE_FACE_TARGETTING, true);
                            break;
                        case EVENT_HELIX_RIDE_1:
                            {
                                me->CastSpell((Unit*)NULL, SPELL_HELIX_RIDE, true);
                                events.ScheduleEvent(EVENT_HELIX_RIDE_2, 2000);

                                if (Creature* oaf = Unit::GetCreature(*me, oafGUID))
                                {
                                    if (oaf->IsAlive())
                                    {
                                        Talk(HELIX_YELL_OAF_PUSH);
                                        oaf->CastSpell(oaf, SPELL_HOLD_THROWN, true);
                                        me->CastSpell(oaf, SPELL_VEHICLE_SWITCH_TO_SEAT_3, true);
                                    }
                                }
                            }
                            break;
                        case EVENT_HELIX_RIDE_2:
                            {
                                if (Creature* oaf = Unit::GetCreature(*me, oafGUID))
                                {
                                    if (oaf->IsAlive())
                                    {
                                        oaf->RemoveAura(SPELL_HOLD_THROWN);
                                        oaf->CastSpell(oaf, SPELL_ATTACK_THROWN, true);
                                    }
                                }

                                me->ExitVehicle();
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                me->CastSpell((Unit*)NULL, SPELL_RIDE_FACE_TARGETTING, true);
                            }
                            break;
                        case EVENT_THROW_BOMB:
                            me->CastSpell(me, SPELL_THROW_BOMB_TARGETTING, true);
                            events.ScheduleEvent(EVENT_THROW_BOMB, urand(2000, 7000));
                            break;
                        case EVENT_OAF_SMASH:
                            {
                                if (Creature* oaf = Unit::GetCreature(*me, oafGUID))
                                {
                                    if (oaf->IsAlive() && oaf->IsAIEnabled())
                                    {
                                        oaf->CastSpell(oaf, SPELL_OAF_GRAB_TARGETTING, true);
                                        oaf->AI()->DoAction(ACTION_YELL_NO);
                                    }
                                }

                                events.ScheduleEvent(EVENT_HELIX_RIDE_1, urand(10000, 30000));
                            }
                            break;
                        case EVENT_CHECK_VALID_TARGET:
                            {
                                Unit* target = NULL;

                                if (Unit* vehicle = me->GetVehicleBase())
                                {
                                    if (vehicle->GetGUID() == oafGUID)
                                        target = vehicle->GetVictim();
                                    else
                                        target = vehicle;
                                }

                                if (target)
                                {
                                    if (me->GetVictim() != target)
                                    {
                                        me->getThreatManager().resetAllAggro();
                                        me->AddThreat(target, 100.f);
                                        AttackStart(target);
                                    }
                                }

                                events.ScheduleEvent(EVENT_CHECK_VALID_TARGET, 1000);
                            }
                            break;
                        case EVENT_SUMMON_HELIX_CREW:
                            {
                                for (int i = 0; i < 4; ++i)
                                    me->SummonCreature(HelixCrewEntry[i], HelixCrewSP[i]);

                                Talk(HELIX_YELL_BOOM);
                            }
                            break;
                        case EVENT_SUMMON_MORE_HELIX_CREW:
                            {
                                for (int i = 4; i < 8; ++i)
                                    me->SummonCreature(HelixCrewEntry[i - 4], HelixCrewSP[i]);

                                Talk(HELIX_YELL_BOOM);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_helix_oaf : public CreatureScript
{
    public:
        npc_helix_oaf() : CreatureScript("npc_helix_oaf") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_OAF_SMASH             = 1,
                EVENT_OAF_CHECK_REACT_STATE = 2,

                SPELL_CHARGE                = 88295,

                OAF_YELL_SMASH              = 0,
                OAF_YELL_NO                 = 1,
                OAF_YELL_DIED               = 2,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void Reset()
            {
                if (Vehicle* vehicle = me->GetVehicleKit())
                    vehicle->RemoveAllPassengers();

                events.Reset();
            }

            void PassengerBoarded(Unit* /*who*/, int8 seatId, bool apply)
            {
                if (seatId == 1)
                {
                    if (apply)
                    {
                        Talk(OAF_YELL_SMASH);
                        me->SetReactState(REACT_PASSIVE);
                        AttackStop();
                        me->GetMotionMaster()->MoveSplinePoint(OafSmashStartPos, 0.f, false, false, (Unit*)NULL, OafSmashStartPos.GetOrientation());
                        events.ScheduleEvent(EVENT_OAF_SMASH, me->GetSplineDuration() + 500);
                        events.ScheduleEvent(EVENT_OAF_CHECK_REACT_STATE, 15000);

                        if (Creature* summoner = me->ToTempSummon()->GetSummonerCreature())
                        {
                            summoner->SetReactState(REACT_PASSIVE);
                            summoner->AttackStop();
                        }
                    }
                    else
                    {
                        uint8 count = urand(3, 8);

                        for (int i = 0; i < count; ++i)
                        {
                            Position pos = OafSmashPos;
                            me->MovePosition(pos, 1.0f * (float)rand_norm(), (float)rand_norm() * static_cast<float>(2 * M_PI));

                            if (Creature* rat = me->SummonCreature(51462, pos, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 25000))
                                rat->GetMotionMaster()->MoveRandom(10.0f);
                        }

                        me->SetReactState(REACT_AGGRESSIVE);

                        if (Creature* summoner = me->ToTempSummon()->GetSummonerCreature())
                            summoner->SetReactState(REACT_AGGRESSIVE);
                    }
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_YELL_NO)
                    Talk(OAF_YELL_NO);
            }

            void JustDied(Unit* /*killer*/)
            {
                if (Creature* summoner = me->ToTempSummon()->GetSummonerCreature())
                    if (summoner->IsAIEnabled())
                        summoner->AI()->DoAction(ACTION_OAF_DIED);

                Talk(OAF_YELL_DIED);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACTION_PLAYER_KILLED);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_OAF_SMASH:
                            me->CastSpell((Unit*)NULL, SPELL_CHARGE, true);
                            break;
                        case EVENT_OAF_CHECK_REACT_STATE:
                            {
                                if (me->GetReactState() == REACT_PASSIVE)
                                {
                                    if (Vehicle* vehicle = me->GetVehicleKit())
                                        if (Unit* passenger = vehicle->GetPassenger(1))
                                            passenger->ExitVehicle();

                                    if (Creature* summoner = me->ToTempSummon()->GetSummonerCreature())
                                        summoner->SetReactState(REACT_AGGRESSIVE);

                                    me->CastStop();
                                    me->SetReactState(REACT_AGGRESSIVE);
                                }
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_helix_chest_bomb : public CreatureScript
{
    public:
        npc_helix_chest_bomb() : CreatureScript("npc_helix_chest_bomb") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_ARMING_YELLOW = 1,
                EVENT_ARMING_ORANGE = 2,
                EVENT_ARMING_RED    = 3,
                EVENT_ARMING_ARMED  = 4,
                EVENT_BOOM          = 5,
                EVENT_CHECK_PLAYER  = 6,

                SPELL_ARMING_VISUAL_YELLOW = 88315,
                SPELL_ARMING_VISUAL_RED = 88317,
                SPELL_ARMING_VISUAL_ORANGE = 88316,
                SPELL_STICKY_BOMB_ARMED_STATE = 88319,
                SPELL_STICKY_BOMB_PERIODIC_TRIGGER = 88329,
                SPELL_EXPLODE = 88974,
            };

            EventMap events;
            bool canBoom;

            void InitializeAI()
            {
                me->SetReactState(REACT_PASSIVE);
                canBoom = false;
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_ARMING_YELLOW, 1000);
            }

            Unit* GetTarget()
            {
                ThreatContainer::StorageType const& threatlist = me->getThreatManager().getThreatList();

                for (ThreatContainer::StorageType::const_iterator i = threatlist.begin(); i != threatlist.end(); ++i)
                    if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                        if (target->GetTypeId() == TYPEID_PLAYER && me->GetExactDist2dSq(target) < 4 && !target->GetVehicle())
                            return target;

                return NULL;
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ARMING_YELLOW:
                            me->CastSpell(me, canBoom ? SPELL_ARMING_VISUAL_RED: SPELL_ARMING_VISUAL_YELLOW, true);
                            events.ScheduleEvent(EVENT_ARMING_ORANGE, 2000);
                            break;
                        case EVENT_ARMING_ORANGE:
                            me->CastSpell(me, canBoom ? SPELL_ARMING_VISUAL_RED: SPELL_ARMING_VISUAL_ORANGE, true);
                            events.ScheduleEvent(EVENT_ARMING_RED, 2000);
                            break;
                        case EVENT_ARMING_RED:
                            me->CastSpell(me, SPELL_ARMING_VISUAL_RED, true);
                            events.ScheduleEvent(canBoom ? EVENT_BOOM : EVENT_ARMING_ARMED, 1500);
                            break;
                        case EVENT_ARMING_ARMED:
                            canBoom = true;
                            me->CastSpell(me, SPELL_STICKY_BOMB_ARMED_STATE, true);
                            events.ScheduleEvent(EVENT_CHECK_PLAYER, 250);
                            events.ScheduleEvent(EVENT_ARMING_YELLOW, 14000);
                            break;
                        case EVENT_BOOM:
                            me->CastSpell(me, SPELL_STICKY_BOMB_PERIODIC_TRIGGER, true);
                            break;
                        case EVENT_CHECK_PLAYER:
                            {
                                if (Unit* target = GetTarget())
                                {
                                    me->CastSpell(target, SPELL_EXPLODE, true);
                                    me->SetDisplayId(11686);
                                    me->DespawnOrUnsummon(2000);
                                    events.Reset();
                                    return;
                                }

                                events.ScheduleEvent(EVENT_CHECK_PLAYER, 250);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_helix_crew : public CreatureScript
{
    public:
        npc_helix_crew() : CreatureScript("npc_helix_crew") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_THROW_BOMB            = 1,
                SPELL_THROW_BOMB_TARGETTING = 88268,
                SAY_BOOM                    = 0,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Talk(SAY_BOOM);
                me->SetReactState(REACT_PASSIVE);
                Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_THROW_BOMB, urand(2000, 7000));
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_THROW_BOMB)
                {
                    me->CastSpell((Unit*)NULL, SPELL_THROW_BOMB_TARGETTING, true, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                    events.ScheduleEvent(EVENT_THROW_BOMB, urand(2000, 7000));
                }
            }
        };
};

class spell_helix_ride_face_targetting : public SpellScriptLoader
{
    public:
        spell_helix_ride_face_targetting() : SpellScriptLoader("spell_helix_ride_face_targetting") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            enum
            {
                SPELL_HELIX_RIDE_FACE_TIMER_AURA = 88351,
            };

            void TriggerSpell(SpellEffIndex effIndex)
            {
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, true);
                    caster->CastSpell(target, SPELL_HELIX_RIDE_FACE_TIMER_AURA, true);
                }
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

class spell_helix_ride_face_timer_aura : public SpellScriptLoader
{
    public:
        spell_helix_ride_face_timer_aura() : SpellScriptLoader("spell_helix_ride_face_timer_aura") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            enum
            {
                HELIX_EMOTE_CHEST_BOMB      = 6,
                SPELL_CHEST_BOMB_PERIODIC   = 88352,
            };

            void OnRemove(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                PreventDefaultAction();
                Unit* caster = GetCaster();
                Creature* helix = caster ? caster->ToCreature() : NULL;

                if (helix)
                {
                    if (Unit* target = helix->GetVehicleBase())
                    {
                        helix->ExitVehicle();

                        if (helix->GetMap()->GetDifficulty() == DUNGEON_DIFFICULTY_HEROIC)
                            helix->AddAura(SPELL_CHEST_BOMB_PERIODIC, target);

                        if (helix->IsAIEnabled())
                        {
                            helix->GetAI()->DoAction(ACTION_EXIT_PLAYER);
                            helix->AI()->Talk(HELIX_EMOTE_CHEST_BOMB, target->GetGUID());
                        }
                    }
                }
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_helix_eject_passenger : public SpellScriptLoader
{
    public:
        spell_helix_eject_passenger() : SpellScriptLoader("spell_helix_eject_passenger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void EjectPassenger(SpellEffIndex effIndex)
            {
                if (Unit* target = GetCaster())
                    if (Vehicle* vehicle = target->GetVehicleKit())
                        if (Unit* passenger = vehicle->GetPassenger(GetSpellInfo()->Effects[effIndex].BasePoints))
                            passenger->ExitVehicle();
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::EjectPassenger, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_helix_chest_bomb : public SpellScriptLoader
{
    public:
        spell_helix_chest_bomb() : SpellScriptLoader("spell_helix_chest_bomb") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            enum
            {
                SPELL_CHEST_BOMB = 88250,
            };

            void HandleTick(AuraEffect const* /*aurEff*/)
            {
                if (Unit* target = GetTarget())
                    target->CastSpell(target, SPELL_CHEST_BOMB, true);
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_helix_script_trigger_standart : public SpellScriptLoader
{
    public:
        spell_helix_script_trigger_standart() : SpellScriptLoader("spell_helix_script_trigger_standart") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, true, NULL, NULL, GetOriginalCaster()->GetGUID());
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

class spell_helix_sticky_bomb_periodic : public SpellScriptLoader
{
    public:
        spell_helix_sticky_bomb_periodic() : SpellScriptLoader("spell_helix_sticky_bomb_periodic") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void HandleTick(AuraEffect const* /*aurEff*/)
            {
                if (Unit* target = GetTarget())
                {
                    if (Creature* bomb = target->ToCreature())
                    {
                        bomb->SetDisplayId(11686);
                        bomb->DespawnOrUnsummon(2000);
                        bomb->RemoveAllAuras();
                    }
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_helix_player_to_ride_oaf : public SpellScriptLoader
{
    public:
        spell_helix_player_to_ride_oaf() : SpellScriptLoader("spell_helix_player_to_ride_oaf") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                Unit* caster = GetCaster();
                Unit* target = GetHitPlayer();

                if (caster && target)
                    target->CastSpell(caster, GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_helix_gearbreaker()
{
    new boss_helix_gearbreaker();
    new npc_helix_oaf();
    new npc_helix_chest_bomb();
    new npc_helix_crew();

    new spell_helix_ride_face_targetting();
    new spell_helix_ride_face_timer_aura();
    new spell_helix_chest_bomb();
    new spell_helix_script_trigger_standart();
    new spell_helix_sticky_bomb_periodic();
    new spell_helix_eject_passenger();
    new spell_helix_player_to_ride_oaf();
}

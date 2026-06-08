#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "end_time.h"

enum
{
    TYPE_GHOUL_REMOVE       = 1,
    TYPE_GHOUL_ADD          = 2,
    TYPE_ACHIEVEMENT_DATA   = 3,
};

const uint32 SummonSpellEntry[8]=
{
    100917,
    100894,
    100918,
    100920,
    100924,
    100921,
    100923,
    100919,
};

class boss_echo_of_sylvanas : public CreatureScript
{
    class SylvanasJumpEvent : public BasicEvent
    {
        public:
            SylvanasJumpEvent(Creature* creature)
                : m_creature(creature)
            { }

            bool Execute(uint64 /*time*/, uint32 /*diff*/)
            {
                if (!m_creature->IsInCombat())
                {
                    m_creature->CastSpell(m_creature, 101517, false);
                    m_creature->CastSpell(m_creature, 102603, false);
                }

                return true;
            }

        private:
            Creature* m_creature;
    };

    public:
        boss_echo_of_sylvanas() : CreatureScript("boss_echo_of_sylvanas") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_ECHO_OF_SYLVANAS) { }

            enum
            {
                EVENT_BLIGHTED_ARROWS                           = 1,
                EVENT_BLIGHTED_ARROWS_SHOT                      = 2,
                EVENT_CALLING_OF_THE_HIGHBORNE_BEGIN            = 4,
                EVENT_CALLING_OF_THE_HIGHBORNE_IMMUNE           = 5,
                EVENT_CALLING_OF_THE_HIGHBORNE_JUMP             = 6,
                EVENT_CALLING_OF_THE_HIGHBORNE_SUMMON           = 7,
                EVENT_CALLING_OF_THE_HIGHBORNE_DEATH_GRIP       = 8,
                EVENT_CALLING_OF_THE_HIGHBORNE_SACRIFICE        = 9,
                EVENT_CALLING_OF_THE_HIGHBORNE_DONE             = 10,
                EVENT_CALLING_OF_THE_HIGHBORNE_CHECK_PLAYERS    = 11,
                EVENT_JUMP_GROUND                               = 12,
                EVENT_BLACK_ARROW                               = 13,
                EVENT_UNHOLY_SHOT                               = 14,
                EVENT_SHRIEK_OF_THE_HIGHBORNE                   = 15,

                YELL_AGGRO                                      = 1,
                YELL_CALLING_OF_THE_HIGHBORNE                   = 2,
                YELL_KILL_PLAYER                                = 3,
                YELL_WIPE                                       = 4,
                YELL_JUST_DIED                                  = 5,

                ACTION_EVADE                                    = 1,
            };

            GuidList players;
            ObjectGuid ghoulGUID[8];
            uint8 deadGhoulsCount;

            void InitializeAI()
            {
                Reset();
                JustReachedHome();

                if (instance->GetData(TYPE_ECHO_OF_SYLVANAS_LOCK) == DATA_LOCKED)
                {
                    me->SetReactState(REACT_PASSIVE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                }

                me->setActive(true);
            }

            void Reset()
            {
                _Reset();
                DespawnGhouls();
                players.clear();
                deadGhoulsCount = 0;
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void EnterEvadeMode()
            {
                Talk(YELL_WIPE);
                me->RemoveAllAuras();
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->CombatStop(true);
                me->DeleteThreatList();
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EVADE), me->m_Events.CalculateTime(3500), true);
            }

            void JustReachedHome()
            {
                me->CastSpell(me, 102581, false);
                me->m_Events.AddEvent(new SylvanasJumpEvent(me), me->m_Events.CalculateTime(1500));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_EVADE:
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        BossAI::EnterEvadeMode();
                        break;
                    case ACTION_BOSS_UNLOCKED:
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        break;
                }
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_ACHIEVEMENT_DATA)
                    return deadGhoulsCount > 1 ? deadGhoulsCount : 0;

                return 0;
            }

            void DespawnGhouls()
            {
                for (int i = 0; i < 8; ++i)
                {
                    if (Creature* ghoul = ObjectAccessor::GetCreature(*me, ghoulGUID[i]))
                    {
                        ghoulGUID[i].Clear();
                        ghoul->DespawnOrUnsummon();
                    }
                }
            }

            bool Intersect(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4)
            {
               float v1 = (x4-x3)*(y1-y3)-(y4-y3)*(x1-x3);
               float v2 = (x4-x3)*(y2-y3)-(y4-y3)*(x2-x3);
               float v3 = (x2-x1)*(y3-y1)-(y2-y1)*(x3-x1);
               float v4 = (x2-x1)*(y4-y1)-(y2-y1)*(x4-x1);

               return (v1*v2 < 0) && (v3*v4 < 0);
            }

            void SetGUID(ObjectGuid guid, int32 type = 0)
            {
                if (type == TYPE_GHOUL_REMOVE)
                {
                    if (deadGhoulsCount < 2)
                        ++deadGhoulsCount;

                    for (int i = 0; i < 8; ++i)
                    {
                        if (ghoulGUID[i] == guid)
                        {
                            ghoulGUID[i].Clear();
                            continue;
                        }

                        if (Creature* ghoul = ObjectAccessor::GetCreature(*me, ghoulGUID[i]))
                            ghoul->RemoveAura(100865, guid);
                    }
                }
                else if (type >= TYPE_GHOUL_ADD && type < TYPE_GHOUL_ADD + 8)
                {
                    uint8 ghoulIndex = type - TYPE_GHOUL_ADD;
                    ghoulGUID[ghoulIndex] = guid;
                }
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 54403:
                        summoned->CastSpell(summoned, 101552, false);
                        break;
                }

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(YELL_AGGRO);
                me->ExitVehicle();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                events.ScheduleEvent(EVENT_BLIGHTED_ARROWS, 3000);
                events.ScheduleEvent(EVENT_BLACK_ARROW, urand(5000, 10000));
                events.ScheduleEvent(EVENT_UNHOLY_SHOT, urand(10000, 15000));
                events.ScheduleEvent(EVENT_SHRIEK_OF_THE_HIGHBORNE, urand(7000, 14000));
                events.ScheduleEvent(EVENT_CALLING_OF_THE_HIGHBORNE_BEGIN, urand(30000, 40000));
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(YELL_KILL_PLAYER);
            }

            void BeforeDied(Unit* /*who*/)
            {
                ThreatContainer::StorageType const& threatList = me->getThreatManager().getThreatList();

                for (auto i = threatList.begin(); i != threatList.end(); ++i)
                    if (Player* player = ObjectAccessor::GetPlayer((*me), (*i)->getUnitGuid()))
                        if (player->GetQuestStatus(QUEST_ARCHIVAL_PURPOSES) == QUEST_STATUS_INCOMPLETE)
                            player->m_Events.AddEvent(new DelayEventCastSpell(player, 109277, me->GetGUID()), me->m_Events.CalculateTime(1000));
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(YELL_JUST_DIED);
                players.clear();
                DespawnGhouls();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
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
                        case EVENT_JUMP_GROUND:
                            me->ExitVehicle();
                            me->SetReactState(REACT_AGGRESSIVE);
                            break;
                        case EVENT_BLIGHTED_ARROWS:
                            me->SetReactState(REACT_PASSIVE);
                            AttackStop();
                            me->CastSpell((Unit*)NULL, 101567, false);
                            me->CastSpell(me, 101517, false);
                            events.ScheduleEvent(EVENT_BLIGHTED_ARROWS_SHOT, 1000);
                            break;
                        case EVENT_BLIGHTED_ARROWS_SHOT:
                            me->CastSpell((Unit*)NULL, 101401, false);
                            events.ScheduleEvent(EVENT_JUMP_GROUND, 3000);
                            break;
                        case EVENT_CALLING_OF_THE_HIGHBORNE_BEGIN:
                            me->SetReactState(REACT_PASSIVE);
                            AttackStop();
                            me->CastSpell(me, 101398, false);
                            events.Reset();
                            events.ScheduleEvent(EVENT_CALLING_OF_THE_HIGHBORNE_IMMUNE, 2000);
                            break;
                        case EVENT_CALLING_OF_THE_HIGHBORNE_IMMUNE:
                            me->CastSpell(me, 100686, false);
                            events.ScheduleEvent(EVENT_CALLING_OF_THE_HIGHBORNE_JUMP, 50);
                            break;
                        case EVENT_CALLING_OF_THE_HIGHBORNE_JUMP:
                            me->CastSpell((Unit*)NULL, 101517, false);
                            events.ScheduleEvent(EVENT_CALLING_OF_THE_HIGHBORNE_SUMMON, 2000);
                            break;
                        case EVENT_CALLING_OF_THE_HIGHBORNE_SUMMON:
                            {
                                if (urand(0, 1))
                                    Talk(YELL_CALLING_OF_THE_HIGHBORNE);
                                else
                                    me->PlayDirectSound(25971);

                                me->CastSpell((Unit*)NULL, 101198, false);
                                events.ScheduleEvent(EVENT_CALLING_OF_THE_HIGHBORNE_DEATH_GRIP, 4000);
                            }
                            break;
                        case EVENT_CALLING_OF_THE_HIGHBORNE_DEATH_GRIP:
                            {
                                ThreatContainer::StorageType const & threatList = me->getThreatManager().getThreatList();

                                for (auto i = threatList.begin(); i != threatList.end(); ++i)
                                    if (ObjectAccessor::GetPlayer((*me), (*i)->getUnitGuid()))
                                        players.push_back((*i)->getUnitGuid());

                                if (deadGhoulsCount < 2)
                                    deadGhoulsCount = 0;

                                me->CastSpell((Unit*)NULL, 101397, false);
                                events.ScheduleEvent(EVENT_CALLING_OF_THE_HIGHBORNE_CHECK_PLAYERS, 1000);
                                events.ScheduleEvent(EVENT_CALLING_OF_THE_HIGHBORNE_SACRIFICE, 23000);
                            }
                            break;
                        case EVENT_CALLING_OF_THE_HIGHBORNE_CHECK_PLAYERS:
                            {
                                float controllDist = 0.f;
                                float x1, y1, x2, y2, x3, y3, x4, y4;
                                me->GetPosition(x1, y1);

                                for (int i = 0; i < 8; ++i)
                                {
                                    if (Creature* ghoul = ObjectAccessor::GetCreature(*me, ghoulGUID[i]))
                                    {
                                        controllDist = me->GetExactDist2dSq(ghoul);
                                        break;
                                    }
                                }

                                for (auto itr = players.begin(); itr != players.end(); )
                                {
                                    if (Player* player = ObjectAccessor::GetPlayer(*me, *itr))
                                    {
                                        if (me->GetExactDist2dSq(player) <= controllDist)
                                        {
                                            ++itr;
                                            continue;
                                        }

                                        player->GetPosition(x2, y2);

                                        for (int i = 0; i < 8; ++i)
                                        {
                                            int j = i < 7 ? i + 1 : 0;

                                            Creature* ghoul1 = ObjectAccessor::GetCreature(*me, ghoulGUID[i]);
                                            Creature* ghoul2 = ObjectAccessor::GetCreature(*me, ghoulGUID[j]);

                                            if (ghoul1 && ghoul2)
                                            {
                                                ghoul1->GetPosition(x3, y3);
                                                ghoul2->GetPosition(x4, y4);

                                                if (Intersect(x1, y1, x2, y2, x3, y3, x4, y4))
                                                {
                                                    player->CastSpell(player, 101258, true);
                                                    break;
                                                }
                                            }
                                        }
                                    }

                                    itr = players.erase(itr);
                                }

                                events.ScheduleEvent(EVENT_CALLING_OF_THE_HIGHBORNE_CHECK_PLAYERS, 100);
                            }
                            break;
                        case EVENT_CALLING_OF_THE_HIGHBORNE_SACRIFICE:
                            players.clear();
                            DespawnGhouls();
                            summons.DespawnAll();
                            me->CastSpell((Unit*)NULL, 101348, false);
                            events.Reset();
                            events.ScheduleEvent(EVENT_CALLING_OF_THE_HIGHBORNE_DONE, 1500);
                            break;
                        case EVENT_CALLING_OF_THE_HIGHBORNE_DONE:
                            me->RemoveAllAuras();
                            me->SetReactState(REACT_AGGRESSIVE);
                            events.ScheduleEvent(EVENT_BLIGHTED_ARROWS, 3000);
                            events.ScheduleEvent(EVENT_BLACK_ARROW, urand(5000, 10000));
                            events.ScheduleEvent(EVENT_UNHOLY_SHOT, urand(10000, 15000));
                            events.ScheduleEvent(EVENT_SHRIEK_OF_THE_HIGHBORNE, urand(7000, 14000));
                            events.ScheduleEvent(EVENT_CALLING_OF_THE_HIGHBORNE_BEGIN, urand(30000, 40000));
                            break;
                        case EVENT_BLACK_ARROW:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                    me->CastSpell(target, 101404, false);

                                events.ScheduleEvent(EVENT_BLACK_ARROW, urand(7000, 14000));
                            }
                            break;
                        case EVENT_UNHOLY_SHOT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                    me->CastSpell(target, 101411, false);

                                events.ScheduleEvent(EVENT_UNHOLY_SHOT, urand(7000, 14000));
                            }
                            break;
                        case EVENT_SHRIEK_OF_THE_HIGHBORNE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true))
                                    me->CastSpell(target, 101412, false);

                                events.ScheduleEvent(EVENT_SHRIEK_OF_THE_HIGHBORNE, urand(7000, 14000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_sylvanas_jump : public CreatureScript
{
    public:
        npc_sylvanas_jump() : CreatureScript("npc_sylvanas_jump") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void InitializeAI()
            {
                me->setActive(true);
            }

            void IsSummonedBy(Unit* summoner)
            {
                me->CastSpell(summoner, 101527, false);
            }

            void PassengerWillBoard(Unit* /*vehicle*/, Position& enterPos, int8 /*seatId*/)
            {
                Position offset = {0.0f, 0.0f, -7.0f, 0.0f};
                me->m_movementInfo.transport.pos.RelocateOffset(offset);
                enterPos.RelocateOffset(offset);
            }
        };
};

class npc_sylvanas_blighted_arrows : public CreatureScript
{
    public:
        npc_sylvanas_blighted_arrows() : CreatureScript("npc_sylvanas_blighted_arrows") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void SpellHit(Unit* /*caster*/, const SpellInfo* spell)
            {
                if (spell->Id == 101401)
                    me->CastSpell((Unit*)NULL, 100763, false);
            }
        };
};

class npc_sylvanas_ghoul : public CreatureScript
{
    public:
        npc_sylvanas_ghoul() : CreatureScript("npc_sylvanas_ghoul") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_SUMMON_GHOUL                      = 1,
                EVENT_CALLING_OF_THE_HIGHBORNE_VISUAL   = 2,
            };

            EventMap events;

            void IsSummonedBy(Unit* summoner)
            {
                me->SetFacingTo(me->GetAngle(summoner));
                me->CastSpell(me, 100867, false);
                events.ScheduleEvent(EVENT_SUMMON_GHOUL, 2000);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SUMMON_GHOUL:
                            me->RemoveAura(100867);
                            me->CastSpell(me, 101200, false);
                            events.ScheduleEvent(EVENT_CALLING_OF_THE_HIGHBORNE_VISUAL, 2000);
                            break;
                        case EVENT_CALLING_OF_THE_HIGHBORNE_VISUAL:
                            me->CastSpell(me, 101318, false);
                            me->CastSpell(me, 105766, false);
                            break;
                    }
                }
            }
        };
};

class npc_sylvanas_risen_ghoul : public CreatureScript
{
    public:
        npc_sylvanas_risen_ghoul() : CreatureScript("npc_sylvanas_risen_ghoul") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , EventHpPct(95)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                EVENT_START_MOVING          = 1,
            };

            EventMap events;
            uint8 EventHpPct;
            InstanceScript* instance;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                SetImmuneToPullPushEffects(true);
                Reset();
            }

            void IsSummonedBy(Unit* summoner)
            {
                uint8 ghoulId;

                switch (summoner->GetUInt32Value(UNIT_CREATED_BY_SPELL))
                {
                    case 100917: ghoulId = 0; break;
                    case 100894: ghoulId = 1; break;
                    case 100918: ghoulId = 2; break;
                    case 100920: ghoulId = 3; break;
                    case 100924: ghoulId = 4; break;
                    case 100921: ghoulId = 5; break;
                    case 100923: ghoulId = 6; break;
                    case 100919: ghoulId = 7; break;
                    default: return;
                }

                if (Creature* sylvanas = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ECHO_OF_SYLVANAS)))
                    if (sylvanas->IsAIEnabled())
                        sylvanas->AI()->SetGUID(me->GetGUID(), TYPE_GHOUL_ADD + ghoulId);

                events.ScheduleEvent(EVENT_START_MOVING, 5000);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealthPct() <= EventHpPct && !me->IsInEvadeMode())
                {
                    me->CastSpell(me, 103182, false);

                    if (EventHpPct >= 50)
                        EventHpPct -= 5;
                    else
                        EventHpPct = 0;
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                if (Creature* sylvanas = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ECHO_OF_SYLVANAS)))
                    if (sylvanas->IsAIEnabled())
                        sylvanas->AI()->SetGUID(me->GetGUID(), TYPE_GHOUL_REMOVE);

                if (Creature* summoner = me->ToTempSummon()->GetSummonerCreature())
                    summoner->RemoveAllAuras();

                me->DespawnOrUnsummon(2500);
            }

            void StartMove(Unit* mover, uint8 time, float x, float y)
            {
                float dist = mover->GetExactDist2d(x, y);
                float speed = dist / time;
                float z = mover->GetMap()->GetHeight(x, y, mover->GetPositionZ() + 10.f);

                Movement::MoveSplineInit init(mover);
                init.MoveTo(x, y, z);
                init.SetVelocity(speed);
                init.Launch();
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_START_MOVING)
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                    me->CastSpell(me, 100862, true);
                    me->CastSpell(me, 104876, true);

                    Creature* sylvanas = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ECHO_OF_SYLVANAS));
                    Unit* summoner = me->ToTempSummon()->GetSummoner();

                    if (sylvanas && summoner)
                    {
                        float x, y;
                        float angle = sylvanas->GetAngle(me);

                        sylvanas->GetNearPoint2D(x, y, 4.0f, angle);
                        StartMove(me, 20, x, y);

                        sylvanas->GetNearPoint2D(x, y, 7.25f, angle);
                        StartMove(summoner, 15, x, y);
                    }
                }
            }
        };
};

class spell_sylvanas_jump_enter_vehicle_trigger : public SpellScriptLoader
{
    public:
        spell_sylvanas_jump_enter_vehicle_trigger() : SpellScriptLoader("spell_sylvanas_jump_enter_vehicle_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                GetHitUnit()->CastSpell(GetCaster(), GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_sylvanas_jump_summon_vehicle : public SpellScriptLoader
{
    public:
        spell_sylvanas_jump_summon_vehicle() : SpellScriptLoader("spell_sylvanas_jump_summon_vehicle") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                static Position const offset = {0.0f, 0.0f, 7.0f, 0.0f};
                const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
                GetHitDest()->RelocateOffset(offset);
            }

            void Register()
            {
                OnEffectHit += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_sylvanas_blighted_arrows_dummy : public SpellScriptLoader
{
    public:
        spell_sylvanas_blighted_arrows_dummy() : SpellScriptLoader("spell_sylvanas_blighted_arrows_dummy") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void SummonBlighted(SpellEffIndex /*effIndex*/)
            {
                float dist = 0.0f;
                float x, y, z, _x, _y, angle;
                GetHitUnit()->GetPosition(_x, _y, angle);

                for (int i = 0; i < 5; ++i)
                {
                    x = _x + dist * std::cos(-angle);
                    y = _y + dist * std::sin(-angle);
                    z = GetHitUnit()->GetMap()->GetHeight(GetHitUnit()->GetPhaseMask(), x, y, MAX_HEIGHT);
                    dist += 4.0f;
                    GetHitUnit()->CastSpell(x, y, z, 101547, true, NULL, NULL, GetOriginalCaster()->GetGUID());
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::SummonBlighted, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_sylvanas_summon_ghoul : public SpellScriptLoader
{
    public:
        spell_sylvanas_summon_ghoul() : SpellScriptLoader("spell_sylvanas_summon_ghoul") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void CastSpell(SpellEffIndex /*effIndex*/)
            {
                for (int i = 0; i < 8; ++i)
                    GetCaster()->CastSpell(GetCaster(), SummonSpellEntry[i], true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CastSpell, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_sylvanas_death_grip : public SpellScriptLoader
{
    public:
        spell_sylvanas_death_grip() : SpellScriptLoader("spell_sylvanas_death_grip") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void CastSpell(SpellEffIndex /*effIndex*/)
            {
                GetHitUnit()->CastSpell(GetCaster(), GetSpellInfo()->Effects[0].TriggerSpell, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CastSpell, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class achievement_sylvanas_severed_ties : public AchievementCriteriaScript
{
    public:
        achievement_sylvanas_severed_ties() : AchievementCriteriaScript("achievement_sylvanas_severed_ties") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target)
        {
            if (target && target->IsAIEnabled())
                return bool(target->GetAI()->GetData(TYPE_ACHIEVEMENT_DATA));

            return false;
        }
};

void AddSC_boss_echo_of_sylvanas()
{
    new boss_echo_of_sylvanas();
    new npc_sylvanas_jump();
    new npc_sylvanas_blighted_arrows();
    new npc_sylvanas_ghoul();
    new npc_sylvanas_risen_ghoul();

    new achievement_sylvanas_severed_ties();

    new spell_sylvanas_jump_enter_vehicle_trigger();
    new spell_sylvanas_jump_summon_vehicle();
    new spell_sylvanas_blighted_arrows_dummy();
    new spell_sylvanas_summon_ghoul();
    new spell_sylvanas_death_grip();
}

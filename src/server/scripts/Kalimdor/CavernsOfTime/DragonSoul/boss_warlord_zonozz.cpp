#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "CreatureTextMgr.h"
#include "dragon_soul.h"

enum Shared
{
    ACTION_VOID_OF_THE_UNMAKING_INITIALIZE  = -1,
    ACTION_VOID_OF_THE_UNMAKING_HIT_ZONOZZ  = -2,
    ACTION_VOID_OF_THE_UNMAKING_PHASE_DONE  = -3,
    ACTION_VOID_OF_THE_UNMAKING_HIT_MAW     = -4,
    ACTION_ACHIEVEMENT_DONE                 = -5,
    ACTION_TALK_INTRO                       = -100,
};

const Position MawCenter = {-1769.328f, -1916.870f, -226.271f, 1.292f};

const Position EyeOfGorathSP[8] =
{
    {-1694.248f, -1943.250f, -221.127f, 2.880f},
    {-1702.568f, -1884.710f, -221.513f, 3.630f},
    {-1801.839f, -1851.691f, -221.436f, 5.271f},
    {-1734.354f, -1983.177f, -221.445f, 2.147f},
    {-1745.458f, -1847.309f, -221.437f, 4.433f},
    {-1840.304f, -1894.460f, -221.308f, 6.148f},
    {-1835.580f, -1951.826f, -221.317f, 0.505f},
    {-1791.433f, -1989.226f, -221.336f, 1.310f},
};

const Position FlailOfGorathSP[4] =
{
    {-1765.915f, -1973.526f, -225.121f, 3.194f},
    {-1731.457f, -1875.717f, -225.212f, 3.194f},
    {-1802.819f, -1960.013f, -225.255f, 0.872f},
    {-1770.983f, -1863.528f, -225.444f, 4.776f},
};

const Position ClawOfGorathSP[2] =
{
    {-1725.000f, -1914.870f, -226.259f, 3.194f},
    {-1807.756f, -1914.649f, -226.037f, 0.040f},
};

class boss_warlord_zonozz : public CreatureScript
{
    public:
        boss_warlord_zonozz() : CreatureScript("boss_warlord_zonozz") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, TYPE_WARLORD_ZONOZZ)
                , tentacles(creature)
                , intro(false)
            { }

            enum
            {
                EVENT_ZONOZZ_VOID_OF_THE_UNMAKING   = 1,
                EVENT_ZONOZZ_START_DARKNESS         = 2,
                EVENT_ZONOZZ_RETURN_TO_FIGHT        = 3,
                EVENT_ZONOZZ_DISRUPTING_SHADOWS     = 4,
                EVENT_ZONOZZ_FOCUSED_ANGER          = 5,
                EVENT_ZONOZZ_PSYCHIC_DRAIN          = 6,

                ACTION_ENRAGE                       = 1,

                WARLORD_EVENT_ID                    = 1055308,

                YELL_INTRO                          = 1,
                WHISPER_INTRO                       = 2,
                YELL_AGGRO                          = 3,
                WHISPER_AGGRO                       = 4,
                YELL_DISRUPTING_SHADOWS_1           = 5,
                WHISPER_DISRUPTING_SHADOWS_1        = 6,
                YELL_DISRUPTING_SHADOWS_2           = 7,
                WHISPER_DISRUPTING_SHADOWS_2        = 8,
                YELL_DISRUPTING_SHADOWS_3           = 9,
                WHISPER_DISRUPTING_SHADOWS_3        = 10,
                YELL_BLACK_BLOOD_OF_GORATH          = 11,
                WHISPER_BLACK_BLOOD_OF_GORATH       = 12,
                YELL_VOID_OF_THE_UNMAKING           = 13,
                WHISPER_VOID_OF_THE_UNMAKING        = 14,
                YELL_KILLING_A_PLAYER_1             = 15,
                WHISPER_KILLING_A_PLAYER_1          = 16,
                YELL_KILLING_A_PLAYER_2             = 17,
                WHISPER_KILLING_A_PLAYER_2          = 18,
                YELL_KILLING_A_PLAYER_3             = 19,
                WHISPER_KILLING_A_PLAYER_3          = 20,
                YELL_DEATH                          = 21,
                WHISPER_DEATH                       = 22,
            };

            SummonList tentacles;
            bool achievement;
            bool intro;

            void Reset()
            {
                _Reset();
                achievement = false;
                tentacles.DespawnAll();
                me->SetReactState(REACT_AGGRESSIVE);
                ClearAurasOnPlayers();
                me->m_Events.DeleteEventId(WARLORD_EVENT_ID);
            }

            void ClearAurasOnPlayers()
            {
                uint32 const aurasToRemove[]=
                {
                    104377,
                    110306,
                    104378,
                    110322,
                };

                instance->DoRemoveAurasDueToSpellOnPlayers(std::begin(aurasToRemove), std::end(aurasToRemove));
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_ACHIEVEMENT_DATA)
                    return uint8(achievement);

                return 0;
            }

            void DespawnTentacles()
            {
                for (SummonList::iterator itr = tentacles.begin(); itr != tentacles.end(); ++itr)
                    if (Creature* tentacle = ObjectAccessor::GetCreature(*me, *itr))
                        if (tentacle->IsAIEnabled())
                            tentacle->GetAI()->DoAction(ACTION_VOID_OF_THE_UNMAKING_PHASE_DONE);

                tentacles.Clear();
            }

            void SummonedCreatureDespawn(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 55416:
                    case 55417:
                    case 55418:
                        tentacles.Despawn(summoned);
                        return;
                    case 55334:
                        summons.Despawn(summoned);
                        break;
                }
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 55416:
                    case 55417:
                    case 55418:
                        tentacles.Summon(summoned);
                        summoned->SetInCombatWithZone();
                        return;
                    case 55334:
                        me->CastSpell(summoned, 103946, false);
                        break;
                }

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_VOID_OF_THE_UNMAKING_HIT_ZONOZZ:
                        me->SetReactState(REACT_PASSIVE);
                        AttackStop();
                        me->RemoveAura(RAID_MODE(104543, 109409, 109410, 109411));
                        me->GetMotionMaster()->MovePointSmooth(MawCenter, true, false, 0.f, MawCenter.GetOrientation());
                        events.Reset();
                        events.ScheduleEvent(EVENT_ZONOZZ_START_DARKNESS, me->GetSplineDuration());
                        break;
                    case ACTION_VOID_OF_THE_UNMAKING_PHASE_DONE:
                        {
                            if (!IsHeroic())
                                DespawnTentacles();

                            events.ScheduleEvent(EVENT_ZONOZZ_VOID_OF_THE_UNMAKING, 5500);
                            events.ScheduleEvent(EVENT_ZONOZZ_FOCUSED_ANGER, 10500);
                            events.ScheduleEvent(EVENT_ZONOZZ_DISRUPTING_SHADOWS, 12500);
                            events.ScheduleEvent(EVENT_ZONOZZ_PSYCHIC_DRAIN, 8500);
                        }
                        break;
                    case ACTION_ACHIEVEMENT_DONE:
                        achievement = true;
                        break;
                    case ACTION_TALK_INTRO:
                        {
                            if (!intro)
                            {
                                intro = true;
                                Talk(YELL_INTRO);
                                me->CastCustomSpell(109875, SPELLVALUE_BASE_POINT0, WHISPER_INTRO, (Unit*)NULL, false);
                            }
                        }
                        break;
                    case ACTION_VOID_OF_THE_UNMAKING_HIT_MAW:
                        events.ScheduleEvent(EVENT_ZONOZZ_VOID_OF_THE_UNMAKING, 7500);
                        break;
                    case ACTION_ENRAGE:
                        me->CastSpell(me, 64238, false);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(YELL_AGGRO);
                me->CastCustomSpell(109874, SPELLVALUE_BASE_POINT0, WHISPER_AGGRO, (Unit*)NULL, false);
                events.ScheduleEvent(EVENT_ZONOZZ_VOID_OF_THE_UNMAKING, 5500);
                events.ScheduleEvent(EVENT_ZONOZZ_FOCUSED_ANGER, 10500);
                events.ScheduleEvent(EVENT_ZONOZZ_DISRUPTING_SHADOWS, 12500);
                events.ScheduleEvent(EVENT_ZONOZZ_PSYCHIC_DRAIN, 16500);

                if (IsHeroic())
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENRAGE), me->m_Events.CalculateTime(360000), true, WARLORD_EVENT_ID);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                {
                    uint8 yellId = RAND(YELL_KILLING_A_PLAYER_1, YELL_KILLING_A_PLAYER_2, YELL_KILLING_A_PLAYER_3);
                    Talk(yellId);
                    me->CastCustomSpell(109877, SPELLVALUE_BASE_POINT0, yellId + 1, (Unit*)NULL, false);
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(YELL_DEATH);
                me->CastCustomSpell(109876, SPELLVALUE_BASE_POINT0, WHISPER_DEATH, (Unit*)NULL, false);
                tentacles.DespawnAll();
                ClearAurasOnPlayers();
                me->m_Events.DeleteEventId(WARLORD_EVENT_ID);
                if (Creature* tyrygosa = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_TYRYGOSA)))
                    if (tyrygosa->IsAIEnabled())
                        tyrygosa->AI()->DoAction(1);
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
                        case EVENT_ZONOZZ_VOID_OF_THE_UNMAKING:
                        {
                            if (me->HasCategoryCooldown(103571))
                            {
                                events.RescheduleEvent(EVENT_ZONOZZ_VOID_OF_THE_UNMAKING, me->GetCreatureSpellCategoryCooldownDelay(103571));
                            }
                            else
                            {
                                Talk(YELL_VOID_OF_THE_UNMAKING);
                                me->CastCustomSpell(103571, SPELLVALUE_BASE_POINT1, WHISPER_VOID_OF_THE_UNMAKING, (Unit*)NULL, false);
                            }
                        }
                            break;
                        case EVENT_ZONOZZ_START_DARKNESS:
                            {
                                uint8 eyeCount = 5;
                                uint8 flailCount = 2;
                                uint8 clawCount = 1;

                                if (me->GetMap()->Is25ManRaid())
                                {
                                    eyeCount = 8;
                                    flailCount = 4;
                                    clawCount = 2;
                                }

                                for (uint8 i = 0; i < eyeCount; ++i)
                                    me->SummonCreature(55416, EyeOfGorathSP[i]);

                                for (uint8 i = 0; i < flailCount; ++i)
                                    me->SummonCreature(55417, FlailOfGorathSP[i]);

                                for (uint8 i = 0; i < clawCount; ++i)
                                    me->SummonCreature(55418, ClawOfGorathSP[i]);

                                if (!IsHeroic())
                                    me->CastSpell((Unit*)NULL, 104378, false);

                                Talk(YELL_BLACK_BLOOD_OF_GORATH);
                                me->CastCustomSpell(109878, SPELLVALUE_BASE_POINT0, WHISPER_BLACK_BLOOD_OF_GORATH, (Unit*)NULL, false);
                                me->CastSpell(me, 109413, false);
                                me->CastSpell(me, 103953, false);
                                events.ScheduleEvent(EVENT_ZONOZZ_RETURN_TO_FIGHT, 10000);
                            }
                            break;
                        case EVENT_ZONOZZ_RETURN_TO_FIGHT:
                            me->SetReactState(REACT_AGGRESSIVE);
                            break;
                        case EVENT_ZONOZZ_DISRUPTING_SHADOWS:
                            {
                                uint8 yellId = RAND(YELL_DISRUPTING_SHADOWS_1, YELL_DISRUPTING_SHADOWS_2, YELL_DISRUPTING_SHADOWS_3);
                                Talk(yellId);
                                me->CastCustomSpell(103434, SPELLVALUE_BASE_POINT1, yellId + 1, (Unit*)NULL, false);
                                events.ScheduleEvent(EVENT_ZONOZZ_DISRUPTING_SHADOWS, 25000);
                            }
                            break;
                        case EVENT_ZONOZZ_FOCUSED_ANGER:
                            me->CastSpell(me, 104543, false);
                            events.ScheduleEvent(EVENT_ZONOZZ_FOCUSED_ANGER, 6000);
                            break;
                        case EVENT_ZONOZZ_PSYCHIC_DRAIN:
                            me->CastSpell((Unit*)NULL, 104322, false);
                            events.ScheduleEvent(EVENT_ZONOZZ_PSYCHIC_DRAIN, 25000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_zonozz_void_of_the_unmaking : public CreatureScript
{
    public:
        npc_zonozz_void_of_the_unmaking() : CreatureScript("npc_zonozz_void_of_the_unmaking") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_VOID_CHECK_NEAR_TARGET        = 1,
                EVENT_VOID_UPDATE_SEARCH_VISUAL     = 2,
                EVENT_VOID_INITIALIZE               = 3,
                EVENT_VOID_SET_MODEL_VISUAL         = 4,
                EVENT_VOID_BLACK_BLOOD_ERUPTION     = 5,
            };


            EventMap events;
            G3D::Vector3 mawEdge[2];
            uint8 edgeId;
            uint8 pinpongCount;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();

                float angle = MawCenter.GetAngle(me);
                Position pos;
                pos = me->GetPosition();
                if (pos.GetExactDist(&MawCenter) > 90.f)
                    angle += M_PI;

                for (int i = 0; i < 2; ++i)
                {
                    // MawCenter.
                    pos.Relocate(MawCenter);
                    GetPositionWithDistInOrientation(&pos, 114.f, angle);
                    angle += M_PI;

                    mawEdge[i].x = pos.GetPositionX();
                    mawEdge[i].y = pos.GetPositionY();
                    mawEdge[i].z = pos.GetPositionZ();
                }
            }

            void GetPositionWithDistInOrientation(Position* pos, float dist, float orientation)
            {
                pos->m_positionX = pos->GetPositionX() + (dist * cos(orientation));
                pos->m_positionY = pos->GetPositionY() + (dist * sin(orientation));
                pos->m_positionZ = me->GetMap()->GetHeight(me->GetPhaseMask(), pos->GetPositionX(), pos->GetPositionY(), me->GetPositionZ() + 10.f, true, 250.f);
            }

            void Reset()
            {
                me->CastSpell(me, 105336, false);
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
                events.Reset();
                edgeId = 0;
                pinpongCount = 0;
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_VOID_OF_THE_UNMAKING_INITIALIZE)
                    events.ScheduleEvent(EVENT_VOID_INITIALIZE, 250);
            }

            void DisappearEvent()
            {
                DragonSoul::RemoveAllAurasFromCreature(me);
                events.Reset();
                me->StopMoving();
                me->SetDisplayId(15435);
                me->DespawnOrUnsummon(5000);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_VOID_SET_MODEL_VISUAL, 2000);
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
                        case EVENT_VOID_CHECK_NEAR_TARGET:
                            {
                                if (SelectTarget(SELECT_TARGET_NEAREST, 0, 0.25f, true))
                                {
                                    if (!edgeId)
                                        edgeId = 1;
                                    else edgeId = 0;

                                    ++pinpongCount;

                                    if (pinpongCount == 10)
                                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                            if (summoner->IsAIEnabled())
                                                summoner->GetAI()->DoAction(ACTION_ACHIEVEMENT_DONE);

                                    me->StopMoving();
                                    me->CastSpell((Unit*)NULL, 108345, false);
                                    me->CastSpell(me, 105336, false);
                                    me->GetMotionMaster()->MovePointSmooth(mawEdge[edgeId].x, mawEdge[edgeId].y, mawEdge[edgeId].z, true, false);
                                    events.ScheduleEvent(EVENT_VOID_UPDATE_SEARCH_VISUAL, 4000);
                                    events.ScheduleEvent(EVENT_VOID_CHECK_NEAR_TARGET, 4250);
                                    events.RescheduleEvent(EVENT_VOID_BLACK_BLOOD_ERUPTION, me->GetSplineDuration());
                                    return;
                                }
                                else if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                {
                                    if (me->GetExactDist2dSq(summoner) <= 25.f)
                                    {
                                        float stackAmount = 1;

                                        if (Aura* aura = me->GetAura(106836))
                                            stackAmount += aura->GetStackAmount();

                                        me->CastCustomSpell(104031, SPELLVALUE_AURA_STACK, stackAmount, summoner, false);

                                        if (summoner->IsAIEnabled())
                                            summoner->GetAI()->DoAction(ACTION_VOID_OF_THE_UNMAKING_HIT_ZONOZZ);

                                        DisappearEvent();
                                        return;
                                    }
                                }

                                events.ScheduleEvent(EVENT_VOID_CHECK_NEAR_TARGET, 250);
                            }
                            break;
                        case EVENT_VOID_UPDATE_SEARCH_VISUAL:
                            me->CastSpell(me, 109187, false);
                            break;
                        case EVENT_VOID_INITIALIZE:
                            me->GetMotionMaster()->MovePointSmooth(mawEdge[edgeId].x, mawEdge[edgeId].y, mawEdge[edgeId].z, true, false);
                            events.ScheduleEvent(EVENT_VOID_CHECK_NEAR_TARGET, 250);
                            events.ScheduleEvent(EVENT_VOID_BLACK_BLOOD_ERUPTION, me->GetSplineDuration());
                            break;
                        case EVENT_VOID_SET_MODEL_VISUAL:
                            me->SetDisplayId(39108);
                            break;
                        case EVENT_VOID_BLACK_BLOOD_ERUPTION:
                            {
                                me->CastSpell((Unit*)NULL, 108799, false);
                                DisappearEvent();

                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    if (summoner->IsAIEnabled())
                                        summoner->GetAI()->DoAction(ACTION_VOID_OF_THE_UNMAKING_HIT_MAW);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_zonozz_eye_of_gorath : public CreatureScript
{
    public:
        npc_zonozz_eye_of_gorath() : CreatureScript("npc_zonozz_eye_of_gorath") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , died(false)
            { }

            enum
            {
                EVENT_EYE_OF_GORATH_SHADOW_GAZE   = 1,
            };

            EventMap events;
            bool died;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset()
            {
                events.Reset();
                SetCombatMovement(false);
                SetImmuneToPullPushEffects(true);
                me->SetReactState(REACT_PASSIVE);
                me->CastSpell(me, 103932, false);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_VOID_OF_THE_UNMAKING_PHASE_DONE)
                {
                    if (IsHeroic() && !died)
                    {
                        died = true;
                        me->CastSpell((Unit*)NULL, 109195, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                    }

                    events.Reset();
                    DragonSoul::RemoveAllAurasFromCreature(me);
                    me->CastSpell(me, 103961, false);
                    me->DespawnOrUnsummon(3000);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (IsHeroic())
                    me->CastSpell((Unit*)NULL, 104377, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());

                events.ScheduleEvent(EVENT_EYE_OF_GORATH_SHADOW_GAZE, urand(7000, 9000));
            }

            void JustDied(Unit* /*killer*/)
            {
                if (IsHeroic() && !died)
                {
                    died = true;
                    me->CastSpell((Unit*)NULL, 109195, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                }

                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_EYE_OF_GORATH_SHADOW_GAZE)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.f, true))
                        me->CastSpell(target, 104603, false);

                    events.ScheduleEvent(EVENT_EYE_OF_GORATH_SHADOW_GAZE, urand(5000, 10000));
                }
            }
        };
};

class npc_zonozz_flail_of_gorath : public CreatureScript
{
    class SludgeSpewEvent final : public BasicEvent
    {
        public:
            SludgeSpewEvent(Unit *caster, Unit const *target, uint32 spellEntry)
                : _caster(caster)
                , _targetGuid(target->GetGUID())
                , _spellEntry(spellEntry)
            { }

            bool Execute(uint64 /*execTime*/, uint32 /*diff*/) final
            {
                if (auto const target = ObjectAccessor::GetUnit(*_caster, _targetGuid))
                    _caster->CastSpell(target, _spellEntry, true);
                return true;
            }

        private:
            Unit *_caster;
            ObjectGuid _targetGuid;
            uint32 _spellEntry;
    };

    public:
        npc_zonozz_flail_of_gorath() : CreatureScript("npc_zonozz_flail_of_gorath") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , died(false)
            { }

            enum
            {
                EVENT_FLAIL_OF_GORATH_DUMMY_NUKE    = 1,
                EVENT_FLAIL_OF_GORATH_WILD_FLAIL    = 2,
            };

            EventMap events;
            bool died;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset()
            {
                events.Reset();
                SetCombatMovement(false);
                SetImmuneToPullPushEffects(true);
                me->SetReactState(REACT_PASSIVE);
                me->CastSpell(me, 109361, false);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_VOID_OF_THE_UNMAKING_PHASE_DONE)
                {
                    if (IsHeroic() && !died)
                    {
                        died = true;
                        me->CastSpell((Unit*)NULL, 109195, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                    }

                    events.Reset();
                    DragonSoul::RemoveAllAurasFromCreature(me);
                    me->CastSpell(me, 103963, false);
                    me->DespawnOrUnsummon(3000);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (IsHeroic())
                {
                    me->CastSpell((Unit*)NULL, 104377, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                    events.ScheduleEvent(EVENT_FLAIL_OF_GORATH_DUMMY_NUKE, urand(3000, 7000));
                    events.ScheduleEvent(EVENT_FLAIL_OF_GORATH_WILD_FLAIL, urand(3000, 7000));
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                if (IsHeroic() && !died)
                {
                    died = true;
                    me->CastSpell((Unit*)NULL, 109195, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                }

                events.Reset();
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
                        case EVENT_FLAIL_OF_GORATH_DUMMY_NUKE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.f, true))
                                {
                                    me->CastSpell(target, 105898, false);
                                    me->m_Events.AddEvent(new SludgeSpewEvent(me, target, 110297), me->m_Events.CalculateTime(1000));
                                }

                                events.ScheduleEvent(EVENT_FLAIL_OF_GORATH_DUMMY_NUKE, urand(4000, 8000));
                            }
                            break;
                        case EVENT_FLAIL_OF_GORATH_WILD_FLAIL:
                            me->CastSpell((Unit*)NULL, 109199, false);
                            events.ScheduleEvent(EVENT_FLAIL_OF_GORATH_WILD_FLAIL, urand(7000, 14000));
                            break;
                    }
                }
            }
        };
};

class npc_zonozz_claw_of_gorath : public CreatureScript
{
    public:
        npc_zonozz_claw_of_gorath() : CreatureScript("npc_zonozz_claw_of_gorath") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , died(false)
            { }

            enum
            {
                EVENT_CLAW_OF_GORATH_OOZE_SPIT      = 1,
            };

            EventMap events;
            bool died;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset()
            {
                if (!IsHeroic())
                    me->SetReactState(REACT_PASSIVE);

                events.Reset();
                SetCombatMovement(false);
                SetImmuneToPullPushEffects(true);
                me->CastSpell(me, 103704, false);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_VOID_OF_THE_UNMAKING_PHASE_DONE)
                {
                    if (IsHeroic() && !died)
                    {
                        died = true;
                        me->CastSpell((Unit*)NULL, 109195, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                    }

                    events.Reset();
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();
                    DragonSoul::RemoveAllAurasFromCreature(me);
                    me->CastSpell(me, 103963, false);
                    me->DespawnOrUnsummon(3000);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (IsHeroic())
                {
                    me->CastSpell((Unit*)NULL, 104377, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                    events.ScheduleEvent(EVENT_CLAW_OF_GORATH_OOZE_SPIT, 5000);
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                if (IsHeroic() && !died)
                {
                    died = true;
                    me->CastSpell((Unit*)NULL, 109195, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                }

                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_CLAW_OF_GORATH_OOZE_SPIT)
                {
                    if (!me->IsWithinMeleeRange(me->GetVictim()))
                    {
                        ThreatContainer::StorageType const& threatlist = me->getThreatManager().getThreatList();

                        for (auto i = threatlist.begin(); i != threatlist.end(); ++i)
                        {
                            if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                            {
                                if (me->IsWithinMeleeRange(target))
                                {
                                    me->getThreatManager().addThreat(target, me->getThreatManager().getThreat(me->GetVictim()));
                                    me->getThreatManager().modifyThreatPercent(me->GetVictim(), -100);
                                    AttackStart(target);
                                    events.ScheduleEvent(EVENT_CLAW_OF_GORATH_OOZE_SPIT, 2000);
                                    return;
                                }
                            }
                        }

                        me->CastSpell(me->GetVictim(), 109396, false);
                    }

                    events.ScheduleEvent(EVENT_CLAW_OF_GORATH_OOZE_SPIT, 2000);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_zonozz_void_of_the_unmaking : public SpellScriptLoader
{
    public:
        spell_zonozz_void_of_the_unmaking() : SpellScriptLoader("spell_zonozz_void_of_the_unmaking") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnRemove(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                {
                    target->CastSpell(target, GetSpellInfo()->Effects[EFFECT_0].BasePoints, false);

                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_VOID_OF_THE_UNMAKING_INITIALIZE);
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

class spell_zonozz_void_diffusion_damage : public SpellScriptLoader
{
    public:
        spell_zonozz_void_diffusion_damage() : SpellScriptLoader("spell_zonozz_void_diffusion_damage") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

        public:
            spell_script_impl()
                : totalTargets(0)
            { }

        private:
            uint8 totalTargets;

            void FilterTargets(WorldObjectList& unitList)
            {
                totalTargets = unitList.size();
            }

            void CorrectDamage(SpellEffIndex /*effIndex*/)
            {
                if (totalTargets)
                    SetHitDamage(int32(GetHitDamage() / totalTargets));
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CorrectDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_zonozz_void_of_the_unmaking_timer_aura : public SpellScriptLoader
{
    public:
        spell_zonozz_void_of_the_unmaking_timer_aura() : SpellScriptLoader("spell_zonozz_void_of_the_unmaking_timer_aura") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_VOID_OF_THE_UNMAKING_PHASE_DONE);
            }

            void Register()
            {
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_zonozz_void_clear_blood : public SpellScriptLoader
{
    public:
        spell_zonozz_void_clear_blood() : SpellScriptLoader("spell_zonozz_void_clear_blood") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void OnEffect(SpellEffIndex /*effIndex*/)
            {
                if (Unit* target = GetHitUnit())
                {
                    uint32 auraEntry = sSpellMgr->GetSpellForDifficultyFromSpellId(104377, target);

                    if (Aura* aura = target->GetAura(auraEntry))
                        aura->ModStackAmount(-1);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::OnEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_zonozz_whisper : public SpellScriptLoader
{
    public:
        spell_zonozz_whisper() : SpellScriptLoader("spell_zonozz_whisper") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void SendScriptText(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Player* target = GetHitPlayer();

                if (!(caster && target) || caster->GetTypeId() != TYPEID_UNIT)
                    return;

                if (Creature* zonozz = caster->ToCreature())
                    if (zonozz->IsAIEnabled())
                        zonozz->AI()->Talk(GetEffectValue(), target->GetGUID(), true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::SendScriptText, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_zonozz_disrupting_shadows : public SpellScriptLoader
{
    public:
        spell_zonozz_disrupting_shadows() : SpellScriptLoader("spell_zonozz_disrupting_shadows") { }

    private:
        class spell_zonozz_disrupting_shadows_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_zonozz_disrupting_shadows_AuraScript)

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_ENEMY_SPELL)
                    return;

                if (Unit* target = GetTarget())
                    target->CastSpell(target, 103948, true);
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(spell_zonozz_disrupting_shadows_AuraScript::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_zonozz_disrupting_shadows_AuraScript();
        }

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    uint8 minTargetsCount = 2;
                    uint8 maxTargetsCount = 3;

                    if (caster->GetMap()->Is25ManRaid())
                    {
                        minTargetsCount = 7;
                        maxTargetsCount = 10;
                    }

                    if (targets.size() <= minTargetsCount)
                        return;

                    if (targets.size() < maxTargetsCount)
                        maxTargetsCount = targets.size();

                    Trinity::Containers::RandomResizeList(targets, urand(minTargetsCount, maxTargetsCount));
                }
            }

            void Trigger(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    caster->CastCustomSpell(GetSpellInfo()->Effects[effIndex].TriggerSpell, SPELLVALUE_BASE_POINT0, GetEffectValue(), (Unit*)NULL, true);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHit += SpellEffectFn(spell_script_impl::Trigger, EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class achievement_zonozz_ping_pong_champion : public AchievementCriteriaScript
{
    public:
        achievement_zonozz_ping_pong_champion() : AchievementCriteriaScript("achievement_zonozz_ping_pong_champion") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target)
        {
            if (target && target->IsAIEnabled())
                return bool(target->GetAI()->GetData(TYPE_ACHIEVEMENT_DATA));

            return false;
        }
};

class spell_zonozz_void_of_the_unmaking_whisper : public SpellScriptLoader
{
    public:
        spell_zonozz_void_of_the_unmaking_whisper() : SpellScriptLoader("spell_zonozz_void_of_the_unmaking_whisper") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void Trigger(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    caster->CastCustomSpell(GetSpellInfo()->Effects[effIndex].TriggerSpell, SPELLVALUE_BASE_POINT0, GetEffectValue(), (Unit*)NULL, true);
            }

            void Register()
            {
                OnEffectHit += SpellEffectFn(spell_script_impl::Trigger, EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_warlord_zonozz()
{
    new boss_warlord_zonozz();
    new npc_zonozz_void_of_the_unmaking();
    new npc_zonozz_eye_of_gorath();
    new npc_zonozz_flail_of_gorath();
    new npc_zonozz_claw_of_gorath();

    new spell_zonozz_void_of_the_unmaking();
    new spell_zonozz_void_diffusion_damage();
    new spell_zonozz_void_of_the_unmaking_timer_aura();
    new spell_zonozz_void_clear_blood();
    new spell_zonozz_whisper();
    new spell_zonozz_disrupting_shadows();
    new spell_zonozz_void_of_the_unmaking_whisper();

    new achievement_zonozz_ping_pong_champion();
}

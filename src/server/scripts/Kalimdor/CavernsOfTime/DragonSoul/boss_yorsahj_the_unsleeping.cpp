#include "dragon_soul.h"
#include "Cell.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "ObjectVisitors.hpp"
#include "CreatureTextMgr.h"

enum Shared
{
    ACTION_YORSAHJ_BLOOD_COMBINATION        = 1,
    ACTION_YORSAHJ_ACTIVATE_BLOOD           = 2,
    ACTION_YORSAHJ_ENRAGE                   = 3,
    ACTION_TALK_INTRO                       = 100,

    TYPE_YORSAHJ_SHUMA_BLOOD_ADD            = 1,
    TYPE_YORSAHJ_SHUMA_BLOOD_REMOVE         = 2,
    TYPE_YORSAHJ_MANA_VOID_LEECH            = 3,
    TYPE_ACHIEVEMENT_BLACK_YELLOW           = 4,
    TYPE_ACHIEVEMENT_BLACK_BLUE             = 5,
    TYPE_ACHIEVEMENT_RED_GREEN              = 6,
    TYPE_ACHIEVEMENT_PURPLE_YELLOW          = 7,

    DATA_YORSAHJ_ACIDIC_GLOBULE             = 0,
    DATA_YORSAHJ_SHADOWED_GLOBULE           = 1,
    DATA_YORSAHJ_GLOWING_GLOBULE            = 2,
    DATA_YORSAHJ_CRIMSON_GLOBULE            = 3,
    DATA_YORSAHJ_COBALT_GLOBULE             = 4,
    DATA_YORSAHJ_DARK_GLOBULE               = 5,
};

struct Globule
{
    uint32 entry;
    Position pos;
};

static const Globule globules[6]=
{
    {55862, {-1723.757f, -2935.328f, -174.029f, 4.328f}},
    {55863, {-1663.894f, -3077.130f, -174.479f, 2.723f}},
    {55864, {-1863.986f, -2993.090f, -174.110f, 5.864f}},
    {55865, {-1662.964f, -2992.283f, -173.514f, 3.630f}},
    {55866, {-1722.604f, -3137.158f, -173.390f, 1.937f}},
    {55867, {-1808.226f, -3136.740f, -173.480f, 1.100f}},
};

static const uint32 CombinationEntry[6]=
{
    105420,
    105435,
    105436,
    105437,
    105439,
    105440,
};

static const Position RoomCenter = {-1764.67f, -3035.98f, -182.4476f, 5.05f};

#define GROUND_POSITION         -150.f

class boss_yorsahj_the_unsleeping : public CreatureScript
{
    public:
        boss_yorsahj_the_unsleeping() : CreatureScript("boss_yorsahj_the_unsleeping") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, TYPE_YORSAHJ_THE_UNSLEEPING)
                , intro(false)
                , bloods(creature)
            { }

            enum
            {
                EVENT_YORSAHJ_BLOOD_OF_SHUMA_INITIAL            = 1,
                EVENT_YORSAHJ_BLOOD_OF_SHUMA_COLOR_COMBINATION  = 2,
                EVENT_YORSAHJ_BLOOD_OF_SHUMA_DONE               = 3,
                EVENT_YORSAHJ_DIGESTIVE_ACID                    = 4,
                EVENT_YORSAHJ_DEEP_CORRUPTION                   = 5,
                EVENT_YORSAHJ_VOID_BOLT                         = 6,
                EVENT_YORSAHJ_GLOWING_VOID_BOLT                 = 7,
                EVENT_YORSAHJ_SEARING_BLOOD                     = 8,
                EVENT_YORSAHJ_SPAWNING_POOL_1                   = 9,
                EVENT_YORSAHJ_SPAWNING_POOL_2                   = 10,
                EVENT_YORSAHJ_SPAWNING_POOL_3                   = 11,
                EVENT_YORSAHJ_SPAWNING_POOL_4                   = 12,

                YORSAHJ_YELL_COLOR_COMBINATION                  = 1, // 1 to 12
                YORSAHJ_YELL_INTRO                              = 13,
                YORSAHJ_WHISPER_INTRO                           = 14,
                YORSAHJ_YELL_AGGRO                              = 15,
                YORSAHJ_WHISPER_AGGRO                           = 16,
                YORSAHJ_YELL_CALL_BLOOD_OF_SHUMA_1              = 17,
                YORSAHJ_WHISPER_CALL_BLOOD_OF_SHUMA_1           = 18,
                YORSAHJ_YELL_CALL_BLOOD_OF_SHUMA_2              = 19,
                YORSAHJ_WHISPER_CALL_BLOOD_OF_SHUMA_2           = 20,
                YORSAHJ_YELL_KILLING_A_PLAYER_1                 = 21,
                YORSAHJ_WHISPER_KILLING_A_PLAYER_1              = 22,
                YORSAHJ_YELL_KILLING_A_PLAYER_2                 = 23,
                YORSAHJ_WHISPER_KILLING_A_PLAYER_2              = 24,
                YORSAHJ_YELL_KILLING_A_PLAYER_3                 = 25,
                YORSAHJ_WHISPER_KILLING_A_PLAYER_3              = 26,
                YORSAHJ_YELL_DEATH                              = 27,
                YORSAHJ_WHISPER_DEATH                           = 28,

                YORSAHJ_TOTAL_COLOR_COMBINATION_COUNT           = 6,

                ACHIEVEMENT_BLACK_YELLOW                        = 0x1,
                ACHIEVEMENT_BLACK_BLUE                          = 0x2,
                ACHIEVEMENT_RED_GREEN                           = 0x4,
                ACHIEVEMENT_PURPLE_YELLOW                       = 0x8,

                YORSAHJ_BASIC_EVENT_ID                          = 1055312,
            };

            SummonList bloods;
            ObjectGuid globuleGUID[6];
            uint8 bloodAchievement;
            uint8 corruptionCount;
            bool isGlowing;
            bool intro;

            void InitializeAI()
            {
                memset(&globuleGUID, 0, sizeof(globuleGUID));
                me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_INTERFERE_TARGETTING, true);
                Reset();
            }

            void Reset()
            {
                _Reset();
                DespawnBlood();
                me->SetReactState(REACT_AGGRESSIVE);
                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                bloodAchievement = 0;
                corruptionCount = 0;
                isGlowing = false;
                me->m_Events.DeleteEventId(YORSAHJ_BASIC_EVENT_ID);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                instance->DoRemoveAurasDueToSpellOnPlayers(105171);
            }

            void DespawnBlood()
            {
                bloods.SetDespawnLock(true);

                for (SummonList::iterator itr = bloods.begin(); itr != bloods.end(); ++itr)
                {
                    if (Creature* blood = ObjectAccessor::GetCreature(*me, *itr))
                    {
                        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, blood);
                        blood->DespawnOrUnsummon();
                    }
                }

                bloods.Clear();
                bloods.SetDespawnLock(false);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_YORSAHJ_BLOOD_COMBINATION:
                        {
                            uint8 bloodId = urand(0, 5);
                            uint8 textId = YORSAHJ_YELL_COLOR_COMBINATION + bloodId;

                            if (IsHeroic())
                                textId += YORSAHJ_TOTAL_COLOR_COMBINATION_COUNT;

                            sCreatureTextMgr->SendChat(me, textId, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            me->CastSpell((Unit*)NULL, CombinationEntry[bloodId], true);
                        }
                        break;
                    case ACTION_TALK_INTRO:
                        {
                            if (!intro)
                            {
                                intro = true;
                                Talk(YORSAHJ_YELL_INTRO);
                                me->CastCustomSpell(109894, SPELLVALUE_BASE_POINT0, YORSAHJ_WHISPER_INTRO, (Unit*)NULL, false);
                            }
                        }
                        break;
                    case ACTION_YORSAHJ_ENRAGE:
                        me->CastSpell(me, 64238, false);
                        break;
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case TYPE_YORSAHJ_SHUMA_BLOOD_ADD:
                        AddBlood(data);
                        break;
                    case TYPE_YORSAHJ_SHUMA_BLOOD_REMOVE:
                        RemoveBlood(data);
                        break;
                }
            }

            uint32 GetData(uint32 type) const
            {
                switch (type)
                {
                    case TYPE_ACHIEVEMENT_BLACK_YELLOW:
                        return bloodAchievement & ACHIEVEMENT_BLACK_YELLOW;
                    case TYPE_ACHIEVEMENT_BLACK_BLUE:
                        return bloodAchievement & ACHIEVEMENT_BLACK_BLUE;
                    case TYPE_ACHIEVEMENT_RED_GREEN:
                        return bloodAchievement & ACHIEVEMENT_RED_GREEN;
                    case TYPE_ACHIEVEMENT_PURPLE_YELLOW:
                        return bloodAchievement & ACHIEVEMENT_PURPLE_YELLOW;
                }

                return 0;
            }

            void AddBlood(uint8 bloodId)
            {
                switch (bloodId)
                {
                    case DATA_YORSAHJ_ACIDIC_GLOBULE:
                        {
                            if (!(bloodAchievement & ACHIEVEMENT_RED_GREEN) && me->HasAura(104897))
                                bloodAchievement |= ACHIEVEMENT_RED_GREEN;

                            me->CastSpell(me, 105562, true);
                            events.ScheduleEvent(EVENT_YORSAHJ_DIGESTIVE_ACID, isGlowing ? 3500 : 8000);
                        }
                        break;
                    case DATA_YORSAHJ_SHADOWED_GLOBULE:
                        {
                            if (!(bloodAchievement & ACHIEVEMENT_PURPLE_YELLOW) && me->HasAura(104901))
                                bloodAchievement |= ACHIEVEMENT_PURPLE_YELLOW;

                            corruptionCount = 0;
                            events.ScheduleEvent(EVENT_YORSAHJ_DEEP_CORRUPTION, 5000);
                        }
                        break;
                    case DATA_YORSAHJ_GLOWING_GLOBULE:
                        {
                            if (!(bloodAchievement & ACHIEVEMENT_BLACK_YELLOW) && me->HasAura(104894))
                                bloodAchievement |= ACHIEVEMENT_BLACK_YELLOW;

                            if (!(bloodAchievement & ACHIEVEMENT_PURPLE_YELLOW) && me->HasAura(104896))
                                bloodAchievement |= ACHIEVEMENT_PURPLE_YELLOW;

                            isGlowing = true;
                            events.CancelEvent(EVENT_YORSAHJ_VOID_BOLT);
                            events.ScheduleEvent(EVENT_YORSAHJ_GLOWING_VOID_BOLT, 6000);
                        }
                        break;
                    case DATA_YORSAHJ_CRIMSON_GLOBULE:
                        {
                            if (!(bloodAchievement & ACHIEVEMENT_RED_GREEN) && me->HasAura(104898))
                                bloodAchievement |= ACHIEVEMENT_RED_GREEN;

                            events.ScheduleEvent(EVENT_YORSAHJ_SEARING_BLOOD, isGlowing ? 3500 : 6000);
                        }
                        break;
                    case DATA_YORSAHJ_COBALT_GLOBULE:
                        {
                            if (!(bloodAchievement & ACHIEVEMENT_BLACK_BLUE) && me->HasAura(104894))
                                bloodAchievement |= ACHIEVEMENT_BLACK_BLUE;

                            me->CastSpell(me, 105034, true);
                            events.RescheduleEvent(EVENT_YORSAHJ_BLOOD_OF_SHUMA_DONE, 4000);
                        }
                        break;
                    case DATA_YORSAHJ_DARK_GLOBULE:
                        {
                            if (!(bloodAchievement & ACHIEVEMENT_BLACK_YELLOW) && me->HasAura(104901))
                                bloodAchievement |= ACHIEVEMENT_BLACK_YELLOW;

                            if (!(bloodAchievement & ACHIEVEMENT_BLACK_BLUE) && me->HasAura(105027))
                                bloodAchievement |= ACHIEVEMENT_BLACK_BLUE;

                            Talk(YORSAHJ_YELL_CALL_BLOOD_OF_SHUMA_1);
                            me->CastCustomSpell(109898, SPELLVALUE_BASE_POINT0, YORSAHJ_WHISPER_CALL_BLOOD_OF_SHUMA_1, (Unit*)NULL, false);
                            me->CastSpell(me, 105600, true);
                            events.RescheduleEvent(EVENT_YORSAHJ_BLOOD_OF_SHUMA_DONE, 4000);
                            events.ScheduleEvent(EVENT_YORSAHJ_SPAWNING_POOL_1, 1500);
                        }
                        break;
                }
            }

            void RemoveBlood(uint8 bloodId)
            {
                switch (bloodId)
                {
                    case DATA_YORSAHJ_ACIDIC_GLOBULE:
                        events.CancelEvent(EVENT_YORSAHJ_DIGESTIVE_ACID);
                        break;
                    case DATA_YORSAHJ_SHADOWED_GLOBULE:
                        events.CancelEvent(EVENT_YORSAHJ_DEEP_CORRUPTION);
                        break;
                    case DATA_YORSAHJ_GLOWING_GLOBULE:
                        isGlowing = false;
                        events.CancelEvent(EVENT_YORSAHJ_GLOWING_VOID_BOLT);
                        events.ScheduleEvent(EVENT_YORSAHJ_VOID_BOLT, 6000);
                        break;
                    case DATA_YORSAHJ_CRIMSON_GLOBULE:
                        events.CancelEvent(EVENT_YORSAHJ_SEARING_BLOOD);
                        break;
                    case DATA_YORSAHJ_DARK_GLOBULE:
                        break;
                }
            }

            void SummonedCreatureDespawn(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 55862:
                    case 55863:
                    case 55864:
                    case 55865:
                    case 55866:
                    case 55867:
                        bloods.Despawn(summoned);
                        return;
                    default:
                        summons.Despawn(summoned);
                        break;
                }
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 55862:
                    case 55863:
                    case 55864:
                    case 55865:
                    case 55866:
                    case 55867:
                        summoned->SetInCombatWithZone();
                        bloods.Summon(summoned);
                        return;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void SummoneGlobule(uint8 globuleId)
            {
                me->SummonCreature(globules[globuleId].entry, globules[globuleId].pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 15000);
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/)
            {
                switch (summoned->GetEntry())
                {
                    case 55862:
                        SummoneGlobule(0);
                        break;
                    case 55863:
                        SummoneGlobule(1);
                        break;
                    case 55864:
                        SummoneGlobule(2);
                        break;
                    case 55865:
                        SummoneGlobule(3);
                        break;
                    case 55866:
                        SummoneGlobule(4);
                        break;
                    case 55867:
                        SummoneGlobule(5);
                        break;
                    default:
                        return;
                }

                bloods.Despawn(summoned);
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(YORSAHJ_YELL_AGGRO);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_YORSAHJ_ENRAGE), me->m_Events.CalculateTime(600000), true, YORSAHJ_BASIC_EVENT_ID);
                me->CastCustomSpell(109895, SPELLVALUE_BASE_POINT0, YORSAHJ_WHISPER_AGGRO, (Unit*)NULL, false);
                events.ScheduleEvent(EVENT_YORSAHJ_VOID_BOLT, 6000);
                events.ScheduleEvent(EVENT_YORSAHJ_BLOOD_OF_SHUMA_INITIAL, 3000);

                std::list<Unit*> trash;
                Trinity::AnyFriendlyUnitInObjectRangeCheck checker(me, me, 100.0f);
                Trinity::UnitListSearcher<Trinity::AnyFriendlyUnitInObjectRangeCheck> searcher(me, trash, checker);
                Trinity::VisitAllNearbyObjects(me, 100.0f, searcher);

                for (std::list<Unit*>::iterator itr = trash.begin(); itr != trash.end(); ++itr)
                    if (Creature* globule = (*itr)->ToCreature())
                        globule->SetInCombatWithZone();

                for (int i = 0; i < 6; ++i)
                    SummoneGlobule(i);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                {
                    uint8 yellId = RAND(YORSAHJ_YELL_KILLING_A_PLAYER_1, YORSAHJ_YELL_KILLING_A_PLAYER_2, YORSAHJ_YELL_KILLING_A_PLAYER_3);
                    Talk(yellId);
                    me->CastCustomSpell(109897, SPELLVALUE_BASE_POINT0, yellId + 1, (Unit*)NULL, false);
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                DespawnBlood();
                Talk(YORSAHJ_YELL_DEATH);
                me->CastCustomSpell(109896, SPELLVALUE_BASE_POINT0, YORSAHJ_WHISPER_DEATH, (Unit*)NULL, false);
                instance->DoRemoveAurasDueToSpellOnPlayers(105171);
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
                        case EVENT_YORSAHJ_BLOOD_OF_SHUMA_INITIAL:
                            me->SetReactState(REACT_PASSIVE);
                            AttackStop();
                            me->GetMotionMaster()->MovePointSmooth(RoomCenter, true, false, 0.f, RoomCenter.GetOrientation());
                            events.CancelEvent(EVENT_YORSAHJ_VOID_BOLT);
                            events.ScheduleEvent(EVENT_YORSAHJ_BLOOD_OF_SHUMA_COLOR_COMBINATION, me->GetSplineDuration());
                            break;
                        case EVENT_YORSAHJ_BLOOD_OF_SHUMA_COLOR_COMBINATION:
                            me->CastSpell(me, 105441, false);
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_SPELL_CHANNEL_OMNI);
                            events.ScheduleEvent(EVENT_YORSAHJ_BLOOD_OF_SHUMA_DONE, 33000);
                            events.ScheduleEvent(EVENT_YORSAHJ_BLOOD_OF_SHUMA_INITIAL, 90000);
                            break;
                        case EVENT_YORSAHJ_BLOOD_OF_SHUMA_DONE:
                            {
                                me->SetReactState(REACT_AGGRESSIVE);
                                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);

                                if (!isGlowing)
                                    events.ScheduleEvent(EVENT_YORSAHJ_VOID_BOLT, 6000);
                            }
                            break;
                        case EVENT_YORSAHJ_DIGESTIVE_ACID:
                            me->CastSpell(me, 105031, false);
                            events.ScheduleEvent(EVENT_YORSAHJ_DIGESTIVE_ACID, isGlowing ? 3500 : 8000);
                            break;
                        case EVENT_YORSAHJ_DEEP_CORRUPTION:
                            {
                                ++corruptionCount;
                                Talk(YORSAHJ_YELL_CALL_BLOOD_OF_SHUMA_2);
                                me->CastCustomSpell(105171, SPELLVALUE_BASE_POINT1, YORSAHJ_WHISPER_CALL_BLOOD_OF_SHUMA_2, (Unit*)NULL, false);

                                if (corruptionCount < 2)
                                    events.ScheduleEvent(EVENT_YORSAHJ_DEEP_CORRUPTION, 26000);
                            }
                            break;
                        case EVENT_YORSAHJ_VOID_BOLT:
                            me->CastSpell(me->GetVictim(), 104849, false);
                            events.ScheduleEvent(EVENT_YORSAHJ_VOID_BOLT, 6000);
                            break;
                        case EVENT_YORSAHJ_GLOWING_VOID_BOLT:
                            me->CastSpell((Unit*)NULL, 105416, false);
                            events.ScheduleEvent(EVENT_YORSAHJ_GLOWING_VOID_BOLT, 6000);
                            break;
                        case EVENT_YORSAHJ_SEARING_BLOOD:
                            me->CastSpell((Unit*)NULL, 105033, false);
                            events.ScheduleEvent(EVENT_YORSAHJ_SEARING_BLOOD, isGlowing ? 3500 : 6000);
                            break;
                        case EVENT_YORSAHJ_SPAWNING_POOL_1:
                            me->CastSpell(me, 105601, true);
                            events.ScheduleEvent(EVENT_YORSAHJ_SPAWNING_POOL_2, 1000);
                            break;
                        case EVENT_YORSAHJ_SPAWNING_POOL_2:
                            {
                                me->CastSpell((Unit*)NULL, 105636, true, NULL, NULL, me->GetGUID());

                                if (isGlowing)
                                    events.ScheduleEvent(EVENT_YORSAHJ_SPAWNING_POOL_3, 30000);
                            }
                            break;
                        case EVENT_YORSAHJ_SPAWNING_POOL_3:
                            me->CastSpell(me, 105601, true);
                            events.ScheduleEvent(EVENT_YORSAHJ_SPAWNING_POOL_4, 1000);
                            break;
                        case EVENT_YORSAHJ_SPAWNING_POOL_4:
                            me->CastSpell((Unit*)NULL, 105636, true, NULL, NULL, me->GetGUID());
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

struct blood_of_shumaAI : public ScriptedAI
{
    blood_of_shumaAI(Creature* creature, uint32 spellId)
        : ScriptedAI(creature)
        , instance(creature->GetInstanceScript())
        , bloodSpellId(spellId)
    { }

    enum
    {
        EVENT_BLOOD_RESTORE_SCALE       = 1,
        EVENT_BLOOD_MOVE_TO_YORSAHJ     = 2,
        EVENT_BLOOD_REACH_YORSAHJ       = 3,

        BLOOD_INVIS_MODEL_ID            = 15435,
    };

    InstanceScript* instance;
    EventMap events;
    uint32 bloodSpellId;
    bool fusing;

    void InitializeAI()
    {
        ASSERT(instance);
        ASSERT(me->IsSummon());
        Reset();
        SetImmuneToPullPushEffects(true);
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_INTERFERE_TARGETTING, true);
        me->SetDisplayId(BLOOD_INVIS_MODEL_ID);
        me->SetObjectScale(0.1f);
        me->SetReactState(REACT_PASSIVE);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->setActive(true);
    }

    void Reset()
    {
        events.Reset();
        fusing = false;
    }

    virtual bool DoActionExtra(uint32 /*action*/)
    {
        return false;
    }

    void DoAction(int32 action)
    {
        if (action == ACTION_YORSAHJ_ACTIVATE_BLOOD)
        {
            if (!DoActionExtra(ACTION_YORSAHJ_ACTIVATE_BLOOD))
                me->CastSpell(me, bloodSpellId, false);

            me->CastSpell(me, 103968, false);
            me->SetDisplayId(me->GetNativeDisplayId());
            events.ScheduleEvent(EVENT_BLOOD_RESTORE_SCALE, 2000);
        }
    }

    void JustDied(Unit* killer)
    {
        events.Reset();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

        if (killer != me)
            me->CastSpell((Unit*)NULL, 105904, false);
    }

    void UpdateAI(uint32 diff)
    {
        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BLOOD_RESTORE_SCALE:
                    me->SetObjectScale(1.f);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                    events.ScheduleEvent(EVENT_BLOOD_MOVE_TO_YORSAHJ, 1500);
                    break;
                case EVENT_BLOOD_MOVE_TO_YORSAHJ:
                    {
                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        {
                            float dist = me->GetExactDist(summoner);
                            float speed = dist / 22;
                            me->GetMotionMaster()->MovePointSmooth(*summoner, true, false, speed);
                            events.ScheduleEvent(EVENT_BLOOD_REACH_YORSAHJ, 22000);
                        }
                    }
                    break;
                case EVENT_BLOOD_REACH_YORSAHJ:
                    {
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);

                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        {
                            me->Kill(me);
                            me->CastCustomSpell(103969, SPELLVALUE_BASE_POINT0, bloodSpellId, summoner, true);

                        }
                    }
                    break;
            }
        }
    }
};

class npc_yorsahj_acidic_globule : public CreatureScript
{
    public:
        npc_yorsahj_acidic_globule() : CreatureScript("npc_yorsahj_acidic_globule") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public blood_of_shumaAI
        {
            creature_script_impl(Creature* creature) : blood_of_shumaAI(creature, 104898) { }
        };
};

class npc_yorsahj_shadowed_globule : public CreatureScript
{
    public:
        npc_yorsahj_shadowed_globule() : CreatureScript("npc_yorsahj_shadowed_globule") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public blood_of_shumaAI
        {
            creature_script_impl(Creature* creature) : blood_of_shumaAI(creature, 104896) { }

            bool DoActionExtra(uint32 action)
            {
                if (action == ACTION_YORSAHJ_ACTIVATE_BLOOD)
                    me->CastSpell(me, 105850, false);

                return false;
            }
        };
};

class npc_yorsahj_glowing_globule : public CreatureScript
{
    public:
        npc_yorsahj_glowing_globule() : CreatureScript("npc_yorsahj_glowing_globule") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public blood_of_shumaAI
        {
            creature_script_impl(Creature* creature) : blood_of_shumaAI(creature, 104901) { }
        };
};

class npc_yorsahj_crimson_globule : public CreatureScript
{
    public:
        npc_yorsahj_crimson_globule() : CreatureScript("npc_yorsahj_crimson_globule") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public blood_of_shumaAI
        {
            creature_script_impl(Creature* creature) : blood_of_shumaAI(creature, 104897) { }
        };
};

class npc_yorsahj_dark_globule : public CreatureScript
{
    public:
        npc_yorsahj_dark_globule() : CreatureScript("npc_yorsahj_dark_globule") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public blood_of_shumaAI
        {
            creature_script_impl(Creature* creature) : blood_of_shumaAI(creature, 104894) { }
        };
};

class npc_yorsahj_cobalt_globule : public CreatureScript
{
    public:
        npc_yorsahj_cobalt_globule() : CreatureScript("npc_yorsahj_cobalt_globule") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public blood_of_shumaAI
        {
            creature_script_impl(Creature* creature) : blood_of_shumaAI(creature, 105027) { }

            bool DoActionExtra(uint32 action)
            {
                if (action == ACTION_YORSAHJ_ACTIVATE_BLOOD)
                    me->CastSpell(me, 104900, false);

                return true;
            }
        };
};

class npc_yorsahj_mana_void : public CreatureScript
{
    public:
        npc_yorsahj_mana_void() : CreatureScript("npc_yorsahj_mana_void") { }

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
                EVENT_MANA_VOID_KNOCK       = 1,
                EVENT_MANA_VOID_FALL        = 2,
                EVENT_MANA_VOID_FALLEN      = 3,
                EVENT_MANA_VOID_MOVING      = 4,
            };

            EventMap events;
            uint32 leechedMana;
            bool done;

            void Reset()
            {
                done = false;
                leechedMana = 0;
                me->CastSpell(me, 105527, false);
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            }

            void IsSummonedBy(Unit* /*summoner*/)
            {
                me->CastSpell((Unit*)NULL, 105530, false);

                float x, y, z, x_, y_;
                float angle = me->GetOrientation();
                me->GetPosition(x, y, z);
                G3D::Vector3 vertice(x, y, z);
                Movement::MoveSplineInit init(me);
                init.Path().push_back(vertice);

                for (int j = 0; j < 8; ++j)
                {
                    x_ = x + 5.f * std::cos(angle);
                    y_ = y + 5.f * std::sin(angle);
                    vertice.x = x_;
                    vertice.y = y_;
                    vertice.z = z;
                    init.Path().push_back(vertice);
                    angle += M_PI / 4;

                    if (angle > M_PI * 2)
                        angle -= M_PI * 2;
                }

                init.SetVelocity(10.f);
                init.SetSmooth();
                init.SetUncompressed();
                init.Launch();
                events.ScheduleEvent(EVENT_MANA_VOID_KNOCK, me->GetSplineDuration());
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    if (!done)
                    {
                        done = true;
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                        events.Reset();
                        me->StopMoving();
                        DragonSoul::RemoveAllAurasFromCreature(me);
                        me->CastCustomSpell(105539, SPELLVALUE_BASE_POINT0, leechedMana, (Unit*)NULL, true);
                        me->SetDisplayId(11686);
                        me->DespawnOrUnsummon(2000);
                    }
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_YORSAHJ_MANA_VOID_LEECH)
                    leechedMana += data;
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MANA_VOID_KNOCK:
                            me->StopMoving();
                            me->CastSpell(me, 105528, false);
                            events.ScheduleEvent(EVENT_MANA_VOID_FALL, me->GetSplineDuration());
                            break;
                        case EVENT_MANA_VOID_FALL:
                            me->SetCanFly(false);
                            me->SetDisableGravity(false);
                            me->GetMotionMaster()->MoveFall();
                            events.ScheduleEvent(EVENT_MANA_VOID_FALLEN, me->GetSplineDuration() + 500);
                            break;
                        case EVENT_MANA_VOID_FALLEN:
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                            events.ScheduleEvent(EVENT_MANA_VOID_MOVING, 500);
                            break;
                        case EVENT_MANA_VOID_MOVING:
                            {
                                float x, y, x_, y_, z_;
                                float dist = frand(10.f, 20.f);
                                float angle = frand(-M_PI, M_PI);
                                me->GetHomePosition().GetPosition(x, y);
                                x_ = x + dist * std::cos(angle);
                                y_ = y + dist * std::sin(angle);
                                z_ = me->GetMap()->GetHeight(x, y, me->GetPositionZ() + 25.f);
                                me->GetMotionMaster()->MovePointSmooth(x_, y_, z_);
                                events.ScheduleEvent(EVENT_MANA_VOID_MOVING, me->GetSplineDuration() + urand(500, 1500));
                            }
                            break;
                    }
                }
            }
        };
};

class npc_yorsahj_forgotten_one : public CreatureScript
{
    public:
        npc_yorsahj_forgotten_one() : CreatureScript("npc_yorsahj_forgotten_one") { }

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
                EVENT_FORGOTTEN_ONE_EWAKE           = 1,
                EVENT_FORGOTTEN_ONE_PSYCHIC_SLICE   = 2,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
                me->SetReactState(REACT_PASSIVE);
                me->CastSpell(me, 64481, false);
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CastSpell(me, 105634, false);
                events.ScheduleEvent(EVENT_FORGOTTEN_ONE_EWAKE, 4000);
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

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FORGOTTEN_ONE_EWAKE:
                            me->SetReactState(REACT_AGGRESSIVE);
                            me->CastSpell((Unit*)NULL, 105695, false);
                            events.ScheduleEvent(EVENT_FORGOTTEN_ONE_PSYCHIC_SLICE, urand(3000, 7000));
                            break;
                        case EVENT_FORGOTTEN_ONE_PSYCHIC_SLICE:
                            me->CastSpell(me->GetVictim(), 108354, false);
                            events.ScheduleEvent(EVENT_FORGOTTEN_ONE_PSYCHIC_SLICE, urand(7000, 14000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_yorsahj_blood_of_shuma : public SpellScriptLoader
{
    public:
        spell_yorsahj_blood_of_shuma(const char* scriptName, uint8 bloodData, uint16 auraEffect)
            : SpellScriptLoader(scriptName)
            , _bloodData(bloodData)
            , _auraEffect(auraEffect)
        { }

        const uint8 _bloodData;
        const uint16 _auraEffect;

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

        public:
            aura_script_impl(uint8 bloodData, uint16 auraEffect)
                : _bloodData(bloodData)
                , _auraEffect(auraEffect)
            { }

        private:
            const uint8 _bloodData;
            const uint16 _auraEffect;

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                    if (target->IsAIEnabled())
                        target->GetAI()->SetData(TYPE_YORSAHJ_SHUMA_BLOOD_ADD, _bloodData);
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                    if (target->IsAIEnabled())
                        target->GetAI()->SetData(TYPE_YORSAHJ_SHUMA_BLOOD_REMOVE, _bloodData);
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, _auraEffect, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, _auraEffect, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl(_bloodData, _auraEffect);
        }
};

struct GlobuleVisualEffect
{
    uint32 longEffectEntry;
    uint32 shortEffectEntry;
    float x;
    float y;
    float z;
};

static const GlobuleVisualEffect GlobuleVisual[6]=
{
    {22140, 22160, -1662.60f, -3077.64f, -174.226f},
    {22139, 22162, -1866.51f, -2992.38f, -173.437f},
    {22137, 22161, -1662.19f, -2992.61f, -173.500f},
    {22138, 22155, -1721.78f, -2931.94f, -173.119f},
    {22077, 22159, -1808.32f, -3137.28f, -173.415f},
    {15746, 22163, -1722.57f, -3138.69f, -173.207f},
};

class spell_yorsahj_color_combination : public SpellScriptLoader
{
    class ColorCombinationFilter
    {
        public:
            ColorCombinationFilter(uint32 exceptEntry) : _exceptEntry(exceptEntry) { }

            bool operator()(WorldObject* target)
            {
                return target->GetEntry() == _exceptEntry;
            }

        private:
            uint32 _exceptEntry;
    };

    public:
        spell_yorsahj_color_combination(const char* scriptName, uint32 entry)
            : SpellScriptLoader(scriptName)
            , _heroicTargetEntry(entry)
        { }

        uint32 _heroicTargetEntry;

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl(uint32 entry) : _heroicTargetEntry(entry) { }

        private:
            const uint32 _heroicTargetEntry;

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    if (!caster->GetMap()->IsHeroic())
                        targets.remove_if(ColorCombinationFilter(_heroicTargetEntry));
            }

            void ExtraEffectLaunch(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                uint8 globuleId;

                switch (target->GetEntry())
                {
                    case 55863: globuleId = 0; break;
                    case 55864: globuleId = 1; break;
                    case 55865: globuleId = 2; break;
                    case 55862: globuleId = 3; break;
                    case 55867: globuleId = 4; break;
                    case 55866: globuleId = 5; break;
                    default:
                        return;
                }

                caster->SendPlaySpellVisual((Unit*)NULL, GlobuleVisual[globuleId].x, GlobuleVisual[globuleId].y, GlobuleVisual[globuleId].z, 35, GlobuleVisual[globuleId].longEffectEntry);
                caster->SendPlaySpellVisual((Unit*)NULL, GlobuleVisual[globuleId].x, GlobuleVisual[globuleId].y, GlobuleVisual[globuleId].z, 10, GlobuleVisual[globuleId].shortEffectEntry);
            }

            void ExtraEffectHit(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_YORSAHJ_ACTIVATE_BLOOD);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffectLaunch, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffectHit, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl(_heroicTargetEntry);
        }
};

class spell_yorsahj_color_combination_selector : public SpellScriptLoader
{
    public:
        spell_yorsahj_color_combination_selector() : SpellScriptLoader("spell_yorsahj_color_combination_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    if (caster->IsAIEnabled())
                        caster->GetAI()->DoAction(ACTION_YORSAHJ_BLOOD_COMBINATION);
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

class spell_yorsahj_bestow_blood : public SpellScriptLoader
{
    public:
        spell_yorsahj_bestow_blood() : SpellScriptLoader("spell_yorsahj_bestow_blood") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                TC_LOG_INFO("server", "im here");
                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, GetEffectValue(), true);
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

class DisplayIdFilter
{
    public:
        DisplayIdFilter() { }

        bool operator()(WorldObject* object)
        {
            if (Unit* target = object->ToUnit())
                return target->GetDisplayId() != target->GetNativeDisplayId();

            return true;
        }
};

class spell_yorsahj_completely_fused : public SpellScriptLoader
{
    public:
        spell_yorsahj_completely_fused() : SpellScriptLoader("spell_yorsahj_completely_fused") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                targets.remove_if(DisplayIdFilter());
                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets = sharedTargets;
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_yorsahj_fusing_vapors_heal : public SpellScriptLoader
{
    public:
        spell_yorsahj_fusing_vapors_heal() : SpellScriptLoader("spell_yorsahj_fusing_vapors_heal") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                targets.remove_if(DisplayIdFilter());
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_yorsahj_fusing_vapors_proc : public SpellScriptLoader
{
    public:
        spell_yorsahj_fusing_vapors_proc() : SpellScriptLoader("spell_yorsahj_fusing_vapors_proc") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            bool CheckProc(ProcEventInfo &eventInfo)
            {
                Unit* target = eventInfo.GetActionTarget();
                return target && target->GetHealthPct() <= 50;
            }

            void Register()
            {
                DoCheckProc += AuraCheckProcFn(aura_script_impl::CheckProc);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

static const Position DigestiveAcid[8]=
{
    {-1806.90f, -3135.52f, -121.383f, 0.0f},
    {-1870.76f, -3076.85f, -120.753f, 0.0f},
    {-1865.59f, -2993.07f, -121.478f, 0.0f},
    {-1804.50f, -2939.47f, -122.198f, 0.0f},
    {-1724.52f, -2936.93f, -122.065f, 0.0f},
    {-1667.37f, -2994.39f, -122.351f, 0.0f},
    {-1669.25f, -3073.93f, -122.173f, 0.0f},
    {-1722.34f, -3136.12f, -121.549f, 0.0f},
};

class spell_yorsahj_digestive_acid : public SpellScriptLoader
{
    public:
        spell_yorsahj_digestive_acid() : SpellScriptLoader("spell_yorsahj_digestive_acid") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            enum
            {
                DIGESTIVE_ACID_SPELL_VISUAL = 22101,
            };

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    for (int i = 0; i < 8; ++i)
                        caster->SendPlaySpellVisual((Unit*)NULL, DigestiveAcid[i].GetPositionX(), DigestiveAcid[i].GetPositionY(), DigestiveAcid[i].GetPositionZ(), 10, DIGESTIVE_ACID_SPELL_VISUAL);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_yorsahj_digestive_acid_selector : public SpellScriptLoader
{
    public:
        spell_yorsahj_digestive_acid_selector() : SpellScriptLoader("spell_yorsahj_digestive_acid_selector") { }

    private:
        class AcidFilter
        {
            public:
                AcidFilter(Unit* boss) : _boss(boss) { }

                bool operator()(WorldObject* target)
                {
                    if (_boss->GetVictim() == target)
                        return true;

                    if (Player* player = target->ToPlayer())
                    {
                        switch (player->GetActiveTalentTree())
                        {
                            case TALENT_TREE_PALADIN_HOLY:
                            case TALENT_TREE_HUNTER_BEAST_MASTERY:
                            case TALENT_TREE_HUNTER_MARKSMANSHIP:
                            case TALENT_TREE_HUNTER_SURVIVAL:
                            case TALENT_TREE_PRIEST_DISCIPLINE:
                            case TALENT_TREE_PRIEST_HOLY:
                            case TALENT_TREE_PRIEST_SHADOW:
                            case TALENT_TREE_SHAMAN_ELEMENTAL:
                            case TALENT_TREE_SHAMAN_RESTORATION:
                            case TALENT_TREE_MAGE_ARCANE:
                            case TALENT_TREE_MAGE_FIRE:
                            case TALENT_TREE_MAGE_FROST:
                            case TALENT_TREE_WARLOCK_AFFLICTION:
                            case TALENT_TREE_WARLOCK_DEMONOLOGY:
                            case TALENT_TREE_WARLOCK_DESTRUCTION:
                            case TALENT_TREE_DRUID_BALANCE:
                            case TALENT_TREE_DRUID_RESTORATION:
                                return true;
                            default:
                                return false;
                        }
                    }

                    return true;
                }

            private:
                Unit* _boss;
        };

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    if (targets.size() > 1)
                    {
                        WorldObject* target = targets.front();
                        targets.remove_if(AcidFilter(caster));

                        Trinity::Containers::RandomResizeList(targets, 1);

                        if (targets.empty())
                            targets.push_back(target);
                    }
                }
            }

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_yorsahj_deep_corruption : public SpellScriptLoader
{
    public:
        spell_yorsahj_deep_corruption() : SpellScriptLoader("spell_yorsahj_deep_corruption") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnPeriodic(AuraEffect const* /*aurEff*/)
            {
                if (GetStackAmount() >= 5)
                {
                    if (Unit* target = GetTarget())
                        target->CastSpell((Unit*)NULL, 105173, true);

                    Remove(AURA_REMOVE_BY_DEFAULT);
                }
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

class spell_yorsahj_searing_blood : public SpellScriptLoader
{
    public:
        spell_yorsahj_searing_blood() : SpellScriptLoader("spell_yorsahj_searing_blood") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    return;

                if (Unit* caster = GetCaster())
                {
                    targets.sort(Trinity::ObjectDistanceOrderPred(caster, false));
                    uint8 count = caster->GetMap()->Is25ManRaid() ? 9 : 3;

                    if (targets.size() > count)
                        targets.resize(count);
                }
            }

            void CorrectDamage(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                float dist = target->GetExactDist(caster);
                int32 damage = GetHitDamage();
                damage += int32(damage * dist / 50.f);
                SetHitDamage(damage);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CorrectDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_yorsahj_summon_mana_void : public SpellScriptLoader
{
    public:
        spell_yorsahj_summon_mana_void() : SpellScriptLoader("spell_yorsahj_summon_mana_void") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                Position offset = {0.0f, 0.0f, 25.f, 0.0f};
                const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
                GetHitDest()->RelocateOffset(offset);
            }

            void Register()
            {
                OnEffectLaunch += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class ManaFilter
{
    public:
        ManaFilter() { }

        bool operator()(WorldObject* object)
        {
            if (Player* player = object->ToPlayer())
            {
                switch (player->GetActiveTalentTree())
                {
                    case TALENT_TREE_WARRIOR_ARMS:
                    case TALENT_TREE_WARRIOR_FURY:
                    case TALENT_TREE_WARRIOR_PROTECTION:
                    case TALENT_TREE_PALADIN_PROTECTION:
                    case TALENT_TREE_PALADIN_RETRIBUTION:
                    case TALENT_TREE_ROGUE_ASSASSINATION:
                    case TALENT_TREE_ROGUE_COMBAT:
                    case TALENT_TREE_ROGUE_SUBTLETY:
                    case TALENT_TREE_DEATH_KNIGHT_BLOOD:
                    case TALENT_TREE_DEATH_KNIGHT_FROST:
                    case TALENT_TREE_DEATH_KNIGHT_UNHOLY:
                    case TALENT_TREE_SHAMAN_ENHANCEMENT:
                    case TALENT_TREE_DRUID_FERAL_COMBAT:
                    case TALENT_TREE_HUNTER_BEAST_MASTERY:
                    case TALENT_TREE_HUNTER_MARKSMANSHIP:
                    case TALENT_TREE_HUNTER_SURVIVAL:
                        return true;
                    default:
                        return false;
                }
            }

            return true;
        }
};

class spell_yorsahj_mana_void_leech : public SpellScriptLoader
{
    public:
        spell_yorsahj_mana_void_leech() : SpellScriptLoader("spell_yorsahj_mana_void_leech") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                targets.remove_if(ManaFilter());
                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets.swap(sharedTargets);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnPeriodic(AuraEffect const* aurEff)
            {
                PreventDefaultAction();
                Unit* target = GetTarget();
                Unit* caster = GetCaster();

                if (!(caster && target && caster->IsAIEnabled()))
                    return;

                int32 amount = target->GetMaxPower(POWER_MANA) / 4;
                int32 manaAmount = target->GetPower(POWER_MANA);

                if (manaAmount < amount)
                {
                    amount = manaAmount;
                    manaAmount = 0;
                }
                else
                    manaAmount -= amount;

                target->SetPower(POWER_MANA, manaAmount);
                const_cast<AuraEffect*>(aurEff)->SetAmount(amount);
                caster->GetAI()->SetData(TYPE_YORSAHJ_MANA_VOID_LEECH, amount);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_MANA_LEECH);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_yorsahj_mana_diffusion : public SpellScriptLoader
{
    public:
        spell_yorsahj_mana_diffusion() : SpellScriptLoader("spell_yorsahj_mana_diffusion") { }

    private:
        class spell_script_impl : public SpellScript
        {
        public:
            spell_script_impl() : targetsCount(0) { }

        private:
            PrepareSpellScript(spell_script_impl);

            uint8 targetsCount;

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove_if(ManaFilter());
                targetsCount = targets.size();
            }

            void CorrectMana(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                if (targetsCount != 0)
                {
                    int32 manaCount = GetSpellValue()->EffectBasePoints[effIndex];
                    manaCount = int32(manaCount / targetsCount);
                    caster->EnergizeBySpell(target, GetSpellInfo()->Id, manaCount, POWER_MANA);
                }
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CorrectMana, EFFECT_0, SPELL_EFFECT_ENERGIZE);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_yorsahj_summon_corrupted_minions : public SpellScriptLoader
{
    public:
        spell_yorsahj_summon_corrupted_minions() : SpellScriptLoader("spell_yorsahj_summon_corrupted_minions") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                if (Unit* caster = GetCaster())
                {
                    float x, y, z;
                    const_cast<WorldLocation*>(GetExplTargetDest())->GetPosition(x, y);
                    z = caster->GetMap()->GetHeight(caster->GetPhaseMask(), x, y, GROUND_POSITION, true, 50.0f);
                    const_cast<WorldLocation*>(GetExplTargetDest())->Relocate(x, y, z);
                    GetHitDest()->Relocate(x, y, z);
                }
            }

            void Register()
            {
                OnEffectLaunch += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_yorsahj_whisper : public SpellScriptLoader
{
    public:
        spell_yorsahj_whisper() : SpellScriptLoader("spell_yorsahj_whisper") { }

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

                if (Creature* yorsahj = caster->ToCreature())
                    if (yorsahj->IsAIEnabled())
                        yorsahj->AI()->Talk(GetEffectValue(), target->GetGUID(), true);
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

class achievement_yorsahj_taste_the_rainbow : public AchievementCriteriaScript
{
    public:
        achievement_yorsahj_taste_the_rainbow() : AchievementCriteriaScript("achievement_yorsahj_taste_the_rainbow") { }

        bool OnCheck(uint32 criteriaId, uint64 /*miscValue*/, Player* /*player*/, Unit* target)
        {
            if (target && target->IsAIEnabled())
            {
                switch (criteriaId)
                {
                    case 18495:
                        return bool(target->GetAI()->GetData(TYPE_ACHIEVEMENT_BLACK_YELLOW));
                    case 18496:
                        return bool(target->GetAI()->GetData(TYPE_ACHIEVEMENT_RED_GREEN));
                    case 18497:
                        return bool(target->GetAI()->GetData(TYPE_ACHIEVEMENT_BLACK_BLUE));
                    case 18498:
                        return bool(target->GetAI()->GetData(TYPE_ACHIEVEMENT_PURPLE_YELLOW));
                }
            }

            return false;
        }
};

class spell_yorsahj_deep_corruption_whisper : public SpellScriptLoader
{
    public:
        spell_yorsahj_deep_corruption_whisper() : SpellScriptLoader("spell_yorsahj_deep_corruption_whisper") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            bool CheckProc(ProcEventInfo &eventInfo)
            {
                if (eventInfo.GetSpellInfo()->SpellFamilyName == SPELLFAMILY_GENERIC)
                    return false;

                switch (eventInfo.GetSpellInfo()->Id)
                {
                    case 34299: // Leader of the Pack
                    case 53652: // Beacon of Light
                    case 86273: // Illuminated Healing (Rank 1)
                    case 633:   // Lay on Hands
                    case 85673: // Word of Glory
                    case 19236: // Desperate Prayer
                    case 48153: // Guardian Spirit
                    case 33110: // Prayer of Mending
                    case 2944:  // Devouring Plague
                    case 379:   // Earth Shield
                    case 51945: // Earthliving
                    case 45470: // Death Strike
                    case 48743: // Death Pact
                    case 48982: // Rune Tap
                    case 47633: // Death Coil
                    case 53353: // Chimera Shot
                    case 73651: // Recuperate
                    case 6262:  // Healthstone
                    case 34428: // Victory Rush
                    case 87736: // Healing Stream Totem
                    case 86452: // Holy Radiance Periodic
                    case 88686: // Holy Word: Sanctuary Heal
                    case 73921: // Healing Rain Heal
                    case 83505: // Healing Rain Heal
                        return false;
                }

                return true;
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    target->RemoveAura(103628);
            }

            void Register()
            {
                DoCheckProc += AuraCheckProcFn(aura_script_impl::CheckProc);
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }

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

class spell_yorsahj_trash_mana_void_leech : public SpellScriptLoader
{
    public:
        spell_yorsahj_trash_mana_void_leech() : SpellScriptLoader("spell_yorsahj_trash_mana_void_leech") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                targets.remove_if(ManaFilter());
                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets.swap(sharedTargets);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_yorsahj_the_unsleeping()
{
    new boss_yorsahj_the_unsleeping();
    new npc_yorsahj_acidic_globule();
    new npc_yorsahj_shadowed_globule();
    new npc_yorsahj_glowing_globule();
    new npc_yorsahj_crimson_globule();
    new npc_yorsahj_dark_globule();
    new npc_yorsahj_cobalt_globule();
    new npc_yorsahj_mana_void();
    new npc_yorsahj_forgotten_one();

    new spell_yorsahj_blood_of_shuma("spell_yorsahj_blood_of_shuma_acidic", DATA_YORSAHJ_ACIDIC_GLOBULE, SPELL_AURA_DUMMY);
    new spell_yorsahj_blood_of_shuma("spell_yorsahj_blood_of_shuma_shadowed", DATA_YORSAHJ_SHADOWED_GLOBULE, SPELL_AURA_DUMMY);
    new spell_yorsahj_blood_of_shuma("spell_yorsahj_blood_of_shuma_glowing", DATA_YORSAHJ_GLOWING_GLOBULE, SPELL_AURA_MOD_MELEE_HASTE);
    new spell_yorsahj_blood_of_shuma("spell_yorsahj_blood_of_shuma_crimson", DATA_YORSAHJ_CRIMSON_GLOBULE, SPELL_AURA_DUMMY);
    new spell_yorsahj_blood_of_shuma("spell_yorsahj_blood_of_shuma_cobalt", DATA_YORSAHJ_COBALT_GLOBULE, SPELL_AURA_DUMMY);
    new spell_yorsahj_blood_of_shuma("spell_yorsahj_blood_of_shuma_dark", DATA_YORSAHJ_DARK_GLOBULE, SPELL_AURA_DUMMY);
    new spell_yorsahj_color_combination("spell_yorsahj_color_combination_heroic_black", 55867);
    new spell_yorsahj_color_combination("spell_yorsahj_color_combination_heroic_blue", 55866);
    new spell_yorsahj_color_combination("spell_yorsahj_color_combination_heroic_green", 55862);
    new spell_yorsahj_color_combination("spell_yorsahj_color_combination_heroic_purple", 55863);
    new spell_yorsahj_color_combination("spell_yorsahj_color_combination_heroic_yellow", 55864);
    new spell_yorsahj_color_combination_selector();
    new spell_yorsahj_bestow_blood();
    new spell_yorsahj_completely_fused();
    new spell_yorsahj_fusing_vapors_heal();
    new spell_yorsahj_fusing_vapors_proc();
    new spell_yorsahj_digestive_acid();
    new spell_yorsahj_digestive_acid_selector();
    new spell_yorsahj_deep_corruption();
    new spell_yorsahj_searing_blood();
    new spell_yorsahj_summon_mana_void();
    new spell_yorsahj_mana_void_leech();
    new spell_yorsahj_mana_diffusion();
    new spell_yorsahj_summon_corrupted_minions();
    new spell_yorsahj_whisper();
    new spell_yorsahj_deep_corruption_whisper();

    new achievement_yorsahj_taste_the_rainbow();
}

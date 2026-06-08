#include "dragon_soul.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "MapEvents.h"
#include "Vehicle.h"
#include "CreatureTextMgr.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "ObjectVisitors.hpp"

enum
{
    TYPE_SPAWNER_STATE                  = 1,
    TYPE_ABSORB_BLOOD                   = 2,
    TYPE_TENDONS_ID                     = 3,
    TYPE_BLOOD_CORRUPTION_DURATION      = 4,
    TYPE_BLOOD_CORRUPTION_SIDE          = 5,
    TYPE_TRIGGER_BLOOD_CORRUPTION       = 6,
    TYPE_BLOOD_CORRUPTION_EXCEPT_GUID   = 7,
    TYPE_CORRUPTION_PARAM_ID            = 8,

    DATA_ACTIVATED                      = 1,
    DATA_DEACTIVATED                    = 2,
    SIDE_LEFT                           = 1,
    SIDE_RIGHT                          = 2,
    BLOOD_DEATH                         = 1,
    BLOOD_EARTH                         = 2,

    RESIDUE_STATE_DEACTIVATED           = 0,
    RESIDUE_STATE_PREPARED              = 1,
    RESIDUE_STATE_ACTIVATED             = 2,

    ACTION_ACTIVATE_SPAWNER             = -1,
    ACTION_ENERGIZE                     = -2,
    ACTION_ROLL_LEFT                    = -3,
    ACTION_ROLL_RIGHT                   = -4,
    ACTION_ROLL_BREAK                   = -5,
    ACTION_ACTIVATE_TENDONS             = -6,
    ACTION_NUCLEAR_BLAST                = -7,
    ACTION_BREACH_ARMOR_SEALED          = -8,
    ACTION_SLAIN_TENDONS                = -9,
    ACTION_NUCLEAR_BLAST_SCRIPT         = -10,
    ACTION_SUMMON_TENTACLE              = -11,
    ACTION_ENTER_EVADE                  = -12,
    ACTION_CORRUPTION_DIED              = -13,
    ACTION_SPAWNER_ACTIVATED            = -14,

    ROLL_LEFT                           = 0x1,
    ROLL_RIGHT                          = 0x2,
    ROLL_BREAK                          = 0x4,
    ROLL_PUSH                           = 0x8,
};

struct PlateEntry
{
    uint32 entry;
    float x;
    float y;
    float z;
    float o;
};

const PlateEntry Plates[3]=
{
    {209623, -13855.040f, -13639.740f, 267.866f, 1.588f},
    {209631, -13854.960f, -13619.110f, 269.869f, 1.588f},
    {209632, -13855.390f, -13597.760f, 272.356f, 1.588f},
};

const Position SpawnerSP[8]=
{
    {-13868.520f, -13654.070f, 262.863f, 0.017f},
    {-13868.490f, -13667.300f, 261.918f, 0.035f},
    {-13842.760f, -13654.450f, 263.187f, 3.142f},
    {-13841.600f, -13666.980f, 262.085f, 3.107f},
    {-13841.380f, -13635.000f, 265.296f, 3.054f},
    {-13866.930f, -13638.320f, 264.802f, 6.248f},
    {-13839.630f, -13614.450f, 266.387f, 3.054f},
    {-13870.450f, -13614.300f, 266.894f, 6.231f},
};

const Position BurningTendonsSP[3][2]=
{
    {{-13862.800f, -13645.010f, 265.752f, 1.571f},{-13846.800f, -13644.700f, 265.789f, 1.571f}},
    {{-13862.600f, -13626.300f, 266.590f, 1.571f},{-13846.600f, -13626.000f, 266.639f, 1.571f}},
    {{-13862.600f, -13604.900f, 269.227f, 1.571f},{-13846.600f, -13604.660f, 269.174f, 1.571f}},
};

struct CorruptionEntry
{
    uint32 entry;
    uint8 param;
    Position pos;
};

const CorruptionEntry CorruptionSP[4]=
{
    {53891, 0, {-13868.500f, -13654.040f, 263.482f, 2.356f}},
    {53891, 0, {-13842.790f, -13654.100f, 263.965f, 5.847f}},
    {56161, 1, {-13868.620f, -13667.270f, 262.836f, 0.070f}},
    {56162, 2, {-13841.070f, -13666.910f, 262.795f, 3.019f}},
};

namespace Spine
{
    void ClearAurasOnPlayers(Unit* owner, InstanceScript* instance)
    {
        if (!(owner && instance))
            return;

        uint32 fieryGripSpellEntry = sSpellMgr->GetSpellIdForDifficulty(105490, owner);
        uint32 plasmaSpellEntry = sSpellMgr->GetSpellIdForDifficulty(105479, owner);

        uint32 const aurasToRemove[]=
        {
            106200,
            106199,
            106213,
            106005,
            fieryGripSpellEntry,
            plasmaSpellEntry,
        };

        instance->DoRemoveAurasDueToSpellOnPlayers(std::begin(aurasToRemove), std::end(aurasToRemove));
    }
};

class boss_spine_of_deathwing : public CreatureScript
{
    public:
        boss_spine_of_deathwing() : CreatureScript("boss_spine_of_deathwing") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, TYPE_SPINE_OF_DEATHWING)
                , amalgamations(creature)
            { }

            enum
            {
                EVENT_ROLL_START        = 1,
                EVENT_ROLL_PUSH         = 2,
                EVENT_ROLL_DONE         = 3,
                EVENT_RAND_SPEACH       = 4,
                EVENT_SPAWN_SLIME       = 5,

                ACTION_START_ENCOUNTER  = 1,
                ACTION_RESET_ENCOUNTER  = 2,
                ACTION_CHECK_PLAYERS    = 3,

                TYPE_TALK_TEXT_ID       = 1,

                ROLL_TO_LEFT            = 0x0,
                ROLL_LEFT_TO_RIGHT      = 0x1,
                ROLL_RIGHT_TO_LEFT      = 0x2,
                ROLL_TO_RIGHT           = 0x4,
                ROLL_DONE               = 0x8,

                SPINE_EVENT_ID          = 1053879,
                CHECK_PLAYERS_ID        = 1234568,
            };

            SummonList amalgamations;
            ObjectGuid platesGUID[3];
            ObjectGuid spawnerGUID[8];
            ObjectGuid tendonsGUID[3][2];
            uint32 bloodSpawnTimer;
            uint8 rollSide;
            uint8 tendonsPairCount;
            uint8 activeSpawnerCount;
            uint8 activeCorruptionCount;
            uint8 rollAchievementState;

            void InitializeAI()
            {
                Reset();
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void Reset()
            {
                _Reset();
                tendonsPairCount = 0;
                activeSpawnerCount = 0;
                activeCorruptionCount = 0;
                bloodSpawnTimer = 0;
                rollAchievementState = ROLL_TO_LEFT;
                rollSide = ROLL_BREAK;
                instance->SetData(TYPE_SPINE_OF_DEATHWING, NOT_STARTED);
                DespawnEvent();
            }

            void DespawnEvent()
            {
                Spine::ClearAurasOnPlayers(me, instance);

                for (uint8 i = 0; i < 3; ++i)
                {
                    if (GameObject* plate = ObjectAccessor::GetGameObject(*me, platesGUID[i]))
                        plate->Delete();

                    if (GameObject* plate = me->SummonGameObject(Plates[i].entry, Plates[i].x, Plates[i].y, Plates[i].z, Plates[i].o, 0.f, 0.f, 0.f, 0.f, 0))
                        platesGUID[i] = plate->GetGUID();
                }

                for (uint8 i = 0; i < 3; ++i)
                {
                    for (uint8 j = 0; j < 2; ++j)
                    {
                        if (Creature* tendons = ObjectAccessor::GetCreature(*me, tendonsGUID[i][j]))
                        {
                            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, tendons);
                            tendons->DespawnOrUnsummon();
                            tendonsGUID[i][j].Clear();
                        }
                    }
                }

                amalgamations.DespawnAll();
                DespawnEventCreatures(spawnerGUID, 8);
                me->m_Events.DeleteEventId(SPINE_EVENT_ID);
                me->m_Events.DeleteEventId(CHECK_PLAYERS_ID);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void JustReachedHome()
            {
                instance->DoCastSpellOnPlayers(108263);
            }

            void DespawnEventCreatures(ObjectGuid * creaturesGUID, uint8 size)
            {
                for (uint8 i = 0; i < size; ++i)
                    if (Creature* creature = ObjectAccessor::GetCreature(*me, creaturesGUID[i]))
                        creature->DespawnOrUnsummon();
            }

            void SummonedCreatureDespawn(Creature* summon)
            {
                if (summon->GetEntry() == 53890)
                    amalgamations.Despawn(summon);
                else
                    summons.Despawn(summon);
            }

            void JustSummoned(Creature* summoned)
            {
                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                switch (summoned->GetEntry())
                {
                    case 53888:
                    case 56341:
                    case 56575:
                        return;
                    case 53890:
                        amalgamations.Summon(summoned);
                        return;
                    case 53891:
                    case 56161:
                    case 56162:
                        {
                            ++activeCorruptionCount;

                            if (activeSpawnerCount)
                                --activeSpawnerCount;
                        }
                        break;
                }

                summons.Summon(summoned);
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_ACHIEVEMENT_DATA)
                    return uint32(rollAchievementState & ROLL_DONE);

                return 0;
            }

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case TYPE_SPINE_OF_DEATHWING:
                        {
                            switch (data)
                            {
                                case TO_BE_DECIDED:
                                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESET_ENCOUNTER), me->m_Events.CalculateTime(180000), true, SPINE_EVENT_ID);
                                    break;
                                case SPECIAL:
                                    {
                                        for (uint8 i = 0; i < 4; ++i)
                                        {
                                            if (Creature* corruption = me->GetMap()->SummonCreature(CorruptionSP[i].entry, CorruptionSP[i].pos))
                                            {
                                                summons.Summon(corruption);
                                                corruption->setActive(true);

                                                if (corruption->IsAIEnabled())
                                                    corruption->GetAI()->SetData(TYPE_CORRUPTION_PARAM_ID, CorruptionSP[i].param);
                                            }
                                        }

                                        me->m_Events.DeleteEventId(SPINE_EVENT_ID);
                                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_ENCOUNTER), me->m_Events.CalculateTime(60000), true, SPINE_EVENT_ID);
                                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CHECK_PLAYERS), me->m_Events.CalculateTime(2000), true, CHECK_PLAYERS_ID);
                                        
                                    }
                                    break;
                                case IN_PROGRESS:
                                    me->m_Events.DeleteEventId(SPINE_EVENT_ID);
                                    me->m_Events.DeleteEventId(CHECK_PLAYERS_ID);
                                    StartEncounter();
                                    break;
                            }
                        }
                        break;
                    case TYPE_TALK_TEXT_ID:
                        sCreatureTextMgr->SendChat(me, data, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                        break;
                }
            }

            void StartEncounter()
            {
                if (instance->GetData(TYPE_SPINE_OF_DEATHWING) != IN_PROGRESS)
                    instance->SetData(TYPE_SPINE_OF_DEATHWING, IN_PROGRESS);

                if (!me->IsInCombat())
                    me->SetInCombatWithZone();
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        StartEncounter();
                        break;
                    case ACTION_RESET_ENCOUNTER:
                        EnterEvadeMode();
                        break;
                    case ACTION_CHECK_PLAYERS:
                    {
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CHECK_PLAYERS), me->m_Events.CalculateTime(2000), true, CHECK_PLAYERS_ID);
                        if (me->GetMap()->GetPlayersCountExceptGMs() == 0)
                        {
                            EnterEvadeMode();
                            return;
                        }
                        Map::PlayerList const& players = me->GetMap()->GetPlayers();

                        if (players.isEmpty())
                        {
                            EnterEvadeMode();
                            return;
                        }

                        for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                        {
                            if (Player* player = itr->GetSource())
                            {
                                if (player->IsAlive() && me->GetDistance2d(player) < 100.f)
                                    return;
                            }
                        }
                        EnterEvadeMode();
                    }
                        break;
                    case ACTION_ROLL_LEFT:
                        {
                            if (rollSide & (ROLL_RIGHT | ROLL_BREAK))
                            {
                                rollSide = ROLL_LEFT;
                                ClearBossEmotes();
                                sCreatureTextMgr->SendChat(me, 1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                events.RescheduleEvent(EVENT_ROLL_START, 5000);
                            }
                        }
                        break;
                    case ACTION_ROLL_RIGHT:
                        {
                            if (rollSide & (ROLL_LEFT | ROLL_BREAK))
                            {
                                rollSide = ROLL_RIGHT;
                                ClearBossEmotes();
                                sCreatureTextMgr->SendChat(me, 2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                events.RescheduleEvent(EVENT_ROLL_START, 5000);
                            }
                        }
                        break;
                    case ACTION_ROLL_BREAK:
                        {
                            if (rollSide & (ROLL_RIGHT | ROLL_LEFT))
                            {
                                rollSide = ROLL_BREAK;
                                ClearBossEmotes();
                                sCreatureTextMgr->SendChat(me, 5, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                events.CancelEvent(EVENT_ROLL_START);
                            }
                        }
                        break;
                    case ACTION_NUCLEAR_BLAST:
                        {
                            for (uint8 i = 0; i < 3; ++i)
                                for (uint8 j = 0; j < 2; ++j)
                                    if (Creature* tendons = ObjectAccessor::GetCreature(*me, tendonsGUID[i][j]))
                                        if (tendons->IsAIEnabled())
                                            tendons->GetAI()->DoAction(ACTION_ACTIVATE_TENDONS);

                            if (bloodSpawnTimer > 3000)
                                bloodSpawnTimer -= IsHeroic() ? 1000 : 1500;

                            me->CastCustomSpell(106300, SPELLVALUE_BASE_POINT0, 60, (Unit*)NULL, false);
                            me->m_Events.AddEvent(new DelayEventSetData(me, TYPE_TALK_TEXT_ID, 8), me->m_Events.CalculateTime(2500));
                        }
                        break;
                    case ACTION_BREACH_ARMOR_SEALED:
                        {
                            for (uint8 i = 0; i < 3; ++i)
                                for (uint8 j = 0; j < 2; ++j)
                                    if (Creature* tendons = ObjectAccessor::GetCreature(*me, tendonsGUID[i][j]))
                                        if (tendons->IsAIEnabled())
                                            tendons->GetAI()->DoAction(ACTION_BREACH_ARMOR_SEALED);
                        }
                        break;
                    case ACTION_SLAIN_TENDONS:
                        {
                            for (uint8 j = 0; j < 2; ++j)
                            {
                                if (Creature* tendons = ObjectAccessor::GetCreature(*me, tendonsGUID[tendonsPairCount][j]))
                                {
                                    tendons->DespawnOrUnsummon();
                                    tendonsGUID[tendonsPairCount][j].Clear();
                                }
                            }

                            ++tendonsPairCount;

                            if (tendonsPairCount < 3)
                            {
                                me->PlayDirectSound(urand(26347,26349));
                                me->CastCustomSpell(106302, SPELLVALUE_BASE_POINT0, urand(213, 214), (Unit*)NULL, false);

                                for (uint8 i = 4 + (tendonsPairCount - 1) * 2; i < 4 + tendonsPairCount * 2; ++i)
                                {
                                    if (Creature* spawner = me->SummonCreature(53888, SpawnerSP[i]))
                                    {
                                        spawnerGUID[i] = spawner->GetGUID();
                                        me->CastSpell(spawner, 104972, false);
                                    }
                                }

                                for (uint8 i = tendonsPairCount; i < 3; ++i)
                                    for (uint8 j = 0; j < 2; ++j)
                                        if (Creature* tendons = ObjectAccessor::GetCreature(*me, tendonsGUID[i][j]))
                                            if (tendons->IsAIEnabled())
                                                tendons->GetAI()->DoAction(ACTION_SLAIN_TENDONS);
                            }
                            else
                            {
                                if (Player* player = me->GetLootRecipient())
                                    player->RewardPlayerAndGroupAtKill(me, false);

                                _JustDied();
                                me->DeleteThreatList();
                                me->CombatStop();
                                DespawnEvent();
                                me->CastSpell((Unit*)NULL, 104574, false);
                                instance->SetData(TYPE_SPINE_OF_DEATHWING, DONE);
                                instance->SetData(TYPE_MADNESS_OF_DEATHWING, TO_BE_DECIDED);
                                me->DespawnOrUnsummon();
                            }
                        }
                        break;
                    case ACTION_ENTER_EVADE:
                        EnterEvadeMode();
                        break;
                    case ACTION_CORRUPTION_DIED:
                        {
                            if (bloodSpawnTimer == 0)
                            {
                                bloodSpawnTimer = IsHeroic() ? 9000 : 10000;
                                events.RescheduleEvent(EVENT_SPAWN_SLIME, bloodSpawnTimer);
                            }

                            if (activeCorruptionCount)
                                --activeCorruptionCount;

                            if (!activeCorruptionCount && activeSpawnerCount)
                                me->CastCustomSpell(105535, SPELLVALUE_MAX_TARGETS, 1);
                        }
                        break;
                    case ACTION_SPAWNER_ACTIVATED:
                        {
                            ++activeSpawnerCount;

                            if (!activeCorruptionCount && activeSpawnerCount)
                                me->CastCustomSpell(105535, SPELLVALUE_MAX_TARGETS, 1);
                        }
                        break;
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    damage = 0;
                    me->SetHealth(1);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                me->CastSpell(me, 105036, false);
                me->CastSpell(me, 109035, false);
                me->CastSpell(me, 109983, false);
                me->CastCustomSpell(106300, SPELLVALUE_BASE_POINT0, 60, (Unit*)NULL, false);
                me->m_Events.DeleteEventId(SPINE_EVENT_ID);
                me->m_Events.AddEvent(new DelayEventSetData(me, TYPE_TALK_TEXT_ID, 6), me->m_Events.CalculateTime(2500));
                events.ScheduleEvent(EVENT_RAND_SPEACH, urand(25000, 50000));

                activeCorruptionCount = 4;
                activeSpawnerCount = 0;
                me->SetInCombatWithZone();

                static const uint32 TendonsEntry[2]=
                {
                    56341,
                    56575,
                };

                for (uint8 i = 0; i < 3; ++i)
                {
                    for (uint8 j = 0; j < 2; ++j)
                    {
                        if (Creature* tendons = me->SummonCreature(TendonsEntry[j], BurningTendonsSP[i][j]))
                        {
                            tendonsGUID[i][j] = tendons->GetGUID();

                            if (tendons->IsAIEnabled())
                                tendons->GetAI()->SetData(TYPE_TENDONS_ID, j);
                        }
                    }
                }

                for (uint8 i = 0; i < 4; ++i)
                    if (Creature* spawner = me->SummonCreature(53888, SpawnerSP[i]))
                        spawnerGUID[i] = spawner->GetGUID();

                for (SummonList::iterator itr = summons.begin(); itr != summons.end(); ++itr)
                    if (Creature* summoned = ObjectAccessor::GetCreature(*me, *itr))
                        summoned->SetInCombatWithZone();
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
                        case EVENT_ROLL_START:
                            {
                                ClearBossEmotes();

                                if (rollSide & ROLL_LEFT)
                                {
                                    sCreatureTextMgr->SendChat(me, 3, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                    me->CastCustomSpell(105773, SPELLVALUE_BASE_POINT0, 216, (Unit*)NULL, false);

                                    if (!(rollAchievementState & ROLL_DONE))
                                    {
                                        switch (rollAchievementState)
                                        {
                                            case ROLL_TO_LEFT:
                                                rollAchievementState = ROLL_LEFT_TO_RIGHT;
                                                break;
                                            case ROLL_RIGHT_TO_LEFT:
                                                rollAchievementState = ROLL_TO_RIGHT;
                                                break;
                                            default:
                                                rollAchievementState = ROLL_TO_LEFT;
                                                break;
                                        }
                                    }
                                }
                                else if (rollSide & ROLL_RIGHT)
                                {
                                    sCreatureTextMgr->SendChat(me, 4, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                    me->CastCustomSpell(105773, SPELLVALUE_BASE_POINT0, 217, (Unit*)NULL, false);

                                    if (!(rollAchievementState & ROLL_DONE))
                                    {
                                        switch (rollAchievementState)
                                        {
                                            case ROLL_LEFT_TO_RIGHT:
                                                rollAchievementState = ROLL_RIGHT_TO_LEFT;
                                                break;
                                            case ROLL_TO_RIGHT:
                                                rollAchievementState = ROLL_DONE;
                                                break;
                                            default:
                                                rollAchievementState = ROLL_TO_LEFT;
                                                break;
                                        }
                                    }
                                }

                                events.ScheduleEvent(EVENT_ROLL_PUSH, 2000);
                            }
                            break;
                        case EVENT_ROLL_PUSH:
                            {
                                for (SummonList::iterator itr = amalgamations.begin(); itr != amalgamations.end(); ++itr)
                                {
                                    if (Creature* amalgamation = ObjectAccessor::GetCreature(*me, *itr))
                                    {
                                        amalgamation->SetReactState(REACT_PASSIVE);
                                        amalgamation->StopMoving();
                                        amalgamation->SetFacingTo(amalgamation->GetOrientation());
                                        amalgamation->AttackStop();
                                        amalgamation->CastSpell(amalgamation, 105777, false);
                                    }
                                }

                                amalgamations.Clear();
                                me->CastSpell((Unit*)NULL, 105740, false);
                                rollSide = ROLL_PUSH;
                                events.ScheduleEvent(EVENT_ROLL_DONE, 10000);
                            }
                            break;
                        case EVENT_ROLL_DONE:
                            rollSide = ROLL_BREAK;
                            break;
                        case EVENT_RAND_SPEACH:
                            me->CastCustomSpell(106300, SPELLVALUE_BASE_POINT0, 60, (Unit*)NULL, false);
                            me->m_Events.AddEvent(new DelayEventSetData(me, TYPE_TALK_TEXT_ID, 7), me->m_Events.CalculateTime(2500));
                            events.ScheduleEvent(EVENT_RAND_SPEACH, urand(30000, 60000));
                            break;
                        case EVENT_SPAWN_SLIME:
                            me->CastSpell((Unit*)NULL, 105537, false);
                            events.ScheduleEvent(EVENT_SPAWN_SLIME, bloodSpawnTimer);
                            break;
                    }
                }
            }
        };
};

class npc_spine_of_deathwing_spawner : public CreatureScript
{
    public:
        npc_spine_of_deathwing_spawner() : CreatureScript("npc_spine_of_deathwing_spawner") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , spawnerState(DATA_DEACTIVATED)
            { }

            enum
            {
                ACTION_SUMMON_ELEMENTAL         = 1,
                ACTION_BLOOD_CORRUPTION         = 2,
                ACTION_TRIGGER_BLOOD_CORRUPTION = 3,
            };

            uint8 spawnerState;
            uint8 bloodCorruptionCount;
            uint32 bloodCorruptionDuration;
            uint8 bloodCorruptionSide;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
                me->setActive(true);
                SetCombatMovement(false);
                SetImmuneToPullPushEffects(true);
            }

            void Reset()
            {
                bloodCorruptionCount = 0;
                bloodCorruptionDuration = 16000;
            }

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case TYPE_SPAWNER_STATE:
                        spawnerState = data;
                        break;
                    case TYPE_BLOOD_CORRUPTION_DURATION:
                        bloodCorruptionDuration = data;
                        break;
                    case TYPE_BLOOD_CORRUPTION_SIDE:
                        bloodCorruptionSide = data;
                        break;
                    case TYPE_TRIGGER_BLOOD_CORRUPTION:
                        {
                            ++bloodCorruptionCount;
                            uint8 corruptionType = data;

                            if (roll_chance_i(20) || bloodCorruptionCount >= 5)
                            {
                                bloodCorruptionCount = 0;
                                corruptionType = corruptionType == BLOOD_DEATH ? BLOOD_EARTH : BLOOD_DEATH;
                            }

                            uint32 corruptionSpell = corruptionType == BLOOD_DEATH ? 106199 : 106200;
                            me->CastSpell((Unit*)NULL, corruptionSpell, true);
                        }
                        break;
                }
            }

            uint32 GetData(uint32 type) const
            {
                switch (type)
                {
                    case TYPE_SPAWNER_STATE: return spawnerState;
                    case TYPE_BLOOD_CORRUPTION_DURATION: return bloodCorruptionDuration;
                    case TYPE_BLOOD_CORRUPTION_SIDE: return bloodCorruptionSide;
                }

                return 0;
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ACTIVATE_SPAWNER:
                        {
                            me->CastSpell(me, 105510, false);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_ELEMENTAL), me->m_Events.CalculateTime(urand(2000, 4000)));

                            if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                if (summoner->IsAIEnabled())
                                    summoner->GetAI()->DoAction(ACTION_CORRUPTION_DIED);

                            if (IsHeroic())
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TRIGGER_BLOOD_CORRUPTION), me->m_Events.CalculateTime(urand(8000, 10000)));
                        }
                        break;
                    case ACTION_SUMMON_ELEMENTAL:
                        {
                            if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                if (summoner->IsAIEnabled())
                                    summoner->GetAI()->DoAction(ACTION_SPAWNER_ACTIVATED);

                            spawnerState = DATA_ACTIVATED;
                            me->CastSpell(me, 105000, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                        }
                        break;
                    case ACTION_SUMMON_TENTACLE:
                        me->RemoveAura(105510);
                        spawnerState = DATA_DEACTIVATED;
                        break;
                    case ACTION_TRIGGER_BLOOD_CORRUPTION:
                        bloodCorruptionCount = 0;
                        bloodCorruptionSide = 0;
                        bloodCorruptionDuration = 16000;
                        me->CastSpell((Unit*)NULL, 106199, true);
                        break;
                }
            }
        };
};

const Position CommandosFallPos[2]=
{
    {-13875.01f, -13769.59f, 285.1783f, 0.06981317f},
    {-13835.01f, -13769.59f, 285.1783f, 3.01942f},
};

class npc_spine_of_deathwing_corruption : public CreatureScript
{
    public:
        npc_spine_of_deathwing_corruption() : CreatureScript("npc_spine_of_deathwing_corruption") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , paramId(0)
                , throwPassenger(false)
            { }

            enum
            {
                EVENT_SEARING_PLASMA        = 1,
                EVENT_FIERY_GRIP            = 2,
                ACTION_THROW_PASSENGER_1    = 3,
                ACTION_THROW_PASSENGER_2    = 4,
                ACTION_THROW_PASSENGER_3    = 5,
                ACTION_SWAYZE_YELL_ATTACK   = 6,
                ACTION_SWAYZE_YELL_DORINI   = 7,
            };

            EventMap events;
            uint32 damageForGrip;
            uint8 paramId;
            bool throwPassenger;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                SetCombatMovement(false);
                SetImmuneToPullPushEffects(true);
                Reset();
            }

            void Reset()
            {
                events.Reset();
                damageForGrip = 0.f;
                me->SetReactState(REACT_PASSIVE);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_SWAYZE_YELL_ATTACK:
                        {
                            if (Vehicle* vehicle = me->GetVehicleKit())
                                if (Unit* passenger = vehicle->GetPassenger(0))
                                    if (Creature* swayze = passenger->ToCreature())
                                        sCreatureTextMgr->SendChat(swayze, 10, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SWAYZE_YELL_DORINI), me->m_Events.CalculateTime(8000), true);
                        }
                        break;
                    case ACTION_SWAYZE_YELL_DORINI:
                        {
                            if (Vehicle* vehicle = me->GetVehicleKit())
                                if (Unit* passenger = vehicle->GetPassenger(0))
                                    if (Creature* swayze = passenger->ToCreature())
                                        sCreatureTextMgr->SendChat(swayze, 11, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_THROW_PASSENGER_1), me->m_Events.CalculateTime(5000), true);
                        }
                        break;
                    case ACTION_THROW_PASSENGER_1:
                        {
                            if (me->GetReactState() == REACT_AGGRESSIVE)
                                me->SetReactState(REACT_PASSIVE);

                            throwPassenger = true;
                            me->SetFacingTo(4.72f);
                            me->CastSpell(me, 83371, false);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_THROW_PASSENGER_2), me->m_Events.CalculateTime(750), true);
                        }
                        break;
                    case ACTION_THROW_PASSENGER_2:
                        me->CastSpell(me, 68576, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_THROW_PASSENGER_3), me->m_Events.CalculateTime(1000), true);
                        break;
                    case ACTION_THROW_PASSENGER_3:
                        {
                            if (me->IsInCombat())
                                me->SetReactState(REACT_AGGRESSIVE);

                            throwPassenger = false;
                        }
                        break;
                }
            }

            void PassengerBoarded(Unit* who, int8 /*seatId*/, bool apply)
            {
                if (!apply)
                    if (Creature* passenger = who->ToCreature())
                        passenger->DespawnOrUnsummon(1000);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_CORRUPTION_PARAM_ID && data > 0 && data <= 2)
                {
                    paramId = uint8(data);

                    if (paramId == 1)
                    {
                        if (Creature* passenger = me->SummonCreature(55891, *me, TEMPSUMMON_TIMED_DESPAWN, 60000))
                        {
                            passenger->EnterVehicle(me, 0);
                            passenger->setVehicleEjectPos(&CommandosFallPos[0]);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_THROW_PASSENGER_1), me->m_Events.CalculateTime(15000), true);
                        }
                    }
                    else if (paramId == 2)
                    {
                        if (Creature* passenger = me->SummonCreature(55870, *me, TEMPSUMMON_TIMED_DESPAWN, 60000))
                        {
                            passenger->EnterVehicle(me, 0);
                            passenger->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                            passenger->setVehicleEjectPos(&CommandosFallPos[1]);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SWAYZE_YELL_ATTACK), me->m_Events.CalculateTime(2500), true);
                        }
                    }
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damageForGrip)
                {
                    if (damageForGrip <= damage)
                    {
                        damageForGrip = 0;
                        me->InterruptSpell(CURRENT_CHANNELED_SPELL);
                    }
                    else
                        damageForGrip -= damage;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (instance->GetData(TYPE_SPINE_OF_DEATHWING) == SPECIAL)
                        instance->SetData(TYPE_SPINE_OF_DEATHWING, IN_PROGRESS);

                if (!throwPassenger)
                    me->SetReactState(REACT_AGGRESSIVE);

                events.ScheduleEvent(EVENT_SEARING_PLASMA, urand(15000, 20000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                me->CastSpell((Unit*)NULL, 100341, false);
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
                        case EVENT_SEARING_PLASMA:
                            me->CastSpell((Unit*)NULL, 109379, false);
                            events.ScheduleEvent(EVENT_FIERY_GRIP, urand(15000, 20000));
                            break;
                        case EVENT_FIERY_GRIP:
                            damageForGrip = uint32(me->GetMaxHealth() * 0.2f);
                            me->CastSpell((Unit*)NULL, 105490, false);
                            events.ScheduleEvent(EVENT_SEARING_PLASMA, urand(15000, 20000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_spine_of_deathwing_hideous_amalgamation : public CreatureScript
{
    public:
        npc_spine_of_deathwing_hideous_amalgamation() : CreatureScript("npc_spine_of_deathwing_hideous_amalgamation") { }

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
                BLAST_STATE_DISABLED    = 0x0,
                BLAST_STATE_ACTIVE      = 0x1,
                BLAST_STATE_ACTIVATED   = 0x2,
            };

            uint8 blastState;

            void InitializeAI()
            {
                me->setPowerType(POWER_ENERGY);
                me->SetMaxPower(POWER_ENERGY, 100);
                SetImmuneToPullPushEffects(true);
                Reset();
            }

            void Reset()
            {
                blastState = BLAST_STATE_DISABLED;
                me->CastSpell(me, 109121, false);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ENERGIZE:
                        {
                            me->SetPower(POWER_ALTERNATE_POWER, me->GetPower(POWER_ALTERNATE_POWER) + 1);

                            if (me->GetPower(POWER_ALTERNATE_POWER) == 9)
                            {
                                me->RemoveAura(105244);
                                me->CastSpell(me, 105834, false);
                                blastState = BLAST_STATE_ACTIVE;
                            }
                        }
                        break;
                    case ACTION_NUCLEAR_BLAST_SCRIPT:
                        {
                            me->RemoveAura(105834);
                            me->SetReactState(REACT_PASSIVE);
                            AttackStop();
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                            me->CastSpell((Unit*)NULL, 105846, false);
                            me->SetDisplayId(11686);
                            me->DespawnOrUnsummon(2000);

                            if (IsHeroic())
                                me->CastSpell((Unit*)NULL, 106005, false);
                        }
                        break;
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealth() <= damage)
                {
                    if (blastState & BLAST_STATE_ACTIVE)
                    {
                        damage = 0;

                        if (!(blastState & BLAST_STATE_ACTIVATED))
                        {
                            Talk(1);
                            blastState |= BLAST_STATE_ACTIVATED;
                            me->SetHealth(1);
                            me->CastSpell(me, 105845, false);
                        }
                    }
                    else if (IsHeroic())
                        me->CastSpell((Unit*)NULL, 106005, false);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CastSpell(me, 109329, false);
                me->CastSpell(me, 105244, false);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_spine_of_deathwing_corrupted_blood : public CreatureScript
{
    public:
        npc_spine_of_deathwing_corrupted_blood() : CreatureScript("npc_spine_of_deathwing_corrupted_blood") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        class ActiveSpawnerCheck
        {
            public:
                ActiveSpawnerCheck(WorldObject const& obj, float range)
                    : i_obj(obj)
                    , i_range(range)
                { }

                bool operator()(Creature* u)
                {
                    if (u->GetEntry() == 53888 &&
                        u->IsAIEnabled() &&
                        u->GetAI()->GetData(TYPE_SPAWNER_STATE) == DATA_ACTIVATED &&
                        i_obj.IsWithinDistInMap(u, i_range))
                    {
                        i_range = i_obj.GetDistance(u); // use found unit range as new range limit for next check
                        return true;
                    }
                    return false;
                }

                float GetLastRange() const { return i_range; }

            private:
                WorldObject const& i_obj;
                float  i_range;

                // prevent clone this object
                ActiveSpawnerCheck(ActiveSpawnerCheck const&);
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , spawnerTarget((Creature*)NULL)
            { }

            enum
            {
                EVENT_MOVE_TO_FREE_HOLE = 1,

                ACTION_RESPAWN          = 1,
                EVENT_RESPAWN           = 1053889,
            };

            EventMap events;
            uint8 residueState;
            Creature* spawnerTarget;

            void InitializeAI()
            {
                SetImmuneToPullPushEffects(true);
                Reset();
            }

            void Reset()
            {
                events.Reset();
                residueState = RESIDUE_STATE_DEACTIVATED;
                me->CastSpell(me, 64481, false);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_ABSORB_BLOOD)
                {
                    residueState = data;

                    if (residueState == RESIDUE_STATE_ACTIVATED)
                        me->m_Events.DeleteEventId(EVENT_RESPAWN);
                }
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_ABSORB_BLOOD)
                    return residueState;

                return 0;
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_RESPAWN)
                {
                    events.Reset();
                    spawnerTarget = NULL;
                    residueState = RESIDUE_STATE_DEACTIVATED;
                    me->SetHealth(me->GetMaxHealth());
                    me->RemoveAura(105223);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                    me->SetReactState(REACT_AGGRESSIVE);
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealth() <= damage)
                {
                    damage = 0;

                    if (residueState == RESIDUE_STATE_DEACTIVATED)
                    {
                        residueState = RESIDUE_STATE_PREPARED;
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                        me->SetReactState(REACT_PASSIVE);
                        AttackStop();
                        me->CastSpell((Unit*)NULL, 105219, false);
                        me->CastSpell(me, 105223, false);
                        events.ScheduleEvent(EVENT_MOVE_TO_FREE_HOLE, 250);
                    }
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_MOVE_TO_FREE_HOLE)
                {
                    if (!(spawnerTarget
                        && spawnerTarget->IsAIEnabled()
                        && spawnerTarget->GetAI()->GetData(TYPE_SPAWNER_STATE) == DATA_ACTIVATED))
                    {
                        me->m_Events.DeleteEventId(EVENT_RESPAWN);
                        spawnerTarget = NULL;
                        ActiveSpawnerCheck checker(*me, 50.f);
                        Trinity::CreatureLastSearcher<ActiveSpawnerCheck> searcher(me, spawnerTarget, checker);
                        Trinity::VisitAllNearbyObjects(me, 50.f, searcher);

                        if (spawnerTarget)
                        {
                            me->GetMotionMaster()->MovePointSmooth(*spawnerTarget, true, true, 0.25f);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESPAWN), me->m_Events.CalculateTime(me->GetSplineDuration()), true, EVENT_RESPAWN);
                        }
                        else if (me->isMoving())
                            me->StopMoving();
                    }

                    events.ScheduleEvent(EVENT_MOVE_TO_FREE_HOLE, 500);
                }

                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_spine_of_deathwing_burning_tendons : public CreatureScript
{
    public:
        npc_spine_of_deathwing_burning_tendons() : CreatureScript("npc_spine_of_deathwing_burning_tendons") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , tendonsState(TENDONS_STATE_NONE)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                TENDONS_STATE_NONE      = 0x0,
                TENDONS_STATE_ACTIVE    = 0x1,
                TENDONS_STATE_BLAST     = 0x2,
            };

            InstanceScript* instance;
            uint8 tendonsState;
            uint8 tendonsId;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                Reset();
                SetImmuneToPullPushEffects(true);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                me->setActive(true);
            }

            void Reset()
            {
                tendonsId = 0;
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ACTIVATE_TENDONS:
                        {
                            if (!(tendonsState & TENDONS_STATE_ACTIVE))
                                tendonsState |= TENDONS_STATE_ACTIVE;
                        }
                        break;
                    case ACTION_NUCLEAR_BLAST:
                        {
                            if (!(tendonsState & (TENDONS_STATE_ACTIVE | TENDONS_STATE_BLAST)))
                            {
                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    if (summoner->IsAIEnabled())
                                        summoner->GetAI()->DoAction(ACTION_NUCLEAR_BLAST);

                                static const uint32 BreachArmorSpellEntry[2]=
                                {
                                    105363,
                                    105385,
                                };

                                static const uint32 SealBreachArmorSpellEntry[2]=
                                {
                                    105847,
                                    105848,
                                };

                                tendonsState |= TENDONS_STATE_BLAST;
                                me->CastSpell((Unit*)NULL, BreachArmorSpellEntry[tendonsId], false);
                                me->CastSpell((Unit*)NULL, SealBreachArmorSpellEntry[tendonsId], false);
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                            }
                        }
                        break;
                    case ACTION_BREACH_ARMOR_SEALED:
                        {
                            if (tendonsState & TENDONS_STATE_ACTIVE)
                                tendonsState &= ~TENDONS_STATE_ACTIVE;

                            if (tendonsState & TENDONS_STATE_BLAST)
                            {
                                tendonsState &= ~TENDONS_STATE_BLAST;
                                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    if (summoner->IsAIEnabled())
                                        summoner->GetAI()->DoAction(ACTION_BREACH_ARMOR_SEALED);
                            }
                        }
                        break;
                    case ACTION_SLAIN_TENDONS:
                        tendonsState = TENDONS_STATE_NONE;
                        break;
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_TENDONS_ID)
                    tendonsId = data;
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealth() <= damage)
                {
                    static const uint32 PlateFlyOff[2]=
                    {
                        105366,
                        105384,
                    };

                    Unit* summoner = me->ToTempSummon()->GetSummoner();

                    me->CastCustomSpell(PlateFlyOff[tendonsId], SPELLVALUE_BASE_POINT1, summoner ? summoner->CountPctFromMaxHealth(30) : 10000000, (Unit*)NULL, false, NULL, NULL, attacker->GetGUID());
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

                    if (summoner && summoner->IsAIEnabled())
                        summoner->GetAI()->DoAction(ACTION_SLAIN_TENDONS);
                }
            }
        };
};

class TypeFilter
{
    public:
        TypeFilter(uint32 type, uint32 data, bool equal)
            : m_type(type)
            , m_data(data)
            , m_equal(equal)
        { }

        bool operator()(WorldObject* object)
        {
            if (Unit* target = object->ToUnit())
                if (target->IsAIEnabled())
                    return (target->GetAI()->GetData(m_type) == m_data) == m_equal;

            return true;
        }

    private:
        uint32 m_type;
        uint32 m_data;
        bool m_equal;
};

class spell_spine_of_deathwing_summon_tentacle_selector : public SpellScriptLoader
{
    public:
        spell_spine_of_deathwing_summon_tentacle_selector() : SpellScriptLoader("spell_spine_of_deathwing_summon_tentacle_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove_if(TypeFilter(TYPE_SPAWNER_STATE, DATA_DEACTIVATED, true));
            }

            void ExtraEffect(SpellEffIndex effIndex)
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
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_spine_of_deathwing_summon_slime : public SpellScriptLoader
{
    public:
        spell_spine_of_deathwing_summon_slime() : SpellScriptLoader("spell_spine_of_deathwing_summon_slime") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove_if(TypeFilter(TYPE_SPAWNER_STATE, DATA_DEACTIVATED, true));
                Trinity::Containers::RandomResizeList(targets, 1);
            }

            void ExtraEffect(SpellEffIndex effIndex)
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
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_spine_of_deathwing_absorb_blood : public SpellScriptLoader
{
    public:
        spell_spine_of_deathwing_absorb_blood() : SpellScriptLoader("spell_spine_of_deathwing_absorb_blood") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove_if(TypeFilter(TYPE_ABSORB_BLOOD, RESIDUE_STATE_PREPARED, false));
            }

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Creature* target = GetHitCreature();

                if (!(caster && target))
                    return;

                target->CastSpell(caster, 105248, false);
                target->CastSpell(caster, 109083, false);
                target->StopMoving();
                target->SetFacingToObject(caster);
                target->SetObjectScale(0.1f);
                target->DespawnOrUnsummon(2000);

                if (target->IsAIEnabled())
                    target->GetAI()->SetData(TYPE_ABSORB_BLOOD, RESIDUE_STATE_ACTIVATED);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_spine_of_deathwing_searing_plasma_periodic : public SpellScriptLoader
{
    public:
        spell_spine_of_deathwing_searing_plasma_periodic() : SpellScriptLoader("spell_spine_of_deathwing_searing_plasma_periodic") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void HandlePeriodicTick(AuraEffect const* /*aurEff*/)
            {
                if (Unit* target = GetTarget())
                    target->SendPlaySpellVisualKit(22027, 0);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodicTick, EFFECT_1, SPELL_AURA_PERIODIC_DAMAGE);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_spine_of_deathwing_nuclear_blast : public SpellScriptLoader
{
    public:
        spell_spine_of_deathwing_nuclear_blast() : SpellScriptLoader("spell_spine_of_deathwing_nuclear_blast") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void HandleAfterCast()
            {
                if (Unit* caster = GetCaster())
                    if (caster->IsAIEnabled())
                        caster->GetAI()->DoAction(ACTION_NUCLEAR_BLAST_SCRIPT);
            }

            void Register()
            {
                AfterCast += SpellCastFn(spell_script_impl::HandleAfterCast);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_spine_of_deathwing_send_map_object_events : public SpellScriptLoader
{
    public:
        spell_spine_of_deathwing_send_map_object_events() : SpellScriptLoader("spell_spine_of_deathwing_send_map_object_events") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (auto value = GetEffectValue())
                {
                    if (Player* player = GetHitPlayer())
                    {
                        uint8 data[6] = { 1, 0, static_cast<uint8>(value), 0, 0, 0 };
                        Trinity::SendMapObjectEvents(player, 6574436, data, data + 6);
                    }
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

#define SpineCenterX -13855.f

class spell_spine_of_deathwing_roll_control : public SpellScriptLoader
{
    public:
        spell_spine_of_deathwing_roll_control() : SpellScriptLoader("spell_spine_of_deathwing_roll_control") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    if (!caster->IsAIEnabled())
                        return;

                    bool hasTargetsOnTheLeft = false;
                    bool hasTargetsOnTheRight = false;
                    WorldObjectList::const_iterator itr = targets.begin();

                    while (itr != targets.end() && !(hasTargetsOnTheLeft && hasTargetsOnTheRight))
                    {
                        if ((*itr)->GetPositionX() > SpineCenterX)
                            hasTargetsOnTheRight = true;
                        else
                            hasTargetsOnTheLeft = true;

                        ++itr;
                    }

                    if (hasTargetsOnTheLeft && hasTargetsOnTheRight)
                        caster->GetAI()->DoAction(ACTION_ROLL_BREAK);
                    else if (hasTargetsOnTheLeft)
                        caster->GetAI()->DoAction(ACTION_ROLL_LEFT);
                    else if (hasTargetsOnTheRight)
                        caster->GetAI()->DoAction(ACTION_ROLL_RIGHT);
                }

                FinishCast(SPELL_FAILED_DONT_REPORT);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_spine_of_deathwing_roll_selector : public SpellScriptLoader
{
    public:
        spell_spine_of_deathwing_roll_selector() : SpellScriptLoader("spell_spine_of_deathwing_roll_selector") { }

    private:
        class AuraFilter
        {
            public:
                AuraFilter(uint32 spellEntryTendrils, uint32 spellEntryGrip)
                    : m_spellEntryTendrils(spellEntryTendrils)
                    , m_spellEntryGrip(spellEntryGrip)
                { }

                bool operator()(WorldObject* object)
                {
                    if (Unit* target = object->ToUnit())
                        return target->HasAura(m_spellEntryTendrils) || target->HasAura(m_spellEntryGrip);

                    return false;
                }

            private:
                uint32 m_spellEntryTendrils;
                uint32 m_spellEntryGrip;
        };

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    uint32 spellEntryTendrils = sSpellMgr->GetSpellIdForDifficulty(105563, caster);
                    uint32 spellEntryGrip = sSpellMgr->GetSpellIdForDifficulty(105490, caster);
                    targets.remove_if(AuraFilter(spellEntryTendrils, spellEntryGrip));
                }
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_spine_of_deathwing_roll_jump: public SpellScriptLoader
{
    public:
        spell_spine_of_deathwing_roll_jump() : SpellScriptLoader("spell_spine_of_deathwing_roll_jump") { }

    private:
        class RollFallEvent : public BasicEvent
        {
            public:
                RollFallEvent(Unit* caster)
                    : m_caster(caster)
                { }

                bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
                {
                    if (Creature* creature = m_caster->ToCreature())
                        creature->DespawnOrUnsummon(1500);
                    else if (Player* player = m_caster->ToPlayer())
                    {
                        player->GetMotionMaster()->MoveFall();
                        Spine::ClearAurasOnPlayers(player, player->GetInstanceScript());
                        player->m_Events.AddEvent(new RollDieEvent(player), player->m_Events.CalculateTime(5000));
                    }

                    return true;
                }

            private:
                Unit* m_caster;
        };

        class RollDieEvent : public BasicEvent
        {
            public:
                RollDieEvent(Unit* caster)
                    : m_caster(caster)
                { }

                bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
                {
                    if (Player* player = m_caster->ToPlayer())
                    {
                        player->RemoveAllAurasOnDeath();
                        player->NearTeleportTo(13449.195f + frand(-10.f, 10.f), -12133.386f + frand(-10.f, 10.f), 151.166f, 3.14f);
                        player->m_Events.AddEvent(new DelayEventCastSpell(player, 45254, player->GetGUID()), player->m_Events.CalculateTime(250));
                    }

                    return false;
                }

            private:
                Unit* m_caster;
        };

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void SelectDest(SpellEffIndex /*effIndex*/)
            {
                if (Unit* caster = GetCaster())
                {
                    static const Position jumpPos[2] =
                    {
                        { -13888.133f, -13871.346f, 307.227f },
                        { -13801.348f, -13879.202f, 307.227f },
                    };

                    uint8 index = uint8(caster->GetPositionX() > SpineCenterX);
                    const_cast<WorldLocation*>(GetExplTargetDest())->Relocate(jumpPos[index]);
                    GetHitDest()->Relocate(jumpPos[index]);
                }
            }

            void HandleAfterCast()
            {
                if (Unit* caster = GetCaster())
                    caster->m_Events.AddEvent(new RollFallEvent(caster), caster->m_Events.CalculateTime(caster->GetSplineDuration() - 1000));
            }

            void Register()
            {
                OnEffectLaunch += SpellEffectFn(spell_script_impl::SelectDest, EFFECT_0, SPELL_EFFECT_JUMP_DEST);
                AfterCast += SpellCastFn(spell_script_impl::HandleAfterCast);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void OnApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                {
                    target->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_STUNNED);
                    target->SetControlled(true, UNIT_STATE_ROOT);
                }
            }

            void OnRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                {
                    target->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_STUNNED);
                    target->SetControlled(false, UNIT_STATE_ROOT);
                }
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_1, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectApplyFn(aura_script_impl::OnRemove, EFFECT_1, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_spine_of_deathwing_ai_inform_action : public SpellScriptLoader
{
    public:
        spell_spine_of_deathwing_ai_inform_action(const char* scriptName, int32 action, SpellEffIndex effectIndex, SpellEffects effect)
            : SpellScriptLoader(scriptName)
            , m_action(action)
            , m_effectIndex(effectIndex)
            , m_effect(effect)
        { }

    private:
        int32 m_action;
        SpellEffIndex m_effectIndex;
        SpellEffects m_effect;

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

        public:
            spell_script_impl(int32 action, SpellEffIndex effectIndex, SpellEffects effect)
                : m_action(action)
                , m_effectIndex(effectIndex)
                , m_effect(effect)
            { }

        private:
            int32 m_action;
            SpellEffIndex m_effectIndex;
            SpellEffects m_effect;

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(m_action);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, m_effectIndex, m_effect);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl(m_action, m_effectIndex, m_effect);
        }
};

class spell_spine_of_deathwing_nuclear_blast_ai_inform : public SpellScriptLoader
{
    public:
        spell_spine_of_deathwing_nuclear_blast_ai_inform() : SpellScriptLoader("spell_spine_of_deathwing_nuclear_blast_ai_inform") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* target = GetHitUnit();
                Unit* caster = GetCaster();

                if (caster && target && target->IsAIEnabled() &&
                    (caster->GetPositionX() > SpineCenterX) == (target->GetPositionX() > SpineCenterX))
                    target->GetAI()->DoAction(ACTION_NUCLEAR_BLAST);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_spine_of_deathwing_blood_corruption : public SpellScriptLoader
{
    public:
        spell_spine_of_deathwing_blood_corruption(const char* scriptName, uint8 corruptionType)
            : SpellScriptLoader(scriptName)
            , m_corruptionType(corruptionType)
        { }

    private:
        uint8 m_corruptionType;

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

        public:
            aura_script_impl(uint8 corruptionType)
                : m_corruptionType(corruptionType)
            { }

        private:
            uint8 m_corruptionType;

            void CalcMaxDuration(int32 &maxDuration)
            {
                if (Unit* caster = GetCaster())
                    if (caster->IsAIEnabled())
                        maxDuration = caster->GetAI()->GetData(TYPE_BLOOD_CORRUPTION_DURATION);
            }

            void OnRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                Unit* target = GetTarget();
                Unit* caster = GetCaster();
                Aura* aura = GetAura();

                if (!(caster && target && aura))
                    return;

                if (InstanceScript* instance = caster->GetInstanceScript())
                    if (instance->GetBossState(TYPE_SPINE_OF_DEATHWING) != IN_PROGRESS)
                        return;

                if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
                {
                    if (m_corruptionType == BLOOD_DEATH)
                        target->CastSpell((Unit*)NULL, 106201, true);
                    else if (m_corruptionType == BLOOD_EARTH)
                    {
                        int32 duration = aura->GetMaxDuration();
                        uint8 stackAmount = duration > 7000 ? 2 : 1;
                        target->CastCustomSpell(106213, SPELLVALUE_AURA_STACK, stackAmount);
                    }
                }
                else if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_ENEMY_SPELL)
                {
                    uint8 nextSpineSide = target->GetPositionX() < SpineCenterX ? SIDE_RIGHT : SIDE_LEFT;

                    if (caster->IsAIEnabled())
                    {
                        caster->GetAI()->SetGUID(target->GetGUID(), TYPE_BLOOD_CORRUPTION_EXCEPT_GUID);
                        caster->GetAI()->SetData(TYPE_BLOOD_CORRUPTION_DURATION, aura->GetDuration());
                        caster->GetAI()->SetData(TYPE_BLOOD_CORRUPTION_SIDE, nextSpineSide);
                        caster->GetAI()->SetData(TYPE_TRIGGER_BLOOD_CORRUPTION, m_corruptionType);
                    }
                }
            }

            void Register()
            {
                OnCalcMaxDuration += AuraCalcMaxDurationFn(aura_script_impl::CalcMaxDuration);
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl(m_corruptionType);
        }

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.size() <= 1)
                    return;

                if (Unit* caster = GetCaster())
                {
                    if (caster->IsAIEnabled())
                    {
                        if (!caster->GetAI()->GetData(TYPE_BLOOD_CORRUPTION_SIDE))
                        {
                            Trinity::Containers::RandomResizeList(targets, 1);
                            return;
                        }

                        WorldObjectList rightSideTargets;
                        ObjectGuid exceptGUID = caster->GetAI()->GetGUID(TYPE_BLOOD_CORRUPTION_EXCEPT_GUID);

                        for (WorldObjectList::iterator itr = targets.begin(); itr != targets.end(); )
                        {
                            if ((*itr)->GetGUID() == exceptGUID)
                            {
                                itr = targets.erase(itr);
                                continue;
                            }

                            if ((*itr)->GetPositionX() > SpineCenterX)
                            {
                                rightSideTargets.push_back((*itr));
                                itr = targets.erase(itr);
                            }
                            else
                                ++itr;
                        }

                        if (caster->GetAI()->GetData(TYPE_BLOOD_CORRUPTION_SIDE) == SIDE_RIGHT && !rightSideTargets.empty())
                            targets.swap(rightSideTargets);

                        Trinity::Containers::RandomResizeList(targets, 1);

                        if (targets.empty())
                            if (Unit* target = ObjectAccessor::GetUnit(*caster, exceptGUID))
                                targets.push_back(target);
                    }
                }
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_spine_of_deathwing_teleport : public SpellScriptLoader
{
    public:
        spell_spine_of_deathwing_teleport() : SpellScriptLoader("spell_spine_of_deathwing_teleport") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                Position offset = {0.0f, 0.0f, 20.0f, 0.0f};
                const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
                GetHitDest()->RelocateOffset(offset);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_1, SPELL_EFFECT_TELEPORT_UNITS);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class movie_dragon_soul_attack_deathwing_spine : public MovieScript
{
    public:
        movie_dragon_soul_attack_deathwing_spine() : MovieScript("movie_dragon_soul_attack_deathwing_spine") { }

    private:
        void OnMovieEnd(Player* player, uint32 const /*movieId*/)
        {
            player->CastSpell(player, 69815, false);
            player->CastSpell(player, 110660, false);
            player->CastSpell(player, 106054, false);
            player->RemovePet(PET_REMOVE_DISMISS, PET_REMOVE_FLAG_RETURN_REAGENT | PET_REMOVE_FLAG_RESET_CURRENT);

            if (InstanceScript* instance = player->GetInstanceScript())
                if (instance->GetData(TYPE_SPINE_OF_DEATHWING) == TO_BE_DECIDED)
                    instance->SetData(TYPE_SPINE_OF_DEATHWING, SPECIAL);
        }
};

class movie_dragon_soul_attack_deathwing_madness : public MovieScript
{
    public:
        movie_dragon_soul_attack_deathwing_madness() : MovieScript("movie_dragon_soul_attack_deathwing_madness") { }

    private:
        void OnMovieEnd(Player* player, uint32 const /*movieId*/)
        {
            player->CastSpell(player, 69815, false);
            player->CastSpell(player, 110660, false);
            player->CastSpell(player, 110658, false);
            player->RemovePet(PET_REMOVE_DISMISS, PET_REMOVE_FLAG_RETURN_REAGENT | PET_REMOVE_FLAG_RESET_CURRENT);

            if (InstanceScript* instance = player->GetInstanceScript())
                if (instance->GetData(TYPE_MADNESS_OF_DEATHWING) == TO_BE_DECIDED)
                    instance->SetData(TYPE_MADNESS_OF_DEATHWING, SPECIAL);
        }
};

class spell_spine_of_deathwing_check_for_players : public SpellScriptLoader
{
    public:
        spell_spine_of_deathwing_check_for_players() : SpellScriptLoader("spell_spine_of_deathwing_check_for_players") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    if (Unit* caster = GetCaster())
                        if (caster->IsAIEnabled())
                            caster->GetAI()->DoAction(ACTION_ENTER_EVADE);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

#define ALLOWED_MIN_Z 260.f

class spell_spine_of_deathwing_anti_exploit_los_check : public SpellScriptLoader
{
    public:
        spell_spine_of_deathwing_anti_exploit_los_check() : SpellScriptLoader("spell_spine_of_deathwing_anti_exploit_los_check") { }

    private:
        class LosFilter
        {
            public:
                LosFilter(Unit* caster)
                    : m_caster(caster)
                { }

                bool operator()(WorldObject* target)
                {
                    if (Player* player = target->ToPlayer())
                        return player->IsFalling() || m_caster->IsWithinLOSInMap(target) || player->GetPositionZ() > ALLOWED_MIN_Z;

                    return true;
                }

            private:
                Unit* m_caster;
        };

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            WorldObjectList sharedTargets;

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    targets.remove_if(LosFilter(caster));

                sharedTargets = targets;
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_1, TARGET_UNIT_DEST_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_spine_of_deathwing_fiery_grip : public SpellScriptLoader
{
    public:
        spell_spine_of_deathwing_fiery_grip() : SpellScriptLoader("spell_spine_of_deathwing_fiery_grip") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            class AuraFilter
            {
                public:
                    AuraFilter(uint32 spellEntryRoll, uint32 spellEntryGrip)
                        : m_spellEntryRoll(spellEntryRoll)
                        , mm_spellEntryGrip(spellEntryGrip)
                    { }

                    bool operator()(WorldObject* object)
                    {
                        if (Unit* target = object->ToUnit())
                            return target->HasAura(m_spellEntryRoll) ||
                            target->HasAura(mm_spellEntryGrip) ||
                            (target->IsFalling() && !target->HasUnitState(UNIT_STATE_JUMPING));

                        return false;
                    }

                private:
                    uint32 m_spellEntryRoll;
                    uint32 mm_spellEntryGrip;
            };

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (!targets.empty())
                {
                    if (Unit* caster = GetCaster())
                    {
                        uint32 spellEntryGrip = sSpellMgr->GetSpellIdForDifficulty(105490, caster);
                        targets.remove_if(AuraFilter(105777, spellEntryGrip));

                        uint8 targetsCount = caster->GetMap()->Is25ManRaid() ? 3 : 1;

                        if (targets.size() > targetsCount)
                            Trinity::Containers::RandomResizeList(targets, targetsCount);

                        sharedTargets = targets;
                    }
                }

                if (targets.empty())
                {
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
                    return;
                }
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

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_spine_of_deathwing_searing_plasma_selector : public SpellScriptLoader
{
    public:
        spell_spine_of_deathwing_searing_plasma_selector() : SpellScriptLoader("spell_spine_of_deathwing_searing_plasma_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            class AuraFilter
            {
                public:
                    AuraFilter(uint32 spellEntry)
                        : m_spellEntry(spellEntry)
                    { }

                    bool operator()(WorldObject* object)
                    {
                        if (Unit* target = object->ToUnit())
                            return target->HasAura(m_spellEntry);

                        return false;
                    }

                private:
                    uint32 m_spellEntry;
            };

		    void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    uint32 spellEntryGrip = sSpellMgr->GetSpellIdForDifficulty(105490, caster);
                    targets.remove_if(AuraFilter(spellEntryGrip));
                    uint8 targetsCount = caster->GetMap()->Is25ManRaid() ? 3 : 1;
                    Trinity::Containers::RandomResizeList(targets, targetsCount);
                }
            }

            void ExtraEffect(SpellEffIndex effIndex)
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
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class achievement_spine_maybe_he_ll_get_dizzy : public AchievementCriteriaScript
{
    public:
        achievement_spine_maybe_he_ll_get_dizzy() : AchievementCriteriaScript("achievement_spine_maybe_he_ll_get_dizzy") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target)
        {
            if (target && target->IsAIEnabled())
                return bool(target->GetAI()->GetData(TYPE_ACHIEVEMENT_DATA));

            return false;
        }
};

void AddSC_boss_spine_of_deathwing()
{
    new boss_spine_of_deathwing();
    new npc_spine_of_deathwing_spawner();
    new npc_spine_of_deathwing_corruption();
    new npc_spine_of_deathwing_hideous_amalgamation();
    new npc_spine_of_deathwing_corrupted_blood();
    new npc_spine_of_deathwing_burning_tendons();

    new movie_dragon_soul_attack_deathwing_spine();
    new movie_dragon_soul_attack_deathwing_madness();

    new achievement_spine_maybe_he_ll_get_dizzy();

    new spell_spine_of_deathwing_summon_tentacle_selector();
    new spell_spine_of_deathwing_summon_slime();
    new spell_spine_of_deathwing_absorb_blood();
    new spell_spine_of_deathwing_searing_plasma_periodic();
    new spell_spine_of_deathwing_nuclear_blast();
    new spell_spine_of_deathwing_send_map_object_events();
    new spell_spine_of_deathwing_roll_control();
    new spell_spine_of_deathwing_roll_selector();
    new spell_spine_of_deathwing_roll_jump();
    new spell_spine_of_deathwing_ai_inform_action("spell_spine_of_deathwing_energize", ACTION_ENERGIZE, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
    new spell_spine_of_deathwing_ai_inform_action("spell_spine_of_deathwing_seal_armor_breach", ACTION_BREACH_ARMOR_SEALED, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
    new spell_spine_of_deathwing_ai_inform_action("spell_spine_of_deathwing_activate_spawner", ACTION_ACTIVATE_SPAWNER, EFFECT_0, SPELL_EFFECT_DUMMY);
    new spell_spine_of_deathwing_ai_inform_action("spell_spine_of_deathwing_summon_tentacle", ACTION_SUMMON_TENTACLE, EFFECT_0, SPELL_EFFECT_DUMMY);
    new spell_spine_of_deathwing_nuclear_blast_ai_inform();
    new spell_spine_of_deathwing_blood_corruption("spell_spine_of_deathwing_blood_corruption_death", BLOOD_DEATH);
    new spell_spine_of_deathwing_blood_corruption("spell_spine_of_deathwing_blood_corruption_earth", BLOOD_EARTH);
    new spell_spine_of_deathwing_teleport();
    new spell_spine_of_deathwing_check_for_players();
    new spell_spine_of_deathwing_anti_exploit_los_check();
    new spell_spine_of_deathwing_fiery_grip();
    new spell_spine_of_deathwing_searing_plasma_selector();
}

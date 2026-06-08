#include "dragon_soul.h"
#include "AreaTrigger.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "ObjectVisitors.hpp"

enum Shared
{
    ACTION_CRYSTAL_CONDUCTOR_CHARGED    = -1,
    ACTION_HAGARA_ENRAGE                = -2,
    ACTION_START_HAGARA_EVENT           = -3,
    ACTION_OVERLOAD                     = -4,
    ACTION_CRYSTAL_CONDUCTORS_CHARGED   = -5,

    TYPE_HAGARA_MINION_STATE            = 1,
    TYPE_HAGARA_FROST_TEMPEST_STATE     = 2,

    DATA_COMBAT                         = 1,
    DATA_PREPARED                       = 2,
};

struct IceWave
{
    float speed;
    Position startPos;
    Position finishPos;
};

const IceWave IceWaveSP[16]=
{
    {5.589f, {13587.31f, 13612.27f, 122.5033f, 0.f},{13587.31f, 13652.27f, 124.0138f, 0.f}},
    {5.589f, {13587.31f, 13612.27f, 122.5033f, 0.f},{13581.05f, 13572.76f, 124.0138f, 0.f}},
    {6.287f, {13586.64f, 13612.25f, 122.5033f, 0.f},{13587.43f, 13657.24f, 124.0138f, 0.f}},
    {4.892f, {13587.31f, 13612.27f, 122.5033f, 0.f},{13581.83f, 13577.70f, 124.0138f, 0.f}},
    {6.287f, {13586.64f, 13612.25f, 122.5033f, 0.f},{13579.60f, 13567.80f, 124.0138f, 0.f}},
    {4.892f, {13587.31f, 13612.27f, 122.5033f, 0.f},{13587.31f, 13647.27f, 124.0138f, 0.f}},
    {7.262f, {13587.12f, 13612.39f, 122.5033f, 0.f},{13587.12f, 13664.39f, 122.5033f, 0.f}},
    {7.262f, {13587.12f, 13612.39f, 122.5033f, 0.f},{13578.99f, 13561.03f, 122.5033f, 0.f}},
    {4.892f, {13587.10f, 13612.50f, 122.5033f, 0.f},{13621.76f, 13607.63f, 124.0138f, 0.f}},
    {6.287f, {13587.12f, 13611.84f, 122.5033f, 0.f},{13542.12f, 13611.84f, 124.0138f, 0.f}},
    {5.589f, {13587.10f, 13612.50f, 122.5033f, 0.f},{13547.11f, 13611.81f, 124.0138f, 0.f}},
    {7.262f, {13586.97f, 13612.32f, 122.5033f, 0.f},{13534.97f, 13611.41f, 122.5033f, 0.f}},
    {6.287f, {13587.12f, 13611.84f, 122.5033f, 0.f},{13631.68f, 13605.58f, 124.0139f, 0.f}},
    {5.589f, {13587.10f, 13612.50f, 122.5033f, 0.f},{13626.71f, 13606.94f, 124.0138f, 0.f}},
    {7.262f, {13586.97f, 13612.32f, 122.5033f, 0.f},{13638.46f, 13605.08f, 122.5033f, 0.f}},
    {4.892f, {13587.10f, 13612.50f, 122.5033f, 0.f},{13552.11f, 13611.89f, 124.0139f, 0.f}},
};

const Position FrozenCrystalSP[4]=
{
    {13617.500f, 13580.920f, 123.567f, 2.356f},
    {13557.420f, 13643.130f, 123.567f, 5.480f},
    {13557.730f, 13580.650f, 123.567f, 0.803f},
    {13617.320f, 13643.450f, 123.567f, 3.944f},
};

const Position InvisibleStalkerSP[23]=
{
    {13547.130f, 13640.380f, 124.564f, 4.381f},
    {13623.210f, 13643.150f, 123.976f, 2.583f},
    {13615.960f, 13591.290f, 123.567f, 0.890f},
    {13635.580f, 13603.280f, 124.564f, 1.257f},
    {13554.280f, 13616.740f, 123.567f, 4.677f},
    {13602.530f, 13567.410f, 123.567f, 0.593f},
    {13561.760f, 13652.180f, 124.231f, 4.154f},
    {13587.540f, 13662.190f, 124.564f, 3.316f},
    {13603.310f, 13644.800f, 123.567f, 2.601f},
    {13543.080f, 13599.560f, 123.567f, 5.044f},
    {13625.580f, 13582.250f, 124.564f, 1.100f},
    {13570.410f, 13642.200f, 123.567f, 3.944f},
    {13541.180f, 13618.390f, 123.567f, 4.887f},
    {13608.940f, 13653.590f, 123.567f, 2.810f},
    {13556.290f, 13599.990f, 123.567f, 4.835f},
    {13559.140f, 13632.120f, 123.567f, 4.171f},
    {13584.360f, 13565.240f, 123.567f, 0.367f},
    {13621.410f, 13606.000f, 123.567f, 1.047f},
    {13598.280f, 13579.910f, 123.567f, 0.384f},
    {13551.670f, 13580.790f, 124.143f, 5.707f},
    {13586.180f, 13647.710f, 123.567f, 3.107f},
    {13633.990f, 13621.600f, 123.671f, 1.920f},
    {13613.280f, 13634.440f, 123.567f, 2.374f},
};

const Position CrystalConductorSP[8]=
{
    {13608.15f, 13589.60f, 123.4150f, 2.286f},
    {13607.61f, 13633.62f, 122.9030f, 3.944f},
    {13567.28f, 13633.73f, 123.0290f, 5.463f},
    {13566.75f, 13590.02f, 123.3520f, 0.803f},
    {13587.28f, 13658.63f, 123.5672f, 4.661f},
    {13541.83f, 13611.32f, 123.5672f, 0.000f},
    {13587.39f, 13566.77f, 123.5672f, 1.484f},
    {13633.02f, 13612.08f, 123.5672f, 3.142f},
};

const Position DummyLightningTargetSP[12]=
{
    {13631.300f, 13617.390f, 123.567f, 0.f},
    {13551.080f, 13602.440f, 123.567f, 0.f},
    {13562.740f, 13567.910f, 124.564f, 0.f},
    {13572.130f, 13595.530f, 122.503f, 0.f},
    {13538.650f, 13611.650f, 124.564f, 0.f},
    {13558.740f, 13640.550f, 123.567f, 0.f},
    {13592.170f, 13651.890f, 123.567f, 0.f},
    {13584.610f, 13569.580f, 123.567f, 0.f},
    {13602.550f, 13606.190f, 122.503f, 0.f},
    {13587.200f, 13624.790f, 122.503f, 0.f},
    {13616.330f, 13592.750f, 123.567f, 0.f},
    {13610.910f, 13637.110f, 123.567f, 0.f},
};

struct IntroWavePath
{
    uint32 entry;
    uint8 splineId;
    Position spawnPos;
};

const IntroWavePath FirstWave[4]=
{
    { 57807, 1, { 13548.27f, 13617.46f, 123.5672f, 0.0f } },
    { 57807, 2, { 13548.12f, 13609.38f, 123.5672f, 0.0f } },
    { 57817, 1, { 13548.92f, 13614.61f, 123.5672f, 0.0f } },
    { 57817, 2, { 13549.15f, 13611.93f, 123.5672f, 0.0f } },
};

const IntroWavePath ThirdWave[6]=
{
    { 57807, 3, { 13585.10f, 13653.66f, 123.5672f, 0.0f } },
    { 57807, 4, { 13590.10f, 13569.51f, 123.5672f, 0.0f } },
    { 57817, 3, { 13590.76f, 13653.54f, 123.5672f, 0.0f } },
    { 57817, 4, { 13584.43f, 13569.16f, 123.5672f, 0.0f } },
    { 57823, 1, { 13587.97f, 13653.73f, 123.5672f, 0.0f } },
    { 57823, 2, { 13587.59f, 13569.37f, 123.5672f, 0.0f } },
};

const Position TwilightPortalSP[6]=
{
    // wave 1
    {13546.790f, 13612.830f, 123.567f, 3.142f},
    // wave 2
    {13558.170f, 13581.250f, 123.567f, 0.925f},
    {13557.430f, 13642.390f, 123.567f, 5.445f},
    // wave 3
    {13587.980f, 13652.600f, 123.567f, 4.747f},
    {13587.380f, 13570.320f, 123.567f, 1.606f},
    // wave 4
    {13569.300f, 13612.140f, 122.503f, 3.089f},
};

struct IntroWave
{
    uint32 entry;
    Position spawnPos;
};

const Position SecondWaveAdept[2]=
{
    {13556.900f, 13643.540f, 123.567f, 5.550f},
    {13557.910f, 13581.160f, 123.567f, 0.785f},
};

const Position SecondWaveFragment[10]=
{
    {13558.050f, 13642.300f, 123.567f, 5.585f},
    {13560.840f, 13644.160f, 123.567f, 5.585f},
    {13557.390f, 13639.740f, 123.567f, 5.585f},
    {13561.080f, 13641.890f, 123.567f, 5.585f},
    {13559.670f, 13639.130f, 123.567f, 5.585f},
    {13560.200f, 13583.330f, 123.567f, 0.820f},
    {13559.200f, 13585.750f, 123.567f, 0.820f},
    {13561.900f, 13581.280f, 123.567f, 0.820f},
    {13562.080f, 13584.360f, 123.567f, 0.820f},
    {13557.650f, 13583.450f, 123.567f, 0.820f},
};

const Position FourthWaveFragment[10]=
{
    {13569.680f, 13612.250f, 122.503f, 5.847f},
    {13569.340f, 13616.060f, 122.503f, 1.693f},
    {13570.000f, 13608.250f, 122.503f, 2.321f},
    {13566.240f, 13614.100f, 122.503f, 3.386f},
    {13573.030f, 13615.210f, 122.503f, 0.942f},
    {13573.790f, 13610.630f, 122.503f, 0.087f},
    {13572.920f, 13605.800f, 122.503f, 5.690f},
    {13566.480f, 13609.910f, 122.503f, 3.089f},
    {13567.200f, 13606.200f, 122.503f, 4.014f},
    {13570.520f, 13602.910f, 122.503f, 5.131f},
};

const Position LieutenantSharaSP = {13570.630f, 13612.190f, 122.469f, 6.239f};

const Position RoomCenter = {13587.5f, 13611.9f, 122.42f, 1.325429f};

const Position BoundLightningElementalSP = {13628.440f, 13610.420f, 123.567f, 3.089f};

const Position HoverDiskSP = {13549.960f, 13613.250f, 133.127f, 0.f};

class boss_hagara_the_stormbinder : public CreatureScript
{
    public:
        boss_hagara_the_stormbinder() : CreatureScript("boss_hagara_the_stormbinder") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, TYPE_HAGARA_THE_STORMBINDER)
                , iceTombs(creature)
                , introMinionsCount(0)
                , introEvent(INTRO_EVENT_STATE_NOT_STARTED)
                , introMinionState(DATA_PREPARED)
            { }

            enum
            {
                EVENT_FROZEN_TEMPEST_BEGIN              = 1,
                EVENT_FROZEN_TEMPEST_CAST               = 2,
                EVENT_FROZEN_TEMPEST_SUMMON             = 3,
                EVENT_FROZEN_TEMPEST_ICE_WAVE           = 4,
                EVENT_FROZEN_TEMPEST_ICE_WAVE_MOVE      = 5,
                EVENT_FROZEN_TEMPEST_CHECK_PLAYERS      = 6,
                EVENT_FROZEN_TEMPEST_ICECLE             = 7,
                EVENT_FROZEN_TEMPEST_FROSTFLAKE         = 8,
                EVENT_FROZEN_TEMPEST_DONE               = 9,
                EVENT_LIGHTNING_STORM_BEGIN             = 10,
                EVENT_LIGHTNING_STORM_CAST              = 11,
                EVENT_LIGHTNING_STORM_SUMMON            = 12,
                EVENT_LIGHTNING_STORM_DUMMY_LIGHTNING   = 13,
                EVENT_LIGHTNING_STORM_PILLARS           = 14,
                EVENT_LIGHTNING_STORM_DONE              = 15,
                EVENT_ICE_LANCE                         = 16,
                EVENT_ICE_TOMB                          = 17,
                EVENT_SHATTERED_ICE                     = 18,
                EVENT_FOCUSED_ASSAULT                   = 19,

                HAGARA_BASIC_EVENT_ID                   = 1055689,
                HAGARA_MINIONS_EVENT_ID                 = 1155689,

                YELL_INTRO_1                            = 1,
                YELL_INTRO_2                            = 2,
                YELL_INTRO_3                            = 3,
                YELL_INTRO_4                            = 4,
                YELL_INTRO_5                            = 5,
                YELL_AGGRO                              = 6,
                YELL_ICE_LANCE                          = 7,
                YELL_ICE_TOMB                           = 8,
                YELL_ICE_WAVE                           = 9,
                YELL_FROZEN_BINDING_CRYSTAL_DESTROYED   = 10,
                YELL_LIGHTING_STORM                     = 11,
                YELL_OVERLOAD                           = 12,
                YELL_FEEDBACK                           = 13,
                YELL_KILL_PLAYER                        = 14,
                YELL_DEATH                              = 15,

                ACTION_FIRST_WAVE                       = 1,
                ACTION_SECOND_WAVE                      = 2,
                ACTION_THIRD_WAVE                       = 3,
                ACTION_FOURTH_WAVE                      = 4,
                ACTION_FINISH_INTRO                     = 5,
                ACTION_MINION_COMBAT                    = 6,
                ACTION_INTRO_DONE                       = 7,

                INTRO_EVENT_STATE_NOT_STARTED           = 1,
                INTRO_EVENT_STATE_DONE                  = 2,
                INTRO_EVENT_STATE_TO_BE_DECIDED         = 3,
                INTRO_EVENT_STATE_FIRST_WAVE            = 4,
                INTRO_EVENT_STATE_SECOND_WAVE           = 5,
                INTRO_EVENT_STATE_THIRD_WAVE            = 6,
                INTRO_EVENT_STATE_FOURTH_WAVE           = 7,
            };

            typedef GuidList Players;

            struct IcicleGUID
            {
                ObjectGuid guid;
                uint8 iterationsCount;
            };

            struct FrostflakeSnare
            {
                ObjectGuid guid;
                Players playersInLake;
                Players playersOutOfLake;
            };

            typedef std::list<FrostflakeSnare> Frostflake;

            Players playersInBubble;
            Players playersOutOfBubble;
            SummonList iceTombs;
            Frostflake frostflakes;
            ObjectGuid dummyLightningGUID[12];
            ObjectGuid iceWaveGUID[16];
            ObjectGuid wateryEntrenchmentGUID;
            ObjectGuid hoverDiskGUID;
            IcicleGUID stalkerGUID[23];
            uint8 crystalsCount;
            uint8 introEvent;
            uint8 introMinionsCount;
            uint8 introMinionState;
            bool isStorm;

            void InitializeAI()
            {
                if (instance->GetData(TYPE_HAGARA_THE_STORMBINDER) == DONE)
                {
                    float x, y, z, o = 0.f;
                    RoomCenter.GetPosition(x, y, z);
                    me->NearTeleportTo(x, y, z, o);
                    me->SetHomePosition(x, y, z, o);
                    me->SetVisible(true);
                    introEvent = INTRO_EVENT_STATE_DONE;
                }
                else
                {
                    me->SetVisible(false);
                    me->SummonGameObject(210132, 13587.37f, 13611.96f, 122.42f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f);
                }

                Reset();
                me->setActive(true);
            }

            void Reset()
            {
                if (introEvent == INTRO_EVENT_STATE_DONE)
                {
                    _Reset();
                    me->SetReactState(REACT_AGGRESSIVE);
                    crystalsCount = 0;
                    EventDespawn();
                }
                else
                {
                    me->SetReactState(REACT_PASSIVE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                }

                if (urand(0, 1))
                {
                    me->CastSpell(me, 109670, false);
                    events.ScheduleEvent(EVENT_LIGHTNING_STORM_BEGIN, 30000);
                }
                else
                {
                    me->CastSpell(me, 109671, false);
                    events.ScheduleEvent(EVENT_FROZEN_TEMPEST_BEGIN, 30000);
                }

                me->lootForPickPocketed = false;
            }

            void EventDespawn()
            {
                FrozenTempestDone();
                LightningStormDone();
                DespawnIcecleStalker();
                DespawnDummyLightning();
                SetWeather(1, 0.f);
                me->CancelMissile(104451);
                me->m_Events.DeleteEventId(HAGARA_BASIC_EVENT_ID);

                if (Creature* disk = ObjectAccessor::GetCreature(*me, hoverDiskGUID))
                    disk->DespawnOrUnsummon();

                for (SummonList::const_iterator itr = iceTombs.begin(); itr != iceTombs.end(); ++itr)
                    if (Creature* tomb = sObjectAccessor->GetCreature(*me, *itr))
                        tomb->Kill(tomb);
            }

            void DespawnDummyLightning()
            {
                for (uint8 i = 0; i < 12; ++i)
                    if (Creature* lightning = ObjectAccessor::GetCreature(*me, dummyLightningGUID[i]))
                        lightning->DespawnOrUnsummon();

                memset(&dummyLightningGUID, 0, sizeof(dummyLightningGUID));
            }

            void DespawnIceWave()
            {
                for (uint8 i = 0; i < 16; ++i)
                {
                    if (Creature* ice = ObjectAccessor::GetCreature(*me, iceWaveGUID[i]))
                    {
                        DragonSoul::RemoveAllAurasFromCreature(ice);
                        ice->DespawnOrUnsummon(2000);
                    }
                }

                memset(&iceWaveGUID, 0, sizeof(iceWaveGUID));
                playersInBubble.clear();
                playersOutOfBubble.clear();
            }

            void DespawnIcecleStalker()
            {
                for (uint8 i = 0; i < 23; ++i)
                {
                    if (Creature* ice = ObjectAccessor::GetCreature(*me, stalkerGUID[i].guid))
                        ice->DespawnOrUnsummon();

                    stalkerGUID[i].guid.Clear();
                    stalkerGUID[i].iterationsCount = 0;
                }
            }

            void DespawnFrostflakes()
            {
                for (Frostflake::iterator itr = frostflakes.begin(); itr != frostflakes.end(); )
                {
                    if (AreaTrigger* trigger = ObjectAccessor::GetAreaTrigger(*me, itr->guid))
                        trigger->Remove();

                    itr->playersInLake.clear();
                    itr->playersOutOfLake.clear();
                    itr = frostflakes.erase(itr);
                }
            }

            void FrozenTempestDone()
            {
                if (AreaTrigger* trigger = ObjectAccessor::GetAreaTrigger(*me, wateryEntrenchmentGUID))
                    trigger->Remove();

                isStorm = false;
                summons.DespawnEntry(56136);
                SetWeather(1, 0.f);
                DespawnIceWave();
                DespawnFrostflakes();
                wateryEntrenchmentGUID.Clear();
                playersInBubble.clear();
                playersOutOfBubble.clear();
                me->CastStop();
                me->SetReactState(REACT_AGGRESSIVE);

                uint32 const aurasToRemove[]=
                {
                    109325,
                    110316,
                    110317,
                    113836,
                };

                instance->DoRemoveAurasDueToSpellOnPlayers(std::begin(aurasToRemove), std::end(aurasToRemove));
            }

            void LightningStormDone()
            {
                isStorm = false;
                SetWeather(1, 0.f);
                summons.DespawnEntry(56165);
                me->CastStop();
                me->SetReactState(REACT_AGGRESSIVE);
                uint32 damageSpellId = sSpellMgr->GetSpellIdForDifficulty(105369, me);

                uint32 const aurasToRemove[]=
                {
                    damageSpellId,
                    105367,
                };

                instance->DoRemoveAurasDueToSpellOnPlayers(std::begin(aurasToRemove), std::end(aurasToRemove));
            }

            void JustAreaTriggerCreated(AreaTrigger* trigger)
            {
                switch (trigger->GetEntry())
                {
                    case 7408:
                        wateryEntrenchmentGUID = trigger->GetGUID();
                        break;
                    case 7418:
                        {
                            FrostflakeSnare lake;
                            lake.guid = trigger->GetGUID();

                            Map::PlayerList const &players = me->GetMap()->GetPlayers();

                            for(Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                            {
                                if (Player* player = itr->GetSource())
                                {
                                    if (trigger->GetExactDist2d(player) <= 10.f)
                                    {
                                        player->AddAura(110316, player);
                                        lake.playersInLake.push_back(player->GetGUID());
                                    }
                                    else
                                        lake.playersOutOfLake.push_back(player->GetGUID());
                                }
                            }

                            frostflakes.push_back(lake);
                        }
                        break;
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_HAGARA_MINION_STATE && introMinionState != data)
                {
                    introMinionState = data;

                    switch (data)
                    {
                        case DATA_COMBAT:
                            instance->SetData(TYPE_HAGARA_THE_STORMBINDER, IN_PROGRESS);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MINION_COMBAT), me->m_Events.CalculateTime(2000), true, HAGARA_MINIONS_EVENT_ID);
                            break;
                        case DATA_PREPARED:
                            instance->SetData(TYPE_HAGARA_THE_STORMBINDER, NOT_STARTED);
                            me->m_Events.DeleteEventId(HAGARA_MINIONS_EVENT_ID);
                            break;
                    }
                }
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_HAGARA_FROST_TEMPEST_STATE)
                    return uint32(isStorm);

                return 0;
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_CRYSTAL_CONDUCTOR_CHARGED:
                        Talk(YELL_OVERLOAD);
                        break;
                    case ACTION_CRYSTAL_CONDUCTORS_CHARGED:
                        Talk(YELL_FEEDBACK);
                        events.RescheduleEvent(EVENT_LIGHTNING_STORM_DONE, 250);
                        break;
                    case ACTION_HAGARA_ENRAGE:
                        me->CastSpell(me, 64238, true);
                        break;
                    case ACTION_START_HAGARA_EVENT:
                        {
                            if (introEvent == INTRO_EVENT_STATE_NOT_STARTED)
                            {
                                introEvent = INTRO_EVENT_STATE_FIRST_WAVE;
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FIRST_WAVE), me->m_Events.CalculateTime(5000), true, HAGARA_BASIC_EVENT_ID);
                            }
                        }
                        break;
                    case ACTION_FIRST_WAVE:
                        {
                            instance->SetData(TYPE_HAGARA_THE_STORMBINDER, IN_PROGRESS);
                            me->SummonCreature(57809, TwilightPortalSP[0]);

                            if (Creature* disk = me->SummonCreature(57924, HoverDiskSP))
                            {
                                hoverDiskGUID = disk->GetGUID();
                                me->EnterVehicle(disk);
                            }

                            for (uint8 i = 0; i < 4; ++i)
                            {
                                if (Creature* minion = me->SummonCreature(FirstWave[i].entry, FirstWave[i].spawnPos, TEMPSUMMON_DEAD_DESPAWN, 60000))
                                {
                                    minion->CastSpell(minion, 107996, false);
                                    minion->GetMotionMaster()->MoveSplinePath(FirstWave[i].splineId, false, true, 0.f, false, false);
                                }
                            }

                            me->SetVisible(true);
                            me->CastSpell(me, 107996, false);
                            Talk(YELL_INTRO_1);
                            introMinionsCount = 4;
                        }
                        break;
                    case ACTION_SECOND_WAVE:
                        {
                            for (uint8 i = 1; i <= 2; ++i)
                                me->SummonCreature(57809, TwilightPortalSP[i]);

                            for (uint8 i = 0; i < 2; ++i)
                                if (Creature* minion = me->SummonCreature(57823, SecondWaveAdept[i], TEMPSUMMON_DEAD_DESPAWN, 60000))
                                    minion->CastSpell(minion, 107996, false);

                            for (uint8 i = 0; i < 10; ++i)
                                if (Creature* minion = me->SummonCreature(57819, SecondWaveFragment[i], TEMPSUMMON_DEAD_DESPAWN, 60000))
                                    minion->CastSpell(minion, 107996, false);

                            introMinionsCount = 12;
                            introEvent = INTRO_EVENT_STATE_SECOND_WAVE;
                        }
                        break;
                    case ACTION_THIRD_WAVE:
                        {
                            for (uint8 i = 3; i <= 4; ++i)
                                me->SummonCreature(57809, TwilightPortalSP[i]);

                            for (uint8 i = 0; i < 6; ++i)
                            {
                                if (Creature* minion = me->SummonCreature(ThirdWave[i].entry, ThirdWave[i].spawnPos, TEMPSUMMON_DEAD_DESPAWN, 60000))
                                {
                                    minion->CastSpell(minion, 107996, false);
                                    minion->GetMotionMaster()->MoveSplinePath(ThirdWave[i].splineId, false, true, 0.f, false, false);
                                }
                            }

                            introMinionsCount = 6;
                            introEvent = INTRO_EVENT_STATE_THIRD_WAVE;
                        }
                        break;
                    case ACTION_FOURTH_WAVE:
                        {
                            me->SummonCreature(57809, TwilightPortalSP[5]);

                            if (Creature* minion = me->SummonCreature(57821, LieutenantSharaSP, TEMPSUMMON_DEAD_DESPAWN, 60000))
                                minion->CastSpell(minion, 107996, false);

                            for (uint8 i = 0; i < 10; ++i)
                                if (Creature* minion = me->SummonCreature(57819, FourthWaveFragment[i], TEMPSUMMON_DEAD_DESPAWN, 60000))
                                    minion->CastSpell(minion, 107996, false);

                            introMinionsCount = 11;
                            introEvent = INTRO_EVENT_STATE_FOURTH_WAVE;
                        }
                        break;
                    case ACTION_FINISH_INTRO:
                        {
                            if (Creature* disk = ObjectAccessor::GetCreature(*me, hoverDiskGUID))
                                disk->DespawnOrUnsummon(1000);

                            float x, y, z, o = 0.f;
                            RoomCenter.GetPosition(x, y, z);
                            me->setVehicleEjectPos(x, y, z, o);
                            me->SetHomePosition(x, y, z, o);
                            me->ExitVehicle();
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_DONE), me->m_Events.CalculateTime(2000), true, HAGARA_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_INTRO_DONE:
                        introEvent = INTRO_EVENT_STATE_DONE;
                        instance->SetData(TYPE_HAGARA_THE_STORMBINDER, DONE);
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        break;
                    case ACTION_MINION_COMBAT:
                        {
                            for (SummonList::iterator itr = summons.begin(); itr != summons.end(); ++itr)
                                if (Creature* minion = ObjectAccessor::GetCreature(*me, *itr))
                                    if (!minion->IsInCombat())
                                        minion->SetInCombatWithZone();
                        }
                        break;
                }
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/)
            {
                switch (summoned->GetEntry())
                {
                    case 56136:
                        {
                            summons.Despawn(summoned);
                            summoned->CastSpell(me, 105312, true);

                            --crystalsCount;

                            if (!crystalsCount)
                            {
                                Talk(YELL_FEEDBACK);
                                events.RescheduleEvent(EVENT_FROZEN_TEMPEST_DONE, 250);
                            }
                            else
                                Talk(YELL_FROZEN_BINDING_CRYSTAL_DESTROYED);
                        }
                        break;
                    case 57807:
                    case 57817:
                    case 57823:
                    case 57819:
                    case 57821:
                        {
                            --introMinionsCount;
                            uint8 actionNextWave;

                            if (introMinionsCount == 0 && introEvent != INTRO_EVENT_STATE_TO_BE_DECIDED)
                            {
                                me->m_Events.DeleteEventId(HAGARA_MINIONS_EVENT_ID);
                                introMinionState = DATA_PREPARED;
                                summons.DespawnEntry(57809);
                                summons.Clear();

                                switch (introEvent)
                                {
                                    case INTRO_EVENT_STATE_FIRST_WAVE:
                                        Talk(YELL_INTRO_2);
                                        actionNextWave = ACTION_SECOND_WAVE;
                                        introEvent = INTRO_EVENT_STATE_TO_BE_DECIDED;
                                        break;
                                    case INTRO_EVENT_STATE_SECOND_WAVE:
                                        Talk(YELL_INTRO_3);
                                        actionNextWave = ACTION_THIRD_WAVE;
                                        introEvent = INTRO_EVENT_STATE_TO_BE_DECIDED;
                                        break;
                                    case INTRO_EVENT_STATE_THIRD_WAVE:
                                        {
                                            Talk(YELL_INTRO_4);
                                            actionNextWave = ACTION_FOURTH_WAVE;
                                            introEvent = INTRO_EVENT_STATE_TO_BE_DECIDED;

                                            if (Creature* disk = ObjectAccessor::GetCreature(*me, hoverDiskGUID))
                                                disk->GetMotionMaster()->MoveSplinePath(1, true, false, 10.f);
                                        }
                                        break;
                                    case INTRO_EVENT_STATE_FOURTH_WAVE:
                                        {
                                            Talk(YELL_INTRO_5);
                                            introEvent = INTRO_EVENT_STATE_TO_BE_DECIDED;

                                            if (Creature* disk = ObjectAccessor::GetCreature(*me, hoverDiskGUID))
                                            {
                                                disk->GetMotionMaster()->MovePoint(0, 13584.172f, 13615.419f, 123.576f);
                                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINISH_INTRO), me->m_Events.CalculateTime(disk->GetSplineDuration()), true, HAGARA_BASIC_EVENT_ID);
                                            }
                                        }
                                        return;
                                    default:
                                        return;
                                }

                                me->m_Events.AddEvent(new DelayEventDoAction(me, actionNextWave), me->m_Events.CalculateTime(5000), true, HAGARA_BASIC_EVENT_ID);
                            }
                        }
                        break;
                }
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 56136:
                        summoned->SetNativeDisplayId(40058);
                        summoned->SetReactState(REACT_PASSIVE);
                        summoned->CastSpell(summoned, 105311, true, NULL, NULL, me->GetGUID());
                        summoned->CastSpell(summoned, 70618, true);
                        break;
                    case 56104:
                    case 56176:
                    case 32780:
                    case 57924:
                        return;
                    case 55695:
                        iceTombs.Summon(summoned);
                        return;
                }

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(YELL_AGGRO);
                events.ScheduleEvent(EVENT_FOCUSED_ASSAULT, 4000);
                events.ScheduleEvent(EVENT_ICE_LANCE, 10000);
                events.ScheduleEvent(EVENT_SHATTERED_ICE, 10500);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_HAGARA_ENRAGE), me->m_Events.CalculateTime(480000), true, HAGARA_BASIC_EVENT_ID);

                for (uint8 i = 0; i < 23; ++i)
                    if (Creature* stalker = me->SummonCreature(32780, InvisibleStalkerSP[i]))
                        stalkerGUID[i].guid = stalker->GetGUID();

                for (uint8 i = 0; i < 12; ++i)
                    if (Creature* stalker = me->SummonCreature(56176, DummyLightningTargetSP[i]))
                        dummyLightningGUID[i] = stalker->GetGUID();
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(YELL_KILL_PLAYER);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(YELL_DEATH);
                EventDespawn();
            }

            void StartStorm(uint8 stromEventId)
            {
                isStorm = true;
                me->SetReactState(REACT_PASSIVE);
                AttackStop();
                float x, y, z, o;
                RoomCenter.GetPosition(x, y, z, o);
                me->NearTeleportTo(x, y, z, o);
                events.Reset();
                events.ScheduleEvent(stromEventId, 500);
            }

            void SetWeather(uint32 weather, float grade)
            {
                Map* map = me->GetMap();
                WorldPacket data(SMSG_WEATHER, (4+4+4));
                data << uint32(weather) << float(grade) << uint8(0);
                map->SendToPlayers(&data);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if ((me->HasUnitState(UNIT_STATE_CASTING) || me->GetUInt32Value(UNIT_CHANNEL_SPELL)) && !isStorm)
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FROZEN_TEMPEST_BEGIN:
                            StartStorm(EVENT_FROZEN_TEMPEST_CAST);
                            break;
                        case EVENT_FROZEN_TEMPEST_CAST:
                            Talk(YELL_ICE_WAVE);
                            me->CastSpell(me, 109553, false);
                            events.ScheduleEvent(EVENT_FROZEN_TEMPEST_SUMMON, 5000);
                            break;
                        case EVENT_FROZEN_TEMPEST_SUMMON:
                            {
                                Map::PlayerList const &players = me->GetMap()->GetPlayers();

                                for(Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                                {
                                    if (Player* player = itr->GetSource())
                                    {
                                        if (me->GetExactDist2d(player) <= 31.f)
                                        {
                                            player->AddAura(110317, player);
                                            playersInBubble.push_back(player->GetGUID());
                                        }
                                        else
                                            playersOutOfBubble.push_back(player->GetGUID());
                                    }
                                }

                                for (uint8 i = 0; i < 4; ++i)
                                    me->SummonCreature(56136, FrozenCrystalSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000);

                                crystalsCount = 4;
                                SetWeather(84, 0.3f);
                                events.ScheduleEvent(EVENT_FROZEN_TEMPEST_CHECK_PLAYERS, 100);
                                events.ScheduleEvent(EVENT_FROZEN_TEMPEST_ICECLE, 1000);
                                events.ScheduleEvent(EVENT_FROZEN_TEMPEST_ICE_WAVE, 7500);
                                events.ScheduleEvent(EVENT_FROZEN_TEMPEST_DONE, 300000);

                                if (IsHeroic())
                                    events.ScheduleEvent(EVENT_FROZEN_TEMPEST_FROSTFLAKE, 5000);
                            }
                            break;
                        case EVENT_FROZEN_TEMPEST_ICE_WAVE:
                            {
                                for (uint8 i = 0; i < 16; ++i)
                                {
                                    if (Creature* ice = me->SummonCreature(56104, IceWaveSP[i].startPos))
                                    {
                                        iceWaveGUID[i] = ice->GetGUID();
                                        ice->CastSpell(ice, 105265, false);
                                        ice->SetDisableGravity(true);
                                        ice->SetCanFly(true);

                                        // TODO: need implement Enter_Cycle flag
                                        Movement::MoveSplineInit init(ice);
                                        init.MoveTo(IceWaveSP[i].finishPos.GetPositionX(), IceWaveSP[i].finishPos.GetPositionY(), IceWaveSP[i].finishPos.GetPositionZ());
                                        init.SetVelocity(IceWaveSP[i].speed);
                                        init.Launch();
                                    }
                                }

                                events.ScheduleEvent(EVENT_FROZEN_TEMPEST_ICE_WAVE_MOVE, 7500);
                            }
                            break;
                        case EVENT_FROZEN_TEMPEST_ICE_WAVE_MOVE:
                            {
                                for (uint8 i = 0; i < 16; ++i)
                                    if (Creature* ice = ObjectAccessor::GetCreature(*me, iceWaveGUID[i]))
                                        ice->GetMotionMaster()->MoveSplinePath(i, true, false, IceWaveSP[i].speed, true);
                            }
                            break;
                        case EVENT_FROZEN_TEMPEST_CHECK_PLAYERS:
                            {
                                for (Frostflake::iterator lake = frostflakes.begin(); lake != frostflakes.end(); ++lake)
                                {
                                    if (AreaTrigger* trigger = ObjectAccessor::GetAreaTrigger(*me, lake->guid))
                                    {
                                        float x, y;
                                        trigger->GetPosition(x, y);

                                        for (Players::iterator itr = lake->playersInLake.begin(); itr != lake->playersInLake.end(); )
                                        {
                                            if (Player* player = ObjectAccessor::GetPlayer(*me, *itr))
                                            {
                                                if (player->GetExactDist2d(x, y) > 10.f)
                                                {
                                                    player->RemoveAura(110316);
                                                    lake->playersOutOfLake.push_back(*itr);
                                                    itr = lake->playersInLake.erase(itr);
                                                    continue;
                                                }
                                            }

                                            ++itr;
                                        }

                                        for (Players::iterator itr = lake->playersOutOfLake.begin(); itr != lake->playersOutOfLake.end(); )
                                        {
                                            if (Player* player = ObjectAccessor::GetPlayer(*me, *itr))
                                            {
                                                if (player->GetExactDist2d(x, y) <= 10.f)
                                                {
                                                    player->AddAura(110316, player);
                                                    lake->playersInLake.push_back(*itr);
                                                    itr = lake->playersOutOfLake.erase(itr);
                                                    continue;
                                                }
                                            }

                                            ++itr;
                                        }
                                    }
                                }

                                for (Players::iterator itr = playersInBubble.begin(); itr != playersInBubble.end(); )
                                {
                                    if (Player* player = ObjectAccessor::GetPlayer(*me, *itr))
                                    {
                                        if (me->GetExactDist2d(player) > 31.f)
                                        {
                                            player->RemoveAura(110317);
                                            playersOutOfBubble.push_back(*itr);
                                            itr = playersInBubble.erase(itr);
                                            continue;
                                        }
                                    }

                                    ++itr;
                                }

                                for (Players::iterator itr = playersOutOfBubble.begin(); itr != playersOutOfBubble.end(); )
                                {
                                    if (Player* player = ObjectAccessor::GetPlayer(*me, *itr))
                                    {
                                        if (me->GetExactDist2d(player) <= 31.f)
                                        {
                                            player->AddAura(110317, player);
                                            playersInBubble.push_back(*itr);
                                            itr = playersOutOfBubble.erase(itr);
                                            continue;
                                        }
                                    }

                                    ++itr;
                                }

                                events.ScheduleEvent(EVENT_FROZEN_TEMPEST_CHECK_PLAYERS, 100);
                            }
                            break;
                        case EVENT_FROZEN_TEMPEST_ICECLE:
                            {
                                uint8 castCount = 0;
                                uint8 i = 0;
                                uint8 count = urand(1, 3);
                                uint8 indexes[] = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22};
                                std::random_shuffle(indexes, indexes + 23);

                                while (castCount < count && i < 23)
                                {
                                    if (Creature* stalker = ObjectAccessor::GetCreature(*me, stalkerGUID[indexes[i]].guid))
                                    {
                                        if (!stalkerGUID[indexes[i]].iterationsCount)
                                        {
                                            ++castCount;
                                            stalkerGUID[indexes[i]].iterationsCount = 8;
                                            stalker->CastSpell((Unit*)NULL, 109315, false, NULL, NULL, me->GetGUID());
                                        }
                                        else
                                            --stalkerGUID[indexes[i]].iterationsCount;
                                    }

                                    ++i;
                                }

                                events.ScheduleEvent(EVENT_FROZEN_TEMPEST_ICECLE, 1000);
                            }
                            break;
                        case EVENT_FROZEN_TEMPEST_FROSTFLAKE:
                            me->CastSpell((Unit*)NULL, 109325, true);
                            events.ScheduleEvent(EVENT_FROZEN_TEMPEST_FROSTFLAKE, 5000);
                            break;
                        case EVENT_FROZEN_TEMPEST_DONE:
                            crystalsCount = 0;
                            FrozenTempestDone();
                            DragonSoul::RemoveAllAurasFromCreature(me, 64238);
                            me->CastSpell(me, 109670, false);
                            me->CastSpell(me, 108934, false);
                            events.Reset();
                            events.ScheduleEvent(EVENT_ICE_LANCE, 12000);
                            events.ScheduleEvent(EVENT_FOCUSED_ASSAULT, 15500);
                            events.ScheduleEvent(EVENT_ICE_TOMB, 20000);
                            events.ScheduleEvent(EVENT_SHATTERED_ICE, 10500);
                            events.ScheduleEvent(EVENT_LIGHTNING_STORM_BEGIN, 62000);
                            break;
                        case EVENT_LIGHTNING_STORM_BEGIN:
                            me->SendPlaySpellVisualKit(21805, 0);
                            StartStorm(EVENT_LIGHTNING_STORM_CAST);
                            break;
                        case EVENT_LIGHTNING_STORM_CAST:
                            Talk(YELL_LIGHTING_STORM);
                            SetWeather(21, 1.f);
                            me->CastSpell(me, 109561, false);
                            events.ScheduleEvent(EVENT_LIGHTNING_STORM_SUMMON, 2000);
                            events.ScheduleEvent(EVENT_LIGHTNING_STORM_DONE, 300000);
                            break;
                        case EVENT_LIGHTNING_STORM_SUMMON:
                            {
                                uint8 startIndex = 0;
                                uint8 endIndex = 4;
                                crystalsCount = 4;

                                switch (me->GetMap()->GetDifficulty())
                                {
                                    case RAID_DIFFICULTY_25MAN_NORMAL:
                                    case RAID_DIFFICULTY_25MAN_HEROIC:
                                        startIndex = 4;
                                        endIndex = 8;
                                        break;
                                    case RAID_DIFFICULTY_10MAN_HEROIC:
                                        endIndex = 8;
                                        crystalsCount = 8;
                                        break;
                                }

                                for (uint8 i = startIndex; i < endIndex; ++i)
                                    me->SummonCreature(56165, CrystalConductorSP[i]);

                                me->SummonCreature(56700, BoundLightningElementalSP);
                                events.ScheduleEvent(EVENT_LIGHTNING_STORM_DUMMY_LIGHTNING, 1000);

                                if (IsHeroic())
                                    events.ScheduleEvent(EVENT_LIGHTNING_STORM_PILLARS, 5000);
                            }
                            break;
                        case EVENT_LIGHTNING_STORM_DUMMY_LIGHTNING:
                            {
                                uint8 indexes[] = {0,1,2,3,4,5,6,7,8,9,10,11};
                                std::random_shuffle(indexes, indexes + 12);
                                uint8 count = urand(1, 5);

                                for (uint8 i = 0; i < count; ++i)
                                    if (Creature* lightning = ObjectAccessor::GetCreature(*me, dummyLightningGUID[i]))
                                        lightning->CastSpell(lightning, 105466, false);

                                events.ScheduleEvent(EVENT_LIGHTNING_STORM_DUMMY_LIGHTNING, urand(1000, 2000));
                            }
                            break;
                        case EVENT_LIGHTNING_STORM_PILLARS:
                            me->CastSpell((Unit*)NULL, 109557, true);
                            events.ScheduleEvent(EVENT_LIGHTNING_STORM_PILLARS, 5000);
                            break;
                        case EVENT_LIGHTNING_STORM_DONE:
                            crystalsCount = 0;
                            LightningStormDone();
                            DragonSoul::RemoveAllAurasFromCreature(me, 64238);
                            me->CastSpell(me, 109671, false);
                            me->CastSpell(me, 108934, false);
                            events.Reset();
                            events.ScheduleEvent(EVENT_ICE_LANCE, 12000);
                            events.ScheduleEvent(EVENT_FOCUSED_ASSAULT, 15500);
                            events.ScheduleEvent(EVENT_ICE_TOMB, 20000);
                            events.ScheduleEvent(EVENT_SHATTERED_ICE, 10500);
                            events.ScheduleEvent(EVENT_FROZEN_TEMPEST_BEGIN, 62000);
                            break;
                        case EVENT_ICE_LANCE:
                            Talk(YELL_ICE_LANCE);
                            me->CastSpell((Unit*)NULL, 105298, true);
                            events.ScheduleEvent(EVENT_ICE_LANCE, 30000);
                            break;
                        case EVENT_ICE_TOMB:
                            Talk(YELL_ICE_TOMB);
                            me->CastSpell((Unit*)NULL, 104448, true);
                            break;
                        case EVENT_FOCUSED_ASSAULT:
                            me->CastSpell(me->GetVictim(), 107851, IsHeroic());
                            events.ScheduleEvent(EVENT_FOCUSED_ASSAULT, 15500);
                            break;
                        case EVENT_SHATTERED_ICE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.f, true))
                                    me->CastSpell(target, 105289, false);

                                events.ScheduleEvent(EVENT_SHATTERED_ICE, 10500);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hagara_icicle : public CreatureScript
{
    public:
        npc_hagara_icicle() : CreatureScript("npc_hagara_icicle") { }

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
                EVENT_CAST_ICICLE       = 1,
            };

            EventMap events;

            void IsSummonedBy(Unit* /*summoner*/)
            {
                events.ScheduleEvent(EVENT_CAST_ICICLE, 4000);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_CAST_ICICLE)
                {
                    me->CastSpell(me, 69426, false);
                    me->CastSpell(me, 69428, false);
                }
            }
        };
};

namespace ml
{
    class Graph final
    {
        // Edges should be sorted by distance, that's why int32 first
        typedef std::pair<std::int32_t, Unit *> Edge;

        // std::set will keep edges in the correct order automatically
        typedef std::unordered_map<Unit *, std::set<Edge>> Nodes;

        // chains are started by conductors
        typedef std::vector<Unit *> Conductors;

        typedef std::vector<Unit *> Chain;

        typedef std::vector<Chain> ChainVector;

    public:
        // We have to keep guids here, as units may disappear.
        typedef std::set<std::pair<ObjectGuid, ObjectGuid>> LinkSet;

        struct GraphAnswer
        {
            uint8 chainsCount;
            uint8 unchargedConductorsCount;
            uint8 inactivePlayersCount;

            GraphAnswer()
                : chainsCount(0)
                , unchargedConductorsCount(0)
                , inactivePlayersCount(0)
            { }
        };

    private:
        template <typename Iterator>
        Graph(Iterator first, Iterator last)
        {
            for (auto i = first; i != last; ++i)
            {
                if ((*i)->GetTypeId() == TYPEID_PLAYER)
                    ++m_answer.inactivePlayersCount;

                for (auto j = std::next(i, 1); j != last; ++j)
                {
                    // Edges can be at most 10 yards long.
                    //auto const dst = squared_distance(*i, *j);
                    auto const dst = (*i)->GetExactDist2dSq(*j);

                    if (dst > 100)
                        continue;

                    // We need edges from i to j and from j to i.
                    m_nodes[*i].insert(std::make_pair(dst, *j));
                    m_nodes[*j].insert(std::make_pair(dst, *i));
                }

                // NOTE: main conductor must be the first in this container.
                if ((*i)->GetEntry() == 56165 && (*i)->HasAura(109180)/* && m_nodes.find(*i) != m_nodes.end()*/)
                    m_conductors.push_back(*i);
            }
        }

        Edge nearest_edge(Unit *from)
        {
            auto const i = m_nodes.find(from);

            if (i != m_nodes.end())
            {
                for (auto j = i->second.begin(); j != i->second.end();)
                {
                    if (m_marked.find(j->second) == m_marked.end())
                        return *j;

                    j = i->second.erase(j);
                }
            }
            return Edge();
        }

        void remove_edges(Unit *from, Edge edge)
        {
            m_marked.insert(from);
            m_marked.insert(edge.second);

            auto fromItr = m_nodes.find(from);
            auto toItr = m_nodes.find(edge.second);

            assert(fromItr != m_nodes.end() && toItr != m_nodes.end());

            fromItr->second.erase(edge);
            toItr->second.erase(std::make_pair(edge.first, from));
        }

        Chain chain_from(Unit *first, LinkSet & m_previous_links, LinkSet & m_next_links)
        {
            Chain chain;
            chain.push_back(first);

            auto edge = nearest_edge(first);

            while (auto next = edge.second)
            {
                chain.push_back(next);

                // Cut off no longer valid paths.
                remove_edges(first, edge);

                if (next->GetEntry() == 56165)
                {
                    // Active conductor now a part of existing chain, we should remove this conductor from conductors storage
                    // because we shouldn't build new chains from such conductors, only subchains
                    if (next->HasAura(109180))
                    {
                        auto conductor = std::find(m_conductors.begin(), m_conductors.end(), next);

                        if (conductor != m_conductors.end())
                            m_conductors.erase(conductor);
                    }
                    else // Avtivating the conductor
                    {
                        next->RemoveAura(105343);
                        next->RemoveAura(105482);
                        next->CastSpell(next, 109180, true);
                        next->CastSpell(next, 105487, true);

                        if (m_answer.unchargedConductorsCount)
                            --m_answer.unchargedConductorsCount;
                    }
                }
                else if (next->GetTypeId() == TYPEID_PLAYER && m_answer.inactivePlayersCount)
                    --m_answer.inactivePlayersCount;

                auto const guid_pair = std::make_pair(first->GetGUID(), next->GetGUID());

                // Always store a new link, container will be "swapped" later.
                m_next_links.insert(guid_pair);
                auto prev_link_itr = m_previous_links.find(guid_pair);

                if (prev_link_itr != m_previous_links.end())
                {
                    // This link exists already, we simply forget about it.
                    m_previous_links.erase(prev_link_itr);
                }
                else
                {
                    // That's a completely new link that was not present before. We
                    // must cast a visual effect in this case.
                    first->CastSpell(next, 105367, false);

					if (next->GetTypeId() == TYPEID_PLAYER)
						first->CastSpell(next, damageSpellId, false);
                }

                first = next;
                edge = nearest_edge(next);
            }

            return chain;
        }

    public:
        template <typename Iterator>
        static GraphAnswer build_chains(Iterator first, Iterator last, LinkSet & m_previous_links, uint8 maxConductorsCount, uint32 damageSpellId)
        {
            LinkSet m_next_links;

            Graph graph(first, last);
            graph.damageSpellId = damageSpellId;
            graph.m_answer.unchargedConductorsCount = maxConductorsCount > graph.m_conductors.size() ? maxConductorsCount - graph.m_conductors.size() : 0;
            graph.m_answer.chainsCount = 0;

            // Build chains from conductors first.
            size_t i = 0;

            while (i < graph.m_conductors.size())
            {
                auto conductor = graph.m_conductors[i];
                // We must build all possible chains from given conductor.
                auto chain = graph.chain_from(conductor, m_previous_links, m_next_links);

                // We found a chain from conductor, try to find more chains from this conductor
                if (chain.size() > 1)
                {
                    while (chain.size() > 1)
                    {
                        ++graph.m_answer.chainsCount;
                        chain = graph.chain_from(conductor, m_previous_links, m_next_links);
                    }
                }

                ++i;
            }

            // Now we should find all subchains going from marked vertices.
            std::size_t oldSize;

            do
            {
                oldSize = graph.m_answer.chainsCount;

                for (auto const &kvPair : graph.m_nodes)
                {
                    // Vertex does not have any outbound paths anymore.
                    if (kvPair.second.empty())
                        continue;

                    // Vertex is not a part of any chain yet.
                    if (graph.m_marked.find(kvPair.first) == graph.m_marked.end())
                        continue;

                    // The same idea, build all possible subchains from the vertex.
                    auto chain = graph.chain_from(kvPair.first, m_previous_links, m_next_links);

                    while (chain.size() > 1)
                    {
                        ++graph.m_answer.chainsCount;
                        chain = graph.chain_from(kvPair.first, m_previous_links, m_next_links);
                    }
                }
            }
            while (oldSize != graph.m_answer.chainsCount);

            // After the loop above, current_links_ contains all links that existed
            // before but are no longer active now. Remove inactive auras.
            for (auto const &guid_pair : m_previous_links)
            {
                if (auto next = ObjectAccessor::GetUnit(*(*first), guid_pair.second))
                {
                    next->RemoveAura(105367, guid_pair.first);
                    next->RemoveAura(damageSpellId, guid_pair.first);
                }
            }

            // And remember active ones.
            m_previous_links = std::move(m_next_links);
            return graph.m_answer;
        }

    private:
        Nodes m_nodes;

        std::unordered_set<Unit *> m_marked;

        Conductors m_conductors;

        GraphAnswer m_answer;

        uint32 damageSpellId;
    };
} // namespace ml

class npc_hagara_crystal_conductor : public CreatureScript
{
    public:
        npc_hagara_crystal_conductor() : CreatureScript("npc_hagara_crystal_conductor") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , charged(false)
                , chargedConductorsCount(0)
            { }

            class LightningConduitCheck
            {
                public:
                    LightningConduitCheck(Unit const* searcher, float range)
                        : _searcher(searcher)
                    { }

                    bool operator()(Unit* unit)
                    {
                        if (_searcher != unit && unit->IsAlive())
                        {
                            if (Creature* creature = unit->ToCreature())
                            {
                                if (creature->IsPet() || creature->GetEntry() == 56165)
                                    return true;
                            }
                            else
                                return true;
                        }

                        return false;
                    }

                private:
                    Unit const* _searcher;
            };

            enum
            {
                EVENT_UPDATE_SPLINE_CHAIN       = 1,
                EVENT_CLEAR_INITIAL_OVERLOAD    = 2,
            };

            typedef std::list<Unit*> ConduitTargets;
            // We have to keep guids here, as units may disappear.
            typedef std::set<std::pair<uint64, uint64>> LinkSet;

            // It's a member variable.
            ml::Graph::LinkSet m_previous_links;

            EventMap events;
            uint8 chargedConductorsCount;
            bool charged;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void IsSummonedBy(Unit* summoner)
            {
                me->CastSpell(me, 105343, true);
                me->CastSpell(me, 105482, true, NULL, NULL, summoner->GetGUID());
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_OVERLOAD)
                {
                    charged = true;
                    me->RemoveAura(105343);
                    me->RemoveAura(105482);
                    me->CastSpell(me, 109180, true);
                    me->CastSpell(me, 105487, true);
                    events.ScheduleEvent(EVENT_UPDATE_SPLINE_CHAIN, 1000);
                    events.ScheduleEvent(EVENT_CLEAR_INITIAL_OVERLOAD, 3000);

                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACTION_CRYSTAL_CONDUCTOR_CHARGED);
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_UPDATE_SPLINE_CHAIN:
                            {
                                ConduitTargets targets;
                                LightningConduitCheck checker(me, 100.0f);
                                Trinity::UnitListSearcher<LightningConduitCheck> searcher(me, targets, checker);
                                Trinity::VisitAllNearbyObjects(me, 100.0f, searcher);
                                targets.push_front(me);
                                uint32 damageSpellId = sSpellMgr->GetSpellIdForDifficulty(105369, me);
                                uint8 totalConductorsCount = (!Is25ManRaid() && IsHeroic()) ? 8 : 4;
                                auto answer =  ml::Graph::build_chains(std::begin(targets), std::end(targets), m_previous_links, totalConductorsCount, damageSpellId);

                                if (answer.unchargedConductorsCount > 0)
                                {
                                    uint8 chargedConductorsCount = totalConductorsCount - answer.unchargedConductorsCount;

                                    if (chargedConductorsCount != chargedConductorsCount)
                                    {
                                        chargedConductorsCount = chargedConductorsCount;

                                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                            if (summoner->IsAIEnabled())
                                                summoner->GetAI()->DoAction(ACTION_CRYSTAL_CONDUCTOR_CHARGED);
                                    }

                                    events.ScheduleEvent(EVENT_UPDATE_SPLINE_CHAIN, 1000);
                                }
                                else
                                {
                                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                        if (summoner->IsAIEnabled())
                                            summoner->GetAI()->DoAction(ACTION_CRYSTAL_CONDUCTORS_CHARGED);

                                    if (!answer.inactivePlayersCount && answer.chainsCount == 1)
                                        me->CastSpell((Unit*)NULL, 110520, false);
                                }
                            }
                            break;
                        case EVENT_CLEAR_INITIAL_OVERLOAD:
                            me->RemoveAura(105367);
                            break;
                    }
                }
            }
        };
};

class npc_hagara_bound_lightning_elemental : public CreatureScript
{
    public:
        npc_hagara_bound_lightning_elemental() : CreatureScript("npc_hagara_bound_lightning_elemental") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            bool died;

            void InitializeAI()
            {
                float x, y, z;
                RoomCenter.GetPosition(x, y, z);
                me->SendPlaySpellVisual((Unit*)NULL, x, y, z, 0, 10604);
                Reset();
            }

            void Reset()
            {
                died = false;
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealth() < damage)
                {
                    damage = 0;

                    if (!died)
                    {
                        died = true;
                        me->CastSpell(me, 70628, false);
                        me->CastSpell((Unit*)NULL, 105481, false);
                        me->DespawnOrUnsummon(30000);
                    }
                }
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hagara_ice_lance : public CreatureScript
{
    public:
        npc_hagara_ice_lance() : CreatureScript("npc_hagara_ice_lance") { }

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
                EVENT_UPDATE_ANGLE      = 1,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset()
            {
                events.Reset();
                me->CastSpell(me, 105269, false);
            }

            void IsSummonedBy(Unit* summoner)
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* hagara = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_HAGARA_THE_STORMBINDER)))
                        if (hagara->IsAIEnabled())
                            hagara->AI()->JustSummoned(me);

                me->CastSpell(summoner, 105285, false);
                events.ScheduleEvent(EVENT_UPDATE_ANGLE, 250);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_UPDATE_ANGLE)
                {
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        me->SetOrientation(me->GetAngle(summoner));

                    events.ScheduleEvent(EVENT_UPDATE_ANGLE, 250);
                }
            }
        };
};

class npc_hagara_ice_tomb : public CreatureScript
{
    public:
        npc_hagara_ice_tomb() : CreatureScript("npc_hagara_ice_tomb") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_hagara_ice_tombAI (creature);
        }

        struct npc_hagara_ice_tombAI : public ScriptedAI
        {
            npc_hagara_ice_tombAI(Creature* creature)
                : ScriptedAI(creature)
                , iceTombGoGUID()
            { }

            ObjectGuid iceTombGoGUID;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
                SetImmuneToPullPushEffects(true);
                me->SetReactState(REACT_PASSIVE);
            }

            void IsSummonedBy(Unit* summoner)
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* hagara = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_HAGARA_THE_STORMBINDER)))
                        if (hagara->IsAIEnabled())
                            hagara->AI()->JustSummoned(me);

                float x, y, z, o;
                me->GetPosition(x, y, z, o);

                if (GameObject* go = me->SummonGameObject(201722, x, y, z, o, 0, 0, 0, 0, 0))
                    iceTombGoGUID = go->GetGUID();
            }

            void JustDied(Unit* /*killer*/)
            {
                if (me->IsSummon())
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        summoner->RemoveAura(104451);

                if (GameObject* go = ObjectAccessor::GetGameObject(*me, iceTombGoGUID))
                    go->Delete();
            }
        };
};

struct HagaraTrashAI : public ScriptedAI
{
    HagaraTrashAI(Creature* creature) : ScriptedAI(creature) { }

    uint8 combatState;

    void _InitializeAI()
    {
        ASSERT(me->IsSummon());
    }

    void _Reset()
    {
        combatState = DATA_PREPARED;
    }

    void _EnterEvadeMode()
    {
        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
            if (summoner->IsAIEnabled())
                summoner->GetAI()->SetData(TYPE_HAGARA_MINION_STATE, DATA_PREPARED);
    }

    void _EnterCombat()
    {
        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
            if (summoner->IsAIEnabled())
                summoner->GetAI()->SetData(TYPE_HAGARA_MINION_STATE, DATA_COMBAT);
    }
};

class npc_hagara_trash_twilight_frost_evoker : public CreatureScript
{
    public:
        npc_hagara_trash_twilight_frost_evoker() : CreatureScript("npc_hagara_trash_twilight_frost_evoker") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public HagaraTrashAI
        {
            creature_script_impl(Creature* creature) : HagaraTrashAI(creature) { }

            enum
            {
                EVENT_SHACKLES_OF_ICE   = 1,
                EVENT_FROSTBOLT         = 2,
            };

            EventMap events;

            void InitializeAI()
            {
                _InitializeAI();
                Reset();
            }

            void Reset()
            {
                _Reset();
                events.Reset();
            }

            void EnterEvadeMode()
            {
                _EnterEvadeMode();
                ScriptedAI::EnterEvadeMode();
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_SHACKLES_OF_ICE, urand(5000, 10000));
                events.ScheduleEvent(EVENT_FROSTBOLT, urand(1500, 3000));
            }

            void SpellHitTarget(Unit* target, const SpellInfo* spell)
            {
                if (spell->Id == 109423)
                    me->CastSpell(target, 109360, false);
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

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHACKLES_OF_ICE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true, -109423))
                                    me->CastSpell(target, 109423, true);

                                events.ScheduleEvent(EVENT_SHACKLES_OF_ICE, urand(15000, 30000));
                            }
                            break;
                        case EVENT_FROSTBOLT:
                            me->CastSpell(me->GetVictim(), 109334, false);
                            events.ScheduleEvent(EVENT_FROSTBOLT, 4000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hagara_trash_stormborn_myrmidon : public CreatureScript
{
    public:
        npc_hagara_trash_stormborn_myrmidon() : CreatureScript("npc_hagara_trash_stormborn_myrmidon") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public HagaraTrashAI
        {
            creature_script_impl(Creature* creature) : HagaraTrashAI(creature) { }

            enum
            {
                EVENT_SPARK             = 1,
                EVENT_CHAIN_LIGHTNING   = 2,
            };

            EventMap events;

            void InitializeAI()
            {
                _InitializeAI();
                Reset();
            }

            void Reset()
            {
                _Reset();
                events.Reset();
            }

            void EnterEvadeMode()
            {
                _EnterEvadeMode();
                ScriptedAI::EnterEvadeMode();
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_SPARK, urand(4000, 8000));
                events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(7500, 15000));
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

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SPARK:
                            me->CastSpell(me->GetVictim(), 109368, false);
                            events.ScheduleEvent(EVENT_SPARK, urand(4000, 8000));
                            break;
                        case EVENT_CHAIN_LIGHTNING:
                            me->CastSpell(me->GetVictim(), 109348, false);
                            events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(7500, 15000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hagara_trash_stormbinder_adept : public CreatureScript
{
    public:
        npc_hagara_trash_stormbinder_adept() : CreatureScript("npc_hagara_trash_stormbinder_adept") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public HagaraTrashAI
        {
            creature_script_impl(Creature* creature) : HagaraTrashAI(creature) { }

            enum
            {
                EVENT_SUMMON_TORNADO    = 1,
            };

            EventMap events;

            void InitializeAI()
            {
                _InitializeAI();
                Reset();
            }

            void Reset()
            {
                _Reset();
                events.Reset();
            }

            void JustSummoned(Creature* summoned)
            {
                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void EnterEvadeMode()
            {
                _EnterEvadeMode();
                ScriptedAI::EnterEvadeMode();
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_SUMMON_TORNADO, urand(3000, 7000));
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

                if (events.ExecuteEvent() == EVENT_SUMMON_TORNADO)
                {
                    me->CastSpell((Unit*)NULL, 109443, false);
                    events.ScheduleEvent(EVENT_SUMMON_TORNADO, urand(30000, 40000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hagara_trash_tornado : public CreatureScript
{
    public:
        npc_hagara_trash_tornado() : CreatureScript("npc_hagara_trash_tornado") { }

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
                EVENT_SELECT_PLAYER = 1,
                EVENT_CHASE_PLAYER  = 2,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
                me->SetReactState(REACT_PASSIVE);
            }

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_SELECT_PLAYER, 1000);
                events.ScheduleEvent(EVENT_CHASE_PLAYER, 1200);
            }

            void SpellHitTarget(Unit* target, const SpellInfo* spell)
            {
                if (spell->Id == 83878)
                {
                    me->CastSpell(target, 109442, false);
                    AttackStart(target);
                }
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
                        case EVENT_SELECT_PLAYER:
                            me->CastSpell((Unit*)NULL, 83878, false);
                            events.ScheduleEvent(EVENT_SELECT_PLAYER, 6000);
                            break;
                        case EVENT_CHASE_PLAYER:
                            {
                                if (Unit* target = me->GetVictim())
                                {
                                    float x, y, z;
                                    target->GetPosition(x, y, z);
                                    me->GetMotionMaster()->MovePoint(0, x, y, z);
                                }

                                events.ScheduleEvent(EVENT_CHASE_PLAYER, 500);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_hagara_trash_corrupted_fragment : public CreatureScript
{
    public:
        npc_hagara_trash_corrupted_fragment() : CreatureScript("npc_hagara_trash_corrupted_fragment") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public HagaraTrashAI
        {
            creature_script_impl(Creature* creature) : HagaraTrashAI(creature) { }

            void InitializeAI()
            {
                Reset();
            }

            void Reset()
            {
                _Reset();
            }

            void EnterEvadeMode()
            {
                _EnterEvadeMode();
                ScriptedAI::EnterEvadeMode();
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hagara_trash_lieutenant_shara : public CreatureScript
{
    public:
        npc_hagara_trash_lieutenant_shara() : CreatureScript("npc_hagara_trash_lieutenant_shara") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public HagaraTrashAI
        {
            creature_script_impl(Creature* creature) : HagaraTrashAI(creature) { }

            enum
            {
                EVENT_SHATTER           = 1,
                EVENT_FROZEN_GRASP      = 2,
                EVENT_FROST_CORRUPTION  = 3,
            };

            EventMap events;

            void InitializeAI()
            {
                _InitializeAI();
                Reset();
            }

            void Reset()
            {
                _Reset();
                events.Reset();
            }

            void EnterEvadeMode()
            {
                _EnterEvadeMode();
                ScriptedAI::EnterEvadeMode();
            }

            void JustSummoned(Creature* summoned)
            {
                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_SHATTER, urand(3000, 7000));
                events.ScheduleEvent(EVENT_FROZEN_GRASP, urand(3000, 7000));
                events.ScheduleEvent(EVENT_FROST_CORRUPTION, urand(7000, 14000));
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

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHATTER:
                            me->CastSpell(me->GetVictim(), 109393, false);
                            events.ScheduleEvent(EVENT_SHATTER, urand(6000, 12000));
                            break;
                        case EVENT_FROZEN_GRASP:
                            me->CastSpell(13587.290f, 13611.830f, 122.503f, 109305, false);
                            events.ScheduleEvent(EVENT_FROZEN_GRASP, urand(30000, 40000));
                            break;
                        case EVENT_FROST_CORRUPTION:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true, -109333))
                                    me->CastSpell(target, 109333, true);

                                events.ScheduleEvent(EVENT_FROST_CORRUPTION, urand(10000, 15000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class go_hagara_the_focusing_iris : public GameObjectScript
{
    public:
        go_hagara_the_focusing_iris() : GameObjectScript("go_hagara_the_focusing_iris") { }

    private:
        bool OnGossipHello(Player* /*player*/, GameObject* go)
        {
            if (InstanceScript* instance = go->GetInstanceScript())
                if (Creature* hagara = ObjectAccessor::GetCreature(*go, instance->GetGuidData(TYPE_HAGARA_THE_STORMBINDER)))
                    if (hagara->IsAIEnabled())
                        hagara->GetAI()->DoAction(ACTION_START_HAGARA_EVENT);

            return false;
        }
};

class spell_hagara_frostflake : public SpellScriptLoader
{
    public:
        spell_hagara_frostflake() : SpellScriptLoader("spell_hagara_frostflake") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandleEffectPeriodic(AuraEffect const* aurEff)
            {
                if (Aura* aura = GetAura())
                {
                    uint8 amount = aura->GetStackAmount();

                    if (amount < 10)
                        aura->SetStackAmount(++amount);
                }
            }

            void OnRemove(AuraEffect const*, AuraEffectHandleModes)
            {
                Unit* caster = GetCaster();
                Unit* target = GetTarget();

                if (caster && target && caster->IsAIEnabled()
                    && caster->GetAI()->GetData(TYPE_HAGARA_FROST_TEMPEST_STATE)
                    && !target->HasAura(110317))
                    caster->CastSpell(target, 109337, true);
            }

            void HandleDispel(DispelInfo* dispelInfo)
            {
                Remove(AURA_REMOVE_BY_DEFAULT);
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleEffectPeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
                OnDispel += AuraDispelFn(aura_script_impl::HandleDispel);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_hagara_lightning_storm_cosmetic : public SpellScriptLoader
{
    public:
        spell_hagara_lightning_storm_cosmetic() : SpellScriptLoader("spell_hagara_lightning_storm_cosmetic") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                Position offset = {0.0f, 0.0f, 50.0f, 0.0f};
                const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
                GetHitDest()->RelocateOffset(offset);
            }

            void Register()
            {
                OnEffectLaunch += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_hagara_overload : public SpellScriptLoader
{
    public:
        spell_hagara_overload() : SpellScriptLoader("spell_hagara_overload") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void CastSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target && target->IsAIEnabled())
                {
                    caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, true);
                    target->GetAI()->DoAction(ACTION_OVERLOAD);
                }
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

class spell_hagara_dummy_selector : public SpellScriptLoader
{
    public:
        spell_hagara_dummy_selector() : SpellScriptLoader("spell_hagara_dummy_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void CastSpell(SpellEffIndex effIndex)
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
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CastSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

const Position IceLanceSP[3]=
{
    {13622.00f, 13650.87f, 124.4804f, 0.f},
    {13626.94f, 13580.42f, 124.4804f, 0.f},
    {13536.61f, 13613.32f, 124.4804f, 0.f},
};

class spell_hagara_ice_lance_selector : public SpellScriptLoader
{
    public:
        spell_hagara_ice_lance_selector() : SpellScriptLoader("spell_hagara_ice_lance_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
        public:
            spell_script_impl()
                : lanceId(0)
            { }

        private:
            uint8 lanceId;

            PrepareSpellScript(spell_script_impl)

            void CastSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                if (lanceId >= 3)
                    lanceId = 0;

                target->CastSpell(IceLanceSP[lanceId], GetSpellInfo()->Effects[effIndex].BasePoints, true);
                ++lanceId;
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

class spell_hagara_ice_lance_missile : public SpellScriptLoader
{
    public:
        spell_hagara_ice_lance_missile() : SpellScriptLoader("spell_hagara_ice_lance_missile") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            class IceLanceFilter
            {
                public:
                    IceLanceFilter(Unit* caster)
                        : m_caster(caster)
                    { }

                    bool operator()(WorldObject* target)
                    {
                        if (!m_caster->HasInArc(M_PI, target))
                            return true;

                        if (Unit* unit = target->ToUnit())
                            if (unit->HasAura(76577))
                                return true;

                        float angle = m_caster->GetRelativeAngle(target);
                        return fabs(sin(angle)) * m_caster->GetExactDist2d(target->GetPositionX(), target->GetPositionY()) > 1.f;
                    }

                private:
                    Unit* m_caster;
            };

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    targets.remove_if(IceLanceFilter(caster));

                    if (targets.size() > 1)
                    {
                        targets.sort(Trinity::ObjectDistanceOrderPred(caster));
                        targets.resize(1);
                    }
                }

                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets.swap(sharedTargets);
            }

            void TriggerSpell(SpellEffIndex effIndex)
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
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_CONE_ENEMY_104);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_2, TARGET_UNIT_CONE_ENEMY_104);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_2, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_hagara_ice_tomb_selector : public SpellScriptLoader
{
    class IceTombFilter
    {
        public:
            IceTombFilter(Unit* boss) : _boss(boss) { }

            bool operator()(WorldObject* target)
            {
                return _boss->GetVictim() == target;
            }

        private:
            Unit* _boss;
    };

    public:
        spell_hagara_ice_tomb_selector() : SpellScriptLoader("spell_hagara_ice_tomb_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    uint8 targetsCount = caster->GetMap()->Is25ManRaid() ? 5 : 2;

                    if (targets.size() > targetsCount)
                        targets.remove_if(IceTombFilter(caster));

                    Trinity::Containers::RandomResizeList(targets, targetsCount);
                }
            }

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, 104451, true);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_hagara_ice_tomb : public SpellScriptLoader
{
    public:
        spell_hagara_ice_tomb() : SpellScriptLoader("spell_hagara_ice_tomb") { }

    private:
        class TombEvent : public BasicEvent
        {
            public:
                TombEvent(Unit* target)
                    : _target(target)
                { }

            private:
                bool Execute(uint64 /*time*/, uint32 /*diff*/)
                {
                    float x, y, z, o;
                    _target->GetPosition(x, y, z, o);
                    _target->SummonCreature(55695, x, y, z, o, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000);
                    return true;
                }

                Unit* _target;
        };

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void AfterApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    target->m_Events.AddEvent(new TombEvent(target), target->m_Events.CalculateTime(50));
            }

            void Register()
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::AfterApply, EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_hagara_focused_assault_periodic : public SpellScriptLoader
{
    public:
        spell_hagara_focused_assault_periodic() : SpellScriptLoader("spell_hagara_focused_assault_periodic") { }

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void HandleTick(AuraEffect const* /*aurEff*/)
            {
                // TODO: this is hack, need to remove after trigger to victim will be implemented
                PreventDefaultAction();

                if (Unit* caster = GetCaster())
                    caster->CastSpell(caster->GetVictim(), GetSpellInfo()->Effects[EFFECT_1].TriggerSpell, true);
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleTick, EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_hagara_lightning_storm : public SpellScriptLoader
{
    public:
        spell_hagara_lightning_storm() : SpellScriptLoader("spell_hagara_lightning_storm") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            WorldObjectList closeTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    uint8 targetsCount = caster->GetMap()->Is25ManRaid() ? urand(7, 8) : urand(3, 4);
                    Trinity::Containers::RandomResizeList(targets, targetsCount);
                    closeTargets = targets;
                }
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets = closeTargets;
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_DEST_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_2, TARGET_UNIT_DEST_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_hagara_trash_frost_corruption : public SpellScriptLoader
{
    public:
        spell_hagara_trash_frost_corruption() : SpellScriptLoader("spell_hagara_trash_frost_corruption") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void UpdatePeriodic(AuraEffect* aurEff)
            {
                int32 amount = aurEff->GetAmount();
                amount += int(amount * 0.15f);
                aurEff->SetAmount(amount);
            }

            void Register()
            {
                OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(aura_script_impl::UpdatePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_hagara_hagara_visual_axes : public SpellScriptLoader
{
    public:
        spell_hagara_hagara_visual_axes(const char* scriptName, uint32 modeilId)
            : SpellScriptLoader(scriptName)
            , m_modeilId(modeilId)
        { }

    private:
        uint32 m_modeilId;

        class aura_script_impl : public AuraScript
        {
        public:
            PrepareAuraScript(aura_script_impl)

            aura_script_impl(uint32 modeilId) : m_modeilId(modeilId) { }

        private:
            uint32 m_modeilId;

            void OnApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                {
                    target->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, m_modeilId);
                    target->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 1, m_modeilId);
                }
            }

            void OnRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                {
                    target->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 0);
                    target->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 1, 0);
                }
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl(m_modeilId);
        }
};

class spell_hagara_ice_shards : public SpellScriptLoader
{
    public:
        spell_hagara_ice_shards() : SpellScriptLoader("spell_hagara_ice_shards") { }

    private:
        class spell_hagara_ice_shards_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_hagara_ice_shards_SpellScript);

            void CalculateDamage(SpellEffIndex /*effIndex*/)
            {
                // Should deal 100k damage only in Dragon Soul
                if (Unit* caster = GetCaster())
                    if (caster->GetMap()->GetId() == 967)
                        SetHitDamage(100000);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_hagara_ice_shards_SpellScript::CalculateDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_hagara_ice_shards_SpellScript();
        }
};

void AddSC_boss_hagara_the_stormbinder()
{
    new boss_hagara_the_stormbinder();
    new npc_hagara_icicle();
    new npc_hagara_crystal_conductor();
    new npc_hagara_bound_lightning_elemental();
    new npc_hagara_ice_lance();
    new npc_hagara_ice_tomb();
    new npc_hagara_trash_twilight_frost_evoker();
    new npc_hagara_trash_stormborn_myrmidon();
    new npc_hagara_trash_stormbinder_adept();
    new npc_hagara_trash_tornado();
    new npc_hagara_trash_corrupted_fragment();
    new npc_hagara_trash_lieutenant_shara();

    new go_hagara_the_focusing_iris();

    new spell_hagara_frostflake();
    new spell_hagara_lightning_storm_cosmetic();
    new spell_hagara_overload();
    new spell_hagara_dummy_selector();
    new spell_hagara_ice_lance_selector();
    new spell_hagara_ice_lance_missile();
    new spell_hagara_ice_tomb_selector();
    new spell_hagara_ice_tomb();
    new spell_hagara_focused_assault_periodic();
    new spell_hagara_lightning_storm();
    new spell_hagara_trash_frost_corruption();
    new spell_hagara_hagara_visual_axes("spell_hagara_hagara_lightning_axes", 75236);
    new spell_hagara_hagara_visual_axes("spell_hagara_hagara_frost_axes", 75237);
    new spell_hagara_ice_shards();
}

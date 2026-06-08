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
#include "ulduar.h"
#include "ObjectVisitors.hpp"

enum
{
    TYPE_ATTACKER                       = 1,
    TYPE_LEAP_TARGET                    = 2,
    TYPE_THUNDER_ORB                    = 3,
    TYPE_BLIZZARD_TARGET                = 4,
    TYPE_DONT_STAND_IN_THE_LIGHTNING    = 5,
    TYPE_LOSE_YOUR_ILLUSION             = 6,

    DATA_INVALID_TARGET                 = 0,
    DATA_VALID_TARGET                   = 1,

    DATA_THUNDER_ORB_INACTIVE           = 0,
    DATA_THUNDER_ORB_ACTIVE             = 1,

    ACTION_LEVER_USED                   = -1,
    ACTION_RUNIC_COLOSSUS_DIED          = -2,
    ACTION_RUNIC_SMASH_RIGHT            = -3,
    ACTION_RUNIC_SMASH_LEFT             = -4,
    ACTION_RUNE_GIANT_DIED              = -5,
    ACTION_STORMHAMMER_RETURNED         = -6,
    ACTION_ORB_CHARGED                  = -7,
    ACTION_ORB_CHARGED_ARENA            = -8,
    ACTION_HARDMODE_FAILED              = -9,
    ACTION_ARENA_PHASE_STARTED          = -10,
    ACTION_ENCOUNTER_DONE               = -11,
};

const Position SifSP = { 2148.301f, -297.8453f, 438.3308f, 2.687807f };

const Position JormungarBehemothSP = { 2149.679932f, -263.47699f, 419.678986f, 3.12102f };

const Position CapturedMercenarySoldierSP[3] =
{
    { 2127.23999f, -251.309006f, 419.792999f, 5.89921f },
    { 2120.10009f, -258.989990f, 419.764008f, 6.24828f },
    { 2123.32006f, -254.770996f, 419.789001f, 6.17846f },
};

const Position CapturedMercenaryCaptainSP = { 2131.310059f, -259.182007f, 419.973999f, 5.91667f };

const Position DarkRuneAcolyteSP = { 2129.090088f, -277.141998f, 419.756012f, 1.22173f };

const Position DarkRuneAcolyteHallSP[5] =
{
    { 2198.290039f, -436.920013f, 419.984985f, 0.261799f },
    { 2227.580078f, -308.303009f, 412.134003f, 1.593720f },
    { 2227.469971f, -345.375000f, 412.134003f, 1.566220f },
    { 2230.490000f, -436.450000f, 412.178000f, 1.794190f },
    { 2167.200000f, -443.454000f, 438.246000f, 0.266342f },
};

const Position IronRingGuardSP[4] =
{
    { 2217.689941f, -337.394012f, 412.177002f, 1.23918f },
    { 2218.379883f, -297.505005f, 412.175995f, 1.02974f },
    { 2235.260010f, -338.345001f, 412.134003f, 1.58979f },
    { 2235.070068f, -297.984985f, 412.134003f, 1.61336f },
};

const Position IronHonorGuardSP[3] =
{
    { 2198.050049f, -428.769012f, 419.984985f, 6.05629f },
    { 2220.310059f, -436.220001f, 412.260010f, 1.06465f },
    { 2166.480000f, -437.025000f, 438.246000f, 0.093554f },
};

const Position RunicColossusSP = { 2227.5f, -396.178986f, 412.175995f, 1.79769f };

const Position AncientRuneGiantSP = { 2134.570068f, -440.317993f, 438.330994f, 0.226893f };

const GOPosition LeverSP = { 2173.27002f, -252.867004f, 420.145996f, 0.104719f, 0.f, 0.f, 0.f, 1.f };

const GOPosition ArenaDoorSP = { 2180.76001f, -263.020996f, 414.681f, 0.f, 0.f, 0.f, 0.f, 1.f };

const GOPosition HallDoorSP = { 2227.689941f, -413.299011f, 411.988007f, 0.f, 0.f, 0.f, 0.f, 1.f };

const GOPosition HallFinalDoorSP = { 2135.080078f, -417.904999f, 439.997986f, 0.f, 0.f, 0.f, 0.f, 1.f };

const GOPosition ThorimChestSP = { 2134.948f, -286.436f, 419.5051f, 1.588249f, 0.f, 0.f, 0.7132502f, 0.7009096f };

const Position TrapSP[2] =
{
    { 2134.899902f, -390.776001f, 437.311005f, 0.f },
    { 2134.929932f, -339.696014f, 437.311005f, 0.f },
};

const Position ArenaCreatureSP[10]=
{
    { 2185.995f, -236.6302f, 439.0768f, 3.6128320f },
    { 2189.342f, -279.2292f, 438.9845f, 2.8623400f },
    { 2077.901f, -275.0000f, 439.0448f, 0.2268928f },
    { 2077.972f, -252.0642f, 439.0095f, 6.0911990f },
    { 2088.370f, -296.0816f, 438.9565f, 0.6457718f },
    { 2192.007f, -257.3264f, 439.0546f, 3.2288590f },
    { 2165.578f, -214.5920f, 439.2629f, 4.1364300f },
    { 2102.779f, -214.4276f, 439.0367f, 5.2883480f },
    { 2182.123f, -296.2448f, 439.0240f, 2.3911010f },
    { 2086.076f, -231.1059f, 439.0555f, 5.7072270f },
};

const Position JumpBunnySP[6]=
{
    { 2117.639893f, -280.122009f, 419.566010f, 3.64774f },
    { 2110.790039f, -262.786011f, 419.570007f, 0.75049f },
    { 2119.800049f, -242.009003f, 419.539001f, 3.14159f },
    { 2148.719971f, -280.108002f, 419.614014f, 3.80482f },
    { 2159.620117f, -262.984009f, 419.552002f, 1.09956f },
    { 2149.379883f, -243.578003f, 419.567993f, 5.48033f },
};

const Position ThunderOrbSP[14] =
{
    // High orb
    { 2104.989990f, -233.483994f, 433.572998f, 5.497790f },
    { 2092.639893f, -262.593994f, 433.575989f, 6.265730f },
    { 2104.760010f, -292.718994f, 433.181000f, 0.785390f },
    { 2164.969971f, -293.375000f, 433.526001f, 2.356190f },
    { 2164.580078f, -233.332993f, 433.891998f, 3.909540f },
    { 2145.800049f, -222.195999f, 433.292999f, 4.450590f },
    { 2123.909912f, -222.442993f, 433.375000f, 4.974190f },
    // Low orb
    { 2106.300049f, -233.556000f, 420.217987f, 0.785398f },
    { 2094.530029f, -262.934998f, 420.229004f, 6.265730f },
    { 2106.360107f, -291.454987f, 420.229004f, 0.785398f },
    { 2163.979980f, -235.029999f, 420.451996f, 0.785398f },
    { 2146.090088f, -223.438004f, 420.229004f, 0.785398f },
    { 2124.669922f, -223.332001f, 420.229004f, 0.785398f },
};

const Position ArenaCenter = { 2134.75f, -262.937f, 419.845f, 0.f };

const Position ControllerSP = { 2134.77002f, -262.307007f, 428.694f, 1.3439f };

const Position BlizzardBunnySP = { 2152.750000f, -262.937012f, 419.61416f };

const Position LightningBunny[5] =
{
    { 2164.060059f, -299.803986f, 438.330994f, 0.f },
    { 2154.840088f, -291.860992f, 438.330994f, 0.f },
    { 2142.439941f, -286.225006f, 438.330994f, 0.f },
    { 2115.439941f, -291.286011f, 438.330994f, 0.f },
    { 2106.000000f, -300.483002f, 438.330994f, 0.f },
};

class ArenaTargetSelector : public std::unary_function<Unit*, bool>
{
    public:
        ArenaTargetSelector() {}

        bool operator()(Unit* target) const
        {
            return target->GetExactDist2dSq(&ArenaCenter) > 2000.f;
        }
};

class boss_thorim : public CreatureScript
{
    public:
        boss_thorim() : CreatureScript("boss_thorim") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }
        
        class LightningFieldEvent : public BasicEvent
        {
            public:
                LightningFieldEvent(Unit* caster)
                    : m_caster(caster)
                { }

                enum
                {
                    SPELL_LIGHTNING_FIELD   = 64972,
                };

            private:
                bool Execute(uint64 time, uint32 /*diff*/)
                {
                    m_caster->CastSpell((Unit*)NULL, SPELL_LIGHTNING_FIELD, true);
                    m_caster->m_Events.AddEvent(this, time + 5000);

                    // We want to return false here because we are re-adding the current allocated event again to a new event (above),
                    // however, if we return true the event is deleted when executed in EventProcessor::Update causing access to a deleted pointer
                    return false;
                }

            private:
                Unit* m_caster;
        };

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, BOSS_THORIM)
                , arenaFighters(creature)
            { }

            enum
            {
                EVENT_SAY_I_REMEMBER_YOU            = 1,
                EVENT_SUMMON_SIF                    = 2,
                EVENT_STORMHAMMER                   = 3,
                EVENT_CHARGE_ORB                    = 4,
                EVENT_SUMMON_DARK_RUNE_CHAMPION     = 5,
                EVENT_SUMMON_DARK_RUNE_WARBRINGER   = 6,
                EVENT_SUMMON_DARK_RUNE_EVOKER       = 7,
                EVENT_SUMMON_DARK_RUNE_COMMONER     = 8,
                EVENT_CHECK_PLAYERS_ON_ARENA        = 9,
                EVENT_EVADE                         = 10,
                EVENT_BERSERK                       = 11,
                EVENT_JUMP_TO_ARENA                 = 12,
                EVENT_ON_ARENA                      = 13,
                EVENT_CHAIN_LIGHTNING               = 14,
                EVENT_UNBALANCING_STRIKE            = 15,
                EVENT_LIGHTNING_BEAM                = 16,
                EVENT_CHECK_AREA                    = 17,

                ACTION_OUNTRO_SAY_I_FEEL            = 1,
                ACTION_OUNTRO_SAY_SIF               = 2,
                ACTION_OUNTRO_SAY_I_NEED_TIME       = 3,
                ACTION_OUNTRO_SAY_FIEND             = 4,
                ACTION_OUNTRO_SAY_BEHOLD            = 5,
                ACTION_OUNTRO_SAY_CHAMPIONS         = 6,
                ACTION_OUNTRO_TELEPORT              = 7,
                ACTION_REMOVE_WEAPON                = 8,

                GO_THORIM_ARENA_LEVER               = 194264,
                GO_THORIM_ARENA_DOOR                = 194560,
                GO_THORIM_HALL_RUNE_DOOR            = 194557,
                GO_THORIM_HALL_RUNE_FINAL_DOOR      = 194558,
                GO_THORIM_CHEST_10                  = 194312,
                GO_THORIM_CHEST_10_HERO             = 194313,
                GO_THORIM_CHEST_25                  = 194314,
                GO_THORIM_CHEST_25_HERO             = 194315,

                SAY_INTERLOPERS                     = 1,
                SAY_I_REMEMBER_YOU                  = 2,
                SAY_ARENA_PHASE_STARTED             = 6,
                SAY_KILLED_PLAYER                   = 7,
                SAY_BERSERK                         = 8,
                SAY_ARENA_WIPE                      = 9,
                SAY_DEFEATED                        = 10,
                SAY_I_FEEL                          = 11,
                SAY_SIF                             = 12,
                SAY_I_NEED_TIME                     = 13,
                SAY_FIEND                           = 14,
                SAY_BEHOLD                          = 15,
                SAY_CHAMPIONS                       = 16,
            };

            SummonList arenaFighters;
            ObjectGuid runicColossusGUID;
            ObjectGuid runeGiantGUID;
            ObjectGuid sifGUID;
            ObjectGuid leverGUID;
            ObjectGuid hallDoorGUID;
            ObjectGuid arenaDoorGUID;
            ObjectGuid hallFinalDoorGUID;
            std::array<ObjectGuid, 5> lightningBunnyGUID;
            uint8 activeArenaMinions;
            bool onArena;
            bool hardmode;
            bool readyToJump;
            bool playerNotInLightning;

            void InitializeAI()
            {
                EnterEvadeMode();
            }

            void Reset() override
            {
                _Reset();
                hardmode = true;
                onArena = false;
                readyToJump = false;
                playerNotInLightning = true;
                activeArenaMinions = 0;
                arenaFighters.DespawnAll();
                DespawnCreature(runicColossusGUID);
                DespawnCreature(runeGiantGUID);
                DespawnCreature(sifGUID);
                DespawnGO(leverGUID);
                DespawnGO(hallDoorGUID);
                DespawnGO(arenaDoorGUID);
                DespawnGO(hallFinalDoorGUID);
                DespawnCreatureContainer(lightningBunnyGUID);
                me->SetReactState(REACT_PASSIVE);
                me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 45900);
                instance->DoRemoveAurasOfCasterOnPlayers(me->GetGUID());

                if (GameObject* go = me->GetMap()->SummonGameObject(GO_THORIM_ARENA_LEVER, LeverSP))
                {
                    leverGUID = go->GetGUID();
                    go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                }

                if (GameObject* go = me->GetMap()->SummonGameObject(GO_THORIM_ARENA_DOOR, ArenaDoorSP))
                    arenaDoorGUID = go->GetGUID();

                if (GameObject* go = me->GetMap()->SummonGameObject(GO_THORIM_HALL_RUNE_DOOR, HallDoorSP))
                    hallDoorGUID = go->GetGUID();

                if (GameObject* go = me->GetMap()->SummonGameObject(GO_THORIM_HALL_RUNE_FINAL_DOOR, HallFinalDoorSP))
                    hallFinalDoorGUID = go->GetGUID();
            }

            void JustReachedHome() override
            {
                me->SummonCreature(33054, TrapSP[0]);

                me->SummonCreature(33725, TrapSP[1]);

                for (uint8 i = 0; i < 5; ++i)
                    me->SummonCreature(33110, DarkRuneAcolyteHallSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);

                for (uint8 i = 0; i < 4; ++i)
                    me->SummonCreature(32874, IronRingGuardSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);

                for (uint8 i = 0; i < 3; ++i)
                    me->SummonCreature(32875, IronHonorGuardSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);

                me->SummonCreature(32872, RunicColossusSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);

                me->SummonCreature(32873, AncientRuneGiantSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);

                me->SummonCreature(32886, DarkRuneAcolyteSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);

                me->SummonCreature(32882, JormungarBehemothSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);

                uint32 captainEntry = 32908;
                uint32 soldierEntry = 32885;

                if (instance->GetOwnerTeam() == ALLIANCE)
                {
                    captainEntry = 32907;
                    soldierEntry = 32883;
                }

                me->SummonCreature(captainEntry, CapturedMercenaryCaptainSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);

                for (uint8 i = 0; i < 3; ++i)
                    me->SummonCreature(soldierEntry, CapturedMercenarySoldierSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);
            }

            void JustSummoned(Creature* summoned) override
            {
                switch (summoned->GetEntry())
                {
                    case 32886:
                    case 32882:
                    case 32908:
                    case 32885:
                    case 32907:
                    case 32883:
                        arenaFighters.Summon(summoned);
                        return;
                    case 33196:
                        sifGUID = summoned->GetGUID();
                        return;
                    case 32872:
                        runicColossusGUID = summoned->GetGUID();
                        return;
                    case 32873:
                        runeGiantGUID = summoned->GetGUID();
                        return;
                    case 33138:
                        summoned->SetReactState(REACT_PASSIVE);
                        summoned->GetMotionMaster()->MoveSplinePath(1, true, false, 10.f);
                        events.ScheduleEvent(EVENT_EVADE, summoned->GetSplineDuration());
                        break;
                    case 32904:
                    case 32877:
                    case 32878:
                    case 32876:
                        ++activeArenaMinions;
                        break;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*who*/) override
            {
                switch (summoned->GetEntry())
                {
                    case 32886:
                    case 32882:
                    case 32908:
                    case 32885:
                    case 32907:
                    case 32883:
                        {
                            arenaFighters.Despawn(summoned);

                            if (arenaFighters.empty())
                            {
                                if (GameObject* lever = ObjectAccessor::GetGameObject(*me, leverGUID))
                                    lever->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                                Talk(SAY_INTERLOPERS);
                                events.ScheduleEvent(EVENT_CHECK_PLAYERS_ON_ARENA, 1000);
                                events.ScheduleEvent(EVENT_SAY_I_REMEMBER_YOU, 9000);
                                events.ScheduleEvent(EVENT_SUMMON_DARK_RUNE_WARBRINGER, 20000);
                                events.ScheduleEvent(EVENT_SUMMON_DARK_RUNE_EVOKER, 25000);
                                events.ScheduleEvent(EVENT_SUMMON_DARK_RUNE_COMMONER, 30000);
                                events.ScheduleEvent(EVENT_CHARGE_ORB, 30000);
                                events.ScheduleEvent(EVENT_SUMMON_DARK_RUNE_CHAMPION, 40000);
                                events.ScheduleEvent(EVENT_STORMHAMMER, urand(40000, 50000));
                                events.ScheduleEvent(EVENT_BERSERK, 300000);
                            }
                        }
                        break;
                    case 32904:
                    case 32877:
                    case 32878:
                    case 32876:
                        {
                            if (activeArenaMinions)
                                --activeArenaMinions;
                        }
                        break;
                }
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_DONT_STAND_IN_THE_LIGHTNING)
                    playerNotInLightning = bool(data);
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case TYPE_DONT_STAND_IN_THE_LIGHTNING:
                        return uint32(playerNotInLightning);
                    case TYPE_LOSE_YOUR_ILLUSION:
                        return uint32(hardmode);
                }

                return 0;
            }

            void SetGUID(ObjectGuid guid, int32 type)
            {
                if (type == TYPE_ATTACKER)
                {
                    if (me->IsInCombat())
                        return;

                    me->SetInCombatWithZone();

                    if (Unit* target = ObjectAccessor::GetUnit(*me, guid))
                    {
                        for (auto fighterGUID : arenaFighters)
                        {
                            if (Creature* fighter = ObjectAccessor::GetCreature(*me, fighterGUID))
                            {
                                fighter->CombatStart(target, !fighter->IsInCombat());
                                fighter->getThreatManager().resetAllAggro();
                                fighter->AddThreat(target, std::numeric_limits<float>::max());
                            }
                        }
                    }
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_LEVER_USED:
                        {
                            if (GameObject* door = ObjectAccessor::GetGameObject(*me, arenaDoorGUID))
                            {
                                door->SetLootState(GO_ACTIVATED);
                                door->SetGoState(GO_STATE_ACTIVE);
                            }

                            if (Creature* colossus = ObjectAccessor::GetCreature(*me, runicColossusGUID))
                                if (colossus->IsAIEnabled())
                                    colossus->AI()->DoAction(ACTION_LEVER_USED);
                        }
                        break;
                    case ACTION_RUNIC_COLOSSUS_DIED:
                        {
                            if (GameObject* door = ObjectAccessor::GetGameObject(*me, hallDoorGUID))
                            {
                                door->SetLootState(GO_ACTIVATED);
                                door->SetGoState(GO_STATE_ACTIVE);
                            }

                            if (Creature* giant = ObjectAccessor::GetCreature(*me, runeGiantGUID))
                                if (giant->IsAIEnabled())
                                    giant->AI()->DoAction(ACTION_RUNIC_COLOSSUS_DIED);
                        }
                        break;
                    case ACTION_RUNE_GIANT_DIED:
                        {
                            readyToJump = true;

                            if (GameObject* door = ObjectAccessor::GetGameObject(*me, hallFinalDoorGUID))
                            {
                                door->SetLootState(GO_ACTIVATED);
                                door->SetGoState(GO_STATE_ACTIVE);
                            }
                        }
                        break;
                    case ACTION_REMOVE_WEAPON:
                        me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 0);
                        break;
                    case ACTION_STORMHAMMER_RETURNED:
                        me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 45900);
                        break;
                    case ACTION_HARDMODE_FAILED:
                        hardmode = false;
                        break;
                    case ACTION_OUNTRO_SAY_I_FEEL:
                        Talk(SAY_I_FEEL);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUNTRO_SAY_SIF), me->m_Events.CalculateTime(8000));
                        break;
                    case ACTION_OUNTRO_SAY_SIF:
                        Talk(SAY_SIF);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUNTRO_SAY_I_NEED_TIME), me->m_Events.CalculateTime(9000));
                        break;
                    case ACTION_OUNTRO_SAY_I_NEED_TIME:
                        Talk(SAY_I_NEED_TIME);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUNTRO_TELEPORT), me->m_Events.CalculateTime(11000));
                        break;
                    case ACTION_OUNTRO_SAY_FIEND:
                        Talk(SAY_FIEND);
                        me->CastSpell((Unit*)NULL, 64767, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REMOVE_WEAPON), me->m_Events.CalculateTime(500));
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUNTRO_SAY_BEHOLD), me->m_Events.CalculateTime(6000));
                        break;
                    case ACTION_OUNTRO_SAY_BEHOLD:
                        Talk(SAY_BEHOLD);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUNTRO_SAY_CHAMPIONS), me->m_Events.CalculateTime(12000));
                        break;
                    case ACTION_OUNTRO_SAY_CHAMPIONS:
                        Talk(SAY_CHAMPIONS);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUNTRO_TELEPORT), me->m_Events.CalculateTime(19000));
                        break;
                    case ACTION_OUNTRO_TELEPORT:
                        me->CastSpell(me, 62940, false);
                        me->DespawnOrUnsummon(1500);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                me->CastSpell(me, 62276, false);

                for (uint8 i = 0; i < 6; ++i)
                    if (Creature* bunny = me->SummonCreature(32892, JumpBunnySP[i]))
                        if (bunny->IsAIEnabled())
                            bunny->AI()->SetData(TYPE_LEAP_TARGET, DATA_VALID_TARGET);

                for (uint8 i = 0; i < 7; ++i)
                    if (Creature* orb = me->SummonCreature(33378, ThunderOrbSP[i]))
                        if (orb->IsAIEnabled())
                            orb->AI()->SetData(TYPE_THUNDER_ORB, DATA_THUNDER_ORB_ACTIVE);

                for (uint8 i = 7; i < 14; ++i)
                    me->SummonCreature(33378, ThunderOrbSP[i]);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!onArena && readyToJump && attacker->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_ARENA_PHASE_STARTED);
                    onArena = true;
                    events.Reset();
                    events.ScheduleEvent(EVENT_JUMP_TO_ARENA, 9000);
                }

                if (me->GetHealth() <= damage)
                {
                    damage = me->GetHealth() - 1;

                    if (instance->GetBossState(BOSS_THORIM) != DONE)
                    {
                        _JustDied();
                        Talk(SAY_DEFEATED);
                        arenaFighters.DespawnAll();
                        DespawnCreature(runicColossusGUID);
                        DespawnCreatureContainer(lightningBunnyGUID);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->SetReactState(REACT_PASSIVE);
                        me->RemoveAllAurasOnEvade();
                        me->DeleteThreatList();
                        me->CombatStop(true);
                        me->setFaction(35);
                        instance->DoRemoveAurasOfCasterOnPlayers(me->GetGUID());

                        if (Player* player = instance->GetValidLootRecipient())
                            player->RewardPlayerAndGroupAtKill(me, false);

                        if (hardmode)
                        {
                            if (GameObject* chest = me->GetMap()->SummonGameObject(RAID_MODE(GO_THORIM_CHEST_10_HERO, GO_THORIM_CHEST_25_HERO), ThorimChestSP))
                                chest->SetLootRecipient(instance->GetValidLootRecipient());

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUNTRO_SAY_FIEND), me->m_Events.CalculateTime(3500));

                            if (Creature* sif = ObjectAccessor::GetCreature(*me, sifGUID))
                                if (sif->IsAIEnabled())
                                    sif->AI()->DoAction(ACTION_ENCOUNTER_DONE);
                        }
                        else
                        {
                            if (GameObject* chest = me->GetMap()->SummonGameObject(RAID_MODE(GO_THORIM_CHEST_10, GO_THORIM_CHEST_25), ThorimChestSP))
                                chest->SetLootRecipient(instance->GetValidLootRecipient());

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUNTRO_SAY_I_FEEL), me->m_Events.CalculateTime(3500));
                        }
                    }
                }
            }

            void KilledUnit(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_KILLED_PLAYER);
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
                        case EVENT_SAY_I_REMEMBER_YOU:
                            Talk(SAY_I_REMEMBER_YOU);
                            events.ScheduleEvent(EVENT_SUMMON_SIF, 8000);
                            break;
                        case EVENT_SUMMON_SIF:
                            me->SummonCreature(33196, SifSP);
                            break;
                        case EVENT_STORMHAMMER:
                            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 45900);
                            me->CastSpell((Unit*)NULL, 62042, false);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REMOVE_WEAPON), me->m_Events.CalculateTime(500));
                            events.ScheduleEvent(EVENT_STORMHAMMER, urand(14000, 18000));
                            break;
                        case EVENT_CHARGE_ORB:
                            me->CastSpell((Unit*)NULL, 62016, false);
                            events.ScheduleEvent(EVENT_CHARGE_ORB, 16000);
                            break;
                        case EVENT_CHECK_PLAYERS_ON_ARENA:
                            {
                                ThreatContainer::StorageType const& threatlist = me->getThreatManager().getThreatList();

                                for (auto itr = threatlist.begin(); itr != threatlist.end(); ++itr)
                                {
                                    if (Unit* target = (*itr)->getTarget())
                                    {
                                        if (target->GetTypeId() == TYPEID_PLAYER && target->GetExactDist2dSq(&ArenaCenter) <= 2000.f)
                                        {
                                            events.ScheduleEvent(EVENT_CHECK_PLAYERS_ON_ARENA, 1000);
                                            return;
                                        }
                                    }
                                }

                                Talk(SAY_ARENA_WIPE);
                                me->CastSpell((Unit*)NULL, 62560, false);
                                me->CastSpell((Unit*)NULL, 62391, false);
                                events.CancelEvent(EVENT_BERSERK);
                            }
                            break;
                        case EVENT_BERSERK:
                            Talk(SAY_BERSERK);
                            me->CastSpell((Unit*)NULL, 62560, false);
                            me->CastSpell((Unit*)NULL, 62391, false);
                            events.CancelEvent(EVENT_CHECK_PLAYERS_ON_ARENA);
                            break;
                        case EVENT_SUMMON_DARK_RUNE_COMMONER:
                            {
                                uint8 index[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
                                std::random_shuffle(index, index + 10);

                                if (activeArenaMinions < 100)
                                    for (uint8 i = 0; i < 6; ++i)
                                        me->SummonCreature(32904, ArenaCreatureSP[index[i]], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);

                                events.ScheduleEvent(EVENT_SUMMON_DARK_RUNE_COMMONER, 30000);
                            }
                            break;
                        case EVENT_SUMMON_DARK_RUNE_WARBRINGER:
                            {
                                if (activeArenaMinions < 100)
                                    me->SummonCreature(32877, ArenaCreatureSP[urand(0, 9)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);

                                events.ScheduleEvent(EVENT_SUMMON_DARK_RUNE_WARBRINGER, 20000);
                            }
                            break;
                        case EVENT_SUMMON_DARK_RUNE_EVOKER:
                            {
                                if (activeArenaMinions < 100)
                                    me->SummonCreature(32878, ArenaCreatureSP[urand(0, 9)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);

                                events.ScheduleEvent(EVENT_SUMMON_DARK_RUNE_EVOKER, 25000);
                            }
                            break;
                        case EVENT_SUMMON_DARK_RUNE_CHAMPION:
                            {
                                if (activeArenaMinions < 100)
                                    me->SummonCreature(32876, ArenaCreatureSP[urand(0, 9)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);

                                events.ScheduleEvent(EVENT_SUMMON_DARK_RUNE_CHAMPION, 40000);
                            }
                            break;
                        case EVENT_EVADE:
                            EnterEvadeMode();
                            break;
                        case EVENT_JUMP_TO_ARENA:
                            {
                                if (hardmode)
                                {
                                    me->CastSpell((Unit*)NULL, 64980, false);

                                    if (Creature* sif = ObjectAccessor::GetCreature(*me, sifGUID))
                                        if (sif->IsAIEnabled())
                                            sif->AI()->DoAction(ACTION_ARENA_PHASE_STARTED);

                                    if (Creature* bunny = me->SummonCreature(32892, BlizzardBunnySP))
                                    {
                                        if (bunny->IsAIEnabled())
                                            bunny->AI()->SetData(TYPE_BLIZZARD_TARGET, DATA_VALID_TARGET);

                                        bunny->GetMotionMaster()->MoveSplinePath(1, false, true, 0.f, true, false);
                                    }

                                    for (uint8 i = 0; i < 5;)
                                    {
                                        if (Creature* bunny = me->SummonCreature(32892, LightningBunny[i]))
                                        {
                                            lightningBunnyGUID[i] = bunny->GetGUID();
                                            bunny->m_Events.AddEvent(new LightningFieldEvent(bunny), bunny->m_Events.CalculateTime(++i * 1000));
                                        }
                                    }
                                }

                                me->GetMotionMaster()->MoveJump(ArenaCenter, 20.f, 20.f);
                                events.ScheduleEvent(EVENT_LIGHTNING_BEAM, 20000);
                                events.ScheduleEvent(EVENT_ON_ARENA, me->GetSplineDuration() + 500);
                            }
                            break;
                        case EVENT_LIGHTNING_BEAM:
                            {
                                for (uint8 i = 0; i < 4;)
                                {
                                    Creature* bunnyA = ObjectAccessor::GetCreature(*me, lightningBunnyGUID[i]);
                                    Creature* bunnyB = ObjectAccessor::GetCreature(*me, lightningBunnyGUID[++i]);

                                    if (bunnyA && bunnyB)
                                        bunnyA->CastSpell(bunnyB, 45537, false);
                                }
                            }
                            break;
                        case EVENT_ON_ARENA:
                            {
                                me->RemoveAura(62276);
                                me->SetReactState(REACT_AGGRESSIVE);
                                me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 45900);
                                events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(10000, 15000));
                                events.ScheduleEvent(EVENT_UNBALANCING_STRIKE, urand(15000, 20000));
                                events.ScheduleEvent(EVENT_CHECK_AREA, 1000);

                                if (Creature* controller = me->SummonCreature(32879, ControllerSP))
                                    controller->CastSpell(controller, 62184, false);
                            }
                            break;
                        case EVENT_CHECK_AREA:
                            {
                                if (me->GetExactDist2dSq(&ArenaCenter) > 2000.f)
                                {
                                    EnterEvadeMode();
                                    return;
                                }

                                events.ScheduleEvent(EVENT_CHECK_AREA, 1000);
                            }
                            break;
                        case EVENT_CHAIN_LIGHTNING:
                            {
                                if (Unit* victim = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.f, true))
                                    me->CastSpell(victim, 62131, false);

                                events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(10000, 15000));
                            }
                            break;
                        case EVENT_UNBALANCING_STRIKE:
                            me->CastSpell(me->GetVictim(), 62130, false);
                            events.ScheduleEvent(EVENT_UNBALANCING_STRIKE, urand(10000, 15000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

const Position SifCombatPos = { 2145.99f, -292.396f, 438.2467f, 1.762783f };

class npc_thorim_sif : public CreatureScript
{
    public:
        npc_thorim_sif() : CreatureScript("npc_thorim_sif") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_CAST_TOUCH_OF_DOMINION    = 1,
                EVENT_HARDMODE_FAILED           = 2,
                EVENT_FROSTBOLT                 = 3,
                EVENT_FROSTBOLT_VOLLEY          = 4,
                EVENT_BLIZZARD                  = 5,
                EVENT_BLINK                     = 6,
                EVENT_FROST_NOVA                = 7,

                SAY_APPEAR                      = 1,
                SAY_HARDMODE_FAILED             = 2,
                SAY_HARDMODE_START_FIGHT        = 3,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void IsSummonedBy(Unit* summoner) override
            {
                Talk(SAY_APPEAR);
                me->SetInCombatWithZone();
                events.ScheduleEvent(EVENT_CAST_TOUCH_OF_DOMINION, 7000);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ARENA_PHASE_STARTED:
                        {
                            Talk(SAY_HARDMODE_START_FIGHT);
                            me->CastStop();
                            me->GetMotionMaster()->MoveSplinePoint(SifCombatPos, 0.f, false, false, NULL, SifCombatPos.GetOrientation());
                            events.Reset();
                            events.ScheduleEvent(EVENT_FROSTBOLT, urand(3000, 5000));
                            events.ScheduleEvent(EVENT_FROSTBOLT_VOLLEY, urand(5000, 10000));
                            events.ScheduleEvent(EVENT_BLIZZARD, urand(15000, 20000));
                            events.ScheduleEvent(EVENT_BLINK, urand(20000, 30000));
                        }
                        break;
                    case ACTION_ENCOUNTER_DONE:
                        events.Reset();
                        me->RemoveAllAurasOnEvade();
                        me->DeleteThreatList();
                        me->CombatStop(true);
                        me->DespawnOrUnsummon(16000);
                        break;
                }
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
                        case EVENT_CAST_TOUCH_OF_DOMINION:
                            {
                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    me->CastSpell(summoner, 62507, false);

                                events.ScheduleEvent(EVENT_HARDMODE_FAILED, 150000);
                            }
                            break;
                        case EVENT_HARDMODE_FAILED:
                            {
                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    if (summoner->IsAIEnabled())
                                        summoner->GetAI()->DoAction(ACTION_HARDMODE_FAILED);

                                Talk(SAY_HARDMODE_FAILED);
                                me->DespawnOrUnsummon(7000);
                            }
                            break;
                        case EVENT_FROSTBOLT:
                            {
                                if (Unit* victim = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.f, true))
                                    me->CastSpell(victim, 62583, false);

                                events.ScheduleEvent(EVENT_FROSTBOLT, urand(3000, 5000));
                            }
                            break;
                        case EVENT_FROSTBOLT_VOLLEY:
                            me->CastSpell((Unit*)NULL, 62580, false);
                            events.ScheduleEvent(EVENT_FROSTBOLT_VOLLEY, urand(5000, 10000));
                            break;
                        case EVENT_BLIZZARD:
                            me->CastSpell((Unit*)NULL, 62577, false);
                            events.ScheduleEvent(EVENT_BLIZZARD, 20000);
                            break;
                        case EVENT_BLINK:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, ArenaTargetSelector()))
                                    me->CastSpell(target, 62578, false);

                                events.ScheduleEvent(EVENT_FROST_NOVA, 250);
                            }
                            break;
                        case EVENT_FROST_NOVA:
                            me->CastSpell(me, 62597, false);
                            events.ScheduleEvent(EVENT_BLINK, urand(10000, 20000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

struct dark_rune_acolyte_ai : public ScriptedAI
{
    dark_rune_acolyte_ai(Creature* creature) : ScriptedAI(creature) { }

    enum
    {
        EVENT_GREATER_HEAL      = 1,
        EVENT_RENEW             = 2,
        EVENT_CIRCLE_OF_HEALING = 3,
        EVENT_HOLY_SMITE        = 4,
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
    }

    void EnterCombat(Unit* who)
    {
        events.ScheduleEvent(EVENT_RENEW, urand(2500, 5000));
        events.ScheduleEvent(EVENT_HOLY_SMITE, urand(2500, 5000));
        events.ScheduleEvent(EVENT_GREATER_HEAL, urand(5000, 10000));
        events.ScheduleEvent(EVENT_CIRCLE_OF_HEALING, urand(10000, 20000));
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
                case EVENT_RENEW:
                    {
                        if (Unit* target = DoSelectLowestHpFriendly(40.f, 1, -61967))
                            me->CastSpell(target, 61967, false);

                        events.ScheduleEvent(EVENT_RENEW, urand(3500, 7000));
                    }
                    break;
                case EVENT_GREATER_HEAL:
                    {
                        if (Unit* target = DoSelectLowestHpFriendly(40.f))
                            me->CastSpell(target, 61965, false);

                        events.ScheduleEvent(EVENT_RENEW, urand(3500, 7000));
                    }
                    break;
                case EVENT_CIRCLE_OF_HEALING:
                    me->CastSpell((Unit*)NULL, 61964, false);
                    events.ScheduleEvent(EVENT_CIRCLE_OF_HEALING, urand(10000, 20000));
                    break;
                case EVENT_HOLY_SMITE:
                    me->CastSpell(me->GetVictim(), 62335, false);
                    events.ScheduleEvent(EVENT_HOLY_SMITE, 1500);
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }
};

class npc_thorim_dark_rune_acolyte : public CreatureScript
{
    public:
        npc_thorim_dark_rune_acolyte() : CreatureScript("npc_thorim_dark_rune_acolyte") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new dark_rune_acolyte_ai(creature);
        }
};

class npc_thorim_dark_rune_acolyte_arena : public CreatureScript
{
    public:
        npc_thorim_dark_rune_acolyte_arena() : CreatureScript("npc_thorim_dark_rune_acolyte_arena") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public dark_rune_acolyte_ai
        {
            creature_script_impl(Creature* creature) : dark_rune_acolyte_ai(creature) { }

            void EnterCombat(Unit* who)
            {
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->SetGUID(who->GetGUID(), TYPE_ATTACKER);

                dark_rune_acolyte_ai::EnterCombat(who);
            }
        };
};

class npc_thorim_jormungar_behemoth : public CreatureScript
{
    public:
        npc_thorim_jormungar_behemoth() : CreatureScript("npc_thorim_jormungar_behemoth") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_ACID_BREATH   = 1,
                EVENT_SWEEP         = 2,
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
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_SWEEP, urand(2500, 5000));
                events.ScheduleEvent(EVENT_ACID_BREATH, urand(3500, 7000));
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* logDamage) override
            {
                if (attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
                {
                    if (me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
                    {
                        if (logDamage)
                            *logDamage = 0;

                        damage = 0;
                        me->AddThreat(attacker, 0.f);
                    }
                }
                else
                {
                    if (Unit* victim = me->GetVictim())
                    {
                        if (victim->GetTypeId() == TYPEID_UNIT)
                        {
                            if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                if (summoner->IsAIEnabled())
                                    summoner->GetAI()->SetGUID(attacker->GetGUID(), TYPE_ATTACKER);

                            me->getThreatManager().resetAllAggro();
                            me->AddThreat(attacker, std::numeric_limits<float>::max());
                            AttackStart(attacker);
                        }
                    }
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

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SWEEP:
                            me->CastSpell(me->GetVictim(), 62316, false);
                            events.ScheduleEvent(EVENT_SWEEP, urand(7000, 14000));
                            break;
                        case EVENT_ACID_BREATH:
                            me->CastSpell(me->GetVictim(), 62315, false);
                            events.ScheduleEvent(EVENT_ACID_BREATH, urand(10000, 20000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_thorim_captured_mercenary_captain : public CreatureScript
{
    public:
        npc_thorim_captured_mercenary_captain() : CreatureScript("npc_thorim_captured_mercenary_captain") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_DEVASTATE     = 1,
                EVENT_HEROIC_STRIKE = 2,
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
            }

            void EnterCombat(Unit* who)
            {
                me->CastSpell(me, 44452, false);

                me->AddThreat(who, std::numeric_limits<float>::max());
                who->AddThreat(me, std::numeric_limits<float>::max());

                events.ScheduleEvent(EVENT_HEROIC_STRIKE, urand(1500, 3000));
                events.ScheduleEvent(EVENT_DEVASTATE, urand(2500, 5000));
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* logDamage) override
            {
                if (attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
                {
                    if (me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
                    {
                        if (logDamage)
                            *logDamage = 0;

                        damage = 0;
                        me->AddThreat(attacker, 0.f);
                    }
                }
                else
                {
                    if (Unit* victim = me->GetVictim())
                    {
                        if (victim->GetTypeId() == TYPEID_UNIT)
                        {
                            if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                if (summoner->IsAIEnabled())
                                    summoner->GetAI()->SetGUID(attacker->GetGUID(), TYPE_ATTACKER);

                            me->getThreatManager().resetAllAggro();
                            me->AddThreat(attacker, std::numeric_limits<float>::max());
                            AttackStart(attacker);
                        }
                    }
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
                        case EVENT_HEROIC_STRIKE:
                            me->CastSpell(me->GetVictim(), 62444, false);
                            events.ScheduleEvent(EVENT_HEROIC_STRIKE, urand(2500, 5000));
                            break;
                        case EVENT_DEVASTATE:
                            me->CastSpell(me->GetVictim(), 57807, false);
                            me->CastSpell(me->GetVictim(), 62317, false);
                            events.ScheduleEvent(EVENT_DEVASTATE, urand(3500, 7000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_thorim_captured_mercenary_soldier : public CreatureScript
{
    public:
        npc_thorim_captured_mercenary_soldier() : CreatureScript("npc_thorim_captured_mercenary_soldier") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_WING_CLIP     = 1,
                EVENT_BARBED_SHOT   = 2,
                EVENT_SHOOT         = 3,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                SetCombatMovement(false);
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void AttackStart(Unit* who)
            {
                bool melee = me->IsWithinMeleeRange(who);

                if (me->Attack(who, melee))
                    me->GetMotionMaster()->MoveChase(who, 35.f);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_SHOOT, urand(1500, 3000));
                events.ScheduleEvent(EVENT_WING_CLIP, urand(5000, 10000));
                events.ScheduleEvent(EVENT_BARBED_SHOT, urand(5000, 10000));
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* logDamage) override
            {
                if (attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
                {
                    if (me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
                    {
                        if (logDamage)
                            *logDamage = 0;

                        damage = 0;
                        me->AddThreat(attacker, 0.f);
                    }
                }
                else
                {
                    if (Unit* victim = me->GetVictim())
                    {
                        if (victim->GetTypeId() == TYPEID_UNIT)
                        {
                            if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                if (summoner->IsAIEnabled())
                                    summoner->GetAI()->SetGUID(attacker->GetGUID(), TYPE_ATTACKER);

                            me->getThreatManager().resetAllAggro();
                            me->AddThreat(attacker, std::numeric_limits<float>::max());
                            AttackStart(attacker);
                        }
                    }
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
                        case EVENT_SHOOT:
                            {
                                if (Unit* victim = me->GetVictim())
                                {
                                    if (!me->IsWithinMeleeRange(victim))
                                    {
                                        if (me->HasUnitState(UNIT_STATE_MELEE_ATTACKING))
                                        {
                                            me->ClearUnitState(UNIT_STATE_MELEE_ATTACKING);
                                            me->SendMeleeAttackStart(victim->GetGUID());
                                        }

                                        me->CastSpell(victim, 16496, false);
                                    }
                                    else
                                    {
                                        if (!me->HasUnitState(UNIT_STATE_MELEE_ATTACKING))
                                        {
                                            me->AddUnitState(UNIT_STATE_MELEE_ATTACKING);
                                            me->SendMeleeAttackStart(victim->GetGUID());
                                        }
                                    }
                                }

                                events.ScheduleEvent(EVENT_SHOOT, 1500);
                            }
                            break;
                        case EVENT_BARBED_SHOT:
                            {
                                if (Unit* victim = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.f, false, -62318))
                                    me->CastSpell(victim, 62318, false);

                                events.ScheduleEvent(EVENT_BARBED_SHOT, urand(5000, 10000));
                            }
                            break;
                        case EVENT_WING_CLIP:
                            me->CastSpell(me->GetVictim(), 40652, false);
                            events.ScheduleEvent(EVENT_WING_CLIP, 10000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_thorim_iron_honor_guard : public CreatureScript
{
    public:
        npc_thorim_iron_honor_guard() : CreatureScript("npc_thorim_iron_honor_guard") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_CLEAVE        = 1,
                EVENT_HAMSTRING     = 2,
                EVENT_SHIELD_SMASH  = 3,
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
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_CLEAVE, urand(1500, 3000));
                events.ScheduleEvent(EVENT_HAMSTRING, urand(3000, 6000));
                events.ScheduleEvent(EVENT_SHIELD_SMASH, urand(5000, 10000));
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
                        case EVENT_CLEAVE:
                            me->CastSpell(me->GetVictim(), 42724, false);
                            events.ScheduleEvent(EVENT_CLEAVE, urand(2500, 5000));
                            break;
                        case EVENT_HAMSTRING:
                            me->CastSpell(me->GetVictim(), 48639, false);
                            events.ScheduleEvent(EVENT_HAMSTRING, urand(3000, 6000));
                            break;
                        case EVENT_SHIELD_SMASH:
                            me->CastSpell(me->GetVictim(), 62332, false);
                            events.ScheduleEvent(EVENT_SHIELD_SMASH, urand(5000, 10000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_thorim_iron_ring_guard : public CreatureScript
{
    public:
        npc_thorim_iron_ring_guard() : CreatureScript("npc_thorim_iron_ring_guard") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_WHIRLING_TRIP = 1,
                EVENT_IMPALE        = 2,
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
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_IMPALE, urand(1500, 3000));
                events.ScheduleEvent(EVENT_WHIRLING_TRIP, urand(5000, 10000));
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
                        case EVENT_IMPALE:
                            me->CastSpell(me->GetVictim(), 62331, false);
                            events.ScheduleEvent(EVENT_IMPALE, urand(2500, 5000));
                            break;
                        case EVENT_WHIRLING_TRIP:
                            me->CastSpell(me->GetVictim(), 64151, false);
                            events.ScheduleEvent(EVENT_WHIRLING_TRIP, urand(5000, 10000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

struct RunicSmashPosition
{
    uint8 id;
    Position pos;
};

const RunicSmashPosition RunicSmashRightSP[16] =
{
    { 1,  { 2235.050049f, -382.898987f, 412.175995f, 5.67232f } },
    { 2,  { 2234.949951f, -371.578003f, 412.175995f, 5.67232f } },
    { 2,  { 2245.419922f, -371.885986f, 412.179993f, 5.67232f } },
    { 3,  { 2235.179932f, -359.700012f, 412.197998f, 5.67232f } },
    { 4,  { 2235.580078f, -345.989990f, 412.260010f, 5.67232f } },
    { 4,  { 2243.330078f, -342.863007f, 412.191010f, 5.67232f } },
    { 5,  { 2235.560059f, -330.223999f, 412.175995f, 5.67232f } },
    { 5,  { 2246.729980f, -330.487000f, 412.234985f, 5.67232f } },
    { 6,  { 2235.889893f, -314.714996f, 412.175995f, 5.67232f } },
    { 6,  { 2257.030029f, -318.813995f, 412.187988f, 5.67232f } },
    { 6,  { 2246.070068f, -316.321014f, 412.175995f, 5.67232f } },
    { 7,  { 2235.879883f, -300.696014f, 412.181000f, 5.67232f } },
    { 7,  { 2246.439941f, -303.920990f, 412.260010f, 5.67232f } },
    { 8,  { 2235.429932f, -288.355988f, 412.260010f, 3.97935f } },
    { 9,  { 2235.199951f, -271.877991f, 412.260010f, 5.67232f } },
    { 10, { 2235.090088f, -257.912994f, 412.260010f, 5.67232f } },
};

const RunicSmashPosition RunicSmashLeftSP[16] =
{
    { 1,  { 2221.080078f, -383.234009f, 412.175995f, 0.08726f } },
    { 2,  { 2221.370117f, -371.528015f, 412.175995f, 3.54302f } },
    { 2,  { 2209.320068f, -371.842987f, 412.187012f, 5.67232f } },
    { 3,  { 2221.219971f, -359.470001f, 412.175995f, 3.54302f } },
    { 4,  { 2207.639893f, -344.096985f, 412.290985f, 5.67232f } },
    { 4,  { 2221.270020f, -345.712006f, 412.260010f, 3.54302f } },
    { 5,  { 2221.639893f, -329.363007f, 412.175995f, 3.54302f } },
    { 5,  { 2209.500000f, -330.169006f, 412.222992f, 5.67232f } },
    { 6,  { 2221.649902f, -315.113007f, 412.175995f, 3.54302f } },
    { 6,  { 2209.530029f, -316.532990f, 412.175995f, 5.67232f } },
    { 6,  { 2197.860107f, -318.733002f, 412.023987f, 5.67232f } },
    { 7,  { 2221.760010f, -300.566010f, 412.175995f, 3.54302f } },
    { 7,  { 2209.250000f, -304.222992f, 412.259003f, 5.67232f } },
    { 8,  { 2221.879883f, -288.476013f, 412.260010f, 3.54302f } },
    { 9,  { 2221.590088f, -273.256989f, 412.260010f, 3.54302f } },
    { 10, { 2222.060059f, -258.049011f, 412.260010f, 3.54302f } },
};

class npc_thorim_runic_colossus : public CreatureScript
{
    public:
        npc_thorim_runic_colossus() : CreatureScript("npc_thorim_runic_colossus") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , smash(true)
            { }

            enum
            {
                EVENT_RUNIC_SMASH_RIGHT     = 1,
                EVENT_RUNIC_SMASH_LEFT      = 2,
                EVENT_RUNIC_BARRIER         = 3,
                EVENT_CHARGE                = 4,

                SPELL_CHARGE                = 62613,
                SPELL_RUNIC_BARRIER         = 62338,
                SPELL_RUNIC_SMASH_RIGHT     = 62057,
                SPELL_RUNIC_SMASH_LEFT      = 62058,
                SPELL_SMASH                 = 62465,

                EMOTE_RUNIC_BARRIER         = 1,

                ACTION_PROCESS_SMASH_RIGHT  = 1,
                ACTION_PROCESS_SMASH_LEFT   = 2,
            };

            typedef std::multimap<uint8, ObjectGuid> SmashMap;

            SmashMap rightSmash;
            SmashMap leftSmash;
            EventMap events;
            uint8 rightSmashId;
            uint8 leftSmashId;
            bool smash;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                Reset();

                for (uint8 i = 0; i < 16; ++i)
                {
                    if (Creature* trigger = me->SummonCreature(33140, RunicSmashRightSP[i].pos))
                        rightSmash.insert(std::make_pair(RunicSmashRightSP[i].id, trigger->GetGUID()));

                    if (Creature* trigger = me->SummonCreature(33141, RunicSmashLeftSP[i].pos))
                        leftSmash.insert(std::make_pair(RunicSmashLeftSP[i].id, trigger->GetGUID()));
                }
            }

            void Reset()
            {
                events.Reset();
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_LEVER_USED:
                        me->SetInCombatWithZone();
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        events.ScheduleEvent(urand(EVENT_RUNIC_SMASH_RIGHT, EVENT_RUNIC_SMASH_LEFT), 1000);
                        break;
                    case ACTION_RUNIC_SMASH_RIGHT:
                        rightSmashId = 0;
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PROCESS_SMASH_RIGHT), me->m_Events.CalculateTime(250));
                        break;
                    case ACTION_RUNIC_SMASH_LEFT:
                        leftSmashId = 0;
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PROCESS_SMASH_LEFT), me->m_Events.CalculateTime(250));
                        break;
                    case ACTION_PROCESS_SMASH_RIGHT:
                        {
                            ++rightSmashId;

                            if (rightSmashId < 10)
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PROCESS_SMASH_RIGHT), me->m_Events.CalculateTime(250));

                            auto range = rightSmash.equal_range(rightSmashId);

                            for (auto itr = range.first; itr != range.second; ++itr)
                                if (Creature* smash = ObjectAccessor::GetCreature(*me, itr->second))
                                    smash->CastSpell((Unit*)NULL, SPELL_SMASH, false);
                        }
                        break;
                    case ACTION_PROCESS_SMASH_LEFT:
                        {
                            ++leftSmashId;

                            if (leftSmashId < 10)
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PROCESS_SMASH_LEFT), me->m_Events.CalculateTime(250));

                            auto range = leftSmash.equal_range(leftSmashId);

                            for (auto itr = range.first; itr != range.second; ++itr)
                                if (Creature* smash = ObjectAccessor::GetCreature(*me, itr->second))
                                    smash->CastSpell((Unit*)NULL, SPELL_SMASH, false);
                        }
                        break;
                }
            }

            void OnDespawn() override
            {
                for (auto itr : rightSmash)
                    if (Creature* smash = ObjectAccessor::GetCreature(*me, itr.second))
                        smash->DespawnOrUnsummon();

                for (auto itr : leftSmash)
                    if (Creature* smash = ObjectAccessor::GetCreature(*me, itr.second))
                        smash->DespawnOrUnsummon();
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (!smash)
                {
                    events.ScheduleEvent(EVENT_CHARGE, urand(2500, 5000));
                    events.ScheduleEvent(EVENT_RUNIC_BARRIER, urand(3500, 7000));
                }
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (smash && attacker->GetTypeId() == TYPEID_PLAYER)
                {
                    smash = false;
                    me->SetReactState(REACT_AGGRESSIVE);
                    events.Reset();
                    events.ScheduleEvent(EVENT_RUNIC_BARRIER, 1000);
                    events.ScheduleEvent(EVENT_CHARGE, urand(5000, 10000));
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->DoAction(ACTION_RUNIC_COLOSSUS_DIED);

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
                        case EVENT_RUNIC_SMASH_RIGHT:
                            me->CastSpell(me, SPELL_RUNIC_SMASH_RIGHT, false);
                            events.ScheduleEvent(EVENT_RUNIC_SMASH_LEFT, 6000);
                            break;
                        case EVENT_RUNIC_SMASH_LEFT:
                            me->CastSpell(me, SPELL_RUNIC_SMASH_LEFT, false);
                            events.ScheduleEvent(EVENT_RUNIC_SMASH_RIGHT, 6000);
                            break;
                        case EVENT_RUNIC_BARRIER:
                            Talk(EMOTE_RUNIC_BARRIER);
                            me->CastSpell(me, SPELL_RUNIC_BARRIER, false);
                            events.ScheduleEvent(EVENT_RUNIC_BARRIER, urand(20000, 30000));
                            break;
                        case EVENT_CHARGE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 40.f, true, 0, -8.f))
                                {
                                    me->getThreatManager().resetAllAggro();
                                    me->AddThreat(target, std::numeric_limits<float>::max());
                                    me->CastSpell(target, SPELL_CHARGE, false);
                                }

                                events.ScheduleEvent(EVENT_CHARGE, urand(7000, 14000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_thorim_ancient_rune_giant : public CreatureScript
{
    public:
        npc_thorim_ancient_rune_giant() : CreatureScript("npc_thorim_ancient_rune_giant") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_RUNE_DETONATION       = 1,
                EVENT_STOMP                 = 2,

                EMOTE_RUNIC_FORTIFICATION   = 1,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_RUNIC_COLOSSUS_DIED)
                {
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                Talk(EMOTE_RUNIC_FORTIFICATION);
                me->CastSpell((Unit*)NULL, 62942, false);
                events.ScheduleEvent(EVENT_RUNE_DETONATION, urand(2500, 5000));
                events.ScheduleEvent(EVENT_STOMP, urand(3500, 7000));
            }

            void JustDied(Unit* /*killer*/)
            {
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->DoAction(ACTION_RUNE_GIANT_DIED);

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
                        case EVENT_RUNE_DETONATION:
                            {
                                if (Unit* victim = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.f, true))
                                    me->CastSpell(victim, 62526, false);

                                events.ScheduleEvent(EVENT_RUNE_DETONATION, urand(4000, 8000));
                            }
                            break;
                        case EVENT_STOMP:
                            me->CastSpell((Unit*)NULL, 62411, false);
                            events.ScheduleEvent(EVENT_STOMP, urand(4000, 8000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_thorim_trap_bunny : public CreatureScript
{
    public:
        npc_thorim_trap_bunny(const char* scriptName, uint32 trapSpell)
            : CreatureScript(scriptName)
            , m_trapSpell(trapSpell)
        { }

    private:
        uint32 m_trapSpell;

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature, m_trapSpell);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature, uint32 trapSpell)
                : ScriptedAI(creature)
                , m_trapSpell(trapSpell)
                , armed(true)
            { }

            enum
            {
                AREA_ARM_TRAP = 4652,
            };

            float m_trapSpell;
            bool armed;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void DoAction(int32 action)
            {
                if (action == AREA_ARM_TRAP)
                    armed = true;
            }

            void MoveInLineOfSight(Unit* who) override
            {
                if (armed && who->GetTypeId() == TYPEID_PLAYER && me->GetExactDist2dSq(who) <= 200.f)
                {
                    armed = false;
                    me->CastSpell((Unit*)NULL, m_trapSpell, false);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, AREA_ARM_TRAP), me->m_Events.CalculateTime(20000));
                }
            }

            void UpdateAI(uint32 diff) { }
        };
};

class npc_thorim_event_bunny : public CreatureScript
{
    public:
        npc_thorim_event_bunny() : CreatureScript("npc_thorim_event_bunny") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , leapData(DATA_INVALID_TARGET)
                , blizzardData(DATA_INVALID_TARGET)
            { }

            uint8 leapData;
            uint8 blizzardData;

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case TYPE_LEAP_TARGET:
                        leapData = data;
                        break;
                    case TYPE_BLIZZARD_TARGET:
                        blizzardData = data;
                        break;
                }
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case TYPE_LEAP_TARGET:
                        return leapData;
                    case TYPE_BLIZZARD_TARGET:
                        return blizzardData;
                }

                return 0;
            }
        };
};

struct thorim_arena_defender_ai : public ScriptedAI
{
    thorim_arena_defender_ai(Creature* creature) : ScriptedAI(creature) { }

    enum
    {
        ACTION_AT_ARENA = 1,
    };

    void InitializeAI()
    {
        ASSERT(me->IsSummon());
        me->SetReactState(REACT_PASSIVE);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
        Reset();
    }

    void IsSummonedBy(Unit* /*summoner*/) override
    {
        me->CastSpell((Unit*)NULL, 61934, false);
        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_ARENA), me->m_Events.CalculateTime(2000));
    }

    void DoAction(int32 action)
    {
        if (action == ACTION_AT_ARENA)
        {
            me->SetHomePosition(*me);
            me->SetReactState(REACT_AGGRESSIVE);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
        }
    }

    bool CanAIAttack(Unit const* target) const override
    {
        return target->GetExactDist2dSq(&ArenaCenter) <= 2000.f;
    }
};

class npc_thorim_dark_rune_champion : public CreatureScript
{
    public:
        npc_thorim_dark_rune_champion() : CreatureScript("npc_thorim_dark_rune_champion") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public thorim_arena_defender_ai
        {
            creature_script_impl(Creature* creature) : thorim_arena_defender_ai(creature) { }

            enum
            {
                EVENT_MORTAL_STRIKE = 1,
                EVENT_CHARGE        = 2,
                EVENT_WHIRLWIND     = 3,

                SPELL_CHARGE        = 32323,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_MORTAL_STRIKE, urand(3500, 7000));
                events.ScheduleEvent(EVENT_WHIRLWIND, urand(7000, 14000));
                events.ScheduleEvent(EVENT_CHARGE, urand(10000, 20000));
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
                        case EVENT_MORTAL_STRIKE:
                            me->CastSpell(me->GetVictim(), 35054 ,false);
                            events.ScheduleEvent(EVENT_MORTAL_STRIKE, urand(3500, 7000));
                            break;
                        case EVENT_CHARGE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 40.f, true, 0, -8.f))
                                {
                                    me->getThreatManager().resetAllAggro();
                                    me->AddThreat(target, std::numeric_limits<float>::max());
                                    me->CastSpell(target, SPELL_CHARGE, false);
                                }

                                events.ScheduleEvent(EVENT_CHARGE, urand(10000, 20000));
                            }
                            break;
                        case EVENT_WHIRLWIND:
                            me->CastSpell(me, 8989, false);
                            events.ScheduleEvent(EVENT_WHIRLWIND, urand(15000, 25000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_thorim_dark_rune_warbringer : public CreatureScript
{
    public:
        npc_thorim_dark_rune_warbringer() : CreatureScript("npc_thorim_dark_rune_warbringer") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public thorim_arena_defender_ai
        {
            creature_script_impl(Creature* creature) : thorim_arena_defender_ai(creature) { }

            enum
            {
                EVENT_RUNIC_STRIKE  = 1,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CastSpell(me, 62320, false);
                me->CastSpell(me, 62398, false);
                events.ScheduleEvent(EVENT_RUNIC_STRIKE, urand(3500, 5000));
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

                if (events.ExecuteEvent() == EVENT_RUNIC_STRIKE)
                {
                    me->CastSpell(me->GetVictim(), 62322, false);
                    events.ScheduleEvent(EVENT_RUNIC_STRIKE, urand(2500, 5000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_thorim_dark_rune_evoker : public CreatureScript
{
    public:
        npc_thorim_dark_rune_evoker() : CreatureScript("npc_thorim_dark_rune_evoker") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public thorim_arena_defender_ai
        {
            creature_script_impl(Creature* creature) : thorim_arena_defender_ai(creature) { }

            enum
            {
                EVENT_RUNIC_LIGHTNING   = 1,
                EVENT_RUNIC_MENDING     = 2,
                EVENT_RUNIC_SHIELD      = 3,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_RUNIC_LIGHTNING, urand(3500, 5000));
                events.ScheduleEvent(EVENT_RUNIC_SHIELD, urand(5000, 10000));
                events.ScheduleEvent(EVENT_RUNIC_MENDING, urand(7000, 14000));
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
                        case EVENT_RUNIC_LIGHTNING:
                            me->CastSpell(me->GetVictim(), 62327, false);
                            events.ScheduleEvent(EVENT_RUNIC_LIGHTNING, urand(3500, 5000));
                            break;
                        case EVENT_RUNIC_MENDING:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f, 1, -62328))
                                    me->CastSpell(target, 62328, false);

                                events.ScheduleEvent(EVENT_RUNIC_MENDING, urand(10000, 15000));
                            }
                            break;
                        case EVENT_RUNIC_SHIELD:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f, 1, -62321))
                                    me->CastSpell(target, 62321, false);

                                events.ScheduleEvent(EVENT_RUNIC_SHIELD, urand(10000, 20000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_thorim_dark_rune_commoner : public CreatureScript
{
    public:
        npc_thorim_dark_rune_commoner() : CreatureScript("npc_thorim_dark_rune_commoner") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public thorim_arena_defender_ai
        {
            creature_script_impl(Creature* creature) : thorim_arena_defender_ai(creature) { }

            enum
            {
                EVENT_LOW_BLOW  = 1,
                EVENT_PUMMEL    = 2,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_LOW_BLOW, urand(3500, 5000));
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
                        case EVENT_LOW_BLOW:
                            me->CastSpell(me->GetVictim(), 62326, false);
                            events.ScheduleEvent(EVENT_LOW_BLOW, urand(2500, 5000));
                            break;
                        case EVENT_PUMMEL:
                            {
                                if (Unit* victim = me->GetVictim())
                                {
                                    if (victim->HasUnitState(UNIT_STATE_CASTING))
                                    {
                                        me->CastSpell(me->GetVictim(), 38313, false);
                                        events.ScheduleEvent(EVENT_PUMMEL, urand(5000, 10000));
                                        return;
                                    }
                                }

                                events.ScheduleEvent(EVENT_PUMMEL, 500);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_thorim_thunder_orb : public CreatureScript
{
    public:
        npc_thorim_thunder_orb() : CreatureScript("npc_thorim_thunder_orb") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , orbType(DATA_THUNDER_ORB_INACTIVE)
            { }

            enum
            {
                ACTION_ACTIVATE_ORB = 1,
            };

            uint32 orbType;

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_THUNDER_ORB)
                    orbType = data;
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == TYPE_THUNDER_ORB)
                    return orbType;

                return 0;
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ORB_CHARGED:
                        me->CastSpell((Unit*)NULL, 63238, false);
                        orbType = DATA_THUNDER_ORB_INACTIVE;
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ACTIVATE_ORB), me->m_Events.CalculateTime(60000));
                        break;
                    case ACTION_ORB_CHARGED_ARENA:
                        me->CastSpell(me, 62186, false);
                        me->CastSpell((Unit*)NULL, 62976, false);
                        orbType = DATA_THUNDER_ORB_INACTIVE;
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ACTIVATE_ORB), me->m_Events.CalculateTime(60000));
                        break;
                    case ACTION_ACTIVATE_ORB:
                        orbType = DATA_THUNDER_ORB_ACTIVE;
                        break;
                }
            }
        };
};

class npc_thorim_dark_rune_spectator : public CreatureScript
{
    public:
        npc_thorim_dark_rune_spectator() : CreatureScript("npc_thorim_dark_rune_spectator") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_PLAY_RANDOM_EMOTE    = 1,
            };

            void InitializeAI()
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PLAY_RANDOM_EMOTE), me->m_Events.CalculateTime(250));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_PLAY_RANDOM_EMOTE:
                        {
                            static const Emote emotes[4] =
                            {
                                EMOTE_ONESHOT_ROAR,
                                EMOTE_ONESHOT_APPLAUD,
                                EMOTE_ONESHOT_ATTACK_UNARMED,
                                EMOTE_ONESHOT_CHEER_NO_SHEATHE
                            };

                            me->HandleEmoteCommand(emotes[urand(0, 3)]);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PLAY_RANDOM_EMOTE), me->m_Events.CalculateTime(urand(2500, 5000)), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_PROCESS_ENCOUNTER_SPECIAL:
                        me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                        me->DespawnOrUnsummon(30000);
                        break;
                }
            }
        };
};

class go_thorim_arena_lever : public GameObjectScript
{
    public:
        go_thorim_arena_lever() : GameObjectScript("go_thorim_arena_lever") { }

    private:
        bool OnGossipHello(Player* /*player*/, GameObject* go)
        {
            if (InstanceScript* instance = go->GetInstanceScript())
                if (Creature* thorim = ObjectAccessor::GetCreature(*go, instance->GetGuidData(BOSS_THORIM)))
                    if (thorim->IsAIEnabled())
                        thorim->AI()->DoAction(ACTION_LEVER_USED);

            go->SetGoState(GO_STATE_ACTIVE);
            go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
            return true;
        }
};

class condition_thorim_leap_selector : public ConditionScript
{
    public:
        condition_thorim_leap_selector() : ConditionScript("condition_thorim_leap_selector") { }

    private:
        bool OnConditionCheck(Condition* condition, ConditionSourceInfo& sourceInfo)
        {
            const Creature* target = sourceInfo.mConditionTargets[0] ? sourceInfo.mConditionTargets[0]->ToCreature() : NULL;
            return target && target->IsAIEnabled() && target->AI()->GetData(TYPE_LEAP_TARGET) == DATA_VALID_TARGET;
        }
};

class condition_thorim_blizzard_selector : public ConditionScript
{
    public:
        condition_thorim_blizzard_selector() : ConditionScript("condition_thorim_blizzard_selector") { }

    private:
        bool OnConditionCheck(Condition* condition, ConditionSourceInfo& sourceInfo)
        {
            const Creature* target = sourceInfo.mConditionTargets[0] ? sourceInfo.mConditionTargets[0]->ToCreature() : NULL;
            return target && target->IsAIEnabled() && target->AI()->GetData(TYPE_BLIZZARD_TARGET) == DATA_VALID_TARGET;
        }
};

class condition_thorim_charge_orb_selector : public ConditionScript
{
    public:
        condition_thorim_charge_orb_selector() : ConditionScript("condition_thorim_charge_orb_selector") { }

    private:
        bool OnConditionCheck(Condition* condition, ConditionSourceInfo& sourceInfo)
        {
            const Creature* target = sourceInfo.mConditionTargets[0] ? sourceInfo.mConditionTargets[0]->ToCreature() : NULL;
            return target && target->IsAIEnabled() && target->AI()->GetData(TYPE_THUNDER_ORB) == DATA_THUNDER_ORB_ACTIVE;
        }
};

class condition_thorim_lightning_pillar_selector : public ConditionScript
{
    public:
        condition_thorim_lightning_pillar_selector() : ConditionScript("condition_thorim_lightning_pillar_selector") { }

    private:
        bool OnConditionCheck(Condition* condition, ConditionSourceInfo& sourceInfo)
        {
            const Creature* target = sourceInfo.mConditionTargets[0] ? sourceInfo.mConditionTargets[0]->ToCreature() : NULL;
            return target && target->IsAIEnabled() && target->AI()->GetData(TYPE_THUNDER_ORB) == DATA_THUNDER_ORB_INACTIVE;
        }
};

class spell_thorim_dummy_inform_ai : public SpellScriptLoader
{
    public:
        spell_thorim_dummy_inform_ai(const char* scriptName, int8 action, SpellEffects effect)
            : SpellScriptLoader(scriptName)
            , m_action(action)
            , m_effect(effect)
        { }

    private:
        int8 m_action;
        SpellEffects m_effect;

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl(int8 action, SpellEffects effect)
                : m_action(action)
                , m_effect(effect)
            { }

        private:
            int8 m_action;
            SpellEffects m_effect;

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(m_action);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, m_effect);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl(m_action, m_effect);
        }
};

class spell_thorim_stormhammer : public SpellScriptLoader
{
    public:
        spell_thorim_stormhammer() : SpellScriptLoader("spell_thorim_stormhammer") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl()
                : target(nullptr)
            { }

        private:
            WorldObject* target;

            class ArenaSelector
            {
                public:
                    ArenaSelector() { };

                    bool operator()(WorldObject* target) const
                    {
                        return target->GetExactDist2dSq(&ArenaCenter) > 2000.f;
                    }
            };

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                targets.remove_if(ArenaSelector());

                if (!targets.empty())
                {
                    target = Trinity::Containers::SelectRandomContainerElement(targets);
                    targets.clear();
                    targets.push_back(target);
                }
            }

            // use the same target for first and second effect
            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets.clear();

                if (target)
                    targets.push_back(target);
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* target = GetHitUnit();
                Unit* caster = GetCaster();

                if (target && caster)
                {
                    target->CastSpell(caster, 64909, false);
                    target->CastSpell((Unit*)NULL, 62470, false);
                }
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_2, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_2, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_thorim_summon_lightning_orb : public SpellScriptLoader
{
    public:
        spell_thorim_summon_lightning_orb() : SpellScriptLoader("spell_thorim_summon_lightning_orb") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellDestination& dest)
            {
                Position const offset = { 0.0f, 0.0f, 3.0f, 0.0f };
                dest.RelocateOffset(offset);
            }

            void Register() override
            {
                OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_script_impl::ModDestHeight, EFFECT_0, TARGET_DEST_CASTER);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_thorim_activate_lightning_orb_periodic : public SpellScriptLoader
{
    public:
        spell_thorim_activate_lightning_orb_periodic() : SpellScriptLoader("spell_thorim_activate_lightning_orb_periodic") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                NPC_THUNDER_ORB = 33378,
            };

            class ActiveThunderOrbCheck
            {
                public:
                    bool operator()(Creature* creature)
                    {
                        return creature->IsAlive() && creature->GetEntry() == NPC_THUNDER_ORB &&
                            creature->IsAIEnabled() && creature->AI()->GetData(TYPE_THUNDER_ORB) == DATA_THUNDER_ORB_ACTIVE;
                    }
            };

            void HandlePeriodic(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                {
                    std::list<Creature*> orbs;
                    ActiveThunderOrbCheck check;
                    Trinity::CreatureListSearcher<ActiveThunderOrbCheck> searcher(target, orbs, check);
                    Trinity::VisitAllNearbyObjects(target, 50.0f, searcher);

                    if (!orbs.empty())
                        if (Creature* orb = Trinity::Containers::SelectRandomContainerElement(orbs))
                            orb->AI()->DoAction(ACTION_ORB_CHARGED_ARENA);
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_thorim_stormhammer_outro : public SpellScriptLoader
{
    public:
        spell_thorim_stormhammer_outro() : SpellScriptLoader("spell_thorim_stormhammer_outro") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* target = GetHitUnit();
                Unit* caster = GetCaster();

                if (target && caster)
                {
                    target->CastSpell((Unit*)NULL, 62470, false);
                    target->CastSpell(caster, 64909, false);
                    target->CastSpell(target, 64778, false);
                }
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

class spell_thorim_lightning_charge : public SpellScriptLoader
{
    public:
        spell_thorim_lightning_charge() : SpellScriptLoader("spell_thorim_lightning_charge") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    caster->CastSpell(caster, 62279, true);
            }

            void OnPlayerHit(SpellEffIndex /*effIndex*/)
            {
                Player* player = GetHitPlayer();
                Unit* caster = GetCaster();
                InstanceScript* instance = caster ? caster->GetInstanceScript() : NULL;

                if (player && caster && caster->IsAIEnabled())
                    caster->GetAI()->SetData(TYPE_DONT_STAND_IN_THE_LIGHTNING, 0);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::OnPlayerHit, EFFECT_1, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_thorim_lightning_orb_charger : public SpellScriptLoader
{
    public:
        spell_thorim_lightning_orb_charger() : SpellScriptLoader("spell_thorim_lightning_orb_charger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    target->SetFacingTo(target->GetAngle(caster));
                    target->CastSpell(caster, 62466, TRIGGERED_IGNORE_CAST_IN_PROGRESS);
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

class achievement_thorim_dont_stand_in_the_lightning : public AchievementCriteriaScript
{
    public:
        achievement_thorim_dont_stand_in_the_lightning() : AchievementCriteriaScript("achievement_thorim_dont_stand_in_the_lightning") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target)
        {
            return target && target->GetAI()->GetData(TYPE_DONT_STAND_IN_THE_LIGHTNING);
        }
};

class achievement_thorim_lose_your_illusion : public AchievementCriteriaScript
{
    public:
        achievement_thorim_lose_your_illusion() : AchievementCriteriaScript("achievement_thorim_lose_your_illusion") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target)
        {
            return target && target->GetAI()->GetData(TYPE_LOSE_YOUR_ILLUSION);
        }
};

void AddSC_boss_thorim()
{
    new boss_thorim();
    new npc_thorim_sif();
    new npc_thorim_dark_rune_acolyte();
    new npc_thorim_dark_rune_acolyte_arena();
    new npc_thorim_jormungar_behemoth();
    new npc_thorim_captured_mercenary_captain();
    new npc_thorim_captured_mercenary_soldier();
    new npc_thorim_iron_honor_guard();
    new npc_thorim_iron_ring_guard();
    new npc_thorim_runic_colossus();
    new npc_thorim_ancient_rune_giant();
    new npc_thorim_trap_bunny("npc_thorim_trap_bunny_a", 62241);
    new npc_thorim_trap_bunny("npc_thorim_trap_bunny_b", 63540);
    new npc_thorim_event_bunny();
    new npc_thorim_dark_rune_champion();
    new npc_thorim_dark_rune_warbringer();
    new npc_thorim_dark_rune_evoker();
    new npc_thorim_dark_rune_commoner();
    new npc_thorim_thunder_orb();
    new npc_thorim_dark_rune_spectator();

    new go_thorim_arena_lever();

    new condition_thorim_leap_selector();
    new condition_thorim_blizzard_selector();
    new condition_thorim_charge_orb_selector();
    new condition_thorim_lightning_pillar_selector();

    new spell_thorim_dummy_inform_ai("spell_thorim_runic_smash_right", ACTION_RUNIC_SMASH_RIGHT, SPELL_EFFECT_DUMMY);
    new spell_thorim_dummy_inform_ai("spell_thorim_runic_smash_left", ACTION_RUNIC_SMASH_LEFT, SPELL_EFFECT_DUMMY);
    new spell_thorim_dummy_inform_ai("spell_thorim_stormhammer_return", ACTION_STORMHAMMER_RETURNED, SPELL_EFFECT_DUMMY);
    new spell_thorim_dummy_inform_ai("spell_thorim_charge_orb", ACTION_ORB_CHARGED, SPELL_EFFECT_APPLY_AURA);
    new spell_thorim_stormhammer();
    new spell_thorim_summon_lightning_orb();
    new spell_thorim_activate_lightning_orb_periodic();
    new spell_thorim_stormhammer_outro();
    new spell_thorim_lightning_orb_charger();
    new spell_thorim_lightning_charge();

    new achievement_thorim_dont_stand_in_the_lightning();
    new achievement_thorim_lose_your_illusion();
}

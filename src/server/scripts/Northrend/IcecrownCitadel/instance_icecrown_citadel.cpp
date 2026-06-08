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
#include "PoolMgr.h"
#include "Transport.h"
#include "TransportMgr.h"
#include "MoveSplineInit.h"
#include "icecrown_citadel.h"

enum EventIds
{
    EVENT_PLAYERS_GUNSHIP_SPAWN     = 22663,
    EVENT_PLAYERS_GUNSHIP_COMBAT    = 22664,
    EVENT_PLAYERS_GUNSHIP_SAURFANG  = 22665,
    EVENT_ENEMY_GUNSHIP_COMBAT      = 22860,
    EVENT_ENEMY_GUNSHIP_DESPAWN     = 22861,
    EVENT_QUAKE                     = 23437,
    EVENT_SECOND_REMORSELESS_WINTER = 23507,
    EVENT_TELEPORT_TO_FROSTMOURNE   = 23617
};

enum Timedevents
{
    EVENT_UPDATE_EXECUTION_TIME             = 1,
    EVENT_QUAKE_SHATTER                     = 2,
    EVENT_REBUILD_PLATFORM                  = 3,
    EVENT_RESPAWN_GUNSHIP                   = 4,
    EVENT_SINDRAGOSAS_WARD_FIRST_WAVE       = 5,
    EVENT_SINDRAGOSAS_WARD_SECOND_WAVE      = 6,
    EVENT_SINDRAGOSAS_WARD_THIRD_WAVE       = 7,
    EVENT_SINDRAGOSAS_WARD_BROODLINGS       = 8,
    EVENT_SINDRAGOSAS_WARD_END              = 9,
    EVENT_OPEN_PUTRICIDE_COLLISION_DOOR     = 10,
    EVENT_OPEN_OOZE_GATE                    = 11,
    EVENT_OPEN_GAS_GATE                     = 12,
    EVENT_SPAWN_INSECT                      = 13,
    EVENT_OPEN_PUTRICIDE_DOOR               = 14
};

DoorData const doorData[] =
{
    {GO_LORD_MARROWGAR_S_ENTRANCE,           DATA_LORD_MARROWGAR,        DOOR_TYPE_ROOM,       BOUNDARY_N   },
    {GO_ICEWALL,                             DATA_LORD_MARROWGAR,        DOOR_TYPE_PASSAGE,    BOUNDARY_NONE},
    {GO_DOODAD_ICECROWN_ICEWALL02,           DATA_LORD_MARROWGAR,        DOOR_TYPE_PASSAGE,    BOUNDARY_NONE},
    {GO_ORATORY_OF_THE_DAMNED_ENTRANCE,      DATA_LADY_DEATHWHISPER,     DOOR_TYPE_ROOM,       BOUNDARY_N   },
    {GO_SAURFANG_S_DOOR,                     DATA_DEATHBRINGER_SAURFANG, DOOR_TYPE_PASSAGE,    BOUNDARY_NONE},
    {GO_ORANGE_PLAGUE_MONSTER_ENTRANCE,      DATA_FESTERGUT,             DOOR_TYPE_ROOM,       BOUNDARY_E   },
    {GO_GREEN_PLAGUE_MONSTER_ENTRANCE,       DATA_ROTFACE,               DOOR_TYPE_ROOM,       BOUNDARY_E   },
    {GO_SCIENTIST_ENTRANCE,                  DATA_PROFESSOR_PUTRICIDE,   DOOR_TYPE_ROOM,       BOUNDARY_E   },
    {GO_CRIMSON_HALL_DOOR,                   DATA_BLOOD_PRINCE_COUNCIL,  DOOR_TYPE_ROOM,       BOUNDARY_S   },
    {GO_BLOOD_ELF_COUNCIL_DOOR,              DATA_BLOOD_PRINCE_COUNCIL,  DOOR_TYPE_PASSAGE,    BOUNDARY_W   },
    {GO_BLOOD_ELF_COUNCIL_DOOR_RIGHT,        DATA_BLOOD_PRINCE_COUNCIL,  DOOR_TYPE_PASSAGE,    BOUNDARY_E   },
    {GO_DOODAD_ICECROWN_BLOODPRINCE_DOOR_01, DATA_BLOOD_QUEEN_LANA_THEL, DOOR_TYPE_ROOM,       BOUNDARY_S   },
    {GO_DOODAD_ICECROWN_GRATE_01,            DATA_BLOOD_QUEEN_LANA_THEL, DOOR_TYPE_PASSAGE,    BOUNDARY_NONE},
    {GO_GREEN_DRAGON_BOSS_ENTRANCE,          DATA_SISTER_SVALNA,         DOOR_TYPE_PASSAGE,    BOUNDARY_S   },
    {GO_GREEN_DRAGON_BOSS_ENTRANCE,          DATA_VALITHRIA_DREAMWALKER, DOOR_TYPE_ROOM,       BOUNDARY_N   },
    {GO_GREEN_DRAGON_BOSS_EXIT,              DATA_VALITHRIA_DREAMWALKER, DOOR_TYPE_PASSAGE,    BOUNDARY_S   },
    {GO_DOODAD_ICECROWN_ROOSTPORTCULLIS_01,  DATA_VALITHRIA_DREAMWALKER, DOOR_TYPE_SPAWN_HOLE, BOUNDARY_N   },
    {GO_DOODAD_ICECROWN_ROOSTPORTCULLIS_02,  DATA_VALITHRIA_DREAMWALKER, DOOR_TYPE_SPAWN_HOLE, BOUNDARY_S   },
    {GO_DOODAD_ICECROWN_ROOSTPORTCULLIS_03,  DATA_VALITHRIA_DREAMWALKER, DOOR_TYPE_SPAWN_HOLE, BOUNDARY_N   },
    {GO_DOODAD_ICECROWN_ROOSTPORTCULLIS_04,  DATA_VALITHRIA_DREAMWALKER, DOOR_TYPE_SPAWN_HOLE, BOUNDARY_S   },
    {GO_SINDRAGOSA_ENTRANCE_DOOR,            DATA_SINDRAGOSA,            DOOR_TYPE_ROOM,       BOUNDARY_S   },
    {GO_SINDRAGOSA_SHORTCUT_ENTRANCE_DOOR,   DATA_SINDRAGOSA,            DOOR_TYPE_PASSAGE,    BOUNDARY_E   },
    {GO_SINDRAGOSA_SHORTCUT_EXIT_DOOR,       DATA_SINDRAGOSA,            DOOR_TYPE_PASSAGE,    BOUNDARY_NONE},
    {GO_ICE_WALL,                            DATA_SINDRAGOSA,            DOOR_TYPE_ROOM,       BOUNDARY_SE  },
    {GO_ICE_WALL,                            DATA_SINDRAGOSA,            DOOR_TYPE_ROOM,       BOUNDARY_SW  },
    {0,                                      0,                          DOOR_TYPE_ROOM,       BOUNDARY_NONE}, // END
};

struct UpperSpireTeleporterEventData
{
    uint32 Entry;
    Position SP;
    Position MP;
} UpperSpireTeleporterEvent[5] =
{
    { NPC_CROK_SCOURGEBANE, Position(4202.4506f, 2769.3679f, 351.2677f, 6.2739f), Position(4263.7167f, 2769.0886f, 349.3861f, 6.2789f) },
    { NPC_CAPTAIN_GRONDEL,  Position(4200.1489f, 2766.4294f, 351.2102f, 6.2789f), Position(4260.9799f, 2759.3112f, 349.1863f, 6.2789f) },
    { NPC_CAPTAIN_RUPERT,   Position(4196.7783f, 2766.4436f, 350.9635f, 6.2789f), Position(4261.4501f, 2763.7983f, 349.2721f, 6.2789f) },
    { NPC_CAPTAIN_BRANDON,  Position(4200.2973f, 2772.4902f, 351.1981f, 6.2789f), Position(4259.8354f, 2779.5517f, 349.1787f, 6.2789f) },
    { NPC_CAPTAIN_ARNATH,   Position(4196.7783f, 2772.5749f, 350.9635f, 6.2789f), Position(4261.6616f, 2774.0104f, 349.2909f, 6.2789f) },
};

Position const UpperSpireTeleporterEventCrokMP = { 4223.4453f, 2769.3950f, 350.9631f, 6.2789f };

class DelayEventMoveToPoint : public BasicEvent
{
    public:
        DelayEventMoveToPoint(Creature* me, Position point, bool despawn = true)
            : m_me(me)
            , MP(point)
            , m_despawn(despawn)
        { }

        bool Execute(uint64 /*currTime*/, uint32 /*diff*/)
        {
            m_me->GetMotionMaster()->MoveSplinePoint(MP, 0.0f, false, false, (Unit*)0, MP.GetOrientation(), false, true);

            if (m_despawn)
                m_me->DespawnOrUnsummon(m_me->GetSplineDuration() + 500);

            return true;
        }

    private:
        Creature* m_me;
        Position MP;
        bool m_despawn;
};

class DelayEventCrokFaceAndTalk : public BasicEvent
{
    public:
        DelayEventCrokFaceAndTalk(Creature* npc)
            : crok(npc)
        { }

        bool Execute(uint64 /*currTime*/, uint32 /*diff*/)
        {
            crok->SetFacingTo(3.1276f);
            crok->AI()->Talk(9);
            return true;
        }

    private:
        Creature* crok;
};

struct RampartOfSkullsData
{
    uint32 Entry;
    Position SP;
};

RampartOfSkullsData RampartOfSkulls[2][25] =
{
    {
        { NPC_KORKRON_PRIMALIST,        Position(-557.0779f, 2194.5168f, 199.9695f, 1.9876f) },
        { NPC_KORKRON_INVOKER,          Position(-576.1546f, 2194.1665f, 199.9695f, 1.3454f) },
        { NPC_KORKRON_VANQUISHER,       Position(-566.2670f, 2202.9799f, 199.9695f, 1.6863f) },

        { NPC_SKYBREAKER_PROTECTOR,     Position(-566.9763f, 2217.8425f, 199.9696f, 4.7837f) },
        { NPC_SKYBREAKER_ASSASSIN,      Position(-573.3164f, 2218.7480f, 199.9695f, 4.9744f) },
        { NPC_SKYBREAKER_DREADBLADE,    Position(-559.7033f, 2219.2973f, 199.9695f, 4.5028f) },
        { NPC_SKYBREAKER_VICAR,         Position(-574.9459f, 2229.2375f, 199.9695f, 4.5995f) },
        { NPC_SKYBREAKER_MARKSMAN,      Position(-565.8893f, 2228.5605f, 199.9695f, 4.5995f) },
        { NPC_SKYBREAKER_HIEROPHANT,    Position(-557.3656f, 2228.4096f, 199.9695f, 4.5995f) },

        { NPC_KORKRON_DEFENDER,         Position(-535.3829f, 2127.1835f, 199.9702f, 2.1965f) },
        { NPC_KORKRON_STALKER,          Position(-530.0531f, 2127.8103f, 199.9702f, 2.1962f) },
        { NPC_KORKRON_NECROLYTE,        Position(-544.5972f, 2115.0781f, 199.9702f, 1.6884f) },
        { NPC_KORKRON_ORACLE,           Position(-539.2142f, 2120.7556f, 199.9702f, 2.0196f) },

        { NPC_SKYBREAKER_VINDICATOR,    Position(-542.4068f, 2134.9558f, 199.9701f, 5.4156f) },
        { NPC_SKYBREAKER_DREADBLADE,    Position(-548.5103f, 2132.2990f, 199.9701f, 5.4758f) },
        { NPC_SKYBREAKER_LUMINARY,      Position(-535.4077f, 2139.1396f, 199.9701f, 4.8737f) },
        { NPC_SKYBREAKER_SUMMONER,      Position(-539.8113f, 2144.4533f, 199.9701f, 5.1752f) },
        { NPC_SKYBREAKER_SORCERER_,     Position(-546.4562f, 2141.2329f, 199.9701f, 5.3709f) },
        { NPC_SKYBREAKER_VICAR,         Position(-552.6202f, 2137.0603f, 199.9701f, 5.4793f) },

        { NPC_SKYBREAKER_VICAR,         Position(-533.2379f, 2314.3200f, 202.3130f, 2.4783f) },
        { NPC_SKYBREAKER_SUMMONER,      Position(-542.9946f, 2304.6000f, 199.9697f, 6.1812f) },
        { NPC_SKYBREAKER_HIEROPHANT,    Position(-539.7649f, 2296.1936f, 199.9697f, 0.8263f) },
        { NPC_SKYBREAKER_PROTECTOR,     Position(-533.8280f, 2290.0773f, 199.9697f, 0.9869f) },
        { NPC_SKYBREAKER_LUMINARY,      Position(-527.3980f, 2284.8992f, 200.0529f, 1.3962f) },
        { NPC_SKYBREAKER_MARKSMAN,      Position(-513.0495f, 2312.9716f, 199.9696f, 3.7458f) }
    },
    {
        { NPC_SKYBREAKER_VINDICATOR,    Position(-566.6760f, 2219.4824f, 199.9696f, 4.7887f) },
        { NPC_SKYBREAKER_SORCERER_,     Position(-581.9310f, 2223.4755f, 199.9696f, 5.0411f) },
        { NPC_SKYBREAKER_HIEROPHANT,    Position(-555.6815f, 2227.9958f, 199.9696f, 4.5324f) },

        { NPC_KORKRON_TEMPLAR,          Position(-580.3247f, 2197.8432f, 199.9697f, 1.3666f) },
        { NPC_KORKRON_SNIPER,           Position(-571.1214f, 2193.8764f, 199.9697f, 1.4871f) },
        { NPC_KORKRON_REAVER,           Position(-567.5399f, 2200.1618f, 199.9697f, 1.5222f) },
        { NPC_KORKRON_DEFENDER,         Position(-562.9984f, 2201.1567f, 199.9969f, 1.7712f) },
        { NPC_KORKRON_PRIMALIST,        Position(-554.8679f, 2194.8500f, 200.0529f, 2.6529f) },
        { NPC_KORKRON_STALKER,          Position(-574.3464f, 2203.1379f, 199.9696f, 1.1691f) },

        { NPC_SKYBREAKER_PROTECTOR,     Position(-541.8681f, 2288.0214f, 199.9695f, 4.1867f) },
        { NPC_SKYBREAKER_LUMINARY,      Position(-544.3007f, 2296.7717f, 199.9695f, 4.1867f) },
        { NPC_SKYBREAKER_SUMMONER,      Position(-532.5385f, 2288.5732f, 199.9695f, 4.1867f) },
        { NPC_SKYBREAKER_ASSASSIN,      Position(-532.0669f, 2300.3383f, 199.9696f, 4.1867f) },

        { NPC_KORKRON_VANQUISHER,       Position(-547.0412f, 2280.5163f, 199.9695f, 0.8644f) },
        { NPC_KORKRON_REAVER,           Position(-552.8877f, 2281.1255f, 199.9695f, 0.9698f) },
        { NPC_KORKRON_TEMPLAR,          Position(-542.0989f, 2269.1340f, 199.9695f, 1.0719f) },
        { NPC_KORKRON_NECROLYTE,        Position(-548.3322f, 2271.2373f, 199.9695f, 1.0193f) },
        { NPC_KORKRON_INVOKER,          Position(-553.7407f, 2275.4416f, 199.9695f, 1.0193f) },
        { NPC_KORKRON_ORACLE,           Position(-560.1278f, 2281.5959f, 199.9695f, 1.0193f) },

        { NPC_KORKRON_TEMPLAR,          Position(-521.3404f, 2117.0361f, 199.0696f, 2.8223f) },
        { NPC_KORKRON_SNIPER,           Position(-533.4470f, 2138.8200f, 199.9700f, 4.0816f) },
        { NPC_KORKRON_DEFENDER,         Position(-541.7233f, 2134.3840f, 199.9697f, 5.2468f) },
        { NPC_KORKRON_ORACLE,           Position(-549.9851f, 2129.9855f, 199.9697f, 5.6552f) },
        { NPC_KORKRON_NECROLYTE,        Position(-553.7758f, 2121.3115f, 199.9697f, 6.0833f) },
        { NPC_KORKRON_INVOKER,          Position(-544.3651f, 2110.4938f, 199.9697f, 1.1753f) }
    }
};

Position const SpireFrostwyrmSP[2] =
{
    { -524.1679f, 2306.6206f, 199.9695f, 3.2036f },
    { -535.8593f, 2120.1530f, 199.9697f, 0.8219f }
};

Position const RopeBeamStalkersSP[2][3] =
{
    {
        { -524.2810f, 2290.9699f, 200.0529f, 3.7524f },
        { -549.4515f, 2300.0495f, 200.0529f, 0.6075f },
        { -522.2080f, 2320.9299f, 200.0529f, 1.0995f }
    },
    {
        { -511.6376f, 2117.1196f, 200.0529f, 3.7416f },
        { -522.5779f, 2101.0632f, 200.0529f, 2.1309f },
        { -525.8146f, 2135.2026f, 202.0529f, 3.6841f }
    }
};

Position const GunshipFrostwyrmPositions[4] =
{
    { -321.9392f, 2103.5888f, 246.8846f, 3.4272f }, // Horde SP
    { -333.9116f, 2323.3920f, 257.0862f, 3.0358f }, // Alliance SP
    { -437.2095f, 2078.9028f, 191.2541f, 3.2011f }, // Horde MP
    { -436.8634f, 2344.9431f, 191.2543f, 3.1010f }  // Alliance MP
};

struct WeeklyQuest
{
    uint32 creatureEntry;
    uint32 questId[2];  // 10 and 25 man versions
};

WeeklyQuest const WeeklyQuestData[WeeklyNPCs] =
{
    { NPC_INFILTRATOR_MINCHAR,         { QUEST_DEPROGRAMMING_10,                 QUEST_DEPROGRAMMING_25                 }}, // Deprogramming
    { NPC_KOR_KRON_LIEUTENANT,         { QUEST_SECURING_THE_RAMPARTS_10,         QUEST_SECURING_THE_RAMPARTS_25         }}, // Securing the Ramparts
    { NPC_ALCHEMIST_ADRIANNA,          { QUEST_RESIDUE_RENDEZVOUS_10,            QUEST_RESIDUE_RENDEZVOUS_25            }}, // Residue Rendezvous
    { NPC_ALRIN_THE_AGILE,             { QUEST_BLOOD_QUICKENING_10,              QUEST_BLOOD_QUICKENING_25              }}, // Blood Quickening
    { NPC_VALITHRIA_DREAMWALKER_QUEST, { QUEST_RESPITE_FOR_A_TORNMENTED_SOUL_10, QUEST_RESPITE_FOR_A_TORNMENTED_SOUL_25 }}  // Respite for a Tormented Soul
};

uint32 const SindragosasWardNerubars[8] =
{
    NPC_NERUBAR_CHAMPION,
    NPC_NERUBAR_WEBWEAVER,
    NPC_NERUBAR_CHAMPION,
    NPC_NERUBAR_WEBWEAVER,
    NPC_NERUBAR_CHAMPION,
    NPC_NERUBAR_WEBWEAVER,
    NPC_NERUBAR_CHAMPION,
    NPC_NERUBAR_WEBWEAVER
};

uint32 const SindragosasWardFrostwardens[6] =
{
    NPC_FROSTWARDEN_WARRIOR,
    NPC_FROSTWARDEN_WARRIOR,
    NPC_FROSTWARDEN_SORCERESS,
    NPC_FROSTWARDEN_WARRIOR,
    NPC_FROSTWARDEN_WARRIOR,
    NPC_FROSTWARDEN_SORCERESS
};

Position const SindragosasWardNerubarSP[8] =
{
    { 4148.9030f, 2470.6820f, 259.5183f, 0.5102f },
    { 4165.9970f, 2452.2690f, 259.5183f, 1.1475f },
    { 4198.8798f, 2449.0324f, 259.5183f, 2.0306f },
    { 4213.1982f, 2468.5751f, 259.5183f, 2.6378f },
    { 4212.7426f, 2500.8435f, 259.5183f, 3.6765f },
    { 4195.9350f, 2517.4543f, 259.5183f, 4.1532f },
    { 4166.2661f, 2512.5559f, 259.5183f, 5.3114f },
    { 4151.8544f, 2499.4072f, 259.5183f, 5.7709f }
};

Position const SindragosasWardFrostardensSP[6] =
{
    { 4177.3920f, 2554.8486f, 211.0328f, 4.6761f },
    { 4185.1010f, 2554.5693f, 211.0328f, 4.6761f },
    { 4181.8852f, 2561.0732f, 211.0328f, 4.6761f },
    { 4186.8417f, 2412.6491f, 211.0325f, 1.5767f },
    { 4177.8315f, 2412.8703f, 211.0328f, 1.5767f },
    { 4181.3681f, 2406.7253f, 211.0325f, 1.5767f }
};

Position const FrostHallCenter = { 4181.279785f, 2483.649902f, 211.031998f, 0.0f};

Position const PutricideTrap = { 4356.7416f, 3115.4577f, 374.7683f, 1.5583f };

class DelayEventAttack : public BasicEvent
{
public:
    DelayEventAttack(Creature* me) : m_me(me) { }

    bool Execute(uint64 /*currTime*/, uint32 /*diff*/)
    {
        m_me->AI()->DoZoneInCombat();
        return true;
    }

private:
    Creature* m_me;
};

class DelayEventMoveToCenter : public BasicEvent
{
public:
    DelayEventMoveToCenter(Creature* me) : m_me(me) { }

    bool Execute(uint64 /*currTime*/, uint32 /*diff*/)
    {
        m_me->SetHover(false);
        m_me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
        m_me->GetMotionMaster()->MoveSplinePoint(FrostHallCenter, 6.0f);
        m_me->m_Events.AddEvent(new DelayEventAttack(m_me), m_me->m_Events.CalculateTime(m_me->GetSplineDuration()));
        return true;
    }

private:
    Creature* m_me;
};

// NPCs spawned at Light's Hammer on Lich King dead
Position const JainaSpawnPos    = { -48.65278f, 2211.026f, 27.98586f, 3.124139f };

Position const MuradinSpawnPos  = { -47.34549f, 2208.087f, 27.98586f, 3.106686f };

Position const UtherSpawnPos    = { -26.58507f, 2211.524f, 30.19898f, 3.124139f };

Position const SylvanasSpawnPos = { -41.45833f, 2222.891f, 27.98586f, 3.647738f };

class instance_icecrown_citadel : public InstanceMapScript
{
    public:
        instance_icecrown_citadel() : InstanceMapScript(ICCScriptName, 631) { }

    private:
        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_script_impl(map);
        }

        struct instance_script_impl : public InstanceScript
        {
            instance_script_impl(InstanceMap* map) : InstanceScript(map) { }

            EventMap events;
            ObjectGuid LordMarrowgarGUID;
            ObjectGuid LadyDeathwisperElevatorGUID;
            ObjectGuid GunshipGUID;
            ObjectGuid EnemyGunshipGUID;
            ObjectGuid GunshipArmoryGUID;
            ObjectGuid DeathbringerSaurfangGUID;
            ObjectGuid DeathbringerSaurfangDoorGUID;
            ObjectGuid DeathbringerSaurfangEventGUID;   // Muradin Bronzebeard or High Overlord Saurfang
            ObjectGuid DeathbringersCacheGUID;
            ObjectGuid TeleporterLichKingGUID;
            ObjectGuid TeleporterUpperSpireGUID;
            ObjectGuid TeleporterLightsHammerGUID;
            ObjectGuid TeleporterRampartsGUID;
            ObjectGuid TeleporterDeathBringerGUID;
            ObjectGuid TeleporterOratoryGUID;
            ObjectGuid TeleporterSindragosaGUID;
            ObjectGuid PlagueSigilGUID;
            ObjectGuid BloodwingSigilGUID;
            ObjectGuid FrostwingSigilGUID;
            ObjectGuid PutricideValveGUIDs[2];
            ObjectGuid PutricidePipeGUIDs[2];
            ObjectGuid PutricideGateGUIDs[2];
            ObjectGuid PutricideCollisionGUID;
            ObjectGuid PutricideScientistDoorGUID;
            ObjectGuid PutricideTrapGUID;
            ObjectGuid FestergutGUID;
            ObjectGuid RotfaceGUID;
            ObjectGuid ProfessorPutricideGUID;
            ObjectGuid PutricideTableGUID;
            ObjectGuid BloodCouncilGUIDs[3];
            ObjectGuid BloodCouncilControllerGUID;
            ObjectGuid BloodQueenLanaThelGUID;
            ObjectGuid CrokScourgebaneGUID;
            ObjectGuid CrokCaptainGUIDs[4];
            ObjectGuid SisterSvalnaGUID;
            ObjectGuid ValithriaDreamwalkerGUID;
            ObjectGuid ValithriaLichKingGUID;
            ObjectGuid ValithriaTriggerGUID;
            ObjectGuid SindragosasWardGUID;
            ObjectGuid SindragosasRoomDoorGUID;
            ObjectGuid SindragosaGUID;
            ObjectGuid SpinestalkerGUID;
            ObjectGuid RimefangGUID;
            ObjectGuid TheLichKingTeleportGUID;
            ObjectGuid TheLichKingGUID;
            ObjectGuid HighlordTirionFordringGUID;
            ObjectGuid TerenasMenethilGUID;
            ObjectGuid ArthasPlatformGUID;
            ObjectGuid ArthasPrecipiceGUID;
            ObjectGuid FrozenThroneEdgeGUID;
            ObjectGuid FrozenThroneWindGUID;
            ObjectGuid FrozenThroneWarningGUID;
            ObjectGuid FrozenBolvarGUID;
            ObjectGuid PillarsChainedGUID;
            ObjectGuid PillarsUnchainedGUID;
            ObjectGuid RottingFrostGiantGUID;
            ObjectGuid MincharBQGUID;
            GuidList SindragosasWardEventGUIDs;
            GuidList PutricideInsectsGUIDs;
            std::map<uint32, ObjectGuid> weeklyQuestGiversMap;
            uint32 ColdflameJetsState;
            uint32 UpperSpireTeleporterActiveState;
            std::set<uint32> FrostwyrmGUIDs;
            std::set<uint32> SpinestalkerTrash;
            std::set<uint32> RimefangTrash;
            uint32 BloodQuickeningState;
            uint32 HeroicAttempts;
            uint16 BloodQuickeningMinutes;
            uint32 weeklyQuestIndex;
            uint32 weeklyQuestId;
            uint32 weeklyNPCId;
            uint32 marrowgarDeathTime;
            uint8 sindragosasWardEventState;
            uint8 PutricideEntranceDoorState;
            bool IsBonedEligible;
            bool IsOozeDanceEligible;
            bool IsNauseaEligible;
            bool IsOrbWhispererEligible;
            bool IsCouncileIntroDone;
            bool KingBuffApplied;
            bool RampartOfSkullsEventStarted;
            bool GunshipFrostwyrmSpawned;

            void Initialize() override
            {
                SetHeaders(DataHeader);
                SetBossNumber(EncounterCount);
                LoadDoorData(doorData);

                HeroicAttempts = MaxHeroicAttempts;
                IsBonedEligible = true;
                IsOozeDanceEligible = true;
                IsNauseaEligible = true;
                IsOrbWhispererEligible = true;
                IsCouncileIntroDone = false;
                KingBuffApplied = true;
                ColdflameJetsState = NOT_STARTED;
                UpperSpireTeleporterActiveState = NOT_STARTED;
                BloodQuickeningState = SPECIAL;
                BloodQuickeningMinutes = 0;

                weeklyQuestIndex = 0;
                weeklyQuestId = 0;
                weeklyNPCId = 0;
                marrowgarDeathTime = 0;

                PutricideEntranceDoorState = NOT_STARTED;
                sindragosasWardEventState = NOT_STARTED;
                RampartOfSkullsEventStarted = false;
                GunshipFrostwyrmSpawned = false;
            }

            void SetRandomWeekly()
            {
                weeklyQuestIndex = urand(0, 4);
                weeklyQuestId = WeeklyQuestData[weeklyQuestIndex].questId[instance->Is25ManRaid() ? 1 : 0];
                weeklyNPCId = WeeklyQuestData[weeklyQuestIndex].creatureEntry;

                Map::PlayerList const &PlayerList = instance->GetPlayers();

                if (!PlayerList.isEmpty())
                {
                    for (Map::PlayerList::const_iterator i = PlayerList.begin(); i != PlayerList.end(); ++i)
                    {
                        if (Player* player = i->GetSource())
                        {
                            for (uint8 i = 0; i < 5; i++)
                            {
                                for (uint8 j = 0; j < 2; j++)
                                {
                                    if (player->hasQuest(WeeklyQuestData[i].questId[j]))
                                        player->RemoveActiveQuest(WeeklyQuestData[i].questId[j]);
                                }
                            }
                        }
                    }
                }

                if (weeklyQuestGiversMap.find(weeklyNPCId) == weeklyQuestGiversMap.end())
                    return;

                if (weeklyQuestId != QUEST_BLOOD_QUICKENING_10 &&
                    weeklyQuestId != QUEST_BLOOD_QUICKENING_25)
                    BloodQuickeningState = SPECIAL;
                else
                {

                }

                switch (weeklyQuestId) 
                {
                    case QUEST_BLOOD_QUICKENING_10:
                    case QUEST_BLOOD_QUICKENING_25:
                        if (Creature* minchar = instance->GetCreature(MincharBQGUID))
                            minchar->SetPhaseMask(1, true);

                        BloodQuickeningState = NOT_STARTED;
                        break;
                    case QUEST_SECURING_THE_RAMPARTS_10:
                    case QUEST_SECURING_THE_RAMPARTS_25:
                        if (Creature* giant = instance->GetCreature(RottingFrostGiantGUID))
                            giant->SetPhaseMask(1, true);
                        break;
                }

                if (Creature* npc = instance->GetCreature(weeklyQuestGiversMap[weeklyNPCId]))
                {
                    if (QuestRelations* CreatureQuestMap = sObjectMgr->GetCreatureQuestRelationMap())
                        CreatureQuestMap->insert(QuestRelations::value_type(weeklyNPCId, weeklyQuestId));

                    npc->SetPhaseMask(1, true);
                    npc->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER | UNIT_NPC_FLAG_GOSSIP);
                }
            }

            void StartRampartOfSkullsEvent()
            {
                RampartOfSkullsEventStarted = true;

                uint8 index = GetOwnerTeam() == HORDE ? 0 : 1;

                for (uint8 i = 0; i < 25; i++)
                {
                    if (Creature* summoned = instance->SummonCreature(RampartOfSkulls[index][i].Entry, RampartOfSkulls[index][i].SP))
                    {
                        if (summoned->IsAIEnabled())
                        {
                            switch (i)
                            {
                                case 0:
                                    summoned->AI()->SetData(index, 1);  // Leader of the first group
                                    break;
                                case 1:
                                    summoned->AI()->SetData(index, 3);  // Mage that plants the battle standard
                                    break;
                                case 9:
                                    summoned->AI()->SetData(index, 2);  // Leader of the second group
                                    break;
                            }
                        }
                    }
                }

                if (Creature* frostwyrm = instance->SummonCreature(NPC_SPIRE_FROSTWYRM, SpireFrostwyrmSP[index]))
                {
                    for (uint8 i = 0; i < 3; i++)
                    {
                        if (Creature* ropeStalker = instance->SummonCreature(NPC_ROPE_STALKER, RopeBeamStalkersSP[index][i]))
                            ropeStalker->CastSpell(frostwyrm, 63413);
                    }
                }

                SaveToDB();
            }

            // A function to help reduce the number of lines for teleporter management.
            void SetTeleporterState(GameObject* go, bool usable)
            {
                if (usable)
                {
                    go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    go->SetGoState(GO_STATE_ACTIVE);
                }
                else
                {
                    go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    go->SetGoState(GO_STATE_READY);
                }
            }

            void FillInitialWorldStates(WorldPacket& data) override
            {
                data << uint32(WORLDSTATE_SHOW_TIMER)         << uint32(BloodQuickeningState == IN_PROGRESS);
                data << uint32(WORLDSTATE_EXECUTION_TIME)     << uint32(BloodQuickeningMinutes);
                data << uint32(WORLDSTATE_SHOW_ATTEMPTS)      << uint32(instance->IsHeroic());
                data << uint32(WORLDSTATE_ATTEMPTS_REMAINING) << uint32(HeroicAttempts);
                data << uint32(WORLDSTATE_ATTEMPTS_MAX)       << uint32(MaxHeroicAttempts);
            }

            void OnPlayerEnter(Player* player) override
            {
                if (KingBuffApplied)
                    player->CastSpell(player, GetOwnerTeam() == ALLIANCE ? 73828 : 73822, true);

                if (GetBossState(DATA_LADY_DEATHWHISPER) == DONE && GetBossState(DATA_ICECROWN_GUNSHIP_BATTLE) != DONE)
                    SpawnGunship();

                if (GetBossState(DATA_LORD_MARROWGAR) == DONE)
                {
                    uint32 questId = 0;

                    for (uint8 i = 0; i < WeeklyNPCs; i++)
                    {
                        questId = WeeklyQuestData[i].questId[instance->Is25ManRaid() ? 1 : 0];

                        if (player->hasQuest(questId) && (questId != weeklyQuestId || player->GetQuestTime(questId) < marrowgarDeathTime))
                            player->RemoveActiveQuest(questId);
                    }
                }
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_INFILTRATOR_MINCHAR:
                    case NPC_ALCHEMIST_ADRIANNA:
                    case NPC_ALRIN_THE_AGILE:
                    case NPC_VALITHRIA_DREAMWALKER_QUEST:
                    case NPC_KOR_KRON_LIEUTENANT:
                    case NPC_SKYBREAKER_LIEUTENANT:
                        {
                            if (creature->GetEntry() != weeklyNPCId || GetBossState(DATA_LORD_MARROWGAR) != DONE)
                                creature->SetPhaseMask(2, true);
                            else if (QuestRelations* CreatureQuestMap = sObjectMgr->GetCreatureQuestRelationMap())
                                CreatureQuestMap->insert(QuestRelations::value_type(weeklyNPCId, weeklyQuestId));

                            weeklyQuestGiversMap[creature->GetEntry()] = creature->GetGUID();
                        }
                        break;
                    case NPC_ROTTING_FROST_GIANT_10:
                    case NPC_ROTTING_FROST_GIANT_25:
                        if (weeklyQuestId != QUEST_SECURING_THE_RAMPARTS_10 && weeklyQuestId != QUEST_SECURING_THE_RAMPARTS_25)
                            creature->SetPhaseMask(2, true);

                        RottingFrostGiantGUID = creature->GetGUID();
                        break;
                    case NPC_INFILTRATOR_MINCHAR_BQ:
                        if (weeklyQuestId != QUEST_BLOOD_QUICKENING_10 && weeklyQuestId != QUEST_BLOOD_QUICKENING_25)
                            creature->SetPhaseMask(2, true);

                        MincharBQGUID = creature->GetGUID();
                        break;
                    case NPC_LORD_MARROWGAR:
                        LordMarrowgarGUID = creature->GetGUID();
                        break;
                    case NPC_DEATHBRINGER_SAURFANG:
                        DeathbringerSaurfangGUID = creature->GetGUID();
                        break;
                    case NPC_SE_HIGH_OVERLORD_SAURFANG:
                    case NPC_SE_MURADIN_BRONZEBEARD:
                        {
                            if (creature->GetUInt32Value(UNIT_NPC_FLAGS))
                                DeathbringerSaurfangEventGUID = creature->GetGUID();
                        }
                        break;
                    case NPC_FESTERGUT:
                        FestergutGUID = creature->GetGUID();
                        break;
                    case NPC_ROTFACE:
                        RotfaceGUID = creature->GetGUID();
                        break;
                    case NPC_PROFESSOR_PUTRICIDE:
                        ProfessorPutricideGUID = creature->GetGUID();
                        break;
                    case NPC_PRINCE_KELESETH:
                        BloodCouncilGUIDs[0] = creature->GetGUID();
                        break;
                    case NPC_PRINCE_TALDARAM:
                        BloodCouncilGUIDs[1] = creature->GetGUID();
                        break;
                    case NPC_PRINCE_VALANAR:
                        BloodCouncilGUIDs[2] = creature->GetGUID();
                        break;
                    case NPC_BLOOD_ORB_CONTROLLER:
                        BloodCouncilControllerGUID = creature->GetGUID();
                        break;
                    case NPC_BLOOD_QUEEN_LANA_THEL:
                        BloodQueenLanaThelGUID = creature->GetGUID();
                        break;
                    case NPC_CROK_SCOURGEBANE:
                        CrokScourgebaneGUID = creature->GetGUID();
                        break;
                    // we can only do this because there are no gaps in their entries
                    case NPC_CAPTAIN_ARNATH:
                    case NPC_CAPTAIN_BRANDON:
                    case NPC_CAPTAIN_GRONDEL:
                    case NPC_CAPTAIN_RUPERT:
                        CrokCaptainGUIDs[creature->GetEntry()-NPC_CAPTAIN_ARNATH] = creature->GetGUID();
                        break;
                    case NPC_SISTER_SVALNA:
                        SisterSvalnaGUID = creature->GetGUID();
                        break;
                    case NPC_VALITHRIA_DREAMWALKER:
                        ValithriaDreamwalkerGUID = creature->GetGUID();
                        break;
                    case NPC_THE_LICH_KING_VALITHRIA:
                        ValithriaLichKingGUID = creature->GetGUID();
                        break;
                    case NPC_GREEN_DRAGON_COMBAT_TRIGGER:
                        ValithriaTriggerGUID = creature->GetGUID();
                        break;
                    case NPC_SINDRAGOSA:
                        SindragosaGUID = creature->GetGUID();
                        break;
                    case NPC_SPINESTALKER:
                        SpinestalkerGUID = creature->GetGUID();
                        break;
                    case NPC_RIMEFANG:
                        RimefangGUID = creature->GetGUID();
                        break;
                    case NPC_INVISIBLE_STALKER:
                        {
                            // Teleporter visual at center
                            if (creature->GetExactDist2d(4357.052f, 2769.421f) < 10.0f)
                                creature->CastSpell(creature, SPELL_ARTHAS_TELEPORTER_CEREMONY, false);
                        }
                        break;
                    case NPC_THE_LICH_KING:
                        TheLichKingGUID = creature->GetGUID();
                        break;
                    case NPC_HIGHLORD_TIRION_FORDRING_LK:
                        HighlordTirionFordringGUID = creature->GetGUID();
                        break;
                    case NPC_TERENAS_MENETHIL_FROSTMOURNE:
                    case NPC_TERENAS_MENETHIL_FROSTMOURNE_2:
                    case NPC_TERENAS_MENETHIL_FROSTMOURNE_H:
                        TerenasMenethilGUID = creature->GetGUID();
                        break;
                    case NPC_WICKED_SPIRIT:
                        // Remove corpse as soon as it dies (and respawn 10 seconds later)
                        creature->SetCorpseDelay(0);
                        creature->SetReactState(REACT_PASSIVE);
                        break;
                    case NPC_SINDRAGOSAS_WARD:
                        SindragosasWardGUID = creature->GetGUID();
                        break;
                }
            }

            void OnCreatureRemove(Creature* creature) override
            {
                if (creature->GetEntry() == NPC_SINDRAGOSA)
                    SindragosaGUID.Clear();
            }

            // Weekly quest spawn prevention
            uint32 GetCreatureEntry(ObjectGuid::LowType /*guidLow*/, CreatureData const* data) override
            {
                uint32 entry = data->id;

                switch (entry)
                {
                    case NPC_KOR_KRON_GENERAL:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                                return NPC_ALLIANCE_COMMANDER;
                        }
                        break;
                    case NPC_KOR_KRON_LIEUTENANT:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                                return NPC_SKYBREAKER_LIEUTENANT;
                        }
                        break;
                    case NPC_TORTUNOK:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                                return NPC_ALANA_MOONSTRIKE;
                        }
                        break;
                    case NPC_GERARDO_THE_SUAVE:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                                return NPC_TALAN_MOONSTRIKE;
                        }
                        break;
                    case NPC_UVLUS_BANEFIRE:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                                return NPC_MALFUS_GRIMFROST;
                        }
                        break;
                    case NPC_IKFIRUS_THE_VILE:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                                return NPC_YILI;
                        }
                        break;
                    case NPC_VOL_GUK:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                                return NPC_JEDEBIA;
                        }
                        break;
                    case NPC_HARAGG_THE_UNSEEN:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                                return NPC_NIBY_THE_ALMIGHTY;
                        }
                        break;
                    case NPC_GARROSH_HELLSCREAM:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                                return NPC_KING_VARIAN_WRYNN;
                        }
                        break;
                    case NPC_SE_HIGH_OVERLORD_SAURFANG:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                                return NPC_SE_MURADIN_BRONZEBEARD;
                        }
                        break;
                    case NPC_SE_KOR_KRON_REAVER:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                                return NPC_SE_SKYBREAKER_MARINE;
                        }
                        break;
                    case NPC_HORDE_GUNSHIP_CANNON:
                    case NPC_ORGRIMS_HAMMER_CREW:
                    case NPC_SKY_REAVER_KORM_BLACKSCAR:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                                return 0;
                        }
                        break;
                    case NPC_ALLIANCE_GUNSHIP_CANNON:
                    case NPC_SKYBREAKER_DECKHAND:
                    case NPC_HIGH_CAPTAIN_JUSTIN_BARTLETT:
                        {
                            if (GetOwnerTeam() == HORDE)
                                return 0;
                        }
                        break;
                    case NPC_ZAFOD_BOOMBOX:
                        {
                            if (GameObjectTemplate const* go = sObjectMgr->GetGameObjectTemplate(GO_THE_SKYBREAKER_A))
                                if ((GetOwnerTeam() == ALLIANCE && data->mapid == go->moTransport.mapID) ||
                                    (GetOwnerTeam() == HORDE && data->mapid != go->moTransport.mapID))
                                    return entry;

                            return 0;
                        }
                    case NPC_IGB_MURADIN_BRONZEBEARD:
                        {
                            if ((GetOwnerTeam() == ALLIANCE && data->posX > 10.0f) ||
                                (GetOwnerTeam() == HORDE && data->posX < 10.0f))
                                return entry;

                            return 0;
                        }
                }

                return entry;
            }

            uint32 GetGameObjectEntry(ObjectGuid::LowType /*guidLow*/, uint32 entry) override
            {
                switch (entry)
                {
                    case GO_GUNSHIP_ARMORY_H_10N:
                    case GO_GUNSHIP_ARMORY_H_25N:
                    case GO_GUNSHIP_ARMORY_H_10H:
                    case GO_GUNSHIP_ARMORY_H_25H:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                                return 0;
                        }
                        break;
                    case GO_GUNSHIP_ARMORY_A_10N:
                    case GO_GUNSHIP_ARMORY_A_25N:
                    case GO_GUNSHIP_ARMORY_A_10H:
                    case GO_GUNSHIP_ARMORY_A_25H:
                        {
                            if (GetOwnerTeam() == HORDE)
                                return 0;
                        }
                        break;
                }

                return entry;
            }

            bool CanSpawnMOTransport(uint32 entry) override
            {
                return false;
            }

            void OnUnitDeath(Unit* unit) override
            {
                Creature* creature = unit->ToCreature();

                if (!creature)
                    return;

                switch (creature->GetEntry())
                {
                    case NPC_YMIRJAR_BATTLE_MAIDEN:
                    case NPC_YMIRJAR_DEATHBRINGER:
                    case NPC_YMIRJAR_FROSTBINDER:
                    case NPC_YMIRJAR_HUNTRESS:
                    case NPC_YMIRJAR_WARLORD:
                        {
                            if (Creature* crok = instance->GetCreature(CrokScourgebaneGUID))
                                crok->AI()->SetGUID(creature->GetGUID(), ACTION_VRYKUL_DEATH);
                        }
                        break;
                    case NPC_FROSTWING_WHELP:
                        {
                            if (FrostwyrmGUIDs.empty())
                                return;

                            if (creature->AI()->GetData(1/*DATA_FROSTWYRM_OWNER*/) == DATA_SPINESTALKER)
                            {
                                SpinestalkerTrash.erase(creature->GetSpawnId());

                                if (SpinestalkerTrash.empty())
                                    if (Creature* spinestalk = instance->GetCreature(SpinestalkerGUID))
                                        spinestalk->AI()->DoAction(ACTION_START_FROSTWYRM);
                            }
                            else
                            {
                                RimefangTrash.erase(creature->GetSpawnId());

                                if (RimefangTrash.empty())
                                    if (Creature* spinestalk = instance->GetCreature(RimefangGUID))
                                        spinestalk->AI()->DoAction(ACTION_START_FROSTWYRM);
                            }
                        }
                        break;
                    case NPC_RIMEFANG:
                    case NPC_SPINESTALKER:
                        {
                            if (instance->IsHeroic() && !HeroicAttempts)
                                return;

                            if (GetBossState(DATA_SINDRAGOSA) == DONE)
                                return;

                            FrostwyrmGUIDs.erase(creature->GetSpawnId());

                            if (FrostwyrmGUIDs.empty())
                            {
                                instance->LoadGrid(SindragosaSpawnPos.GetPositionX(), SindragosaSpawnPos.GetPositionY());

                                if (Creature* boss = instance->SummonCreature(NPC_SINDRAGOSA, SindragosaSpawnPos))
                                    boss->AI()->DoAction(ACTION_START_FROSTWYRM);
                            }
                        }
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_DOODAD_ICECROWN_ICEWALL02:
                    case GO_ICEWALL:
                    case GO_LORD_MARROWGAR_S_ENTRANCE:
                    case GO_ORATORY_OF_THE_DAMNED_ENTRANCE:
                    case GO_ORANGE_PLAGUE_MONSTER_ENTRANCE:
                    case GO_GREEN_PLAGUE_MONSTER_ENTRANCE:
                    case GO_CRIMSON_HALL_DOOR:
                    case GO_BLOOD_ELF_COUNCIL_DOOR:
                    case GO_BLOOD_ELF_COUNCIL_DOOR_RIGHT:
                    case GO_DOODAD_ICECROWN_BLOODPRINCE_DOOR_01:
                    case GO_DOODAD_ICECROWN_GRATE_01:
                    case GO_GREEN_DRAGON_BOSS_ENTRANCE:
                    case GO_GREEN_DRAGON_BOSS_EXIT:
                    case GO_DOODAD_ICECROWN_ROOSTPORTCULLIS_02:
                    case GO_DOODAD_ICECROWN_ROOSTPORTCULLIS_03:
                    case GO_SINDRAGOSA_SHORTCUT_ENTRANCE_DOOR:
                    case GO_SINDRAGOSA_SHORTCUT_EXIT_DOOR:
                    case GO_ICE_WALL:
                        AddDoor(go, true);
                        break;
                    case GO_SINDRAGOSA_ENTRANCE_DOOR:
                        AddDoor(go, true);
                        SindragosasRoomDoorGUID = go->GetGUID();
                        break;
                    // these 2 gates are functional only on 25man modes
                    case GO_DOODAD_ICECROWN_ROOSTPORTCULLIS_01:
                    case GO_DOODAD_ICECROWN_ROOSTPORTCULLIS_04:
                        {
                            if (instance->Is25ManRaid())
                                AddDoor(go, true);
                        }
                        break;
                    case GO_LADY_DEATHWHISPER_ELEVATOR:
                        {
                            LadyDeathwisperElevatorGUID = go->GetGUID();

                            if (GetBossState(DATA_LADY_DEATHWHISPER) == DONE)
                            {
                                if (SimpleTransport* elevator = go->ToSimpleTransport())
                                {
                                    //TODO: Fix needed
                                    //elevator->SetAutoMoving(true);
                                    //elevator->EnableMoving();
                                }
                            }
                        }
                        break;
                    case GO_THE_SKYBREAKER_H:
                    case GO_ORGRIMS_HAMMER_A:
                        EnemyGunshipGUID = go->GetGUID();
                        break;
                    case GO_GUNSHIP_ARMORY_H_10N:
                    case GO_GUNSHIP_ARMORY_H_25N:
                    case GO_GUNSHIP_ARMORY_H_10H:
                    case GO_GUNSHIP_ARMORY_H_25H:
                    case GO_GUNSHIP_ARMORY_A_10N:
                    case GO_GUNSHIP_ARMORY_A_25N:
                    case GO_GUNSHIP_ARMORY_A_10H:
                    case GO_GUNSHIP_ARMORY_A_25H:
                        GunshipArmoryGUID = go->GetGUID();
                        break;
                    case GO_SAURFANG_S_DOOR:
                        DeathbringerSaurfangDoorGUID = go->GetGUID();
                        AddDoor(go, true);
                        break;
                    case GO_DEATHBRINGER_S_CACHE_10N:
                    case GO_DEATHBRINGER_S_CACHE_25N:
                    case GO_DEATHBRINGER_S_CACHE_10H:
                    case GO_DEATHBRINGER_S_CACHE_25H:
                        DeathbringersCacheGUID = go->GetGUID();
                        break;
                    case GO_SCOURGE_TRANSPORTER_LICHKING:
                        {
                            TeleporterLichKingGUID = go->GetGUID();

                            if (GetBossState(DATA_PROFESSOR_PUTRICIDE) == DONE && GetBossState(DATA_BLOOD_QUEEN_LANA_THEL) == DONE && GetBossState(DATA_SINDRAGOSA) == DONE)
                                go->SetGoState(GO_STATE_ACTIVE);
                        }
                        break;
                    case GO_SCOURGE_TRANSPORTER_UPPERSPIRE:
                        {
                            TeleporterUpperSpireGUID = go->GetGUID();

                            if (GetBossState(DATA_DEATHBRINGER_SAURFANG) != DONE || GetData(DATA_UPPERSPIRE_TELE_ACT) != DONE)
                                SetTeleporterState(go, false);
                            else
                                SetTeleporterState(go, true);
                        }
                        break;
                    case GO_SCOURGE_TRANSPORTER_LIGHTSHAMMER:
                        TeleporterLightsHammerGUID = go->GetGUID();
                        SetTeleporterState(go, GetBossState(DATA_LORD_MARROWGAR) == DONE);
                        break;
                    case GO_SCOURGE_TRANSPORTER_RAMPART:
                        TeleporterRampartsGUID = go->GetGUID();
                        SetTeleporterState(go, GetBossState(DATA_LADY_DEATHWHISPER) == DONE);
                        break;
                    case GO_SCOURGE_TRANSPORTER_DEATHBRINGER:
                        TeleporterDeathBringerGUID = go->GetGUID();
                        SetTeleporterState(go, GetBossState(DATA_ICECROWN_GUNSHIP_BATTLE) == DONE);
                        break;
                    case GO_SCOURGE_TRANSPORTER_ORATORY:
                        TeleporterOratoryGUID = go->GetGUID();
                        SetTeleporterState(go, GetBossState(DATA_LORD_MARROWGAR) == DONE);
                        break;
                    case GO_SCOURGE_TRANSPORTER_SINDRAGOSA:
                        TeleporterSindragosaGUID = go->GetGUID();
                        SetTeleporterState(go, GetBossState(DATA_VALITHRIA_DREAMWALKER) == DONE);
                        break;
                    case GO_PLAGUE_SIGIL:
                        {
                            PlagueSigilGUID = go->GetGUID();

                            if (GetBossState(DATA_PROFESSOR_PUTRICIDE) == DONE)
                                HandleGameObject(PlagueSigilGUID, false, go);
                        }
                        break;
                    case GO_BLOODWING_SIGIL:
                        {
                            BloodwingSigilGUID = go->GetGUID();

                            if (GetBossState(DATA_BLOOD_QUEEN_LANA_THEL) == DONE)
                                HandleGameObject(BloodwingSigilGUID, false, go);
                        }
                        break;
                    case GO_SIGIL_OF_THE_FROSTWING:
                        {
                            FrostwingSigilGUID = go->GetGUID();

                            if (GetBossState(DATA_SINDRAGOSA) == DONE)
                                HandleGameObject(FrostwingSigilGUID, false, go);
                        }
                        break;
                    case GO_SCIENTIST_AIRLOCK_DOOR_COLLISION:
                        {
                            PutricideCollisionGUID = go->GetGUID();

                            if (GetBossState(DATA_FESTERGUT) == DONE && GetBossState(DATA_ROTFACE) == DONE)
                                HandleGameObject(PutricideCollisionGUID, true, go);
                        }
                        break;
                    case GO_SCIENTIST_AIRLOCK_DOOR_ORANGE:
                        {
                            PutricideGateGUIDs[0] = go->GetGUID();

                            if (GetBossState(DATA_FESTERGUT) == DONE && GetBossState(DATA_ROTFACE) == DONE)
                                go->SetGoState(GO_STATE_ACTIVE_ALTERNATIVE);
                            else if (GetBossState(DATA_FESTERGUT) == DONE)
                                HandleGameObject(PutricideGateGUIDs[1], false, go);
                        }
                        break;
                    case GO_SCIENTIST_AIRLOCK_DOOR_GREEN:
                        {
                            PutricideGateGUIDs[1] = go->GetGUID();

                            if (GetBossState(DATA_ROTFACE) == DONE && GetBossState(DATA_FESTERGUT) == DONE)
                                go->SetGoState(GO_STATE_ACTIVE_ALTERNATIVE);
                            else if (GetBossState(DATA_ROTFACE) == DONE)
                                HandleGameObject(PutricideGateGUIDs[1], false, go);
                        }
                        break;
                    case GO_SCIENTIST_ENTRANCE:
                        {
                            if (PutricideEntranceDoorState == DONE)
                                HandleGameObject(ObjectGuid::Empty, true, go);

                            PutricideScientistDoorGUID = go->GetGUID();
                        }
                        break;
                    case GO_DOODAD_ICECROWN_ORANGETUBES02:
                        {
                            PutricidePipeGUIDs[0] = go->GetGUID();

                            if (GetBossState(DATA_FESTERGUT) == DONE)
                                HandleGameObject(PutricidePipeGUIDs[0], true, go);
                        }
                        break;
                    case GO_DOODAD_ICECROWN_GREENTUBES02:
                        {
                            PutricidePipeGUIDs[1] = go->GetGUID();

                            if (GetBossState(DATA_ROTFACE) == DONE)
                                HandleGameObject(PutricidePipeGUIDs[1], true, go);
                        }
                        break;
                    case GO_GAS_RELEASE_VALVE:
                        PutricideValveGUIDs[0] = go->GetGUID();
                        break;
                    case GO_OOZE_RELEASE_VALVE:
                        PutricideValveGUIDs[1] = go->GetGUID();
                        break;
                    case GO_DRINK_ME:
                        PutricideTableGUID = go->GetGUID();
                        break;
                    case GO_CACHE_OF_THE_DREAMWALKER_10N:
                    case GO_CACHE_OF_THE_DREAMWALKER_25N:
                    case GO_CACHE_OF_THE_DREAMWALKER_10H:
                    case GO_CACHE_OF_THE_DREAMWALKER_25H:
                        {
                            if (Creature* valithria = instance->GetCreature(ValithriaDreamwalkerGUID))
                                go->SetLootRecipient(valithria->GetLootRecipient());

                            go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED | GO_FLAG_NOT_SELECTABLE | GO_FLAG_NODESPAWN);
                        }
                        break;
                    case GO_ARTHAS_PLATFORM:
                        // this enables movement at The Frozen Throne, when printed this value is 0.000000f
                        // however, when represented as integer client will accept only this value
                        go->SetUInt32Value(GAMEOBJECT_PARENTROTATION, 5535469);
                        ArthasPlatformGUID = go->GetGUID();
                        break;
                    case GO_ARTHAS_PRECIPICE:
                        go->SetUInt32Value(GAMEOBJECT_PARENTROTATION, 4178312);
                        ArthasPrecipiceGUID = go->GetGUID();
                        break;
                    case GO_DOODAD_ICECROWN_THRONEFROSTYEDGE01:
                        FrozenThroneEdgeGUID = go->GetGUID();
                        break;
                    case GO_DOODAD_ICECROWN_THRONEFROSTYWIND01:
                        FrozenThroneWindGUID = go->GetGUID();
                        break;
                    case GO_DOODAD_ICECROWN_SNOWEDGEWARNING01:
                        FrozenThroneWarningGUID = go->GetGUID();
                        break;
                    case GO_FROZEN_LAVAMAN:
                        {
                            FrozenBolvarGUID = go->GetGUID();

                            if (GetBossState(DATA_THE_LICH_KING) == DONE)
                                go->SetRespawnTime(7 * DAY);
                        }
                        break;
                    case GO_LAVAMAN_PILLARS_CHAINED:
                        {
                            PillarsChainedGUID = go->GetGUID();

                            if (GetBossState(DATA_THE_LICH_KING) == DONE)
                                go->SetRespawnTime(7 * DAY);
                        }
                        break;
                    case GO_LAVAMAN_PILLARS_UNCHAINED:
                        {
                            PillarsUnchainedGUID = go->GetGUID();

                            if (GetBossState(DATA_THE_LICH_KING) == DONE)
                                go->SetRespawnTime(7 * DAY);
                        }
                        break;
                }
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_DOODAD_ICECROWN_ICEWALL02:
                    case GO_ICEWALL:
                    case GO_LORD_MARROWGAR_S_ENTRANCE:
                    case GO_ORATORY_OF_THE_DAMNED_ENTRANCE:
                    case GO_SAURFANG_S_DOOR:
                    case GO_ORANGE_PLAGUE_MONSTER_ENTRANCE:
                    case GO_GREEN_PLAGUE_MONSTER_ENTRANCE:
                    case GO_SCIENTIST_ENTRANCE:
                    case GO_CRIMSON_HALL_DOOR:
                    case GO_BLOOD_ELF_COUNCIL_DOOR:
                    case GO_BLOOD_ELF_COUNCIL_DOOR_RIGHT:
                    case GO_DOODAD_ICECROWN_BLOODPRINCE_DOOR_01:
                    case GO_DOODAD_ICECROWN_GRATE_01:
                    case GO_GREEN_DRAGON_BOSS_ENTRANCE:
                    case GO_GREEN_DRAGON_BOSS_EXIT:
                    case GO_DOODAD_ICECROWN_ROOSTPORTCULLIS_01:
                    case GO_DOODAD_ICECROWN_ROOSTPORTCULLIS_02:
                    case GO_DOODAD_ICECROWN_ROOSTPORTCULLIS_03:
                    case GO_DOODAD_ICECROWN_ROOSTPORTCULLIS_04:
                    case GO_SINDRAGOSA_ENTRANCE_DOOR:
                    case GO_SINDRAGOSA_SHORTCUT_ENTRANCE_DOOR:
                    case GO_SINDRAGOSA_SHORTCUT_EXIT_DOOR:
                    case GO_ICE_WALL:
                        AddDoor(go, false);
                        break;
                    case GO_THE_SKYBREAKER_A:
                    case GO_ORGRIMS_HAMMER_H:
                        GunshipGUID.Clear();
                        break;
                }
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_SINDRAGOSA_FROSTWYRMS:
                        return FrostwyrmGUIDs.size();
                    case DATA_SPINESTALKER:
                        return SpinestalkerTrash.size();
                    case DATA_RIMEFANG:
                        return RimefangTrash.size();
                    case DATA_COLDFLAME_JETS:
                        return ColdflameJetsState;
                    case DATA_UPPERSPIRE_TELE_ACT:
                        return UpperSpireTeleporterActiveState;
                    case DATA_BLOOD_QUICKENING_STATE:
                        return BloodQuickeningState;
                    case DATA_HEROIC_ATTEMPTS:
                        return HeroicAttempts;
                    case DATA_COUNCILE_INTRO_DONE:
                        return IsCouncileIntroDone;
                    case DATA_KING_BUFF:
                        return KingBuffApplied;
                }

                return 0;
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_LORD_MARROWGAR:
                        return LordMarrowgarGUID; 
                    case DATA_ICECROWN_GUNSHIP_BATTLE:
                        return GunshipGUID;
                    case DATA_ENEMY_GUNSHIP:
                        return EnemyGunshipGUID;
                    case DATA_DEATHBRINGER_SAURFANG:
                        return DeathbringerSaurfangGUID;
                    case DATA_SAURFANG_EVENT_NPC:
                        return DeathbringerSaurfangEventGUID;
                    case GO_SAURFANG_S_DOOR:
                        return DeathbringerSaurfangDoorGUID;
                    case DATA_FESTERGUT:
                        return FestergutGUID;
                    case DATA_ROTFACE:
                        return RotfaceGUID;
                    case DATA_PROFESSOR_PUTRICIDE:
                        return ProfessorPutricideGUID;
                    case DATA_PUTRICIDE_TABLE:
                        return PutricideTableGUID;
                    case DATA_PRINCE_KELESETH_GUID:
                        return BloodCouncilGUIDs[0];
                    case DATA_PRINCE_TALDARAM_GUID:
                        return BloodCouncilGUIDs[1];
                    case DATA_PRINCE_VALANAR_GUID:
                        return BloodCouncilGUIDs[2];
                    case DATA_BLOOD_PRINCES_CONTROL:
                        return BloodCouncilControllerGUID;
                    case DATA_BLOOD_QUEEN_LANA_THEL:
                        return BloodQueenLanaThelGUID;
                    case DATA_CROK_SCOURGEBANE:
                        return CrokScourgebaneGUID;
                    case DATA_CAPTAIN_ARNATH:
                    case DATA_CAPTAIN_BRANDON:
                    case DATA_CAPTAIN_GRONDEL:
                    case DATA_CAPTAIN_RUPERT:
                        return CrokCaptainGUIDs[type - DATA_CAPTAIN_ARNATH];
                    case DATA_SISTER_SVALNA:
                        return SisterSvalnaGUID;
                    case DATA_VALITHRIA_DREAMWALKER:
                        return ValithriaDreamwalkerGUID;
                    case DATA_VALITHRIA_LICH_KING:
                        return ValithriaLichKingGUID;
                    case DATA_VALITHRIA_TRIGGER:
                        return ValithriaTriggerGUID;
                    case DATA_SINDRAGOSA:
                        return SindragosaGUID;
                    case DATA_SPINESTALKER:
                        return SpinestalkerGUID;
                    case DATA_RIMEFANG:
                        return RimefangGUID;
                    case DATA_THE_LICH_KING:
                        return TheLichKingGUID;
                    case DATA_HIGHLORD_TIRION_FORDRING:
                        return HighlordTirionFordringGUID;
                    case DATA_ARTHAS_PLATFORM:
                        return ArthasPlatformGUID;
                    case DATA_TERENAS_MENETHIL:
                        return TerenasMenethilGUID;
                }

                return ObjectGuid::Empty;
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                    case DATA_LORD_MARROWGAR:
                        {
                            if (state == DONE)
                            {
                                if (!marrowgarDeathTime)
                                {
                                    marrowgarDeathTime = uint32(time(NULL));
                                    SetRandomWeekly();
                                }

                                if (GameObject* teleporter = instance->GetGameObject(TeleporterLightsHammerGUID))
                                    SetTeleporterState(teleporter, true);

                                if (GameObject* teleporter = instance->GetGameObject(TeleporterOratoryGUID))
                                    SetTeleporterState(teleporter, true);
                            }
                        }
                        break;
                    case DATA_LADY_DEATHWHISPER:
                        {
                            if (state == DONE)
                            {
                                if (!RampartOfSkullsEventStarted)
                                    StartRampartOfSkullsEvent();

                                if (GameObject* teleporter = instance->GetGameObject(TeleporterRampartsGUID))
                                    SetTeleporterState(teleporter, true);

                                if (GameObject* go = instance->GetGameObject(LadyDeathwisperElevatorGUID))
                                {
                                    if (SimpleTransport* elevator = go->ToSimpleTransport())
                                    {
                                        //Fix needed
                                        //elevator->SetAutoMoving(true);
                                        //elevator->EnableMoving();
                                    }
                                }

                                SpawnGunship();
                            }
                        }
                        break;
                    case DATA_ICECROWN_GUNSHIP_BATTLE:
                        {
                            if (state == DONE)
                            {
                                if (GameObject* teleporter = instance->GetGameObject(TeleporterDeathBringerGUID))
                                    SetTeleporterState(teleporter, true);

                                if (GameObject* loot = instance->GetGameObject(GunshipArmoryGUID))
                                    loot->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED | GO_FLAG_NOT_SELECTABLE | GO_FLAG_NODESPAWN);
                            }
                            else if (state == FAIL)
                                events.ScheduleEvent(EVENT_RESPAWN_GUNSHIP, 30000);
                        }
                        break;
                    case DATA_DEATHBRINGER_SAURFANG:
                        {
                            switch (state)
                            {
                                case DONE:
                                    {
                                        if (GameObject* loot = instance->GetGameObject(DeathbringersCacheGUID))
                                        {
                                            if (Creature* deathbringer = instance->GetCreature(DeathbringerSaurfangGUID))
                                                loot->SetLootRecipient(deathbringer->GetLootRecipient());

                                            loot->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED | GO_FLAG_NOT_SELECTABLE | GO_FLAG_NODESPAWN);
                                        }

                                        if (GameObject* teleporter = instance->GetGameObject(TeleporterUpperSpireGUID))
                                            SetTeleporterState(teleporter, true);

                                        if (GameObject* teleporter = instance->GetGameObject(TeleporterDeathBringerGUID))
                                            SetTeleporterState(teleporter, true);
                                    }
                                    break;
                                case NOT_STARTED:
                                    {
                                        if (GameObject* teleporter = instance->GetGameObject(TeleporterDeathBringerGUID))
                                            SetTeleporterState(teleporter, true);
                                    }
                                    break;
                                case IN_PROGRESS:
                                    {
                                        if (GameObject* teleporter = instance->GetGameObject(TeleporterDeathBringerGUID))
                                            SetTeleporterState(teleporter, false);
                                    }
                                    break;
                            }
                        }
                        break;
                    case DATA_FESTERGUT:
                        {
                            if (state == DONE)
                            {
                                if (GameObject* go = instance->GetGameObject(PutricideValveGUIDs[0]))
                                    go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                            }
                        }
                        break;
                    case DATA_ROTFACE:
                        {
                            if (state == DONE)
                            {
                                if (GameObject* go = instance->GetGameObject(PutricideValveGUIDs[1]))
                                    go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                            }
                        }
                        break;
                    case DATA_PROFESSOR_PUTRICIDE:
                        {
                            if (PutricideEntranceDoorState == DONE)
                                HandleGameObject(PutricideScientistDoorGUID, state != IN_PROGRESS);

                            HandleGameObject(PlagueSigilGUID, state != DONE);

                            if (state == DONE)
                                CheckLichKingAvailability();

                            if (instance->IsHeroic())
                            {
                                if (state == FAIL && HeroicAttempts)
                                {
                                    --HeroicAttempts;
                                    DoUpdateWorldState(WORLDSTATE_ATTEMPTS_REMAINING, HeroicAttempts);

                                    if (!HeroicAttempts)
                                        if (Creature* putricide = instance->GetCreature(ProfessorPutricideGUID))
                                            putricide->DespawnOrUnsummon();
                                }
                            }
                        }
                        break;
                    case DATA_BLOOD_QUEEN_LANA_THEL:
                        {
                            HandleGameObject(BloodwingSigilGUID, state != DONE);

                            if (state == DONE)
                                CheckLichKingAvailability();

                            if (instance->IsHeroic())
                            {
                                if (state == FAIL && HeroicAttempts)
                                {
                                    --HeroicAttempts;
                                    DoUpdateWorldState(WORLDSTATE_ATTEMPTS_REMAINING, HeroicAttempts);

                                    if (!HeroicAttempts)
                                        if (Creature* bq = instance->GetCreature(BloodQueenLanaThelGUID))
                                            bq->DespawnOrUnsummon();
                                }
                            }
                        }
                        break;
                    case DATA_VALITHRIA_DREAMWALKER:
                        {
                            if (state == DONE)
                            {
                                instance->SummonCreature(NPC_VALITHRIA_DREAMWALKER_QUEST, ValithriaSP);

                                if (GameObject* teleporter = instance->GetGameObject(TeleporterSindragosaGUID))
                                    SetTeleporterState(teleporter, true);
                            }
                        }
                        break;
                    case DATA_SINDRAGOSA:
                        {
                            HandleGameObject(FrostwingSigilGUID, state != DONE);

                            if (state == DONE)
                                CheckLichKingAvailability();

                            if (instance->IsHeroic())
                            {
                                if (state == FAIL && HeroicAttempts)
                                {
                                    --HeroicAttempts;
                                    DoUpdateWorldState(WORLDSTATE_ATTEMPTS_REMAINING, HeroicAttempts);

                                    if (!HeroicAttempts)
                                        if (Creature* sindra = instance->GetCreature(SindragosaGUID))
                                            sindra->DespawnOrUnsummon();
                                }
                            }
                        }
                        break;
                    case DATA_THE_LICH_KING:
                        {
                            // set the platform as active object to dramatically increase visibility range
                            // note: "active" gameobjects do not block grid unloading
                            if (GameObject* precipice = instance->GetGameObject(ArthasPrecipiceGUID))
                                precipice->setActive(state == IN_PROGRESS);

                            if (GameObject* platform = instance->GetGameObject(ArthasPlatformGUID))
                                platform->setActive(state == IN_PROGRESS);

                            if (instance->IsHeroic())
                            {
                                if (state == FAIL && HeroicAttempts)
                                {
                                    --HeroicAttempts;
                                    DoUpdateWorldState(WORLDSTATE_ATTEMPTS_REMAINING, HeroicAttempts);

                                    if (!HeroicAttempts)
                                        if (Creature* theLichKing = instance->GetCreature(TheLichKingGUID))
                                            theLichKing->DespawnOrUnsummon();
                                }
                            }

                            if (state == DONE)
                            {
                                if (GameObject* bolvar = instance->GetGameObject(FrozenBolvarGUID))
                                    bolvar->SetRespawnTime(7 * DAY);

                                if (GameObject* pillars = instance->GetGameObject(PillarsChainedGUID))
                                    pillars->SetRespawnTime(7 * DAY);

                                if (GameObject* pillars = instance->GetGameObject(PillarsUnchainedGUID))
                                    pillars->SetRespawnTime(7 * DAY);

                                instance->SummonCreature(NPC_LADY_JAINA_PROUDMOORE_QUEST, JainaSpawnPos);
                                instance->SummonCreature(NPC_MURADIN_BRONZEBEARD_QUEST, MuradinSpawnPos);
                                instance->SummonCreature(NPC_UTHER_THE_LIGHTBRINGER_QUEST, UtherSpawnPos);
                                instance->SummonCreature(NPC_LADY_SYLVANAS_WINDRUNNER_QUEST, SylvanasSpawnPos);

                                DoGivePlayersQuestCredit(QUEST_THE_LICH_KINGS_LAST_STAND, NPC_LAST_STAND_KILL_CREDIT);
                            }
                        }
                        break;
                 }

                 return true;
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_SPAWN_GUNSHIP_FROSTWYRM:
                        if (!GunshipFrostwyrmSpawned)
                        {
                            GunshipFrostwyrmSpawned = true;

                            if (Creature* frostwyrm = instance->SummonCreature(NPC_SPIRE_FROSTWYRM, GunshipFrostwyrmPositions[GetOwnerTeam() == HORDE ? 0 : 1]))
                            {
                                frostwyrm->GetMotionMaster()->MoveSplinePoint(GunshipFrostwyrmPositions[GetOwnerTeam() == HORDE ? 2 : 3], 14.0f, false, true);
                                frostwyrm->AI()->Talk(0);
                            }

                            SaveToDB();
                        }
                        break;
                    case ACTION_ACTIVATE_OOZE_VALVE:
                        {
                            PutricideEntranceDoorState = SPECIAL;

                            if (GetBossState(DATA_FESTERGUT) == DONE)
                                events.ScheduleEvent(EVENT_OPEN_PUTRICIDE_COLLISION_DOOR, 12000);

                            events.ScheduleEvent(EVENT_OPEN_OOZE_GATE, 8000);
                            HandleGameObject(PutricidePipeGUIDs[1], true);
                        }
                        break;
                    case ACTION_ACTIVATE_GAS_VALVE:
                        {
                            PutricideEntranceDoorState = SPECIAL;

                            if (GetBossState(DATA_ROTFACE) == DONE)
                                events.ScheduleEvent(EVENT_OPEN_PUTRICIDE_COLLISION_DOOR, 12000);

                            events.ScheduleEvent(EVENT_OPEN_GAS_GATE, 8000);
                            HandleGameObject(PutricidePipeGUIDs[0], true);
                        }
                        break;
                    case ACTION_START_INSECTS_EVENT:
                        {
                            if (PutricideEntranceDoorState == SPECIAL)
                            {
                                PutricideEntranceDoorState = IN_PROGRESS;

                                if (GameObject* go = instance->GetGameObject(PutricideGateGUIDs[0]))
                                    go->SetGoState(GO_STATE_READY);

                                if (GameObject* go = instance->GetGameObject(PutricideGateGUIDs[1]))
                                    go->SetGoState(GO_STATE_READY);

                                HandleGameObject(PutricideCollisionGUID, false);

                                if (Creature* trapTrigger = instance->SummonCreature(NPC_PUTRICIDES_TRAP, PutricideTrap))
                                {
                                    PutricideTrapGUID = trapTrigger->GetGUID();
                                    trapTrigger->CastSpell((Unit*)0, SPELL_GIANT_INSECT_SWARM);
                                    trapTrigger->DespawnOrUnsummon(90000);
                                }

                                events.ScheduleEvent(EVENT_SPAWN_INSECT, 2000, 2);
                                events.ScheduleEvent(EVENT_OPEN_PUTRICIDE_DOOR, 90000, 2);
                                SaveToDB();
                            }
                        }
                        break;
                    case ACTION_START_SINDRAGOSAS_WARD_EVENT:
                        {
                            if (sindragosasWardEventState == NOT_STARTED)
                            {
                                sindragosasWardEventState = IN_PROGRESS;
                                HandleGameObject(SindragosasRoomDoorGUID, false);

                                if (Creature* ward = instance->GetCreature(SindragosasWardGUID))
                                    ward->AI()->Talk(0);

                                events.ScheduleEvent(EVENT_SINDRAGOSAS_WARD_BROODLINGS, 5000, 1);
                                events.ScheduleEvent(EVENT_SINDRAGOSAS_WARD_FIRST_WAVE, 1000, 1);
                                events.ScheduleEvent(EVENT_SINDRAGOSAS_WARD_SECOND_WAVE, 60000, 1);
                                events.ScheduleEvent(EVENT_SINDRAGOSAS_WARD_THIRD_WAVE, 120000, 1);
                                events.ScheduleEvent(EVENT_SINDRAGOSAS_WARD_END, 160000, 1);

                                SaveToDB();
                            }
                        }
                        break;
                }
            }

            void SpawnGunship()
            {
                if (!GunshipGUID)
                {
                    SetBossState(DATA_ICECROWN_GUNSHIP_BATTLE, NOT_STARTED);
                    uint32 gunshipEntry = GetOwnerTeam() == HORDE ? GO_ORGRIMS_HAMMER_H : GO_THE_SKYBREAKER_A;

                    if (MOTransport* gunship = sTransportMgr->CreateMOTransport(gunshipEntry, 0, instance))
                        GunshipGUID = gunship->GetGUID();
                }
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case DATA_BONED_ACHIEVEMENT:
                        IsBonedEligible = data ? true : false;
                        break;
                    case DATA_OOZE_DANCE_ACHIEVEMENT:
                        IsOozeDanceEligible = data ? true : false;
                        break;
                    case DATA_NAUSEA_ACHIEVEMENT:
                        IsNauseaEligible = data ? true : false;
                        break;
                    case DATA_ORB_WHISPERER_ACHIEVEMENT:
                        IsOrbWhispererEligible = data ? true : false;
                        break;
                    case DATA_COUNCILE_INTRO_DONE:
                        IsCouncileIntroDone = data ? true : false;
                        break;
                    case DATA_SINDRAGOSA_FROSTWYRMS:
                        FrostwyrmGUIDs.insert(data);
                        break;
                    case DATA_SPINESTALKER:
                        SpinestalkerTrash.insert(data);
                        break;
                    case DATA_RIMEFANG:
                        RimefangTrash.insert(data);
                        break;
                    case DATA_COLDFLAME_JETS:
                        {
                            ColdflameJetsState = data;

                            if (ColdflameJetsState == DONE)
                                SaveToDB();
                        }
                        break;
                    case DATA_BLOOD_QUICKENING_STATE:
                        {
                            // Skip if Blood Quickening is not the weekly quest, or if nothing changed.
                            if ((data != NOT_STARTED && BloodQuickeningState == SPECIAL) || BloodQuickeningState == data)
                                break;

                            switch (data)
                            {
                                case IN_PROGRESS:
                                    events.ScheduleEvent(EVENT_UPDATE_EXECUTION_TIME, 60000);
                                    BloodQuickeningMinutes = 30;
                                    DoUpdateWorldState(WORLDSTATE_SHOW_TIMER, 1);
                                    DoUpdateWorldState(WORLDSTATE_EXECUTION_TIME, BloodQuickeningMinutes);
                                    break;
                                case DONE:
                                    events.CancelEvent(EVENT_UPDATE_EXECUTION_TIME);
                                    BloodQuickeningMinutes = 0;
                                    DoUpdateWorldState(WORLDSTATE_SHOW_TIMER, 0);
                                    break;
                            }

                            BloodQuickeningState = data;
                            SaveToDB();
                        }
                        break;
                    case DATA_UPPERSPIRE_TELE_ACT:
                        {
                            if (UpperSpireTeleporterActiveState == data)
                                break;

                            UpperSpireTeleporterActiveState = data;

                            if (UpperSpireTeleporterActiveState == DONE)
                            {
                                StartUpperSpireTransporterEvent();

                                if (GameObject* go = instance->GetGameObject(TeleporterUpperSpireGUID))
                                    SetTeleporterState(go, true);

                                SaveToDB();
                            }
                        }
                        break;
                    case DATA_KING_BUFF:
                        {
                            KingBuffApplied = data ? true : false;

                            if (!KingBuffApplied)
                                DoRemoveAurasDueToSpellOnPlayers(GetOwnerTeam() == ALLIANCE ? 73828 : 73822);
                        }
                        break;
                }
            }

            bool CheckAchievementCriteriaMeet(uint32 criteria_id, Player const* /*source*/, Unit const* /*target*/, uint32 /*miscvalue1*/) override
            {
                switch (criteria_id)
                {
                    case CRITERIA_BONED_10N:
                    case CRITERIA_BONED_25N:
                    case CRITERIA_BONED_10H:
                    case CRITERIA_BONED_25H:
                        return IsBonedEligible;
                    case CRITERIA_DANCES_WITH_OOZES_10N:
                    case CRITERIA_DANCES_WITH_OOZES_25N:
                    case CRITERIA_DANCES_WITH_OOZES_10H:
                    case CRITERIA_DANCES_WITH_OOZES_25H:
                        return IsOozeDanceEligible;
                    case CRITERIA_NAUSEA_10N:
                    case CRITERIA_NAUSEA_25N:
                    case CRITERIA_NAUSEA_10H:
                    case CRITERIA_NAUSEA_25H:
                        return IsNauseaEligible;
                    case CRITERIA_ORB_WHISPERER_10N:
                    case CRITERIA_ORB_WHISPERER_25N:
                    case CRITERIA_ORB_WHISPERER_10H:
                    case CRITERIA_ORB_WHISPERER_25H:
                        return IsOrbWhispererEligible;
                    // Only one criteria for both modes, need to do it like this
                    case CRITERIA_KILL_LANA_THEL_10M:
                    case CRITERIA_ONCE_BITTEN_TWICE_SHY_10N:
                    case CRITERIA_ONCE_BITTEN_TWICE_SHY_10V:
                        return instance->ToInstanceMap()->GetMaxPlayers() == 10;
                    case CRITERIA_KILL_LANA_THEL_25M:
                    case CRITERIA_ONCE_BITTEN_TWICE_SHY_25N:
                    case CRITERIA_ONCE_BITTEN_TWICE_SHY_25V:
                        return instance->ToInstanceMap()->GetMaxPlayers() == 25;
                }

                return false;
            }

            bool CheckRequiredBosses(uint32 bossId, Player const* player = nullptr) const override
            {
                if (_SkipCheckRequiredBosses(player))
                    return true;

                switch (bossId)
                {
                    case DATA_THE_LICH_KING:
                        {
                            if (!CheckPlagueworks(bossId))
                            {
                                DoCastSpellOnPlayers(LIGHT_S_HAMMER_TELEPORT);
                                return false;
                            }

                            if (!CheckCrimsonHalls(bossId))
                            {
                                DoCastSpellOnPlayers(LIGHT_S_HAMMER_TELEPORT);
                                return false;
                            }

                            if (!CheckFrostwingHalls(bossId))
                            {
                                DoCastSpellOnPlayers(LIGHT_S_HAMMER_TELEPORT);
                                return false;
                            }
                        }
                        break;
                    case DATA_SINDRAGOSA:
                    case DATA_VALITHRIA_DREAMWALKER:
                        {
                            if (!CheckFrostwingHalls(bossId))
                            {
                                DoCastSpellOnPlayers(LIGHT_S_HAMMER_TELEPORT);
                                return false;
                            }
                        }
                        break;
                    case DATA_BLOOD_QUEEN_LANA_THEL:
                    case DATA_BLOOD_PRINCE_COUNCIL:
                        {
                            if (!CheckCrimsonHalls(bossId))
                            {
                                DoCastSpellOnPlayers(LIGHT_S_HAMMER_TELEPORT);
                                return false;
                            }
                        }
                        break;
                    case DATA_FESTERGUT:
                    case DATA_ROTFACE:
                    case DATA_PROFESSOR_PUTRICIDE:
                        {
                            if (!CheckPlagueworks(bossId))
                            {
                                DoCastSpellOnPlayers(LIGHT_S_HAMMER_TELEPORT);
                                return false;
                            }
                        }
                        break;
                }

                if (!CheckLowerSpire(bossId))
                {
                    DoCastSpellOnPlayers(LIGHT_S_HAMMER_TELEPORT);
                    return false;
                }

                return true;
            }

            bool CheckPlagueworks(uint32 bossId) const
            {
                switch (bossId)
                {
                    case DATA_THE_LICH_KING:
                        {
                            if (GetBossState(DATA_PROFESSOR_PUTRICIDE) != DONE)
                                return false;
                        }
                        // no break
                    case DATA_PROFESSOR_PUTRICIDE:
                        {
                            if (GetBossState(DATA_FESTERGUT) != DONE || GetBossState(DATA_ROTFACE) != DONE)
                                return false;
                        }
                        break;
                }

                return true;
            }

            bool CheckCrimsonHalls(uint32 bossId) const
            {
                switch (bossId)
                {
                    case DATA_THE_LICH_KING:
                        {
                            if (GetBossState(DATA_BLOOD_QUEEN_LANA_THEL) != DONE)
                                return false;
                        }
                        // no break
                    case DATA_BLOOD_QUEEN_LANA_THEL:
                        {
                            if (GetBossState(DATA_BLOOD_PRINCE_COUNCIL) != DONE)
                                return false;
                        }
                        break;
                }

                return true;
            }

            bool CheckFrostwingHalls(uint32 bossId) const
            {
                switch (bossId)
                {
                    case DATA_THE_LICH_KING:
                        {
                            if (GetBossState(DATA_SINDRAGOSA) != DONE)
                                return false;
                        }
                        // no break
                    case DATA_SINDRAGOSA:
                        {
                            if (GetBossState(DATA_VALITHRIA_DREAMWALKER) != DONE)
                                return false;
                        }
                        break;
                }

                return true;
            }

            bool CheckLowerSpire(uint32 bossId) const
            {
                switch (bossId)
                {
                    case DATA_THE_LICH_KING:
                    case DATA_SINDRAGOSA:
                    case DATA_BLOOD_QUEEN_LANA_THEL:
                    case DATA_PROFESSOR_PUTRICIDE:
                    case DATA_VALITHRIA_DREAMWALKER:
                    case DATA_BLOOD_PRINCE_COUNCIL:
                    case DATA_ROTFACE:
                    case DATA_FESTERGUT:
                        {
                            if (GetBossState(DATA_DEATHBRINGER_SAURFANG) != DONE)
                                return false;
                        }
                        // no break
                    case DATA_DEATHBRINGER_SAURFANG:
                        {
                            if (GetBossState(DATA_ICECROWN_GUNSHIP_BATTLE) != DONE)
                                return false;
                        }
                        // no break
                    case DATA_ICECROWN_GUNSHIP_BATTLE:
                        {
                            if (GetBossState(DATA_LADY_DEATHWHISPER) != DONE)
                                return false;
                        }
                        // no break
                    case DATA_LADY_DEATHWHISPER:
                        {
                            if (GetBossState(DATA_LORD_MARROWGAR) != DONE)
                                return false;
                        }
                        // no break
                    case DATA_LORD_MARROWGAR:
                        break;
                }

                return true;
            }

            void CheckLichKingAvailability()
            {
                if (GetBossState(DATA_PROFESSOR_PUTRICIDE) == DONE && GetBossState(DATA_BLOOD_QUEEN_LANA_THEL) == DONE && GetBossState(DATA_SINDRAGOSA) == DONE)
                {
                    if (GameObject* teleporter = instance->GetGameObject(TheLichKingTeleportGUID))
                    {
                        teleporter->SetGoState(GO_STATE_ACTIVE);

                        std::list<Creature*> stalkers;
                        GetCreatureListWithEntryInGrid(stalkers, teleporter, NPC_INVISIBLE_STALKER, 100.0f);

                        if (stalkers.empty())
                            return;

                        stalkers.sort(Trinity::ObjectDistanceOrderPred(teleporter));
                        stalkers.front()->CastSpell((Unit*)NULL, SPELL_ARTHAS_TELEPORTER_CEREMONY, false);
                        stalkers.pop_front();

                        for (std::list<Creature*>::iterator itr = stalkers.begin(); itr != stalkers.end(); ++itr)
                            (*itr)->AI()->Reset();
                    }
                }
            }

            void WriteSaveDataMore(std::ostringstream& data) override
            {
                data << HeroicAttempts << ' '
                    << ColdflameJetsState << ' '
                    << BloodQuickeningState << ' '
                    << uint32(BloodQuickeningMinutes) << ' '
                    << UpperSpireTeleporterActiveState << ' '
                    << uint32(KingBuffApplied) << ' ' 
                    << marrowgarDeathTime << ' '
                    << weeklyQuestIndex << ' '
                    << uint32(sindragosasWardEventState) << ' '
                    << uint32(PutricideEntranceDoorState) << ' '
                    << uint32(RampartOfSkullsEventStarted) << ' '
                    << uint32(GunshipFrostwyrmSpawned);
            }

            void ReadSaveDataMore(std::istringstream& data) override
            {
                data >> HeroicAttempts;

                uint32 temp = 0;
                data >> temp;

                if (temp == IN_PROGRESS)
                    ColdflameJetsState = NOT_STARTED;
                else
                    ColdflameJetsState = temp ? DONE : NOT_STARTED;

                data >> temp;
                BloodQuickeningState = temp ? DONE : NOT_STARTED;   // DONE means finished (not success/fail)
                data >> BloodQuickeningMinutes;

                data >> temp;
                UpperSpireTeleporterActiveState = temp ? DONE : NOT_STARTED;

                data >> temp;
                KingBuffApplied = bool(temp);

                data >> marrowgarDeathTime;

                data >> weeklyQuestIndex;
                weeklyQuestId = WeeklyQuestData[weeklyQuestIndex].questId[instance->Is25ManRaid() ? 1 : 0];
                weeklyNPCId = WeeklyQuestData[weeklyQuestIndex].creatureEntry;

                if (weeklyQuestId != QUEST_BLOOD_QUICKENING_10 &&
                    weeklyQuestId != QUEST_BLOOD_QUICKENING_25)
                    BloodQuickeningState = SPECIAL;

                data >> temp;
                sindragosasWardEventState = temp == IN_PROGRESS ? NOT_STARTED : temp;

                data >> temp;
                sindragosasWardEventState = temp == IN_PROGRESS ? SPECIAL : temp;

                data >> RampartOfSkullsEventStarted;
                
                data >> GunshipFrostwyrmSpawned;
            }

            void StartUpperSpireTransporterEvent()
            {
                for (uint8 i = 0; i < 5; i++)
                {
                    if (Creature* captain = instance->SummonCreature(UpperSpireTeleporterEvent[i].Entry, UpperSpireTeleporterEvent[i].SP))
                    {
                        switch (captain->GetEntry())
                        {
                            case NPC_CROK_SCOURGEBANE:
                                captain->m_Events.AddEvent(new DelayEventMoveToPoint(captain, UpperSpireTeleporterEventCrokMP, false), captain->m_Events.CalculateTime(3000));
                                captain->m_Events.AddEvent(new DelayEventCrokFaceAndTalk(captain), captain->m_Events.CalculateTime(13000));
                                break;
                            case NPC_CAPTAIN_BRANDON:
                                captain->m_Events.AddEvent(new DelayEventTalkTo(captain, 5, ObjectGuid::Empty, false), captain->m_Events.CalculateTime(3000));
                                break;
                            case NPC_CAPTAIN_RUPERT:
                                captain->m_Events.AddEvent(new DelayEventTalkTo(captain, 5, ObjectGuid::Empty, false), captain->m_Events.CalculateTime(8000));
                                break;
                        }

                        captain->m_Events.AddEvent(new DelayEventMoveToPoint(captain, UpperSpireTeleporterEvent[i].MP), captain->m_Events.CalculateTime(20000));
                    }
                }
            }

            void InitNerubar(Creature* nerubar, Position point)
            {
                nerubar->CastSpell(nerubar, 69887);
                nerubar->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                Movement::MoveSplineInit init(nerubar);
                init.MoveTo(point.GetPositionX(), point.GetPositionY(), 211.03f);
                init.SetFly();
                init.SetParabolic(10.0f, 0);
                init.SetSmooth();
                init.SetVelocity(6.0f);
                init.Launch();
                nerubar->m_Events.AddEvent(new DelayEventMoveToCenter(nerubar), nerubar->m_Events.CalculateTime(nerubar->GetSplineDuration()));
            }

            void Update(uint32 diff) override
            {
                if (PutricideEntranceDoorState == NOT_STARTED && sindragosasWardEventState != IN_PROGRESS && BloodQuickeningState != IN_PROGRESS && GetBossState(DATA_THE_LICH_KING) != IN_PROGRESS && GetBossState(DATA_ICECROWN_GUNSHIP_BATTLE) != FAIL)
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_UPDATE_EXECUTION_TIME:
                            {
                                --BloodQuickeningMinutes;

                                if (BloodQuickeningMinutes)
                                {
                                    events.ScheduleEvent(EVENT_UPDATE_EXECUTION_TIME, 60000);
                                    DoUpdateWorldState(WORLDSTATE_SHOW_TIMER, 1);
                                    DoUpdateWorldState(WORLDSTATE_EXECUTION_TIME, BloodQuickeningMinutes);
                                }
                                else
                                {
                                    BloodQuickeningState = DONE;
                                    DoUpdateWorldState(WORLDSTATE_SHOW_TIMER, 0);

                                    if (Creature* bq = instance->GetCreature(BloodQueenLanaThelGUID))
                                        bq->AI()->DoAction(ACTION_KILL_MINCHAR);
                                }

                                SaveToDB();
                            }
                            break;
                        case EVENT_QUAKE_SHATTER:
                            {
                                if (GameObject* platform = instance->GetGameObject(ArthasPlatformGUID))
                                    platform->SetDestructibleState(GO_DESTRUCTIBLE_DAMAGED);

                                if (GameObject* edge = instance->GetGameObject(FrozenThroneEdgeGUID))
                                    edge->SetGoState(GO_STATE_ACTIVE);

                                if (GameObject* wind = instance->GetGameObject(FrozenThroneWindGUID))
                                    wind->SetGoState(GO_STATE_READY);

                                if (GameObject* warning = instance->GetGameObject(FrozenThroneWarningGUID))
                                    warning->SetGoState(GO_STATE_READY);

                                if (Creature* theLichKing = instance->GetCreature(TheLichKingGUID))
                                    theLichKing->AI()->DoAction(ACTION_RESTORE_LIGHT);
                            }
                            break;
                        case EVENT_REBUILD_PLATFORM:
                            {
                                if (GameObject* platform = instance->GetGameObject(ArthasPlatformGUID))
                                    platform->SetDestructibleState(GO_DESTRUCTIBLE_REBUILDING);

                                if (GameObject* edge = instance->GetGameObject(FrozenThroneEdgeGUID))
                                    edge->SetGoState(GO_STATE_READY);

                                if (GameObject* wind = instance->GetGameObject(FrozenThroneWindGUID))
                                    wind->SetGoState(GO_STATE_ACTIVE);
                            }
                            break;
                        case EVENT_RESPAWN_GUNSHIP:
                            SpawnGunship();
                            break;
                        case EVENT_SINDRAGOSAS_WARD_FIRST_WAVE:
                        case EVENT_SINDRAGOSAS_WARD_THIRD_WAVE:
                            {
                                for (uint8 i = 0; i < 8; i++)
                                {
                                    if (Creature* nerubar = instance->SummonCreature(SindragosasWardNerubars[i], SindragosasWardNerubarSP[i]))
                                    {
                                        SindragosasWardEventGUIDs.push_back(nerubar->GetGUID());
                                        InitNerubar(nerubar, SindragosasWardNerubarSP[i]);
                                    }
                                }
                            }
                            break;
                        case EVENT_SINDRAGOSAS_WARD_SECOND_WAVE:
                            {
                                for (uint8 i = 0; i < 6; i++)
                                {
                                    if (Creature* frostwarden = instance->SummonCreature(SindragosasWardFrostwardens[i], SindragosasWardFrostardensSP[i]))
                                    {
                                        SindragosasWardEventGUIDs.push_back(frostwarden->GetGUID());
                                        frostwarden->GetMotionMaster()->MoveSplinePoint(FrostHallCenter, 0.0f, false);
                                        frostwarden->m_Events.CalculateTime(frostwarden->GetSplineDuration());
                                    }
                                }
                            }
                            break;
                        case EVENT_SINDRAGOSAS_WARD_BROODLINGS:
                            {
                                uint8 index = urand(0, 7);
                                if (Creature* nerubar = instance->SummonCreature(NPC_NERUBAR_BROODLING, SindragosasWardNerubarSP[index]))
                                {
                                    if (!nerubar->SelectNearestTarget(100.0f, true))
                                    {
                                        nerubar->DespawnOrUnsummon();
                                        events.CancelEventGroup(1);
                                        sindragosasWardEventState = NOT_STARTED;
                                        DespawnCreatureContainer(SindragosasWardEventGUIDs);
                                        break;
                                    }

                                    SindragosasWardEventGUIDs.push_back(nerubar->GetGUID());
                                    InitNerubar(nerubar, SindragosasWardNerubarSP[index]);
                                }

                                events.ScheduleEvent(EVENT_SINDRAGOSAS_WARD_BROODLINGS, urand(2000, 4000), 1);
                            }
                            break;
                        case EVENT_SINDRAGOSAS_WARD_END:
                            sindragosasWardEventState = DONE;
                            HandleGameObject(SindragosasRoomDoorGUID, true);
                            events.CancelEvent(EVENT_SINDRAGOSAS_WARD_BROODLINGS);
                            SaveToDB();
                            break;
                        case EVENT_OPEN_GAS_GATE:
                            HandleGameObject(PutricideGateGUIDs[0], false);
                            break;
                        case EVENT_OPEN_OOZE_GATE:
                            HandleGameObject(PutricideGateGUIDs[1], false);
                            break;
                        case EVENT_OPEN_PUTRICIDE_COLLISION_DOOR:
                            {
                                if (GameObject* go = instance->GetGameObject(PutricideGateGUIDs[0]))
                                    go->SetGoState(GO_STATE_ACTIVE_ALTERNATIVE);

                                if (GameObject* go = instance->GetGameObject(PutricideGateGUIDs[1]))
                                    go->SetGoState(GO_STATE_ACTIVE_ALTERNATIVE);

                                HandleGameObject(PutricideCollisionGUID, true);
                            }
                            break;
                        case EVENT_SPAWN_INSECT:
                            {
                                Position SummonPos = { frand(4349.2880f, 4365.8525f), frand(3084.4138f, 3146.8779f) };
                                SummonPos.SetPositionZ(instance->GetWaterOrGroundLevel(SummonPos.GetPositionX(), SummonPos.GetPositionY(), 390.0f) + 15.0f);

                                if (Creature* insect = instance->SummonCreature(NPC_FLESH_EATING_INSECT, SummonPos))
                                {
                                    if (!insect->SelectNearestTarget(100.0f, true))
                                    {
                                        insect->DespawnOrUnsummon();
                                        events.CancelEventGroup(2);
                                        PutricideEntranceDoorState = SPECIAL;
                                        events.ScheduleEvent(EVENT_OPEN_PUTRICIDE_COLLISION_DOOR, 0);
                                        HandleGameObject(PutricideScientistDoorGUID, false);
                                        DespawnCreatureContainer(PutricideInsectsGUIDs);
                                        DespawnCreature(PutricideTrapGUID);
                                        return;
                                    }

                                    PutricideInsectsGUIDs.push_back(insect->GetGUID());
                                    insect->GetMotionMaster()->MoveRandom(10.0f, false);
                                }

                                events.ScheduleEvent(EVENT_SPAWN_INSECT, 800, 2);
                            }
                            break;
                        case EVENT_OPEN_PUTRICIDE_DOOR:
                            events.CancelEvent(EVENT_SPAWN_INSECT);
                            HandleGameObject(PutricideScientistDoorGUID, true);
                            events.ScheduleEvent(EVENT_OPEN_PUTRICIDE_COLLISION_DOOR, 0);
                            PutricideEntranceDoorState = DONE;
                            SaveToDB();
                            break;
                    }
                }
            }

            void ProcessEvent(WorldObject* source, uint32 eventId, WorldObject* /*NPC_KORKRON_INVOKERr*/) override
            {
                switch (eventId)
                {
                    case EVENT_ENEMY_GUNSHIP_DESPAWN:
                        {
                            if (GetBossState(DATA_ICECROWN_GUNSHIP_BATTLE) == DONE)
                                source->AddObjectToRemoveList();
                        }
                        break;
                    case EVENT_ENEMY_GUNSHIP_COMBAT:
                        {
                            if (Creature* captain = source->FindNearestCreature(GetOwnerTeam() == HORDE ? NPC_IGB_HIGH_OVERLORD_SAURFANG : NPC_IGB_MURADIN_BRONZEBEARD, 100.0f))
                                captain->AI()->DoAction(ACTION_ENEMY_GUNSHIP_TALK);
                        }
                        // no break;
                    case EVENT_PLAYERS_GUNSHIP_SPAWN:
                    case EVENT_PLAYERS_GUNSHIP_COMBAT:
                        {
                            if (GameObject* go = source->ToGameObject())
                                if (MOTransport* transport = go->ToMOTransport())
                                    transport->EnableMovement(false);
                        }
                        break;
                    case EVENT_PLAYERS_GUNSHIP_SAURFANG:
                        {
                            if (Creature* captain = source->FindNearestCreature(GetOwnerTeam() == HORDE ? NPC_IGB_HIGH_OVERLORD_SAURFANG : NPC_IGB_MURADIN_BRONZEBEARD, 100.0f))
                                captain->AI()->DoAction(ACTION_EXIT_SHIP);

                            if (GameObject* go = source->ToGameObject())
                                if (MOTransport* transport = go->ToMOTransport())
                                    transport->EnableMovement(false);
                        }
                        break;
                    case EVENT_QUAKE:
                        {
                            if (GameObject* warning = instance->GetGameObject(FrozenThroneWarningGUID))
                                warning->SetGoState(GO_STATE_ACTIVE);

                            events.ScheduleEvent(EVENT_QUAKE_SHATTER, 5000);
                        }
                        break;
                    case EVENT_SECOND_REMORSELESS_WINTER:
                        {
                            if (GameObject* platform = instance->GetGameObject(ArthasPlatformGUID))
                            {
                                platform->SetDestructibleState(GO_DESTRUCTIBLE_DESTROYED);
                                events.ScheduleEvent(EVENT_REBUILD_PLATFORM, 1500);
                            }
                        }
                        break;
                    case EVENT_TELEPORT_TO_FROSTMOURNE: // Harvest Soul (normal mode)
                        {
                            if (Creature* terenas = instance->SummonCreature(NPC_TERENAS_MENETHIL_FROSTMOURNE, TerenasSpawn, NULL, 63000))
                            {
                                terenas->AI()->DoAction(ACTION_FROSTMOURNE_INTRO);
                                std::list<Creature*> triggers;
                                GetCreatureListWithEntryInGrid(triggers, terenas, NPC_WORLD_TRIGGER_INFINITE_AOI, 100.0f);

                                if (!triggers.empty())
                                {
                                    triggers.sort(Trinity::ObjectDistanceOrderPred(terenas, false));
                                    Unit* visual = triggers.front();
                                    visual->CastSpell(visual, SPELL_FROSTMOURNE_TELEPORT_VISUAL, true);
                                }

                                if (Creature* warden = instance->SummonCreature(NPC_SPIRIT_WARDEN, SpiritWardenSpawn, NULL, 63000))
                                {
                                    terenas->AI()->AttackStart(warden);
                                    warden->AddThreat(terenas, 300000.0f);
                                }
                            }
                        }
                        break;
                }
            }
        };
};

void AddSC_instance_icecrown_citadel()
{
    new instance_icecrown_citadel();
}

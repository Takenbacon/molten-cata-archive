/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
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

#include "InstanceScript.h"
#include "old_hillsbrad.h"

#define MAX_ENCOUNTER      7

enum Entries
{
    PRISONER_ENTRY          = 18598,
    THRALL_ENTRY            = 17876,
    TARETHA_ENTRY           = 18887,
    EPOCH_ENTRY             = 18096,
    DRAKE_ENTRY             = 17848,

    QUEST_ENTRY_DIVERSION   = 10283,
    LODGE_QUEST_TRIGGER     = 20155
};

float const firePositions[24][8] =
{
    { 2157.280029f, 234.934006f, 53.848801f, 1.727880f, 0.0f, 0.0f, 0.760406f, 0.649448f },
    { 2178.790039f, 254.287003f, 53.576900f, -1.90241f, 0.0f, 0.0f, 0.814116f, -0.58070f },
    { 2150.409912f, 249.102997f, 53.862400f, -0.76794f, 0.0f, 0.0f, 0.374607f, -0.92718f },
    { 2211.300049f, 246.804001f, 55.412399f, -2.21657f, 0.0f, 0.0f, 0.894934f, -0.44619f },
    { 2119.770020f, 42.0842020f, 53.768600f, 2.670350f, 0.0f, 0.0f, 0.972370f, 0.233445f },
    { 2081.000000f, 64.6540990f, 53.911499f, 2.042040f, 0.0f, 0.0f, 0.852640f, 0.522499f },
    { 2064.899902f, 69.6156010f, 53.665901f, 1.535890f, 0.0f, 0.0f, 0.694658f, 0.719340f },
    { 2070.080078f, 93.2598040f, 54.086201f, -1.55334f, 0.0f, 0.0f, 0.700909f, -0.71325f },
    { 2073.389893f, 142.324997f, 54.463200f, -2.98451f, 0.0f, 0.0f, 0.996917f, -0.07845f },
    { 2055.370117f, 111.925003f, 54.602001f, 2.426010f, 0.0f, 0.0f, 0.936672f, 0.350207f },
    { 2069.830078f, 106.699997f, 54.651798f, 0.959931f, 0.0f, 0.0f, 0.461749f, 0.887011f },
    { 2086.590088f, 52.8431020f, 53.568298f, -1.58825f, 0.0f, 0.0f, 0.713250f, -0.70090f },
    { 2100.100098f, 42.5693020f, 53.575001f, 0.174533f, 0.0f, 0.0f, 0.087156f, 0.996195f },
    { 2228.100098f, 251.399994f, 55.551701f, -0.54105f, 0.0f, 0.0f, 0.267238f, -0.96363f },
    { 2199.600098f, 271.738007f, 53.993099f, 1.309000f, 0.0f, 0.0f, 0.608761f, 0.793353f },
    { 2171.959961f, 262.640991f, 63.322601f, -0.87266f, 0.0f, 0.0f, 0.422618f, -0.90630f },
    { 2176.219971f, 247.951004f, 53.929401f, 0.593412f, 0.0f, 0.0f, 0.292372f, 0.956305f },
    { 2070.189941f, 80.9964980f, 64.342102f, 1.099560f, 0.0f, 0.0f, 0.522499f, 0.852640f },
    { 2079.689941f, 74.5419010f, 53.705799f, -0.15708f, 0.0f, 0.0f, 0.078459f, -0.99691f },
    { 2069.070068f, 124.391998f, 54.444000f, -0.06981f, 0.0f, 0.0f, 0.034899f, -0.99939f },
    { 2118.760010f, 51.5616990f, 53.840801f, 1.431170f, 0.0f, 0.0f, 0.656059f, 0.754710f },
    { 2100.350098f, 59.5064010f, 53.408100f, -0.20944f, 0.0f, 0.0f, 0.104528f, -0.99452f },
    { 2202.689941f, 256.725006f, 62.772301f, -1.88496f, 0.0f, 0.0f, 0.809017f, -0.58778f },
    { 2195.580078f, 257.778015f, 54.059898f, -2.25148f, 0.0f, 0.0f, 0.902585f, -0.43051f }
};

class instance_old_hillsbrad : public InstanceMapScript
{
public:
    instance_old_hillsbrad() : InstanceMapScript("instance_old_hillsbrad", 560) { }

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_old_hillsbrad_InstanceMapScript(map);
    }

    struct instance_old_hillsbrad_InstanceMapScript : public InstanceScript
    {
        instance_old_hillsbrad_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            memset(&m_auiEncounter, 0, sizeof(m_auiEncounter));
            SetBossNumber(EncounterCount);

            mThrallEventCount = 0;
        }

        uint32 m_auiEncounter[MAX_ENCOUNTER];
        uint32 mThrallEventCount;

        ObjectGuid ThrallGUID;
        ObjectGuid TarethaGUID;
        ObjectGuid EpochGUID;
        GuidVector prisonerGUIDs;

        void InitializeAfterLoad() override
        {
            if (GetData(TYPE_THRALL_EVENT) == DONE || GetData(TYPE_THRALL_EVENT) == FAIL)
                return;

            if (GetData(TYPE_THRALL_PART3) == DONE)
                instance->SummonCreature(THRALL_ENTRY, posCheckpoints[3]);
            else if (GetData(TYPE_THRALL_PART2) == DONE)
                instance->SummonCreature(THRALL_ENTRY, posCheckpoints[2]);
            else if (GetData(TYPE_THRALL_PART1) == DONE)
                instance->SummonCreature(THRALL_ENTRY, posCheckpoints[1]);
            else
                instance->SummonCreature(THRALL_ENTRY, posCheckpoints[0]);
        }

        void OnPlayerEnter(Player* /*player*/)
        {
            DoUpdateWorldState(WORLD_STATE_OH, m_auiEncounter[6]);
        }

        Player* GetPlayerInMap() const
        {
            Map::PlayerList const& players = instance->GetPlayers();

            if (!players.isEmpty())
            {
                for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                {
                    if (Player* player = itr->GetSource())
                        return player;
                }
            }

            TC_LOG_DEBUG("scripts", "Instance Old Hillsbrad: GetPlayerInMap, but PlayerList is empty!");
            return NULL;
        }

        void OnCreatureCreate(Creature* creature) override
        {
            switch (creature->GetEntry())
            {
                case THRALL_ENTRY:
                    ThrallGUID = creature->GetGUID();
                    break;
                case TARETHA_ENTRY:
                    TarethaGUID = creature->GetGUID();
                    break;
                case EPOCH_ENTRY:
                    EpochGUID = creature->GetGUID();
                    break;
                case PRISONER_ENTRY:
                    prisonerGUIDs.push_back(creature->GetGUID());
                    break;
            }
        }

        void WriteSaveDataMore(std::ostringstream& data) override
        {
            for (uint8 i = 0; i < MAX_ENCOUNTER; ++i)
                data << m_auiEncounter[i] << ' ';
        }

        void ReadSaveDataMore(std::istringstream& data) override
        {
            for (uint8 i = 0; i < MAX_ENCOUNTER; ++i)
                data >> m_auiEncounter[i];
        }

        void SetData(uint32 type, uint32 data) override
        {
            Player* player = GetPlayerInMap();

            if (!player)
            {
                TC_LOG_DEBUG("scripts", "Instance Old Hillsbrad: SetData (Type: %u Data %u) cannot find any player.", type, data);
                return;
            }

            switch (type)
            {
                case TYPE_BARREL_DIVERSION:
                {
                    if (data == IN_PROGRESS)
                    {
                        if (m_auiEncounter[6] >= 5) // m_auiEncounter[6] is barrel count.
                            return;

                        ++m_auiEncounter[6];
                        DoUpdateWorldState(WORLD_STATE_OH, m_auiEncounter[6]);

                        TC_LOG_DEBUG("scripts", "Instance Old Hillsbrad: go_barrel_old_hillsbrad count %u", m_auiEncounter[6]);

                        m_auiEncounter[0] = IN_PROGRESS;

                        if (m_auiEncounter[6] == 5)
                        {
                            DoGivePlayersQuestCredit(QUEST_ENTRY_DIVERSION, LODGE_QUEST_TRIGGER);

                            player->SummonCreature(DRAKE_ENTRY, 2160.9614f, 81.7519f, 66.7315f, 3.1953f, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 1800000);

                            for (uint8 i = 0; i < 24; i++)
                                player->SummonGameObject(182592, firePositions[i][0], firePositions[i][1], firePositions[i][2], firePositions[i][3], firePositions[i][4], firePositions[i][5], firePositions[i][6], firePositions[i][7], 1800000);

                            for (auto& guid : prisonerGUIDs)
                                if (Creature* prisoner = instance->GetCreature(guid))
                                    prisoner->AI()->SetData(1, 1);

                            m_auiEncounter[0] = DONE;
                        }
                    }
                    break;
                }
                case TYPE_THRALL_EVENT:
                {
                    if (data == FAIL)
                    {
                        if (mThrallEventCount < 20)
                        {
                            ++mThrallEventCount;
                            TC_LOG_DEBUG("scripts", "Instance Old Hillsbrad: Thrall event failed %u times. Resetting all sub-events.", mThrallEventCount);
                        }
                        else if (mThrallEventCount >= 20)
                        {
                            m_auiEncounter[1] = data;
                            TC_LOG_DEBUG("scripts", "Instance Old Hillsbrad: Thrall event failed %u times. Resetting all sub-events.", mThrallEventCount);
                        }
                    }
                    else
                        m_auiEncounter[1] = data;
                    TC_LOG_DEBUG("scripts", "Instance Old Hillsbrad: Thrall escort event adjusted to data %u.", data);
                    break;
                }
                case TYPE_THRALL_PART1:
                    m_auiEncounter[2] = data;
                    TC_LOG_DEBUG("scripts", "Instance Old Hillsbrad: Thrall event part I adjusted to data %u.", data);
                    break;
                case TYPE_THRALL_PART2:
                    m_auiEncounter[3] = data;
                    TC_LOG_DEBUG("scripts", "Instance Old Hillsbrad: Thrall event part II adjusted to data %u.", data);
                    break;
                case TYPE_THRALL_PART3:
                    m_auiEncounter[4] = data;
                    TC_LOG_DEBUG("scripts", "Instance Old Hillsbrad: Thrall event part III adjusted to data %u.", data);
                    break;
                case TYPE_THRALL_PART4:
                    m_auiEncounter[5] = data;
                     TC_LOG_DEBUG("scripts", "Instance Old Hillsbrad: Thrall event part IV adjusted to data %u.", data);
                    break;
            }

            SaveToDB();
        }

        uint32 GetData(uint32 data) const override
        {
            switch (data)
            {
                case TYPE_BARREL_DIVERSION:
                    return m_auiEncounter[0];
                case TYPE_THRALL_EVENT:
                    return m_auiEncounter[1];
                case TYPE_THRALL_PART1:
                    return m_auiEncounter[2];
                case TYPE_THRALL_PART2:
                    return m_auiEncounter[3];
                case TYPE_THRALL_PART3:
                    return m_auiEncounter[4];
                case TYPE_THRALL_PART4:
                    return m_auiEncounter[5];
                case TYPE_THRALL_DEATH_COUNTER:
                    return mThrallEventCount;
            }

            return 0;
        }

        ObjectGuid GetGuidData(uint32 data) const override
        {
            switch (data)
            {
                case DATA_THRALL:
                    return ThrallGUID;
                case DATA_TARETHA:
                    return TarethaGUID;
                case DATA_EPOCH:
                    return EpochGUID;
                case DATA_PLAYER:
                    return GetPlayerInMap() ? GetPlayerInMap()->GetGUID() : ObjectGuid::Empty;
            }

            return ObjectGuid::Empty;
        }
    };
};

void AddSC_instance_old_hillsbrad()
{
    new instance_old_hillsbrad();
}
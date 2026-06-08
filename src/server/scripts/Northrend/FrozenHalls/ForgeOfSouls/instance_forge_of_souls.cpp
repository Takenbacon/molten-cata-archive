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

#include "InstanceScript.h"
#include "forge_of_souls.h"

struct OutroPosition
{
    uint32 entry[2];
    Position spawnPosition;
} outroPositions[21] =
{
    { { NPC_JAINA_PART2, NPC_SYLVANAS_PART2 },              { 5609.0010f, 2440.2710f, 705.9035f, 0.871285f } },
    { { NPC_ELANDRA, NPC_KALIRA },                          { 5607.9390f, 2436.2510f, 705.9155f, 0.871285f } },
    { { NPC_KORELN, NPC_LORALEN },                          { 5604.6110f, 2438.9760f, 705.9083f, 0.871285f } },

    { { NPC_CHAMPION_1_ALLIANCE, NPC_CHAMPION_1_HORDE },    { 5597.8374f, 2422.5288f, 705.5288f, 0.871285f } },
    { { NPC_CHAMPION_1_ALLIANCE, NPC_CHAMPION_1_HORDE },    { 5597.8374f, 2422.5288f, 705.5288f, 0.871285f } },
    { { NPC_CHAMPION_1_ALLIANCE, NPC_CHAMPION_1_HORDE },    { 5597.8374f, 2422.5288f, 705.5288f, 0.871285f } },

    { { NPC_CHAMPION_1_ALLIANCE, NPC_CHAMPION_1_HORDE },    { 5604.3754f, 2424.7634f, 705.8519f, 0.871285f } },
    { { NPC_CHAMPION_1_ALLIANCE, NPC_CHAMPION_1_HORDE },    { 5602.8901f, 2426.0197f, 705.8519f, 0.871285f } },
    { { NPC_CHAMPION_1_ALLIANCE, NPC_CHAMPION_1_HORDE },    { 5602.0761f, 2427.5769f, 705.8518f, 0.871285f } },

    { { NPC_CHAMPION_1_ALLIANCE, NPC_CHAMPION_1_HORDE },    { 5597.9902f, 2430.5070f, 705.8818f, 0.871285f } },
    { { NPC_CHAMPION_1_ALLIANCE, NPC_CHAMPION_1_HORDE },    { 5595.8930f, 2431.5947f, 705.8519f, 0.871285f } },
    { { NPC_CHAMPION_1_ALLIANCE, NPC_CHAMPION_1_HORDE },    { 5594.3530f, 2432.8190f, 705.8518f, 0.871285f } },

    { { NPC_CHAMPION_2_ALLIANCE, NPC_CHAMPION_2_HORDE },    { 5597.3164f, 2416.0141f, 705.8519f, 0.871285f } },
    { { NPC_CHAMPION_2_ALLIANCE, NPC_CHAMPION_2_HORDE },    { 5596.1137f, 2418.1379f, 705.8518f, 0.871285f } },
    { { NPC_CHAMPION_2_ALLIANCE, NPC_CHAMPION_2_HORDE },    { 5590.8330f, 2422.2141f, 705.8518f, 0.871285f } },
    { { NPC_CHAMPION_2_ALLIANCE, NPC_CHAMPION_2_HORDE },    { 5588.8120f, 2423.5019f, 705.8518f, 0.871285f } },

    { { NPC_CHAMPION_2_ALLIANCE, NPC_CHAMPION_2_HORDE },    { 5608.2470f, 2431.3469f, 705.8518f, 0.871285f } },
    { { NPC_CHAMPION_2_ALLIANCE, NPC_CHAMPION_2_HORDE },    { 5601.3134f, 2436.9306f, 705.8518f, 0.871285f } },

    { { NPC_CHAMPION_3_ALLIANCE, NPC_CHAMPION_3_HORDE },    { 5604.3378f, 2434.8059f, 705.8518f, 0.871285f } },
    { { NPC_CHAMPION_3_ALLIANCE, NPC_CHAMPION_3_HORDE },    { 5604.8520f, 2434.8059f, 705.8518f, 0.871285f } },
    { { NPC_CHAMPION_3_ALLIANCE, NPC_CHAMPION_3_HORDE },    { 5600.3291f, 2433.6533f, 705.8519f, 0.871285f } },
};

float finalOrientations[21] =
{
    0.620522f,
    3.402722f,
    4.873553f,

    5.606740f,
    5.606740f,
    5.720927f,

    1.706207f,
    1.706207f,
    1.706207f,

    0.255223f,
    0.255223f,
    0.255223f,

    1.163846f,
    1.005916f,
    0.760042f,
    0.584421f,

    0.871285f,
    0.871285f,

    2.416132f,
    2.416132f,
    2.416132f
};

class instance_forge_of_souls : public InstanceMapScript
{
    public:
        instance_forge_of_souls() : InstanceMapScript(FoSScriptName, 632) { }

        struct instance_forge_of_souls_InstanceScript : public InstanceScript
        {
            instance_forge_of_souls_InstanceScript(Map* map) : InstanceScript(map)
            {
                SetHeaders(DataHeader);
                SetBossNumber(EncounterCount);
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_SYLVANAS_PART1:
                        if (GetOwnerTeam() == ALLIANCE)
                            creature->DespawnOrUnsummon();
                        break;
                    case NPC_JAINA_PART1:
                        if (GetOwnerTeam() == HORDE)
                            creature->DespawnOrUnsummon();
                        break;
                    case NPC_LORALEN:
                        if (GetOwnerTeam() == ALLIANCE)
                            creature->UpdateEntry(NPC_ELANDRA);
                        break;
                    case NPC_KALIRA:
                        if (GetOwnerTeam() == ALLIANCE)
                            creature->UpdateEntry(NPC_KORELN);
                        break;
                }
            }

            bool SetBossState(uint32 boss, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(boss, state))
                    return false;

                switch (boss)
                {
                    case DATA_DEVOURER_OF_SOULS:
                        if (state == DONE)
                        {
                            bool leader = false;

                            // Dark Rangers have different facing
                            if (GetOwnerTeam() == HORDE)
                            {
                                finalOrientations[1] = 1.6236f;
                                finalOrientations[2] = 6.1807f;
                            }

                            for (int8 i = 0; i < 21; ++i)
                            {
                                if (Creature* summon = instance->SummonCreature(outroPositions[i].entry[GetOwnerTeam() == ALLIANCE ? 0 : 1], outroPositions[i].spawnPosition))
                                {
                                    summon->GetMotionMaster()->MoveSplinePath(i + 1, false, i == 0, i == 0 ? 5.0f : 11.0f, false, true, false, finalOrientations[i]);

                                    // Jaina / Sylvannas
                                    if (i == 0) 
                                        summon->m_Events.AddEvent(new DelayEventTalkTo(summon, 0, ObjectGuid::Empty, false), summon->m_Events.CalculateTime(summon->GetSplineDuration() + 1000));

                                    // Dark Rangers / Archmages
                                    if ((i == 1 || i == 2))
                                    {
                                        // Dark Rangers only move to the portal and kneel
                                        if (GetOwnerTeam() == ALLIANCE)
                                            summon->m_Events.AddEvent(new DelayEventCastSpell(summon, 54219), summon->m_Events.CalculateTime(summon->GetSplineDuration() + 1000));
                                        else
                                            summon->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_KNEEL);
                                    }

                                    // Horde Mages opening the portal
                                    if (i == 16 || i == 17)
                                    {
                                        if (GetOwnerTeam() == ALLIANCE)
                                        {
                                            summon->DespawnOrUnsummon();
                                            continue;
                                        }

                                        summon->m_Events.AddEvent(new DelayEventCastSpell(summon, 54219), summon->m_Events.CalculateTime(summon->GetSplineDuration() + 1000));
                                    }
                                }
                            }
                        }
                        break;
                }

                return true;
            }
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_forge_of_souls_InstanceScript(map);
        }
};

void AddSC_instance_forge_of_souls()
{
    new instance_forge_of_souls();
}

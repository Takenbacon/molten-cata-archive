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

#ifndef PIT_OF_SARON_H_
#define PIT_OF_SARON_H_

#define PoSScriptName "instance_pit_of_saron"
#define DataHeader "POS"

uint32 const EncounterCount = 3;

enum DataTypes
{
    // Encounter states and GUIDs
    DATA_GARFROST           = 0,
    DATA_ICK                = 1,
    DATA_TYRANNUS           = 2,

    // GUIDs
    DATA_RIMEFANG           = 3,
    DATA_KRICK              = 4,

    DATA_VICTUS_GORKUN      = 5
};

enum CreatureIds
{
    NPC_GARFROST                                = 36494,
    NPC_KRICK                                   = 36477,
    NPC_ICK                                     = 36476,
    NPC_TYRANNUS                                = 36658,
    NPC_RIMEFANG                                = 36661,

    NPC_DEATHWHISPER_NECROLYTE                  = 36788,

    NPC_TYRANNUS_EVENTS                         = 36794,
    NPC_SYLVANAS                                = 36990,
    NPC_JAINA                                   = 36993,
    NPC_SYLVANAS_OUTRO                          = 38189,
    NPC_JAINA_OUTRO                             = 38188,
    NPC_KALIRA                                  = 37583,
    NPC_ELANDRA                                 = 37774,
    NPC_LORALEN                                 = 37779,
    NPC_KORELN                                  = 37582,
    NPC_CHAMPION_1_HORDE                        = 37584,
    NPC_CHAMPION_2_HORDE                        = 37588,
    NPC_CHAMPION_3_HORDE                        = 37587,
    NPC_CHAMPION_1_ALLIANCE                     = 37496,
    NPC_CHAMPION_2_ALLIANCE                     = 37497,
    NPC_CHAMPION_3_ALLIANCE                     = 37498,
    NPC_CRUCIBLE_OF_SOULS                       = 37094,

    NPC_HORDE_SLAVE_1                           = 36770,
    NPC_HORDE_SLAVE_2                           = 36771,
    NPC_HORDE_SLAVE_3                           = 36772,
    NPC_HORDE_SLAVE_4                           = 36773,
    NPC_ALLIANCE_SLAVE_1                        = 36764,
    NPC_ALLIANCE_SLAVE_2                        = 36765,
    NPC_ALLIANCE_SLAVE_3                        = 36766,
    NPC_ALLIANCE_SLAVE_4                        = 36767,
    NPC_FREED_SLAVE_1_ALLIANCE                  = 37575,
    NPC_FREED_SLAVE_2_ALLIANCE                  = 37572,
    NPC_FREED_SLAVE_3_ALLIANCE                  = 37576,
    NPC_FREED_SLAVE_1_HORDE                     = 37579,
    NPC_FREED_SLAVE_2_HORDE                     = 37577,
    NPC_FREED_SLAVE_3_HORDE                     = 37578,
    NPC_RESCUED_SLAVE_ALLIANCE                  = 36888,
    NPC_RESCUED_SLAVE_HORDE                     = 36889,
    NPC_MARTIN_VICTUS                           = 37591,
    NPC_MARTIN_VICTUS_2                         = 37580,
    NPC_GORKUN_IRONSKULL_2                      = 37581,
    NPC_GORKUN_IRONSKULL                        = 37592,

    NPC_FORGEMASTER_STALKER                     = 36495,
    NPC_EXPLODING_ORB                           = 36610,
    NPC_ICY_BLAST                               = 36731,

    NPC_GEIST_AMBUSHER                          = 36886,

    NPC_YMIRJAR_DEATHBRINGER                    = 36892,
    NPC_YMIRJAR_WRATHBRINGER                    = 36840,
    NPC_YMIRJAR_FLAMEBEARER                     = 36893,

    NPC_WRATHBONE_COLDWRAITH                    = 36842,
    NPC_FALLEN_WARRIOR                          = 36841,
    MPC_WRATHBONE_SKELETON                      = 36877,

    NPC_INVIS_STALKER_TUNNEL                    = 32780,

    NPC_SINDRAGOSA                              = 37755,

    GO_BARRIER                                  = 203005    // Wrong ID
};

enum GameObjectIds
{
    GO_SARONITE_ROCK                            = 196485,
    GO_ICE_WALL                                 = 201885,
    GO_HALLS_OF_REFLECTION_PORTCULLIS           = 201848
};

enum SharedActions
{
    ACTION_START_AMBUSH_EVENT,
    ACTION_START_GAUNTLET_EVENT_1,
    ACTION_START_GAUNTLET_EVENT_2,
    ACTION_START_ICICLE_SHOWER,
    ACTION_ICICLE_HIT_PLAYER,
    ACTION_STOP_ICICLE_SHOWER,
    ACTION_TYRANNUS_INTRO,
    ACTION_TYRANNUS_OUTRO
};

template<class AI>
AI* GetPitOfSaronAI(Creature* creature)
{
    return GetInstanceAI<AI>(creature, PoSScriptName);
}

#endif // PIT_OF_SARON_H_

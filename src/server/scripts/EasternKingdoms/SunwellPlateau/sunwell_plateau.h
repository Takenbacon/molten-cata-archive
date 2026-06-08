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

#ifndef SUNWELL_PLATEAU_H
#define SUNWELL_PLATEAU_H

#define SunwellPlateauScriptName "instance_sunwell_plateau"
#define DataHeader "SWP"

// Position: X: 1573.146 Y: 755.2025 Z: 99.52496
// (MovementMonsterSpline) (MovementSpline) [0] Points: X: 1474.235 Y: 624.0703 Z: 29.32589
// (MovementMonsterSpline) (MovementSpline) [0] Points: X: 1511.655 Y: 550.7025 Z: 25.51008
// (MovementMonsterSpline) (MovementSpline) [0] Points: X : 1648.255 Y : 519.3769 Z : 165.8482

static const Position aKalecWps[4] =
{
    { 1573.146f, 755.2025f, 99.52496f },
    { 1474.235f, 624.0703f, 29.32589f },
    { 1511.655f, 550.7025f, 25.51008f },
    { 1648.255f, 519.3769f, 165.8482f }
};

enum
{
    BOSS_KALECGOS                       = 0,
    BOSS_BRUTALLUS                      = 1,
    BOSS_FELMYST                        = 2,
    BOSS_EREDAR_TWINS                   = 3,
    BOSS_MURU                           = 4,
    BOSS_KILJAEDEN                      = 5,

    ACTION_MOVE_MADRIGOSA_STARTINTRO
};

enum DataTypes
{
    // Encounter States/Boss GUIDs
    DATA_KALECGOS                       = 0,
    DATA_BRUTALLUS                      = 1,
    DATA_FELMYST                        = 2,
    DATA_EREDAR_TWINS                   = 3,
    DATA_MURU                           = 4,
    DATA_KILJAEDEN                      = 5,

    // GameObject GUIDs
    DATA_ORB_OF_THE_BLUE_DRAGONFLIGHT_1 = 6,
    DATA_ORB_OF_THE_BLUE_DRAGONFLIGHT_2 = 7,
    DATA_ORB_OF_THE_BLUE_DRAGONFLIGHT_3 = 8,
    DATA_ORB_OF_THE_BLUE_DRAGONFLIGHT_4 = 9,

    // Misc
    DATA_PLAYER_GUID                    = 10,
};

enum SaveDataMore
{
    DATA_BRUTALLUS_INTRO,
    DATA_FELMYST_INTRO,
    DATA_EREDAR_TWINS_INTRO,
    MAX_DATA
};

enum CreatureIds
{
    NPC_MURU                            = 25741,
    NPC_ENTROPIUS                       = 25840,
    NPC_KALECGOS                        = 24850,
    NPC_KALEC                           = 24891,
    NPC_SATHROVARR                      = 24892,
    NPC_BRUTALLUS                       = 24882,
    NPC_MADRIGOSA                       = 24895,
    NPC_FELMYST                         = 25038,

    NPC_DEAD                            = 25268,
    NPC_FLIGHT_LEFT                     = 25357,
    NPC_FLIGHT_RIGHT                    = 25358,
    NPC_DEATH_CLOUD                     = 25703,
    NPC_VAPOR                           = 25265,
    NPC_VAPOR_TRAIL                     = 25267,

    NPC_GRAND_WARLOCK_ALYTHESS          = 25166,
    NPC_SHADOW_IMAGE                    = 25214,
    NPC_LADY_SACROLASH                  = 25165,

    NPC_ANVEENA                         = 26046, // Embodiment of the Sunwell
    NPC_KALECGOS_KJ                     = 25319, // Helps the raid throughout the fight
    NPC_PROPHET                         = 26246, // Outro
    NPC_KILJAEDEN                       = 25315, // Give it to 'em KJ!
    NPC_KILJAEDEN_CONTROLLER            = 25608,
    NPC_HAND_OF_THE_DECEIVER            = 25588, // Adds found before KJ emerges
    NPC_FELFIRE_PORTAL                  = 25603, // Portal spawned be Hand of the Deceivers
    NPC_VOLATILE_FELFIRE_FIEND          = 25598, // Fiends spawned by the above portal
    NPC_ARMAGEDDON_TARGET               = 25735, // This mob casts meteor on itself.. I think
    NPC_SHIELD_ORB                      = 25502, // Shield orbs circle the room raining shadow bolts on raid
    NPC_THE_CORE_OF_ENTROPIUS           = 26262, // Used in the ending cinematic?
    NPC_POWER_OF_THE_BLUE_DRAGONFLIGHT  = 25653, // NPC that players possess when using the Orb of the Blue Dragonflight
    NPC_SPIKE_TARGET1                   = 30598, // Should summon these under Shadow Spike Channel on targets place
    NPC_SPIKE_TARGET2                   = 30614,
    NPC_SINISTER_REFLECTION             = 25708, // Sinister Relection spawnd on Phase swichtes

    NPC_DARKNESS                        = 25879,
    NPC_DARK_FIENDS                     = 25744,
    NPC_BERSERKER                       = 25798,
    NPC_FURY_MAGE                       = 25799,
    NPC_VOID_SENTINEL                   = 25772,
    NPC_VOID_SPAWN                      = 25824,
    NPC_BLACK_HOLE                      = 25855,
};

enum GameObjectIds
{
    GO_ORB_OF_THE_BLUE_DRAGONFLIGHT     = 188415,
    GO_FORCE_FIELD                      = 188421,
    GO_BOSS_COLLISION_1                 = 188523,
    GO_BOSS_COLLISION_2                 = 188524,
    GO_FIRE_BARRIER                     = 188075,
    GO_ROHENDOR                         = 187764,
    GO_MURUS_GATE_1                     = 187990,
    GO_MURUS_GATE_2                     = 188118,
    GO_ICE_DOOR                         = 188119,
};

template<class AI>
AI* GetSunwellPlateauAI(Creature* creature)
{
    return GetInstanceAI<AI>(creature, SunwellPlateauScriptName);
}

#endif // SUNWELL_PLATEAU_H

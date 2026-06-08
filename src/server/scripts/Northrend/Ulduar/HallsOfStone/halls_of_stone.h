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

#ifndef HALLS_OF_STONE_H_
#define HALLS_OF_STONE_H_

#define HoSScriptName "instance_halls_of_stone"
#define DataHeader    "HOS"

uint32 const EncounterCount = 4;

static Position const aBrannBossPos = { 1196.930f, 667.2521f, 196.237503f, 6.2827f };

static Position aBrannWp[3] =
{
    { 1202.591f, 667.2211f, 196.241196f, 6.28f },
    { 1256.189f, 667.0281f, 189.607864f },
    { 1308.386f, 666.9302f, 189.607864f, 0.02f }
};

enum DataTypes
{
    // Encounter States/Boss GUIDs
    DATA_KRYSTALLUS             = 0,
    DATA_MAIDEN_OF_GRIEF        = 1,
    DATA_TRIBUNAL_OF_AGES       = 2,
    DATA_SJONNIR                = 3,

    // Additional data
    DATA_KADDRAK                = 4,
    DATA_MARNAK                 = 5,
    DATA_ABEDNEUM               = 6,
    DATA_GO_TRIBUNAL_CONSOLE    = 7,
    DATA_GO_KADDRAK             = 8,
    DATA_GO_MARNAK              = 9,
    DATA_GO_ABEDNEUM            = 10,
    DATA_GO_SKY_FLOOR           = 11,
    DATA_TRIBUNAL               = 12,

    DATA_BRANN_INTRO,
    DATA_SJONNIR_INTRO,

    DATA_GO_RIGHT_PIPE,
    DATA_GO_LEFT_PIPE,
    DATA_GO_SJONNIR_CONSOLE,
    DATA_BRANN
};

enum CreatureIds
{
    NPC_MAIDEN                  = 27975,
    NPC_KRYSTALLUS              = 27977,
    NPC_SJONNIR                 = 27978,
    NPC_MARNAK                  = 30897,
    NPC_KADDRAK                 = 30898,
    NPC_ABEDNEUM                = 30899,
    NPC_BRANN                   = 28070,
    NPC_TRIBUNAL                = 28234,
};

enum GameObjectIds
{
    GO_ABEDNEUM                 = 191669,
    GO_MARNAK                   = 191670,
    GO_KADDRAK                  = 191671,
    GO_MAIDEN_DOOR              = 191292,
    GO_BRANN_DOOR               = 191295,
    GO_SJONNIR_DOOR             = 191296,
    GO_TRIBUNAL_CONSOLE         = 193907,
    GO_TRIBUNAL_CHEST           = 190586,
    GO_TRIBUNAL_CHEST_HERO      = 193996,
    GO_TRIBUNAL_SKY_FLOOR       = 191527,
    GO_RIGHT_PIPE               = 192164,
    GO_LEFT_PIPE                = 192163,
    GO_SJONNIR_CONSOLE          = 193906
};

template<class AI>
AI* GetHallsOfStoneAI(Creature* creature)
{
    return GetInstanceAI<AI>(creature, HoSScriptName);
}

#endif // HALLS_OF_STONE_H_

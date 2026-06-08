/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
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

#ifndef FIRELANDS_H_
#define FIRELANDS_H_

enum DataTypes
{
    DATA_BETHTILAC                  = 0,
    DATA_LORD_RHYOLITH              = 1,
    DATA_SHANNOX                    = 2,
    DATA_ALYSRAZOR                  = 3,
    DATA_BALEROC                    = 4,
    DATA_MAJORDOMO_STAGHELM         = 5,
    DATA_RAGNAROS                   = 6,
    MAX_BOSS_ENCOUNTER              = 7,
    DATA_KAR_THE_EVERBURNING        = 8,
    DATA_RAGNAROS_PLATFORM          = 9,
};

enum EventData
{
    TYPE_ALYSRAZOR_TRASH_EVENT      = 0,
    TYPE_FIRELANDS_TRASH_DIED       = 1,
    TYPE_STAGHELM_INTRO_EVENT       = 2,
    TYPE_SULFURON_KEEP_WAY          = 3,
    MAX_EVENT_DATA                  = 4,

    TYPE_ALYSRAZOR_TRASH_EGG        = 5,
    TYPE_FIRELANDS_TRASH_ID         = 6,
    TYPE_ALYSRAZOR_MOLTEN_GROUND    = 7,
    TYPE_ALYSRAZOR_METEOR_CASTER_1  = 101,
    TYPE_ALYSRAZOR_METEOR_CASTER_2  = 102,

    DATA_LEFT                       = 1,
    DATA_RIGHT                      = 2,
};

enum GuidData
{
    TYPE_MONSTROSITY_GUID           = 1,
};

enum EventMisc
{
    ACTION_INIT_RIGHT                           = 1,
    ACTION_INIT_LEFT                            = 2,
    ACTION_EGG_SUMMON                           = 3,
    ACTION_TRASH_DESPAWN                        = 4,
};

enum CreatureIds
{
    NPC_BOSS_BETHTILAC              = 52498,
    NPC_BOSS_LORD_RHYOLITH          = 52558,
    NPC_BOSS_SHANNOX                = 53691,
    NPC_BOSS_ALYSRAZOR              = 52530,
    NPC_BOSS_MAJORDOMO_STAGHELM     = 52571,
    NPC_BOSS_RAGNAROS               = 52409,
    NPC_BOSS_BALEROC                = 53494,
    // Alysrazor Trash Event
    NPC_BLAZING_MONSTROSITY_LEFT    = 53786,
    NPC_BLAZING_MONSTROSITY_RIGHT   = 53791,
    NPC_EGG_PILE                    = 53795,
    NPC_HARBINGER_OF_FLAME          = 53793,
    NPC_MOLTEN_EGG_TRASH            = 53914,
    NPC_SMOULDERING_HATCHLING       = 53794,

    NPC_KAR_THE_EVERBURNING         = 53616,
};

#endif // FIRELANDS_H_

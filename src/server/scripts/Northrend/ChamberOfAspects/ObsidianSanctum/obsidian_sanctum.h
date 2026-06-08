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

#ifndef OBSIDIAN_SANCTUM_H_
#define OBSIDIAN_SANCTUM_H_

#define OSScriptName "instance_obsidian_sanctum"

#define DataHeader "OS"

enum DataTypes
{
    DATA_TENEBRON               = 0,
    DATA_SHADRON                = 1,
    DATA_VESPERON               = 2,
    DATA_SARTHARION             = 3,
    MAX_ENCOUNTER               = 4,
};

enum
{
    NPC_ACOLYTE_OF_VESPERON = 31219, // Acolyte of Vesperon
    NPC_ACOLYTE_OF_SHADRON  = 31218, // Acolyte of Shadron
    NPC_SARTHARION          = 28860,
    NPC_TENEBRON            = 30452,
    NPC_SHADRON             = 30451,
    NPC_VESPERON            = 30449,
};

template<class AI, class T, typename... Arguments>
AI* GetObsidianSanctumAI(T* obj, Arguments&... args)
{
    if (InstanceMap* instance = obj->GetMap()->ToInstanceMap())
        if (instance->GetInstanceScript())
            if (instance->GetScriptId() == sObjectMgr->GetScriptId(OSScriptName))
                return new AI(obj, args...);
    return NULL;
}

#endif

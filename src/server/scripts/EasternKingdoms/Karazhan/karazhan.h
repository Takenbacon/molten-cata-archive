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

#ifndef DEF_KARAZHAN_H
#define DEF_KARAZHAN_H

#define KarazhanScriptName "instance_karazhan"
#define DataHeader "KZ"

enum
{
    BOSS_ATTUMEN                    = 0,
    BOSS_MOROES                     = 1,
    BOSS_MAIDEN                     = 2,
    BOSS_OPTIONAL_BOSS              = 3,
    BOSS_OPERA                      = 4,
    BOSS_CURATOR                    = 5,
    BOSS_ARAN                       = 6,
    BOSS_TERESTIAN                  = 7,
    BOSS_NETHERSPITE                = 8,
    BOSS_CHESS                      = 9,
    BOSS_MALCHEZZAR                 = 10,
    BOSS_NIGHTBANE                  = 11,
	MAX_BOSS_DATA					= 12,
    BOSS_MIDNIGHT                   = 13,
    BOSS_MEDIVH                     = 14,

    TYPE_OPERA_EVENT                = 100,
    TYPE_OPERA_PERFORMANCE          = 101,

    ACTION_OPERA_OZ_CREATURE_DIED   = -100,
    ACTION_START_ENCOUNTER          = -101,
};

enum DataTypes
{
    TYPE_OPTIONAL_BOSS              = 4,
    TYPE_ARAN                       = 7,
    TYPE_NETHERSPITE                = 9,
    TYPE_MALCHEZZAR                 = 11,
    TYPE_NIGHTBANE                  = 12,

    DATA_KILREK                     = 15,
    DATA_TERESTIAN                  = 16,
    DATA_GO_CURTAINS                = 18,
    DATA_GO_STAGEDOORLEFT           = 19,
    DATA_GO_STAGEDOORRIGHT          = 20,
    DATA_GO_LIBRARY_DOOR            = 21,
    DATA_GO_MASSIVE_DOOR            = 22,
    DATA_GO_NETHER_DOOR             = 23,
    DATA_GO_GAME_DOOR               = 24,
    DATA_GO_GAME_EXIT_DOOR          = 25,

    DATA_IMAGE_OF_MEDIVH            = 26,
    DATA_GO_SIDE_ENTRANCE_DOOR      = 29
};

template<class AI, class T, typename... Arguments>
AI* GetKarazhanAI(T* obj, Arguments&... args)
{
    if (InstanceMap* instance = obj->GetMap()->ToInstanceMap())
        if (instance->GetInstanceScript())
            if (instance->GetScriptId() == sObjectMgr->GetScriptId(KarazhanScriptName))
                return new AI(obj, args...);
    return NULL;
}

#endif

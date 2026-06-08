/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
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

#ifndef DEF_ZULAMAN_H
#define DEF_ZULAMAN_H

#define DataHeader "ZA"

enum
{
    DATA_NALORAKK_EVENT             = 0,
    DATA_AKILZON_EVENT              = 1,
    DATA_JANALAI_EVENT              = 2,
    DATA_HALAZZI_EVENT              = 3,
    DATA_HEXLORD_EVENT              = 4,
    DATA_DAAKARA_EVENT              = 5,
    DATE_GATE_EVENT                 = 6,
    DATA_LOOKOUT_EVENT              = 7,
    DATA_SCOUT_EVENT                = 8,
    DATA_SCOUT_EVENT_CAN_SUMMON     = 9,
    DATA_RELEASED_GIFT_COUNT        = 10,
    DATA_CAN_FIGHT                  = 11,

    DATA_NALORAKK                   = 1,
    DATA_AKILZON                    = 2,
    DATA_JANALAI                    = 3,
    DATA_HALAZZI                    = 4,
    DATA_HEXLORD                    = 5,
    DATA_DAAKARA                    = 6,
    DATA_GONG                       = 7,

    TYPE_LOOKOUT_ID                 = 100,

    ACTION_START_ENCOUNTER          = -100,
    ACTION_START_ENCOUNTER_EXTRA    = -101,
};

#endif


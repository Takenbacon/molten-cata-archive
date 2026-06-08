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

#ifndef UNDERBOG_H_
#define UNDERBOG_H_

#define UBScriptName "instance_the_underbog"
#define DataHeader "UB"
#define EncounterCount 4

enum DataTypes
{
    DATA_HUNGARFEN              = 0,
    DATA_GHAZAN                 = 1,
    DATA_SWAMPLORD_MUSELEK      = 2,
    DATA_BLACK_STALKER          = 3,

    DATA_CLAW                   = 4
};

enum Misc
{
    BOSS_MUSELEK                = 17826,
    NPC_CLAW                    = 17827,

    ACTION_CLAW_TURN            = 0,
    ACTION_CLAW_DIED            = 1
};

#endif // UNDERBOG_H_

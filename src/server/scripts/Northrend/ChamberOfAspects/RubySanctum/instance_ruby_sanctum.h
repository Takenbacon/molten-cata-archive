/*
* Copyright (C) 2010-2011 MoltenCore <http://www.molten-wow.com/>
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

#ifndef RUBY_SANCTUM_H_
#define RUBY_SANCTUM_H_

enum GameObjects
{
   GO_FIRE_FIELD                       = 203005,
   GO_FLAME_WALLS                      = 203006,
   GO_FLAME_RING                       = 203007,
   GO_TWILIGHT_PORTAL                  = 202795,
   GO_TWILIGHT_PORTAL_2                = 202796,
   GO_TWILIGHT_PORTAL_BIG              = 202794,
};

enum Creatures
{
   NPC_BALTHARUS                       = 39751,
   NPC_ZARITHRIAN                      = 39746,
   NPC_SAVIANA                         = 39747,
   NPC_HALION                          = 39863,
   NPC_HALION_TWILIGHT                 = 40142,
   NPC_XERESTRASZA                     = 40429,
   NPC_HALION_CONTROLLER               = 40146,
};

enum Data
{
   DATA_BALTHARUS_THE_WARBORN          = 0,
   DATA_SAVIANA_RAGEFIRE               = 1,
   DATA_GENERAL_ZARITHRIAN             = 2,
   DATA_HALION                         = 3,
   DATA_HALION_TWILIGHT                = 4,
   DATA_HALION_CONTROLLER              = 5,
   DATA_FLAME_RING                     = 6,
};

enum Miscellaneous
{
    MAX_ENCOUNTER                      = 4,
    ACTION_SUMMON_HALION               = 1,
};

#endif //RUBY_SANCTUM_H_

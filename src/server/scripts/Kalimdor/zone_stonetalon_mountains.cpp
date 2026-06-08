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

#include "Creature.h"
#include "CreatureAI.h"
#include "GameObject.h"
#include "Player.h"
#include "ScriptMgr.h"

enum FreeOurSisters
{
    NPC_CAPTURED_HUNTRESS                           = 41070,
    SAY_FREE                                        = 0,
};

class go_horde_cage : public GameObjectScript
{
public:
    go_horde_cage() : GameObjectScript("go_horde_cage") { }

    bool OnGossipHello(Player* player, GameObject* go)
    {
        go->UseDoorOrButton();
        if (Creature* prisoner = go->FindNearestCreature(NPC_CAPTURED_HUNTRESS, 5.0f))
        {
            if (player)
            {
                player->KilledMonsterCredit(NPC_CAPTURED_HUNTRESS);

                prisoner->AI()->Talk(SAY_FREE, player->GetGUID());
                prisoner->DespawnOrUnsummon(6000);
            }
        }
        return true;
    }
};

void AddSC_stonetalon_mountains()
{
    new go_horde_cage();
}

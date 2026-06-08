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

#include "ScriptMgr.h"
#include "GameObjectAI.h"
#include "dire_maul.h"

class go_diremaul_crystal_generator : public GameObjectScript
{
public:
    go_diremaul_crystal_generator() : GameObjectScript("go_diremaul_crystal_generator") { }

    struct gameobject_script_impl : public GameObjectAI
    {
        gameobject_script_impl(GameObject* go) : GameObjectAI(go)
        {
            isActivated = false;
            Timer = 5000;
        }

        void UpdateAI(uint32 diff) override
        {
            if (!isActivated)
            {
                if (Timer <= diff)
                {
                    uint8 Count = 0;

                    std::list<Creature*> creatures;

                    GetCreatureListWithEntryInGrid(creatures, go, NPC_MANA_REMNANT, 100.0f);
                    for (std::list<Creature*>::iterator itr = creatures.begin(); itr != creatures.end(); ++itr)
                        if ((*itr)->isDead())
                            Count++;

                    GetCreatureListWithEntryInGrid(creatures, go, NPC_ARCANE_ABERRATION, 100.0f);
                    for (std::list<Creature*>::iterator itr = creatures.begin(); itr != creatures.end(); ++itr)
                        if ((*itr)->isDead())
                            Count++;

                    if (Count >= 4)
                    {
                        go->UseDoorOrButton();
                        isActivated = true;
                        if (InstanceScript* instance = go->GetInstanceScript())
                            instance->SetData(DATA_FORCEFIELD, IN_PROGRESS);
                    }
                    else Timer = 5000;
                }
                else Timer -= diff;
            }
        }

    private:
        bool isActivated;
        uint32 Timer;
    };

    GameObjectAI* GetAI(GameObject* go) const override
    {
        return new gameobject_script_impl(go);
    }
};

void AddSC_dire_maul()
{
    new go_diremaul_crystal_generator();
}
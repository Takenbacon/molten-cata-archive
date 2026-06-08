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
#include "InstanceScript.h"
#include "obsidian_sanctum.h"

class instance_obsidian_sanctum : public InstanceMapScript
{
    public:
        instance_obsidian_sanctum() : InstanceMapScript(OSScriptName, 615) { }

    private:
        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_script_impl(map);
        }

        struct instance_script_impl : public InstanceScript
        {
            instance_script_impl(Map* map) : InstanceScript(map)
            {
                SetHeaders(DataHeader);
                SetBossNumber(MAX_ENCOUNTER);
            }

            ObjectGuid sartharionGUID;

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_SARTHARION:
                        sartharionGUID = creature->GetGUID();
                        break;
                }
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                if (type == DATA_SARTHARION)
                    return sartharionGUID;

                return ObjectGuid::Empty;
            }
        };
};

void AddSC_instance_obsidian_sanctum()
{
    new instance_obsidian_sanctum();
}

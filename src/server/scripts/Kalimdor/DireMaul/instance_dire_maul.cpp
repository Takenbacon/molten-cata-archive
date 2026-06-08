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
#include "dire_maul.h"

class instance_dire_maul : public InstanceMapScript
{
public:
    instance_dire_maul() : InstanceMapScript("instance_dire_maul", 429) { }

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_dire_maul_InstanceMapScript(map);
    }

    struct instance_dire_maul_InstanceMapScript : public InstanceScript
    {
        instance_dire_maul_InstanceMapScript(Map* map) : InstanceScript(map) 
        {
            CrystalsCount = 0;
        }

        ObjectGuid OldIronbarkGUID;
        ObjectGuid CrumbleWallGUID;
        ObjectGuid CrystalVineGUID;
        ObjectGuid TortheldrinGUID;
        ObjectGuid ForceFieldGUID;
        GuidVector HighborneSummonerGUIDs;
        uint8      CrystalsCount;

        void OnUnitDeath(Unit* unit) override
        {
            switch (unit->GetEntry())
            {
            case NPC_ZEVRIM_THORNHOOF:
                if (Creature* Ironbark = instance->GetCreature(OldIronbarkGUID))
                    Ironbark->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                break;
            case NPC_ALZZIN_THE_WILDSHAPER:
                HandleGameObject(CrumbleWallGUID, true);
                HandleGameObject(CrystalVineGUID, true);
                for (uint8 i = 0; i < 3; i++)
                    instance->SummonGameObject(GO_FELVINE_SHARD, FelvineShardPos[i].GetPositionX(), FelvineShardPos[i].GetPositionY(), FelvineShardPos[i].GetPositionZ(), FelvineShardPos[i].GetOrientation(), 0, 0, 0, 0);
                break;
            case NPC_IMMOLTHAR:
                if (Creature* Tortheldrin = instance->GetCreature(TortheldrinGUID))
                    Tortheldrin->setFaction(14);
                break;
            }
        }

        void OnCreatureCreate(Creature* creature) override
        {
            switch (creature->GetEntry())
            {
            case NPC_OLD_IRONBARK:
                OldIronbarkGUID = creature->GetGUID();
                break;
            case NPC_PRINCE_TORTHELDRIN:
                TortheldrinGUID = creature->GetGUID();
                break;
            case NPC_HIGHBORNE_SUMMONER:
                HighborneSummonerGUIDs.push_back(creature->GetGUID());
                break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            switch (go->GetEntry())
            {
            case GO_CRUMBLE_WALL:
                CrumbleWallGUID = go->GetGUID();
                break;
            case GO_CRYSTAL_VINE:
                CrystalVineGUID = go->GetGUID();
                break;
            case GO_FORCEFIELD:
                ForceFieldGUID = go->GetGUID();
                break;
            }
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
            case DATA_FORCEFIELD:
                if (data == IN_PROGRESS)
                    if (++CrystalsCount == 5)
                    {
                        HandleGameObject(ForceFieldGUID, true);
                        for (GuidVector::const_iterator itr = HighborneSummonerGUIDs.begin(); itr != HighborneSummonerGUIDs.end(); ++itr)
                            if (Creature* creature = instance->GetCreature(*itr))
                                creature->setFaction(14);
                    }
                break;
            }
        }
    };
};

void AddSC_instance_dire_maul()
{
    new instance_dire_maul();
}
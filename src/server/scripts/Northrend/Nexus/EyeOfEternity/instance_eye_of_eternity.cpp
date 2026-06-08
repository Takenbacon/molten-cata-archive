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
#include "ScriptedCreature.h"
#include "InstanceScript.h"
#include "eye_of_eternity.h"
#include "Player.h"

const GOPosition FocusingIrisSP = { 754.362f, 1301.609985f, 266.17099f, 6.23742f, 0.f, 0.f, 0.022883f, -0.999738f };

const GOPosition ExitPortalSP = { 724.684021f, 1332.920044f, 267.234009f, -0.802851f, 0.f, 0.f, 0.f, 1.f };

const GOPosition NexusRaidPlatformSP = { 754.346008f, 1300.869995f, 256.248993f, 3.14159f, 0.f, 0.f, -1.f, 0.f };

const GOPosition HeartOfMagicSP = { 755.351f, 1298.31f, 223.909f, 0.f, 0.f, 0.f, 0.f, 1.f };

const Position AlexstraszaSP = { 841.4761f, 1235.289f, 289.6701f, 2.489136f };

class instance_eye_of_eternity : public InstanceMapScript
{
    public:
        instance_eye_of_eternity() : InstanceMapScript("instance_eye_of_eternity", 616) { }

    private:
        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_eye_of_eternity_InstanceMapScript(map);
        }

        struct instance_eye_of_eternity_InstanceMapScript : public InstanceScript
        {
            instance_eye_of_eternity_InstanceMapScript(Map* map) : InstanceScript(map)
            {
                SetHeaders(DataHeader);
                SetBossNumber(MAX_ENCOUNTER);
            }

            enum
            {
                SPELL_SUMMOM_RED_DRAGON_BUDDY   = 56070,
                SPELL_IRIS_OPENED               = 61012, // visual when starting encounter
            };

            GuidList drakes;
            ObjectGuid malygosGUID;
            ObjectGuid worldTriggerGUID;
            ObjectGuid irisGUID;
            ObjectGuid platformGUID;
            ObjectGuid exitPortalGUID;
            ObjectGuid heartOfMagicGUID;
            ObjectGuid alexstraszaChestGUID;
            ObjectGuid alexstraszaBunnyGUID;
            ObjectGuid giftBoxBunnyGUID;

            void InitializeAfterLoad()
            {
                if (GetBossState(DATA_MALYGOS_EVENT) != DONE)
                {
                    instance->SummonGameObject(instance->Is25ManRaid() ? GO_FOCUSING_IRIS_25 : GO_FOCUSING_IRIS_10, FocusingIrisSP);
                    instance->SummonGameObject(GO_NEXUS_RAID_PLATFORM, NexusRaidPlatformSP);
                }

                instance->SummonGameObject(GO_EXIT_PORTAL, ExitPortalSP);
            }

            void OnPlayerEnter(Player* player) override
            {
                if (GetBossState(DATA_MALYGOS_EVENT) == DONE)
                    player->CastSpell(player, SPELL_SUMMOM_RED_DRAGON_BUDDY, true);
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                if (type == DATA_MALYGOS_EVENT)
                {
                    switch (state)
                    {
                        case NOT_STARTED:
                            {
                                if (GameObject* go = instance->GetGameObject(platformGUID))
                                    go->Delete();

                                if (GameObject* go = instance->GetGameObject(exitPortalGUID))
                                    go->Delete();

                                if (GameObject* go = instance->GetGameObject(irisGUID))
                                    go->Delete();

                                DespawnCreatureContainer(drakes);
                                instance->SummonGameObject(GO_EXIT_PORTAL, ExitPortalSP);
                                instance->SummonGameObject(GO_NEXUS_RAID_PLATFORM, NexusRaidPlatformSP);
                                instance->SummonGameObject(instance->Is25ManRaid() ? GO_FOCUSING_IRIS_25 : GO_FOCUSING_IRIS_10, FocusingIrisSP);
                            }
                            break;
                        case IN_PROGRESS:
                            DespawnCreatureContainer(drakes);
                            break;
                        case DONE:
                            {
                                if (GameObject* go = instance->GetGameObject(exitPortalGUID))
                                    go->Delete();

                                instance->SummonCreature(NPC_ALEXSTRASZA, AlexstraszaSP);
                                instance->SummonGameObject(GO_EXIT_PORTAL, ExitPortalSP);
                                instance->SummonGameObject(instance->Is25ManRaid() ? GO_HEART_OF_MAGIC_25 : GO_HEART_OF_MAGIC_10, HeartOfMagicSP);
                            }
                            break;
                        default:
                            break;
                    }
                }

                return true;
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_NEXUS_RAID_PLATFORM:
                        platformGUID = go->GetGUID();
                        break;
                    case GO_FOCUSING_IRIS_10:
                    case GO_FOCUSING_IRIS_25:
                        irisGUID = go->GetGUID();
                        break;
                    case GO_EXIT_PORTAL:
                        exitPortalGUID = go->GetGUID();
                        break;
                    case GO_HEART_OF_MAGIC_10:
                    case GO_HEART_OF_MAGIC_25:
                        heartOfMagicGUID = go->GetGUID();
                        break;
                    case GO_ALEXSTRASZA_S_GIFT_10:
                    case GO_ALEXSTRASZA_S_GIFT_25:
                        alexstraszaChestGUID = go->GetGUID();
                        break;
                }
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_MALYGOS:
                        malygosGUID = creature->GetGUID();
                        break;
                    case NPC_ALEXSTRASZA_BUNNY:
                        alexstraszaBunnyGUID = creature->GetGUID();
                        break;
                    case NPC_ALEXSTRASZAS_GIFT:
                        giftBoxBunnyGUID = creature->GetGUID();
                        break;
                    case NPC_WORLD_TRIGGER:
                        worldTriggerGUID = creature->GetGUID();
                        break;
                    case NPC_WYRMREST_SKYTALON:
                        drakes.push_back(creature->GetGUID());
                        break;
                }
            }

            void ProcessEvent(WorldObject* object, uint32 eventId, WorldObject* invoker) override
            {
                switch (eventId)
                {
                    case EVENT_FOCUSING_IRIS:
                        {
                            if (Creature* malygos = instance->GetCreature(malygosGUID))
                                malygos->GetAI()->SetGUID(invoker->GetGUID(), TYPE_ATTACKER);

                            if (Creature* alexstraszaBunny = instance->GetCreature(alexstraszaBunnyGUID))
                                alexstraszaBunny->CastSpell(alexstraszaBunny, SPELL_IRIS_OPENED);

                            if (GameObject* iris = instance->GetGameObject(irisGUID))
                                iris->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE | GO_FLAG_INTERACT_COND);

                            if (GameObject* exitPortal = instance->GetGameObject(exitPortalGUID))
                                exitPortal->Delete();
                        }
                        break;
                    case EVENT_DESTROY_PLATFORM:
                        {
                            if (GameObject* platform = instance->GetGameObject(platformGUID))
                                platform->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_DESTROYED);
                        }
                        break;
                }
            }

            ObjectGuid GetGuidData(uint32 data) const override
            {
                switch (data)
                {
                    case DATA_MALYGOS:
                        return malygosGUID;
                    case DATA_PLATFORM:
                        return platformGUID;
                    case DATA_ALEXSTRASZA_BUNNY_GUID:
                        return alexstraszaBunnyGUID;
                    case DATA_HEART_OF_MAGIC_GUID:
                        return heartOfMagicGUID;
                    case DATA_ALEXSTRASZAS_CHEST_GUID:
                        return alexstraszaChestGUID;
                    case DATA_FOCUSING_IRIS_GUID:
                        return irisGUID;
                    case DATA_GIFT_BOX_BUNNY_GUID:
                        return giftBoxBunnyGUID;
                    case DATA_WORLD_TRIGGER_GUID:
                        return worldTriggerGUID;
                }

                return ObjectGuid::Empty;
            }
        };
};

void AddSC_instance_eye_of_eternity()
{
    new instance_eye_of_eternity();
}

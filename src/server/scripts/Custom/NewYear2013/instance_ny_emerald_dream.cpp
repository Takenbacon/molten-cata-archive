#include "new_year_events.h"
#include "ScriptMgr.h"
#include "InstanceScript.h"
#include "WorldPacket.h"
#include "Opcodes.h"
#include "Map.h"
#include "Player.h"
#include "Creature.h"
#include "GameObject.h"

class instance_ny_emerald_dream : public InstanceMapScript
{
    public:
        instance_ny_emerald_dream() : InstanceMapScript("instance_ny_emerald_dream", 169) { }

        InstanceScript* GetInstanceScript(InstanceMap* map) const
        {
            return new map_script(map);
        }

        struct map_script : public InstanceScript
        {
            map_script(Map* map) : InstanceScript(map)
            {
                SetBossNumber(1);
                _kingSpawned = false;
                _cowsToKill = COW_KILL_THRESHOLD;
            }

            WorldPacket BuildSoundPacket(uint32 SoundID)
            {
                WorldPacket data;
                data.Initialize(SMSG_PLAY_SOUND, 4);
                data << uint32(SoundID);
                data << uint64(0);

                return data;
            }

            WorldPacket BuildMessagePacket(std::string const& msg, ChatMsg type = CHAT_MSG_RAID_BOSS_EMOTE)
            {
                WorldPacket data(SMSG_MESSAGECHAT, 200);

                data << (uint8)type;
                data << (uint32)LANG_UNIVERSAL;
                data << (uint64)0;
                data << (uint32)0;                                     // 2.1.0
                data << (uint32)1;
                data << (uint8)0;
                data << (uint64)0;
                data << (uint32)(msg.length() + 1);
                data << msg.c_str();
                data << (uint8)0;
                return data;
            }

            void BroadcastMessage(WorldPacket &data)
            {
                const Map::PlayerList & pList = instance->GetPlayers();
                if (pList.isEmpty())
                    return;

                for (Map::PlayerList::const_iterator itr = pList.begin(); itr != pList.end(); ++itr)
                    itr->GetSource()->SendDirectMessage(&data);
            }

            WorldPacket BuildMusicToPlayers(ObjectGuid guid, uint32 musicId) const
            {
                WorldPacket data(SMSG_PLAY_MUSIC, 4);
                data << uint32(musicId);
                data << uint64(guid);

                return data;
            }

            WorldPacket BuildLightOverride(uint32 overrideId, uint32 fadeInTime) const
            {
                WorldPacket data(SMSG_OVERRIDE_LIGHT, 12);
                data << uint32(2488);       // Light.dbc entry (map default)
                data << uint32(overrideId); // Light.dbc entry (override)
                data << uint32(fadeInTime);

                return data;
            }

            WorldPacket BuildWeather(uint32 weather) const
            {
                WorldPacket data(SMSG_WEATHER, 9);
                data << uint32(weather);
                data << float(0.5f);
                data << uint8(0);

                return data;
            }

            void SetData(uint32 type, uint32 id)
            {
                switch (type)
                {
                    case DATA_WEATHER:
                        {
                            WorldPacket data = BuildWeather(id);
                            BroadcastMessage(data);
                            break;
                        }
                    case DATA_LIGHT:
                        {
                            WorldPacket data = BuildLightOverride(id, 5000);
                            BroadcastMessage(data);
                            break;
                        }
                        break;
                    case DATA_MUSIC:
                        {
                            WorldPacket data = BuildMusicToPlayers(ObjectGuid::Empty, id);
                            BroadcastMessage(data);
                            break;
                        }
                        break;
                }
            }

            void SendNotification(const char * text, Player * player)
            {
                WorldPacket data;
                ChatHandler::FillMessageData(&data, player->GetSession(), CHAT_MSG_RAID_BOSS_EMOTE, 0, "chan", player->GetGUID(), text, player);
                player->SendDirectMessage(&data);
            }

            void OnPlayerEnter(Player* player)
            {
                if (_cowsToKill)
                {
                    SendNotification("Eradicate the cows for the |cFFFFFFFFCow King|r to appear!", player);
                    char str[2048];
                    sprintf(str, "|cFFFF9A20Remaining Cows:|r |cFFFFFFFF%u|r", _cowsToKill);
                    SendNotification(str, player);
                }

                WorldPacket data = BuildLightOverride(2488, 5000);
                player->SendDirectMessage(&data);
                data = BuildWeather(WEATHER_STATE_LIGHT_SNOW);
                player->SendDirectMessage(&data);
            }

            void OnCreatureCreate(Creature* creature)
            {
                if (creature->GetEntry() == NPC_TRIGGER)
                {
                    creature->setActive(true);
                    creature->CastSpell(creature, SPELL_TRIGGER_VISUAL, true);
                }
                else if (creature->GetEntry() == NPC_COW_KING)
                {
                    _kingGUID = creature->GetGUID();
                    if (_cowsToKill)
                    {
                        creature->SetVisible(false);
                        creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        creature->SetReactState(REACT_PASSIVE);
                    }
                }
            }

            void OnGameObjectCreate(GameObject * go)
            {
                if (go->GetEntry() == GO_LOOT_CHEST)
                {
                    go->setActive(true);
                    _lootGUID = go->GetGUID();
                    go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                }
                else if (go->GetEntry() == 203034) // Tree next to the chest
                {
                    go->setActive(true);
                    go->SetFloatValue(OBJECT_FIELD_SCALE_X, 2.0f);
                }
            }

            ObjectGuid GetGuidData(uint32 type) const
            {
                if (type == DATA_LOOT_CHEST)
                    return _lootGUID;
                return ObjectGuid::Empty;
            }

            void OnUnitDeath(Unit* victim)
            {
                if (victim->GetEntry() == NPC_COW && _cowsToKill)
                {
                    --_cowsToKill;
                    if (_cowsToKill >= 5 && _cowsToKill % 5 == 0)
                    {
                        char str[2048];
                        sprintf(str, "|cFFFF9A20Remaining cows:|r |cFFFFFFFF%u|r", _cowsToKill);

                        const Map::PlayerList & pList = instance->GetPlayers();

                        for (Map::PlayerList::const_iterator itr = pList.begin(); itr != pList.end(); ++itr)
                            SendNotification(str, itr->GetSource());

                        WorldPacket sound = BuildSoundPacket(3439);
                        BroadcastMessage(sound);
                    }
                    else if (_cowsToKill && _cowsToKill < 5)
                    {
                        char str[2048];
                        sprintf(str, "|cFFFF9A20Only |cFFFFFFFF%u|r cows remain!|r", _cowsToKill);

                        const Map::PlayerList & pList = instance->GetPlayers();

                        for (Map::PlayerList::const_iterator itr = pList.begin(); itr != pList.end(); ++itr)
                            SendNotification(str, itr->GetSource());
                    }
                    else if (!_cowsToKill)
                    {
                        char str[2048];
                        sprintf(str, "The Cow King is about to appear to protect his |cFFFFFFFFDark Chest of Wonders|r!");

                        const Map::PlayerList & pList = instance->GetPlayers();

                        for (Map::PlayerList::const_iterator itr = pList.begin(); itr != pList.end(); ++itr)
                            SendNotification(str, itr->GetSource());

                        WorldPacket sound = BuildSoundPacket(8454);
                        if (Creature* creature = instance->GetCreature(_kingGUID))
                        {
                            creature->SetVisible(true);
                            creature->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            creature->SetReactState(REACT_AGGRESSIVE);
                        }
                        BroadcastMessage(sound);
                    }

                    if (!(_cowsToKill % 10) || !_cowsToKill)
                        SaveToDB();
                }
            }

            bool SetBossState(uint32 type, EncounterState state)
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                if (state != DONE)
                   return true;

                if (type == DATA_COW_KING)
                {
                    DoRespawnGameObject(_lootGUID, 7 * DAY);
                    if (GameObject * go = instance->GetGameObject(_lootGUID))
                    {
                        go->SetDynFlags(GO_DYNFLAG_LO_ACTIVATE | GO_DYNFLAG_LO_SPARKLE);
                        go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    }
                }

                return true;
            }

            std::string GetSaveData()
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;
                saveStream << "N Y " << GetBossSaveData() << _cowsToKill;

                OUT_SAVE_INST_DATA_COMPLETE;
                return saveStream.str();
            }

            void Load(const char* str)
            {
                if (!str)
                {
                    OUT_LOAD_INST_DATA_FAIL;
                    return;
                }

                OUT_LOAD_INST_DATA(str);

                char dataHead1, dataHead2;

                std::istringstream loadStream(str);
                loadStream >> dataHead1 >> dataHead2;

                if (dataHead1 == 'N' && dataHead2 == 'Y')
                {
                    for (uint32 i = 0; i < 1; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;
                        if (tmpState == IN_PROGRESS || tmpState > SPECIAL)
                            tmpState = NOT_STARTED;
                        SetBossState(i, EncounterState(tmpState));
                    }

                    loadStream >> _cowsToKill;
                }
                else
                    OUT_LOAD_INST_DATA_FAIL;

                OUT_LOAD_INST_DATA_COMPLETE;
            }

        private:
            bool _kingSpawned;
            ObjectGuid _kingGUID;
            uint32 _cowsToKill;
            ObjectGuid _lootGUID;
        };
};

void AddSC_instance_ny_emerald_dream()
{
    new instance_ny_emerald_dream();
}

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

/* ScriptData
SDName: instance_stratholme
SD%Complete: 50
SDComment: In progress. Undead side 75% implemented. Save/load not implemented.
SDCategory: Stratholme
EndScriptData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "InstanceScript.h"
#include "stratholme.h"

enum Misc
{
    MAX_ENCOUNTER           = 7
};

enum InstanceEvents
{
    EVENT_BARON_RUN         = 1,
    EVENT_SLAUGHTER_SQUARE  = 2
};

class instance_stratholme : public InstanceMapScript
{
    public:
        instance_stratholme() : InstanceMapScript("instance_stratholme", 329) { }

        struct instance_stratholme_InstanceMapScript : public InstanceScript
        {
            instance_stratholme_InstanceMapScript(Map* map) : InstanceScript(map)
            {
                SetHeaders(DataHeader);
                for (uint8 i = 0; i < MAX_ENCOUNTER; ++i)
                    EncounterStates[i] = NOT_STARTED;

                for (uint8 i = 0; i < 5; ++i)
                    IsSilverHandDead[i] = false;

                SetBossNumber(MAX_ENCOUNTER);

                PostBoxesOpened = 0;
                AbominationCount = 0;

                TimmyIsSummoned = false;

                CrusaderSquare.clear();
            }

            uint32 EncounterStates[MAX_ENCOUNTER];

            uint16 PostBoxesOpened;
            uint16 DeadCrusaders;
            uint16 AbominationCount;

            bool IsSilverHandDead[5];

            bool TimmyIsSummoned;
            
            ObjectGuid serviceEntranceGUID;
            ObjectGuid gauntletGate1GUID;
            ObjectGuid ziggurat1GUID;
            ObjectGuid ziggurat2GUID;
            ObjectGuid ziggurat3GUID;
            ObjectGuid ziggurat4GUID;
            ObjectGuid ziggurat5GUID;
            ObjectGuid portGauntletGUID;
            ObjectGuid portSlaugtherGUID;
            ObjectGuid portElderGUID;

            ObjectGuid PostBox1;
            ObjectGuid PostBox2;
            ObjectGuid PostBox3;
            ObjectGuid PostBox4;
            ObjectGuid PostBox5;
            ObjectGuid PostBox6;

            GuidVector CrusaderSquare;

            ObjectGuid baronGUID;
            ObjectGuid ysidaTriggerGUID;
            GuidSet crystalsGUID;
            EventMap events;

            bool StartSlaugtherSquare()
            {
                //change to DONE when crystals implemented
                if (EncounterStates[1] == DONE && EncounterStates[2] == DONE && EncounterStates[3] == DONE)
                {
                    HandleGameObject(portGauntletGUID, true);
                    HandleGameObject(portSlaugtherGUID, true);
                    return true;
                }
                return false;
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_BARON:
                        baronGUID = creature->GetGUID();
                        break;
                    case NPC_YSIDA_TRIGGER:
                        ysidaTriggerGUID = creature->GetGUID();
                        break;
                    case NPC_CRYSTAL:
                        crystalsGUID.insert(creature->GetGUID());
                        break;
                    case NPC_ABOM_BILE:
                    case NPC_ABOM_VENOM:
                        AbominationCount++;
                        break;
                    case 10418:
                    case 10420:
                    case 10424:
                    case 10489:
                        CrusaderSquare.push_back(creature->GetGUID());
                        break;
                }
            }

            void OnUnitDeath(Unit* dead)
            {
                if (dead->GetTypeId() == TYPEID_UNIT && (dead->GetEntry() == NPC_ABOM_BILE || dead->GetEntry() == NPC_ABOM_VENOM))
                {
                    AbominationCount--;
                    if (!AbominationCount)
                    {
                        if (Creature* pBaron = instance->GetCreature(baronGUID))
                            if (Creature* ramstein = pBaron->SummonCreature(NPC_RAMSTEIN, 4032.84f, -3390.24f, 119.73f, 4.71f, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 1800000))
                                ramstein->GetMotionMaster()->MovePoint(0, SlaughterSquarePos);

                        HandleGameObject(ziggurat4GUID, true);
                        HandleGameObject(ziggurat5GUID, true);
                    }
                }
            }

            void OnCreatureRemove(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_CRYSTAL:
                        crystalsGUID.erase(creature->GetGUID());
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_SERVICE_ENTRANCE:
                        serviceEntranceGUID = go->GetGUID();
                        break;
                    case GO_GAUNTLET_GATE1:
                        //weird, but unless flag is set, client will not respond as expected. DB bug?
                        go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED);
                        gauntletGate1GUID = go->GetGUID();
                        break;
                    case GO_ZIGGURAT1:
                        ziggurat1GUID = go->GetGUID();
                        if (GetData(TYPE_BARONESS) == IN_PROGRESS)
                            HandleGameObject(ObjectGuid::Empty, true, go);
                        break;
                    case GO_ZIGGURAT2:
                        ziggurat2GUID = go->GetGUID();
                        if (GetData(TYPE_NERUB) == IN_PROGRESS)
                            HandleGameObject(ObjectGuid::Empty, true, go);
                        break;
                    case GO_ZIGGURAT3:
                        ziggurat3GUID = go->GetGUID();
                        if (GetData(TYPE_PALLID) == IN_PROGRESS)
                            HandleGameObject(ObjectGuid::Empty, true, go);
                        break;
                    case GO_ZIGGURAT4:
                        ziggurat4GUID = go->GetGUID();
                        if (GetData(TYPE_BARON) == DONE || GetData(TYPE_RAMSTEIN) == DONE)
                            HandleGameObject(ObjectGuid::Empty, true, go);
                        break;
                    case GO_ZIGGURAT5:
                        ziggurat5GUID = go->GetGUID();
                        if (GetData(TYPE_BARON) == DONE || GetData(TYPE_RAMSTEIN) == DONE)
                            HandleGameObject(ObjectGuid::Empty, true, go);
                        break;
                    case GO_PORT_GAUNTLET:
                        portGauntletGUID = go->GetGUID();
                        if (GetData(TYPE_BARONESS) == IN_PROGRESS && GetData(TYPE_NERUB) == IN_PROGRESS && GetData(TYPE_PALLID) == IN_PROGRESS)
                            HandleGameObject(ObjectGuid::Empty, true, go);
                        break;
                    case GO_PORT_SLAUGTHER:
                        portSlaugtherGUID = go->GetGUID();
                        if (GetData(TYPE_BARONESS) == IN_PROGRESS && GetData(TYPE_NERUB) == IN_PROGRESS && GetData(TYPE_PALLID) == IN_PROGRESS)
                            HandleGameObject(ObjectGuid::Empty, true, go);
                        break;
                    case GO_PORT_ELDERS:
                        portElderGUID = go->GetGUID();
                        break;
                    case GO_POSTBOX1:
                        PostBox1 = go->GetGUID();
                        break;
                    case GO_POSTBOX2:
                        PostBox2 = go->GetGUID();
                        break;
                    case GO_POSTBOX3:
                        PostBox3 = go->GetGUID();
                        break;
                    case GO_POSTBOX4:
                        PostBox4 = go->GetGUID();
                        break;
                    case GO_POSTBOX5:
                        PostBox5 = go->GetGUID();
                        break;
                    case GO_POSTBOX6:
                        PostBox6 = go->GetGUID();
                        break;
                }
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                    case TYPE_BARONESS:
                        EncounterStates[1] = state;
                        if (state == DONE)
                        {
                            HandleGameObject(ziggurat1GUID, true);
                            StartSlaugtherSquare();
                        }
                        break;
                    case TYPE_NERUB:
                        EncounterStates[2] = state;
                        if (state == DONE)
                        {
                            HandleGameObject(ziggurat2GUID, true);
                            StartSlaugtherSquare();
                        }
                        break;
                    case TYPE_PALLID:
                        EncounterStates[3] = state;
                        if (state == DONE)
                        {
                            HandleGameObject(ziggurat3GUID, true);
                            StartSlaugtherSquare();
                        }
                        break;
                    case TYPE_RAMSTEIN:
                        EncounterStates[4] = state;
                        if (state == IN_PROGRESS)
                            HandleGameObject(portGauntletGUID, false);
                        else if (state == NOT_STARTED)
                            HandleGameObject(portGauntletGUID, true);
                        else if (state == DONE)
                        {
                            HandleGameObject(portGauntletGUID, true);
                            if (Creature* baron = instance->GetCreature(baronGUID))
                            {
                                Position entrance = { 4032.84f, -3390.24f, 119.73f, 4.71f };
                                for (uint8 i = 0; i < 4; ++i)
                                    if (Creature* guard = baron->SummonCreature(NPC_BLACK_GUARD, baron->GetRandomPoint(entrance, 5.0f), TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 1800000))
                                        if (Unit* target = guard->SelectNearestPlayer(100.0f))
                                            guard->AI()->AttackStart(target);
                            }
                        }
                        break;
                    case TYPE_BARON:
                        if (state == IN_PROGRESS)
                        {
                            HandleGameObject(ziggurat4GUID, false);
                            HandleGameObject(ziggurat5GUID, false);
                        }
                        else if (state == NOT_STARTED)
                        {
                            HandleGameObject(ziggurat4GUID, true);
                            HandleGameObject(ziggurat5GUID, true);
                        }
                        else if (state == DONE)
                        {
                            EncounterStates[5] = state;
                            HandleGameObject(ziggurat4GUID, true);
                            HandleGameObject(ziggurat5GUID, true);
                            HandleGameObject(portGauntletGUID, true);
                            if (GetData(DATA_BARON_RUN) == IN_PROGRESS)
                            {
                                DoRemoveAurasDueToSpellOnPlayers(SPELL_BARON_ULTIMATUM);

                                if (Creature* baron = instance->GetCreature(baronGUID))
                                    if (Player* player = baron->GetLootRecipient())
                                        player->GroupEventHappens(QUEST_DEAD_MAN_PLEA, baron);

                                SetData(DATA_BARON_RUN, DONE);
                            }
                        }
                        break;
                }
                return true;
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case DATA_BARON_RUN:
                        switch (data)
                        {
                            case IN_PROGRESS:
                                if (EncounterStates[0] == IN_PROGRESS || EncounterStates[0] == FAIL)
                                    break;
                                EncounterStates[0] = data;
                                events.ScheduleEvent(EVENT_BARON_RUN, 2700000);
                                break;
                            case FAIL:
                                DoRemoveAurasDueToSpellOnPlayers(SPELL_BARON_ULTIMATUM);
                                EncounterStates[0] = data;
                                break;
                            case DONE:
                                EncounterStates[0] = data;
                                if (Creature* ysidaTrigger = instance->GetCreature(ysidaTriggerGUID))
                                {
                                    Position ysidaPos = ysidaTrigger->GetPosition();
                                    if (Creature* ysida = ysidaTrigger->SummonCreature(NPC_YSIDA, ysidaPos, TEMPSUMMON_TIMED_DESPAWN, 1800000))
                                        ysida->GetMotionMaster()->MovePoint(0, BaronZigguratPos);
                                }
                                events.CancelEvent(EVENT_BARON_RUN);
                                break;
                        }
                        break;
                    case DATA_POST_BOXES:
                        PostBoxesOpened++;
                        if (PostBoxesOpened == 3)
                        {
                            switch (data)
                            {
                            case 1:
                                if (GameObject* go = instance->GetGameObject(PostBox1))
                                    go->SummonCreature(NPC_POSTMASTER_MALOWN, go->GetRandomNearPosition(10));
                                break;
                            case 2:
                                if (GameObject* go = instance->GetGameObject(PostBox2))
                                    go->SummonCreature(NPC_POSTMASTER_MALOWN, go->GetRandomNearPosition(10));
                                break;
                            case 3:
                                if (GameObject* go = instance->GetGameObject(PostBox3))
                                    go->SummonCreature(NPC_POSTMASTER_MALOWN, go->GetRandomNearPosition(10));
                                break;
                            case 4:
                                if (GameObject* go = instance->GetGameObject(PostBox4))
                                    go->SummonCreature(NPC_POSTMASTER_MALOWN, go->GetRandomNearPosition(10));
                                break;
                            case 5:
                                if (GameObject* go = instance->GetGameObject(PostBox5))
                                    go->SummonCreature(NPC_POSTMASTER_MALOWN, go->GetRandomNearPosition(10));
                                break;
                            case 6:
                                if (GameObject* go = instance->GetGameObject(PostBox6))
                                    go->SummonCreature(NPC_POSTMASTER_MALOWN, go->GetRandomNearPosition(10));
                                break;
                            }
                        }
                        break;
                    case DATA_TIMMY:
                        if (!TimmyIsSummoned)
                        {
                            DeadCrusaders = 0;
                            for (GuidVector::const_iterator i = CrusaderSquare.begin(); i != CrusaderSquare.end(); ++i)
                            {
                                if (Creature* creature = instance->GetCreature(*i))
                                    if (creature->isDead())
                                        DeadCrusaders++;
                            }

                            if (DeadCrusaders == 12)
                            {
                                Position Pos1 = { 3681.9538f, -3220.6791f, 127.1758f, 1.9945f };
                                Position Pos2 = { 3670.8271f, -3187.3154f, 126.2095f, 3.6510f };
                                if (Creature* timmy = instance->SummonCreature(NPC_TIMMY_THE_CRUEL, Pos1))
                                {
                                    TimmyIsSummoned = true;
                                    timmy->GetMotionMaster()->MovePoint(0, Pos2);
                                }
                            }
                        }
                        break;
                    case TYPE_SH_AELMAR:
                        IsSilverHandDead[0] = (data) ? true : false;
                        break;
                    case TYPE_SH_CATHELA:
                        IsSilverHandDead[1] = (data) ? true : false;
                        break;
                    case TYPE_SH_GREGOR:
                        IsSilverHandDead[2] = (data) ? true : false;
                        break;
                    case TYPE_SH_NEMAS:
                        IsSilverHandDead[3] = (data) ? true : false;
                        break;
                    case TYPE_SH_VICAR:
                        IsSilverHandDead[4] = (data) ? true : false;
                        break;
                }

                if (data == DONE)
                    SaveToDB();
            }

            std::string GetSaveData() override
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;
                saveStream << EncounterStates[0] << ' ' << EncounterStates[1] << ' ' << EncounterStates[2] << ' '
                    << EncounterStates[3] << ' ' << EncounterStates[4] << ' ' << EncounterStates[5];

                OUT_SAVE_INST_DATA_COMPLETE;
                return saveStream.str();
            }

            void Load(const char* in) override
            {
                if (!in)
                {
                    OUT_LOAD_INST_DATA_FAIL;
                    return;
                }

                OUT_LOAD_INST_DATA(in);

                std::istringstream loadStream(in);
                loadStream >> EncounterStates[0] >> EncounterStates[1] >> EncounterStates[2] >> EncounterStates[3]
                >> EncounterStates[4] >> EncounterStates[5];

                // Do not reset 1, 2 and 3. they are not set to done, yet .
                if (EncounterStates[0] == IN_PROGRESS)
                    EncounterStates[0] = NOT_STARTED;
                if (EncounterStates[4] == IN_PROGRESS)
                    EncounterStates[4] = NOT_STARTED;
                if (EncounterStates[5] == IN_PROGRESS)
                    EncounterStates[5] = NOT_STARTED;

                OUT_LOAD_INST_DATA_COMPLETE;
            }

            uint32 GetData(uint32 type) const override
            {
                  switch (type)
                  {
                      case TYPE_SH_QUEST:
                          if (IsSilverHandDead[0] && IsSilverHandDead[1] && IsSilverHandDead[2] && IsSilverHandDead[3] && IsSilverHandDead[4])
                              return 1;
                          return 0;
                      case DATA_BARON_RUN:
                          return EncounterStates[0];
                      case TYPE_BARONESS:
                          return EncounterStates[1];
                      case TYPE_NERUB:
                          return EncounterStates[2];
                      case TYPE_PALLID:
                          return EncounterStates[3];
                      case TYPE_RAMSTEIN:
                          return EncounterStates[4];
                      case TYPE_BARON:
                          return EncounterStates[5];
                  }
                  return 0;
            }

            ObjectGuid GetGuidData(uint32 data) const override
            {
                switch (data)
                {
                    case DATA_BARON:
                        return baronGUID;
                    case DATA_YSIDA_TRIGGER:
                        return ysidaTriggerGUID;
                }
                return ObjectGuid::Empty;
            }

            void Update(uint32 diff) override
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BARON_RUN:
                            if (GetData(DATA_BARON_RUN) != DONE)
                                SetData(DATA_BARON_RUN, FAIL);
                            break;
                    }
                }
            }
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_stratholme_InstanceMapScript(map);
        }
};

void AddSC_instance_stratholme()
{
    new instance_stratholme();
}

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

#include "InstanceScript.h"
#include "sunken_temple.h"

enum Gameobject
{
    GO_ATALAI_STATUE1           = 148830,
    GO_ATALAI_STATUE2           = 148831,
    GO_ATALAI_STATUE3           = 148832,
    GO_ATALAI_STATUE4           = 148833,
    GO_ATALAI_STATUE5           = 148834,
    GO_ATALAI_STATUE6           = 148835,
    GO_ATALAI_IDOL              = 148838,
    GO_ATALAI_LIGHT1            = 148883,
    GO_ATALAI_LIGHT2            = 148937,
    GO_ALTAR_OF_HAKKAR          = 148836,
    GO_FORCEFIELD               = 149431,

    GO_HAKKAR_EVENT_DOOR_1      = 149432,
    GO_HAKKAR_EVENT_DOOR_2      = 149433,
    GO_HAKKAR_EVENT_GLYPH       = 148998,
    GO_HAKKAR_EVENT_SPFOCUS     = 148422
};

enum CreatureIds
{
    NPC_MALFURION_STORMRAGE     = 15362,
    BOSS_ATALALARION            = 8580,
    BOSS_JAMMALAN_THE_PROPHET   = 5710,
    BOSS_SHADE_OF_ERANIKUS      = 5709,

    NPC_HAKKARI_MINION          = 8437,
    NPC_SHADE_OF_HAKKAR         = 8440,
    NPC_HAKKARI_BLOODKEEPER     = 8497,
    NPC_NIGHTMARE_SUPPRESSOR    = 8497,
    NPC_AVATAR_OF_HAKKAR        = 8443
};

const Position glyphSP[8] =
{
    { -460.2147f, 257.9296f, -90.5623f, 1.0834f },
    { -450.9333f, 268.2295f, -90.5631f, 2.8529f },
    { -450.5560f, 279.9489f, -90.5720f, 3.4694f },
    { -460.9648f, 290.4712f, -90.5984f, 4.2516f },
    { -474.3112f, 289.2471f, -90.5833f, 5.2789f },
    { -482.8314f, 279.2376f, -90.6321f, 5.9615f },
    { -481.7411f, 265.3138f, -90.5831f, 0.6632f },
    { -473.5844f, 258.0231f, -90.5601f, 1.1415f }
};

const Position hakkarSP = { -466.7594f, 272.3706f, -90.4425f, 0.0f };

const Position suppressorSP[2] =
{
    { -433.9802f, 274.4647f, -90.8265f, 3.1833f },
    { -505.9426f, 276.2360f, -90.8272f, 6.2300f }
};

enum Events
{
    EVENT_SUMMON_HAKKARI_BLOODKEEPER    = 1,
    EVENT_SUMMON_HAKKARI_MINION         = 2,
    EVENT_SUMMON_NIGHTMARE_SUPPRESSOR   = 3,
    EVENT_CHECK_RESET                   = 4
};

class instance_sunken_temple : public InstanceMapScript
{
public:
    instance_sunken_temple() : InstanceMapScript("instance_sunken_temple", 109) { }

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_sunken_temple_InstanceMapScript(map);
    }

    struct instance_sunken_temple_InstanceMapScript : public InstanceScript
    {
        instance_sunken_temple_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            State = 0;
            RehearseState = 0;
            RehearseTimer = 2000;
            GuardianCount = 0;
            dataHakkarEvent = NOT_STARTED;
            hakkarFlameCount = 0;

            s1 = false;
            s2 = false;
            s3 = false;
            s4 = false;
            s5 = false;
            s6 = false;
        }

        ObjectGuid GOAtalaiStatue1;
        ObjectGuid GOAtalaiStatue2;
        ObjectGuid GOAtalaiStatue3;
        ObjectGuid GOAtalaiStatue4;
        ObjectGuid GOAtalaiStatue5;
        ObjectGuid GOAtalaiStatue6;
        ObjectGuid GOAtalaiIdol;
        ObjectGuid GOAltarOfHakkar;
        ObjectGuid GOForceField;
        ObjectGuid CJammalan;
        ObjectGuid CEranikus;
        ObjectGuid hakkarEventDoor1;
        ObjectGuid hakkarEventDoor2;
        ObjectGuid hakkarEventSPFocus;
        ObjectGuid shadeOfHakkarGuid;
        ObjectGuid avatarOfHakkarGuid;
        GuidVector glyphsGUIDs;
        GuidVector GOAtalaiLight;
        GuidVector GOAtalaiStatue;
        GuidVector CJammalansRoom;
        GuidVector CDragonkins;

        uint32 State;
        uint16 RehearseState;
        uint32 RehearseTimer;
        uint16 GuardianCount;
        uint8 dataHakkarEvent;
        uint8 hakkarFlameCount;

        EventMap events;

        bool s1;
        bool s2;
        bool s3;
        bool s4;
        bool s5;
        bool s6;

        void OnGameObjectCreate(GameObject* go) override
        {
            switch (go->GetEntry())
            {
                case GO_ATALAI_STATUE1:         GOAtalaiStatue1 = go->GetGUID();        break;
                case GO_ATALAI_STATUE2:         GOAtalaiStatue2 = go->GetGUID();        break;
                case GO_ATALAI_STATUE3:         GOAtalaiStatue3 = go->GetGUID();        break;
                case GO_ATALAI_STATUE4:         GOAtalaiStatue4 = go->GetGUID();        break;
                case GO_ATALAI_STATUE5:         GOAtalaiStatue5 = go->GetGUID();        break;
                case GO_ATALAI_STATUE6:         GOAtalaiStatue6 = go->GetGUID();        break;
                case GO_ATALAI_IDOL:            GOAtalaiIdol = go->GetGUID();           break;
                case GO_ATALAI_LIGHT1:          GOAtalaiLight.push_back(go->GetGUID()); break;
                case GO_ALTAR_OF_HAKKAR:        GOAltarOfHakkar = go->GetGUID();        break;
                case GO_FORCEFIELD:             GOForceField = go->GetGUID();           break;
                case GO_HAKKAR_EVENT_DOOR_1:    hakkarEventDoor1 = go->GetGUID();       break;
                case GO_HAKKAR_EVENT_DOOR_2:    hakkarEventDoor2 = go->GetGUID();       break;
                case GO_HAKKAR_EVENT_SPFOCUS:   hakkarEventSPFocus = go->GetGUID();     break;
                case GO_HAKKAR_EVENT_GLYPH:     glyphsGUIDs.push_back(go->GetGUID());   break;
            }
        }

        void OnCreatureCreate(Creature* creature) override
        {
            switch (creature->GetEntry())
            {
                case BOSS_JAMMALAN_THE_PROPHET:
                    CJammalan = creature->GetGUID();
                    break;
                    // In Jammal'an's room
                case 8317:
                case 5271:
                case 5273:
                case 5263:
                    CJammalansRoom.push_back(creature->GetGUID());
                    break;
                case BOSS_SHADE_OF_ERANIKUS:
                    CEranikus = creature->GetGUID();
                    creature->SetStandState(UNIT_STAND_STATE_SLEEP);
                    break;
                case 5280:
                case 5277:
                case 5283:
                case 8319:
                case 8497:
                case 5721:
                case 5720:
                case 5722:
                case 5719:
                    CDragonkins.push_back(creature->GetGUID());
                    break;
                case NPC_SHADE_OF_HAKKAR:
                    shadeOfHakkarGuid = creature->GetGUID();
                    break;
                case NPC_AVATAR_OF_HAKKAR:
                    avatarOfHakkarGuid = creature->GetGUID();
                    break;
            }
        }

        void OnUnitDeath(Unit* unit) override
        {
            Creature* creature = unit->ToCreature();

            if (!creature)
                return;

            if (creature->GetEntry() == BOSS_JAMMALAN_THE_PROPHET)
            {
                if (Creature* Eranikus = instance->GetCreature(CEranikus))
                {
                    Eranikus->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PACIFIED | UNIT_FLAG_IMMUNE_TO_PC);
                    Eranikus->SetStandState(UNIT_STAND_STATE_STAND);
                }
            }
        }

        void Update(uint32 diff) override // correct order goes form 1-6
        {
            switch (State)
            {
                case GO_ATALAI_STATUE1:
                    if (!s1 && !s2 && !s3 && !s4 && !s5 && !s6)
                    {
                        if (GameObject* pAtalaiStatue1 = instance->GetGameObject(GOAtalaiStatue1))
                        {
                            UseStatue(pAtalaiStatue1);
                            GOAtalaiStatue.push_back(pAtalaiStatue1->GetGUID());
                        }
                        s1 = true;
                        State = 0;
                    }
                    else DeactivateStatues();
                    break;
                case GO_ATALAI_STATUE2:
                    if (s1 && !s2 && !s3 && !s4 && !s5 && !s6)
                    {
                        if (GameObject* pAtalaiStatue2 = instance->GetGameObject(GOAtalaiStatue2))
                        {
                            UseStatue(pAtalaiStatue2);
                            GOAtalaiStatue.push_back(pAtalaiStatue2->GetGUID());
                        }
                        s2 = true;
                        State = 0;
                    }
                    else DeactivateStatues();
                    break;
                case GO_ATALAI_STATUE3:
                    if (s1 && s2 && !s3 && !s4 && !s5 && !s6)
                    {
                        if (GameObject* pAtalaiStatue3 = instance->GetGameObject(GOAtalaiStatue3))
                        {
                            UseStatue(pAtalaiStatue3);
                            GOAtalaiStatue.push_back(pAtalaiStatue3->GetGUID());
                        }
                        s3 = true;
                        State = 0;
                    }
                    else DeactivateStatues();
                    break;
                case GO_ATALAI_STATUE4:
                    if (s1 && s2 && s3 && !s4 && !s5 && !s6)
                    {
                        if (GameObject* pAtalaiStatue4 = instance->GetGameObject(GOAtalaiStatue4))
                        {
                            UseStatue(pAtalaiStatue4);
                            GOAtalaiStatue.push_back(pAtalaiStatue4->GetGUID());
                        }
                        s4 = true;
                        State = 0;
                    }
                    else DeactivateStatues();
                    break;
                case GO_ATALAI_STATUE5:
                    if (s1 && s2 && s3 && s4 && !s5 && !s6)
                    {
                        if (GameObject* pAtalaiStatue5 = instance->GetGameObject(GOAtalaiStatue5))
                        {
                            UseStatue(pAtalaiStatue5);
                            GOAtalaiStatue.push_back(pAtalaiStatue5->GetGUID());
                        }
                        s5 = true;
                        State = 0;
                    }
                    else DeactivateStatues();
                    break;
                case GO_ATALAI_STATUE6:
                    if (s1 && s2 && s3 && s4 && s5 && !s6)
                    {
                        if (GameObject* pAtalaiStatue6 = instance->GetGameObject(GOAtalaiStatue6))
                        {
                            UseStatue(pAtalaiStatue6);
                            UseLastStatue();
                            GOAtalaiStatue.push_back(pAtalaiStatue6->GetGUID());
                        }

                        s6 = true;
                        State = 0;
                    }
                    else DeactivateStatues();
                    break;
            }

            if (RehearseState)
            {
                if (RehearseTimer <= diff)
                {
                    switch (RehearseState)
                    {
                        case 1:
                            if (GameObject* pAtalaiStatue1 = instance->GetGameObject(GOAtalaiStatue1))
                                RehearseStatue(pAtalaiStatue1);
                            break;
                        case 2:
                            if (GameObject* pAtalaiStatue2 = instance->GetGameObject(GOAtalaiStatue2))
                                RehearseStatue(pAtalaiStatue2);
                            break;
                        case 3:
                            if (GameObject* pAtalaiStatue3 = instance->GetGameObject(GOAtalaiStatue3))
                                RehearseStatue(pAtalaiStatue3);
                            break;
                        case 4:
                            if (GameObject* pAtalaiStatue4 = instance->GetGameObject(GOAtalaiStatue4))
                                RehearseStatue(pAtalaiStatue4);
                            break;
                        case 5:
                            if (GameObject* pAtalaiStatue5 = instance->GetGameObject(GOAtalaiStatue5))
                                RehearseStatue(pAtalaiStatue5);
                            break;
                        case 6:
                            if (GameObject* pAtalaiStatue6 = instance->GetGameObject(GOAtalaiStatue6))
                            {
                                RehearseStatue(pAtalaiStatue6);

                                if (GameObject* altar = instance->GetGameObject(GOAltarOfHakkar))
                                    altar->SetUInt32Value(GAMEOBJECT_FLAGS, 0);

                                for (auto& guid : GOAtalaiStatue)
                                {
                                    GameObject* go = instance->GetGameObject(guid);
                                    go->SetUInt32Value(GAMEOBJECT_FLAGS, 0);
                                }
                            }
                            break;
                        case 7:
                            DeactivateStatues();
                            RehearseState = 0;
                            break;
                    }
                }
                else
                    RehearseTimer -= diff;
            }

            events.Update(diff);
            
            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_SUMMON_HAKKARI_BLOODKEEPER:
                        instance->SummonCreature(NPC_HAKKARI_BLOODKEEPER, glyphSP[urand(0, 7)]);
                        break;
                    case EVENT_SUMMON_HAKKARI_MINION:
                        instance->SummonCreature(NPC_HAKKARI_MINION, glyphSP[urand(0, 7)]);
                        events.ScheduleEvent(EVENT_SUMMON_HAKKARI_MINION, 10000);
                        break;
                    case EVENT_SUMMON_NIGHTMARE_SUPPRESSOR:
                        instance->SummonCreature(NPC_NIGHTMARE_SUPPRESSOR, suppressorSP[urand(0, 1)]);
                        events.ScheduleEvent(EVENT_SUMMON_NIGHTMARE_SUPPRESSOR, 90000);
                        break;
                    case EVENT_CHECK_RESET:
                        if (GameObject* focus = instance->GetGameObject(hakkarEventSPFocus))
                        {
                            std::list<Player*>playerlist;
                            GetPlayerListInGrid(playerlist, focus, 45.0f);

                            if (!playerlist.empty())
                                for (auto& player : playerlist)
                                    if (player->IsAlive())
                                    {
                                        events.ScheduleEvent(EVENT_CHECK_RESET, 3000);
                                        return;
                                    }

                            SetData(DATA_HAKKAR_EVENT, FAIL);
                            return;
                        }
                        break;
                }
            }
        };

        void RehearseStatue(GameObject* go)
        {
            DeactivateStatues();
            UseStatue(go);
            GOAtalaiStatue.push_back(go->GetGUID());
            RehearseTimer = 3000;
            RehearseState++;
        }

        void UseStatue(GameObject* go)
        {
            go->SummonGameObject(GO_ATALAI_LIGHT1, go->GetPositionX(), go->GetPositionY(), go->GetPositionZ(), 0, 0, 0, 0, 0, 0);
            go->SetUInt32Value(GAMEOBJECT_FLAGS, 16);
        }

        void DeactivateStatues()
        {
            for (auto& guid : GOAtalaiLight)
            {
                if (GameObject* go = instance->GetGameObject(guid))
                    go->Delete();
            }

            for (auto& guid : GOAtalaiStatue)
                if (GameObject* go = instance->GetGameObject(guid))
                    go->SetUInt32Value(GAMEOBJECT_FLAGS, 0);

            GOAtalaiLight.clear();
            GOAtalaiStatue.clear();

            s1 = false;
            s2 = false;
            s3 = false;
            s4 = false;
            s5 = false;
            s6 = false;

            State = false;
        }

        void UseLastStatue()
        {
            for (auto& guid : GOAtalaiStatue)
                if (GameObject* go = instance->GetGameObject(guid))
                    go->SetUInt32Value(GAMEOBJECT_FLAGS, 16);

            if (GameObject* altar = instance->GetGameObject(GOAltarOfHakkar))
            {
                altar->SetUInt32Value(GAMEOBJECT_FLAGS, 16);
                altar->SummonGameObject(GO_ATALAI_LIGHT2, altar->GetPositionX(), altar->GetPositionY(), altar->GetPositionZ(), 0, 0, 0, 0, 0, 100);
                altar->SummonGameObject(GO_ATALAI_IDOL, -480.3999f, 96.5662f, -189.7299f, 6.1979f, 0, 0, 0, 0, 100);
                altar->SummonCreature(BOSS_ATALALARION, -466.8895f, 95.7582f, -189.7296f, 6.1979f);
            }
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case EVENT_STATE:
                    State = data;
                    break;
                case REHEARSE_STATE:
                    RehearseState = data;
                    if (GameObject* altar = instance->GetGameObject(GOAltarOfHakkar))
                        altar->SetUInt32Value(GAMEOBJECT_FLAGS, 16);
                    break;
                case DATA_FORCEFIELD:
                    if (data == 1)
                    {
                        if (++GuardianCount == 6)
                            if (GameObject* go = instance->GetGameObject(GOForceField))
                                go->Delete();
                    }
                    else if (data == 2)
                    {
                        if (Creature* Jammalan = instance->GetCreature(CJammalan))
                            for (auto& guid : CJammalansRoom)
                                if (Creature* creature = instance->GetCreature(guid))
                                    if (Unit* Victim = Jammalan->GetVictim())
                                        creature->AI()->AttackStart(Victim);
                    }
                    break;
                case DATA_ERANIKUS:
                    if (Creature* Eranikus = instance->GetCreature(CEranikus))
                        for (auto& guid : CDragonkins)
                            if (Creature* creature = instance->GetCreature(guid))
                                if (Unit* Victim = Eranikus->GetVictim())
                                    creature->AI()->AttackStart(Victim);
                    break;
                case DATA_HAKKAR_EVENT:
                    switch (data)
                    {
                        case IN_PROGRESS:
                            if (dataHakkarEvent != NOT_STARTED)
                                return;

                            HandleGameObject(hakkarEventDoor1, false);
                            HandleGameObject(hakkarEventDoor2, false);

                            if (Creature* shade = instance->SummonCreature(NPC_SHADE_OF_HAKKAR, hakkarSP))
                                shade->AI()->Talk(0);

                            events.ScheduleEvent(EVENT_SUMMON_HAKKARI_BLOODKEEPER, 30000);
                            events.ScheduleEvent(EVENT_SUMMON_HAKKARI_MINION, 20000);
                            events.ScheduleEvent(EVENT_CHECK_RESET, 3000);

                            for (uint8 i = 0; i < 8; i++)
                            {
                                instance->SummonGameObject(GO_HAKKAR_EVENT_GLYPH, glyphSP[i].GetPositionX(), glyphSP[i].GetPositionY(), glyphSP[i].GetPositionZ(), glyphSP[i].GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f);
                                instance->SummonCreature(NPC_HAKKARI_MINION, glyphSP[i]);
                            }

                            dataHakkarEvent = data;
                            break;
                        case SPECIAL:
                            if (dataHakkarEvent != IN_PROGRESS)
                                return;

                            if (++hakkarFlameCount == 4)
                            {
                                events.Reset();
                                dataHakkarEvent = data;
                                DespawnCreature(shadeOfHakkarGuid);
                                instance->SummonCreature(NPC_AVATAR_OF_HAKKAR, hakkarSP);
                            }
                            else
                                events.ScheduleEvent(EVENT_SUMMON_HAKKARI_BLOODKEEPER, 0);
                             
                            break;
                        case FAIL:
                            if (Creature* shade = instance->GetCreature(shadeOfHakkarGuid))
                            {
                                shade->AI()->Talk(1);
                                shade->DespawnOrUnsummon();
                            }
                            else
                                DespawnCreature(avatarOfHakkarGuid);

                            // break;
                        case DONE:
                            HandleGameObject(hakkarEventDoor1, true);
                            HandleGameObject(hakkarEventDoor2, true);

                            for (auto& guid : glyphsGUIDs)
                                HandleGameObject(guid, true);

                            events.Reset();
                            dataHakkarEvent = data;
                            SaveToDB();
                            break;
                    }
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == EVENT_STATE)
                return State;

            return 0;
        }

        void WriteSaveDataMore(std::ostringstream& data) override
        {
            data << dataHakkarEvent << " ";
        }

        void ReadSaveDataMore(std::istringstream& data) override
        {
            data >> dataHakkarEvent;
        }
    };
};

void AddSC_instance_sunken_temple()
{
    new instance_sunken_temple();
}

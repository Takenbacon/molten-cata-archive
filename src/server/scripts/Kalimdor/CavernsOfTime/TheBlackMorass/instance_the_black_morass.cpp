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
#include "the_black_morass.h"

class instance_the_black_morass : public InstanceMapScript
{
public:
    instance_the_black_morass() : InstanceMapScript("instance_the_black_morass", 269) { }

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_the_black_morass_InstanceMapScript(map);
    }

    struct instance_the_black_morass_InstanceMapScript : public InstanceScript
    {
        instance_the_black_morass_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            memset(&m_auiEncounter, 0, sizeof(m_auiEncounter));
            SetBossNumber(EncounterCount);
        }

        enum Misc
        {
            SPELL_RIFT_CHANNEL                = 31387,

            RIFT_POSITION_1                   = 0,
            RIFT_POSITION_2,
            RIFT_POSITION_3,
            RIFT_POSITION_4,
            MAX_RIFTS,

            EVENT_OPEN_RIFT                   = 1,

            RIFT_SPAWN_TIMER                  = 120000,
            RIFT_SPAWN_TIMER_PHASE_3          = 60000,

            REST_TIMER                        = 30000
        };
        
        void InitWorldState(bool Enable = true)
        {
            DoUpdateWorldState(WORLD_STATE_BM, Enable ? 1 : 0);
            DoUpdateWorldState(WORLD_STATE_BM_SHIELD, 100);
            DoUpdateWorldState(WORLD_STATE_BM_RIFT, 0);
        }

        void OnPlayerEnter(Player* player) override
        {
            if (GetData(DATA_ENCOUNTER) == IN_PROGRESS)
                return;

            DoUpdateWorldState(WORLD_STATE_BM, 0);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            switch (creature->GetEntry())
            {
                case NPC_MEDIVH:
                    medivhGUID = creature->GetGUID();
                    break;
                case NPC_TIME_KEEPER:
                    if (timeKeeperGUID && instance->GetCreature(timeKeeperGUID) && instance->GetCreature(timeKeeperGUID)->IsAlive())
                        creature->DespawnOrUnsummon();
                    else
                        timeKeeperGUID = creature->GetGUID();
                    break;
            }
        }

        void InitializeAfterLoad() override
        {
            if (GetBossState(BOSS_AEONUS) == DONE)
                SetData(DATA_ENCOUNTER, DONE);
        }
        
        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_ENCOUNTER:
                    m_auiEncounter[DATA_ENCOUNTER] = data;
                    switch (data)
                    {
                        case IN_PROGRESS:
                            events.ScheduleEvent(EVENT_OPEN_RIFT, 15000);
                        case NOT_STARTED:
                            InitWorldState(true);
                            m_auiEncounter[DATA_SHIELD] = 100;
                            m_auiEncounter[DATA_RIFT] = 0;
                            break;
                        case DONE:
                            DoGivePlayersQuestCredit(QUEST_OPENING_PORTAL);
                            DoGivePlayersQuestCredit(QUEST_MASTER_TOUCH);
                            if (Creature* medivh = GetMedivh())
                                medivh->AI()->DoAction(4); // ACTION_OUTRO_1
                            for (uint8 i = 0; i < MAX_RIFTS; i++)
                            {
                                if (Creature* rift = GetRift(i))
                                    rift->DespawnOrUnsummon();
                                rifts[i].Close();
                            }
                            break;
                        case FAIL:
                            events.Reset();
                            for (uint8 i = 0; i < MAX_RIFTS; i++)
                                rifts[i].Close();
                            break;
                    }
                    break;
                // This is set when a rift is closed, data = rift position index
                case DATA_RIFT:
                    {
                        uint8 riftWave = rifts[data].GetWaveIndex();
                        rifts[data].Close();
                        if (riftWave == 6 || riftWave == 12)
                            events.RescheduleEvent(EVENT_OPEN_RIFT, REST_TIMER);
                        else
                        {
                            if (riftWave == 1)
                                if (Creature* medivh = GetMedivh())
                                    medivh->AI()->Talk(1);

                            bool noRifts = true;

                            for (uint8 i = 0; i < MAX_RIFTS; i++)
                                if (!rifts[i].Available())
                                    noRifts = false;

                            if (noRifts)
                                events.RescheduleEvent(EVENT_OPEN_RIFT, 5000);
                        }
                    }
                    break;
                // This is set when Medivh's shield is damaged
                case DATA_SHIELD:
                    DoUpdateWorldState(WORLD_STATE_BM_SHIELD, --m_auiEncounter[DATA_SHIELD]);
                    break;
            }
        }
        
        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_ENCOUNTER:    return m_auiEncounter[DATA_ENCOUNTER];
                case DATA_RIFT:         return m_auiEncounter[DATA_RIFT];
                case DATA_SHIELD:       return m_auiEncounter[DATA_SHIELD];
            }

            return 0;
        }

        ObjectGuid GetGuidData(uint32 data) const override
        {
            if (data == DATA_MEDIVH)
                return medivhGUID;

            return ObjectGuid::Empty;
        }

        uint32 RandRiftProtector() { return urand(0, 1) ? NPC_RIFT_KEEPER : NPC_RIFT_LORD; }

        // If Deja or Temporus are defeated before a wipe, they can't be spawned again, a replacement is spawned instead
        uint32 DejaOrReplacement() { return GetBossState(BOSS_CHRONO_LORD_DEJA) == DONE ? NPC_INFINITE_CHRONO_LORD : NPC_CHRONO_LORD_DEJA; };
        uint32 TemporusOrReplacement() { return GetBossState(BOSS_TEMPORUS) == DONE ? NPC_INFINITE_TIMEREAVER : NPC_TEMPORUS; };

        uint32 SelectProtector(uint8 progress)
        {
            // Random rift protector
            if ((progress < 6) || (progress < 12 && progress > 6) || (progress < 18 && progress > 12))
                return RandRiftProtector();
        
            // Boss waves
            switch (progress / 6)
            {
                case 1:     return DejaOrReplacement();
                case 2:     return TemporusOrReplacement();
                case 3:     return NPC_AEONUS;
            }

            // We should never reach here
            return 0;
        }
        
        // Storage for rift variables
        struct Rift
        {
            Rift() : mRiftIndex(0), mActive(false) {}

            bool Available() { return !mActive; };

            ObjectGuid GetGUID() { return mGuid; };

            uint8 GetWaveIndex() { return mRiftIndex; };

            void Open(uint8 index, ObjectGuid riftGuid)
            {
                mActive = true;
                mRiftIndex = index;
                mGuid = riftGuid;
            }

            void Close()
            {
                mActive = false;
                mGuid.Clear();
                mRiftIndex = 0;
            }
            
        private:
            bool mActive;
            ObjectGuid mGuid;
            uint8 mRiftIndex;
        };

        Creature* GetMedivh() { return instance->GetCreature(medivhGUID); }

        Creature* GetRift(uint8 pos)
        {
            Creature* medivh = GetMedivh();

            if (medivh && rifts[pos].Available())
                return ObjectAccessor::GetCreature(*medivh, rifts[pos].GetGUID());

            return nullptr;
        }

        // Cycles through the 4 positions, starting from a random index, until it finds an available position
        uint8 RandomPosition()
        {
            uint8 index = urand(RIFT_POSITION_1, RIFT_POSITION_4);

            for (uint8 i = index; i < index + MAX_RIFTS; i++)
                if (rifts[i % MAX_RIFTS].Available())
                    return i % MAX_RIFTS;

            return MAX_RIFTS;
        }

        Creature* Summon(uint32 entry, Position pos)
        {
            if (Creature* medivh = GetMedivh())
                if (Creature* summoned = medivh->SummonCreature(entry, pos))
                    return summoned;

            return nullptr;
        }

        // Handles opening/reopening of rifts
        void OpenRift()
        {
            uint8 pos = RandomPosition();

            // If no free position available, undo and return
            if (pos == MAX_RIFTS)
            {
                events.RescheduleEvent(EVENT_OPEN_RIFT, 10000);
                return;
            }

            // Else, open a new rift in a random available position
            uint8 progress = m_auiEncounter[DATA_RIFT] + 1; // Total number of rifts opened (currently and before)

            if (Creature* rift = Summon(NPC_TIME_RIFT, RiftLocations[pos]))
            {
                Position position = rift->GetNearPosition(12.0f, frand(0.0f, float(2 * M_PI)));
                position.m_positionZ = instance->GetWaterOrGroundLevel(position.m_positionX, position.m_positionY, position.m_positionZ);
                
                if (Creature* protector = Summon(SelectProtector(progress), position))
                {
                    // Aeonus is handled in his script
                    if (protector->GetEntry() != NPC_AEONUS)
                    {
                        //protector->SetFacingToObject(rift);
                        protector->SetOrientation(rift->GetOrientation());
                        //protector->CastSpell(rift, SPELL_RIFT_CHANNEL, true);
                        rift->CastSpell(protector, SPELL_RIFT_CHANNEL, true);
                        rift->SetTarget(protector->GetGUID());
                    }
                }

                m_auiEncounter[DATA_RIFT] = progress;
                DoUpdateWorldState(WORLD_STATE_BM_RIFT, progress);

                rifts[pos].Open(progress, rift->GetGUID());
                rift->AI()->SetData(DATA_RIFT, pos);
            }

            // Don't open new rifts as long as there's a boss around
            if (progress == 6 || progress == 12 || progress == 18)
                events.Reset();
            else
                events.ScheduleEvent(EVENT_OPEN_RIFT, progress > 12 ? RIFT_SPAWN_TIMER_PHASE_3 : RIFT_SPAWN_TIMER);
        }

        void Update(uint32 diff) override
        {
            if (m_auiEncounter[DATA_ENCOUNTER] != IN_PROGRESS)
                return;

            events.Update(diff);

            if (events.ExecuteEvent() != EVENT_OPEN_RIFT)
                return;

            OpenRift();
        }

    private:
        uint32 m_auiEncounter[DataCount];
        ObjectGuid medivhGUID;
        ObjectGuid timeKeeperGUID;
        Rift rifts[MAX_RIFTS];
        EventMap events;
    };

};

void AddSC_instance_the_black_morass()
{
    new instance_the_black_morass();
}

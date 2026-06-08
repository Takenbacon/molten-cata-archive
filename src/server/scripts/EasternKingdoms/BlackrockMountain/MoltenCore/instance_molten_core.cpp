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

#include "InstanceScript.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "molten_core.h"
#include "CreatureTextMgr.h"

Position const SummonPositions[10] =
{
    {737.850f, -1145.35f, -120.288f, 4.71368f},
    {744.162f, -1151.63f, -119.726f, 4.58204f},
    {751.247f, -1152.82f, -119.744f, 4.49673f},
    {759.206f, -1155.09f, -120.051f, 4.30104f},
    {755.973f, -1152.33f, -120.029f, 4.25588f},
    {731.712f, -1147.56f, -120.195f, 4.95955f},
    {726.499f, -1149.80f, -120.156f, 5.24055f},
    {722.408f, -1152.41f, -120.029f, 5.33087f},
    {718.994f, -1156.36f, -119.805f, 5.75738f},
    {838.510f, -829.840f, -232.000f, 2.00000f},
};

class instance_molten_core : public InstanceMapScript
{
    public:
        instance_molten_core() : InstanceMapScript("instance_molten_core", 409) { }

        struct instance_molten_core_InstanceMapScript : public InstanceScript
        {
            instance_molten_core_InstanceMapScript(Map* map) : InstanceScript(map)
            {
                SetHeaders(DataHeader);
                SetBossNumber(MAX_ENCOUNTER);
                _executusSchedule = false;
                _ragnarosAddDeaths = 0;
                MagmadarPacksCount = 0;
                MajordomoAddsDead = 0;
                MajordomoAdds.clear();
                MajordomoRespawnGUID.Clear();
            }

            void OnUnitDeath(Unit* unit) override
            {
                Creature* creature = unit->ToCreature();
                if (!creature)
                    return;

                if ((creature->GetEntry() == NPC_FLAMEWAKER_ELITE) || (creature->GetEntry() == NPC_FLAMEWAKER_HEALER))
                {
                    MajordomoAddsDead++;
                }
                else return;

                if (MajordomoAddsDead == 4)
                {
                    MajodormoAddsShouldDispell = true;
                }

                if (MajordomoAddsDead == 8)
                    if (Creature* Majordomo = instance->GetCreature(MajordomoGUID))
                        Majordomo->AI()->DoAction(ACTION_MAJORDOMO_SUBMIT);
            }

            void OnPlayerEnter(Player* /*player*/) override
            {
                if (_executusSchedule)
                    SummonMajordomoExecutus();
                if ((GetBossState(BOSS_MAJORDOMO_EXECUTUS) == DONE) && !instance->GetCreature(RagnarosGUID) && !(GetBossState(BOSS_RAGNAROS) == DONE))
                {
                    SetBossState(NPC_GOLEMAGG_THE_INCINERATOR, DONE);
                    SetBossState(BOSS_RAGNAROS, SPECIAL);
                }
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_GOLEMAGG_THE_INCINERATOR:
                        _golemaggTheIncineratorGUID = creature->GetGUID();
                        break;
                    case NPC_MAJORDOMO_EXECUTUS:
                        MajordomoGUID = creature->GetGUID();
                        break;
                    case NPC_RAGNAROS:
                        RagnarosGUID = creature->GetGUID();
                    default:
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_CACHE_OF_THE_FIRELORD:
                        _cacheOfTheFirelordGUID = go->GetGUID();
                        break;
                    default:
                        break;
                }
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == DATA_RAGNAROS_ADDS)
                {
                    if (data == 1)
                        ++_ragnarosAddDeaths;
                    else if (data == 0)
                        _ragnarosAddDeaths = 0;
                }
                else if (type == DATA_MAGMADAR_PACKS)
                {
                    if (data == IN_PROGRESS)
                    {
                        MagmadarPacksCount++;
                        MagmadarPacksData = data;
                    }
                    else if (data == SPECIAL)
                    {
                        MagmadarPacksCount--;
                        if (!MagmadarPacksCount)
                            MagmadarPacksData = DONE;
                    }
                }
                else if (type == DATA_MAJORDOMO_RESET)
                {
                    for (GuidVector::const_iterator i = MajordomoAdds.begin(); i != MajordomoAdds.end(); ++i)
                    {
                        if (Creature* add = instance->GetCreature(*i))
                            if (!add->IsAlive())
                                add->Respawn();
                    }
                }
                else if (type == DATA_MAJORDOMO_DISPELL)
                {
                    for (GuidVector::const_iterator i = MajordomoAdds.begin(); i != MajordomoAdds.end(); ++i)
                    {
                        if (Creature* creature = instance->GetCreature(*i))
                        {
                            if (creature->GetEntry() == NPC_FLAMEWAKER_HEALER)
                            {
                                if (MajodormoAddsShouldDispell)
                                {
                                    if (creature->HasAuraType(SPELL_AURA_MOD_CONFUSE) || creature->HasAuraType(SPELL_AURA_TRANSFORM) || creature->HasAuraType(SPELL_AURA_MOD_FEAR) || creature->HasAuraType(SPELL_AURA_MOD_DECREASE_SPEED))
                                        creature->CastSpell(creature, 23274, true);
                                }
                                else if (Creature* Majordomo = instance->GetCreature(MajordomoGUID))
                                    if (creature->GetDistance(Majordomo->GetPosition()) >= 40.0f)
                                        if (creature->HasAuraType(SPELL_AURA_MOD_CONFUSE) || creature->HasAuraType(SPELL_AURA_TRANSFORM) || creature->HasAuraType(SPELL_AURA_MOD_FEAR) || creature->HasAuraType(SPELL_AURA_MOD_DECREASE_SPEED))
                                            creature->CastSpell(creature, 23274, true);
                            }
                            else if (creature->GetEntry() == NPC_FLAMEWAKER_ELITE)
                                if (creature->HasAuraType(SPELL_AURA_MOD_CONFUSE) || creature->HasAuraType(SPELL_AURA_TRANSFORM) || creature->HasAuraType(SPELL_AURA_MOD_FEAR) || creature->HasAuraType(SPELL_AURA_MOD_DECREASE_SPEED))
                                    creature->CastSpell(creature, 23274, true);
                        }
                    }
                }
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == DATA_RAGNAROS_ADDS)
                {
                        return _ragnarosAddDeaths;
                }
                else if (type == DATA_MAGMADAR_PACKS)
                {
                    return MagmadarPacksData;
                }
                return 0;
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                switch (type)
                {
                    case BOSS_GOLEMAGG_THE_INCINERATOR:
                        return _golemaggTheIncineratorGUID;
                    case BOSS_MAJORDOMO_EXECUTUS:
                        return MajordomoGUID;
                }

                return ObjectGuid::Empty;
            }

            bool SetBossState(uint32 bossId, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(bossId, state))
                    return false;

                if (state == DONE && bossId < BOSS_MAJORDOMO_EXECUTUS)
                    if (CheckMajordomoExecutus())
                        SummonMajordomoExecutus();

                if (bossId == BOSS_MAJORDOMO_EXECUTUS && state == DONE)
                {
                    if (GetBossState(BOSS_RAGNAROS) != SPECIAL)
                        DoRespawnGameObject(_cacheOfTheFirelordGUID, 7 * DAY);

                    SummonMajordomoExecutus();
                }

                return true;
            }

            void SummonMajordomoExecutus()
            {
                _executusSchedule = false;

                if (GetBossState(BOSS_MAJORDOMO_EXECUTUS) != DONE)
                {
                    if (Creature* Majordomo = instance->SummonCreature(NPC_MAJORDOMO_EXECUTUS, SummonPositions[0]))
                        sCreatureTextMgr->SendChat(Majordomo, 1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_MAP);
                    if (Creature* add = instance->SummonCreature(NPC_FLAMEWAKER_HEALER, SummonPositions[1]))
                        MajordomoAdds.push_back(add->GetGUID());
                    if (Creature* add = instance->SummonCreature(NPC_FLAMEWAKER_HEALER, SummonPositions[2]))
                        MajordomoAdds.push_back(add->GetGUID());
                    if (Creature* add = instance->SummonCreature(NPC_FLAMEWAKER_HEALER, SummonPositions[3]))
                        MajordomoAdds.push_back(add->GetGUID());
                    if (Creature* add = instance->SummonCreature(NPC_FLAMEWAKER_HEALER, SummonPositions[4]))
                        MajordomoAdds.push_back(add->GetGUID());
                    if (Creature* add = instance->SummonCreature(NPC_FLAMEWAKER_ELITE, SummonPositions[5]))
                        MajordomoAdds.push_back(add->GetGUID());
                    if (Creature* add = instance->SummonCreature(NPC_FLAMEWAKER_ELITE, SummonPositions[6]))
                        MajordomoAdds.push_back(add->GetGUID());
                    if (Creature* add = instance->SummonCreature(NPC_FLAMEWAKER_ELITE, SummonPositions[7]))
                        MajordomoAdds.push_back(add->GetGUID());
                    if (Creature* add = instance->SummonCreature(NPC_FLAMEWAKER_ELITE, SummonPositions[8]))
                        MajordomoAdds.push_back(add->GetGUID());
                }
                else if (Creature* creature = instance->GetCreature(MajordomoRespawnGUID))
                {
                    // Just for checking to prevent double spawn
                    return;
                }
                else if (Creature* Majordomo = instance->SummonCreature(NPC_MAJORDOMO_EXECUTUS, RagnarosTelePos))
                {
                    Majordomo->AI()->DoAction(ACTION_START_RAGNAROS_GOSSIP);
                    MajordomoRespawnGUID = Majordomo->GetGUID();
                }
            }

            bool CheckMajordomoExecutus() const
            {
                if (GetBossState(BOSS_RAGNAROS) == DONE)
                    return false;

                for (uint8 i = 0; i < BOSS_MAJORDOMO_EXECUTUS; ++i)
                    if (GetBossState(i) != DONE)
                        return false;

                return true;
            }

            void ReadSaveDataMore(std::istringstream& /*data*/) override
            {
                if (CheckMajordomoExecutus())
                    _executusSchedule = true;
            }

        private:
            ObjectGuid _golemaggTheIncineratorGUID;
            ObjectGuid _cacheOfTheFirelordGUID;
            ObjectGuid MajordomoGUID;
            ObjectGuid MajordomoRespawnGUID;
            ObjectGuid RagnarosGUID;
            GuidVector MajordomoAdds;
            bool  _executusSchedule;
            bool MajodormoAddsShouldDispell;
            uint8 _ragnarosAddDeaths;
            uint32 MagmadarPacksData;
            uint8 MagmadarPacksCount;
            uint8 MajordomoAddsDead;
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_molten_core_InstanceMapScript(map);
        }
};

void AddSC_instance_molten_core()
{
    new instance_molten_core();
}

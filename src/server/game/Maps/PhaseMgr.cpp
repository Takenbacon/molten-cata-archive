/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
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

#include "PhaseMgr.h"
#include "Chat.h"
#include "Group.h"
#include "Language.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "SpellAuraEffects.h"

//////////////////////////////////////////////////////////////////
// Updating

PhaseMgr::PhaseMgr(Player* m_player) :
    m_player(m_player), m_phaseData(m_player), m_updateFlags(0)
{
    _phaseDefinitionStore = sObjectMgr->GetPhaseDefinitionStore();
    _spellPhaseStore = sObjectMgr->GetSpellPhaseStore();
}

void PhaseMgr::Update()
{
    if (IsUpdateInProgress())
        return;

    if (m_updateFlags & PHASE_UPDATE_FLAG_CLIENTSIDE_CHANGED)
    {
        m_phaseData.SendPhaseshiftToPlayer();
        m_player->SetGroupUpdateFlag(GROUP_UPDATE_FLAG_PHASE);
    }

    if (m_updateFlags & PHASE_UPDATE_FLAG_SERVERSIDE_CHANGED)
        m_phaseData.SendPhaseMaskToPlayer();

    m_updateFlags = 0;
}

void PhaseMgr::RemoveUpdateFlag(PhaseUpdateFlag updateFlag)
{
    m_updateFlags &= ~updateFlag;

    if (updateFlag == PHASE_UPDATE_FLAG_ZONE_UPDATE)
    {
        // Update zone changes
        if (m_phaseData.HasActiveDefinitions())
        {
            m_phaseData.ResetDefinitions();
            m_updateFlags |= (PHASE_UPDATE_FLAG_CLIENTSIDE_CHANGED | PHASE_UPDATE_FLAG_SERVERSIDE_CHANGED);
        }

        if (_phaseDefinitionStore->find(m_player->GetZoneId()) != _phaseDefinitionStore->end())
            Recalculate();
    }

    Update();
}

/////////////////////////////////////////////////////////////////
// Notifier

void PhaseMgr::NotifyConditionChanged(PhaseUpdateData const& updateData)
{
    if (NeedsPhaseUpdateWithData(updateData))
    {
        Recalculate();
        Update();
    }
}

//////////////////////////////////////////////////////////////////
// Phasing Definitions

void PhaseMgr::Recalculate()
{
    if (m_phaseData.HasActiveDefinitions())
    {
        m_phaseData.ResetDefinitions();
        m_updateFlags |= (PHASE_UPDATE_FLAG_CLIENTSIDE_CHANGED | PHASE_UPDATE_FLAG_SERVERSIDE_CHANGED);
    }

    PhaseDefinitionMap::const_iterator itr = _phaseDefinitionStore->find(m_player->GetZoneId());
    if (itr == _phaseDefinitionStore->end())
        return;

    for (PhaseDefinitionVector::const_iterator phase = itr->second.begin(); phase != itr->second.end(); ++phase)
    {
        if (CheckDefinition(*phase))
        {
            m_phaseData.AddPhaseDefinition(*phase);

            if (phase->phasemask)
                m_updateFlags |= PHASE_UPDATE_FLAG_SERVERSIDE_CHANGED;

            if (phase->phaseId || phase->terrainswapmap || phase->worldMapAreaId)
                m_updateFlags |= PHASE_UPDATE_FLAG_CLIENTSIDE_CHANGED;

            if (phase->IsLastDefinition())
                break;
        }
    }
}

bool PhaseMgr::CheckDefinition(PhaseDefinition const& phaseDefinition)
{
    ConditionList const* conditions = sConditionMgr->GetConditionsForPhaseDefinition(phaseDefinition.zoneId, phaseDefinition.entry);
    if (!conditions)
        return true;

    ConditionSourceInfo srcInfo(m_player);
    return sConditionMgr->IsObjectMeetToConditions(srcInfo, *conditions);
}

bool PhaseMgr::NeedsPhaseUpdateWithData(PhaseUpdateData const& updateData) const
{
    PhaseDefinitionMap::const_iterator itr = _phaseDefinitionStore->find(m_player->GetZoneId());
    if (itr != _phaseDefinitionStore->end())
    {
        for (PhaseDefinitionVector::const_iterator phase = itr->second.begin(); phase != itr->second.end(); ++phase)
        {
            ConditionList const* conditionList = sConditionMgr->GetConditionsForPhaseDefinition(phase->zoneId, phase->entry);
            if (!conditionList)
                continue;

            for (ConditionList::const_iterator condition = conditionList->begin(); condition != conditionList->end(); ++condition)
                if (updateData.IsConditionRelated(*condition))
                    return true;
        }
    }
    return false;
}

//////////////////////////////////////////////////////////////////
// Auras

void PhaseMgr::RegisterPhasingAuraEffect(AuraEffect const* auraEffect)
{
    PhaseInfo phaseInfo;

    if (auraEffect->GetMiscValue())
    {
        m_updateFlags |= PHASE_UPDATE_FLAG_SERVERSIDE_CHANGED;
        phaseInfo.phasemask = auraEffect->GetMiscValue();
    }
    else
    {
        SpellPhaseStore::const_iterator itr = _spellPhaseStore->find(auraEffect->GetId());
        if (itr != _spellPhaseStore->end())
        {
            if (itr->second.phasemask)
            {
                m_updateFlags |= PHASE_UPDATE_FLAG_SERVERSIDE_CHANGED;
                phaseInfo.phasemask = itr->second.phasemask;
            }

            if (itr->second.terrainswapmap)
                phaseInfo.terrainswapmap = itr->second.terrainswapmap;
        }
    }

    phaseInfo.phaseId = auraEffect->GetMiscValueB();

    if (m_player)
    {
        uint32 mapId = m_player->GetMapId();
        uint32 zoneId = m_player->GetZoneId();

        if (zoneId == 616) // Mount Hyjal
        {
            switch (phaseInfo.phaseId)
            {
                case 194:
                    phaseInfo.terrainswapmap = 719;
                    break;
            }
        }

        if (zoneId == 4720) // Kezan, Lost Isles only
        {
            switch (phaseInfo.phaseId)
            {
                case 180:
                case 181:
                case 182:
                    phaseInfo.terrainswapmap = 661;
                    break;
                case 183:
                case 184:
                case 185:
                    phaseInfo.terrainswapmap = 659;
                    break;
            }
        }

        if (mapId == 654) // Gilneas
        {
            switch (phaseInfo.phaseId)
            {
                case 170:
                case 171:
                case 172:
                case 179:
                case 181:
                case 182:
                    phaseInfo.terrainswapmap = 638;
                    break;
                case 183:
                case 184:
                    phaseInfo.terrainswapmap = 655;
                    break;
                case 186:
                case 187:
                case 188:
                case 191:
                case 189:
                case 190:
                case 194:
                    phaseInfo.terrainswapmap = 656;
                    break;
            }
        }
    }

    if (phaseInfo.NeedsClientSideUpdate())
        m_updateFlags |= PHASE_UPDATE_FLAG_CLIENTSIDE_CHANGED;

    m_phaseData.AddAuraInfo(auraEffect->GetId(), phaseInfo);

    Update();
}

void PhaseMgr::UnRegisterPhasingAuraEffect(AuraEffect const* auraEffect)
{
    m_updateFlags |= m_phaseData.RemoveAuraInfo(auraEffect->GetId());

    Update();
}

//////////////////////////////////////////////////////////////////
// Commands

void PhaseMgr::SendDebugReportToPlayer(Player* const debugger)
{
    ChatHandler(debugger->GetSession()).PSendSysMessage(LANG_PHASING_REPORT_STATUS, m_player->GetName().c_str(), m_player->GetZoneId(), m_player->getLevel(), m_player->GetTeamId(), m_updateFlags);

    PhaseDefinitionMap::const_iterator itr = _phaseDefinitionStore->find(m_player->GetZoneId());
    if (itr == _phaseDefinitionStore->end())
        ChatHandler(debugger->GetSession()).PSendSysMessage(LANG_PHASING_NO_DEFINITIONS, m_player->GetZoneId());
    else
    {
        for (PhaseDefinitionVector::const_iterator phase = itr->second.begin(); phase != itr->second.end(); ++phase)
        {
            if (CheckDefinition(*phase))
                ChatHandler(debugger->GetSession()).PSendSysMessage(LANG_PHASING_SUCCESS, phase->entry, phase->IsNegatingPhasemask() ? "negated Phase" : "Phase", phase->phasemask);
            else
                ChatHandler(debugger->GetSession()).PSendSysMessage(LANG_PHASING_FAILED, phase->phasemask, phase->entry, phase->zoneId);

            if (phase->IsLastDefinition())
            {
                ChatHandler(debugger->GetSession()).PSendSysMessage(LANG_PHASING_LAST_PHASE, phase->phasemask, phase->entry, phase->zoneId);
                break;
            }
        }
    }

    ChatHandler(debugger->GetSession()).PSendSysMessage(LANG_PHASING_LIST, m_phaseData.phasemaskThroughDefinitions, m_phaseData.phasemaskThroughAuras, m_phaseData.customPhasemask);

    ChatHandler(debugger->GetSession()).PSendSysMessage(LANG_PHASING_PHASEMASK, m_phaseData.GetPhaseMaskForSpawn(), m_player->GetPhaseMask());
}

void PhaseMgr::SetCustomPhase(uint32 phaseMask)
{
    m_phaseData.customPhasemask = phaseMask;

    m_updateFlags |= PHASE_UPDATE_FLAG_SERVERSIDE_CHANGED;

    Update();
}

//////////////////////////////////////////////////////////////////
// Phase Data

uint32 PhaseData::GetCurrentPhasemask() const
{
    if (m_player->IsGameMaster())
        return uint32(PHASEMASK_ANYWHERE);

    if (customPhasemask)
        return customPhasemask;

    return GetPhaseMaskForSpawn();
}

uint32 PhaseData::GetPhaseMaskForSpawn() const
{
    uint32 const phase = (phasemaskThroughDefinitions | phasemaskThroughAuras);
    return (phase ? phase : PHASEMASK_NORMAL);
}

void PhaseData::SendPhaseMaskToPlayer()
{
    // Server side update
    uint32 const phasemask = GetCurrentPhasemask();
    if (m_player->GetPhaseMask() == phasemask)
        return;

    m_player->SetPhaseMask(phasemask, false);

    if (m_player->IsVisible())
        m_player->UpdateObjectVisibility();
}

void PhaseData::SendPhaseshiftToPlayer()
{
    // Client side update
    PhaseShiftSet phaseIds;
    PhaseShiftSet terrainswaps;
    PhaseShiftSet worldMapAreaIds;

    for (PhaseInfoMap::const_iterator itr = _spellPhaseInfo.begin(); itr != _spellPhaseInfo.end(); ++itr)
    {
        PhaseInfo const &phaseInfo = itr->second;

        if (phaseInfo.phaseId)
            phaseIds.insert(phaseInfo.phaseId);
        if (phaseInfo.terrainswapmap)
            terrainswaps.insert(phaseInfo.terrainswapmap);
    }

    // Phase Definitions
    for (PhaseDefinitionVector::const_iterator itr = _activePhaseDefinitions.begin(); itr != _activePhaseDefinitions.end(); ++itr)
    {
        PhaseDefinition const *phaseDefinition = *itr;

        if (phaseDefinition->phaseId)
            phaseIds.insert(phaseDefinition->phaseId);
        if (phaseDefinition->terrainswapmap)
            terrainswaps.insert(phaseDefinition->terrainswapmap);
        if (phaseDefinition->worldMapAreaId)
            worldMapAreaIds.insert(phaseDefinition->worldMapAreaId);
    }

    for (auto swap : terrainswaps)
    {
        if (auto mapEntry = sMapStore.LookupEntry(swap))
        {
            if (mapEntry->rootPhaseMap == m_player->GetMapId())
            {
                m_player->SetTerrainswap(swap);
                break;
            }
        }
    }

    m_player->GetSession()->SendSetPhaseShift(phaseIds, terrainswaps, worldMapAreaIds);
}

void PhaseData::GetActivePhases(std::set<uint32>& phases) const
{
    for (PhaseInfoContainer::const_iterator itr = _spellPhaseInfo.begin(); itr != _spellPhaseInfo.end(); ++itr)
        if (itr->second.phaseId)
            phases.insert(itr->second.phaseId);

    // Phase Definitions
    for (PhaseDefinitionVector::const_iterator itr = _activePhaseDefinitions.begin(); itr != _activePhaseDefinitions.end(); ++itr)
        if ((*itr)->phaseId)
            phases.insert((*itr)->phaseId);
}

void PhaseData::AddPhaseDefinition(PhaseDefinition const& phaseDefinition)
{
    if (phaseDefinition.IsOverwritingExistingPhases())
    {
        _activePhaseDefinitions.clear();
        phasemaskThroughDefinitions = phaseDefinition.phasemask;
    }
    else
    {
        if (phaseDefinition.IsNegatingPhasemask())
            phasemaskThroughDefinitions &= ~phaseDefinition.phasemask;
        else
            phasemaskThroughDefinitions |= phaseDefinition.phasemask;
    }

    _activePhaseDefinitions.push_back(&phaseDefinition);
}

void PhaseData::AddAuraInfo(uint32 spellId, PhaseInfo const& phaseInfo)
{
    if (phaseInfo.phasemask)
        phasemaskThroughAuras |= phaseInfo.phasemask;

    _spellPhaseInfo[spellId] = phaseInfo;
}

uint32 PhaseData::RemoveAuraInfo(uint32 spellId)
{
    PhaseInfoMap::const_iterator rAura = _spellPhaseInfo.find(spellId);
    if (rAura != _spellPhaseInfo.end())
    {
        uint32 updateflag = 0;

        if (rAura->second.NeedsClientSideUpdate())
            updateflag |= PHASE_UPDATE_FLAG_CLIENTSIDE_CHANGED;

        if (rAura->second.NeedsServerSideUpdate())
        {
            phasemaskThroughAuras = 0;

            updateflag |= PHASE_UPDATE_FLAG_SERVERSIDE_CHANGED;

            _spellPhaseInfo.erase(rAura);

            for (PhaseInfoMap::const_iterator itr = _spellPhaseInfo.begin(); itr != _spellPhaseInfo.end(); ++itr)
                phasemaskThroughAuras |= itr->second.phasemask;
        }

        return updateflag;
    }

    return 0;
}

//////////////////////////////////////////////////////////////////
// Phase Update Data

void PhaseUpdateData::AddQuestUpdate(uint32 questId)
{
    AddConditionType(CONDITION_QUESTREWARDED);
    AddConditionType(CONDITION_QUESTTAKEN);
    AddConditionType(CONDITION_QUEST_COMPLETE);
    AddConditionType(CONDITION_QUEST_NONE);

    _questId = questId;
}

bool PhaseUpdateData::IsConditionRelated(Condition const* condition) const
{
    switch (condition->ConditionType)
    {
        case CONDITION_QUESTREWARDED:
        case CONDITION_QUESTTAKEN:
        case CONDITION_QUEST_COMPLETE:
        case CONDITION_QUEST_NONE:
            return condition->ConditionValue1 == _questId && ((1 << condition->ConditionType) & _conditionTypeFlags);
        default:
            return (1 << condition->ConditionType) & _conditionTypeFlags;
    }
}

bool PhaseMgr::IsConditionTypeSupported(ConditionTypes conditionType)
{
    switch (conditionType)
    {
        case CONDITION_QUESTREWARDED:
        case CONDITION_QUESTTAKEN:
        case CONDITION_QUEST_COMPLETE:
        case CONDITION_QUEST_NONE:
        case CONDITION_TEAM:
        case CONDITION_CLASS:
        case CONDITION_RACE:
        case CONDITION_INSTANCE_INFO:
        case CONDITION_LEVEL:
            return true;
        default:
            return false;
    }
}

void PhaseMgr::GetActivePhases(std::set<uint32>& phases) const
{
    m_phaseData.GetActivePhases(phases);
}

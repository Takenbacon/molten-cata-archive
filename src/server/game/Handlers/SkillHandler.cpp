/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2005-2009 MaNGOS <http://getmangos.com/>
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

#include "Common.h"
#include "DatabaseEnv.h"
#include "Log.h"
#include "ObjectAccessor.h"
#include "Opcodes.h"
#include "Player.h"
#include "Pet.h"
#include "UpdateMask.h"
#include "WorldPacket.h"
#include "WorldSession.h"

void WorldSession::HandleLearnTalentOpcode(WorldPacket& recvData)
{
    uint32 talentId, requestedRank;
    recvData >> talentId >> requestedRank;

    if (_player->LearnTalent(talentId, requestedRank))
        _player->SendTalentsInfoData(false);
}

void WorldSession::HandleLearnPreviewTalents(WorldPacket& recvPacket)
{
    TC_LOG_DEBUG("network", "CMSG_LEARN_PREVIEW_TALENTS");

    int32 tabPage;
    uint32 talentsCount;
    recvPacket >> tabPage;    // talent tree

    if (tabPage >= 0)   // -1 if player already has specialization
    {
        // prevent out of bounds talent tree
        if (tabPage >= MAX_TALENT_TABS)
        {
            recvPacket.rfinish();
            return;
        }

        // prevent cheating (selecting new tree with points already in another)
        if (TalentTabEntry const* talentTabEntry = sTalentTabStore.LookupEntry(_player->GetActiveTalentTree()))
        {
            if (talentTabEntry->tabpage != static_cast<uint32>(tabPage))
            {
                recvPacket.rfinish();
                return;
            }
        }

        // set talent tree for player
        if (_player->GetActiveTalentTree() == 0)
        {
            uint32 talentTree = GetTalentTabPages(_player->getClass())[tabPage];
            _player->SetPrimaryTalentTree(_player->GetActiveSpec(), talentTree);

            // Activate specialization from items
            uint32 specSpellId = _player->GetBranchSpecializationSpell();
            if (specSpellId && _player->HasAllArmorSlotsSame())
                _player->CastSpell(_player, specSpellId, true);

            // Must be done before learning spec talent passives as at least mage's Frost
            // spec allows 2 mastery auras at once
            if (_player->HasAuraType(SPELL_AURA_MASTERY))
            {
                TalentTabEntry const* talentTabEntry = sTalentTabStore.LookupEntry(talentTree);
                for (size_t i = 0; i < MAX_MASTERY_SPELLS; ++i)
                    _player->learnSpell(talentTabEntry->MasterySpellId[i], false);
            }

            std::vector<uint32> const* specSpells = GetTalentTreePrimarySpells(talentTree);
            if (specSpells)
                for (size_t i = 0; i < specSpells->size(); ++i)
                    _player->learnSpell(specSpells->at(i), false);
        }
    }

    recvPacket >> talentsCount;

    uint32 talentId, talentRank;

    for (uint32 i = 0; i < talentsCount; ++i)
    {
        recvPacket >> talentId >> talentRank;

        if (!_player->LearnTalent(talentId, talentRank))
        {
            recvPacket.rfinish();
            break;
        }
    }

    _player->SendTalentsInfoData(false);
}

void WorldSession::HandleTalentWipeConfirmOpcode(WorldPacket& recvData)
{
    TC_LOG_DEBUG("network", "MSG_TALENT_WIPE_CONFIRM");
    ObjectGuid guid;
    recvData >> guid;

    Creature* unit = GetPlayer()->GetNPCIfCanInteractWith(guid, UNIT_NPC_FLAG_TRAINER);
    if (!unit)
    {
        TC_LOG_DEBUG("network", "WORLD: HandleTalentWipeConfirmOpcode - %s not found or you can't interact with him.", guid.ToString().c_str());
        return;
    }

    // remove fake death
    if (GetPlayer()->HasUnitState(UNIT_STATE_DIED))
        GetPlayer()->RemoveAurasByType(SPELL_AURA_FEIGN_DEATH);

    if (!_player->ResetTalents())
    {
        WorldPacket data(MSG_TALENT_WIPE_CONFIRM, 8+4);    //you have not any talent
        data << uint64(0);
        data << uint32(0);
        SendPacket(&data);
        return;
    }

    _player->SendTalentsInfoData(false);
    unit->CastSpell(_player, 14867, true);                  //spell: "Untalent Visual Effect"
}

void WorldSession::HandleUnlearnSkillOpcode(WorldPacket& recvData)
{
    uint32 skillId;
    recvData >> skillId;

    if (!IsPrimaryProfessionSkill(skillId))
        return;

    GetPlayer()->SetSkill(skillId, 0, 0, 0);
}

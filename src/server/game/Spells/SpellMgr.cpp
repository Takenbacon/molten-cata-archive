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

#include "SpellMgr.h"
#include "SpellInfo.h"
#include "ObjectMgr.h"
#include "SpellAuras.h"
#include "SpellAuraDefines.h"
#include "SharedDefines.h"
#include "DBCStores.h"
#include "World.h"
#include "Chat.h"
#include "Spell.h"
#include "BattlegroundMgr.h"
#include "CreatureAI.h"
#include "MapManager.h"
#include "BattlefieldMgr.h"
#include "Player.h"
#include "SpellAuraEffects.h"
#include "ArraySize.h"

bool IsWeaponSkill(uint32 skill)
{
    SkillLineEntry const* pSkill = sSkillLineStore.LookupEntry(skill);
    return pSkill && pSkill->categoryId == SKILL_CATEGORY_WEAPON;
}

bool IsPartOfSkillLine(uint32 skillId, uint32 spellId)
{
    SkillLineAbilityMapBounds skillBounds = sSpellMgr->GetSkillLineAbilityMapBounds(spellId);
    for (SkillLineAbilityMap::const_iterator itr = skillBounds.first; itr != skillBounds.second; ++itr)
        if (itr->second->skillId == skillId)
            return true;

    return false;
}

std::list<DiminishingGroup> GetDiminishingReturnsGroupForSpell(SpellInfo const* spellproto, bool triggered)
{
    std::list<DiminishingGroup> temp;

    if (spellproto->IsPositive())
        temp.push_back(DIMINISHING_NONE);

    for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
    {
        if (spellproto->Effects[i].ApplyAuraName == SPELL_AURA_MOD_TAUNT)
            temp.push_back(DIMINISHING_TAUNT);
    }

    // Explicit Diminishing Groups
    switch (spellproto->SpellFamilyName)
    {
        case SPELLFAMILY_GENERIC:
        {
            // Pet charge effects (Infernal Awakening, Demon Charge)
            if (spellproto->SpellVisual[0] == 2816 && spellproto->SpellIconID == 15)
                temp.push_back(DIMINISHING_CONTROLLED_STUN);
            // Summoning Disorientation
            else if (spellproto->Id == 32752)
                temp.push_back(DIMINISHING_NONE);
            // Piercing Gaze of Elune
            else if (spellproto->Id == 102183)
                temp.push_back(DIMINISHING_NONE);
            // Frost Tomb
            else if (spellproto->Id == 48400)
                temp.push_back(DIMINISHING_NONE);
            // Gnaw
            else if (spellproto->Id == 47481 || spellproto->Id == 24394)
                temp.push_back(DIMINISHING_CONTROLLED_STUN);
            // ToC Icehowl Arctic Breath
            else if (spellproto->SpellVisual[0] == 14153)
                temp.push_back(DIMINISHING_NONE);
            // Mage's Impact, Stoneclaw stun, Improved Polymorph stun
            else if (spellproto->Id == 12355 || spellproto->Id == 39796 ||
                     spellproto->Id == 83046 || spellproto->Id == 83047)
                     temp.push_back(DIMINISHING_RANDOM_STUN);
            // Black Plague
            else if (spellproto->Id == 64155)
                temp.push_back(DIMINISHING_NONE);
            break;
        }
        // Event spells
        case SPELLFAMILY_UNK1:
            temp.push_back(DIMINISHING_NONE);
        case SPELLFAMILY_MAGE:
        {
            // Frostbite
            if (spellproto->SpellFamilyFlags[1] & 0x80000000)
                temp.push_back(DIMINISHING_ROOT);
            // Shattered Barrier
            else if (spellproto->SpellVisual[0] == 12297)
                temp.push_back(DIMINISHING_ROOT);
            // Deep Freeze
            else if (spellproto->SpellIconID == 2939 && spellproto->SpellVisual[0] == 9963)
            {
                temp.push_back(DIMINISHING_CONTROLLED_STUN);
                temp.push_back(DIMINISHING_RING_OF_FROST);
            }
            // Frost Nova / Freeze (Water Elemental)
            else if (spellproto->SpellIconID == 193)
                temp.push_back(DIMINISHING_CONTROLLED_ROOT);
            // Dragon's Breath
            else if (spellproto->SpellFamilyFlags[0] & 0x800000)
                temp.push_back(DIMINISHING_DRAGONS_BREATH);
            // Ring of Frost
            else if (spellproto->Id == 82691)
            {
                temp.push_back(DIMINISHING_DISORIENT);
                temp.push_back(DIMINISHING_RING_OF_FROST);
            }
            // Slow
            else if (spellproto->Id == 31589)
                temp.push_back(DIMINISHING_LIMITONLY);
            break;
        }
        case SPELLFAMILY_WARRIOR:
        {
            // Hamstring - limit duration to 10s in PvP
            if (spellproto->SpellFamilyFlags[0] & 0x2)
                temp.push_back(DIMINISHING_LIMITONLY);
            // Charge Stun and Intercept - no diminishing
            else if (spellproto->Id == 7922 || spellproto->Id == 20253)
                temp.push_back(DIMINISHING_NONE);
            break;
        }
        case SPELLFAMILY_WARLOCK:
        {
            // Curses/etc
            if ((spellproto->SpellFamilyFlags[0] & 0x80000000) || (spellproto->SpellFamilyFlags[1] & 0x200) || spellproto->Id == 18223)
                temp.push_back(DIMINISHING_LIMITONLY);
            // Seduction
            else if (spellproto->SpellFamilyFlags[1] & 0x10000000)
                temp.push_back(DIMINISHING_FEAR);
            // Unstable Affliction's silence and Sin of Punishment horror (has warlocks familly name)
            else if (spellproto->Id == 31117 || spellproto->Id == 87204)
                temp.push_back(DIMINISHING_NONE);
            break;
        }
        case SPELLFAMILY_DRUID:
        {
            // Cyclone
            if (spellproto->Id == 33786)
                temp.push_back(DIMINISHING_CYCLONE);
            // Entangling Roots
            // Nature's Grasp
            else if (spellproto->SpellFamilyFlags[0] & 0x00000200)
                temp.push_back(DIMINISHING_CONTROLLED_ROOT);
            // Faerie Fire
            else if (spellproto->SpellFamilyFlags[0] & 0x400)
                temp.push_back(DIMINISHING_LIMITONLY);
            // Solar Beam, Bear Charge effect
            else if (spellproto->Id == 81261 || spellproto->Id == 45334)
                temp.push_back(DIMINISHING_NONE);
            else if (spellproto->Id == 2637)
                temp.push_back(DIMINISHING_DISORIENT);
            break;
        }
        case SPELLFAMILY_ROGUE:
        {
            switch (spellproto->Id)
            {
                case 13218: // Wound Poison
                    temp.push_back(DIMINISHING_LIMITONLY);
                    break;
                case 1776: // Gouge
                    temp.push_back(DIMINISHING_DISORIENT);
                    break;
                case 2094: // Blind
                    temp.push_back(DIMINISHING_FEAR);
                    break;
                case 3409: // Crippling Poison
                    temp.push_back(DIMINISHING_LIMITONLY);
                    break;
            }
            break;
        }
        case SPELLFAMILY_HUNTER:
        {
            // Hunter's mark
            if (spellproto->Id == 1130)
                temp.push_back(DIMINISHING_LIMITONLY);
            // Scatter Shot
            else if (spellproto->Id == 19503)
                temp.push_back(DIMINISHING_SCATTER_SHOT);
            // Entrapment
            else if (spellproto->Id == 19185 || spellproto->Id == 64803)
                temp.push_back(DIMINISHING_ENTRAPMENT);
            // Wyvern Sting mechanic is MECHANIC_SLEEP but the diminishing is DIMINISHING_DISORIENT
            else if ((spellproto->SpellFamilyFlags[1] & 0x1000) && spellproto->SpellIconID == 1721)
                temp.push_back(DIMINISHING_DISORIENT);
            // Freezing Arrow
            else if (spellproto->SpellFamilyFlags[0] & 0x8)
                temp.push_back(DIMINISHING_DISORIENT);
            // Bad Manner
            else if (spellproto->Id == 90337)
                temp.push_back(DIMINISHING_CONTROLLED_STUN);
            break;
        }
        case SPELLFAMILY_PALADIN:
        {
            // Turn Evil
            if ((spellproto->SpellFamilyFlags[1] & 0x804000) && spellproto->SpellIconID == 309)
                temp.push_back(DIMINISHING_FEAR);
            break;
        }
        case SPELLFAMILY_DEATHKNIGHT:
        {
            // Hungering Cold (no flags)
            if (spellproto->Id == 49203)
                temp.push_back(DIMINISHING_DISORIENT);
            // Mark of Blood
            else if ((spellproto->SpellFamilyFlags[0] & 0x10000000) && spellproto->SpellIconID == 2285)
                temp.push_back(DIMINISHING_LIMITONLY);
            break;
        }
        default:
            break;
    }

    if (!temp.empty())
        return temp;

    // Lastly - Set diminishing depending on mechanic
    uint32 mechanic = spellproto->GetAllEffectsMechanicMask();
    if (mechanic & (1 << MECHANIC_CHARM))
        temp.push_back(DIMINISHING_MIND_CONTROL);
    if (mechanic & (1 << MECHANIC_SILENCE))
        temp.push_back(DIMINISHING_SILENCE);
    if (mechanic & (1 << MECHANIC_SLEEP))
        temp.push_back(DIMINISHING_SLEEP);
    if (mechanic & ((1 << MECHANIC_SAPPED) | (1 << MECHANIC_POLYMORPH) | (1 << MECHANIC_SHACKLE)))
        temp.push_back(DIMINISHING_DISORIENT);
    // Mechanic Knockout, except Blast Wave
    if (mechanic & (1 << MECHANIC_KNOCKOUT) && spellproto->SpellIconID != 292)
        temp.push_back(DIMINISHING_DISORIENT);
    if (mechanic & (1 << MECHANIC_DISARM))
        temp.push_back(DIMINISHING_DISARM);
    if (mechanic & (1 << MECHANIC_FEAR))
        temp.push_back(DIMINISHING_FEAR);
    if (mechanic & (1 << MECHANIC_STUN))
        temp.push_back(triggered ? DIMINISHING_STUN : DIMINISHING_CONTROLLED_STUN);
    if (mechanic & (1 << MECHANIC_BANISH))
        temp.push_back(DIMINISHING_BANISH);
    if (mechanic & (1 << MECHANIC_ROOT))
        temp.push_back(triggered ? DIMINISHING_ROOT : DIMINISHING_CONTROLLED_ROOT);
    if (mechanic & (1 << MECHANIC_HORROR))
        temp.push_back(DIMINISHING_HORROR);

    if (!temp.size())
        // All negative slows should be limited to 8 seconds in pvp
        if (spellproto->SpellFamilyName && spellproto->HasAura(SPELL_AURA_MOD_DECREASE_SPEED))
            temp.push_back(DIMINISHING_LIMITONLY);

    temp.push_back(DIMINISHING_NONE);
    return temp;
}

DiminishingReturnsType GetDiminishingReturnsGroupType(DiminishingGroup group)
{
    switch (group)
    {
        case DIMINISHING_TAUNT:
        case DIMINISHING_CONTROLLED_STUN:
        case DIMINISHING_STUN:
        case DIMINISHING_OPENING_STUN:
        case DIMINISHING_CYCLONE:
        case DIMINISHING_CHARGE:
            return DRTYPE_ALL;
        case DIMINISHING_LIMITONLY:
        case DIMINISHING_NONE:
            return DRTYPE_NONE;
        default:
            return DRTYPE_PLAYER;
    }
}

DiminishingLevels GetDiminishingReturnsMaxLevel(DiminishingGroup group)
{
    switch (group)
    {
        case DIMINISHING_TAUNT:
            return DIMINISHING_LEVEL_TAUNT_IMMUNE;
        default:
            return DIMINISHING_LEVEL_IMMUNE;
    }
}

int32 GetDiminishingReturnsLimitDuration(DiminishingGroup group, SpellInfo const* spellproto)
{
    if (!IsDiminishingReturnsGroupDurationLimited(group))
        return 0;

    // Explicit diminishing duration
    switch (spellproto->SpellFamilyName)
    {
        case SPELLFAMILY_DRUID:
        {
            // Faerie Fire - limit to 40 seconds in PvP (3.1)
            if (spellproto->SpellFamilyFlags[0] & 0x400)
                return 40 * IN_MILLISECONDS;
            break;
        }
        case SPELLFAMILY_HUNTER:
        {
            // Wyvern Sting
            if (spellproto->SpellFamilyFlags[1] & 0x1000)
                return 6 * IN_MILLISECONDS;
            // Hunter's Mark
            if (spellproto->SpellFamilyFlags[0] & 0x400)
                return 30 * IN_MILLISECONDS;
            break;
        }
        case SPELLFAMILY_PALADIN:
        {
            // Repentance - limit to 6 seconds in PvP
            if (spellproto->SpellFamilyFlags[0] & 0x4)
                return 6 * IN_MILLISECONDS;
            break;
        }
        case SPELLFAMILY_WARLOCK:
        {
            // Banish - limit to 6 seconds in PvP
            if (spellproto->SpellFamilyFlags[1] & 0x8000000)
                return 6 * IN_MILLISECONDS;
            // Curse of Tongues - limit to 12 seconds in PvP
            else if (spellproto->SpellFamilyFlags[2] & 0x800)
                return 12 * IN_MILLISECONDS;
            // Curse of Elements - limit to 120 seconds in PvP
            else if (spellproto->SpellFamilyFlags[1] & 0x200)
               return 120 * IN_MILLISECONDS;
            // Curse of Exhaustion
            else if (spellproto->Id == 18223)
                return 10 * IN_MILLISECONDS;;
            break;
        }
        default:
            break;
    }

    return 8 * IN_MILLISECONDS;
}

bool IsDiminishingReturnsGroupDurationLimited(DiminishingGroup group)
{
    switch (group)
    {
        case DIMINISHING_BANISH:
        case DIMINISHING_CONTROLLED_STUN:
        case DIMINISHING_CONTROLLED_ROOT:
        case DIMINISHING_CYCLONE:
        case DIMINISHING_DISORIENT:
        case DIMINISHING_ENTRAPMENT:
        case DIMINISHING_FEAR:
        case DIMINISHING_HORROR:
        case DIMINISHING_MIND_CONTROL:
        case DIMINISHING_OPENING_STUN:
        case DIMINISHING_ROOT:
        case DIMINISHING_STUN:
        case DIMINISHING_SLEEP:
        case DIMINISHING_LIMITONLY:
        case DIMINISHING_RANDOM_STUN:
        case DIMINISHING_RING_OF_FROST:
            return true;
        default:
            return false;
    }
}

SpellMgr::SpellMgr()
{
}

SpellMgr::~SpellMgr()
{
    UnloadSpellInfoStore();
}

/// Some checks for spells, to prevent adding deprecated/broken spells for trainers, spell book, etc
bool SpellMgr::IsSpellValid(SpellInfo const* spellInfo, Player* player, bool msg) const
{
    // not exist
    if (!spellInfo)
        return false;

    bool needCheckReagents = false;

    // check effects
    for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
    {
        switch (spellInfo->Effects[i].Effect)
        {
            case 0:
                continue;

            // craft spell for crafting non-existed item (break client recipes list show)
            case SPELL_EFFECT_CREATE_ITEM:
            case SPELL_EFFECT_CREATE_ITEM_2:
            {
                if (spellInfo->Effects[i].ItemType == 0)
                {
                    // skip auto-loot crafting spells, its not need explicit item info (but have special fake items sometime)
                    if (!spellInfo->IsLootCrafting())
                    {
                        if (msg)
                        {
                            if (player)
                                ChatHandler(player->GetSession()).PSendSysMessage("Craft spell %u not have create item entry.", spellInfo->Id);
                            else
                                TC_LOG_ERROR("sql.sql", "Craft spell %u not have create item entry.", spellInfo->Id);
                        }
                        return false;
                    }
                }
                // also possible IsLootCrafting case but fake item must exist anyway
                else if (!sObjectMgr->GetItemTemplate(spellInfo->Effects[i].ItemType))
                {
                    if (msg)
                    {
                        if (player)
                            ChatHandler(player->GetSession()).PSendSysMessage("Craft spell %u create not-exist in DB item (Entry: %u) and then...", spellInfo->Id, spellInfo->Effects[i].ItemType);
                        else
                            TC_LOG_ERROR("sql.sql", "Craft spell %u create not-exist in DB item (Entry: %u) and then...", spellInfo->Id, spellInfo->Effects[i].ItemType);
                    }
                    return false;
                }

                needCheckReagents = true;
                break;
            }
            case SPELL_EFFECT_LEARN_SPELL:
            {
                SpellInfo const* spellInfo2 = GetSpellInfo(spellInfo->Effects[i].TriggerSpell);
                if (!IsSpellValid(spellInfo2, player, msg))
                {
                    if (msg)
                    {
                        if (player)
                            ChatHandler(player->GetSession()).PSendSysMessage("Spell %u learn to broken spell %u, and then...", spellInfo->Id, spellInfo->Effects[i].TriggerSpell);
                        else
                            TC_LOG_ERROR("sql.sql", "Spell %u learn to invalid spell %u, and then...", spellInfo->Id, spellInfo->Effects[i].TriggerSpell);
                    }
                    return false;
                }
                break;
            }
        }
    }

    if (needCheckReagents)
    {
        for (uint8 j = 0; j < MAX_SPELL_REAGENTS; ++j)
        {
            if (spellInfo->Reagent[j] > 0 && !sObjectMgr->GetItemTemplate(spellInfo->Reagent[j]))
            {
                if (msg)
                {
                    if (player)
                        ChatHandler(player->GetSession()).PSendSysMessage("Craft spell %u have not-exist reagent in DB item (Entry: %u) and then...", spellInfo->Id, spellInfo->Reagent[j]);
                    else
                        TC_LOG_ERROR("sql.sql", "Craft spell %u have not-exist reagent in DB item (Entry: %u) and then...", spellInfo->Id, spellInfo->Reagent[j]);
                }
                return false;
            }
        }
    }

    return true;
}

uint32 SpellMgr::GetSpellDifficultyId(uint32 spellId) const
{
    SpellDifficultySearcherMap::const_iterator i = mSpellDifficultySearcherMap.find(spellId);
    return i == mSpellDifficultySearcherMap.end() ? 0 : i->second;
}

void SpellMgr::SetSpellDifficultyId(uint32 spellId, uint32 id)
{
    mSpellDifficultySearcherMap[spellId] = id;
}

uint32 SpellMgr::GetSpellIdForDifficulty(uint32 spellId, Unit const* caster) const
{
    if (!GetSpellInfo(spellId))
        return spellId;

    if (!caster || !caster->GetMap() || !caster->GetMap()->IsDungeon())
        return spellId;

    uint32 mode = uint32(caster->GetMap()->GetSpawnMode());
    if (mode >= MAX_DIFFICULTY)
    {
        TC_LOG_ERROR("spells", "SpellMgr::GetSpellIdForDifficulty: Incorrect Difficulty for spell %u.", spellId);
        return spellId; //return source spell
    }

    uint32 difficultyId = GetSpellDifficultyId(spellId);
    if (!difficultyId)
        return spellId; //return source spell, it has only REGULAR_DIFFICULTY

    SpellDifficultyEntry const* difficultyEntry = sSpellDifficultyStore.LookupEntry(difficultyId);
    if (!difficultyEntry)
    {
        TC_LOG_DEBUG("spells", "SpellMgr::GetSpellIdForDifficulty: SpellDifficultyEntry not found for spell %u. This should never happen.", spellId);
        return spellId; //return source spell
    }

    if (difficultyEntry->SpellID[mode] <= 0 && mode > DUNGEON_DIFFICULTY_HEROIC)
    {
        TC_LOG_DEBUG("spells", "SpellMgr::GetSpellIdForDifficulty: spell %u mode %u spell is NULL, using mode %u", spellId, mode, mode - 2);
        mode -= 2;
    }

    if (difficultyEntry->SpellID[mode] <= 0)
    {
        TC_LOG_ERROR("sql.sql", "SpellMgr::GetSpellIdForDifficulty: spell %u mode %u spell is 0. Check spelldifficulty_dbc!", spellId, mode);
        return spellId;
    }

    TC_LOG_DEBUG("spells", "SpellMgr::GetSpellIdForDifficulty: spellid for spell %u in mode %u is %d", spellId, mode, difficultyEntry->SpellID[mode]);
    return uint32(difficultyEntry->SpellID[mode]);
}

SpellInfo const* SpellMgr::GetSpellForDifficultyFromSpell(SpellInfo const* spell, Unit const* caster) const
{
    if (!spell)
        return NULL;

    uint32 newSpellId = GetSpellIdForDifficulty(spell->Id, caster);
    SpellInfo const* newSpell = GetSpellInfo(newSpellId);
    if (!newSpell)
    {
        TC_LOG_DEBUG("spells", "SpellMgr::GetSpellForDifficultyFromSpell: spell %u not found. Check spelldifficulty_dbc!", newSpellId);
        return spell;
    }

    TC_LOG_DEBUG("spells", "SpellMgr::GetSpellForDifficultyFromSpell: Spell id for instance mode is %u (original %u)", newSpell->Id, spell->Id);
    return newSpell;
}

uint32 SpellMgr::GetSpellForDifficultyFromSpellId(uint32 spellId, Unit const* caster) const
{
    uint32 newSpellId = GetSpellIdForDifficulty(spellId, caster);
    SpellInfo const* newSpell = GetSpellInfo(newSpellId);
    if (!newSpell)
    {
        TC_LOG_DEBUG("spells", "SpellMgr::GetSpellForDifficultyFromSpell: spell %u not found. Check spelldifficulty_dbc!", newSpellId);
        return spellId;
    }

    TC_LOG_DEBUG("spells", "SpellMgr::GetSpellForDifficultyFromSpell: Spell id for instance mode is %u (original %u)", newSpell->Id, spellId);
    return newSpell->Id;
}

SpellChainNode const* SpellMgr::GetSpellChainNode(uint32 spell_id) const
{
    SpellChainMap::const_iterator itr = mSpellChains.find(spell_id);
    if (itr == mSpellChains.end())
        return NULL;

    return &itr->second;
}

uint32 SpellMgr::GetFirstSpellInChain(uint32 spell_id) const
{
    if (SpellChainNode const* node = GetSpellChainNode(spell_id))
        return node->first->Id;

    return spell_id;
}

uint32 SpellMgr::GetLastSpellInChain(uint32 spell_id) const
{
    if (SpellChainNode const* node = GetSpellChainNode(spell_id))
        return node->last->Id;

    return spell_id;
}

uint32 SpellMgr::GetNextSpellInChain(uint32 spell_id) const
{
    if (SpellChainNode const* node = GetSpellChainNode(spell_id))
        if (node->next)
            return node->next->Id;

    return 0;
}

uint32 SpellMgr::GetPrevSpellInChain(uint32 spell_id) const
{
    if (SpellChainNode const* node = GetSpellChainNode(spell_id))
        if (node->prev)
            return node->prev->Id;

    return 0;
}

uint8 SpellMgr::GetSpellRank(uint32 spell_id) const
{
    if (SpellChainNode const* node = GetSpellChainNode(spell_id))
        return node->rank;

    return 0;
}

uint32 SpellMgr::GetSpellWithRank(uint32 spell_id, uint32 rank, bool strict) const
{
    if (SpellChainNode const* node = GetSpellChainNode(spell_id))
    {
        if (rank != node->rank)
            return GetSpellWithRank(node->rank < rank ? node->next->Id : node->prev->Id, rank, strict);
    }
    else if (strict && rank > 1)
        return 0;
    return spell_id;
}

SpellRequiredMapBounds SpellMgr::GetSpellsRequiredForSpellBounds(uint32 spell_id) const
{
    return mSpellReq.equal_range(spell_id);
}

SpellsRequiringSpellMapBounds SpellMgr::GetSpellsRequiringSpellBounds(uint32 spell_id) const
{
    return mSpellsReqSpell.equal_range(spell_id);
}

bool SpellMgr::IsSpellRequiringSpell(uint32 spellid, uint32 req_spellid) const
{
    SpellsRequiringSpellMapBounds spellsRequiringSpell = GetSpellsRequiringSpellBounds(req_spellid);
    for (SpellsRequiringSpellMap::const_iterator itr = spellsRequiringSpell.first; itr != spellsRequiringSpell.second; ++itr)
    {
        if (itr->second == spellid)
            return true;
    }
    return false;
}

SpellLearnSkillNode const* SpellMgr::GetSpellLearnSkill(uint32 spell_id) const
{
    SpellLearnSkillMap::const_iterator itr = mSpellLearnSkills.find(spell_id);
    if (itr != mSpellLearnSkills.end())
        return &itr->second;
    else
        return NULL;
}

SpellLearnSpellMapBounds SpellMgr::GetSpellLearnSpellMapBounds(uint32 spell_id) const
{
    return mSpellLearnSpells.equal_range(spell_id);
}

bool SpellMgr::IsSpellLearnSpell(uint32 spell_id) const
{
    return mSpellLearnSpells.find(spell_id) != mSpellLearnSpells.end();
}

bool SpellMgr::IsSpellLearnToSpell(uint32 spell_id1, uint32 spell_id2) const
{
    SpellLearnSpellMapBounds bounds = GetSpellLearnSpellMapBounds(spell_id1);
    for (SpellLearnSpellMap::const_iterator i = bounds.first; i != bounds.second; ++i)
        if (i->second.spell == spell_id2)
            return true;
    return false;
}

SpellTargetPosition const* SpellMgr::GetSpellTargetPosition(uint32 spell_id, SpellEffIndex effIndex) const
{
    SpellTargetPositionMap::const_iterator itr = mSpellTargetPositions.find(std::make_pair(spell_id, effIndex));
    if (itr != mSpellTargetPositions.end())
        return &itr->second;
    return NULL;
}

SpellSpellGroupMapBounds SpellMgr::GetSpellSpellGroupMapBounds(uint32 spell_id) const
{
    spell_id = GetFirstSpellInChain(spell_id);
    return mSpellSpellGroup.equal_range(spell_id);
}

bool SpellMgr::IsSpellMemberOfSpellGroup(uint32 spellid, SpellGroup groupid) const
{
    SpellSpellGroupMapBounds spellGroup = GetSpellSpellGroupMapBounds(spellid);
    for (SpellSpellGroupMap::const_iterator itr = spellGroup.first; itr != spellGroup.second; ++itr)
    {
        if (itr->second == groupid)
            return true;
    }
    return false;
}

bool SpellMgr::spellHasStackRule(uint32 spellId, SpellGroupStackRule rule) const
{
    SpellSpellGroupMapBounds range = GetSpellSpellGroupMapBounds(spellId);

    for (SpellSpellGroupMap::const_iterator i = range.first; i != range.second; ++i)
    {
        SpellGroupStackMap::const_iterator found = mSpellGroupStack.find(i->second);
        if (found != mSpellGroupStack.end() && found->second == rule)
            return true;
    }

    return false;
}

SpellGroupSpellMapBounds SpellMgr::GetSpellGroupSpellMapBounds(SpellGroup group_id) const
{
    return mSpellGroupSpell.equal_range(group_id);
}

void SpellMgr::GetSetOfSpellsInSpellGroup(SpellGroup group_id, std::set<uint32>& foundSpells) const
{
    std::set<SpellGroup> usedGroups;
    GetSetOfSpellsInSpellGroup(group_id, foundSpells, usedGroups);
}

void SpellMgr::GetSetOfSpellsInSpellGroup(SpellGroup group_id, std::set<uint32>& foundSpells, std::set<SpellGroup>& usedGroups) const
{
    if (usedGroups.find(group_id) != usedGroups.end())
        return;
    usedGroups.insert(group_id);

    SpellGroupSpellMapBounds groupSpell = GetSpellGroupSpellMapBounds(group_id);
    for (SpellGroupSpellMap::const_iterator itr = groupSpell.first; itr != groupSpell.second; ++itr)
    {
        if (itr->second < 0)
        {
            SpellGroup currGroup = (SpellGroup)abs(itr->second);
            GetSetOfSpellsInSpellGroup(currGroup, foundSpells, usedGroups);
        }
        else
        {
            foundSpells.insert(itr->second);
        }
    }
}

SpellGroupStackRule SpellMgr::CheckSpellGroupStackRules(SpellInfo const* spellInfo1, SpellInfo const* spellInfo2) const
{
    uint32 spellid_1 = spellInfo1->GetFirstRankSpell()->Id;
    uint32 spellid_2 = spellInfo2->GetFirstRankSpell()->Id;
    if (spellid_1 == spellid_2)
        return SPELL_GROUP_STACK_RULE_DEFAULT;
    // find SpellGroups which are common for both spells
    SpellSpellGroupMapBounds spellGroup1 = GetSpellSpellGroupMapBounds(spellid_1);
    std::set<SpellGroup> groups;
    for (SpellSpellGroupMap::const_iterator itr = spellGroup1.first; itr != spellGroup1.second; ++itr)
    {
        if (IsSpellMemberOfSpellGroup(spellid_2, itr->second))
        {
            bool add = true;
            SpellGroupSpellMapBounds groupSpell = GetSpellGroupSpellMapBounds(itr->second);
            for (SpellGroupSpellMap::const_iterator itr2 = groupSpell.first; itr2 != groupSpell.second; ++itr2)
            {
                if (itr2->second < 0)
                {
                    SpellGroup currGroup = (SpellGroup)abs(itr2->second);
                    if (IsSpellMemberOfSpellGroup(spellid_1, currGroup) && IsSpellMemberOfSpellGroup(spellid_2, currGroup))
                    {
                        add = false;
                        break;
                    }
                }
            }
            if (add)
                groups.insert(itr->second);
        }
    }

    SpellGroupStackRule rule = SPELL_GROUP_STACK_RULE_DEFAULT;

    for (std::set<SpellGroup>::iterator itr = groups.begin(); itr!= groups.end(); ++itr)
    {
        SpellGroupStackMap::const_iterator found = mSpellGroupStack.find(*itr);
        if (found != mSpellGroupStack.end())
            rule = found->second;
        if (rule)
            break;
    }
    return rule;
}

SpellProcEventEntry const* SpellMgr::GetSpellProcEvent(uint32 spellId) const
{
    SpellProcEventMap::const_iterator itr = mSpellProcEventMap.find(spellId);
    if (itr != mSpellProcEventMap.end())
        return &itr->second;
    return NULL;
}

bool SpellMgr::IsSpellProcEventCanTriggeredBy(SpellInfo const* spellProto, SpellProcEventEntry const* spellProcEvent, uint32 EventProcFlag, SpellInfo const* procSpell, uint32 procFlags, uint32 procExtra, bool active) const
{
    // No extra req need
    uint32 procEvent_procEx = PROC_EX_NONE;

    // check prockFlags for condition
    if ((procFlags & EventProcFlag) == 0)
        return false;

    if (procExtra & PROC_EX_ON_CAST)
        if (!spellProcEvent || !(spellProcEvent->procEx & PROC_EX_ON_CAST))
            return false;

    bool hasFamilyMask = false;

    /* Check Periodic Auras

    *Dots can trigger if spell has no PROC_FLAG_SUCCESSFUL_NEGATIVE_MAGIC_SPELL
        nor PROC_FLAG_TAKEN_POSITIVE_MAGIC_SPELL

    *Only Hots can trigger if spell has PROC_FLAG_TAKEN_POSITIVE_MAGIC_SPELL

    *Only dots can trigger if spell has both positivity flags or PROC_FLAG_SUCCESSFUL_NEGATIVE_MAGIC_SPELL

    *Aura has to have PROC_FLAG_TAKEN_POSITIVE_MAGIC_SPELL or spellfamily specified to trigger from Hot

    */

    if (procFlags & PROC_FLAG_DONE_PERIODIC && EventProcFlag & PROC_FLAG_DONE_PERIODIC)
    {
        if (procExtra & PROC_EX_INTERNAL_HOT)
        {
            if (EventProcFlag == PROC_FLAG_DONE_PERIODIC)
            {
                /// no aura with only PROC_FLAG_DONE_PERIODIC and spellFamilyName == 0 can proc from a HOT.
                if (!spellProto->SpellFamilyName)
                    return false;
            }
            /// Aura must have positive procflags for a HOT to proc
            else if (!(EventProcFlag & (PROC_FLAG_DONE_SPELL_MAGIC_DMG_CLASS_POS | PROC_FLAG_DONE_SPELL_NONE_DMG_CLASS_POS)))
                return false;
        }
        /// Aura must have negative or neutral(PROC_FLAG_DONE_PERIODIC only) procflags for a DOT to proc
        else if (EventProcFlag != PROC_FLAG_DONE_PERIODIC)
            if (!(EventProcFlag & (PROC_FLAG_DONE_SPELL_MAGIC_DMG_CLASS_NEG | PROC_FLAG_DONE_SPELL_NONE_DMG_CLASS_NEG | PROC_FLAG_DONE_TRAP_ACTIVATION)))
                return false;
    }

    if (procFlags & PROC_FLAG_TAKEN_PERIODIC && EventProcFlag & PROC_FLAG_TAKEN_PERIODIC)
    {
        if (procExtra & PROC_EX_INTERNAL_HOT)
        {
            /// No aura that only has PROC_FLAG_TAKEN_PERIODIC can proc from a HOT.
            if (EventProcFlag == PROC_FLAG_TAKEN_PERIODIC)
                return false;
            /// Aura must have positive procflags for a HOT to proc
            if (!(EventProcFlag & (PROC_FLAG_TAKEN_SPELL_MAGIC_DMG_CLASS_POS | PROC_FLAG_TAKEN_SPELL_NONE_DMG_CLASS_POS)))
                return false;
        }
        /// Aura must have negative or neutral(PROC_FLAG_TAKEN_PERIODIC only) procflags for a DOT to proc
        else if (EventProcFlag != PROC_FLAG_TAKEN_PERIODIC)
            if (!(EventProcFlag & (PROC_FLAG_TAKEN_SPELL_MAGIC_DMG_CLASS_NEG | PROC_FLAG_TAKEN_SPELL_NONE_DMG_CLASS_NEG)))
                return false;
    }
    // Trap casts are active by default
    if (procFlags & PROC_FLAG_DONE_TRAP_ACTIVATION)
        active = true;

    // Always trigger for this
    if (procFlags & (PROC_FLAG_KILLED | PROC_FLAG_KILL | PROC_FLAG_DEATH))
        return true;

    if (spellProcEvent)     // Exist event data
    {
        // Store extra req
        procEvent_procEx = spellProcEvent->procEx;

        // For melee triggers
        if (procSpell == NULL)
        {
            // Check (if set) for school (melee attack have Normal school)
            if (spellProcEvent->schoolMask && (spellProcEvent->schoolMask & SPELL_SCHOOL_MASK_NORMAL) == 0)
                return false;
        }
        else // For spells need check school/spell family/family mask
        {
            // Check (if set) for school
            if (spellProcEvent->schoolMask && (spellProcEvent->schoolMask & procSpell->SchoolMask) == 0)
                return false;

            // Check (if set) for spellFamilyName
            if (spellProcEvent->spellFamilyName && (spellProcEvent->spellFamilyName != procSpell->SpellFamilyName))
                return false;

            // spellFamilyName is Ok need check for spellFamilyMask if present
            if (spellProcEvent->spellFamilyMask)
            {
                if (!(spellProcEvent->spellFamilyMask & procSpell->SpellFamilyFlags))
                    return false;
                hasFamilyMask = true;
                // Some spells are not considered as active even with have spellfamilyflags
                if (!(procEvent_procEx & PROC_EX_ONLY_ACTIVE_SPELL))
                    active = true;
            }
        }
    }

    if (procExtra & (PROC_EX_INTERNAL_REQ_FAMILY) && !(procEvent_procEx & PROC_EX_EX_TRIGGER_ALWAYS))
    {
        if (!hasFamilyMask)
            return false;
    }

    // Check for extra req (if none) and hit/crit
    if (procEvent_procEx == PROC_EX_NONE)
    {
        // No extra req, so can trigger only for hit/crit - spell has to be active
        if ((procExtra & (PROC_EX_NORMAL_HIT|PROC_EX_CRITICAL_HIT)) && active)
            return true;
    }
    else // Passive spells hits here only if resist/reflect/immune/evade
    {
        if (procExtra & AURA_SPELL_PROC_EX_MASK)
        {
            // if spell marked as procing only from not active spells
            if (active && procEvent_procEx & PROC_EX_NOT_ACTIVE_SPELL)
                return false;
            // if spell marked as procing only from active spells
            if (!active && procEvent_procEx & PROC_EX_ONLY_ACTIVE_SPELL)
                return false;
            // Exist req for PROC_EX_EX_TRIGGER_ALWAYS
            if (procEvent_procEx & PROC_EX_EX_TRIGGER_ALWAYS)
                return true;
            // PROC_EX_NOT_ACTIVE_SPELL and PROC_EX_ONLY_ACTIVE_SPELL flags handle: if passed checks before
            if ((procExtra & (PROC_EX_NORMAL_HIT|PROC_EX_CRITICAL_HIT)) && ((procEvent_procEx & (AURA_SPELL_PROC_EX_MASK)) == 0))
                return true;
        }
        // Check Extra Requirement like (hit/crit/miss/resist/parry/dodge/block/immune/reflect/absorb and other)
        if (procEvent_procEx & procExtra)
            return true;
    }
    return false;
}

SpellProcEntry const* SpellMgr::GetSpellProcEntry(uint32 spellId) const
{
    SpellProcMap::const_iterator itr = mSpellProcMap.find(spellId);
    if (itr != mSpellProcMap.end())
        return &itr->second;
    return NULL;
}

bool SpellMgr::CanSpellTriggerProcOnEvent(SpellProcEntry const& procEntry, ProcEventInfo& eventInfo) const
{
    // proc type doesn't match
    if (!(eventInfo.GetTypeMask() & procEntry.typeMask))
        return false;

    // check XP or honor target requirement
    if (procEntry.attributesMask & PROC_ATTR_REQ_EXP_OR_HONOR)
        if (Player* actor = eventInfo.GetActor()->ToPlayer())
            if (eventInfo.GetActionTarget() && !actor->isHonorOrXPTarget(eventInfo.GetActionTarget()))
                return false;

    // always trigger for these types
    if (eventInfo.GetTypeMask() & (PROC_FLAG_KILLED | PROC_FLAG_KILL | PROC_FLAG_DEATH))
        return true;

    // check school mask (if set) for other trigger types
    if (procEntry.schoolMask && !(eventInfo.GetSchoolMask() & procEntry.schoolMask))
        return false;

    // check spell family name/flags (if set) for spells
    if (eventInfo.GetTypeMask() & (PERIODIC_PROC_FLAG_MASK | SPELL_PROC_FLAG_MASK | PROC_FLAG_DONE_TRAP_ACTIVATION))
    {
        if (procEntry.spellFamilyName && (procEntry.spellFamilyName != eventInfo.GetSpellInfo()->SpellFamilyName))
            return false;

        if (procEntry.spellFamilyMask && !(procEntry.spellFamilyMask & eventInfo.GetSpellInfo()->SpellFamilyFlags))
            return false;
    }

    // check spell type mask (if set)
    if (eventInfo.GetTypeMask() & (SPELL_PROC_FLAG_MASK | PERIODIC_PROC_FLAG_MASK))
    {
        if (procEntry.spellTypeMask && !(eventInfo.GetSpellTypeMask() & procEntry.spellTypeMask))
            return false;
    }

    // check spell phase mask
    if (eventInfo.GetTypeMask() & REQ_SPELL_PHASE_PROC_FLAG_MASK)
    {
        if (!(eventInfo.GetSpellPhaseMask() & procEntry.spellPhaseMask))
            return false;
    }

    // check hit mask (on taken hit or on done hit, but not on spell cast phase)
    if ((eventInfo.GetTypeMask() & TAKEN_HIT_PROC_FLAG_MASK) || ((eventInfo.GetTypeMask() & DONE_HIT_PROC_FLAG_MASK) && !(eventInfo.GetSpellPhaseMask() & PROC_SPELL_PHASE_CAST)))
    {
        uint32 hitMask = procEntry.hitMask;
        // get default values if hit mask not set
        if (!hitMask)
        {
            // for taken procs allow normal + critical hits by default
            if (eventInfo.GetTypeMask() & TAKEN_HIT_PROC_FLAG_MASK)
                hitMask |= PROC_HIT_NORMAL | PROC_HIT_CRITICAL;
            // for done procs allow normal + critical + absorbs by default
            else
                hitMask |= PROC_HIT_NORMAL | PROC_HIT_CRITICAL | PROC_HIT_ABSORB;
        }
        if (!(eventInfo.GetHitMask() & hitMask))
            return false;
    }

    return true;
}

SpellBonusEntry const* SpellMgr::GetSpellBonusData(uint32 spellId) const
{
    // Lookup data
    SpellBonusMap::const_iterator itr = mSpellBonusMap.find(spellId);
    if (itr != mSpellBonusMap.end())
        return &itr->second;
    // Not found, try lookup for 1 spell rank if exist
    if (uint32 rank_1 = GetFirstSpellInChain(spellId))
    {
        SpellBonusMap::const_iterator itr2 = mSpellBonusMap.find(rank_1);
        if (itr2 != mSpellBonusMap.end())
            return &itr2->second;
    }
    return NULL;
}

SpellThreatEntry const* SpellMgr::GetSpellThreatEntry(uint32 spellID) const
{
    SpellThreatMap::const_iterator itr = mSpellThreatMap.find(spellID);
    if (itr != mSpellThreatMap.end())
        return &itr->second;
    else
    {
        uint32 firstSpell = GetFirstSpellInChain(spellID);
        itr = mSpellThreatMap.find(firstSpell);
        if (itr != mSpellThreatMap.end())
            return &itr->second;
    }
    return NULL;
}

SkillLineAbilityMapBounds SpellMgr::GetSkillLineAbilityMapBounds(uint32 spell_id) const
{
    return mSkillLineAbilityMap.equal_range(spell_id);
}

PetAura const* SpellMgr::GetPetAura(uint32 spell_id, uint8 eff) const
{
    SpellPetAuraMap::const_iterator itr = mSpellPetAuraMap.find((spell_id<<8) + eff);
    if (itr != mSpellPetAuraMap.end())
        return &itr->second;
    else
        return NULL;
}

SpellEnchantProcEntry const* SpellMgr::GetSpellEnchantProcEvent(uint32 enchId) const
{
    SpellEnchantProcEventMap::const_iterator itr = mSpellEnchantProcEventMap.find(enchId);
    if (itr != mSpellEnchantProcEventMap.end())
        return &itr->second;
    return NULL;
}

bool SpellMgr::IsArenaAllowedEnchancment(uint32 ench_id) const
{
    return mEnchantCustomAttr[ench_id];
}

const std::vector<int32>* SpellMgr::GetSpellLinked(int32 spell_id) const
{
    SpellLinkedMap::const_iterator itr = mSpellLinkedMap.find(spell_id);
    return itr != mSpellLinkedMap.end() ? &(itr->second) : NULL;
}

PetLevelupSpellSet const* SpellMgr::GetPetLevelupSpellList(uint32 petFamily) const
{
    PetLevelupSpellMap::const_iterator itr = mPetLevelupSpellMap.find(petFamily);
    if (itr != mPetLevelupSpellMap.end())
        return &itr->second;
    else
        return NULL;
}

PetDefaultSpellsEntry const* SpellMgr::GetPetDefaultSpellsEntry(int32 id) const
{
    PetDefaultSpellsMap::const_iterator itr = mPetDefaultSpellsMap.find(id);
    if (itr != mPetDefaultSpellsMap.end())
        return &itr->second;
    return NULL;
}

SpellAreaMapBounds SpellMgr::GetSpellAreaMapBounds(uint32 spell_id) const
{
    return mSpellAreaMap.equal_range(spell_id);
}

SpellAreaForAuraMapBounds SpellMgr::GetSpellAreaForAuraMapBounds(uint32 spell_id) const
{
    return mSpellAreaForAuraMap.equal_range(spell_id);
}

SpellAreaForAreaMapBounds SpellMgr::GetSpellAreaForAreaMapBounds(uint32 area_id) const
{
    return mSpellAreaForAreaMap.equal_range(area_id);
}

SpellAreaForZoneMapBounds SpellMgr::GetSpellAreaForZoneMapBounds(uint32 zone_id) const
{
    return mSpellAreaForZoneMap.equal_range(zone_id);
}

SpellInfo const * SpellMgr::GetSpellOverride(Unit const *caster, SpellInfo const *origSpell) const
{
    {
        Unit::AuraEffectList const &effects = caster->GetAuraEffectsByType(SPELL_AURA_OVERRIDE_ACTIONBAR_SPELLS);
        for (Unit::AuraEffectList::const_iterator i = effects.begin(); i != effects.end(); ++i)
        {
            AuraEffect const *eff = *i;
            if (!eff->IsAffectingSpell(origSpell))
                continue;
            if (SpellInfo const *spell = GetSpellInfo(eff->GetAmount()))
                return spell;
        }
    }

    {
        Unit::AuraEffectList const &effects = caster->GetAuraEffectsByType(SPELL_AURA_OVERRIDE_ACTIONBAR_SPELLS_2);
        for (Unit::AuraEffectList::const_iterator i = effects.begin(); i != effects.end(); ++i)
        {
            AuraEffect const *eff = *i;
            if (!eff->IsAffectingSpell(origSpell))
                continue;
            if (SpellInfo const *spell = GetSpellInfo(eff->GetAmount()))
                return spell;
        }
    }

    return origSpell;
}

bool SpellArea::IsFitToRequirements(Player const* player, uint32 newZone, uint32 newArea) const
{
    if (gender != GENDER_NONE)                   // not in expected gender
        if (!player || gender != player->getGender())
            return false;

    if (raceMask)                                // not in expected race
        if (!player || !(raceMask & player->getRaceMask()))
            return false;

    if (zoneId)                                  // not in expected zone
        if (newZone != zoneId)
            return false;

    if (areaId)                                  // not in expected area
        if (newArea != areaId)
            return false;

    if (questStart)                              // not in expected required quest state
        if (!player || (((1 << player->GetQuestStatus(questStart)) & questStartStatus) == 0))
            return false;

    if (questEnd)                                // not in expected forbidden quest state
        if (!player || (((1 << player->GetQuestStatus(questEnd)) & questEndStatus) == 0))
            return false;

    if (auraSpell)                               // not have expected aura
        if (!player || (auraSpell > 0 && !player->HasAura(auraSpell)) || (auraSpell < 0 && player->HasAura(-auraSpell)))
            return false;

    if (player)
    {
        if (Battleground* bg = player->GetBattleground())
            return bg->IsSpellAllowed(spellId, player);
    }

    // Extra conditions
    switch (spellId)
    {
        case 74411: // Battleground - Dampening
        {
            if (!player)
                return false;

            /*if (Battlefield* bf = sBattlefieldMgr->GetBattlefieldByZoneId(player->GetZoneId()))
                return bf->IsWarTime();*/
            break;
        }
    }

    return true;
}

void SpellMgr::UnloadSpellInfoChains()
{
    for (SpellChainMap::iterator itr = mSpellChains.begin(); itr != mSpellChains.end(); ++itr)
        mSpellInfoMap[itr->first]->ChainEntry = NULL;

    mSpellChains.clear();
}

void SpellMgr::LoadSpellTalentRanks()
{
    // cleanup core data before reload - remove reference to ChainNode from SpellInfo
    for (SpellChainMap::iterator i = mSpellChains.begin(); i != mSpellChains.end(); ++i)
    {
        SpellInfoMap::iterator j = mSpellInfoMap.find(i->first);
        if (j != mSpellInfoMap.end())
            j->second->ChainEntry = NULL;
    }
}

void SpellMgr::LoadSpellRanks()
{
    // cleanup data and load spell ranks for talents from dbc
    LoadSpellTalentRanks();

    uint32 oldMSTime = getMSTime();

    //                                                     0             1      2
    QueryResult result = WorldDatabase.Query("SELECT first_spell_id, spell_id, rank from spell_ranks ORDER BY first_spell_id, rank");

    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 spell rank records. DB table `spell_ranks` is empty.");
        return;
    }

    uint32 count = 0;
    bool finished = false;

    do
    {
                        // spellid, rank
        std::list < std::pair < int32, int32 > > rankChain;
        int32 currentSpell = -1;
        int32 lastSpell = -1;

        // fill one chain
        while (currentSpell == lastSpell && !finished)
        {
            Field* fields = result->Fetch();

            currentSpell = fields[0].GetUInt32();
            if (lastSpell == -1)
                lastSpell = currentSpell;
            uint32 spell_id = fields[1].GetUInt32();
            uint32 rank = fields[2].GetUInt8();

            // don't drop the row if we're moving to the next rank
            if (currentSpell == lastSpell)
            {
                rankChain.push_back(std::make_pair(spell_id, rank));
                if (!result->NextRow())
                    finished = true;
            }
            else
                break;
        }
        // check if chain is made with valid first spell
        SpellInfo const* first = GetSpellInfo(lastSpell);
        if (!first)
        {
            TC_LOG_ERROR("sql.sql", "Spell rank identifier(first_spell_id) %u listed in `spell_ranks` does not exist!", lastSpell);
            continue;
        }
        // check if chain is long enough
        if (rankChain.size() < 2)
        {
            TC_LOG_ERROR("sql.sql", "There is only 1 spell rank for identifier(first_spell_id) %u in `spell_ranks`, entry is not needed!", lastSpell);
            continue;
        }
        int32 curRank = 0;
        bool valid = true;
        // check spells in chain
        for (std::list<std::pair<int32, int32> >::iterator itr = rankChain.begin(); itr!= rankChain.end(); ++itr)
        {
            SpellInfo const* spell = GetSpellInfo(itr->first);
            if (!spell)
            {
                TC_LOG_ERROR("sql.sql", "Spell %u (rank %u) listed in `spell_ranks` for chain %u does not exist!", itr->first, itr->second, lastSpell);
                valid = false;
                break;
            }
            ++curRank;
            if (itr->second != curRank)
            {
                TC_LOG_ERROR("sql.sql", "Spell %u (rank %u) listed in `spell_ranks` for chain %u does not have proper rank value(should be %u)!", itr->first, itr->second, lastSpell, curRank);
                valid = false;
                break;
            }
        }
        if (!valid)
            continue;
        int32 prevRank = 0;
        // insert the chain
        std::list<std::pair<int32, int32> >::iterator itr = rankChain.begin();
        do
        {
            ++count;
            int32 addedSpell = itr->first;

            if (mSpellInfoMap[addedSpell]->ChainEntry)
                TC_LOG_ERROR("sql.sql", "Spell %u (rank: %u, first: %u) listed in `spell_ranks` has already ChainEntry from dbc.", addedSpell, itr->second, lastSpell);

            mSpellChains[addedSpell].first = GetSpellInfo(lastSpell);
            mSpellChains[addedSpell].last = GetSpellInfo(rankChain.back().first);
            mSpellChains[addedSpell].rank = itr->second;
            mSpellChains[addedSpell].prev = GetSpellInfo(prevRank);

            SpellInfoMap::iterator spellItr = mSpellInfoMap.find(addedSpell);
            if (spellItr != mSpellInfoMap.end())
                spellItr->second->ChainEntry = &mSpellChains[addedSpell];

            prevRank = addedSpell;
            ++itr;

            if (itr == rankChain.end())
            {
                mSpellChains[addedSpell].next = NULL;
                break;
            }
            else
                mSpellChains[addedSpell].next = GetSpellInfo(itr->first);
        }
        while (true);
    }
    while (!finished);

    TC_LOG_INFO("server.loading", ">> Loaded %u spell rank records in %u ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void SpellMgr::LoadSpellRequired()
{
    uint32 oldMSTime = getMSTime();

    mSpellsReqSpell.clear();                                   // need for reload case
    mSpellReq.clear();                                         // need for reload case

    //                                                   0        1
    QueryResult result = WorldDatabase.Query("SELECT spell_id, req_spell from spell_required");

    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 spell required records. DB table `spell_required` is empty.");

        return;
    }

    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();

        uint32 spell_id = fields[0].GetUInt32();
        uint32 spell_req = fields[1].GetUInt32();

        // check if chain is made with valid first spell
        SpellInfo const* spell = GetSpellInfo(spell_id);
        if (!spell)
        {
            TC_LOG_ERROR("sql.sql", "spell_id %u in `spell_required` table is not found in dbcs, skipped", spell_id);
            continue;
        }

        SpellInfo const* reqSpell = GetSpellInfo(spell_req);
        if (!reqSpell)
        {
            TC_LOG_ERROR("sql.sql", "req_spell %u in `spell_required` table is not found in dbcs, skipped", spell_req);
            continue;
        }

        if (spell->IsRankOf(reqSpell))
        {
            TC_LOG_ERROR("sql.sql", "req_spell %u and spell_id %u in `spell_required` table are ranks of the same spell, entry not needed, skipped", spell_req, spell_id);
            continue;
        }

        if (IsSpellRequiringSpell(spell_id, spell_req))
        {
            TC_LOG_ERROR("sql.sql", "duplicated entry of req_spell %u and spell_id %u in `spell_required`, skipped", spell_req, spell_id);
            continue;
        }

        mSpellReq.insert (std::pair<uint32, uint32>(spell_id, spell_req));
        mSpellsReqSpell.insert (std::pair<uint32, uint32>(spell_req, spell_id));
        ++count;
    } while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded %u spell required records in %u ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void SpellMgr::LoadSpellLearnSkills()
{
    uint32 oldMSTime = getMSTime();

    mSpellLearnSkills.clear();                              // need for reload case

    // search auto-learned skills and add its to map also for use in unlearn spells/talents
    uint32 dbc_count = 0;
    for (SpellInfoMap::iterator itr = mSpellInfoMap.begin(); itr != mSpellInfoMap.end(); ++itr)
    {
        SpellInfo* entry = itr->second;

        if (!entry)
            continue;

        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
        {
            if (entry->Effects[i].Effect == SPELL_EFFECT_SKILL)
            {
                SpellLearnSkillNode dbc_node;
                dbc_node.skill = entry->Effects[i].MiscValue;
                dbc_node.step  = entry->Effects[i].CalcValue();
                if (dbc_node.skill != SKILL_RIDING)
                    dbc_node.value = 1;
                else
                    dbc_node.value = dbc_node.step * 75;
                dbc_node.maxvalue = dbc_node.step * 75;
                mSpellLearnSkills[itr->first] = dbc_node;
                ++dbc_count;
                break;
            }
        }
    }

    TC_LOG_INFO("server.loading", ">> Loaded %u Spell Learn Skills from DBC in %u ms", dbc_count, GetMSTimeDiffToNow(oldMSTime));
}

void SpellMgr::LoadSpellLearnSpells()
{
    uint32 oldMSTime = getMSTime();

    mSpellLearnSpells.clear();                              // need for reload case

    //                                                  0      1        2
    QueryResult result = WorldDatabase.Query("SELECT entry, SpellID, Active FROM spell_learn_spell");
    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 spell learn spells. DB table `spell_learn_spell` is empty.");
        return;
    }

    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();

        uint32 spell_id = fields[0].GetUInt32();

        SpellLearnSpellNode node;
        node.spell       = fields[1].GetUInt32();
        node.active      = fields[2].GetBool();
        node.autoLearned = false;

        if (!GetSpellInfo(spell_id))
        {
            TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_learn_spell` does not exist", spell_id);
            continue;
        }

        if (!GetSpellInfo(node.spell))
        {
            TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_learn_spell` learning not existed spell %u", spell_id, node.spell);
            continue;
        }

        if (GetTalentSpellCost(node.spell))
        {
            TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_learn_spell` attempt learning talent spell %u, skipped", spell_id, node.spell);
            continue;
        }

        mSpellLearnSpells.insert(SpellLearnSpellMap::value_type(spell_id, node));

        ++count;
    } while (result->NextRow());

    // search auto-learned spells and add its to map also for use in unlearn spells/talents
    uint32 dbc_count = 0;
    for (uint32 spell = 0; spell < GetSpellInfoStoreSize(); ++spell)
    {
        SpellInfo const* entry = GetSpellInfo(spell);

        if (!entry)
            continue;

        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
        {
            if (entry->Effects[i].Effect == SPELL_EFFECT_LEARN_SPELL)
            {
                SpellLearnSpellNode dbc_node;
                dbc_node.spell = entry->Effects[i].TriggerSpell;
                dbc_node.active = true;                     // all dbc based learned spells is active (show in spell book or hide by client itself)

                // ignore learning not existed spells (broken/outdated/or generic learnig spell 483
                if (!GetSpellInfo(dbc_node.spell))
                    continue;

                // talent or passive spells or skill-step spells auto-casted and not need dependent learning,
                // pet teaching spells must not be dependent learning (casted)
                // other required explicit dependent learning
                dbc_node.autoLearned = entry->Effects[i].TargetA.GetTarget() == TARGET_UNIT_PET || GetTalentSpellCost(spell) > 0 || entry->IsPassive() || entry->HasEffect(SPELL_EFFECT_SKILL_STEP);

                SpellLearnSpellMapBounds db_node_bounds = GetSpellLearnSpellMapBounds(spell);

                bool found = false;
                for (SpellLearnSpellMap::const_iterator itr = db_node_bounds.first; itr != db_node_bounds.second; ++itr)
                {
                    if (itr->second.spell == dbc_node.spell)
                    {
                        TC_LOG_ERROR("sql.sql", "Spell %u auto-learn spell %u in spell.dbc then the record in `spell_learn_spell` is redundant, please fix DB.",
                            spell, dbc_node.spell);
                        found = true;
                        break;
                    }
                }

                if (!found)                                  // add new spell-spell pair if not found
                {
                    mSpellLearnSpells.insert(SpellLearnSpellMap::value_type(spell, dbc_node));
                    ++dbc_count;
                }
            }
        }
    }

    TC_LOG_INFO("server.loading", ">> Loaded %u spell learn spells + %u found in DBC in %u ms", count, dbc_count, GetMSTimeDiffToNow(oldMSTime));
}

void SpellMgr::LoadSpellTargetPositions()
{
    uint32 oldMSTime = getMSTime();

    mSpellTargetPositions.clear();                                // need for reload case

    //                                               0   1            2      3          4          5          6
    QueryResult result = WorldDatabase.Query("SELECT ID, EffectIndex, MapID, PositionX, PositionY, PositionZ, Orientation FROM spell_target_position");
    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 spell target coordinates. DB table `spell_target_position` is empty.");
        return;
    }

    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();

        uint32 Spell_ID = fields[0].GetUInt32();
        SpellEffIndex effIndex = SpellEffIndex(fields[1].GetUInt8());

        SpellTargetPosition st;

        st.target_mapId       = fields[2].GetUInt16();
        st.target_X           = fields[3].GetFloat();
        st.target_Y           = fields[4].GetFloat();
        st.target_Z           = fields[5].GetFloat();
        st.target_Orientation = fields[6].GetFloat();

        MapEntry const* mapEntry = sMapStore.LookupEntry(st.target_mapId);
        if (!mapEntry)
        {
            TC_LOG_ERROR("sql.sql", "Spell (Id: %u, effIndex: %u) target map (ID: %u) does not exist in `Map.dbc`.", Spell_ID, effIndex, st.target_mapId);
            continue;
        }

        if (st.target_X==0 && st.target_Y==0 && st.target_Z==0)
        {
            TC_LOG_ERROR("sql.sql", "Spell (Id: %u, effIndex: %u) target coordinates not provided.", Spell_ID, effIndex);
            continue;
        }

        SpellInfo const* spellInfo = GetSpellInfo(Spell_ID);
        if (!spellInfo)
        {
            TC_LOG_ERROR("sql.sql", "Spell (Id: %u) listed in `spell_target_position` does not exist.", Spell_ID);
            continue;
        }

        if (spellInfo->Effects[effIndex].TargetA.GetTarget() == TARGET_DEST_DB || spellInfo->Effects[effIndex].TargetB.GetTarget() == TARGET_DEST_DB)
        {
            std::pair<uint32, SpellEffIndex> key = std::make_pair(Spell_ID, effIndex);
            mSpellTargetPositions[key] = st;
            ++count;
        }
        else
        {
            TC_LOG_ERROR("sql.sql", "Spell (Id: %u, effIndex: %u) listed in `spell_target_position` does not have target TARGET_DEST_DB (17).", Spell_ID, effIndex);
            continue;
        }
    } while (result->NextRow());

    /*
    // Check all spells
    for (uint32 i = 1; i < GetSpellInfoStoreSize; ++i)
    {
        SpellInfo const* spellInfo = GetSpellInfo(i);
        if (!spellInfo)
            continue;

        bool found = false;
        for (int j = 0; j < MAX_SPELL_EFFECTS; ++j)
        {
            switch (spellInfo->Effects[j].TargetA)
            {
                case TARGET_DEST_DB:
                    found = true;
                    break;
            }
            if (found)
                break;
            switch (spellInfo->Effects[j].TargetB)
            {
                case TARGET_DEST_DB:
                    found = true;
                    break;
            }
            if (found)
                break;
        }
        if (found)
        {
            if (!sSpellMgr->GetSpellTargetPosition(i))
                TC_LOG_DEBUG("spells", "Spell (ID: %u) does not have record in `spell_target_position`", i);
        }
    }*/

    TC_LOG_INFO("server.loading", ">> Loaded %u spell teleport coordinates in %u ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void SpellMgr::LoadSpellGroups()
{
    uint32 oldMSTime = getMSTime();

    mSpellSpellGroup.clear();                                  // need for reload case
    mSpellGroupSpell.clear();

    //                                                0     1
    QueryResult result = WorldDatabase.Query("SELECT id, spell_id FROM spell_group");
    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 spell group definitions. DB table `spell_group` is empty.");
        return;
    }

    std::set<uint32> groups;
    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();

        uint32 group_id = fields[0].GetUInt32();
        if (group_id <= SPELL_GROUP_DB_RANGE_MIN && group_id >= SPELL_GROUP_CORE_RANGE_MAX)
        {
            TC_LOG_ERROR("sql.sql", "SpellGroup id %u listed in `spell_group` is in core range, but is not defined in core!", group_id);
            continue;
        }
        int32 spell_id = fields[1].GetInt32();

        groups.insert(std::set<uint32>::value_type(group_id));
        mSpellGroupSpell.insert(SpellGroupSpellMap::value_type((SpellGroup)group_id, spell_id));
    } while (result->NextRow());

    for (SpellGroupSpellMap::iterator itr = mSpellGroupSpell.begin(); itr!= mSpellGroupSpell.end();)
    {
        if (itr->second < 0)
        {
            if (groups.find(abs(itr->second)) == groups.end())
            {
                TC_LOG_ERROR("sql.sql", "SpellGroup id %u listed in `spell_group` does not exist", abs(itr->second));
                mSpellGroupSpell.erase(itr++);
            }
            else
                ++itr;
        }
        else
        {
            SpellInfo const* spellInfo = GetSpellInfo(itr->second);

            if (!spellInfo)
            {
                TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_group` does not exist", itr->second);
                mSpellGroupSpell.erase(itr++);
            }
            else if (spellInfo->GetRank() > 1)
            {
                TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_group` is not first rank of spell", itr->second);
                mSpellGroupSpell.erase(itr++);
            }
            else
                ++itr;
        }
    }

    for (std::set<uint32>::iterator groupItr = groups.begin(); groupItr != groups.end(); ++groupItr)
    {
        std::set<uint32> spells;
        GetSetOfSpellsInSpellGroup(SpellGroup(*groupItr), spells);

        for (std::set<uint32>::iterator spellItr = spells.begin(); spellItr != spells.end(); ++spellItr)
        {
            ++count;
            mSpellSpellGroup.insert(SpellSpellGroupMap::value_type(*spellItr, SpellGroup(*groupItr)));
        }
    }

    TC_LOG_INFO("server.loading", ">> Loaded %u spell group definitions in %u ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void SpellMgr::LoadSpellGroupStackRules()
{
    uint32 oldMSTime = getMSTime();

    mSpellGroupStack.clear();                                  // need for reload case

    //                                                       0         1
    QueryResult result = WorldDatabase.Query("SELECT group_id, stack_rule FROM spell_group_stack_rules");
    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 spell group stack rules. DB table `spell_group_stack_rules` is empty.");
        return;
    }

    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();

        uint32 group_id = fields[0].GetUInt32();
        uint8 stack_rule = fields[1].GetInt8();
        if (stack_rule >= SPELL_GROUP_STACK_RULE_MAX)
        {
            TC_LOG_ERROR("sql.sql", "SpellGroupStackRule %u listed in `spell_group_stack_rules` does not exist", stack_rule);
            continue;
        }

        SpellGroupSpellMapBounds spellGroup = GetSpellGroupSpellMapBounds((SpellGroup)group_id);

        if (spellGroup.first == spellGroup.second)
        {
            TC_LOG_ERROR("sql.sql", "SpellGroup id %u listed in `spell_group_stack_rules` does not exist", group_id);
            continue;
        }

        mSpellGroupStack[(SpellGroup)group_id] = (SpellGroupStackRule)stack_rule;

        ++count;
    } while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded %u spell group stack rules in %u ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void SpellMgr::LoadSpellProcEvents()
{
    uint32 oldMSTime = getMSTime();

    mSpellProcEventMap.clear();                             // need for reload case

    //                                                0      1           2                3                 4                 5                 6          7       8        9             10
    QueryResult result = WorldDatabase.Query("SELECT entry, SchoolMask, SpellFamilyName, SpellFamilyMask0, SpellFamilyMask1, SpellFamilyMask2, procFlags, procEx, ppmRate, CustomChance, Cooldown FROM spell_proc_event");
    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 spell proc event conditions. DB table `spell_proc_event` is empty.");
        return;
    }

    uint32 count = 0;

    do
    {
        Field* fields = result->Fetch();

        int32 spellId = fields[0].GetInt32();

        bool allRanks = false;
        if (spellId < 0)
        {
            allRanks = true;
            spellId = -spellId;
        }

        SpellInfo const* spellInfo = GetSpellInfo(spellId);
        if (!spellInfo)
        {
            TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_proc_event` does not exist", spellId);
            continue;
        }

        if (allRanks)
        {
            if (!spellInfo->IsRanked())
                TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_proc_event` with all ranks, but spell has no ranks.", spellId);

            if (spellInfo->GetFirstRankSpell()->Id != uint32(spellId))
            {
                TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_proc_event` is not first rank of spell.", spellId);
                continue;
            }
        }

        SpellProcEventEntry spellProcEvent;

        spellProcEvent.schoolMask         = fields[1].GetInt8();
        spellProcEvent.spellFamilyName    = fields[2].GetUInt16();
        spellProcEvent.spellFamilyMask[0] = fields[3].GetUInt32();
        spellProcEvent.spellFamilyMask[1] = fields[4].GetUInt32();
        spellProcEvent.spellFamilyMask[2] = fields[5].GetUInt32();
        spellProcEvent.procFlags          = fields[6].GetUInt32();
        spellProcEvent.procEx             = fields[7].GetUInt32();
        spellProcEvent.ppmRate            = fields[8].GetFloat();
        spellProcEvent.customChance       = fields[9].GetFloat();
        spellProcEvent.cooldown           = fields[10].GetUInt32();

        while (spellInfo)
        {
            if (mSpellProcEventMap.find(spellInfo->Id) != mSpellProcEventMap.end())
            {
                TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_proc_event` already has its first rank in table.", spellInfo->Id);
                break;
            }

            if (!spellInfo->ProcFlags && !spellProcEvent.procFlags)
                TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_proc_event` probally not triggered spell", spellInfo->Id);

            mSpellProcEventMap[spellInfo->Id] = spellProcEvent;

            if (allRanks)
                spellInfo = spellInfo->GetNextRankSpell();
            else
                break;
        }

        ++count;
    }
    while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded %u extra spell proc event conditions in %u ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void SpellMgr::LoadSpellProcs()
{
    uint32 oldMSTime = getMSTime();

    mSpellProcMap.clear();                             // need for reload case

    //                                                 0        1           2                3                 4                 5                 6         7              8               9        10              11             12      13        14
    QueryResult result = WorldDatabase.Query("SELECT spellId, schoolMask, spellFamilyName, spellFamilyMask0, spellFamilyMask1, spellFamilyMask2, typeMask, spellTypeMask, spellPhaseMask, hitMask, attributesMask, ratePerMinute, chance, cooldown, charges FROM spell_proc");
    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 spell proc conditions and data. DB table `spell_proc` is empty.");
        return;
    }

    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();

        int32 spellId = fields[0].GetInt32();

        bool allRanks = false;
        if (spellId < 0)
        {
            allRanks = true;
            spellId = -spellId;
        }

        SpellInfo const* spellInfo = GetSpellInfo(spellId);
        if (!spellInfo)
        {
            TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_proc` does not exist", spellId);
            continue;
        }

        if (allRanks)
        {
            if (!spellInfo->IsRanked())
                TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_proc` with all ranks, but spell has no ranks.", spellId);

            if (spellInfo->GetFirstRankSpell()->Id != uint32(spellId))
            {
                TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_proc` is not first rank of spell.", spellId);
                continue;
            }
        }

        SpellProcEntry baseProcEntry;

        baseProcEntry.schoolMask      = fields[1].GetInt8();
        baseProcEntry.spellFamilyName = fields[2].GetUInt16();
        baseProcEntry.spellFamilyMask[0] = fields[3].GetUInt32();
        baseProcEntry.spellFamilyMask[1] = fields[4].GetUInt32();
        baseProcEntry.spellFamilyMask[2] = fields[5].GetUInt32();
        baseProcEntry.typeMask        = fields[6].GetUInt32();
        baseProcEntry.spellTypeMask   = fields[7].GetUInt32();
        baseProcEntry.spellPhaseMask  = fields[8].GetUInt32();
        baseProcEntry.hitMask         = fields[9].GetUInt32();
        baseProcEntry.attributesMask  = fields[10].GetUInt32();
        baseProcEntry.ratePerMinute   = fields[11].GetFloat();
        baseProcEntry.chance          = fields[12].GetFloat();
        float cooldown                = fields[13].GetFloat();
        baseProcEntry.cooldown        = uint32(cooldown);
        baseProcEntry.charges         = fields[14].GetUInt32();

        while (spellInfo)
        {
            if (mSpellProcMap.find(spellInfo->Id) != mSpellProcMap.end())
            {
                TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_proc` already has its first rank in table.", spellInfo->Id);
                break;
            }

            SpellProcEntry procEntry = SpellProcEntry(baseProcEntry);

            // take defaults from dbcs
            if (!procEntry.typeMask)
                procEntry.typeMask = spellInfo->ProcFlags;
            if (!procEntry.charges)
                procEntry.charges = spellInfo->ProcCharges;
            if (!procEntry.chance && !procEntry.ratePerMinute)
                procEntry.chance = float(spellInfo->ProcChance);

            // validate data
            if (procEntry.schoolMask & ~SPELL_SCHOOL_MASK_ALL)
                TC_LOG_ERROR("sql.sql", "`spell_proc` table entry for spellId %u has wrong `schoolMask` set: %u", spellInfo->Id, procEntry.schoolMask);
            if (procEntry.spellFamilyName && (procEntry.spellFamilyName < 3 || procEntry.spellFamilyName > 17 || procEntry.spellFamilyName == 14 || procEntry.spellFamilyName == 16))
                TC_LOG_ERROR("sql.sql", "`spell_proc` table entry for spellId %u has wrong `spellFamilyName` set: %u", spellInfo->Id, procEntry.spellFamilyName);
            if (procEntry.chance < 0)
            {
                TC_LOG_ERROR("sql.sql", "`spell_proc` table entry for spellId %u has negative value in `chance` field", spellInfo->Id);
                procEntry.chance = 0;
            }
            if (procEntry.ratePerMinute < 0)
            {
                TC_LOG_ERROR("sql.sql", "`spell_proc` table entry for spellId %u has negative value in `ratePerMinute` field", spellInfo->Id);
                procEntry.ratePerMinute = 0;
            }
            if (cooldown < 0)
            {
                TC_LOG_ERROR("sql.sql", "`spell_proc` table entry for spellId %u has negative value in `cooldown` field", spellInfo->Id);
                procEntry.cooldown = 0;
            }
            if (procEntry.chance == 0 && procEntry.ratePerMinute == 0)
                TC_LOG_ERROR("sql.sql", "`spell_proc` table entry for spellId %u doesn't have `chance` and `ratePerMinute` values defined, proc will not be triggered", spellInfo->Id);
            if (procEntry.charges > 99)
            {
                TC_LOG_ERROR("sql.sql", "`spell_proc` table entry for spellId %u has too big value in `charges` field", spellInfo->Id);
                procEntry.charges = 99;
            }
            if (!procEntry.typeMask)
                TC_LOG_ERROR("sql.sql", "`spell_proc` table entry for spellId %u doesn't have `typeMask` value defined, proc will not be triggered", spellInfo->Id);
            if (procEntry.spellTypeMask & ~PROC_SPELL_TYPE_MASK_ALL)
                TC_LOG_ERROR("sql.sql", "`spell_proc` table entry for spellId %u has wrong `spellTypeMask` set: %u", spellInfo->Id, procEntry.spellTypeMask);
            if (procEntry.spellTypeMask && !(procEntry.typeMask & (SPELL_PROC_FLAG_MASK | PERIODIC_PROC_FLAG_MASK)))
                TC_LOG_ERROR("sql.sql", "`spell_proc` table entry for spellId %u has `spellTypeMask` value defined, but it won't be used for defined `typeMask` value", spellInfo->Id);
            if (!procEntry.spellPhaseMask && procEntry.typeMask & REQ_SPELL_PHASE_PROC_FLAG_MASK)
                TC_LOG_ERROR("sql.sql", "`spell_proc` table entry for spellId %u doesn't have `spellPhaseMask` value defined, but it's required for defined `typeMask` value, proc will not be triggered", spellInfo->Id);
            if (procEntry.spellPhaseMask & ~PROC_SPELL_PHASE_MASK_ALL)
                TC_LOG_ERROR("sql.sql", "`spell_proc` table entry for spellId %u has wrong `spellPhaseMask` set: %u", spellInfo->Id, procEntry.spellPhaseMask);
            if (procEntry.spellPhaseMask && !(procEntry.typeMask & REQ_SPELL_PHASE_PROC_FLAG_MASK))
                TC_LOG_ERROR("sql.sql", "`spell_proc` table entry for spellId %u has `spellPhaseMask` value defined, but it won't be used for defined `typeMask` value", spellInfo->Id);
            if (procEntry.hitMask & ~PROC_HIT_MASK_ALL)
                TC_LOG_ERROR("sql.sql", "`spell_proc` table entry for spellId %u has wrong `hitMask` set: %u", spellInfo->Id, procEntry.hitMask);
            if (procEntry.hitMask && !(procEntry.typeMask & TAKEN_HIT_PROC_FLAG_MASK || (procEntry.typeMask & DONE_HIT_PROC_FLAG_MASK && (!procEntry.spellPhaseMask || procEntry.spellPhaseMask & (PROC_SPELL_PHASE_HIT | PROC_SPELL_PHASE_FINISH)))))
                TC_LOG_ERROR("sql.sql", "`spell_proc` table entry for spellId %u has `hitMask` value defined, but it won't be used for defined `typeMask` and `spellPhaseMask` values", spellInfo->Id);

            mSpellProcMap[spellInfo->Id] = procEntry;

            if (allRanks)
                spellInfo = spellInfo->GetNextRankSpell();
            else
                break;
        }
        ++count;
    }
    while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded %u spell proc conditions and data in %u ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void SpellMgr::LoadSpellBonusess()
{
    uint32 oldMSTime = getMSTime();

    mSpellBonusMap.clear();                             // need for reload case

    //                                                0      1             2          3         4
    QueryResult result = WorldDatabase.Query("SELECT entry, direct_bonus, dot_bonus, ap_bonus, ap_dot_bonus FROM spell_bonus_data");
    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 spell bonus data. DB table `spell_bonus_data` is empty.");
        return;
    }

    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();
        uint32 entry = fields[0].GetUInt32();

        SpellInfo const* spell = GetSpellInfo(entry);
        if (!spell)
        {
            TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_bonus_data` does not exist", entry);
            continue;
        }

        SpellBonusEntry& sbe = mSpellBonusMap[entry];
        sbe.direct_damage = fields[1].GetFloat();
        sbe.dot_damage    = fields[2].GetFloat();
        sbe.ap_bonus      = fields[3].GetFloat();
        sbe.ap_dot_bonus   = fields[4].GetFloat();

        ++count;
    } while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded %u extra spell bonus data in %u ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void SpellMgr::LoadSpellThreats()
{
    uint32 oldMSTime = getMSTime();

    mSpellThreatMap.clear();                                // need for reload case

    //                                                0      1        2       3
    QueryResult result = WorldDatabase.Query("SELECT entry, flatMod, pctMod, apPctMod FROM spell_threat");
    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 aggro generating spells. DB table `spell_threat` is empty.");
        return;
    }

    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();

        uint32 entry = fields[0].GetUInt32();

        if (!GetSpellInfo(entry))
        {
            TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_threat` does not exist", entry);
            continue;
        }

        SpellThreatEntry ste;
        ste.flatMod  = fields[1].GetInt32();
        ste.pctMod   = fields[2].GetFloat();
        ste.apPctMod = fields[3].GetFloat();

        mSpellThreatMap[entry] = ste;
        ++count;
    } while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded %u SpellThreatEntries in %u ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void SpellMgr::LoadSkillLineAbilityMap()
{
    uint32 oldMSTime = getMSTime();

    mSkillLineAbilityMap.clear();

    uint32 count = 0;

    for (uint32 i = 0; i < sSkillLineAbilityStore.GetNumRows(); ++i)
    {
        SkillLineAbilityEntry const* SkillInfo = sSkillLineAbilityStore.LookupEntry(i);
        if (!SkillInfo)
            continue;

        mSkillLineAbilityMap.insert(SkillLineAbilityMap::value_type(SkillInfo->spellId, SkillInfo));
        ++count;
    }

    TC_LOG_INFO("server.loading", ">> Loaded %u SkillLineAbility MultiMap Data in %u ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void SpellMgr::LoadSpellPetAuras()
{
    uint32 oldMSTime = getMSTime();

    mSpellPetAuraMap.clear();                                  // need for reload case

    //                                                  0       1       2    3
    QueryResult result = WorldDatabase.Query("SELECT spell, effectId, pet, aura FROM spell_pet_auras");
    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 spell pet auras. DB table `spell_pet_auras` is empty.");
        return;
    }

    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();

        uint32 spell = fields[0].GetUInt32();
        uint8 eff = fields[1].GetUInt8();
        uint32 pet = fields[2].GetUInt32();
        uint32 aura = fields[3].GetUInt32();

        SpellPetAuraMap::iterator itr = mSpellPetAuraMap.find((spell<<8) + eff);
        if (itr != mSpellPetAuraMap.end())
            itr->second.AddAura(pet, aura);
        else
        {
            SpellInfo const* spellInfo = GetSpellInfo(spell);
            if (!spellInfo)
            {
                TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_pet_auras` does not exist", spell);
                continue;
            }
            if (spellInfo->Effects[eff].Effect != SPELL_EFFECT_DUMMY &&
               (spellInfo->Effects[eff].Effect != SPELL_EFFECT_APPLY_AURA ||
                spellInfo->Effects[eff].ApplyAuraName != SPELL_AURA_DUMMY))
            {
                TC_LOG_ERROR("spells", "Spell %u listed in `spell_pet_auras` does not have dummy aura or dummy effect", spell);
                continue;
            }

            SpellInfo const* spellInfo2 = GetSpellInfo(aura);
            if (!spellInfo2)
            {
                TC_LOG_ERROR("sql.sql", "Aura %u listed in `spell_pet_auras` does not exist", aura);
                continue;
            }

            PetAura pa(pet, aura, spellInfo->Effects[eff].TargetA.GetTarget() == TARGET_UNIT_PET, spellInfo->Effects[eff].CalcValue());
            mSpellPetAuraMap[(spell<<8) + eff] = pa;
        }

        ++count;
    } while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded %u spell pet auras in %u ms", count, GetMSTimeDiffToNow(oldMSTime));
}

// Fill custom data about enchancments
void SpellMgr::LoadEnchantCustomAttr()
{
    uint32 oldMSTime = getMSTime();

    uint32 size = sSpellItemEnchantmentStore.GetNumRows();
    mEnchantCustomAttr.resize(size);

    for (uint32 i = 0; i < size; ++i)
       mEnchantCustomAttr[i] = 0;

    uint32 count = 0;
    for (SpellInfoMap::iterator itr = mSpellInfoMap.begin(); itr != mSpellInfoMap.end(); ++itr)
    {
        SpellInfo* spellInfo = itr->second;
        if (!spellInfo)
            continue;

        /// @todo find a better check
        if (!(spellInfo->AttributesEx2 & SPELL_ATTR2_PRESERVE_ENCHANT_IN_ARENA))
            continue;

        for (uint32 j = 0; j < MAX_SPELL_EFFECTS; ++j)
        {
            if (spellInfo->Effects[j].Effect == SPELL_EFFECT_ENCHANT_ITEM_TEMPORARY)
            {
                uint32 enchId = spellInfo->Effects[j].MiscValue;
                SpellItemEnchantmentEntry const* ench = sSpellItemEnchantmentStore.LookupEntry(enchId);
                if (!ench)
                    continue;
                mEnchantCustomAttr[enchId] = true;
                ++count;
                break;
            }
        }
    }

    TC_LOG_INFO("server.loading", ">> Loaded %u custom enchant attributes in %u ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void SpellMgr::LoadSpellEnchantProcData()
{
    uint32 oldMSTime = getMSTime();

    mSpellEnchantProcEventMap.clear();                             // need for reload case

    //                                                  0         1           2         3
    QueryResult result = WorldDatabase.Query("SELECT entry, customChance, PPMChance, procEx FROM spell_enchant_proc_data");
    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 spell enchant proc event conditions. DB table `spell_enchant_proc_data` is empty.");
        return;
    }

    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();

        uint32 enchantId = fields[0].GetUInt32();

        SpellItemEnchantmentEntry const* ench = sSpellItemEnchantmentStore.LookupEntry(enchantId);
        if (!ench)
        {
            TC_LOG_ERROR("sql.sql", "Enchancment %u listed in `spell_enchant_proc_data` does not exist", enchantId);
            continue;
        }

        SpellEnchantProcEntry spe;

        spe.customChance = fields[1].GetUInt32();
        spe.PPMChance = fields[2].GetFloat();
        spe.procEx = fields[3].GetUInt32();

        mSpellEnchantProcEventMap[enchantId] = spe;

        ++count;
    } while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded %u enchant proc data definitions in %u ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void SpellMgr::LoadSpellLinked()
{
    uint32 oldMSTime = getMSTime();

    mSpellLinkedMap.clear();    // need for reload case

    //                                                0              1             2
    QueryResult result = WorldDatabase.Query("SELECT spell_trigger, spell_effect, type FROM spell_linked_spell");
    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 linked spells. DB table `spell_linked_spell` is empty.");
        return;
    }

    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();

        int32 trigger = fields[0].GetInt32();
        int32 effect = fields[1].GetInt32();
        int32 type = fields[2].GetUInt8();

        SpellInfo const* spellInfo = GetSpellInfo(abs(trigger));
        if (!spellInfo)
        {
            TC_LOG_ERROR("sql.sql", "Spell trigger %u listed in `spell_linked_spell` does not exist", abs(trigger));
            continue;
        }
        spellInfo = GetSpellInfo(abs(effect));
        if (!spellInfo)
        {
            TC_LOG_ERROR("sql.sql", "Spell effect %u listed in `spell_linked_spell` does not exist", abs(effect));
            continue;
        }

        if (type) //we will find a better way when more types are needed
        {
            if (trigger > 0)
                trigger += SPELL_LINKED_MAX_SPELLS * type;
            else
                trigger -= SPELL_LINKED_MAX_SPELLS * type;
        }
        mSpellLinkedMap[trigger].push_back(effect);

        ++count;
    } while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded %u linked spells in %u ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void SpellMgr::LoadPetLevelupSpellMap()
{
    uint32 oldMSTime = getMSTime();

    mPetLevelupSpellMap.clear();                                   // need for reload case

    uint32 count = 0;
    uint32 family_count = 0;

    for (uint32 i = 0; i < sCreatureFamilyStore.GetNumRows(); ++i)
    {
        CreatureFamilyEntry const* creatureFamily = sCreatureFamilyStore.LookupEntry(i);
        if (!creatureFamily)                                     // not exist
            continue;

        for (uint8 j = 0; j < 2; ++j)
        {
            if (!creatureFamily->skillLine[j])
                continue;

            for (uint32 k = 0; k < sSkillLineAbilityStore.GetNumRows(); ++k)
            {
                SkillLineAbilityEntry const* skillLine = sSkillLineAbilityStore.LookupEntry(k);
                if (!skillLine)
                    continue;

                //if (skillLine->skillId != creatureFamily->skillLine[0] &&
                //    (!creatureFamily->skillLine[1] || skillLine->skillId != creatureFamily->skillLine[1]))
                //    continue;

                if (skillLine->skillId != creatureFamily->skillLine[j])
                    continue;

                if (skillLine->learnOnGetSkill != ABILITY_LEARNED_ON_GET_RACE_OR_CLASS_SKILL)
                    continue;

                SpellInfo const* spell = GetSpellInfo(skillLine->spellId);
                if (!spell) // not exist or triggered or talent
                    continue;

                if (!spell->SpellLevel)
                    continue;

                // A severe hack. Probably there is some generic solution.
                if (skillLine->skillId == 782 && spell->AttributesEx4 & SPELL_ATTR4_UNK15)
                    continue;

                PetLevelupSpellSet& spellSet = mPetLevelupSpellMap[creatureFamily->ID];
                if (spellSet.empty())
                    ++family_count;

                spellSet.insert(PetLevelupSpellSet::value_type(spell->SpellLevel, spell->Id));
                ++count;
            }
        }
    }

    {
        // Ghoul completely lacks Avoidance in its skill line
        SpellInfo const * const avoidance = GetSpellInfo(62137);
        PetLevelupSpellSet& spellSet = mPetLevelupSpellMap[CREATURE_FAMILY_GHOUL];
        spellSet.insert(PetLevelupSpellSet::value_type(avoidance->SpellLevel, avoidance->Id));
        ++count;
    }

    TC_LOG_INFO("server.loading", ">> Loaded %u pet levelup and default spells for %u families in %u ms", count, family_count, GetMSTimeDiffToNow(oldMSTime));
}

bool LoadPetDefaultSpells_helper(CreatureTemplate const* cInfo, PetDefaultSpellsEntry& petDefSpells)
{
    // skip empty list;
    bool have_spell = false;
    for (uint8 j = 0; j < MAX_CREATURE_SPELL_DATA_SLOT; ++j)
    {
        if (petDefSpells.spellid[j])
        {
            have_spell = true;
            break;
        }
    }
    if (!have_spell)
        return false;

    // remove duplicates with levelupSpells if any
    if (PetLevelupSpellSet const* levelupSpells = cInfo->family ? sSpellMgr->GetPetLevelupSpellList(cInfo->family) : NULL)
    {
        for (uint8 j = 0; j < MAX_CREATURE_SPELL_DATA_SLOT; ++j)
        {
            if (!petDefSpells.spellid[j])
                continue;

            for (PetLevelupSpellSet::const_iterator itr = levelupSpells->begin(); itr != levelupSpells->end(); ++itr)
            {
                if (itr->second == petDefSpells.spellid[j])
                {
                    petDefSpells.spellid[j] = 0;
                    break;
                }
            }
        }
    }

    // skip empty list;
    have_spell = false;
    for (uint8 j = 0; j < MAX_CREATURE_SPELL_DATA_SLOT; ++j)
    {
        if (petDefSpells.spellid[j])
        {
            have_spell = true;
            break;
        }
    }

    return have_spell;
}

void SpellMgr::LoadPetDefaultSpells()
{
    uint32 oldMSTime = getMSTime();

    mPetDefaultSpellsMap.clear();

    uint32 countCreature = 0;
    uint32 countData = 0;

    CreatureTemplateContainer const* ctc = sObjectMgr->GetCreatureTemplates();
    for (CreatureTemplateContainer::const_iterator itr = ctc->begin(); itr != ctc->end(); ++itr)
    {
        if (!itr->second.PetSpellDataId)
            continue;

        // for creature with PetSpellDataId get default pet spells from dbc
        CreatureSpellDataEntry const* spellDataEntry = sCreatureSpellDataStore.LookupEntry(itr->second.PetSpellDataId);
        if (!spellDataEntry)
            continue;

        int32 petSpellsId = -int32(itr->second.PetSpellDataId);
        PetDefaultSpellsEntry petDefSpells;
        for (uint8 j = 0; j < MAX_CREATURE_SPELL_DATA_SLOT; ++j)
            petDefSpells.spellid[j] = spellDataEntry->spellId[j];

        if (LoadPetDefaultSpells_helper(&itr->second, petDefSpells))
        {
            mPetDefaultSpellsMap[petSpellsId] = petDefSpells;
            ++countData;
        }
    }

    TC_LOG_INFO("server.loading", ">> Loaded addition spells for %u pet spell data entries in %u ms", countData, GetMSTimeDiffToNow(oldMSTime));

    TC_LOG_INFO("server.loading", "Loading summonable creature templates...");
    oldMSTime = getMSTime();

    // different summon spells
    for (SpellInfoMap::iterator itr = mSpellInfoMap.begin(); itr != mSpellInfoMap.end(); ++itr)
    {
        SpellInfo* spellEntry = itr->second;
        if (!spellEntry)
            continue;

        for (uint8 k = 0; k < MAX_SPELL_EFFECTS; ++k)
        {
            if (spellEntry->Effects[k].Effect == SPELL_EFFECT_SUMMON || spellEntry->Effects[k].Effect == SPELL_EFFECT_SUMMON_PET)
            {
                uint32 creature_id = spellEntry->Effects[k].MiscValue;
                CreatureTemplate const* cInfo = sObjectMgr->GetCreatureTemplate(creature_id);
                if (!cInfo)
                    continue;

                // already loaded
                if (cInfo->PetSpellDataId)
                    continue;

                // tameable pets can't have additional spells
                if (cInfo->IsTameable(true))
                    continue;

                // for creature without PetSpellDataId get default pet spells from creature_template
                int32 petSpellsId = cInfo->Entry;
                if (mPetDefaultSpellsMap.find(cInfo->Entry) != mPetDefaultSpellsMap.end())
                    continue;

                PetDefaultSpellsEntry petDefSpells;
                for (uint8 j = 0; j < MAX_CREATURE_SPELL_DATA_SLOT; ++j)
                    petDefSpells.spellid[j] = cInfo->spells[j];

                if (LoadPetDefaultSpells_helper(cInfo, petDefSpells))
                {
                    mPetDefaultSpellsMap[petSpellsId] = petDefSpells;
                    ++countCreature;
                }
            }
        }
    }

    TC_LOG_INFO("server.loading", ">> Loaded %u summonable creature templates in %u ms", countCreature, GetMSTimeDiffToNow(oldMSTime));
}

void SpellMgr::LoadSpellAreas()
{
    uint32 oldMSTime = getMSTime();

    mSpellAreaMap.clear();                                  // need for reload case
    mSpellAreaForAuraMap.clear();
    mSpellAreaForAreaMap.clear();
    mSpellAreaForZoneMap.clear();

    //                                                  0     1         2              3               4                 5          6          7       8         9
    QueryResult result = WorldDatabase.Query("SELECT spell, area, quest_start, quest_start_status, quest_end_status, quest_end, aura_spell, racemask, gender, autocast FROM spell_area");
    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 spell area requirements. DB table `spell_area` is empty.");

        return;
    }

    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();

        uint32 spell = fields[0].GetUInt32();
        SpellArea spellArea;
        spellArea.spellId             = spell;
        spellArea.zoneId              = fields[1].GetUInt32();
        spellArea.areaId              = 0;
        spellArea.questStart          = fields[2].GetUInt32();
        spellArea.questStartStatus    = fields[3].GetUInt32();
        spellArea.questEndStatus      = fields[4].GetUInt32();
        spellArea.questEnd            = fields[5].GetUInt32();
        spellArea.auraSpell           = fields[6].GetInt32();
        spellArea.raceMask            = fields[7].GetUInt32();
        spellArea.gender              = Gender(fields[8].GetUInt8());
        spellArea.autocast            = fields[9].GetBool();

        if (SpellInfo const* spellInfo = GetSpellInfo(spell))
        {
            if (spellArea.autocast)
                const_cast<SpellInfo*>(spellInfo)->Attributes |= SPELL_ATTR0_CANT_CANCEL;
        }
        else
        {
            TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_area` does not exist", spell);
            continue;
        }

        {
            bool ok = true;
            SpellAreaMapBounds sa_bounds = GetSpellAreaMapBounds(spellArea.spellId);
            for (SpellAreaMap::const_iterator itr = sa_bounds.first; itr != sa_bounds.second; ++itr)
            {
                if (spellArea.spellId != itr->second.spellId)
                    continue;
                if (spellArea.zoneId != itr->second.zoneId)
                    continue;
                if (spellArea.questStart != itr->second.questStart)
                    continue;
                if (spellArea.auraSpell != itr->second.auraSpell)
                    continue;
                if ((spellArea.raceMask & itr->second.raceMask) == 0)
                    continue;
                if (spellArea.gender != itr->second.gender)
                    continue;

                // duplicate by requirements
                ok = false;
                break;
            }

            if (!ok)
            {
                TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_area` already listed with similar requirements.", spell);
                continue;
            }
        }

        if (spellArea.zoneId)
        {
            const AreaTableEntry* areaEntry = GetAreaEntryByAreaID(spellArea.zoneId);

            if (!areaEntry)
            {
                TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_area` have wrong zone/area (%u) requirement", spell, spellArea.zoneId);
                continue;
            }

            if (areaEntry->zone > 0)
            {
                spellArea.areaId = spellArea.zoneId;
                spellArea.zoneId = 0;
            }
        }

        if (spellArea.questStart && !sObjectMgr->GetQuestTemplate(spellArea.questStart))
        {
            TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_area` have wrong start quest (%u) requirement", spell, spellArea.questStart);
            continue;
        }

        if (spellArea.questEnd)
        {
            if (!sObjectMgr->GetQuestTemplate(spellArea.questEnd))
            {
                TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_area` have wrong end quest (%u) requirement", spell, spellArea.questEnd);
                continue;
            }
        }

        if (spellArea.auraSpell)
        {
            SpellInfo const* spellInfo = GetSpellInfo(abs(spellArea.auraSpell));
            if (!spellInfo)
            {
                TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_area` have wrong aura spell (%u) requirement", spell, abs(spellArea.auraSpell));
                continue;
            }

            if (uint32(abs(spellArea.auraSpell)) == spellArea.spellId)
            {
                TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_area` have aura spell (%u) requirement for itself", spell, abs(spellArea.auraSpell));
                continue;
            }

            // not allow autocast chains by auraSpell field (but allow use as alternative if not present)
            if (spellArea.autocast && spellArea.auraSpell > 0)
            {
                bool chain = false;
                SpellAreaForAuraMapBounds saBound = GetSpellAreaForAuraMapBounds(spellArea.spellId);
                for (SpellAreaForAuraMap::const_iterator itr = saBound.first; itr != saBound.second; ++itr)
                {
                    if (itr->second->autocast && itr->second->auraSpell > 0)
                    {
                        chain = true;
                        break;
                    }
                }

                if (chain)
                {
                    TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_area` have aura spell (%u) requirement that itself autocast from aura", spell, spellArea.auraSpell);
                    continue;
                }

                SpellAreaMapBounds saBound2 = GetSpellAreaMapBounds(spellArea.auraSpell);
                for (SpellAreaMap::const_iterator itr2 = saBound2.first; itr2 != saBound2.second; ++itr2)
                {
                    if (itr2->second.autocast && itr2->second.auraSpell > 0)
                    {
                        chain = true;
                        break;
                    }
                }

                if (chain)
                {
                    TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_area` have aura spell (%u) requirement that itself autocast from aura", spell, spellArea.auraSpell);
                    continue;
                }
            }
        }

        if (spellArea.raceMask && (spellArea.raceMask & RACEMASK_ALL_PLAYABLE) == 0)
        {
            TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_area` have wrong race mask (%u) requirement", spell, spellArea.raceMask);
            continue;
        }

        if (spellArea.gender != GENDER_NONE && spellArea.gender != GENDER_FEMALE && spellArea.gender != GENDER_MALE)
        {
            TC_LOG_ERROR("sql.sql", "Spell %u listed in `spell_area` have wrong gender (%u) requirement", spell, spellArea.gender);
            continue;
        }

        SpellArea const* sa = &mSpellAreaMap.insert(SpellAreaMap::value_type(spell, spellArea))->second;

        // for search by current zone at zone/subzone change
        if (spellArea.zoneId)
            mSpellAreaForZoneMap.insert(SpellAreaForAreaMap::value_type(spellArea.zoneId, sa));

        // for search by current area at zone/subzone change
        if (spellArea.areaId)
            mSpellAreaForAreaMap.insert(SpellAreaForAreaMap::value_type(spellArea.areaId, sa));

        // for search at aura apply
        if (spellArea.auraSpell)
            mSpellAreaForAuraMap.insert(SpellAreaForAuraMap::value_type(abs(spellArea.auraSpell), sa));

        ++count;
    } while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded %u spell area requirements in %u ms", count, GetMSTimeDiffToNow(oldMSTime));
}

// Temporary structure to hold spell effect entries for faster loading
struct SpellEffectArray
{
    SpellEffectArray()
    {
        effects[EFFECT_0] = NULL;
        effects[EFFECT_1] = NULL;
        effects[EFFECT_2] = NULL;
    }

    SpellEffectEntry const* effects[MAX_SPELL_EFFECTS];
};

void SpellMgr::LoadSpellInfoStore()
{
    uint32 oldMSTime = getMSTime();

    UnloadSpellInfoStore();

    std::map<uint32, SpellEffectArray> effectsBySpell;

    for (uint32 i = 0; i < sSpellEffectStore.GetNumRows(); ++i)
    {
        SpellEffectEntry const* effect = sSpellEffectStore.LookupEntry(i);
        if (!effect)
            continue;

        effectsBySpell[effect->EffectSpellId].effects[effect->EffectIndex] = effect;
    }

    for (uint32 i = 0; i < sSpellStore.GetNumRows(); ++i)
    {
        SpellEntry const* spellEntry = sSpellStore.LookupEntry(i);
        if (spellEntry)
            mSpellInfoMap.insert(SpellInfoMap::value_type(i, new SpellInfo(spellEntry, effectsBySpell[i].effects)));
    }

    TC_LOG_INFO("server.loading", ">> Loaded spell info store in %u ms", GetMSTimeDiffToNow(oldMSTime));

    // Moving it to separate function will not benefit us at all
    mMountCapabilitySpells.clear();

    for (uint32 i = 0; i < sMountCapabilityStore.GetNumRows(); ++i)
    {
        MountCapabilityEntry const * const entry = sMountCapabilityStore.LookupEntry(i);
        if (entry)
            mMountCapabilitySpells.insert(entry->SpeedModSpell);
    }
}

void SpellMgr::UnloadSpellInfoStore()
{
    for (SpellInfoMap::iterator i = mSpellInfoMap.begin(); i != mSpellInfoMap.end(); ++i)
        delete i->second;
    mSpellInfoMap.clear();
}

void SpellMgr::UnloadSpellInfoImplicitTargetConditionLists()
{
    for (SpellInfoMap::iterator i = mSpellInfoMap.begin(); i != mSpellInfoMap.end(); ++i)
        i->second->_UnloadImplicitTargetConditionLists();
}

void SpellMgr::LoadSpellInfoCustomAttributes()
{
    uint32 oldMSTime = getMSTime();

    SpellInfo* spellInfo = NULL;
    for (SpellInfoMap::iterator i = mSpellInfoMap.begin(); i != mSpellInfoMap.end(); ++i)
    {
        spellInfo = i->second;

        if (!spellInfo)
            continue;

        for (uint8 j = 0; j < MAX_SPELL_EFFECTS; ++j)
        {
            switch (spellInfo->Effects[j].ApplyAuraName)
            {
                case SPELL_AURA_MOD_POSSESS:
                case SPELL_AURA_MOD_CONFUSE:
                case SPELL_AURA_MOD_CHARM:
                case SPELL_AURA_AOE_CHARM:
                case SPELL_AURA_MOD_FEAR:
                case SPELL_AURA_MOD_STUN:
                case SPELL_AURA_MOD_ROOT:
                    spellInfo->AttributesCu |= SPELL_ATTR0_CU_AURA_CC;
                    break;
                case SPELL_AURA_PERIODIC_HEAL:
                case SPELL_AURA_PERIODIC_DAMAGE:
                case SPELL_AURA_PERIODIC_DAMAGE_PERCENT:
                case SPELL_AURA_PERIODIC_LEECH:
                case SPELL_AURA_PERIODIC_MANA_LEECH:
                case SPELL_AURA_PERIODIC_HEALTH_FUNNEL:
                case SPELL_AURA_PERIODIC_ENERGIZE:
                case SPELL_AURA_OBS_MOD_HEALTH:
                case SPELL_AURA_OBS_MOD_POWER:
                case SPELL_AURA_POWER_BURN:
                    spellInfo->AttributesCu |= SPELL_ATTR0_CU_NO_INITIAL_THREAT;
                    break;
            }

            switch (spellInfo->Effects[j].Effect)
            {
                case SPELL_EFFECT_SCHOOL_DAMAGE:
                case SPELL_EFFECT_WEAPON_DAMAGE:
                case SPELL_EFFECT_WEAPON_DAMAGE_NOSCHOOL:
                case SPELL_EFFECT_NORMALIZED_WEAPON_DMG:
                case SPELL_EFFECT_WEAPON_PERCENT_DAMAGE:
                case SPELL_EFFECT_HEAL:
                    spellInfo->AttributesCu |= SPELL_ATTR0_CU_DIRECT_DAMAGE;
                    break;
                case SPELL_EFFECT_POWER_DRAIN:
                case SPELL_EFFECT_POWER_BURN:
                case SPELL_EFFECT_HEAL_MAX_HEALTH:
                case SPELL_EFFECT_HEALTH_LEECH:
                case SPELL_EFFECT_HEAL_PCT:
                case SPELL_EFFECT_ENERGIZE_PCT:
                case SPELL_EFFECT_ENERGIZE:
                case SPELL_EFFECT_HEAL_MECHANICAL:
                    spellInfo->AttributesCu |= SPELL_ATTR0_CU_NO_INITIAL_THREAT;
                    break;
                case SPELL_EFFECT_CHARGE:
                case SPELL_EFFECT_CHARGE_DEST:
                case SPELL_EFFECT_JUMP:
                case SPELL_EFFECT_JUMP_DEST:
                case SPELL_EFFECT_LEAP_BACK:
                    spellInfo->AttributesCu |= SPELL_ATTR0_CU_CHARGE;
                    break;
                case SPELL_EFFECT_PICKPOCKET:
                    spellInfo->AttributesCu |= SPELL_ATTR0_CU_PICKPOCKET;
                    break;
                case SPELL_EFFECT_ENCHANT_ITEM:
                case SPELL_EFFECT_ENCHANT_ITEM_TEMPORARY:
                case SPELL_EFFECT_ENCHANT_ITEM_PRISMATIC:
                case SPELL_EFFECT_ENCHANT_HELD_ITEM:
                {
                    // only enchanting profession enchantments procs can stack
                    if (IsPartOfSkillLine(SKILL_ENCHANTING, i->first))
                    {
                        uint32 enchantId = spellInfo->Effects[j].MiscValue;
                        SpellItemEnchantmentEntry const* enchant = sSpellItemEnchantmentStore.LookupEntry(enchantId);
                        if (!enchant)
                            break;

                        for (uint8 s = 0; s < MAX_ITEM_ENCHANTMENT_EFFECTS; ++s)
                        {
                            if (enchant->type[s] != ITEM_ENCHANTMENT_TYPE_COMBAT_SPELL)
                                continue;

                            SpellInfo* procInfo = GetMutableSpellInfo(enchant->spellid[s]);
                            if (!procInfo)
                                continue;

                            // if proced directly from enchantment, not via proc aura
                            // NOTE: Enchant Weapon - Blade Ward also has proc aura spell and is proced directly
                            // however its not expected to stack so this check is good
                            if (procInfo->HasAura(SPELL_AURA_PROC_TRIGGER_SPELL))
                                continue;

                            procInfo->AttributesCu |= SPELL_ATTR0_CU_ENCHANT_PROC;
                        }
                    }
                    break;
                }
            }
        }

        if (!spellInfo->_IsPositiveEffect(EFFECT_0, false))
            spellInfo->AttributesCu |= SPELL_ATTR0_CU_NEGATIVE_EFF0;

        if (!spellInfo->_IsPositiveEffect(EFFECT_1, false))
            spellInfo->AttributesCu |= SPELL_ATTR0_CU_NEGATIVE_EFF1;

        if (!spellInfo->_IsPositiveEffect(EFFECT_2, false))
            spellInfo->AttributesCu |= SPELL_ATTR0_CU_NEGATIVE_EFF2;

        if (spellInfo->SpellVisual[0] == 3879)
            spellInfo->AttributesCu |= SPELL_ATTR0_CU_CONE_BACK;

        if (spellInfo->AttributesEx8 & SPELL_ATTR8_RAID_MARKER)
            spellInfo->AttributesCu |= SPELL_ATTR0_CU_SKIP_SPELLBOOCK_CHECK;

        if (spellInfo->AttributesEx5 & SPELL_ATTR5_DONT_TURN_DURING_CAST)
            spellInfo->AttributesCu |= SPELL_ATTR0_CU_DISABLE_TURN;

        // Hunter traps
        switch (spellInfo->Id)
        {
            case 13797: // Immolation Trap
            case 3355:  // Freezing Trap
            case 45145: // Snake Trap
            case 63487: // Ice Trap
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_HUNTER_TRAP;
                break;
            default:
                break;
        }

        switch (spellInfo->Id)
        {
            case 12834:
            case 12849:
            case 12867: // Deep Wounds
                spellInfo->EquippedItemSubClassMask |= ((1 << ITEM_SUBCLASS_WEAPON_BOW) | (1 << ITEM_SUBCLASS_WEAPON_GUN) | (1 << ITEM_SUBCLASS_WEAPON_THROWN));
                break;
            case 3714: // Path of Frost
                spellInfo->AuraInterruptFlags &= ~AURA_INTERRUPT_FLAG_HITBYSPELL;
                break;
            case 4071: // Target Dummy
            case 19805: // Masterwork Target Dummy
            case 4072: // Advanced Target Dummy
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(8);
                break;
            case 58876: // Spirit Walk
                spellInfo->Effects[EFFECT_2].Effect = 0;
                break;
            case 55711: // Weakened Heart
                spellInfo->AttributesCu1 |= SPELL_ATTR1_CU_REMOVE_ON_ARENA_JOIN;
                break;
            case 94528: // Flare
                spellInfo->AttributesEx5 |= SPELL_ATTR5_HIDE_DURATION;
                break;
            case 2641: // Dismiss Pet
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_DEAD;
                break;
            case 38653: // Spore Cloud
            case 31689: // Spore Cloud
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = 0;
                break;
            case 65142: // Ebon Plague
            {
                // Blizzard uses nonexisting spell, fix here to avoid core hacks
                SpellEffectInfo &magicEffect = spellInfo->Effects[EFFECT_1];
                magicEffect.Effect = SPELL_EFFECT_APPLY_AURA;
                magicEffect.ApplyAuraName = SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN;
                magicEffect.MiscValue = SPELL_SCHOOL_MASK_MAGIC;
                magicEffect.TriggerSpell = 0;
                break;
            }
            case 75676: // Nether Beam - Corla
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_CONE_BACK;
                break;
            case 86211: // Soul Swap override
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 14179: // Relentless Strikes
            case 58422:
            case 58423:
                // Envenom can also proc it
                spellInfo->Effects[EFFECT_0].SpellClassMask[1] |= 0x8;
                break;
            case 1776: // Gouge
            case 1777:
            case 8629:
            case 11285:
            case 11286:
            case 12540:
            case 13579:
            case 24698:
            case 28456:
            case 29425:
            case 34940:
            case 36862:
            case 38764:
            case 38863:
            case 52743: // Head Smack
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_REQ_TARGET_FACING_CASTER;
                break;
            case 53: // Backstab
            case 2589:
            case 2590:
            case 2591:
            case 8721:
            case 11279:
            case 11280:
            case 11281:
            case 25300:
            case 26863:
            case 48656:
            case 48657:
            case 703: // Garrote
            case 8631:
            case 8632:
            case 8633:
            case 11289:
            case 11290:
            case 26839:
            case 26884:
            case 48675:
            case 48676:
            case 5221: // Shred
            case 6800:
            case 8992:
            case 9829:
            case 9830:
            case 27001:
            case 27002:
            case 48571:
            case 48572:
            case 8676: // Ambush
            case 8724:
            case 8725:
            case 11267:
            case 11268:
            case 11269:
            case 27441:
            case 48689:
            case 48690:
            case 48691:
            case 6785: // Ravage
            case 6787:
            case 9866:
            case 9867:
            case 27005:
            case 48578:
            case 48579:
            case 21987: // Lash of Pain
            case 23959: // Test Stab R50
            case 24825: // Test Backstab
            case 58563: // Assassinate Restless Lookout
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_REQ_CASTER_BEHIND_TARGET;
                break;
            case 26029: // Dark Glare
            case 37433: // Spout
            case 43140: // Flame Breath
            case 43215: // Flame Breath
            case 70461: // Coldflame Trap
            case 72133: // Pain and Suffering
            case 73788: // Pain and Suffering
            case 73789: // Pain and Suffering
            case 73790: // Pain and Suffering
            case 24340: // Meteor
            case 26558: // Meteor
            case 28884: // Meteor
            case 36837: // Meteor
            case 38903: // Meteor
            case 41276: // Meteor
            case 57467: // Meteor
            case 26789: // Shard of the Fallen Star
            case 31436: // Malevolent Cleave
            case 35181: // Dive Bomb
            case 40810: // Saber Lash
            case 43267: // Saber Lash
            case 43268: // Saber Lash
            case 42384: // Brutal Swipe
            case 45150: // Meteor Slash
            case 64688: // Sonic Screech
            case 72373: // Shared Suffering
            case 71904: // Chaos Bane
            case 70492: // Ooze Eruption
            case 72505: // Ooze Eruption
            case 72624: // Ooze Eruption
            case 72625: // Ooze Eruption
                // ONLY SPELLS WITH SPELLFAMILY_GENERIC and EFFECT_SCHOOL_DAMAGE
            case 77679: case 92968: case 92969: case 92970: // Scorching Blast
            case 105069: // Seething Hate - Alizabal
            case 108094:
            case 86367: // Sleet Storm - Conclave of Wind
            case 93135:
            case 93136:
            case 93137:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_SHARE_DAMAGE;
                break;
            case 1822: // Rake
            case 18500: // Wing Buffet
            case 33086: // Wild Bite
            case 49749: // Piercing Blow
            case 52890: // Penetrating Strike
            case 53454: // Impale
            case 59446: // Impale
            case 62383: // Shatter
            case 64777: // Machine Gun
            case 65239: // Machine Gun
            case 65919: // Impale
            case 67858: // Impale
            case 67859: // Impale
            case 67860: // Impale
            case 69293: // Wing Buffet
            case 74439: // Machine Gun
            case 63278: // Mark of the Faceless (General Vezax)
            case 62544: // Thrust (Argent Tournament)
            case 64588: // Thrust (Argent Tournament)
            case 66479: // Thrust (Argent Tournament)
            case 68505: // Thrust (Argent Tournament)
            case 62709: // Counterattack! (Argent Tournament)
            case 62626: // Break-Shield (Argent Tournament, Player)
            case 64590: // Break-Shield (Argent Tournament, Player)
            case 64342: // Break-Shield (Argent Tournament, NPC)
            case 64686: // Break-Shield (Argent Tournament, NPC)
            case 65147: // Break-Shield (Argent Tournament, NPC)
            case 68504: // Break-Shield (Argent Tournament, NPC)
            case 62874: // Charge (Argent Tournament, Player)
            case 68498: // Charge (Argent Tournament, Player)
            case 64591: // Charge (Argent Tournament, Player)
            case 63003: // Charge (Argent Tournament, NPC)
            case 63010: // Charge (Argent Tournament, NPC)
            case 68321: // Charge (Argent Tournament, NPC)
            case 72255: // Mark of the Fallen Champion (Deathbringer Saurfang)
            case 72444: // Mark of the Fallen Champion (Deathbringer Saurfang)
            case 72445: // Mark of the Fallen Champion (Deathbringer Saurfang)
            case 72446: // Mark of the Fallen Champion (Deathbringer Saurfang)
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_IGNORE_ARMOR;
                break;
            case 64422: // Sonic Screech (Auriaya)
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_SHARE_DAMAGE;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_IGNORE_ARMOR;
                break;
            case 72293: // Mark of the Fallen Champion (Deathbringer Saurfang)
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_NEGATIVE_EFF0;
                break;
            case 86825: // Blackout (Valiona)
            case 92879:
            case 92880:
            case 92881:
            case 86014: // Twilight Meteorite (Valiona)
            case 92863:
            case 92864:
            case 92865:
            case 82935: // Caustic Slime (Chimaeron)
            case 88915:
            case 88916:
            case 88917:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_SHARE_DAMAGE;
                break;
            case 105173: // Deep Corruption (Yor'sahj the Unsleeping)
            case 108347:
            case 108348:
            case 108349:
                spellInfo->AttributesCu &= ~SPELL_ATTR0_CU_NEGATIVE;
                break;
            case 109083: // Energize (Spine of Deathwing)
                spellInfo->AttributesCu &= ~SPELL_ATTR0_CU_NEGATIVE;
                break;
            default:
                break;
        }

        spellInfo->_InitializeExplicitTargetMask();
    }

    TC_LOG_INFO("server.loading", ">> Loaded SpellInfo custom attributes in %u ms", GetMSTimeDiffToNow(oldMSTime));
}

void SpellMgr::LoadSpellAmmo()
{
    mSpellAmmoMap.clear();

    uint32 oldMSTime = getMSTime();

    //                                               0       1            2
    QueryResult result = WorldDatabase.Query("SELECT spellEntry, ammoDisplayID, inventoryType FROM `spell_ammo`");

    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 spell ammo infos. DB table `spell_ammo` is empty.");
        return;
    }

    uint32 count = 0;

    do
    {
        Field* fields = result->Fetch();

        uint32 spellId = fields[0].GetUInt32();
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);

        if (!spellInfo)
        {
            TC_LOG_ERROR("sql.sql", "Spell %u defined in `spell_ammo` is not valid spell entry!", spellId);
            continue;
        }

        const_cast<SpellInfo*>(spellInfo)->AttributesCu |= SPELL_ATTR0_CU_USE_AMMO;

        SpellAmmoEntry &spellAmmo = mSpellAmmoMap[spellInfo->Id];
        spellAmmo.ammoDisplayID = fields[1].GetUInt32();
        spellAmmo.inventoryType = fields[2].GetUInt32();

        ++count;
    }
    while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded %u SpellAmmo in %u ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void SpellMgr::LoadSpellInfoCorrections()
{
    uint32 oldMSTime = getMSTime();

    for (SpellInfoMap::iterator i = mSpellInfoMap.begin(); i != mSpellInfoMap.end(); ++i)
    {
        SpellInfo* spellInfo = i->second;

        for (uint8 j = 0; j < MAX_SPELL_EFFECTS; ++j)
        {
            switch (spellInfo->Effects[j].Effect)
            {
                case SPELL_EFFECT_CHARGE:
                case SPELL_EFFECT_CHARGE_DEST:
                case SPELL_EFFECT_JUMP:
                case SPELL_EFFECT_JUMP_DEST:
                case SPELL_EFFECT_LEAP_BACK:
                    if (!spellInfo->Speed && !spellInfo->SpellFamilyName)
                        spellInfo->Speed = SPEED_CHARGE;
                    break;
            }
        }

        if (spellInfo->ActiveIconID == 2158)  // flight
            spellInfo->Attributes |= SPELL_ATTR0_PASSIVE;

        switch (spellInfo->Id)
        {
            /*case 53096: // Quetz'lun's Judgment
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 42730: // Woe Strike
                spellInfo->Effects[EFFECT_1].TriggerSpell = 42739;
                break;
            case 59735: // Woe Strike
                spellInfo->Effects[EFFECT_1].TriggerSpell = 59736;
                break;
            case 52611: // Summon Skeletons
            case 52612: // Summon Skeletons
                spellInfo->Effects[EFFECT_0].MiscValueB = 64;
                break;
            case 40244: // Simon Game Visual
            case 40245: // Simon Game Visual
            case 40246: // Simon Game Visual
            case 40247: // Simon Game Visual
            case 42835: // Spout, remove damage effect, only anim is needed
                spellInfo->Effects[EFFECT_0].Effect = 0;
                break;
            case 30657: // Quake
                spellInfo->Effects[EFFECT_0].TriggerSpell = 30571;
                break;
            case 30541: // Blaze (needs conditions entry)
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                break;
            case 63665: // Charge (Argent Tournament emote on riders)
            case 31298: // Sleep (needs target selection script)
            case 51904: // Summon Ghouls On Scarlet Crusade (this should use conditions table, script for this spell needs to be fixed)
            case 68933: // Wrath of Air Totem rank 2 (Aura)
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                break;
            case 31344: // Howl of Azgalor
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS); // 100yards instead of 50000?!
                break;
            case 42818: // Headless Horseman - Wisp Flight Port
            case 42821: // Headless Horseman - Wisp Flight Missile
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(6); // 100 yards
                break;
            case 36350: // They Must Burn Bomb Aura (self)
                spellInfo->Effects[EFFECT_0].TriggerSpell = 36325; // They Must Burn Bomb Drop (DND)
                break;
            case 49838: // Stop Time
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                break;
            case 61407: // Energize Cores
            case 62136: // Energize Cores
            case 54069: // Energize Cores
            case 56251: // Energize Cores
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                break;
            case 50785: // Energize Cores
            case 59372: // Energize Cores
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENEMY);
                break;
            case 8494: // Mana Shield (rank 2)
                // because of bug in dbc
                spellInfo->ProcChance = 0;
                break;
            case 20335: // Heart of the Crusader
            case 20336:
            case 20337:
                // Entries were not updated after spell effect change, we have to do that manually :/
                spellInfo->AttributesEx3 |= SPELL_ATTR3_CAN_PROC_WITH_TRIGGERED;
                break;
            case 5308: // Execute
                spellInfo->AttributesEx3 |= SPELL_ATTR3_CANT_TRIGGER_PROC;
                break;*/
        case 23218: // Shapeshift Movement Speed
                spellInfo->AttributesCu1 |= SPELL_ATTR1_CU_NEVER_REMOVE;
                break;
            case 59725: // Improved Spell Reflection - aoe aura
                // Target entry seems to be wrong for this spell :/
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER_AREA_PARTY);
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_10_YARDS_2);
                break;
            /*case 31347: // Doom
            case 39365: // Thundering Storm
            case 41071: // Raise Dead (HACK)
            case 42442: // Vengeance Landing Cannonfire
            case 42611: // Shoot
            case 44978: // Wild Magic
            case 45001: // Wild Magic
            case 45002: // Wild Magic
            case 45004: // Wild Magic
            case 45006: // Wild Magic
            case 45010: // Wild Magic
            case 45761: // Shoot Gun
            case 45863: // Cosmetic - Incinerate to Random Target
            case 48246: // Ball of Flame
            case 41635: // Prayer of Mending
            case 44869: // Spectral Blast
            case 45027: // Revitalize
            case 45976: // Muru Portal Channel
            case 52124: // Sky Darkener Assault
            case 53096: // Quetz'lun's Judgment
            case 52479: // Gift of the Harvester
            case 61588: // Blazing Harpoon
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 36384: // Skartax Purple Beam
                spellInfo->MaxAffectedTargets = 2;
                break;
            case 28542: // Life Drain - Sapphiron
            case 29213: // Curse of the Plaguebringer - Noth
            case 29576: // Multi-Shot
            case 37790: // Spread Shot
            case 39992: // Needle Spine
            case 40816: // Saber Lash
            case 41303: // Soul Drain
            case 41376: // Spite
            case 45248: // Shadow Blades
            case 46771: // Flame Sear
            case 54171: // Divine Storm
            case 54172: // Divine Storm (heal)
            case 66588: // Flaming Spear
                spellInfo->MaxAffectedTargets = 3;
                break;
            case 38310: // Multi-Shot
            case 53385: // Divine Storm (Damage)
                spellInfo->MaxAffectedTargets = 4;
                break;
            case 42005: // Bloodboil
            case 38296: // Spitfire Totem
            case 37676: // Insidious Whisper
            case 46008: // Negative Energy
            case 45641: // Fire Bloom
            case 55665: // Life Drain - Sapphiron (H)
            case 28796: // Poison Bolt Volly - Faerlina
                spellInfo->MaxAffectedTargets = 5;
                break;
            case 40827: // Sinful Beam
            case 40859: // Sinister Beam
            case 40860: // Vile Beam
            case 40861: // Wicked Beam
            case 54835: // Curse of the Plaguebringer - Noth (H)
            case 54098: // Poison Bolt Volly - Faerlina (H)
                spellInfo->MaxAffectedTargets = 10;
                break;
            case 50312: // Unholy Frenzy
                spellInfo->MaxAffectedTargets = 15;
                break;
            case 33711: // Murmur's Touch
            case 38794: // Murmur's Touch
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->Effects[EFFECT_0].TriggerSpell = 33760;
                break;*/
            case 17941: // Shadow Trance
            case 34936: // Backlash
            case 51124: // Killing Machine
            case 57761: // Brain Freeze
            case 88688: // Surge of Light
            case 93400: // Shooting Stars
            case 83359: // Sic 'Em!
            case 89388:
            case 34477: // Misdirection
            case 82946:
            /*case 64823: // Item - Druid T8 Balance 4P Bonus
            case 34477: // Misdirection*/
                spellInfo->ProcCharges = 1;
                break;
            /*
            case 28200: // Ascendance (Talisman of Ascendance trinket)
                spellInfo->ProcCharges = 6;
                break;
            case 47201: // Everlasting Affliction (1)
            case 47202: // Everlasting Affliction (2)
            case 47203: // Everlasting Affliction (3)
            case 47204: // Everlasting Affliction (4)
            case 47205: // Everlasting Affliction (5)
                // add corruption to affected spells
                spellInfo->Effects[EFFECT_1].SpellClassMask[0] |= 2;
                break;
            case 51852: // The Eye of Acherus (no spawn in phase 2 in db)
                spellInfo->Effects[EFFECT_0].MiscValue |= 1;
                break;
            // Master Shapeshifter: missing stance data for forms other than bear - bear version has correct data
            // To prevent aura staying on target after talent unlearned
            case 48420: // Master Shapeshifter
            case 24900: // Heart of the Wild - Cat Effect
                spellInfo->Stances = 1 << (FORM_CAT - 1);
                break;
            case 24899: // Heart of the Wild - Bear Effect
                spellInfo->Stances = 1 << (FORM_BEAR - 1);
                break;
            case 48421: // Master Shapeshifter
                spellInfo->Stances = 1 << (FORM_MOONKIN - 1);
                break;
            case 30421: // Nether Portal - Perseverence
                spellInfo->Effects[EFFECT_2].BasePoints += 30000;
                break;
            case 41913: // Parasitic Shadowfiend Passive
                spellInfo->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_DUMMY; // proc debuff, and summon infinite fiends
                break;
            case 27892: // To Anchor 1
            case 27928: // To Anchor 1
            case 27935: // To Anchor 1
            case 27915: // Anchor to Skulls
            case 27931: // Anchor to Skulls
            case 27937: // Anchor to Skulls
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(EFFECT_RADIUS_10_YARDS);
                break;
            // target allys instead of enemies, target A is src_caster, spells with effect like that have ally target
            // this is the only known exception, probably just wrong data
            case 29214: // Wrath of the Plaguebringer
            case 54836: // Wrath of the Plaguebringer
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ALLY);
                spellInfo->Effects[EFFECT_1].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ALLY);
                break;
            case 63675: // Improved Devouring Plague
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_DONE_BONUS;
                break;
            case 53241: // Marked for Death (Rank 1)
            case 53243: // Marked for Death (Rank 2)
                spellInfo->Effects[EFFECT_0].SpellClassMask = flag96(0x00067801, 0x10820001, 0x00000801);
                break;
            case 5176:  // Wrath
            case 2912:  // Starfire
            case 78674: // Starsurge
                spellInfo->Effects[EFFECT_1].Effect = SPELL_EFFECT_DUMMY;
                spellInfo->Effects[EFFECT_1].TargetA = TARGET_UNIT_CASTER;
                break;
            case 70728: // Exploit Weakness (needs target selection script)
            case 70840: // Devious Minds (needs target selection script)
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_PET);
                break;
            case 54800: // Sigil of the Frozen Conscience - change class mask to custom extended flags of Icy Touch
                        // this is done because another spell also uses the same SpellFamilyFlags as Icy Touch
                        // SpellFamilyFlags[0] & 0x00000040 in SPELLFAMILY_DEATHKNIGHT is currently unused (3.3.5a)
                        // this needs research on modifier applying rules, does not seem to be in Attributes fields
                spellInfo->Effects[EFFECT_0].SpellClassMask = flag96(0x00000040, 0x00000000, 0x00000000);
                break;
            case 64949: // Idol of the Flourishing Life
                spellInfo->Effects[EFFECT_0].SpellClassMask = flag96(0x00000000, 0x02000000, 0x00000000);
                spellInfo->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_ADD_FLAT_MODIFIER;
                break;
            case 34231: // Libram of the Lightbringer
            case 60792: // Libram of Tolerance
            case 64956: // Libram of the Resolute
                spellInfo->Effects[EFFECT_0].SpellClassMask = flag96(0x80000000, 0x00000000, 0x00000000);
                spellInfo->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_ADD_FLAT_MODIFIER;
                break;
            case 28851: // Libram of Light
            case 28853: // Libram of Divinity
            case 32403: // Blessed Book of Nagrand
                spellInfo->Effects[EFFECT_0].SpellClassMask = flag96(0x40000000, 0x00000000, 0x00000000);
                spellInfo->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_ADD_FLAT_MODIFIER;
                break;
            case 45602: // Ride Carpet
                spellInfo->Effects[EFFECT_0].BasePoints = 0; // force seat 0, vehicle doesn't have the required seat flags for "no seat specified (-1)"
                break;
            case 61719: // Easter Lay Noblegarden Egg Aura - Interrupt flags copied from aura which this aura is linked with
                spellInfo->AuraInterruptFlags = AURA_INTERRUPT_FLAG_HITBYSPELL | AURA_INTERRUPT_FLAG_TAKE_DAMAGE;
                break;
            case 71838: // Drain Life - Bryntroll Normal
            case 71839: // Drain Life - Bryntroll Heroic
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
                break;
            case 34471: // The Beast Within
                spellInfo->AttributesEx5 |= SPELL_ATTR5_USABLE_WHILE_CONFUSED | SPELL_ATTR5_USABLE_WHILE_FEARED | SPELL_ATTR5_USABLE_WHILE_STUNNED;
                break;
            // ULDUAR SPELLS
            //
            case 62374: // Pursued (Flame Leviathan)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS);   // 50000yd
                break;
            case 63342: // Focused Eyebeam Summon Trigger (Kologarn)
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 62716: // Growth of Nature (Freya)
            case 65584: // Growth of Nature (Freya)
            case 64381: // Strength of the Pack (Auriaya)
                spellInfo->AttributesEx3 |= SPELL_ATTR3_STACK_FOR_DIFF_CASTERS;
                break;
            case 63018: // Searing Light (XT-002)
            case 65121: // Searing Light (25m) (XT-002)
            case 63024: // Gravity Bomb (XT-002)
            case 64234: // Gravity Bomb (25m) (XT-002)
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 62834: // Boom (XT-002)
            // This hack is here because we suspect our implementation of spell effect execution on targets
            // is done in the wrong order. We suspect that EFFECT_0 needs to be applied on all targets,
            // then EFFECT_1, etc - instead of applying each effect on target1, then target2, etc.
            // The above situation causes the visual for this spell to be bugged, so we remove the instakill
            // effect and implement a script hack for that.
                spellInfo->Effects[EFFECT_1].Effect = 0;
                break;
            case 64386: // Terrifying Screech (Auriaya)
            case 64389: // Sentinel Blast (Auriaya)
            case 64678: // Sentinel Blast (Auriaya)
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(28); // 5 seconds, wrong DBC data?
                break;
            case 64321: // Potent Pheromones (Freya)
                // spell should dispel area aura, but doesn't have the attribute
                // may be db data bug, or blizz may keep reapplying area auras every update with checking immunity
                // that will be clear if we get more spells with problem like this
                spellInfo->AttributesEx |= SPELL_ATTR1_DISPEL_AURAS_ON_IMMUNITY;
                break;
            case 61791: // Ride Vehicle (Yogg-Saron)
                // TODO: remove this when basepoints of all Ride Vehicle auras are calculated correctly
                spellInfo->Effects[EFFECT_0].BasePoints = 1;
                break;
            case 64468: // Empowering Shadows (Yogg-Saron)
            case 64486: // Empowering Shadows (Yogg-Saron)
                spellInfo->MaxAffectedTargets = 3;  // same for both modes?
                break;
            case 62301: // Cosmic Smash (Algalon the Observer)
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 64598: // Cosmic Smash (Algalon the Observer)
                spellInfo->MaxAffectedTargets = 3;
                break;
            case 62293: // Cosmic Smash (Algalon the Observer)
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_DEST_CASTER);
                break;
            case 62311: // Cosmic Smash (Algalon the Observer)
            case 64596: // Cosmic Smash (Algalon the Observer)
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(6);  // 100yd
                break;
            case 64014: // Expedition Base Camp Teleport
            case 64024: // Conservatory Teleport
            case 64025: // Halls of Invention Teleport
            case 64028: // Colossal Forge Teleport
            case 64029: // Shattered Walkway Teleport
            case 64030: // Antechamber Teleport
            case 64031: // Scrapyard Teleport
            case 64032: // Formation Grounds Teleport
            case 65042: // Prison of Yogg-Saron Teleport
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            // ENDOF ULDUAR SPELLS
            //
            // TRIAL OF THE CRUSADER SPELLS
            //
            case 66258: // Infernal Eruption (10N)
            case 67901: // Infernal Eruption (25N)
                // increase duration from 15 to 18 seconds because caster is already
                // unsummoned when spell missile hits the ground so nothing happen in result
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(85);
                break;
            // ENDOF TRIAL OF THE CRUSADER SPELLS
            //
            // ICECROWN CITADEL SPELLS
            //
            // THESE SPELLS ARE WORKING CORRECTLY EVEN WITHOUT THIS HACK
            // THE ONLY REASON ITS HERE IS THAT CURRENT GRID SYSTEM
            // DOES NOT ALLOW FAR OBJECT SELECTION (dist > 333)
            case 70781: // Light's Hammer Teleport
            case 70856: // Oratory of the Damned Teleport
            case 70857: // Rampart of Skulls Teleport
            case 70858: // Deathbringer's Rise Teleport
            case 70859: // Upper Spire Teleport
            case 70860: // Frozen Throne Teleport
            case 70861: // Sindragosa's Lair Teleport
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 69075: // Bone Storm (Lord Marrowgar)
            case 70834: // Bone Storm (Lord Marrowgar)
            case 70835: // Bone Storm (Lord Marrowgar)
            case 70836: // Bone Storm (Lord Marrowgar)
            case 72864: // Death Plague (Rotting Frost Giant)
            case 71160: // Plague Stench (Stinky)
            case 71161: // Plague Stench (Stinky)
            case 71123: // Decimate (Stinky & Precious)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS); // 100yd
                break;
            case 71169: // Shadow's Fate
                spellInfo->AttributesEx3 |= SPELL_ATTR3_STACK_FOR_DIFF_CASTERS;
                break;
            case 72378: // Blood Nova (Deathbringer Saurfang)
            case 73058: // Blood Nova (Deathbringer Saurfang)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS);
                break;
            case 72769: // Scent of Blood (Deathbringer Saurfang)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS);
                // no break
            case 72771: // Scent of Blood (Deathbringer Saurfang)
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS);
                break;
            case 72723: // Resistant Skin (Deathbringer Saurfang adds)
                // this spell initially granted Shadow damage immunity, however it was removed but the data was left in client
                spellInfo->Effects[EFFECT_2].Effect = 0;
                break;
            case 70460: // Coldflame Jets (Traps after Saurfang)
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(1); // 10 seconds
                break;
            case 71412: // Green Ooze Summon (Professor Putricide)
            case 71415: // Orange Ooze Summon (Professor Putricide)
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
            case 71159: // Awaken Plagued Zombies
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(21);
                break;
            case 70530: // Volatile Ooze Beam Protection (Professor Putricide)
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_APPLY_AURA; // for an unknown reason this was SPELL_EFFECT_APPLY_AREA_AURA_RAID
                break;
            // THIS IS HERE BECAUSE COOLDOWN ON CREATURE PROCS IS NOT IMPLEMENTED
            case 71604: // Mutated Strength (Professor Putricide)
            case 72673: // Mutated Strength (Professor Putricide)
            case 72674: // Mutated Strength (Professor Putricide)
            case 72675: // Mutated Strength (Professor Putricide)
                spellInfo->Effects[EFFECT_1].Effect = 0;
                break;
            case 72454: // Mutated Plague (Professor Putricide)
            case 72464: // Mutated Plague (Professor Putricide)
            case 72506: // Mutated Plague (Professor Putricide)
            case 72507: // Mutated Plague (Professor Putricide)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd
                break;
            case 70911: // Unbound Plague (Professor Putricide) (needs target selection script)
            case 72854: // Unbound Plague (Professor Putricide) (needs target selection script)
            case 72855: // Unbound Plague (Professor Putricide) (needs target selection script)
            case 72856: // Unbound Plague (Professor Putricide) (needs target selection script)
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
                break;
            case 71518: // Unholy Infusion Quest Credit (Professor Putricide)
            case 72934: // Blood Infusion Quest Credit (Blood-Queen Lana'thel)
            case 72289: // Frost Infusion Quest Credit (Sindragosa)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // another missing radius
                break;
            case 71708: // Empowered Flare (Blood Prince Council)
            case 72785: // Empowered Flare (Blood Prince Council)
            case 72786: // Empowered Flare (Blood Prince Council)
            case 72787: // Empowered Flare (Blood Prince Council)
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_DONE_BONUS;
                break;
            case 71266: // Swarming Shadows
            case 72890: // Swarming Shadows
                spellInfo->AreaGroupId = 0; // originally, these require area 4522, which is... outside of Icecrown Citadel
                break;
            case 70602: // Corruption
            case 48278: // Paralyze
                spellInfo->AttributesEx3 |= SPELL_ATTR3_STACK_FOR_DIFF_CASTERS;
                break;
            case 70715: // Column of Frost (visual marker)
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(32); // 6 seconds (missing)
                break;
            case 71085: // Mana Void (periodic aura)
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(9); // 30 seconds (missing)
                break;
            case 72015: // Frostbolt Volley (only heroic)
            case 72016: // Frostbolt Volley (only heroic)
                spellInfo->Effects[EFFECT_2].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_40_YARDS);
                break;
            case 70936: // Summon Suppressor (needs target selection script)
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                break;
            case 72706: // Achievement Check (Valithria Dreamwalker)
            case 71357: // Order Whelp
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS);   // 200yd
                break;
            case 70598: // Sindragosa's Fury
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                break;
            case 69846: // Frost Bomb
                spellInfo->Speed = 0.0f;    // This spell's summon happens instantly
                break;
            case 71614: // Ice Lock
                spellInfo->Mechanic = MECHANIC_STUN;
                break;
            case 72762: // Defile
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(559); // 53 seconds
                break;
            case 72743: // Defile
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(22); // 45 seconds
                break;
            case 72754: // Defile
            case 73708: // Defile
            case 73709: // Defile
            case 73710: // Defile
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd
                break;
            case 69030: // Val'kyr Target Search
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd
                break;
            case 69198: // Raging Spirit Visual
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(13); // 50000yd
                break;
            case 73654: // Harvest Souls
            case 74295: // Harvest Souls
            case 74296: // Harvest Souls
            case 74297: // Harvest Souls
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd
                spellInfo->Effects[EFFECT_2].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd
                break;
            case 73655: // Harvest Soul
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_DONE_BONUS;
                break;
            case 73540: // Summon Shadow Trap
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(23); // 90 seconds
                break;
            case 73530: // Shadow Trap (visual)
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(28); // 5 seconds
                break;
            case 73529: // Shadow Trap
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_10_YARDS); // 10yd
                break;
            case 74282: // Shadow Trap (searcher)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_3_YARDS); // 3yd
                break;
            case 72595: // Restore Soul
            case 73650: // Restore Soul
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd
                break;
            case 74086: // Destroy Soul
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd
                break;
            case 74302: // Summon Spirit Bomb
            case 74342: // Summon Spirit Bomb
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 74341: // Summon Spirit Bomb
            case 74343: // Summon Spirit Bomb
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd
                spellInfo->MaxAffectedTargets = 3;
                break;
            case 73579: // Summon Spirit Bomb
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_25_YARDS); // 25yd
                break;
            case 72350: // Fury of Frostmourne
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd
                break;
            case 75127: // Kill Frostmourne Players
            case 72351: // Fury of Frostmourne
            case 72431: // Jump (removes Fury of Frostmourne debuff)
            case 72429: // Mass Resurrection
            case 73159: // Play Movie
            case 73582: // Trigger Vile Spirit (Inside, Heroic)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd
                break;
            case 72376: // Raise Dead
                spellInfo->MaxAffectedTargets = 3;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd
                break;
            case 71809: // Jump
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(3); // 20yd
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_25_YARDS); // 25yd
                break;
            case 72405: // Broken Frostmourne
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd
                break;
            // ENDOF ICECROWN CITADEL SPELLS
            //
            // RUBY SANCTUM SPELLS
            //
            case 74769: // Twilight Cutter
            case 77844: // Twilight Cutter
            case 77845: // Twilight Cutter
            case 77846: // Twilight Cutter
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS); // 100yd
                break;
            case 75509: // Twilight Mending
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_INVISIBLE;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 75888: // Awaken Flames
            case 75889: // Awaken Flames
                spellInfo->AttributesEx |= SPELL_ATTR1_CANT_TARGET_SELF;
                break;
            // ENDOF RUBY SANCTUM SPELLS
            //
            // EYE OF ETERNITY SPELLS
            // All spells below work even without these changes. The LOS attribute is due to problem
            // from collision between maps & gos with active destroyed state.
            case 57473: // Arcane Storm bonus explicit visual spell
            case 57431: // Summon Static Field
            case 56091: // Flame Spike (Wyrmrest Skytalon)
            case 56092: // Engulf in Flames (Wyrmrest Skytalon)
            case 57090: // Revivify (Wyrmrest Skytalon)
            case 57143: // Life Burst (Wyrmrest Skytalon)
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            // This would never crit on retail and it has attribute for SPELL_ATTR3_NO_DONE_BONUS because is handled from player,
            // until someone figures how to make scions not critting without hack and without making them main casters this should stay here.
            case 63934: // Arcane Barrage (casted by players and NONMELEEDAMAGELOG with caster Scion of Eternity (original caster)).
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
                break;
            // ENDOF EYE OF ETERNITY SPELLS
            //
            case 40055: // Introspection
            case 40165: // Introspection
            case 40166: // Introspection
            case 40167: // Introspection
                spellInfo->Attributes |= SPELL_ATTR0_NEGATIVE_1;
                break;
            case 2378: // Minor Fortitude
                spellInfo->ManaCost = 0;
                spellInfo->ManaPerSecond = 0;
                break;*/
            case 35542: // Combat Potency 1-3
            case 35545:
            case 35546:
                spellInfo->Mechanic = MECHANIC_NONE;
                break;
            case 35101: // Concussive Barrage
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 26157: // PX-238 Winter Wondervolt
            case 26272:
            case 26273:
            case 26274:
                spellInfo->Mechanic = MECHANIC_NONE;
                break;
            case 11175: // Permafrost
            case 12569:
            case 12571:
                spellInfo->Effects[EFFECT_1].SpellClassMask[2] |= 0x10;
                break;
            case 59367: // Mind Flay
                spellInfo->ManaCost = 0;
                break;
            case 2479: // Honorless Target
                spellInfo->Attributes |= SPELL_ATTR0_CANT_CANCEL;
                break;
            case 81281: // Fungal Growth
            case 81288: // Fungal Growth
                // Radius should be 8 yards, not 10
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_8_YARDS);
                break;
            case 34428: // Victory Rush
                // Should not be considered self-heal by Field Dressing
                spellInfo->SpellFamilyFlags[1] &= ~0x8000000;
                break;
            case 30867: // Nature's Blessing
            case 30868:
            case 30869:
                // add Greater Healing Wave and Riptide to affected spells
                spellInfo->Effects[EFFECT_0].SpellClassMask[2] |= 0x10010;
                break;
            case 90174: // Divine Purpose
                // Should not affect Divine Storm
                spellInfo->Effects[EFFECT_0].SpellClassMask[1] &= ~0x20000;
                break;
            case 633: // Lay on Hands
            case 1022: // Hand of Protection
                spellInfo->ExcludeCasterAuraSpell = 0;
                spellInfo->ExcludeTargetAuraSpell = 25771; // Cast Forbearance
                break;
            case 642: // Divine Shield
                spellInfo->ExcludeCasterAuraSpell = 25771;
                break;
            case 51723: // Fan of Knives and Deadly Throw - remove pre-cast trigger
                spellInfo->Speed = 0;
                spellInfo->ExcludeCasterAuraSpell = 0;
                break;
            case 26679:
                spellInfo->ExcludeCasterAuraSpell = 0;
                break;
            // Vortex Pinnacle
            case 88314:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_1_YARD);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_1_YARD);
                spellInfo->Effects[EFFECT_2].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_1_YARD);
                break;
            case 85281: // Lurk Resurrect
            case 85467: // Lurk
                spellInfo->AttributesEx5 |= SPELL_ATTR5_USABLE_WHILE_STUNNED;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 86284:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS);
                break;
            case 85159:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_15_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_18_YARDS);
                break;
            case 86329: // Storm's Edge
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(31);
                break;
            case 87328: // Supremacy of the Storm
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 86911: // Unstable Grounding Field
            case 86925:
            case 86921:
            case 86923:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                break;
            case 85592:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                break;
            case 88772:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
            case 87721:
            case 87722:
            case 87723:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
            case 86981:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
            case 87726: // Grounding Field
                spellInfo->AttributesEx = 0;
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                break;
            case 88074: // Typhoon
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_DEST_TRAJ);
                break;
            case 88073: // Starfall N
            case 92783: // Starfall H
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_8_YARDS);
                break;
            case 88201: // Healing Wave
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_DEST_AREA_ALLY);
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_8_YARDS);
                spellInfo->AttributesEx = 0;
                break;
            // tol'vir
            case 83644: // Mystic Trap N
                spellInfo->MaxAffectedTargets = 3;
                break;
            case 91252: // Mystic Trap H
                spellInfo->MaxAffectedTargets = 5;
                break;
            case 83112: // Land Mine Player Search Effect
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_2_YARDS);
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE;
                spellInfo->AttributesEx3 = SPELL_ATTR3_ONLY_TARGET_PLAYERS;
                spellInfo->AttributesEx = SPELL_ATTR1_CANT_BE_REDIRECTED | SPELL_ATTR1_CANT_BE_REFLECTED;
                break;
            case 91263: // Detonate Traps
                spellInfo->Attributes |= SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                spellInfo->AttributesEx |= SPELL_ATTR1_CANT_BE_REDIRECTED | SPELL_ATTR1_CANT_BE_REFLECTED;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_DEAD | SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 81961:
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 83131: // Summon Shockwave Target N
            case 83132: // Summon Shockwave Target S
            case 83133: // Summon Shockwave Target W
            case 83134: // Summon Shockwave Target E
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_3_YARDS);
                break;
            case 83454: // Shockwave N
            case 90029: // Shockwave H
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_3_YARDS);
                break;
            case 84799: // Paralytic Blow Dart N
            case 89989: // Paralytic Blow Dart H
            case 81690: // Scent of Blood N
            case 89998: // Scent of Blood H
            case 42442: // Vengeance Landing Cannonfire
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 82430: // Repentance
                spellInfo->Effects[EFFECT_0].MiscValue = 250;
                break;
            case 91196: // Blaze of the Heavens
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_2_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_2_YARDS);
                break;
            case 88814: // Hallowed Ground N
            case 90010: // Hallowed Ground H
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_12_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_12_YARDS);
                break;
            case 81942: // Heaven's Fury N
            case 90040: // Heaven's Fury H
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_3_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_3_YARDS);
                break;
            case 82622: // Plague of Ages N
            case 89997: // Plague of Ages H
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->AttributesEx = SPELL_ATTR1_CANT_TARGET_SELF;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_ONLY_TARGET_PLAYERS | SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 82637: // Plague of Ages N
                spellInfo->ExcludeTargetAuraSpell = 82622;
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->Attributes &= ~SPELL_ATTR0_NEGATIVE_1;
                spellInfo->AttributesEx = SPELL_ATTR1_CANT_TARGET_SELF;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_ONLY_TARGET_PLAYERS | SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 89996: // Plague of Ages H
                spellInfo->ExcludeTargetAuraSpell = 89997;
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->Attributes &= ~SPELL_ATTR0_NEGATIVE_1;
                spellInfo->AttributesEx = SPELL_ATTR1_CANT_TARGET_SELF;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_ONLY_TARGET_PLAYERS | SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 82640: // Plague of Ages N
                spellInfo->ExcludeTargetAuraSpell = 82622;
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->Attributes &= ~SPELL_ATTR0_NEGATIVE_1;
                spellInfo->AttributesEx = SPELL_ATTR1_CANT_TARGET_SELF;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_ONLY_TARGET_PLAYERS | SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 89995: // Plague of Ages H
                spellInfo->ExcludeTargetAuraSpell = 89997;
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->Attributes &= ~SPELL_ATTR0_NEGATIVE_1;
                spellInfo->AttributesEx = SPELL_ATTR1_CANT_TARGET_SELF;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_ONLY_TARGET_PLAYERS | SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 82139: // Repentance
                spellInfo->AttributesEx3 &= ~SPELL_ATTR3_DEATH_PERSISTENT;
                break;
            case 82425: // Wail of Darkness N
            case 90039: // Wail of Darkness H
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_12_YARDS);
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_1].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENEMY);
                break;
            case 84546: // Static Shock
            case 84555: // Static Shock
            case 84556: // Static Shock
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 84956: // Call of Sky
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->Effects[EFFECT_1].TargetB = SpellImplicitTargetInfo();
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 83455: // Chain Lightning N
            case 90027: // Chain Lightning H
                spellInfo->InterruptFlags |= SPELL_INTERRUPT_FLAG_INTERRUPT;
                break;
            case 83790: // Cloud Burst
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_DEST_DEST_RANDOM);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 83051: // Cloud Burst
            case 90032: // Cloud Burst
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_2_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_2_YARDS);
                break;
            case 83566: // Wailing Winds
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                spellInfo->Effects[EFFECT_1].TargetB = SpellImplicitTargetInfo();
                spellInfo->Effects[EFFECT_2].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                spellInfo->Effects[EFFECT_2].TargetB = SpellImplicitTargetInfo();
                break;
            case 83094: // Wailing Winds N
            case 90031: // Wailing Winds H
                spellInfo->AttributesEx4 |= SPELL_ATTR4_CAN_CAST_WHILE_CASTING;
                break;
            case 83151: // Absorb Storms
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_NEARBY_ENTRY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                break;
            case 84126: // Call Scorpid
            case 82791: // Call Crocolisk
                spellInfo->Attributes = 0;
                break;
            // Dead Mines
            case 95495: // Cannonball N
            case 95496: // Cannonball H
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry (13);
                break;
            case 87925:
                //spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_TARGET_RADIUS);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_DEST_TARGET_RADIUS);
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_3_YARDS);
                break;
            case 91398: // Fire Wall
                spellInfo->Effects[EFFECT_0].Amplitude = 250;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE;
                break;
            case 91397: // Fire Wall
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_1_YARD);
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 88140: // Blossom Targetting
                spellInfo->AttributesEx5 |= SPELL_ATTR5_USABLE_WHILE_STUNNED;
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 88177: // Frost Blossom N
            case 91274: // Frost Blossom H
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->Effects[EFFECT_2].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 88173: // Fire Blossom N
            case 91275: // Fire Blossom H
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 91301: // Summon Fire Blossom
            case 91302: // Summon Frost Blossom
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 88349: // Ride Face Targetting
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 88337: // Helix Ride
            case 88351: // Helix Ride Face Timer Aura
            case 88353: // Force Cast Eject Passenger 1
            case 88264: // Throw Bomb
            case 88265: // Summon Bomb
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE;
                break;
            case 88268: // Throw Bomb Targetting
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE;
                break;
            case 88295: // Charge
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 62539: // Eject Passenger 2
                spellInfo->Effects[EFFECT_0].BasePoints = 1;
                break;
            case 88289: // Oaf Grab Targetting
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->ExcludeTargetAuraSpell = 88352;
                break;
            case 90100: // Watch Targeting
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 91830: // Fixate
                spellInfo->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_FIXATE_TARGET;
                break;
            case 87239:
                spellInfo->Effects[EFFECT_1].MiscValue = 3;
                break;
            case 89198: // On-line
                spellInfo->AttributesEx6 |= SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 88481: // Overdrive
                spellInfo->InterruptFlags = 0;
                break;
            case 91841: // Summon Molten Slag
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 88833: // Summon Vapor Targeting
            case 88838: // Go For the Throat Targeting
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->AttributesEx5 |= SPELL_ATTR5_USABLE_WHILE_STUNNED;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 88831: // Summon Vapor
            case 88836: // Go For the Throat N
            case 91863: // Go For the Throat H
                spellInfo->AttributesEx5 |= SPELL_ATTR5_USABLE_WHILE_STUNNED;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 89247: // Fog
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(63);
                break;
            case 95647: // Ripsnarl Achievement Aura
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(21);
                spellInfo->AttributesEx3 |= SPELL_ATTR3_ONLY_TARGET_PLAYERS;
                break;
            case 89250: // Cookie's Cauldron
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 89268: // Throw Food Targeting - Corn
            case 89740: // Throw Food Targeting - Rotten Corn
            case 90562: // Throw Food Targeting
            case 90583: // Throw Food Targeting
            case 90564: // Throw Food Targeting
            case 90585: // Throw Food Targeting
            case 90561: // Throw Food Targeting
            case 90582: // Throw Food Targeting
            case 90563: // Throw Food Targeting
            case 90584: // Throw Food Targeting
            case 90565: // Throw Food Targeting
            case 90586: // Throw Food Targeting
            case 90681: // Throw Food Targeting
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE;
                spellInfo->AttributesEx2 = 0;
                break;
            // Throw Food
            case 92057: case 92058: case 92059: case 92060:
            case 92062: case 92063: case 92838: case 92839:
            case 92840: case 92841: case 92842: case 92843:
            case 92844: case 90682: case 90587: case 90588:
            case 90589: case 90590: case 90591: case 90566:
            case 90567: case 90568: case 90569: case 90570:
            case 89269: case 89738: case 89263: case 90556:
            case 90557: case 90560: case 90559: case 90555:
            case 89739: case 90604: case 90603: case 90602:
            case 90680: case 90606: case 90605: case 89252:
            case 89262: case 92752:
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE;
                break;
            case 92379: // Ride Magma Vehicle
                spellInfo->AttributesEx6 |= SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 92171:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 92438: // Magma Trap Throw To Location
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 92210: // Icicle Targeting
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 92202: // Icicle
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE;
                break;
            case 59304: // Spirit Strike
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE;
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                break;
            case 92278: // Spark
            case 95520:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_1_YARD);
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                break;
            case 93485:
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                break;
            case 92620: // Backslash Targeting
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 90951: // Sinister Strike N
            case 90952: // Sinister Strike H
                spellInfo->PreventionType = SPELL_PREVENTION_TYPE_NONE;
                break;
            case 92616: // Summon Enforcer
            case 92617: // Summon Blood Wizard
            case 92618: // Summon Shadowguard
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 90096: // Explode N
            case 91062: // Explode H
            case 89769: // Explode N
            case 91063: // Explode H
                spellInfo->AttributesEx6 |= SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 90962: // Whirling Blades N
            case 90963: // Whirling Blades H
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                break;
            case 90047: // Renegade Strength N
            case 91006: // Renegade Strength H
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(9);
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_NEARBY_ENTRY);
                spellInfo->AttributesEx |= SPELL_ATTR1_CANT_TARGET_SELF;
                break;
            // shadowfang keep
            case 93766: // Dark Archangel Form
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                spellInfo->Effects[EFFECT_0].BasePoints = 50;
                break;
            case 93424: // Asphyxiate
                spellInfo->SchoolMask = SPELL_SCHOOL_MASK_ARCANE;
                break;
            case 93859: // Summon Spirit of Odo the Blindwatcher
            case 93896: // Summon Spirit of Wolf Master Nandos
            case 93921: // Summon Spirit of Razorclaw the Butcher
            case 93925: // Summon Spirit of Rethilgore
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_TARGET_ANY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                break;
            case 94199: // Summon Lupine Spirit
                spellInfo->Effects[EFFECT_0].BasePoints = 3;
                break;
            case 67802: // Desecration Arm
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(4);
                break;
            case 93617: // Toxic Coagulant
                spellInfo->AttributesEx5 |= SPELL_ATTR5_START_PERIODIC_AT_APPLY;
                break;
            case 7054: // Forsaken Ability
                spellInfo->AttributesEx5 |= SPELL_ATTR5_START_PERIODIC_AT_APPLY;
                break;
            case 93520:
                spellInfo->Effects[EFFECT_0].Amplitude = 250;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_DISABLE_TURN;
                spellInfo->ChannelInterruptFlags = 0;
                spellInfo->InterruptFlags = 0;
                break;
            case 93562:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_DISABLE_TURN;
                spellInfo->ChannelInterruptFlags = 0;
                spellInfo->InterruptFlags = 0;
                break;
            case 93527: // Ice Shards
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_DISABLE_TURN;
                spellInfo->AttributesEx |= SPELL_ATTR1_CHANNELED_1;
                break;
            case 93695: // Conjure Mystery Toxin
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(1);
                break;
            case 96344: // Pistol Barrage
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 93566: // Pistol Barrage
                spellInfo->AttributesEx5 |= SPELL_ATTR5_START_PERIODIC_AT_APPLY;
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(32);
                break;
            case 93564: // Pistol Barrage N
            case 93784: // Pistol Barrage H
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_CONE_60;
                break;
            // Grim Batol
            case 74040:
            case 74039:
            case 90904:
                spellInfo->StartRecoveryCategory = 133;
                spellInfo->StartRecoveryTime = 1500;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                break;
            case 74668: // Blitz Summon Trigger
            case 74640: // Ground Siege Summon Trigger
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 74669: // Blitz Summon
            case 74639: // Ground Siege Summon
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = 0;
                break;
            case 74914: // Personal Phalanx
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 90830: // Flaming Shield
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_CONE_60;
                break;
            case 74945: // Flame Arrow Barrage
                spellInfo->MaxAffectedTargets = 5;
                break;
            case 74944: // Flaming Arrow
            case 90810:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 90737: // Disorienting Roar
                spellInfo->StackAmount = 0;
                spellInfo->ProcCharges = 3;
                break;
            case 75245: // Burning Shadowbolt
            case 90915:
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE;
                break;
            case 75218: // Invocation of Flame
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE;
                break;
            case 75246: // Burning Shadowbolt
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE;
                break;
            case 90945: // Devouring Flames
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 90950: // Devouring Flames
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                break;
            case 75520: // Twilight Corruption
            case 91049:
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_30_YARDS);
                break;
            case 75569: // Twilight Corruption
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_30_YARDS);
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry (4);
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                break;
            case 76029: // Absorb Water
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                break;
            case 76411: // Meat Grinder
            case 90665:
                spellInfo->ChannelInterruptFlags = 0;
                break;
            case 76797: // Focused Geyser
            case 90870:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_CONE_LINE;
                break;
            case 90878: // Hooked Net
                spellInfo->ExcludeTargetAuraSpell = 90880;
                break;
            case 76579: // Overcharge
            case 90858:
            case 49224: // Magic Suppression r1
            case 49610: // Magic Suppression r2
            case 49611: // Magic Suppression r3
                spellInfo->ProcCharges = 0;
                break;
            case 74984: // Mighty Stomp
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 75071: // Fixate Effect
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                spellInfo->ChannelInterruptFlags = 0;
                break;
            // halls of origination
            case 80352:
                spellInfo->ManaCost = 20;
                break;
            case 73847:
            case 73848:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(3);
                break;
            case 89549:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_CASTER);
                break;
            case 75864:
                spellInfo->AttributesEx3 &= ~SPELL_ATTR3_DEATH_PERSISTENT;
                break;
            case 77466:
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(629);
                break;
            case 74632:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 74930: // Shield of Light
            case 76573: // Shield of Light
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_35_YARDS);
                break;
            // Halls Of Origination spells
            // Temple Guardian Anhuur
            case 76606: // Disable Beacon Beams L
            case 76608: // Disable Beacon Beams R
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_5_YARDS);
                break;
            case 75323: // Reverberating Hymn N
            case 90008: // Reverberating Hymn H
                spellInfo->AttributesEx8 |= SPELL_ATTR8_DONT_RESET_PERIODIC_TIMER;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_DONT_RESET_PERIODIC;
                break;
            case 75115: // Burning Light
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 75491: // Sandstorm
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                break;
            case 76195: // Blazing Inferno N
            case 89877: // Blazing Inferno H
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry (152);
                break;
            case 74108: // Solar Winds N
            case 89130: // Solar Winds H
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_5_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_5_YARDS);
                break;
            case 89133: // Solar Fire
            case 89878:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_2_YARDS);
                break;
            case 73874: // Sun Strike
            case 90009:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS);
                break;
            case 77607: // Chaos Portal
            case 76784: // Channel Chaos Portal
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                spellInfo->AttributesEx6 = SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
            case 77030: // Reign of Chaos N
            case 89872: // Reign of Chaos H
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_2_YARDS);
                break;
            case 77061: // Reign of Chaos
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_15_YARDS);
                break;
            case 77060: // Reign of Chaos
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                break;
            case 76874: // Seed of Chaos N
            case 89866: // Seed of Chaos H
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                break;
            case 77128: // Chaos Burn
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_8_YARDS);
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(27);
                break;
            case 76684: // Chaos Burn N
            case 89874: // Chaos Burn H
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_8_YARDS);
                break;
            case 76485: // Emerge
                spellInfo->AttributesEx5 |= SPELL_ATTR5_USABLE_WHILE_STUNNED;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 75774: // Summon Bloodpetal Blossom
            case 75790: // Rampant Growth N
            case 89888: // Rampant Growth H
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                break;
            case 75702: // Noxious Spores
            case 89889:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_7_YARDS);
                break;
            case 75701: // Spore Cloud
                spellInfo->ChannelInterruptFlags = 0;
                spellInfo->InterruptFlags = 0;
                spellInfo->PreventionType = SPELL_PREVENTION_TYPE_NONE;
                spellInfo->AuraInterruptFlags = 0;
                spellInfo->Attributes |= SPELL_ATTR0_CASTABLE_WHILE_DEAD;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_DEAD;
                spellInfo->AttributesEx |= SPELL_ATTR1_CHANNELED_1;
                break;
            case 75657: // Energize N
            case 94970: // Energize H
                spellInfo->StackAmount = 99;
                break;
            case 75725: // Consume Life Energy
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                break;
            case 77350: // Aqua Bomb
            case 77354: // Auto Grow
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(1);
                break;
            case 77347: // Aqua Bomb
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(29);
                break;
            case 77335: // Bubble Bound
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                break;
            case 77127: // Omega Stance Spider Effect
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_30_YARDS);
                break;
            case 76904: // Alpha Beams
                spellInfo->AttributesEx5 = SPELL_ATTR5_SINGLE_TARGET_SPELL;
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 75609: // Crumbling Ruin N
            case 91206: // Crumbling Ruin H
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry (13);
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_500_YARDS);
                break;
            case 77437: // Destruction Protocol
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_500_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_500_YARDS);
                spellInfo->Effects[EFFECT_2].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_500_YARDS);
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                break;
            case 74041:
                spellInfo->MaxAffectedTargets = 1;
                break;
            // Zul'Gurub
            case 96916:
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_1_YARD);
                break;
            case 96859:
            case 96860:
            case 96761:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 96434:
                spellInfo->AttributesEx3 &= ~SPELL_ATTR3_DEATH_PERSISTENT;
                break;
            case 96536:
            case 96537:
            case 96534:
                spellInfo->AttributesEx5 |= SPELL_ATTR5_USABLE_WHILE_STUNNED;
                break;
            case 97338:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_1_YARD);
                break;
            case 96466:
                spellInfo->ChannelInterruptFlags = CHANNEL_INTERRUPT_FLAG_INTERRUPT;
                spellInfo->AuraInterruptFlags = 0;
                spellInfo->InterruptFlags = 0;
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT_MASK;
                break;
            case 96475:
                spellInfo->MaxAffectedTargets = 2;
                break;
            case 96476:
                spellInfo->TargetAuraSpell = 96477;
                break;
            case 97089:
            case 97085:
            case 96755:
            case 96521:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_2_YARDS);
                break;
            case 96653:
                spellInfo->Speed = 0;
                spellInfo->InterruptFlags = 0;
                break;
            case 96957:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_11_YARDS);
                break;
            case 98270:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 96319:
            case 96316:
                spellInfo->AttributesEx5 |= SPELL_ATTR5_START_PERIODIC_AT_APPLY;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 96317:
                spellInfo->MaxAffectedTargets = 5;
                break;
            case 97321:
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
            case 96689:
                spellInfo->Effects[EFFECT_1].MiscValue = 2;
                break;
            case 97158:
            case 97152:
            case 97597:
            case 96682:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 96721:
                spellInfo->ExcludeTargetAuraSpell = 96722;
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 96484:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 96740:
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->Effects[EFFECT_0].MiscValue = 25;
                break;
            case 96724:
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
            case 96639:
                spellInfo->AuraInterruptFlags = 0;
                break;
            case 97001:
            case 97352:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_CONE_30;
                break;
            case 96833:
            case 96834:
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE;
                break;
            case 97339:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 96822:
                spellInfo->InterruptFlags = 0;
                spellInfo->ChannelInterruptFlags = 0;
                break;
            case 96488:
                spellInfo->AttributesEx4 &= ~SPELL_ATTR4_CAN_CAST_WHILE_CASTING;
                break;
            case 97398:
                spellInfo->Effects[EFFECT_1].TriggerSpell = 24065;
                break;
            case 97974:
                spellInfo->Effects[EFFECT_0].TargetB = TARGET_UNIT_DEST_AREA_ALLY;
                break;
            case 96725:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_JUMP | AURA_INTERRUPT_FLAG_MOVE | AURA_INTERRUPT_FLAG_TURNING;
                break;
            // End Time
            case 101625:
            case 101613:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_ONLY_TARGET_PLAYERS;
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 109278:
            case 109284:
            case 109288:
            case 109292:
                spellInfo->AttributesEx9 |= SPELL_ATTR9_SPECIAL_DELAY_CALCULATION;
                break;
            case 109279:
            case 109285:
            case 109289:
            case 109293:
                spellInfo->AuraInterruptFlags = 0;
                break;
            case 102534:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_POSSESSED_FRIENDS | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
            case 102414:
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_DEST_AREA_ALLY);
                break;
            case 101517:
                spellInfo->Effects[EFFECT_0].MiscValueB = 64;
                break;
            case 101547:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                break;
            case 101567:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 101200:
                spellInfo->Effects[EFFECT_0].MiscValueB = 64;
                break;
            case 100865:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_30_YARDS);
                spellInfo->AttributesEx3 |= SPELL_ATTR3_STACK_FOR_DIFF_CASTERS;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
            case 101815:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_20_YARDS);
                break;
            case 101944:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 109952:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 101614:
                spellInfo->Speed = 0;
                break;
            case 101615:
                spellInfo->InterruptFlags = 0;
                break;
            case 101812:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_70_YARDS);
                break;
            case 104761:
            case 102126:
            case 102579:
            case 103868:
            case 104764:
                spellInfo->Effects[EFFECT_2].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                break;
            case 104876:
                spellInfo->Effects[EFFECT_0].MiscValue = 7065;
                break;
            case 101602:
                spellInfo->AttributesEx4 |= SPELL_ATTR4_FIXED_DAMAGE;
                break;
            case 101840:
                spellInfo->Attributes |= SPELL_ATTR0_NEGATIVE_1;
                break;
            case 102149:
                spellInfo->ExcludeTargetAuraSpell = 102149;
                spellInfo->Attributes |= SPELL_ATTR0_NEGATIVE_1;
                break;

                // Well of Eternity
            case 102920:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_DISABLE_TURN;
                break;
            case 108474:
                spellInfo->Effects[EFFECT_1].Effect = 0;
                break;
            case 105523:
                spellInfo->AttributesEx4 |= SPELL_ATTR4_FIXED_DAMAGE;
                break;
            case 104214:
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                break;
            case 105544:
                spellInfo->Attributes |= SPELL_ATTR0_NEGATIVE_1;
                break;
            case 102345:
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_POSSESSED_FRIENDS | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 103241:
                spellInfo->InterruptFlags = SPELL_INTERRUPT_FLAG_INTERRUPT;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_POSSESSED_FRIENDS | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 105341:
                spellInfo->InterruptFlags = 0;
                spellInfo->AttributesEx5 |= SPELL_ATTR5_USABLE_WHILE_CONFUSED | SPELL_ATTR5_USABLE_WHILE_FEARED | SPELL_ATTR5_USABLE_WHILE_STUNNED;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 105073:
            case 105075:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_25_YARDS);
                break;
            case 105054:
            case 105058:
            case 105059:
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(21);
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_NEARBY_ENTRY);
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_5_YARDS);
                break;
            case 105334:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_NEARBY_ENTRY);
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_5_YARDS);
                break;
            case 103895:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 105720:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(0);
                spellInfo->AttributesEx3 &= ~SPELL_ATTR3_ONLY_TARGET_PLAYERS;
                break;
            case 108610:
                spellInfo->AttributesEx |= SPELL_ATTR1_UNAFFECTED_BY_SCHOOL_IMMUNE;
                break;
            case 105496:
                spellInfo->Speed = SPEED_CHARGE;
                break;
            case 107536:
            case 105463:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_8_YARDS);
                break;
            case 105375:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS);
                break;
            case 102561:
                spellInfo->ChannelInterruptFlags = 0;
                spellInfo->AttributesEx3 &= ~SPELL_ATTR3_ONLY_TARGET_PLAYERS;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(0);
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
                spellInfo->Effects[EFFECT_1].TargetB = SpellImplicitTargetInfo(0);
                spellInfo->Effects[EFFECT_2].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
                spellInfo->Effects[EFFECT_2].TargetB = SpellImplicitTargetInfo(0);
                break;
            case 108464:
            case 108465:
            case 108466:
            case 108424:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 102994:
            case 105915:
            case 103004:
            case 108463:
            case 103420:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT | AURA_INTERRUPT_FLAG_ENTER_COMBAT | AURA_INTERRUPT_FLAG_MELEE_ATTACK;
                break;
            case 103020:
                spellInfo->AuraInterruptFlags = AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT | AURA_INTERRUPT_FLAG_TAKE_DAMAGE | AURA_INTERRUPT_FLAG_MELEE_ATTACK;
                break;
            case 104400:
                spellInfo->ChannelInterruptFlags = 0;
                break;
            case 102476:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 102463:
                spellInfo->AuraInterruptFlags = 0;
                spellInfo->ChannelInterruptFlags = 0;
                break;
            case 103018:
                spellInfo->AuraInterruptFlags = AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;

                // Hour of Twilight
            case 103754:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_DISABLE_TURN;
                break;
            case 102978:
                spellInfo->EquippedItemClass = 0;
                spellInfo->EquippedItemSubClassMask = 0;
                spellInfo->InterruptFlags = 0;
                break;
            case 103252:
            case 103251:
            case 103250:
            case 103249:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 103553:
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->TargetAuraSpell = 103151;
                break;
            case 103565:
            case 103767:
            case 103688:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_DISABLE_TURN;
                spellInfo->AuraInterruptFlags = 0;
                spellInfo->ChannelInterruptFlags = 0;
                break;
            case 103579:
            case 103773:
                spellInfo->Effects[EFFECT_0].BasePoints = -90;
                break;
            case 102997:
            case 103149:
            case 103362:
            case 103638:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 102337:
                spellInfo->Effects[EFFECT_0].MiscValue = 200.f;
                spellInfo->Effects[EFFECT_0].MiscValueB = 50.f;
                break;
            case 102360:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_NONE);
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_FORCECAST_TARGET_AS_ORIGINAL_CASTER;
                break;
            case 102230:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_20_YARDS);
                spellInfo->AttributesEx2 &= ~SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 102235:
                spellInfo->AttributesEx2 &= ~SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 104375:
            case 104230:
            case 104374:
            case 104373:
            case 104376:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
            case 104325:
            case 104327:
            case 104328:
            case 104329:
            case 104331:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_SUMMONER);
                break;
            case 103597:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_CONE_LINE;
                break;
            case 103720:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 103646:
            case 103989:
                spellInfo->Effects[EFFECT_0].BasePoints = 1;
                break;
            case 108374:
                spellInfo->Effects[EFFECT_0].MiscValueB = 81;
                break;
            case 103819:
                spellInfo->AttributesEx &= ~SPELL_ATTR1_CANT_TARGET_SELF;
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT_MASK;
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
            case 104540:
                spellInfo->AttributesEx &= ~(SPELL_ATTR1_CHANNELED_1 | SPELL_ATTR1_CHANNELED_2);
                break;
            case 103905:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                break;
            case 102722:
                spellInfo->Effects[EFFECT_2].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_NEARBY_ENTRY);
                break;
            case 103921:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(EFFECT_RADIUS_10_YARDS);
                break;
            case 107980:
            case 102475:
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT | SPELL_ATTR3_NO_INITIAL_AGGRO;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
            case 102187:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_DEST_TARGET_ANY);
                break;
            case 102059:
            case 103589:
            case 103590:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(0);
                break;
            case 105432:
                spellInfo->MaxAffectedTargets = 1;
                break;

                // Firelands
            case 97118: // Egg Satchel (Beth'tilac)
            case 98738: // Summon Rise Locale (Beth'tilac)
                spellInfo->Effects[EFFECT_0].MiscValueB = 64;
                break;
            case 97182: // Spiderweb Filament (Beth'tilac)
            case 98997: // Clear Spiderweb Filament (Beth'tilac)
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
            case 98618: // Web Fling (Beth'tilac)
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
            case 98691: // Ride Vehicle (Beth'tilac)
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
            case 100048:// Fiery Web Silk (Beth'tilac)
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                break;
            case 99039: // Flame (Beth'tilac)
            case 99042: // Flame (Beth'tilac)
            case 99043: // Flame (Beth'tilac)
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                break;
            case 100535: //  (Beth'tilac)
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
            case 99095: // Spiderweb Filament (Beth'tilac)
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                break;
            case 99411: // Leech Venom (Beth'tilac)
                spellInfo->ChannelInterruptFlags = 0;
                spellInfo->InterruptFlags = 0;
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
            case 99476: // The Widow's Kiss (Beth'tilac)
                spellInfo->Effects[EFFECT_0].TriggerSpell = 99506;
                break;
            case 99304: // Consume (Beth'tilac)
                spellInfo->InterruptFlags = 0;
                spellInfo->AttributesEx4 &= ~SPELL_ATTR4_CAN_CAST_WHILE_CASTING;
                break;
            case 98471: // Burning Acid (Beth'tilac)
            case 100826: // Burning Acid (Beth'tilac)
            case 100827: // Burning Acid (Beth'tilac)
            case 100828: // Burning Acid (Beth'tilac)
            case 99934: // Burning Acid (Beth'tilac)
            case 100829: // Burning Acid (Beth'tilac)
            case 100830: // Burning Acid (Beth'tilac)
            case 100831: // Burning Acid (Beth'tilac)
                spellInfo->AttributesEx |= SPELL_ATTR1_CANT_BE_REFLECTED | SPELL_ATTR1_CANT_BE_REDIRECTED;
                spellInfo->AttributesEx2 &= ~SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 97202: // Fiery Web Spin (Beth'tilac)
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 99219:
                spellInfo->Effects[EFFECT_0].Amplitude = 700;
                break;
            case 99230:
                spellInfo->Effects[EFFECT_0].Amplitude = 500;
                break;
            case 99223:
            case 99231:
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_LANDING;
                break;
            case 98255: // Molten Armor (Lord Rhyolith)
            case 101157: // Molten Armor (Lord Rhyolith)
            case 101158: // Molten Armor (Lord Rhyolith)
            case 101159: // Molten Armor (Lord Rhyolith)
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_1].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                spellInfo->Effects[EFFECT_2].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_2].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS);
                spellInfo->Effects[EFFECT_2].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS);
                spellInfo->Attributes &= ~SPELL_ATTR0_CANT_CANCEL;
                break;
            case 98493: // Heated Volcano (Lord Rhyolith)
                spellInfo->ExcludeTargetAuraSpell = 98264;
                break;
            case 98146: // Summon Rock Elementals (Lord Rhyolith)
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 98045: // Flame of Life (Lord Rhyolith)
            case 98136: // Summon Fragment of Rhyolith (Lord Rhyolith)
            case 100392: // Summon Fragment of Rhyolith (Lord Rhyolith)
            case 98552: // Summon Spark of Rhyolith (Lord Rhyolith)
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(21);
                break;
            case 97234: // Magma Flow (Lord Rhyolith)
            case 99631: // Magma Flow (Lord Rhyolith)
            case 101017: // Magma Flow (Lord Rhyolith)
            case 101018: // Magma Flow (Lord Rhyolith)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_0_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_0_YARDS);
                break;
            case 98226: // Balance Bar (Lord Rhyolith)
                spellInfo->AttributesEx3 |= SPELL_ATTR3_ONLY_TARGET_PLAYERS;
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 99875: // Fuse (Lord Rhyolith)
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_10_YARDS);
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 98557: // Summon Armor Fragment (Lord Rhyolith)
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(21);
                break;
            case 100031: // Hurl Spear (Shannox)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS);
                break;
            case 99947: // Face Rage (Shannox)
                spellInfo->InterruptFlags = 0;
                spellInfo->ChannelInterruptFlags = 0;
                break;
            case 99945: // Face Rage (Shannox)
                spellInfo->Speed = 0;
                break;
            case 100415: // Rage (Shannox)
                spellInfo->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_DUMMY;
                break;
            case 99838: // Immolation Trap (Shannox)
            case 101208: // Immolation Trap (Shannox)
            case 101209: // Immolation Trap (Shannox)
            case 101210: // Immolation Trap (Shannox)
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 99837: // Crystal Prison Trap Effect (Shannox)
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 99461:
            case 97128:
            case 98761:
            case 98762:
            case 98764:
            case 98765:
            case 98766:
            case 98767:
            case 98768:
            case 98769:
            case 98770:
            case 98771:
            case 98619:
            case 98624:
            case 100029:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 99905: // Zero Power + Zero Regen (Alysrazor)
                spellInfo->InterruptFlags = 0;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 100358: // Imprinted Targeting (Alysrazor)
            case 100359: // Imprinted (Alysrazor)
            case 99388: // Imprinted Targeting (Alysrazor)
            case 99389: // Imprinted (Alysrazor)
            case 101223: // Fieroblast (Alysrazor)
            case 101294: // Fieroblast (Alysrazor)
            case 101295: // Fieroblast (Alysrazor)
            case 101296: // Fieroblast (Alysrazor)
                spellInfo->ExcludeTargetAuraSpell = 98619;
                break;
            case 99335: // Lava Spew (Alysrazor)
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(0);
                break;
            case 99462: // Blazing Power (Alysrazor)
                spellInfo->Effects[EFFECT_0].Amplitude = 100;
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 99816: // Fiery Tornado (Alysrazor)
            case 100733: // Fiery Tornado (Alysrazor)
            case 100734: // Fiery Tornado (Alysrazor)
            case 100735: // Fiery Tornado (Alysrazor)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_6_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_6_YARDS);
                break;
            case 99565: // Blazing Power Prevention Aura (Alysrazor)
                spellInfo->ExcludeTargetAuraSpell = 0;
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 101410: // Molten Feather Bar (Alysrazor)
                spellInfo->AttributesEx3 |= SPELL_ATTR3_DEATH_PERSISTENT;
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 99554: // Molten Meteor (Alysrazor)
            case 102110: // Molten Meteor (Alysrazor)
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 99252: // Blaze of Glory (Baleroc)
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT | SPELL_ATTR3_ONLY_TARGET_PLAYERS;
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 99256: // Torment (Baleroc)
            case 100230: // Torment (Baleroc)
            case 100231: // Torment (Baleroc)
            case 100232: // Torment (Baleroc)
                spellInfo->Attributes |= SPELL_ATTR0_NEGATIVE_1;
                break;
            case 99352: // Decimation Blade (Baleroc)
                spellInfo->Effects[EFFECT_0].BasePoints = -50;
                break;
            case 99353: // Decimation Blade (Baleroc)
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 99517: // Countdown (Baleroc)
                spellInfo->TargetAuraSpell = 99516;
                break;
            case 98229: // Concentration (Baleroc)
                spellInfo->ExcludeTargetAuraSpell = 98229;
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 101165: // Leaping Flames (Majordomo Staghelm)
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 98535: // Leaping Flames (Majordomo Staghelm)
            case 100206: // Leaping Flames (Majordomo Staghelm)
            case 100207: // Leaping Flames (Majordomo Staghelm)
            case 100208: // Leaping Flames (Majordomo Staghelm)
                spellInfo->Attributes |= SPELL_ATTR0_NEGATIVE_1;
                break;
            case 99849:
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(21);
                break;
            case 98703: // Sulfuras Smash (Ragnaros)
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 98708: // Sulfuras Smash (Ragnaros)
            case 100256: // Sulfuras Smash (Ragnaros)
            case 100257: // Sulfuras Smash (Ragnaros)
            case 100258: // Sulfuras Smash (Ragnaros)
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_20_YARDS);
                spellInfo->Effects[EFFECT_2].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_20_YARDS);
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_POSSESSED_FRIENDS | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 98159: // Magma Trap (Ragnaros)
            case 98171: // Magma Trap (Ragnaros)
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT | SPELL_ATTR3_ONLY_TARGET_PLAYERS;
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 98237: // Hand of Ragnaros (Ragnaros)
            case 100383: // Hand of Ragnaros (Ragnaros)
            case 100384: // Hand of Ragnaros (Ragnaros)
            case 100387: // Hand of Ragnaros (Ragnaros)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_55_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_55_YARDS);
                spellInfo->Effects[EFFECT_2].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_55_YARDS);
                break;
            case 98982: // Submerge (Ragnaros)
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(225);
                break;
            case 98951: // Splitting Blow (Ragnaros)
            case 98952: // Splitting Blow (Ragnaros)
            case 98953: // Splitting Blow (Ragnaros)
            case 100877: // Splitting Blow (Ragnaros)
            case 100878: // Splitting Blow (Ragnaros)
            case 100879: // Splitting Blow (Ragnaros)
            case 100880: // Splitting Blow (Ragnaros)
            case 100881: // Splitting Blow (Ragnaros)
            case 100882: // Splitting Blow (Ragnaros)
            case 100883: // Splitting Blow (Ragnaros)
            case 100884: // Splitting Blow (Ragnaros)
            case 100885: // Splitting Blow (Ragnaros)
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 98981: // Lava Bolt (Ragnaros)
            case 100290: // Lava Bolt (Ragnaros)
                spellInfo->AttributesEx3 |= SPELL_ATTR3_ONLY_TARGET_PLAYERS;
                spellInfo->MaxAffectedTargets = 4;
                break;
            case 100289: // Lava Bolt (Ragnaros)
            case 100291: // Lava Bolt (Ragnaros)
                spellInfo->AttributesEx3 |= SPELL_ATTR3_ONLY_TARGET_PLAYERS;
                spellInfo->MaxAffectedTargets = 10;
                break;
            case 98497: // Molten Seed (Ragnaros)
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 99218: // Engulfing Flames Far Visual (Ragnaros)
            case 99236: // Engulfing Flames (Ragnaros)
            case 100181: // Engulfing Flames (Ragnaros)
            case 100182: // Engulfing Flames (Ragnaros)
            case 100183: // Engulfing Flames (Ragnaros)
                spellInfo->Effects[EFFECT_0].BasePoints = 1;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 99217: // Engulfing Flames Middle Visual (Ragnaros)
            case 99235: // Engulfing Flames (Ragnaros)
            case 100178: // Engulfing Flames (Ragnaros)
            case 100179: // Engulfing Flames (Ragnaros)
            case 100180: // Engulfing Flames (Ragnaros)
                spellInfo->Effects[EFFECT_0].BasePoints = 2;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 99216: // Engulfing Flames Near Visual (Ragnaros)
            case 99172: // Engulfing Flames (Ragnaros)
            case 100175: // Engulfing Flames (Ragnaros)
            case 100176: // Engulfing Flames (Ragnaros)
            case 100177: // Engulfing Flames (Ragnaros)
                spellInfo->Effects[EFFECT_0].BasePoints = 3;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 100459: // Blazing Heat (Ragnaros)
            case 101249: // Blazing Heat (Ragnaros)
            case 101250: // Blazing Heat (Ragnaros)
            case 101251: // Blazing Heat (Ragnaros)
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 99125: // Blazing Heat (Ragnaros)
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                break;
            case 99267: // Living Meteor (Ragnaros)
            case 101387: // Living Meteor (Ragnaros)
            case 101388: // Living Meteor (Ragnaros)
            case 101389: // Living Meteor (Ragnaros)
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 100751: // Cloudburst (Ragnaros)
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 100653: // Entrapping Roots (Ragnaros)
            case 101237: // Entrapping Roots (Ragnaros)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_15_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_15_YARDS);
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 100966: // Dreadflame Control Aura (Ragnaros)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_500_YARDS);
                break;
            case 98263: // Wrath of Ragnaros (Ragnaros)
            case 100113: // Wrath of Ragnaros (Ragnaros)
            case 100114: // Wrath of Ragnaros (Ragnaros)
            case 100115: // Wrath of Ragnaros (Ragnaros)
                spellInfo->Effects[EFFECT_1].MiscValue = 150;
                break;
            case 100646: // Entrapping Roots (Ragnaros)
            case 100479: // Breadth of Frost (Ragnaros)
            case 98710: // Sulfuras Smash (Ragnaros)
            case 100890: // Sulfuras Smash (Ragnaros)
            case 100891: // Sulfuras Smash (Ragnaros)
            case 100892: // Sulfuras Smash (Ragnaros)
            case 99012: // Splitting Blow (Ragnaros)
            case 99054: // Invoke Sons (Ragnaros)
            case 99051: // Invoke Sons (Ragnaros)
            case 98498: // Molten Seed (Ragnaros)
            case 100579: // Molten Seed (Ragnaros)
            case 100580: // Molten Seed (Ragnaros)
            case 100581: // Molten Seed (Ragnaros)
            case 100342: // Draw Out Firelord (Ragnaros)
            case 100344: // Draw Out Firelord (Ragnaros)
            case 100345: // Draw Out Firelord (Ragnaros)
            case 100907: // Freeze (Ragnaros)
            case 100604: // Empower Sulfuras (Ragnaros)
            case 100997: // Empower Sulfuras (Ragnaros)
            case 100605: // Empower Sulfuras (Ragnaros)
            case 100606: // Empower Sulfuras Visual Missile (Ragnaros)
            case 100472: // Breadth of Frost Trigger (Ragnaros)
            case 100645: // Enrapping Roots (Ragnaros)
            case 100906: // Dreadflame Control Aura (Ragnaros)
            case 98333: // Molten Seed (Ragnaros)
            case 100385: // Molten Seed (Ragnaros)
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 98950: // Burning (Ragnaros)
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 99907: // Magma (Ragnaros)
            case 100388: // Magma (Ragnaros)
            case 100389: // Magma (Ragnaros)
            case 100390: // Magma (Ragnaros)
                spellInfo->AttributesEx3 |= SPELL_ATTR3_ONLY_TARGET_PLAYERS;
                break;
            case 99050: // Invoke Sons (Ragnaros)
            case 99056:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 100158: // Molten Power (Ragnaros)
            case 100302: // Molten Power (Ragnaros)
                spellInfo->AttributesEx3 |= SPELL_ATTR3_STACK_FOR_DIFF_CASTERS;
                break;
            case 100941: // Dreadflame (Ragnaros)
            case 100998: // Dreadflame (Ragnaros)
                spellInfo->Attributes |= SPELL_ATTR0_NEGATIVE_1;
                break;
            case 98496: // Molten Seed (Ragnaros)
            case 100386: // Molten Seed (Ragnaros)
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->MaxAffectedTargets = 20;
                break;
            case 100594: // Superheated (Ragnaros)
                spellInfo->ExcludeTargetAuraSpell = 100713;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 99224:
            case 100187:
            case 100188:
            case 100189:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_8_YARDS);
                break;
            case 98928:
            case 100292:
            case 100293:
            case 100294:
            case 98175:
            case 100106:
            case 100107:
            case 100108:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT | SPELL_ATTR3_ONLY_TARGET_PLAYERS;
                break;
            case 100476:
            case 100644:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_8_YARDS);
                break;
            case 100567: // Breadth of Frost (Ragnaros)
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->Effects[EFFECT_1].BasePoints = 5000;
                break;
            case 100915: // Superheated (Ragnaros)
                spellInfo->ExcludeTargetAuraSpell = 101015;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 100870: // Cosmetic Strike (Trash)
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE;
                break;
            case 99974: // Burning Acid (Trash)
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 99530: // Flame Stomp (Trash)
                spellInfo->InterruptFlags = SPELL_INTERRUPT_FLAG_INTERRUPT;
                break;
            case 99555: // Summon Lava Jets (Trash)
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 99617: // Fiery Web Spin (Trash)
            case 99616: // Fiery Web Spin (Trash)
            case 99615: // Fiery Web Spin (Trash)
                spellInfo->ChannelInterruptFlags = 0;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 99984: // Slightly Warm Pincers (Trash)
                spellInfo->Effects[EFFECT_0].TriggerSpell = 99987;
                break;
            case 99045: // Animate Magma (Trash)
            case 100406: // Animate Magma (Trash)
            case 100407: // Animate Magma (Trash)
            case 100505: // Consuming Flames (Trash)
                spellInfo->AttributesEx |= SPELL_ATTR1_UNAFFECTED_BY_SCHOOL_IMMUNE;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 100445: // Superheated (Trash)
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(225);
                spellInfo->AuraInterruptFlags = 0;
                spellInfo->AttributesEx |= SPELL_ATTR1_UNAFFECTED_BY_SCHOOL_IMMUNE;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 100799: // Fiery Torment (Trash)
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 101618: // Launch Quest (Trash)
                spellInfo->ExplicitTargetMask = TARGET_FLAG_NONE;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENEMY);
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_1].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENEMY);
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS);
                break;
            case 99503: // Raise Lava (Trash)
                spellInfo->MaxAffectedTargets = 4;
                break;
            case 99510: // Lava (Trash)
                spellInfo->ExplicitTargetMask = TARGET_FLAG_NONE;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENEMY);
                break;
            // Dragon Soul
            case 109445:
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(21);
                break;
            case 103821:
            case 110047:
            case 110046:
            case 110045:
                spellInfo->Effects[EFFECT_1].Effect = 0;
                break;
            case 103785:
            case 108570:
            case 110288:
            case 110287:
                spellInfo->DmgClass = SPELL_DAMAGE_CLASS_MAGIC;
                spellInfo->ExplicitTargetMask = TARGET_FLAG_NONE;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENEMY);
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_1].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENEMY);
                break;
            case 103534:
            case 103536:
            case 103541:
                spellInfo->Attributes |= SPELL_ATTR0_CANT_CANCEL;
                break;
            case 103673:
                spellInfo->Effects[EFFECT_0].BasePoints = 100;
                spellInfo->Effects[EFFECT_0].MiscValue = 10;
                break;
            case 107541:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                break;
            case 105420:
            case 105435:
            case 105436:
            case 105437:
            case 105439:
            case 105440:
                spellInfo->Speed = 7.f;
                spellInfo->AttributesEx9 |= SPELL_ATTR9_SPECIAL_DELAY_CALCULATION;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 105830:
                spellInfo->Attributes |= SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                spellInfo->AttributesEx |= SPELL_ATTR1_CANT_BE_REDIRECTED | SPELL_ATTR1_CANT_BE_REFLECTED | SPELL_ATTR1_NO_THREAT | SPELL_ATTR1_UNAFFECTED_BY_SCHOOL_IMMUNE;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_DEAD | SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT | SPELL_ATTR3_NO_INITIAL_AGGRO;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 103628:
                spellInfo->AttributesEx8 |= SPELL_ATTR8_DONT_RESET_PERIODIC_TIMER;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_DONT_RESET_PERIODIC;
                break;
            case 105534:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                break;
            case 105637:
                spellInfo->CasterAuraSpell = 0;
                break;
            case 105695:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 105259:
                spellInfo->Effects[EFFECT_0].MiscValue = 7408;
                break;
            case 105311:
                spellInfo->Attributes |= SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 109337:
                spellInfo->Effects[EFFECT_0].MiscValue = 7418;
                break;
            case 109557:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 105298:
                spellInfo->MaxAffectedTargets = 3;
                break;
            case 108062:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->Attributes |= SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE;
                break;
            case 107596:
            case 107796:
            case 109197:
            case 108218:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 107791:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
            case 107792:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_CONE_LINE;
                break;
            case 108651:
            case 108650:
            case 108584:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 104322:
            case 104606:
            case 104607:
            case 104608:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_CONE_30;
                break;
            case 109835:
                spellInfo->Speed = 0;
                break;
            case 109399:
            case 109407:
            case 109408:
            case 109404:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 109176:
                spellInfo->ExcludeTargetAuraSpell = 109419;
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                break;
            case 106375:
            case 109182:
            case 109183:
            case 109184:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_30_YARDS);
                break;
            case 105287:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_CONE_LINE;
                break;
            case 107851:
                spellInfo->InterruptFlags = 0;
                spellInfo->ChannelInterruptFlags = 0;
                break;
            case 105256:
            case 109552:
            case 109553:
            case 109554:
                spellInfo->InterruptFlags = 0;
                spellInfo->AuraInterruptFlags = 0;
                spellInfo->ChannelInterruptFlags = 0;
                spellInfo->Mechanic = MECHANIC_NONE;
                break;
            case 104451:
                spellInfo->AuraInterruptFlags = 0;
                break;
            case 107583:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
            case 108038:
            case 108010:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
            case 107518:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 108040:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
            case 110137:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 105465:
            case 108568:
                spellInfo->MaxAffectedTargets = 4;
                break;
            case 110893:
            case 110892:
                spellInfo->MaxAffectedTargets = 8;
                break;
            case 105479:
            case 109362:
            case 109363:
            case 109364:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                spellInfo->Attributes |= SPELL_ATTR0_NEGATIVE_1;
                break;
            case 105777:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 105846:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_10_YARDS);
                break;
            case 106672:
            case 106668:
            case 106663:
            case 106670:
            case 106674:
            case 106676:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_LANDING;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                spellInfo->Speed = 0;
                break;
            case 106919:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                break;
            case 106242:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                break;
            case 106991:
                spellInfo->Effects[EFFECT_0].MiscValueB = 64;
                break;
            case 105853:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                break;
            case 105863:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_NEARBY_ENTRY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_DEST_DEST_RANDOM);
                break;
            case 106239:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                break;
            case 106029:
            case 106040:
            case 106457:
            case 106464:
            case 106028:
            case 106027:
                spellInfo->AttributesEx3 = SPELL_ATTR3_ONLY_TARGET_PLAYERS;
                break;
            case 109075:
            case 110080:
            case 110079:
            case 110078:
                spellInfo->ExcludeTargetAuraSpell = 109200;
                break;
            case 106042:
            case 109349:
            case 109350:
            case 109351:
            case 109345:
            case 106049:
            case 109356:
            case 109357:
            case 109358:
            case 109344:
            case 106050:
            case 109353:
            case 109354:
            case 109355:
            case 109347:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                break;
            case 106048:
            case 109346:
            case 106047:
            case 109342:
            case 106044:
            case 109340:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                break;
            case 105996:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 83878:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 109317:
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->AttributesEx2 = 0;
                break;
            case 109307:
                spellInfo->Effects[EFFECT_0].BasePoints = 50;
                spellInfo->Effects[EFFECT_0].MiscValue = 350;
                break;
            case 105580:
            case 105611:
            case 105612:
            case 105613:
            case 105615:
            case 105657:
            case 105659:
            case 105661:
            case 105662:
            case 105663:
            case 105703:
            case 109341:
            case 109681:
            case 109682:
            case 3600:
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                break;
            case 107594:
                spellInfo->Speed = 0;
                break;
            case 107595:
                spellInfo->Speed = SPEED_CHARGE;
                break;
            case 108049:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 110214:
            case 110598:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_CAN_PROC_WITH_TRIGGERED;
                spellInfo->ExcludeTargetAuraSpell = spellInfo->Id;
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 108132:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_DEAD;
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                break;
            case 106200:
            case 106199:
                spellInfo->Attributes |= SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                spellInfo->AttributesEx |= SPELL_ATTR1_CANT_BE_REDIRECTED | SPELL_ATTR1_CANT_BE_REFLECTED | SPELL_ATTR1_NO_THREAT | SPELL_ATTR1_UNAFFECTED_BY_SCHOOL_IMMUNE;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_DEAD | SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT | SPELL_ATTR3_NO_INITIAL_AGGRO;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_LOGOUT | AURA_INTERRUPT_FLAG_CHANGE_MAP;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS);
                break;
            case 106213:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_LOGOUT | AURA_INTERRUPT_FLAG_CHANGE_MAP;
                break;
            case 106005:
                spellInfo->Attributes |= SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                spellInfo->AttributesEx |= SPELL_ATTR1_CANT_BE_REDIRECTED | SPELL_ATTR1_CANT_BE_REFLECTED | SPELL_ATTR1_NO_THREAT | SPELL_ATTR1_UNAFFECTED_BY_SCHOOL_IMMUNE;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_DEAD | SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT | SPELL_ATTR3_NO_INITIAL_AGGRO;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_LOGOUT | AURA_INTERRUPT_FLAG_CHANGE_MAP;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS);
                break;
            case 106201:
                spellInfo->Attributes |= SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                spellInfo->AttributesEx |= SPELL_ATTR1_CANT_BE_REDIRECTED | SPELL_ATTR1_CANT_BE_REFLECTED | SPELL_ATTR1_NO_THREAT | SPELL_ATTR1_UNAFFECTED_BY_SCHOOL_IMMUNE;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_DEAD | SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT | SPELL_ATTR3_NO_INITIAL_AGGRO;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                break;
            case 107513:
                spellInfo->Effects[EFFECT_0].BasePoints = 15;
                break;
            case 107514:
                spellInfo->Effects[EFFECT_0].BasePoints = 100;
                break;
            case 110660:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_LANDING;
                break;
            case 105555:
            case 105556:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_TARGET_ANY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                break;
            case 105748:
            case 105749:
            case 105916:
            case 105750:
                spellInfo->ExcludeTargetAuraSpell = spellInfo->Id;
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 108832:
            case 105022:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_TARGET_ANY);
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_DEST_TARGET_ANY);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 106776:
            case 106766:
            case 106767:
            case 106777:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 106794:
            case 110141:
            case 110140:
            case 110139:
                spellInfo->Attributes |= SPELL_ATTR0_NEGATIVE_1;
                spellInfo->AttributesEx &= ~SPELL_ATTR1_CHANNELED_1;
                break;
            case 106814:
                spellInfo->ExcludeTargetAuraSpell = 106818;
                break;
            case 106527:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 104621:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS);
                break;
            case 105563:
            case 109454:
            case 109455:
            case 109456:
                spellInfo->Attributes |= SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                spellInfo->AttributesEx |= SPELL_ATTR1_CANT_BE_REDIRECTED | SPELL_ATTR1_CANT_BE_REFLECTED | SPELL_ATTR1_NO_THREAT | SPELL_ATTR1_UNAFFECTED_BY_SCHOOL_IMMUNE;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_DEAD | SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT | SPELL_ATTR3_NO_INITIAL_AGGRO;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 106374:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 106444:
            case 109631:
            case 109632:
            case 109633:
                spellInfo->AttributesEx |= SPELL_ATTR1_UNAFFECTED_BY_SCHOOL_IMMUNE;
                spellInfo->Attributes |= SPELL_ATTR0_NEGATIVE_1 | SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                break;
            case 109247:
                spellInfo->Effects[EFFECT_0].BasePoints = -5;
                spellInfo->Effects[EFFECT_1].BasePoints = -5;
                spellInfo->Effects[EFFECT_0].ValueMultiplier = -5;
                spellInfo->Effects[EFFECT_1].ValueMultiplier = -5;
                break;
            case 106834:
            case 109592:
            case 109593:
            case 109594:
                spellInfo->Effects[EFFECT_1].Effect = 0;
                break;
            case 107057:
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(41);
                break;
            case 106791:
            case 109597:
            case 109598:
            case 109599:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_IGNORE_ARMOR;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES | SPELL_ATTR4_FIXED_DAMAGE;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 106730:
            case 109603:
            case 109604:
            case 109605:
                spellInfo->SchoolMask = SPELL_SCHOOL_MASK_FIRE;
                spellInfo->AttributesEx8 |= SPELL_ATTR8_DONT_RESET_PERIODIC_TIMER;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_DONT_RESET_PERIODIC;
                break;
            case 109305:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_DEST_DEST_RANDOM);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 105847:
            case 105848:
                spellInfo->InterruptFlags = 0;
                break;
            case 106385:
            case 109628:
            case 109629:
            case 109630:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_CONE_LINE;
                break;
            case 106835:
            case 109591:
            case 109595:
            case 109596:
                spellInfo->Attributes |= SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                spellInfo->AttributesEx |= SPELL_ATTR1_CANT_BE_REDIRECTED | SPELL_ATTR1_CANT_BE_REFLECTED | SPELL_ATTR1_NO_THREAT | SPELL_ATTR1_UNAFFECTED_BY_SCHOOL_IMMUNE;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT | SPELL_ATTR3_NO_INITIAL_AGGRO;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_INVISIBLE;
                break;
            case 108220:
                spellInfo->Attributes |= SPELL_ATTR0_NEGATIVE_1;
                break;
            case 105573:
            case 108350:
            case 108351:
            case 108352:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_4_YARDS);
                break;
            case 108046:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_CONE_60 | SPELL_ATTR0_CU_DISABLE_TURN;
                break;
            case 109325:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 110092:
                spellInfo->AttributesEx4 &= ~SPELL_ATTR4_IGNORE_RESISTANCES;
                break;
            case 104377:
            case 110306:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_ONLY_TARGET_PLAYERS | SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx4 &= ~SPELL_ATTR4_IGNORE_RESISTANCES;
                break;
            case 109727:
            case 109708:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 109087:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_500_YARDS);
                break;
            case 108628:
                spellInfo->Effects[EFFECT_0].BasePoints = -90;
                break;
            case 104378:
            case 110322:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 105367:
                spellInfo->AuraInterruptFlags = 0;
                break;
            case 106666:
            case 106669:
            case 106671:
            case 106673:
            case 106675:
            case 106677:
                spellInfo->Attributes |= SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                spellInfo->AttributesEx |= SPELL_ATTR1_CANT_BE_REDIRECTED | SPELL_ATTR1_CANT_BE_REFLECTED | SPELL_ATTR1_NO_THREAT | SPELL_ATTR1_UNAFFECTED_BY_SCHOOL_IMMUNE;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT | SPELL_ATTR3_NO_INITIAL_AGGRO;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 108597:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 106080:
            case 106226:
            case 106227:
            case 106224:
            case 106182:
            case 110327:
            case 106218:
            case 105900:
            case 105984:
            case 105896:
            case 105903:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 105554:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 107588:
                spellInfo->Attributes |= SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                spellInfo->AttributesEx |= SPELL_ATTR1_CANT_BE_REDIRECTED | SPELL_ATTR1_CANT_BE_REFLECTED | SPELL_ATTR1_NO_THREAT | SPELL_ATTR1_UNAFFECTED_BY_SCHOOL_IMMUNE;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT | SPELL_ATTR3_NO_INITIAL_AGGRO;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            // Lost Isles
            case 70661:
            case 70678:
            case 70680:
            case 70681:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_DEATH_PERSISTENT;
                break;
            case 73601:
            case 73609:
            case 73611:
            case 73603:
                spellInfo->Effects[EFFECT_1].Effect = SPELL_EFFECT_FORCE_CAST;
                break;
            case 67919: //HACK!!
                spellInfo->Effects[EFFECT_0].MiscValue = 7;
                break;
            case 68296:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_NEARBY_ENTRY);
                break;
            case 71685:
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_TELEPORT_UNITS;
                break;
            case 72001:
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_FORCE_CAST;
                spellInfo->Effects[EFFECT_1].Effect = SPELL_EFFECT_FORCE_CAST;
                break;
            case 72086:
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_FORCE_CAST;
                break;
            case 72971:
            case 74028:
                spellInfo->Speed = 0;
                break;
            case 73613:
            case 73602:
            case 73614:
            case 73891:
                spellInfo->Effects[EFFECT_1].Effect = SPELL_EFFECT_FORCE_CAST;
                break;
            case 73893:
                spellInfo->Effects[EFFECT_0].BasePoints = 1000;
                break;
            case 73633:
            case 73635:
            case 73637:
            case 73616:
                spellInfo->AreaGroupId = 0;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_DEATH_PERSISTENT;
                break;
            case 73593:
            case 73595:
            case 73597:
                spellInfo->AreaGroupId = 0;
                break;
            case 68047:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_NEARBY_ENTRY);
                break;
            // Other scripts
            case 99203:
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(21);
                break;
            case 84071: // Stormbeak
            case 84101: // Stormbeak
                spellInfo->Effects[EFFECT_0].MiscValueB = 64;
                break;
            case 50536: // Unholy Blight triggered spell
            case 61391: // Typhoon triggered spell
                 spellInfo->Speed = 0;
                 break;
            case 80643: // Stalactite (Slabhide)
            case 80654:
            case 92653:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 80647: // Stalactite (Slabhide)
            case 92309:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 77987: // Growth Catalyst - Maloriak
            case 101440:
            case 101441:
            case 101442:
            case 84617: // Revealing Strike
            case 47753: // Divine Aegis
            case 73975: // Necrotic Strike
            case 84748: // Bandit's Guile counter
                spellInfo->AttributesEx3 |= SPELL_ATTR3_STACK_FOR_DIFF_CASTERS;
                break;
            case 82170: // Corruption: Absolute - Cho'Gall
                spellInfo->Effects[EFFECT_2].Effect = SPELL_EFFECT_DUMMY;
                break;
                break;
            case 91303: // Conversion - Cho'Gall
            case 93203:
            case 93204:
            case 82414: // Darkened Creations - Cho'Gall
                spellInfo->MaxAffectedTargets = 2;
                break;
            case 93205: // Conversion - Cho'Gall
            case 93160: // Darkened Creations - Cho'Gall
                spellInfo->MaxAffectedTargets = 5;
                break;
            case 93161:
                spellInfo->MaxAffectedTargets = 4;
                break;
            case 93162:
                spellInfo->MaxAffectedTargets = 6;
                break;
            case 92958: // Shadow Orb passive - Sinestra
            case 92959:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_5_YARDS);
                break;
            case 83862: // Fireball - Halfus
            case 86058:
            case 83719: // Fireball Barrage - Halfus
            case 88518: // Twilight Meteorite - Valiona
            case 92859:
            case 92860:
            case 92861:
            case 93019: // Rift Blast - Valiona
            case 93020:
            case 93315: // Spiked Tentacle - Cho'Gall
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 86380: // Dazzling Destruction - Valiona
            case 92924:
                spellInfo->MaxAffectedTargets = 2;
                break;
            case 92923: // Dazzling Destruction- Valiona
            case 92925:
                spellInfo->MaxAffectedTargets = 3;
                break;
            case 86228: // Twilight Flames - Valiona
            case 92867:
                spellInfo->TargetAuraSpell = 0;
                break;
            case 93029: // Summon Twilight Sentry - Valiona
                spellInfo->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_PERIODIC_TRIGGER_SPELL;
                spellInfo->Effects[EFFECT_0].TriggerSpell = 93035;
                break;
            case 92912: // Engulfing Magic 25 - Valiona
            case 92914:
                spellInfo->MaxAffectedTargets = 2;
                break;
            case 93035: // Summon Twilight Sentry - Valiona
            case 86607: // Engulfing Magic 10 - Valiona
            case 92913:
            case 84527: // Electric Instability (Dummy) - Ascendant Council
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 83078: // Disperse - Ascendant Council
                spellInfo->Effects[EFFECT_0].TargetB = TARGET_DEST_DEST;
                break;
            case 82772: // Frozen - Ascendant Council
                spellInfo->ProcCharges = 0;
                break;
            case 82699: // Water Bomb - Ascendant Council
                spellInfo->MaxAffectedTargets = 15;
                break;
            case 82777: // Flame Torrent - Ascendant Council
                spellInfo->ChannelInterruptFlags = 0;
                break;
            case 86505: // Fabulous Flames - valiona
            case 92907:
            case 92908:
            case 92909:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_10_YARDS);
                break;
            case 83070: // Lightning Blast - Ascendant Council
            case 92454:
            case 92455:
            case 92456:
            case 94731:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(0);
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
                spellInfo->Effects[EFFECT_1].TargetB = SpellImplicitTargetInfo(0);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 83087: // Disperse - Ascendant Council
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS);
                break;
            case 105784: // Blade Dance (periodic) - Alizabal
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_DUMMY;
                break;
            case 96932: // Eyes of Occu'Thar
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(29); // 12 secs
                break;
            case 81060: // Flash Bomb
            case 91885:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_7_YARDS);
            case 81067: // Laser Strike
            case 91884:
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_7_YARDS);
                break;
            case 77782: // Sonic Flames - Atramedes
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                break;
            case 78100: // Sonic Breath - Atramedes
            case 92407:
            case 92408:
            case 92409:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENEMY);
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_1].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENEMY);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_NONE;
                break;
            case 91540: // Arcane Annihilator - Omnotron Defense System
            case 91542:
                spellInfo->MaxAffectedTargets = 3;
                break;
            case 79505: // Flamethrower - Omnotron Defense System
            case 91531:
            case 91532:
            case 91533:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(0);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                break;
            case 79499: // Acquiring Target - Omnotron Defense System
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 92228: // Create Aberration - Maloriak
                spellInfo->Effects[EFFECT_0].MiscValue = 41440;
                break;
            case 78019: // Lava Parasite - Magmaw
                spellInfo->Effects[EFFECT_0].TriggerSpell = 0;
                break;
            case 78097: // Parasitic Infection - Magmaw
            case 78941:
            case 91913:
            case 94678:
            case 94679:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_STACK_FOR_DIFF_CASTERS;
                break;
                // Blackrock Caverns
            case 74852: // Lava Strike
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_35_YARDS);
                break;
            case 80206: // Furious Swipe
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENEMY);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_NONE;
                break;
            case 93539: // Bound Flames - Karsh
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(21); // infinite
                break;
                // Blackrock Caverns end
                // Throne of the Four Winds
            case 85425: // Conclave of Wind - Nurture
            case 85429:
            case 85428:
                spellInfo->AttributesEx &= ~SPELL_ATTR1_CHANNELED_2;
                break;
            case 84638: // Conclave of Wind - Zephyr
                spellInfo->Effects[EFFECT_1].ApplyAuraName = SPELL_AURA_DUMMY;
                break;
            case 84644: // Conclave of Wind - Sleet Storm
            case 84643: // Conclave of Wind - Hurricane
                spellInfo->Effects[EFFECT_2].ApplyAuraName = SPELL_AURA_DUMMY;
                break;
            case 89668: // Al'Akir - Lightning Rod
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 89104: // Al'Akir - Relentless Storm
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                break;
            case 91020: // Al'Akir - Ice Storm
            case 93258:
            case 93259:
            case 93260:
                spellInfo->Effects[EFFECT_1].BasePoints = -50;
                break;
                // Throne of the Four Winds end
                
            // DARKMOON FAIRE SPELLS
            //
            case 102112: // Cannon Prep
                spellInfo->Effects[EFFECT_2].TriggerSpell = 102115; // Fire Cannon
                break;
            case 102115: // Fire Cannon
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                break;
            case 102116: // Magic Wings
                spellInfo->Effects[EFFECT_2].Effect = SPELL_EFFECT_LEAP_BACK;
                break;
            case 62172: // Just Shot From Cannon!
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(566); // 8.5 seconds
                //spellInfo->AuraInterruptFlags = AURA_INTERRUPT_FLAG_NOT_ABOVEWATER; // Remove when player hits water
                break;
            // ENDOF DARKMOON FAIRE SPELLS
            //
                // Throne of the Tides
            case 83561: // Blight of Ozumat (P2)
            case 91495:
                spellInfo->AttributesEx8 |= SPELL_ATTR8_DONT_RESET_PERIODIC_TIMER;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_DONT_RESET_PERIODIC;
                break;
            case 84934: // Earth Shards
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(1); // 10 seconds
                break;
            case 22093:
                spellInfo->Attributes &= ~SPELL_ATTR0_HIDDEN_CLIENTSIDE;
                break;
            case 83607: // Blight of Ozumat
                spellInfo->Effects[EFFECT_0].Amplitude = 1100;
                break;
            case 75808: // Water Window Jump Through Visual
                spellInfo->Effects[EFFECT_0].Amplitude = 500;
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(327); // 500 ms
                break;
            case 83240: // Charge to window
            case 83653: // Charge to window
            case 83241: // Jump to ground
            case 83652: // Jump to ground
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 83360: // Summon Murloc Add Trigger
            case 83437: // Summon Lt Add Trigger
            case 83441: // Summon Caster Add Trigger
            case 83648: // Summon Kite Add Trigger
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 76047: // Dark Fissure
            case 96311:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_2_YARDS);
                break;
                // Throne of the Tides end
            case 86288: // Summon Twilight Portal
                spellInfo->MaxAffectedTargets = 1;
                break;
                // Ascendant Council
            case 92067: // Static Overload
            case 92075: // Gravity Core
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->AttributesEx3 |=SPELL_ATTR3_NO_INITIAL_AGGRO;
                break;
            case 80180: // Stonecore Bruiser- Body Slam
                spellInfo->CasterAuraSpell = 0;
                break;
                // Earthrager Ptah
            case 24314: // Threatening Gaze
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CAST | AURA_INTERRUPT_FLAG_MOVE | AURA_INTERRUPT_FLAG_JUMP;
                break;
            case 5420: // Tree of Life (Passive)
                spellInfo->Stances = 1 << (FORM_TREE - 1);
                break;
                // Uldaman
            case 10252:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_DISABLE_TURN;
                break;
            case 10094:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 9874:
                spellInfo->InterruptFlags = 0;
                break;
            case 10254:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                break;
            case 10258:
                spellInfo->Attributes |= SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                spellInfo->AttributesEx |= SPELL_ATTR1_CANT_BE_REDIRECTED | SPELL_ATTR1_CANT_BE_REFLECTED;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_DEAD | SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_DISABLE_TURN;
                break;
                // Deepholm
            case 80708:
            case 80709:
            case 80710:
            case 80711:
            case 80712:
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 86800:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_ONLY_TARGET_PLAYERS;
                break;
            case 84163:
                spellInfo->ExcludeTargetAuraSpell = 84170;
                break;
            case 84170:
                spellInfo->ExcludeCasterAuraSpell = 84170;
                break;
            case 82839:
                spellInfo->Effects[EFFECT_1].BasePoints = 15000;
                break;
            case 80994:
                spellInfo->AttributesEx4 &= ~SPELL_ATTR4_CAN_CAST_WHILE_CASTING;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_CASTER_BACK);
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_5_YARDS);
                break;
            case 84362:
                spellInfo->Effects[EFFECT_1].BasePoints = 1000;
                spellInfo->Effects[EFFECT_1].ValueMultiplier = 1000;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_NO_GLOW_VISION;
                break;
            case 80998:
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE | SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 95391:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 95397:
            case 95403:
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE | SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 95405:
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE | SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 83705:
            case 83699:
                spellInfo->AuraInterruptFlags = AURA_INTERRUPT_FLAG_NOT_UNDERWATER;
                break;
            case 95398:
            case 95404:
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE | SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 85215:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS);
                break;
            case 78222:
                spellInfo->Effects[EFFECT_0].MiscValueB = 81;
                break;
            case 81203:
                spellInfo->Effects[EFFECT_0].MiscValueB = 63;
                break;
            case 80439:
                spellInfo->Effects[EFFECT_1].TriggerSpell = 49416;
                break;
            case 80670:
                spellInfo->InterruptFlags = 0;
                spellInfo->ExcludeTargetAuraSpell = 80668;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_10_YARDS);
                break;
            case 66854:
            case 82027:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 81622:
                spellInfo->Effects[EFFECT_0].MiscValueB = 2401;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 81770:
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
            case 80412:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_DEST_CASTER_RANDOM;
                break;
            case 83900:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_CONE_ENEMY_24;
                break;
            case 84069:
                spellInfo->Effects[EFFECT_1].TargetA = TARGET_DEST_DB;
                break;
            case 80678:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_DEST_CASTER_RANDOM;
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(22);
                break;
            case 80524:
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(28);
                break;
            case 81320:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 83659:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
            case 84699:
            case 84700:
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 92819:
            case 92818:
            case 92817:
            case 92791:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_10_YARDS);
                break;
                // Kezan
            case 66908:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 69086:
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(13);
                break;
            case 69018:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 67502:
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT_PASSENGER;
                break;
            case 69971:
            case 69976:
            case 69977:
            case 69978:
            case 69979:
            case 69980:
            case 69981:
            case 69982:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 66724:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 70321:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 70256:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_5_YARDS);
                break;
            case 70198:
            case 70241:
            case 70249:
            case 70252:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 70197:
            case 70245:
            case 70238:
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(13);
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS);
                break;
            case 66393:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_CASTER_FRONT);
                spellInfo->Attributes |= SPELL_ATTR0_OUTDOORS_ONLY;
                break;
            case 66392:
                spellInfo->AuraInterruptFlags = 0;
                break;
            case 45595:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 69630:
            case 69626:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_3_YARDS);
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_TARGET_ANY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_DEST_DEST_RANDOM);
                break;
            case 65977:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_3_YARDS);
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_TARGET_ANY);
                break;
            case 70472:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 36628:
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
            case 66298:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                break;
            case 69993:
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_DEST_AREA_ENTRY);
                break;
            case 70075:
                spellInfo->Effects[EFFECT_0].BasePoints = 70065;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_NEARBY_ENTRY);
                spellInfo->Effects[EFFECT_0].MiscValueB = 3090;
                break;
            case 68059:
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(EFFECT_RADIUS_10_YARDS);
                break;
            case 73999:
                spellInfo->Attributes &= ~SPELL_ATTR0_LEVEL_DAMAGE_CALCULATION;
                break;
            case 70065:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
            case 70052:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_45_YARDS);
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
            case 66322:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 90615:
                spellInfo->AttributesEx4 &= ~SPELL_ATTR4_CAN_CAST_WHILE_CASTING;
                break;
            case 67020:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_CASTER_FRONT);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_DEST_DEST_RANDOM);
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_15_YARDS);
                break;
            case 67041:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
            case 70097:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 67476:
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_INVISIBLE;
                break;
            case 70251:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 59073:
            case 59074:
            case 59087:
            case 67789:
            case 68480:
            case 68481:
            case 68482:
            case 68483:
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE;
                break;
                // Lost Isles
            case 68280: // KTC Snapflash
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS);
                break;
            case 72886: // Zombies vs. Super Booster Rocket Boots
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_10_YARDS);
                break;
                // Gilneas
            case 68639:
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 68087:
            case 80281:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 68070:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 67357:
                spellInfo->Effects[EFFECT_0].MiscValue = 250;
                break;
            case 67593:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_DIRECT_DAMAGE;
                spellInfo->DmgClass = 3;
                break;
            case 5916:
                spellInfo->AuraInterruptFlags = AURA_INTERRUPT_FLAG_HITBYSPELL | AURA_INTERRUPT_FLAG_TAKE_DAMAGE;
                break;
            case 68635:
            case 68636:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_SUMMONER);
                break;
            case 68917:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_SUMMONER);
                break;
            case 68491:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_1_YARD);
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_CASTER_BACK);
                break;
            case 68682:
                spellInfo->Effects[EFFECT_2].Effect = 0;
                break;
            case 67869:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_SKIP_SPELLBOOCK_CHECK;
                break;
            case 70794: // Freezing Trap Effect
                spellInfo->Mechanic = MECHANIC_STUN;
                break;
            case 69123: // Curse of the Worgen
            case 68632:
            case 68634:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 72349: // BFGC Complete
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_60_YARDS);
                break;
            case 70631: // Swing Torch
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENEMY);
                break;
            case 72247: // Iron Bomb
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_DEST_AREA_ENEMY);
                break;
            case 71526: // Plague Barrel Launch
            case 71804: // Plague Barrel Launch
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 68591: // Fiery Boulder
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 67063: // Throw Torch
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_DEST_AREA_ENEMY);
                spellInfo->Effects[EFFECT_1].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_DEST_AREA_ENEMY);
                spellInfo->Effects[EFFECT_2].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_DEST_AREA_ENEMY);
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(18);
                break;
            case 20463: // Shoot
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(74);
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry (74);
                break;
            case 68659: // Launch
                spellInfo->Effects[EFFECT_1].Effect = 0;
                break;
            case 72768: // Throw Boulder
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_DEST_LOCATION;
                break;
            case 70511: // Place Banner
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 81768: // Worgen Combat Transform FX
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                break;
            case 68235: // Cannon Fire
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 69255:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 72767:
                spellInfo->Effects[EFFECT_0].BasePoints = 1;
                spellInfo->Effects[EFFECT_0].MiscValueB = 64;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 71036:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                spellInfo->Effects[EFFECT_0].TargetB = 0;
                break;
            case 72774:
            case 72775:
            case 72776:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 72772:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 70354:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_NEARBY_ENTRY);
                break;
            case 85965:
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                break;
            case 72116:
            case 72113:
                spellInfo->Attributes |= SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                spellInfo->AttributesEx |= SPELL_ATTR1_CANT_BE_REDIRECTED | SPELL_ATTR1_CANT_BE_REFLECTED;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_DEAD | SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 72470:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                spellInfo->Effects[EFFECT_0].TargetB = 0;
                break;
            case 94244:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                spellInfo->Effects[EFFECT_0].TargetB = 0;
                break;
            case 93995:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
            case 94245:
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                spellInfo->Effects[EFFECT_1].MiscValue = 2;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE | SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 94252:
            case 94254:
            case 94256:
            case 94246:
            case 72853:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                spellInfo->Effects[EFFECT_0].TargetB = 0;
                break;
            case 68630:
                spellInfo->Effects[EFFECT_2].Effect = 0;
                break;
            case 67805:
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 72051:
                spellInfo->SchoolMask = SPELL_SCHOOL_MASK_FIRE;
                spellInfo->DmgClass = SPELL_DAMAGE_CLASS_MAGIC;
                break;
            case 84874:
            case 70738:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_5_YARDS);
                break;
            case 72009:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_5_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_5_YARDS);
                spellInfo->Effects[EFFECT_2].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_5_YARDS);
                break;
            case 84167:
            case 84171:
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE |  SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_TARGET_INVISIBLE | SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            // Gilneas end
            case 86150:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                break;
            // Heroism
            case 32182:
                spellInfo->ExcludeCasterAuraSpell = 57723; // Exhaustion
                break;
            // Bloodlust
            case 2825:
                spellInfo->ExcludeCasterAuraSpell = 57724; // Sated
                break;
            // Time Warp
            case 80353:
                spellInfo->ExcludeCasterAuraSpell = 80354; // Temporal Displacement
                break;
            // Ancient Hysteria
            case 90355:
                spellInfo->ExcludeCasterAuraSpell = 95809; // Insanity
                break;
            case 82928: // Aimed Shot! (Master Marksman)
                spellInfo->CastTimeMax = 0;
                spellInfo->CastTimeMin = 0;
                break;
            case 34490: // Silencing Shot
                spellInfo->Speed = 0;
                break;
            case 64382: // Shattering Throw
                spellInfo->Attributes |= SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                break;
            case 85106: // Impending Doom - apply proccing aura
            case 85107:
            case 85108:
                spellInfo->Effects[EFFECT_1].Effect = SPELL_EFFECT_APPLY_AURA;
                spellInfo->Effects[EFFECT_1].ApplyAuraName = SPELL_AURA_DUMMY;
                break;
            case 86664: // Soulburn: Seed of Corrpution
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_APPLY_AURA;
                spellInfo->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_DUMMY;
                break;
            case 48420: // Master Shapeshifter
                spellInfo->Stances = 1 << (FORM_CAT - 1);
                break;
            case 48421:
                spellInfo->Stances = 1 << (FORM_MOONKIN - 1);
                break;
            case 53480: // Roar of Sacrifice Split damage
                spellInfo->Effects[EFFECT_1].Effect = SPELL_EFFECT_APPLY_AURA;
                spellInfo->Effects[EFFECT_1].ApplyAuraName = SPELL_AURA_SHARE_DAMAGE_PCT;
                spellInfo->Effects[EFFECT_1].MiscValue = 127;
                break;
            case 63611: // Improved Blood Presence
                spellInfo->Effects[EFFECT_1].MiscValue = 5; // Set rune regen as target
                spellInfo->Effects[EFFECT_1].MiscValueB = 2; // Apply regen instead of haste modifier
                break;
            case 8145: // Tremor Totem (instant pulse)
            case 6474: // Earthbind Totem (instant pulse)
                spellInfo->AttributesEx5 |= SPELL_ATTR5_START_PERIODIC_AT_APPLY;
                break;
            case 49998: // Death Strike heal
                spellInfo->Effects[EFFECT_2].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                break;
            case 99174: // // Rogue T12 2P Bonus
                spellInfo->SpellFamilyName = 8;
                spellInfo->Effects[EFFECT_0].SpellClassMask = flag96(0, 0, 0);
                break;
            case 88685: // Holy Word: Sanctuary
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                break;
            case 87934: // Serpent Spread
            case 87935:
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_APPLY_AURA;
                spellInfo->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_PROC_TRIGGER_SPELL;
                break;
            case 70893: // Culling The Herd - no break
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_MASTER);
                break;
            case 73981: // Redirect
            case 50259: // Daze (Feral Charge (Cat Form))
            case 79136: // Venomous Wounds damage
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                break;
            case 99132: // Divine Fire
            case 99092: // Flames of the Faithful
            case 99173: // Burning Wounds
            case 31803: // Censure
            case 99001: // Fiery Claws
            case 98957: // Burning Blood
                spellInfo->AttributesEx8 |= SPELL_ATTR8_DONT_RESET_PERIODIC_TIMER;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_DONT_RESET_PERIODIC;
                break;
            case 12295: // Tactical Mastery
            case 12676:
            case 77493: // Razor Claws
                spellInfo->Stances = 0;
                spellInfo->SpellFamilyFlags[0] &= 0x00020000;
                break;
            case 64904: // Hymn of Hope
                spellInfo->Effects[EFFECT_1].ApplyAuraName = SPELL_AURA_MOD_INCREASE_ENERGY_PERCENT;
                break;
            case 5118: // Aspect of the Cheetah - no longer castable on mounts
                spellInfo->Attributes &= ~SPELL_ATTR0_CASTABLE_WHILE_MOUNTED;
                break;
            case 13159: // Aspect of the Pack - castable on mounts
                spellInfo->Attributes |= SPELL_ATTR0_CASTABLE_WHILE_MOUNTED;
                break;
            case 18499: // Berserker Rage - Dont cast under Enraged Regeneration
            case 12292: // Death Wish
                spellInfo->ExcludeCasterAuraSpell = 55694;
                break;
            case 51180: // Gift of the Earthmother rank 2
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_APPLY_AURA;
                spellInfo->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_DUMMY;
                spellInfo->Effects[EFFECT_1].Effect = SPELL_EFFECT_APPLY_AURA;
                spellInfo->Effects[EFFECT_1].ApplyAuraName = SPELL_AURA_DUMMY;
                break;
            case 57470: // Renewed Hope - affect Flash of Light
            case 57472:
                spellInfo->Effects[EFFECT_0].SpellClassMask[0] |= 0x800;
                break;
            case 99135: // Cauterizing Flame (Priest t12 p4)
                spellInfo->Effects[EFFECT_0].SpellClassMask[0] = 0x0;
                break;
            case 20711: // Spirit of Redemption
                spellInfo->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_DUMMY;
                break;
            case 85222: // Light of Dawn
                spellInfo->DmgClass = SPELL_DAMAGE_CLASS_MAGIC;
                break;
            case 6807: // Maul (4.2 base points increased to 35)
                spellInfo->Effects[EFFECT_0].BasePoints = 35;
                break;
            case 89091: // Volcanic Destruction (100 yards)
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(6);
                break;
            case 51466: // Elemental Oath (Rank 1)
            case 51470: // Elemental Oath (Rank 2)
                spellInfo->Effects[EFFECT_1].Effect = SPELL_EFFECT_APPLY_AURA;
                spellInfo->Effects[EFFECT_1].ApplyAuraName = SPELL_AURA_ADD_FLAT_MODIFIER;
                spellInfo->Effects[EFFECT_1].MiscValue = SPELLMOD_EFFECT2;
                spellInfo->Effects[EFFECT_1].SpellClassMask = flag96(0x00000000, 0x00004000, 0x00000000);
                break;
            case 6203: // Soulstone trigger casted on dead target
                spellInfo->Attributes |= SPELL_ATTR0_CASTABLE_WHILE_DEAD;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_DEAD;
                break;
            case 92272:
                spellInfo->SpellFamilyName = SPELLFAMILY_GENERIC;
                break;
            case 49376:
                // Feral Charge (Cat Form) - Remove SPELL_ATTR3_CANT_TRIGGER_PROC and set SPELL_ATTR3_NO_INITIAL_AGGRO
                spellInfo->AttributesEx3 = SPELL_ATTR3_NO_INITIAL_AGGRO;
                break;
            case 45257: // Using Steam Tonk Controller
            case 45440: // Steam Tonk Controller
            case 60256: // Collect Sample
            case 100752: // Using Steam Tonk Controller
                // Crashes client on pressing ESC
                spellInfo->AttributesEx4 &= ~SPELL_ATTR4_CAN_CAST_WHILE_CASTING;
                break;
            case 88977: // Fel Firestorm
            case 88996:
                spellInfo->Speed = 1.0f;
                spellInfo->AttributesEx9 |= SPELL_ATTR9_SPECIAL_DELAY_CALCULATION;
                break;
            case 105582: // Death Knight T13 Blood 2P Bonus
            case 45529: // Blood Tap
                spellInfo->Effects[EFFECT_0].MiscValue = RUNE_BLOOD;
                break;
            case 63675: // Improved Devouring Plague (damage)
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_DONE_BONUS;
                break;
            case 31117: // Unstable Affliction
                // this attribute currently makes spell to ignore resilience and absorbs
                spellInfo->AttributesEx4 &= ~SPELL_ATTR4_FIXED_DAMAGE;
                break;
            case 101423: // Seals of Command will aoe with Seal of Righteousness
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_5_YARDS);
                break;
            case 54424: // Fel Inteligence (second effect had no range)
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS);
                break;
            case 85547: // Jinx - change target type to properly apply aura
            case 86105:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ALLY);
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
                spellInfo->Effects[EFFECT_1].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ALLY);
                break;
            case 49214: // New Summon Test (Quest 9452)
                spellInfo->Effects[EFFECT_0].MiscValueB = 64;
                break;
            case 47374: // Ley Line Focus Control Ring
            case 47469: // Ley Line Focus Control Amulet
            case 47634: // Ley Line Focus Control Talisman
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(3); // 20yd
                break;
            case 74609: // Summon Abyssal Ray
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 87806: // Seafood Magnifique Feast
                spellInfo->Effects[EFFECT_2].Effect = SPELL_EFFECT_APPLY_AURA;
                spellInfo->Effects[EFFECT_2].ApplyAuraName = SPELL_AURA_PERIODIC_TRIGGER_SPELL;
                spellInfo->Effects[EFFECT_2].Amplitude = 10000;
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(9);
                break;
            case 33110: // Prayer of Mending heal
                spellInfo->Speed = 0.001f;
                spellInfo->AttributesEx9 |= SPELL_ATTR9_SPECIAL_DELAY_CALCULATION;
                break;
            case 82926: // Aimed Shot! - Do not proc: Handled in override-spell removal
                spellInfo->ProcChance = 0;
                break;
            case 88330: // Enchanted Imp Sack
                spellInfo->Effects[EFFECT_1].Effect = SPELL_EFFECT_APPLY_AURA;
                spellInfo->Effects[EFFECT_1].ApplyAuraName = SPELL_AURA_PERIODIC_DUMMY;
                spellInfo->Effects[EFFECT_1].Amplitude = 15000;
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->Effects[EFFECT_1].TargetB = SpellImplicitTargetInfo(0);
                break;
            case 52586: // Mind Flay (Gurthalak)
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_DONE_BONUS;
                break;
            // ISLE OF CONQUEST SPELLS
            //
            case 66551: // Teleport
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(13); // 50000yd
                break;
            case 44949: // Whirlwind (Offhand)
            case 95738:
            case 85384: // Raging Blow (Offhand)
                spellInfo->AttributesEx4 &= ~SPELL_ATTR4_CAN_CAST_WHILE_CASTING;
                break;
            case 51912: // Crafty's Ultra-Advanced Proto-Typical Shortening Blaster
                spellInfo->Effects[EFFECT_0].Amplitude = 3000;
                break;
            case 107818: // Summon Tentacle of the Old Ones (Gurthalak)
            case 109840:
            case 109838:
                spellInfo->AttributesEx4 &= ~SPELL_ATTR4_NOT_USABLE_IN_ARENA_OR_RATED_BG;
                break;
            case 98718: // Subdued Seahorse
                spellInfo->AuraInterruptFlags = AURA_INTERRUPT_FLAG_NOT_UNDERWATER;
                break;
            // ENDOF ISLE OF CONQUEST SPELLS
            //
            case 21009: // Elusiveness
                spellInfo->Effects[1] = spellInfo->Effects[0];
                break;
            case 98322: // Battle for Gilneas capturing spell
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_SKIP_SPELLBOOCK_CHECK;
                break;
            case 101056: // Wrath of Tarecgosa
                spellInfo->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_DUMMY;
                break;
            case 22812: // Barkskin
                spellInfo->Effects[EFFECT_2].Effect = 0;
                break;
            case 57528:
                spellInfo->Effects[EFFECT_1].Effect = SPELL_EFFECT_SCRIPT_EFFECT;
                spellInfo->Effects[EFFECT_2].Effect = SPELL_EFFECT_SCRIPT_EFFECT;
                break;
            case 80319: // Blood in the Water rank 2
                spellInfo->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_PROC_TRIGGER_SPELL;
                break;
            case 17364: // Stormstrike
                spellInfo->AttributesEx3 |= SPELL_ATTR3_STACK_FOR_DIFF_CASTERS;
                break;
            case 90337: // Bad Manner
                spellInfo->InterruptFlags |= SPELL_INTERRUPT_FLAG_INTERRUPT;
                break;
            case 45297: // Chain Lightning (Elemental Overload proc)
                spellInfo->MaxLevel = 0;
                break;
            case 6562: // Heroic Presence (Racial Passive)
            case 28878: // Heroic Presence (Racial Passive)
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_APPLY_AURA;
                spellInfo->Effects[EFFECT_1].Effect = SPELL_EFFECT_APPLY_AURA;
                break;
            case 20116:
            case 26573:
                spellInfo->ChainEntry = NULL;
                spellInfo->Rank = 0;
                break;
            case 33763: // Lifebloom
                spellInfo->AttributesEx5 |= SPELL_ATTR5_SINGLE_TARGET_SPELL;
                break;
            case 58054:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 32727:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_NO_GLOW_VISION;
                break;
            case 87683: // Dragon's Vengeance
            case 83609: // Atrophic Poison
            case 91331: // Twisted Devotion
            case 93206:
            case 93207:
            case 93208:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_STACK_FOR_DIFF_CASTERS;
                break;
            case 74922:
            case 74974:
            case 75070:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_NEARBY_ALLY;
                break;
            case 76212:
            case 76205:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_DEST_DB;
                break;
            case 86000: // Hand of Gul'dan
                spellInfo->Effects[EFFECT_0].TargetB = 0;
                spellInfo->AttributesEx5 |= SPELL_ATTR5_HIDE_DURATION;
                break;
            case 50516: // Typhoon
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 62137: // Avoidance (Ghoul)
                spellInfo->Effects[EFFECT_0].BasePoints = -90;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_DONT_REMOVE_ON_EVADE;
                break;
            case 73518: // Hyjal Intro Flight
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(7); // 10y
                break;
            case 74095:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 84530:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_TARGET_ANY;
                break;
            case 87421:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 64843: // Divine Hymn
            case 64901: // Hymn of hope
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_USE_ALTERNATIVE_HASTE_SCALING;
                break;
            case 76796:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_FORCECAST_TARGET_AS_ORIGINAL_CASTER;
                break;
            case 74351:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 77041:
                spellInfo->RequiresSpellFocus = 0;
                break;
            case 83077: // Improved Serpent Sting
                spellInfo->AttributesEx6 |= SPELL_ATTR6_NO_DONE_PCT_DAMAGE_MODS;
                break;
            case 70944:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_FORCECAST_TARGET_AS_ORIGINAL_CASTER;
                break;
            // Forge of Souls
                spellInfo->InterruptFlags &= ~SPELL_INTERRUPT_FLAG_INTERRUPT;
                break;
            case 69051:     // Mirrored Soul
                spellInfo->AttributesEx4 |= SPELL_ATTR4_CAN_CAST_WHILE_CASTING;
                break;
                // Pit of Saron
            case 68987:
                spellInfo->MaxAffectedTargets = 1;
                break;
                // Vault of Archavon
            case 58678: // Rock Shards
                spellInfo->AttributesEx4 &= ~SPELL_ATTR4_CAN_CAST_WHILE_CASTING;
                break;
            case 64218: // Overcharge
                spellInfo->MaxAffectedTargets = 1;
                break;
                // Shadowfang Keep
            case 68798:     // Concentrated Alluring Perfume Spill
                spellInfo->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_PERIODIC_TRIGGER_SPELL;
                spellInfo->Effects[EFFECT_0].TriggerSpell = 68927;
                break;
            case 68614:     // Concentrated Irresistible Cologne Spill
                spellInfo->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_PERIODIC_TRIGGER_SPELL;
                spellInfo->Effects[EFFECT_0].TriggerSpell = 68934;
                break;
            case 69218:     // [DND] Holiday - Valentine - Summon Table
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_DEST_CASTER_FRONT);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_1_YARD);
                break;
            // The Black Morass
            case 31326:     // Corrupt Medivh
            case 37853:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
                // Magtheridon's Lair
            case 30410:     // Shadow Grasp
                spellInfo->AttributesEx3 &= ~SPELL_ATTR3_CANT_TRIGGER_PROC;
                break;
            case 30541:     // Blaze
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                break;
                // Shadow Labyrinth
            case 30231:
                spellInfo->Mechanic = MECHANIC_NONE;
                break;
                // Zul'Aman
            case 43575:
            case 43451:
            case 43431:
            case 43548:
            case 43421:
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                break;
            case 42357:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 42481:
                spellInfo->Attributes |= SPELL_ATTR0_CASTABLE_WHILE_DEAD;
            case 43486:
                spellInfo->Effects[EFFECT_0].BasePoints = 2;
                break;
            case 44735: // Electrical Overload Primer
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->ExcludeTargetAuraSpell = 97318;
                break;
            case 43648:
                spellInfo->InterruptFlags = 0;
                spellInfo->ChannelInterruptFlags = 0;
                break;
            case 43657:
                spellInfo->ExcludeTargetAuraSpell = 44007;
                break;
            case 43962:
            case 45340:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 43152:
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->ExcludeTargetAuraSpell = 97673;
                break;
            case 43653:
            case 43654:
            case 43655:
            case 43656:
            case 43659:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 43140:
            case 43621:
                spellInfo->Category = 0;
                break;
            case 43302:
                spellInfo->Effects[EFFECT_0].BasePoints = 0;
                spellInfo->Effects[EFFECT_0].MiscValueB = 64;
                break;
            case 45217:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_CASTER;
                break;
            case 43383:
                spellInfo->InterruptFlags = 0;
                spellInfo->ChannelInterruptFlags = 0;
                break;
                // Zul'Gurub
            case 24322:     // Hakkar's Blood Siphon (Funnel)
            case 24323:     // Hakkar's Blood Siphon (Dammage)
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_STACK_FOR_DIFF_CASTERS;
                break;
                // BLACKWING LAIR START
            case 19832:
                spellInfo->Effects[EFFECT_2].Effect = 0;
                break;
            case 23365:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_TARGET_ENEMY;
                break;
            case 23426:
                spellInfo->Effects[EFFECT_0].BasePoints = 0;
                spellInfo->Effects[EFFECT_0].BonusMultiplier = 0;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_10_YARDS);
                spellInfo->Effects[EFFECT_0].TargetB = TARGET_DEST_DEST_RANDOM;
                break;
            case 23410:
                spellInfo->Effects[EFFECT_0].TriggerSpell = 23603;
                break;
            case 23402:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_STACK_FOR_DIFF_CASTERS;
                break;
            case 19872:
                spellInfo->AttributesEx |= SPELL_ATTR1_CANT_TARGET_SELF;
                break;
            case 23603:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 22247:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_10_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_10_YARDS);
                spellInfo->Effects[EFFECT_2].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_10_YARDS);
                break;
            case 22335:
                spellInfo->StackAmount = 100;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_STACK_FOR_DIFF_CASTERS;
                break;
                // BLACKWING LAIR END
                // SERPENTSHRINE CAVERN START
            case 37546:
                spellInfo->Mechanic = MECHANIC_NONE;
                break;
            case 38253:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_STACK_FOR_DIFF_CASTERS;
                break;
            case 37284:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_NOT_UNDERWATER;
                break;
            case 37716:
                spellInfo->AttributesEx3 &= ~SPELL_ATTR3_DEATH_PERSISTENT;
                break;
            case 37676:
                spellInfo->InterruptFlags = 0;
                spellInfo->MaxAffectedTargets = 5;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
                // SERPENTSHRINE CAVERN END
                // Karazhan start
            case 30951:
                spellInfo->Effects[EFFECT_0].BasePoints = 1;
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_TARGET_ANY;
                break;
            case 24171:
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(6); // 100 yards
                break;
            case 29538:
                spellInfo->ExcludeTargetAuraSpell = 29538;
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_LANDING;
                break;
            case 30019:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 30532:
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(6); // 100 yards
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 30012:
                spellInfo->Category = 0;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_0_5_YARDS);
                break;
            case 37153:
            case 37148:
            case 37152:
            case 37144:
            case 37151:
            case 37146:
                spellInfo->ExcludeTargetAuraSpell = 32260;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_ZERO_CAST_COUNT;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_0_5_YARDS);
                break;
            case 30284:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_0_5_YARDS);
                break;
            case 32260:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_TARGET_ANY;
                break;
            case 37388:
            case 32312:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 37406:
            case 37414:
            case 37413:
            case 37416:
            case 37427:
            case 37432:
            case 37453:
            case 37455:
            case 37459:
            case 37462:
            case 37474:
            case 37471:
            case 37428:
            case 37434:
            case 37456:
            case 37461:
            case 37454:
            case 37463:
            case 37476:
            case 37472:
            case 32247:
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_IGNORE_ARMOR;
                spellInfo->InterruptFlags |= SPELL_INTERRUPT_FLAG_MOVEMENT;
                break;
            case 37498:
            case 37502:
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_IGNORE_ARMOR;
                spellInfo->InterruptFlags |= SPELL_INTERRUPT_FLAG_MOVEMENT;
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_SRC_CASTER;
                spellInfo->Effects[EFFECT_0].TargetB = TARGET_UNIT_SRC_AREA_ENTRY;
                break;
            case 37465:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_DEST_TARGET_ANY;
                spellInfo->Effects[EFFECT_0].TargetB = TARGET_UNIT_DEST_AREA_ENTRY;
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_IGNORE_ARMOR;
                spellInfo->InterruptFlags |= SPELL_INTERRUPT_FLAG_MOVEMENT;
                break;
            case 37469:
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_IGNORE_ARMOR;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_6_YARDS);
                spellInfo->InterruptFlags |= SPELL_INTERRUPT_FLAG_MOVEMENT;
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_DEST_DEST;
                spellInfo->Effects[EFFECT_0].TargetB = TARGET_UNIT_DEST_AREA_ENTRY;
                break;
            case 39350:
            case 39352:
            case 39353:
            case 39354:
            case 39355:
            case 39356:
            case 39357:
            case 39358:
            case 39359:
            case 39360:
            case 39361:
            case 39362:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_TARGET_ANY;
                spellInfo->Effects[EFFECT_0].TargetB = 0;
                break;
            case 39341:
            case 39338:
            case 39342:
            case 39344:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 39395:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 30004:
                spellInfo->MaxAffectedTargets = 3;
                break;
            case 31012:
                spellInfo->InterruptFlags = 0;
                break;
            case 29951:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_DEST_CASTER;
                spellInfo->Effects[EFFECT_1].TargetA = TARGET_DEST_CASTER;
                break;
            case 30835:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 29425:
                spellInfo->Category = 0;
                break;
            case 29991:
                spellInfo->InterruptFlags = 0;
                break;
            case 30852:
                spellInfo->InterruptFlags = 0;
                break;
            case 39095:
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->ExcludeTargetAuraSpell = 39095;
                break;
            case 29832:
                spellInfo->AttributesEx4 |= SPELL_ATTR4_FIXED_DAMAGE;
                break;
                // Karazhan end
                // Hyjal Summit start
            case 31537:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_DEAD;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_5_YARDS);
                break;
            case 31664:
            case 31688:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(6); // 100 yards
                break;
            case 31298:
                spellInfo->MaxAffectedTargets = 3;
                spellInfo->ExcludeTargetAuraSpell = 31298;
                break;
            case 39369:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 38528:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_ONLY_TARGET_PLAYERS;
                break;
            case 31944:
                spellInfo->AttributesEx3 &= ~SPELL_ATTR3_STACK_FOR_DIFF_CASTERS;
                break;
            case 31258:
                spellInfo->InterruptFlags = 0;
                spellInfo->ChannelInterruptFlags = 0;
                break;
                // Hyjal Summit end
                // AQ20
            case 26381:     // Burrow (Used by Hive'Zara Sandstalker)
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_APPLY_AURA;
                spellInfo->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_MOD_STUN;
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_CASTER;
                spellInfo->Effects[EFFECT_0].TargetB = 0;
                break;
            case 19593:     // Egg Explosion
                spellInfo->AttributesEx3 |= SPELL_ATTR3_ONLY_TARGET_PLAYERS;
                break;
            case 25648:     // Sand Trap
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_DEST_DEST;
                break;
            case 25656:     // Sand Trap
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_DEST_DEST;
                spellInfo->Effects[EFFECT_1].TargetA = TARGET_DEST_DEST;
                spellInfo->Effects[EFFECT_2].TargetA = TARGET_DEST_DEST;
                break;
                // End aq20
                // AQ40
            case 25896: // Rejoin Viscidus
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_TARGET_ANY;
                break;
            case 26233: // Wyvern Sting
                spellInfo->Effects[EFFECT_0].BasePoints = 3500;
                break;
            case 26102: // Sand Blast
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_NEGATIVE;
                break;
            case 26615:
                spellInfo->Effects[EFFECT_2].Effect = 0;
                break;
                // End AQ40
                // Gruul
            case 36300:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_DONT_RESET_PERIODIC;
                break;
                // End Gruul
                // The Eye
            case 33031:
                spellInfo->ChannelInterruptFlags &= ~CHANNEL_INTERRUPT_FLAG_INTERRUPT;
                break;
            case 36767:
                spellInfo->MaxAffectedTargets = 3;
                break;
            case 36089: // Netherbeam
            case 36090:
            case 36197:
            case 36196:
            case 36198:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
            case 36805: // Fireball
                spellInfo->InterruptFlags |= SPELL_INTERRUPT_FLAG_INTERRUPT;
                break;
            case 40636: // Bellowing Roar
                spellInfo->InterruptFlags = 0;
                break;
            case 45959: // Astral Storm
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_DEST_TARGET_RADIUS);
                break;
            case 35367: // Dive Bomb
                spellInfo->AttributesEx3 &= ~SPELL_ATTR3_ONLY_TARGET_PLAYERS;
                break;
            case 34946:
                spellInfo->Effects[0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->Effects[0].TargetB = 0;
                break;
                // End The Eye
                // Arcatraz
            case 38807:
            case 38808:
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(6);
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                break;
            case 36852:
            case 36854:
            case 36856:
            case 36857:
            case 36858:
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(6);
                break;
            case 38831:
                spellInfo->AttributesEx4 |= SPELL_ATTR4_CAN_CAST_WHILE_CASTING;
                spellInfo->AttributesEx5 |= SPELL_ATTR5_USABLE_WHILE_STUNNED;
                break;
            case 38830:
                spellInfo->InterruptFlags = 0x0;
                break;
            case 35769:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                break;
                // End Arcatraz
                // Black Temple
            case 40880:
            case 40882:
            case 40883:
            case 40891:
            case 40896:
            case 40897:
                spellInfo->Effects[EFFECT_1].Effect = 0;
                spellInfo->Effects[EFFECT_0].BasePoints = -10;
                spellInfo->StackAmount = 9;
                break;
            case 40869: // Fatal Attraction
                spellInfo->MaxAffectedTargets = 3;
                break;
            case 40520: // Shade Soul Channel
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                break;
            case 40854: // Akama Soul Retrieve
                spellInfo->Speed = 3.f;
                break;
            case 42317:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ALLY);
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 40126: // Molten Punch
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_DEST_DEST;
                break;
            case 39635: // Throw Glaive
            case 39849:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
                break;
            case 41221: // Teleport Maiev
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
            case 41914: // Parasitic Shadowfiend
                spellInfo->AttributesCu |= (SPELL_ATTR0_CU_NEGATIVE | SPELL_ATTR0_CU_DONT_RESET_PERIODIC);
                break;
                // End Black Temple
                // Sunwell Plateau
            case 46394: // Burn
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_DONT_RESET_PERIODIC;
                break;
            case 46609: // Brutallus Intro Stuff
            case 46610:
            case 46637:
            case 46638:
            case 44872:
            case 44843:
            case 44883:
            case 44874:
            case 44844:
            case 44884:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 44866:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_CASTER);
                break;
            case 46019:
                spellInfo->ExcludeCasterAuraSpell = 44867;
                break;
            case 45391: // Summon demonic vapor
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 45769: // Sunwell Radiance
                spellInfo->Attributes |= SPELL_ATTR0_CANT_CANCEL;
                spellInfo->AttributesEx &= ~(SPELL_ATTR1_DONT_DISPLAY_IN_AURA_BAR);
                break;
            case 46041: // Summon Blood Elves Periodic
                spellInfo->AttributesEx5 |= SPELL_ATTR5_START_PERIODIC_AT_APPLY;
                break;
            case 45989: // Summon Void Sentinel Summoner Visual
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 45944: // Dark Fiend
                spellInfo->AttributesEx3 |= SPELL_ATTR3_STACK_FOR_DIFF_CASTERS;
                break;
            case 45910:
                spellInfo->ExcludeTargetAuraSpell = 45839;
                break;
            case 46875:
                spellInfo->Effects[EFFECT_0].MiscValueB = 64;
                break;
            case 45271:
                spellInfo->Effects[EFFECT_2].Effect = SPELL_EFFECT_APPLY_AURA;
                spellInfo->Effects[EFFECT_2].ApplyAuraName = SPELL_AURA_MOD_DECREASE_SPEED;
                spellInfo->Effects[EFFECT_2].BasePoints = -10;
                spellInfo->Effects[EFFECT_2].MiscValue = 0;
                spellInfo->Effects[EFFECT_2].MiscValueB = 0;
                spellInfo->Effects[EFFECT_2].TargetA = TARGET_UNIT_TARGET_ENEMY;
                spellInfo->Effects[EFFECT_2].TargetB = 0;
                break;
            case 45185:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_IGNORE_ARMOR;
                break;
            case 45248:
                spellInfo->Attributes |= SPELL_ATTR0_REQ_AMMO;
                spellInfo->MaxAffectedTargets = 3;
                break;
            case 45726:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
                // End Sunwell Plateau
                // The Nexus
            case 47710: // Summon Telestra Clones
                spellInfo->Effects[EFFECT_1].MiscValue = 2334;
                break;
            case 47711: // Telestra Clone Dies
            case 47712:
            case 47713:
                spellInfo->Attributes = SPELL_ATTR0_CASTABLE_WHILE_DEAD;
                break;
            case 47731: // Critter
                spellInfo->MaxAffectedTargets = 1;
                break;
                // End The Nexus
            case 3436:
            case 7102:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_NEGATIVE;
                break;
            case 57385: // Argent Cannon
            case 57412:
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(6); // 100 yards
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                break;
            case 57542:
            case 57415:
            case 57387:
            case 57414:
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(6); // 100 yards
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 57108: // Fire Shield Wyrmrest Skytalon
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                break;
            case 63026: // Force Cast (HACK: Target shouldn't be changed)
            case 63137: // Force Cast (HACK: Target shouldn't be changed; summon position should be untied from spell destination)
                spellInfo->Effects[0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 53096: // Quetz'lun's Judgment
            case 70743: // AoD Special
            case 70614: // AoD Special - Vegard
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 42436: // Drink! (Brewfest)
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
            case 51798: // Brewfest - Relay Race - Intro - Quest Complete
            case 47134: // Quest Complete
                        //! HACK: This spell break quest complete for alliance and on retail not used °_O
                spellInfo->Effects[EFFECT_0].Effect = 0;
                break;
            case 43883: // Brewfest ram
                spellInfo->AttributesEx5 &= ~SPELL_ATTR5_SINGLE_TARGET_SPELL;
                break;
            case 50313: // Brewfest
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
                spellInfo->Effects[EFFECT_1].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 47340: // Brewfest
                spellInfo->TargetAuraSpell = 47331;
                break;
            case 47333: // Brewfest
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(6); // 100yd
                break;
            case 42393: // Brewfest
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 43561: // Brewfest
                spellInfo->Effects[EFFECT_1].Effect = 0;
                break;
            case 52611: // Summon Skeletons
            case 52612: // Summon Skeletons
            case 45601: // Call of the Carpet
                spellInfo->Effects[EFFECT_0].MiscValueB = 64;
                break;
            case 40244: // Simon Game Visual
            case 40245: // Simon Game Visual
            case 40246: // Simon Game Visual
            case 40247: // Simon Game Visual
            case 42835: // Spout, remove damage effect, only anim is needed
                spellInfo->Effects[EFFECT_0].Effect = 0;
                break;
            case 63665: // Charge (Argent Tournament emote on riders)
            case 51904: // Summon Ghouls On Scarlet Crusade (this should use conditions table, script for this spell needs to be fixed)
            case 2895:  // Wrath of Air Totem rank 1 (Aura)
            case 68933: // Wrath of Air Totem rank 2 (Aura)
            case 29200: // Purify Helboar Meat
            case 93594: // Toxic Catalyst
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                break;
            case 31344: // Howl of Azgalor
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS); // 100yards instead of 50000?!
                break;
            case 42818: // Headless Horseman - Wisp Flight Port
            case 42821: // Headless Horseman - Wisp Flight Missile
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(6); // 100 yards
                break;
            case 36350: // They Must Burn Bomb Aura (self)
                spellInfo->Effects[EFFECT_0].TriggerSpell = 36325; // They Must Burn Bomb Drop (DND)
                break;
            case 49838: // Stop Time
            case 69438: // Sample Satisfaction
            case 69445: // Perfume Spritz
            case 69489: // Chocolate Sample
            case 69563: // Cologne Spritz
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                break;
            case 61407: // Energize Cores
            case 62136: // Energize Cores
            case 54069: // Energize Cores
            case 56251: // Energize Cores
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                break;
            case 50785: // Energize Cores
            case 59372: // Energize Cores
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENEMY);
                break;
                // VIOLET HOLD SPELLS
                //
            case 54258: // Water Globule (Ichoron)
            case 54264: // Water Globule (Ichoron)
            case 54265: // Water Globule (Ichoron)
            case 54266: // Water Globule (Ichoron)
            case 54267: // Water Globule (Ichoron)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_1_YARD);
                break;
            case 57804: // Control Crystal Activation
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_CASTER;
                break;
                // ENDOF VIOLET HOLD
                // UTGARDE KEEP
            case 42669:
            case 42723:
                spellInfo->AttributesEx2 &= ~SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 42772:
            case 59685:
                spellInfo->Attributes |= SPELL_ATTR0_REQ_AMMO;
                break;
                // END OF UTGARDE KEEP
                // UTGARDE PINNACLE
            case 54142:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 47669:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->Effects[EFFECT_0].TargetB = 0;
                break;
                // END OF UTGARDE PINNACLE
                // DRAK'THARON KEEP
            case 49356:
            case 53463:
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(13); // 50000yd
                break;
                // END OF DRAK'THARON KEEP
                // AHN'KAHET
            case 56150:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(6); // 100 yards
                break;
                // END OF AHN'KAHET
                // PIT OF SARON
            case 70521:
                spellInfo->Effects[EFFECT_1].Effect = SPELL_EFFECT_INSTAKILL;
                break;
                // END OF PIT OF SARON
                // TRIAL OF THE CHAMPION
            case 67197:
            case 67292:
                spellInfo->Effects[EFFECT_1].Effect = SPELL_EFFECT_DUMMY;
                break;
                // END OF TRIAL OF THE CHAMPION
                // ULDUAR SPELLS
                //
            case 62580:
            case 62604:
            case 62583:
                //spellInfo->AttributesCu &= ~SPELL_ATTR0_CU_BINARY;
                spellInfo->AttributesEx4 &= ~SPELL_ATTR4_IGNORE_RESISTANCES;
                break;
            case 62346: // Steam Rush
            case 64872: // Steam Rush
            case 67797: // Steam Rush
            case 69502: // Steam Rush
                spellInfo->Speed = 0.0f;
                break;
            case 62355:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_CONE_LINE | SPELL_ATTR0_CU_IGNORE_DEST_FLAG_FOR_MISSILE_SPEED;
                break;
            case 62654:
                spellInfo->Speed = 25;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_CONE_LINE | SPELL_ATTR0_CU_IGNORE_DEST_FLAG_FOR_MISSILE_SPEED;
                break;
            case 61911:
            case 63495:
                spellInfo->InterruptFlags = 0;
                break;
            case 61901:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 62131:
            case 64390:
                spellInfo->AttributesCu1 |= SPELL_ATTR1_CU_USE_EXACT_DISTANCE | SPELL_ATTR1_CU_USE_EFFECT_RADIUS_FOR_CHAIN_TARGET_SELECTION;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_8_YARDS);
                break;
            case 62647:
                spellInfo->Attributes |= SPELL_ATTR0_CANT_CANCEL;
                break;
            case 64465:
                spellInfo->MaxAffectedTargets = 3;
                break;
            case 65076:
            case 65075:
            case 65077:
            case 64482:
                spellInfo->Attributes |= SPELL_ATTR0_CANT_CANCEL;
                break;
            case 63356:
            case 64003:
                spellInfo->AttributesEx4 &= ~SPELL_ATTR4_CAN_CAST_WHILE_CASTING;
                break;
            case 63992:
            case 63989:
            case 63997:
            case 63998:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_DO_NOT_RESET_COMBAT;
                break;
            case 62320:
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_APPLY_AREA_AURA_FRIEND;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_STACK_FOR_DIFF_CASTERS;
                break;
            case 63808:
                spellInfo->ChannelInterruptFlags = 0;
                break;
            case 26662: // Berserk
            case 62776: // Tympanic Tantrum
            case 64570: // Flame Suppressant
            case 65192: // Flame Suppressant
            case 64443: // Big Bang
            case 64584: // Big Bang
                spellInfo->Category = 0;
                break;
            case 62598:
            case 62937:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_DONE_BONUS;
                break;
            case 64139:
            case 64143:
            case 64158:
                spellInfo->AttributesEx2 &= ~SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 65269:
                spellInfo->AuraInterruptFlags = 0;
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 62466: // Lightning Charge
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_CONE_60;
            break;
            case 62823:
                spellInfo->AttributesEx2 &= ~SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 63513:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_TARGET_ANY);
                break;
            case 61900:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_ONLY_TARGET_PLAYERS;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_500_YARDS);
                break;
            case 62576:
            case 62602:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_TARGET_LEFT);
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_DEST_TARGET_LEFT);
                break;
            case 64132:
                spellInfo->ExcludeTargetAuraSpell = 63988;
                break;
            case 65044:
            case 65045:
                spellInfo->Effects[EFFECT_1].Effect = 0;
                break;
            case 61869: // Overload
            case 63481:
                spellInfo->Category = 0;
                spellInfo->ChannelInterruptFlags = 0;
                break;
            case 62968:
                spellInfo->Effects[EFFECT_1].Effect = 0;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                break;
            case 65761:
                spellInfo->Effects[EFFECT_1].Effect = 0;
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                break;
                break;
            case 62713:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                break;
            case 64660:
                spellInfo->AttributesEx4 &= ~SPELL_ATTR4_CAN_CAST_WHILE_CASTING;
                break;
            case 62997:
            case 64529:
                spellInfo->Category = 0;
                spellInfo->InterruptFlags = 0;
                spellInfo->ChannelInterruptFlags = 0;
                break;
            case 63795:
            case 63802:
            case 63803:
            case 63804:
            case 63891:
                spellInfo->AttributesEx |= SPELL_ATTR1_CANT_BE_REFLECTED;
                break;
            case 63138:
            case 63747:
            case 63134:
            case 63745:
            case 63147:
            case 63744:
                spellInfo->AttributesEx |= SPELL_ATTR1_CANT_BE_REFLECTED | SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT | SPELL_ATTR3_NO_INITIAL_AGGRO;
                break;
            case 63830:
                spellInfo->AttributesEx |= SPELL_ATTR1_CANT_BE_REFLECTED;
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 62266:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 63713:
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->Category = 0;
                break;
            case 62376:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_SCENARIO_SPELL;
                spellInfo->ExcludeTargetAuraSpell = 1033113;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_1_YARD);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_1_YARD);
                spellInfo->Effects[EFFECT_2].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_1_YARD);
                break;
            case 63847:
            case 62400:
                spellInfo->ExcludeTargetAuraSpell = 1033113;
                break;
            case 62363:
                spellInfo->Effects[EFFECT_1].Effect = 0;
                break;
            case 64639:
            case 64652:
                spellInfo->Speed = 3.5f;
                break;
            case 64542:
                spellInfo->Category = 0;
                break;
            case 63297:
            case 64042:
                spellInfo->AttributesEx2 &= ~SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 62521:
            case 62524:
            case 62525:
                spellInfo->Attributes |= SPELL_ATTR0_CASTABLE_WHILE_DEAD;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_DEAD;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT | SPELL_ATTR3_DEATH_PERSISTENT;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
            case 61884:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 62306:
            case 62490:
            case 62634:
            case 62358:
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(13); // 50000yd
                break;
            case 62479:
            case 62482:
            case 63605:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE;
                break;
            case 67372:
            case 67387:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE;
                break;
            case 64414:
                spellInfo->AttributesEx4 &= ~SPELL_ATTR4_CAN_CAST_WHILE_CASTING;
                break;
            case 64449:
                spellInfo->InterruptFlags = 0;
                spellInfo->ChannelInterruptFlags = 0;
                break;
            case 62042:
                spellInfo->Attributes |= SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_ONLY_TARGET_PLAYERS;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 61876:
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(32); // 6 seconds
                break;
            case 63317:
            case 64021:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->InterruptFlags = 0;
                spellInfo->Category = 0;
                break;
            case 62578:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                break;
            case 62976:
            case 63238:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                break;
            case 62186:
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(31); // 8 seconds
                break;
            case 62016:
            case 62017:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 64909:
                spellInfo->AttributesEx6 |= SPELL_ATTR6_IGNORE_CASTER_AURAS;
                spellInfo->AttributesEx5 |= SPELL_ATTR5_USABLE_WHILE_STUNNED;
                break;
            case 62057:
            case 62058:
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_DUMMY;
                break;
            case 62411:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_10_YARDS);
                break;
            case 63524:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_FORCECAST_TARGET_AS_ORIGINAL_CASTER;
                break;
            case 62505:
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(23); // 90 seconds
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
            case 62496:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_FORCECAST_TARGET_AS_ORIGINAL_CASTER;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE;
                break;
            case 62309: // Gear Scaling aura's (vehicle buff)
            case 62455:
            case 65030:
            case 65031:
            case 65266:
            case 65635:
            case 65636:
            case 66666:
            case 66667:
            case 66668:
            case 73917:
            case 87852:
            case 91401:
            case 91405:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 62705:
                spellInfo->ExcludeTargetAuraSpell = 62705;
                break;
            case 62947:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_DEST_DEST_RADIUS);
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(21);
                break;
            case 62907:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(21);
                break;
            case 62488:
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
            case 62292:
                spellInfo->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_PERIODIC_TRIGGER_SPELL;
                break;
            case 62374: // Pursued (Flame Leviathan)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_500_YARDS);   // 50000yd
                break;
            case 63342: // Focused Eyebeam Summon Trigger (Kologarn)
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_FORCECAST_TARGET_AS_ORIGINAL_CASTER;
                spellInfo->ExcludeTargetAuraSpell = 1032930;
                break;
            case 63783:
            case 63982:
                spellInfo->ExcludeTargetAuraSpell = 1032930;
                break;
            case 63629:
            case 63979:
                spellInfo->AttributesEx4 |= SPELL_ATTR4_FIXED_DAMAGE;
                break;
            case 62532:
                spellInfo->InterruptFlags = 0;
                break;
            case 62716: // Growth of Nature (Freya)
            case 65584: // Growth of Nature (Freya)
                spellInfo->AttributesEx3 |= SPELL_ATTR3_STACK_FOR_DIFF_CASTERS;
                break;
            case 63018: // Searing Light (XT-002)
            case 65121: // Searing Light (25m) (XT-002)
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->Category = 0;
                break;
            case 63024: // Gravity Bomb (XT-002)
            case 64234: // Gravity Bomb (25m) (XT-002)
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 64688: // Sonic Screech
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_SHARE_DAMAGE;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_IGNORE_ARMOR;
                break;
            case 62834: // Boom (XT-002)
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_SCHOOL_DAMAGE;
                spellInfo->Effects[EFFECT_0].BasePoints = 15500;
                break;
            case 61920:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_STACK_FOR_DIFF_CASTERS;
                break;
            case 61902:
            {
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_FORCECAST_TARGET_AS_ORIGINAL_CASTER | SPELL_ATTR0_CU_STACK_FOR_DIFF_CASTERS;
            }
            break;
            case 62166:
            case 63981:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_FORCECAST_TARGET_AS_ORIGINAL_CASTER;
                break;
            case 63628:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT | SPELL_ATTR3_NO_INITIAL_AGGRO;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES | SPELL_ATTR4_UNK4;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
            case 64386: // Terrifying Screech (Auriaya)
                spellInfo->SchoolMask = SPELL_SCHOOL_MASK_MAGIC;
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(28); // 5 seconds, wrong DBC data?
                break;
            case 64389: // Sentinel Blast (Auriaya)
            case 64678: // Sentinel Blast (Auriaya)
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(28); // 5 seconds, wrong DBC data?
                break;
            case 64381:
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                spellInfo->AttributesEx3 |= SPELL_ATTR3_STACK_FOR_DIFF_CASTERS;
                break;
            case 64321: // Potent Pheromones (Freya)
                        // spell should dispel area aura, but doesn't have the attribute
                        // may be db data bug, or blizz may keep reapplying area auras every update with checking immunity
                        // that will be clear if we get more spells with problem like this
                spellInfo->AttributesEx |= SPELL_ATTR1_DISPEL_AURAS_ON_IMMUNITY;
                break;
            case 62275:
            case 62929:
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_FORCECAST_TARGET_AS_ORIGINAL_CASTER;
                break;
            case 62439:
                spellInfo->Category = 0;
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->ExcludeTargetAuraSpell = 62283;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_FORCECAST_TARGET_AS_ORIGINAL_CASTER;
                break;
            case 62862:
                spellInfo->Category = 0;
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->ExcludeTargetAuraSpell = 62861;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_FORCECAST_TARGET_AS_ORIGINAL_CASTER;
                break;
            case 62252:
                spellInfo->Effects[EFFECT_0].BasePoints = -5;
                spellInfo->Effects[EFFECT_1].BasePoints = -5;
                spellInfo->Effects[EFFECT_2].BasePoints = -5;
                spellInfo->Effects[EFFECT_0].MiscValue = -5;
                spellInfo->Effects[EFFECT_1].MiscValue = -5;
                spellInfo->Effects[EFFECT_2].MiscValue = -5;
                break;
            case 64444:
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(74); // 30yd
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(18); // 20 seconds
                break;
            case 63414: // Spinning Up (Mimiron)
                spellInfo->ChannelInterruptFlags = 0;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
            case 63293:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_CONE_LINE;
                break;
            case 63036: // Rocket Strike (Mimiron)
                spellInfo->Speed = 0;
                break;
            case 64668: // Magnetic Field (Mimiron)
                spellInfo->Mechanic = MECHANIC_NONE;
                break;
            case 64567:
                spellInfo->MaxAffectedTargets = 3;
                break;
            case 61990:
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                break;
            case 62878:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES | SPELL_ATTR4_UNK4;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
            case 63499:
                spellInfo->TargetAuraSpell = 62469;
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 62476:
                spellInfo->MaxAffectedTargets = 3;
                break;
            case 62477:
                spellInfo->MaxAffectedTargets = 4;
                break;
            case 61968:
                spellInfo->Category = 0;
                break;
            case 64468: // Empowering Shadows (Yogg-Saron)
            case 64486: // Empowering Shadows (Yogg-Saron)
                spellInfo->MaxAffectedTargets = 3;  // same for both modes?
                break;
            case 64599:
            case 64607:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 62293: // Cosmic Smash (Algalon the Observer)
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_DEST_CASTER);
                break;
            case 62311: // Cosmic Smash (Algalon the Observer)
            case 64596: // Cosmic Smash (Algalon the Observer)
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(6);  // 100yd
                break;
            case 64014: // Expedition Base Camp Teleport
            case 64024: // Conservatory Teleport
            case 64025: // Halls of Invention Teleport
            case 64028: // Colossal Forge Teleport
            case 64029: // Shattered Walkway Teleport
            case 64030: // Antechamber Teleport
            case 64031: // Scrapyard Teleport
            case 64032: // Formation Grounds Teleport
            case 65042: // Prison of Yogg-Saron Teleport
                spellInfo->Effects[0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 62794:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                break;
            case 62791:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 62038:
                spellInfo->Effects[0].Effect = SPELL_EFFECT_APPLY_AURA;
                spellInfo->Effects[0].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENEMY);
                spellInfo->Attributes |= SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 62039:
            case 62188:
                spellInfo->Attributes |= SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_IGNORE_CASTER_AURAS;
                break;
            case 64767:
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                break;
                // Buffs
            case 62775:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_IGNORE_ARMOR;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_ONLY_TARGET_PLAYERS;
            break;
            case 62623: // Sunbeam
                spellInfo->InterruptFlags = 0;
            break;
            case 62872: // Sunbeam
                spellInfo->InterruptFlags = 0;
                break;
            case 62549: // Scorch (ground effect)
                spellInfo->ExcludeTargetAuraSpell = 62717;
            break;
            case 63475: // Scorch (ground effect)
                spellInfo->ExcludeTargetAuraSpell = 62717;
            break;
            case 63473: // Scorch
                spellInfo->AttributesEx5 &= ~SPELL_ATTR5_DONT_TURN_DURING_CAST;
                spellInfo->AttributesCu &= ~SPELL_ATTR0_CU_DISABLE_TURN;
                spellInfo->ExcludeTargetAuraSpell = 62717;
            break;
            case 62553: // Scorch
                spellInfo->AttributesEx5 &= ~SPELL_ATTR5_DONT_TURN_DURING_CAST;
                spellInfo->AttributesCu &= ~SPELL_ATTR0_CU_DISABLE_TURN;
                spellInfo->ExcludeTargetAuraSpell = 62717;
            break;
            case 63881: // Malady of the Mind
                    spellInfo->MaxAffectedTargets = 1;
                break;
                // ENDOF ULDUAR SPELLS
                //
                // TRIAL OF THE CRUSADER SPELLS
                //
            case 67382:
                spellInfo->Effects[0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                break;
            case 66181:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_DEAD;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT | SPELL_ATTR3_DEATH_PERSISTENT;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
            case 65684: case 67176: case 67177: case 67178:
            case 65827: case 67179: case 67180: case 67181:
            case 65724: case 67213: case 67214: case 67215:
            case 65686: case 67222: case 67223: case 67224:
            case 65811: case 67511: case 67512: case 67513:
            case 65748: case 67216: case 67217: case 67218:
            case 65950: case 67296: case 67297: case 67298:
            case 66001: case 67281: case 67282: case 67283:
            case 67590: case 67602: case 67603: case 67604:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 66313:
            case 66317:
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CASTABLE_WHILE_ON_VEHICLE;
                break;
            case 66258: // Infernal Eruption (10N)
            case 67901: // Infernal Eruption (25N)
                        // increase duration from 15 to 18 seconds because caster is already
                        // unsummoned when spell missile hits the ground so nothing happen in result
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(85);
                break;
            case 66408:
            case 66407:
                spellInfo->Effects[0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_VEHICLE);
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                break;
            case 66406:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 65919:
                spellInfo->ExcludeTargetAuraSpell = 66193;
                break;
            case 67858:
                spellInfo->ExcludeTargetAuraSpell = 67855;
                break;
            case 67859:
                spellInfo->ExcludeTargetAuraSpell = 67856;
                break;
            case 67860:
                spellInfo->ExcludeTargetAuraSpell = 67857;
                break;
            case 68497:
                spellInfo->Effects[EFFECT_0].TargetB = TARGET_UNIT_SRC_AREA_ENTRY;
                break;
            case 66314:
            case 66312:
                spellInfo->MaxAffectedTargets = 1;
                break;
                // ENDOF TRIAL OF THE CRUSADER SPELLS
                //
                // HALLS OF REFLECTION SPELLS
                //
            case 72435: // Defiling Horror
            case 72452: // Defiling Horror
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_60_YARDS); // 60yd
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_60_YARDS); // 60yd
                break;
            case 72830: // Achievement Check
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd
                break;
            case 72900: // Start Halls of Reflection Quest AE
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd
                break;
            case 70013: // Quel'Delar's Compulsion
                spellInfo->AttributesEx3 |= SPELL_ATTR3_DEATH_PERSISTENT;
                break;
            case 72342: // Hallucination
                spellInfo->Effects[EFFECT_0].MiscValueB = 64;
                break;
                // ENDOF HALLS OF REFLECTION SPELLS
                //
                // ICECROWN CITADEL SPELLS
                //
            case 69537:
            case 69552:
            case 69611:
            case 69750:
            case 69760:
            case 69558:
                spellInfo->Attributes |= SPELL_ATTR0_CANT_CANCEL;
                break;
            case 70338:
            case 73785:
            case 73786:
            case 73787:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_8_YARDS);
                break;
            case 70175:
            case 69402:
            case 69400:
            case 70173:
                spellInfo->AttributesEx4 |= SPELL_ATTR4_FIXED_DAMAGE;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_DONE_BONUS;
                break;
            case 69839:
                spellInfo->InterruptFlags = 0;
                break;
            case 72745:
            case 72746:
            case 72747:
            case 72748:
                spellInfo->AttributesEx4 |= SPELL_ATTR4_FIXED_DAMAGE;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_DONE_BONUS;
                break;
            case 70949:
            case 70879:
            case 71525:
            case 71530:
            case 71531:
            case 70867:
            case 71473:
            case 71532:
            case 71533:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 69195:
            case 71219:
            case 73031:
            case 73032:
                spellInfo->InterruptFlags = 0;
                break;
            case 70341:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                break;
            case 71279:
            case 72459:
            case 72621:
            case 72622:
            case 71278:
            case 72460:
            case 72619:
            case 72620:
                spellInfo->ExcludeTargetAuraSpell = 46598;
                break;
            case 71077:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_CASTER_BACK);
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_DEST_CASTER_BACK);
                break;
            case 69127: // Chill of the Throne6
            case 73828: // Strength of Wrynn
            case 73822: // Hellscream's Warsong
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 70923:
            case 70924:
            case 73015:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 70308:
                spellInfo->Attributes |= SPELL_ATTR0_CANT_CANCEL;
                break;
            case 70402:
            case 72511:
            case 72512:
            case 72513:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_NEGATIVE;
                break;
            case 69705:
                spellInfo->InterruptFlags = 0;
                spellInfo->ChannelInterruptFlags = 0;
                break;
            case 70174:
            case 69399:
            case 70172:
            case 69401:
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(13); // 50000yd
                break;
            case 71204:
                spellInfo->Attributes |= SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                break;
            case 70122:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_INGORE_HITBOX_SIZE;
                break;
            case 71822:
                spellInfo->AttributesCu &= ~SPELL_ATTR0_CU_DISABLE_TURN;
                spellInfo->AttributesEx5 &= ~SPELL_ATTR5_DONT_TURN_DURING_CAST;
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 72089:
            case 69057:
            case 72088:
            case 70826:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50_YARDS);
                break;
            case 71772:
                spellInfo->AttributesEx3 &= ~SPELL_ATTR3_ONLY_TARGET_PLAYERS;
                spellInfo->ExplicitTargetMask = TARGET_FLAG_UNIT;
                spellInfo->InterruptFlags = 0;
                break;
            case 70117:
                spellInfo->Category = 0;
                break;
            case 70127:
            case 72528:
            case 72529:
            case 72530:
                spellInfo->Effects[EFFECT_1].Effect = 0;
                break;
            case 70157:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 70126:
                spellInfo->Category = 0;
                break;
            case 70781: // Light's Hammer Teleport
            case 70856: // Oratory of the Damned Teleport
            case 70857: // Rampart of Skulls Teleport
            case 70858: // Deathbringer's Rise Teleport
            case 70859: // Upper Spire Teleport
            case 70860: // Frozen Throne Teleport
            case 70861: // Sindragosa's Lair Teleport
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 69146:
            case 70823:
            case 70824:
            case 70825:
                spellInfo->AttributesEx5 |= SPELL_ATTR5_START_PERIODIC_AT_APPLY;
                break;
            case 69065:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 69055: // Bone Slice (Lord Marrowgar)
            case 70814: // Bone Slice (Lord Marrowgar)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_5_YARDS); // 5yd
                break;
            case 69075: // Bone Storm (Lord Marrowgar)
            case 70834: // Bone Storm (Lord Marrowgar)
            case 70835: // Bone Storm (Lord Marrowgar)
            case 70836: // Bone Storm (Lord Marrowgar)
            case 72864: // Death Plague (Rotting Frost Giant)
            case 71160: // Plague Stench (Stinky)
            case 71161: // Plague Stench (Stinky)
            case 71123: // Decimate (Stinky & Precious)
                spellInfo->AttributesEx4 |= SPELL_ATTR4_FIXED_DAMAGE;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS); // 100yd
                break;
            case 69076: // Bone Storm(Lord Marrowgar)
                spellInfo->ChannelInterruptFlags = 0;
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(21);
                break;
            case 70897: // Dark Martyrdom(Lady Deathwhisper)
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_DEAD;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT | SPELL_ATTR3_DEATH_PERSISTENT;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
            case 71169: // Shadow's Fate
                spellInfo->AttributesEx3 |= SPELL_ATTR3_STACK_FOR_DIFF_CASTERS;
                break;
            case 72347: // Lock Players and Tap Chest
                spellInfo->AttributesEx3 &= ~SPELL_ATTR3_NO_INITIAL_AGGRO;
                break;
            case 69487: // Overheat
                spellInfo->Category = 0;
                spellInfo->AttributesEx5 |= SPELL_ATTR5_START_PERIODIC_AT_APPLY;
                break;
            case 73843: // Award Reputation - Boss Kill
            case 73844: // Award Reputation - Boss Kill
            case 73845: // Award Reputation - Boss Kill
            case 73846: // Award Reputation - Boss Kill
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd
                break;
            case 72378: // Blood Nova (Deathbringer Saurfang)
            case 73058: // Blood Nova (Deathbringer Saurfang)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS);
                break;
            case 72769: // Scent of Blood (Deathbringer Saurfang)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS);
                // no break
            case 72771: // Scent of Blood (Deathbringer Saurfang)
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS);
                break;
            case 72723: // Resistant Skin (Deathbringer Saurfang adds)
                        // this spell initially granted Shadow damage immunity, however it was removed but the data was left in client
                spellInfo->Effects[EFFECT_2].Effect = 0;
                break;
            case 70460: // Coldflame Jets (Traps after Saurfang)
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(1); // 10 seconds
                break;
            case 72832:
            case 72833:
            case 70672:
            case 72455:
            case 70447:
            case 72837:
            case 72838:
            case 72836:
                spellInfo->InterruptFlags = 0;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                spellInfo->ExcludeTargetAuraSpell = 0;
                spellInfo->PreventionType = SPELL_PREVENTION_TYPE_NONE;
                break;
            case 69789:
            case 71215:
            case 71587:
            case 71588:
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                break;
            case 69798:
            case 69796:
            case 69782:
            case 69801:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_30_YARDS);
                break;
            case 69508:
                spellInfo->InterruptFlags = 0;
                spellInfo->ChannelInterruptFlags = 0;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_DISABLE_TURN;
                break;
            case 70539:
            case 72457:
            case 72875:
            case 72876:
                spellInfo->Attributes &= ~SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                spellInfo->AttributesEx3 &= ~SPELL_ATTR3_IGNORE_HIT_RESULT;
                break;
            case 72299:
            case 72298:
            case 72296:
                spellInfo->ExcludeTargetAuraSpell = 0;
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 71159: // Awaken Plagued Zombies
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(21);
                break;
            case 70530: // Volatile Ooze Beam Protection (Professor Putricide)
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_APPLY_AURA; // for an unknown reason this was SPELL_EFFECT_APPLY_AREA_AURA_RAID
                break;
                // THIS IS HERE BECAUSE COOLDOWN ON CREATURE PROCS IS NOT IMPLEMENTED
            case 71604: // Mutated Strength (Professor Putricide)
            case 72673: // Mutated Strength (Professor Putricide)
            case 72674: // Mutated Strength (Professor Putricide)
            case 72675: // Mutated Strength (Professor Putricide)
                spellInfo->Effects[EFFECT_1].Effect = 0;
                break;
            case 72454: // Mutated Plague (Professor Putricide)
            case 72464: // Mutated Plague (Professor Putricide)
            case 72506: // Mutated Plague (Professor Putricide)
            case 72507: // Mutated Plague (Professor Putricide)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd
                break;
            case 70911: // Unbound Plague (Professor Putricide) (needs target selection script)
            case 72854: // Unbound Plague (Professor Putricide) (needs target selection script)
            case 72855: // Unbound Plague (Professor Putricide) (needs target selection script)
            case 72856: // Unbound Plague (Professor Putricide) (needs target selection script)
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
                break;
            case 71518: // Unholy Infusion Quest Credit (Professor Putricide)
            case 72934: // Blood Infusion Quest Credit (Blood-Queen Lana'thel)
            case 72289: // Frost Infusion Quest Credit (Sindragosa)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // another missing radius
                break;
            case 71708: // Empowered Flare (Blood Prince Council)
            case 72785: // Empowered Flare (Blood Prince Council)
            case 72786: // Empowered Flare (Blood Prince Council)
            case 72787: // Empowered Flare (Blood Prince Council)
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_DONE_BONUS;
                break;
            case 71266: // Swarming Shadows
            case 72890: // Swarming Shadows
                spellInfo->AreaGroupId = 0; // originally, these require area 4522, which is... outside of Icecrown Citadel
                break;
            case 70602: // Corruption
            case 48278: // Paralyze
                spellInfo->AttributesEx3 |= SPELL_ATTR3_STACK_FOR_DIFF_CASTERS;
                break;
            case 70715: // Column of Frost (visual marker)
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(32); // 6 seconds (missing)
                break;
            case 71085: // Mana Void (periodic aura)
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(9); // 30 seconds (missing)
                break;
            case 72015: // Frostbolt Volley (only heroic)
            case 72016: // Frostbolt Volley (only heroic)
                spellInfo->Effects[EFFECT_2].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_40_YARDS);
                break;
            case 70936: // Summon Suppressor (needs target selection script)
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
                break;
            case 71189:
                spellInfo->InterruptFlags = 0;
                break;
            case 69325:
            case 71730:
                spellInfo->ChannelInterruptFlags = 0;
                break;
            case 72706: // Achievement Check (Valithria Dreamwalker)
            case 71357: // Order Whelp
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS);   // 200yd
                break;
            case 70598: // Sindragosa's Fury
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
                break;
            case 69846: // Frost Bomb
                spellInfo->Speed = 0.0f;    // This spell's summon happens instantly
                break;
            case 71614: // Ice Lock
                spellInfo->Mechanic = MECHANIC_STUN;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
            case 72762: // Defile
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(559); // 53 seconds
                break;
            case 72743: // Defile
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(22); // 45 seconds
                break;
            case 72754: // Defile
            case 73708: // Defile
            case 73709: // Defile
            case 73710: // Defile
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd
                break;
            case 72756:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_STACK_FOR_DIFF_CASTERS;
                break;
            case 69030: // Val'kyr Target Search
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd
                break;
            case 69198: // Raging Spirit Visual
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(13); // 50000yd
                break;
            case 68980: // Harvest Soul
            case 74325:
            case 74326:
            case 74327:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_FORCECAST_TARGET_AS_ORIGINAL_CASTER;
                break;
            case 73654: // Harvest Souls
            case 74295: // Harvest Souls
            case 74296: // Harvest Souls
            case 74297: // Harvest Souls
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_FORCECAST_TARGET_AS_ORIGINAL_CASTER;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd
                spellInfo->Effects[EFFECT_2].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd
                break;
            case 73655: // Harvest Soul
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_DONE_BONUS;
                break;
            case 73540: // Summon Shadow Trap
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(23); // 90 seconds
                break;
            case 73530: // Shadow Trap (visual)
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(28); // 5 seconds
                break;
            case 73529: // Shadow Trap
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_10_YARDS); // 10yd
                break;
            case 74282: // Shadow Trap (searcher)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_6_YARDS);
                break;
            case 72595: // Restore Soul
            case 73650: // Restore Soul
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd
                break;
            case 74086: // Destroy Soul
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd
                break;
            case 74302: // Summon Spirit Bomb
            case 74342: // Summon Spirit Bomb
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 74341: // Summon Spirit Bomb
            case 74343: // Summon Spirit Bomb
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd
                spellInfo->MaxAffectedTargets = 3;
                break;
            case 73579: // Summon Spirit Bomb
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_25_YARDS); // 25yd
                break;
            case 72350: // Fury of Frostmourne
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
            case 75127: // Kill Frostmourne Players
            case 72351: // Fury of Frostmourne
            case 72431: // Jump (removes Fury of Frostmourne debuff)
            case 72429: // Mass Resurrection
            case 73159: // Play Movie
            case 73582: // Trigger Vile Spirit (Inside, Heroic)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd
                break;
            case 72376: // Raise Dead
                spellInfo->MaxAffectedTargets = 3;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd
                break;
            case 71809: // Jump
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(3); // 20yd
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_25_YARDS); // 25yd
                break;
            case 72405: // Broken Frostmourne
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd
                break;
            case 69409: // Soul Reaper
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_SCHOOL_DAMAGE;
                spellInfo->Effects[EFFECT_0].BasePoints = 50000;
                break;
            case 73797: // Soul Reaper
            case 73798: // Soul Reaper
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_SCHOOL_DAMAGE;
                spellInfo->Effects[EFFECT_0].BasePoints = 60000;
                break;
            case 73799: // Soul Reaper
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_SCHOOL_DAMAGE;
                spellInfo->Effects[EFFECT_0].BasePoints = 70000;
                break;
            case 70299:
                spellInfo->Effects[EFFECT_0].TriggerSpell = 0;
                break;
            case 71302:
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(23); // 90 Seconds
                break;
            case 70461:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 72385:
            case 72441:
            case 72442:
            case 72443:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS);
                break;
                // ENDOF ICECROWN CITADEL SPELLS
                //
                // RUBY SANCTUM SPELLS
                //
            case 74525:
            case 74526:
            case 74527:
            case 74528:
            case 74806:
            case 75954:
            case 75955:
            case 75956:
                spellInfo->InterruptFlags = 0;
                break;
            case 75886:
            case 75887:
                spellInfo->AttributesEx |= SPELL_ATTR1_CANT_TARGET_SELF;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_FORCECAST_TARGET_AS_ORIGINAL_CASTER;
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                spellInfo->Effects[EFFECT_1].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENTRY);
                break;
            case 75888: // Awaken Flames
            case 75889: // Awaken Flames
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                spellInfo->Effects[EFFECT_0].TargetB = 0;
                spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                spellInfo->Effects[EFFECT_1].TargetB = 0;
                spellInfo->Effects[EFFECT_2].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
                spellInfo->Effects[EFFECT_2].TargetB = 0;
                break;
            case 75125:
                spellInfo->Category = 0;
                break;
            case 74384:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_30_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_30_YARDS);
                break;
            case 74505:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_10_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_10_YARDS);
                break;
            case 74799: // Soul Consumption
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_12_YARDS);
                break;
            case 74769: // Twilight Cutter
            case 77844: // Twilight Cutter
            case 77845: // Twilight Cutter
            case 77846: // Twilight Cutter
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS); // 100yd
                break;
            case 75509: // Twilight Mending
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_INVISIBLE;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
                // ENDOF RUBY SANCTUM SPELLS
                //
                // OS start
            case 57835:
            case 58766:
                spellInfo->AttributesEx &= ~(SPELL_ATTR1_CHANNELED_1 | SPELL_ATTR1_CHANNELED_2);
                break;
            case 57948:
            case 58853:
                spellInfo->Effects[EFFECT_1].TargetA = TARGET_UNIT_CASTER;
                spellInfo->Effects[EFFECT_1].TargetB = 0;
                spellInfo->AttributesEx &= ~(SPELL_ATTR1_CHANNELED_1 | SPELL_ATTR1_CHANNELED_2);
                break;
            case 57578:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 57935:
            case 58835:
                spellInfo->ProcCharges = 0;
                spellInfo->ExcludeTargetAuraSpell = 57620;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_TRIGGERED_CAN_TRIGGER_PROC;
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 60430:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_16_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_16_YARDS);
                spellInfo->Effects[EFFECT_2].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_16_YARDS);
                break;
            case 57491: // Flame Tsunami damage buff
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_16_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_16_YARDS);
                spellInfo->Effects[EFFECT_2].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_16_YARDS);
            break;
            // OS end
            // Naxxramas start
            case 29212:
            case 54814:
                spellInfo->Category = 0;
                break;
            case 28864:
            case 29105:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_DEAD;
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_DEST_TARGET_ANY;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_10_YARDS);
                break;
            case 28111:
            case 28096:
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(21);
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 28099:
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                break;
            case 55550:
                spellInfo->Attributes |= SPELL_ATTR0_REQ_AMMO;
                break;
            case 29125:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_SRC_CASTER;
                spellInfo->Effects[EFFECT_0].TargetB = TARGET_UNIT_SRC_AREA_ENTRY;
                break;
            case 27931:
            case 27915:
            case 27937:
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS);
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_SRC_CASTER;
                spellInfo->Effects[EFFECT_0].TargetB = TARGET_UNIT_SRC_AREA_ENTRY;
                break;
            case 28444:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 55604:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_STACK_FOR_DIFF_CASTERS;
                break;
            case 28524:
                spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DB);
                break;
            case 29318:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 28560:
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_ONLY_TARGET_PLAYERS;
                break;
            case 28239:
                spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(12); // 5 yards
                break;
            case 29213: // Curse of the Plaguebringer - Noth
                spellInfo->MaxAffectedTargets = 10;
                break;
            case 28059:
            case 29659:
            case 28084:
            case 29660:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 54835: // Curse of the Plaguebringer - Noth (H)
                spellInfo->MaxAffectedTargets = 10;
                break;
            case 29317:
                spellInfo->InterruptFlags = 0;
                break;
            case 55479:
                spellInfo->ExcludeTargetAuraSpell = 55479;
                spellInfo->MaxAffectedTargets = 1;
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_NEARBY_ENTRY;
                spellInfo->Effects[EFFECT_0].TargetB = 0;
                break;
            case 28522:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_DEAD;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT | SPELL_ATTR3_DEATH_PERSISTENT;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_TELEPORTED | AURA_INTERRUPT_FLAG_LOGOUT;
                break;
            case 28526:
                spellInfo->SchoolMask = SPELL_SCHOOL_MASK_NORMAL;
                break;
            case 54097:
                spellInfo->Attributes &= ~SPELL_ATTR0_CASTABLE_WHILE_DEAD;
                break;
            case 28785:
            case 54021:
                spellInfo->Category = 0;
                spellInfo->InterruptFlags = 0;
                break;
            case 28542: // Life Drain - Sapphiron
                spellInfo->MaxAffectedTargets = 3;
            break;
            case 55665: // Life Drain - Sapphiron (H)
                spellInfo->MaxAffectedTargets = 5;
            break;
            case 29214: // Wrath of the Plaguebringer

                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ALLY);
                spellInfo->Effects[EFFECT_1].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ALLY);
            break;
            case 54836:
                spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ALLY);
                spellInfo->Effects[EFFECT_1].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ALLY);
            break;
            case 28794: // Rain of Fire custom buff (Faerlina 10)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_8_YARDS);
            break;
            case 54099: // Rain of Fire custom buff (Faerlina 25)
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_8_YARDS);
            break;
            case 28796: // Poison Bolt Volly - Faerlina
                spellInfo->MaxAffectedTargets = 5;
            break;
            case 54098: // Poison Bolt Volly - Faerlina (H)
                spellInfo->MaxAffectedTargets = 10;
            break;
            // Naxxramas end
            // EYE OF ETERNITY SPELLS
            // All spells below work even without these changes. The LOS attribute is due to problem
            // from collision between maps & gos with active destroyed state.
            case 56505: // Surge of Power
            case 57473: // Arcane Storm bonus explicit visual spell
            case 56091: // Flame Spike (Wyrmrest Skytalon)
            case 56092: // Engulf in Flames (Wyrmrest Skytalon)
            case 57090: // Revivify (Wyrmrest Skytalon)
            case 57143: // Life Burst (Wyrmrest Skytalon)
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 55853:
            case 56263:
                spellInfo->AttributesEx3 |= SPELL_ATTR3_STACK_FOR_DIFF_CASTERS;
                break;
                // This would never crit on retail and it has attribute for SPELL_ATTR3_NO_DONE_BONUS because is handled from player,
                // until someone figures how to make scions not critting without hack and without making them main casters this should stay here.
            case 63934: // Arcane Barrage (cast by players and NONMELEEDAMAGELOG with caster Scion of Eternity (original caster)).
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
                break;
            case 56397:
                spellInfo->ExcludeTargetAuraSpell = 63934;
                break;
            case 57431: // Summon Static Field
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(9); // 30 seconds
                break;
            case 73040:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_DO_NOT_RESET_COMBAT;
                break;
            case 56142:
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(21);
                break;
            case 56438:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_STACK_FOR_DIFF_CASTERS;
                break;
            case 60936:
                spellInfo->MaxAffectedTargets = 3;
            break;
            // ENDOF EYE OF ETERNITY SPELLS
            //
            // OCULUS SPELLS
            // The spells below are here because their effect 1 is giving warning due to
            // triggered spell not found in any dbc and is missing from encounter source* of data.
            // Even judged as clientside these spells can't be guessed for* now.
            case 49462: // Call Ruby Drake
            case 49461: // Call Amber Drake
            case 49345: // Call Emerald Drake
                spellInfo->Effects[EFFECT_1].Effect = 0;
                break;
            case 51014:
                spellInfo->MaxAffectedTargets = 1;
                break;
            case 50344:
                spellInfo->AttributesEx |= SPELL_ATTR1_CANT_TARGET_SELF;
                break;
                // ENDOF OCULUS SPELLS
                // Scarlet Enclave start
            case 53644: // The Light of Dawn
                spellInfo->MaxAffectedTargets = 10;
                break;
            case 53210: // Apocalypse
            case 53705: // Tirions Charge
            case 53706: // Tirions Charge
            case 53701: // Ashbringer
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT | SPELL_ATTR3_NO_INITIAL_AGGRO;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES | SPELL_ATTR4_UNK4;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_SCENARIO_SPELL;
                break;
                // Scarlet Enclave end
            case 73945:
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_DUMMY;
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_TARGET_ANY;
                break;
            case 73951:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 70927:
                spellInfo->Effects[EFFECT_1].TargetA = TARGET_DEST_NEARBY_ENTRY;
                break;
            case 73297:
                spellInfo->Effects[EFFECT_1].TargetA = TARGET_UNIT_CASTER;
                spellInfo->Effects[EFFECT_1].TargetB = 0;
                break;
            case 71996:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_DEST_CASTER_RADIUS;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_20_YARDS);
                break;
            case 76490:
                spellInfo->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_PERIODIC_TRIGGER_SPELL;
                break;
            case 73868:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_TARGET_ANY;
                spellInfo->Effects[EFFECT_0].TargetB = 0;
                break;
            case 73919:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_LOGOUT | AURA_INTERRUPT_FLAG_TELEPORTED;
                break;
            case 74024:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_TARGET_ANY;
                break;
            case 76353:
                spellInfo->Effects[EFFECT_0].BasePoints /= 3;
                break;
            case 77231:
                spellInfo->AttributesEx |= SPELL_ATTR1_UNAFFECTED_BY_SCHOOL_IMMUNE;
                spellInfo->Attributes |= SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                break;
            case 75206:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_TARGET_ANY;
                break;
            case 74813:
                spellInfo->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_PERIODIC_TRIGGER_SPELL_WITH_VALUE;
                spellInfo->Effects[EFFECT_0].TriggerSpell = 74817;
                break;
            case 74314:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_TARGET_ANY;
                break;
            case 74183:
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_KNOCK_BACK_DEST;
                spellInfo->Effects[EFFECT_0].TargetB = TARGET_DEST_CASTER_BACK;
                spellInfo->Effects[EFFECT_0].MiscValue = 250;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_2_YARDS);
                spellInfo->Attributes |= SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                break;
            case 75728:
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_INSTAKILL;
                break;
            case 74587:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_ENTER_COMBAT;
                break;
            case 75470:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_CASTER;
                spellInfo->Effects[EFFECT_0].TargetB = 0;
                spellInfo->Effects[EFFECT_1].TargetA = TARGET_UNIT_CASTER;
                spellInfo->Effects[EFFECT_1].TargetB = 0;
                break;
            case 75471:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_CASTER;
                spellInfo->Effects[EFFECT_0].TargetB = 0;
                break;
            case 75629:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_CASTER;
                break;
            case 77980:
                spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(3); // 60 Seconds
                break;
            case 77725:
                spellInfo->ExcludeCasterAuraSpell = 77736;
                break;
            case 74359:
                spellInfo->TargetAuraSpell = 73876;
                break;
            case 75397:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_DEST_CASTER_BACK_LEFT;
                break;
            case 74010:
            case 74012:
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_REMOVE_AURA;
                spellInfo->Effects[EFFECT_0].TriggerSpell = spellInfo->Effects[EFFECT_0].BasePoints;
                break;
            case 74011:
            case 74013:
                spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_DAMAGE_FROM_MAX_HEALTH_PCT;
                spellInfo->Effects[EFFECT_1].Effect = SPELL_EFFECT_REMOVE_AURA;
                spellInfo->Effects[EFFECT_1].TriggerSpell = spellInfo->Effects[EFFECT_1].BasePoints;
                break;
            case 74008:
            case 74009:
                spellInfo->Attributes &= ~SPELL_ATTR0_CASTABLE_WHILE_DEAD;
                spellInfo->AttributesEx2 &= ~SPELL_ATTR2_CAN_TARGET_DEAD;
                break;
            case 74948:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_LOGOUT | AURA_INTERRUPT_FLAG_TELEPORTED;
                break;
            case 92064:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_DEST_DB;
                spellInfo->Effects[EFFECT_0].MiscValueB = 64;
                spellInfo->Effects[EFFECT_0].BasePoints = 1;
                break;
            case 89573:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_LOGOUT | AURA_INTERRUPT_FLAG_TELEPORTED;
                spellInfo->Effects[EFFECT_1].MiscValue = 8;
                break;
            case 92348:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_DEST_DB;
                break;
            case 90118:
                spellInfo->Effects[1].TargetA = TARGET_DEST_CASTER;
                spellInfo->Effects[1].TargetB = TARGET_UNIT_DEST_AREA_ENTRY;
                spellInfo->Effects[2].TargetA = TARGET_DEST_CASTER;
                spellInfo->Effects[2].TargetB = TARGET_UNIT_DEST_AREA_ENTRY;
                break;
            case 90763:
                spellInfo->Effects[1].ApplyAuraName = SPELL_AURA_PHASE;
                spellInfo->Effects[1].MiscValue = 2;
                break;
            case 91146:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_CASTER;
                break;
            case 87968:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_20_YARDS);
                break;
            case 87967:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                break;
            case 94270:
                spellInfo->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_CHANGE_MAP | AURA_INTERRUPT_FLAG_LOGOUT;
                spellInfo->Effects[EFFECT_1].MiscValue = 2;
                break;
            case 85316:
            case 85323:
            case 85333:
            case 85329:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_TARGET_ANY;
                spellInfo->Effects[EFFECT_0].TargetB = 0;
                break;
            case 85911:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_DEST_TARGET_ANY;
                break;
            case 85018:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_DEST_DB;
                break;
            case 76597:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_DEST_DB;
                break;
            case 76251:
            case 95723:
            case 95724:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->ProcFlags = 0;
                break;
            case 76253:
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->Effects[EFFECT_1].TargetA = TARGET_UNIT_NEARBY_ENTRY;
                break;
            case 85122:
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_DEST_NEARBY_ENTRY;
                spellInfo->Effects[EFFECT_1].TargetA = TARGET_DEST_NEARBY_ENTRY;
                break;
            case 85125:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS);
                spellInfo->Effects[EFFECT_0].MaxRadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_100_YARDS);
                break;
            // Hallows End Event
            case 39477:
                spellInfo->Attributes |= SPELL_ATTR0_CASTABLE_WHILE_DEAD;
                spellInfo->AttributesEx |= SPELL_ATTR1_NO_THREAT;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_NO_INITIAL_AGGRO;
                break;
            case 42869:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_NEGATIVE;
                break;
            case 42074:
                spellInfo->Effects[EFFECT_0].Amplitude = 6000;
                break;
            case 42401:
            case 42399:
            case 43101:
                spellInfo->Attributes |= SPELL_ATTR0_UNAFFECTED_BY_INVULNERABILITY;
                spellInfo->AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_NOT_IN_LOS;
                spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_HIT_RESULT;
                spellInfo->AttributesEx4 |= SPELL_ATTR4_IGNORE_RESISTANCES;
                spellInfo->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE;
                break;
            case 24973:
                spellInfo->RequiresSpellFocus = 1347;
                break;
            case 42380:
                spellInfo->AttributesCu |= SPELL_ATTR0_CU_NEGATIVE;
                break;
            // Holiday event 2017
            case 39154:
                spellInfo->Speed = 30.0f;
                spellInfo->Effects[EFFECT_0].TargetA = TARGET_UNIT_TARGET_ANY;
                break;
            case 40774:
                spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_5_YARDS);
                spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_5_YARDS);
                break;
            case 32002:
                spellInfo->Speed = 0.0f;
                break;
            case 40775:
                spellInfo->Effects[EFFECT_0].Amplitude = 10000;
                break;
            default:
                break;
        }

        switch (spellInfo->SpellFamilyName)
        {
            case SPELLFAMILY_PALADIN:
                // Seals of the Pure should affect Seal of Righteousness
                if (spellInfo->SpellIconID == 25 && spellInfo->Attributes & SPELL_ATTR0_PASSIVE)
                    spellInfo->Effects[EFFECT_0].SpellClassMask[1] |= 0x20000000;
                break;
            case SPELLFAMILY_DEATHKNIGHT:
                // Icy Touch - extend FamilyFlags (unused value) for Sigil of the Frozen Conscience to use
                if (spellInfo->SpellIconID == 2721 && spellInfo->SpellFamilyFlags[0] & 0x2)
                    spellInfo->SpellFamilyFlags[0] |= 0x40;
                break;
        }
    }

    if (SummonPropertiesEntry* properties = const_cast<SummonPropertiesEntry*>(sSummonPropertiesStore.LookupEntry(121)))
        properties->Type = SUMMON_TYPE_TOTEM;
    if (SummonPropertiesEntry* properties = const_cast<SummonPropertiesEntry*>(sSummonPropertiesStore.LookupEntry(647))) // 52893
        properties->Type = SUMMON_TYPE_TOTEM;

    TC_LOG_INFO("server.loading", ">> Loaded SpellInfo corrections in %u ms", GetMSTimeDiffToNow(oldMSTime));
}

void SpellMgr::LoadSpellsByCategory()
{
    uint32 oldMSTime = getMSTime();

    mSpellsByCategoryStore.clear();

    for (SpellInfoMap::const_iterator i = mSpellInfoMap.begin(); i != mSpellInfoMap.end(); ++i)
    {
        SpellInfo const * const spell = i->second;
        if (spell->SpellCategoriesId == 0)
            continue;

        SpellCategoriesEntry const * const cat = sSpellCategoriesStore.LookupEntry(spell->SpellCategoriesId);
        if (cat && cat->Category != 0)
            mSpellsByCategoryStore.insert(std::make_pair(cat->Category, spell->Id));
    }

    ItemTemplateContainer const &itemStore = sObjectMgr->GetItemTemplateStore();
    for (ItemTemplateContainer::const_iterator i = itemStore.begin(); i != itemStore.end(); ++i)
    {
        ItemTemplate const &item = i->second;
        for (uint8 idx = 0; idx < TC_ARRAY_SIZE(item.Spells); ++idx)
        {
            ItemTemplate::ItemSpell const &spell = item.Spells[idx];
            if (spell.SpellId > 0 && GetSpellInfo(spell.SpellId) && GetSpellInfo(spell.SpellId)->Category)
                mSpellsByCategoryStore.insert(std::make_pair(spell.SpellCategory, spell.SpellId));
        }
    }

    TC_LOG_INFO("server.loading", ">> Loaded %" PRIuPTR "spell <-> category relations in %u ms",
                mSpellsByCategoryStore.size(), GetMSTimeDiffToNow(oldMSTime));
}

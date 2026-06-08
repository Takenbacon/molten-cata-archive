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

#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "WorldPacket.h"
#include "WorldSession.h"
#include "UpdateData.h"
#include "Item.h"
#include "Map.h"
#include "Transport.h"
#include "ObjectAccessor.h"
#include "SpellInfo.h"

using namespace Trinity;

void VisibleNotifier::SendToSelf()
{
    // at this moment i_clientGUIDs have guids that not iterate at grid level checks
    // but exist one case when this possible and object not out of range: transports
    if (Transport* transport = i_player.GetTransport())
    {
        for (Transport::PassengerSet::const_iterator itr = transport->GetPassengers().begin(); itr != transport->GetPassengers().end(); ++itr)
        {
            if (vis_guids.find((*itr)->GetGUID()) != vis_guids.end())
            {
                vis_guids.erase((*itr)->GetGUID());

                switch ((*itr)->GetTypeId())
                {
                    case TYPEID_GAMEOBJECT:
                        i_player.UpdateVisibilityOf((*itr)->ToGameObject(), i_data, i_visibleNow);
                        break;
                    case TYPEID_PLAYER:
                        i_player.UpdateVisibilityOf((*itr)->ToPlayer(), i_data, i_visibleNow);
                        if (!(*itr)->isNeedNotify(NOTIFY_VISIBILITY_CHANGED))
                            (*itr)->ToPlayer()->UpdateVisibilityOf(&i_player);
                        break;
                    case TYPEID_UNIT:
                        i_player.UpdateVisibilityOf((*itr)->ToCreature(), i_data, i_visibleNow);
                        break;
                    case TYPEID_DYNAMICOBJECT:
                        i_player.UpdateVisibilityOf((*itr)->ToDynObject(), i_data, i_visibleNow);
                        break;
                    default:
                        break;
                }
            }
        }
    }

    for (GuidUnorderedSet::const_iterator it = vis_guids.begin(); it != vis_guids.end(); ++it)
    {
        i_player.m_clientGUIDs.erase(*it);
        i_data.AddOutOfRangeGUID(*it);

        if (it->IsPlayer())
        {
            Player* player = ObjectAccessor::FindPlayer(*it);
            if (player && player->IsInWorld() && !player->isNeedNotify(NOTIFY_VISIBILITY_CHANGED))
                player->UpdateVisibilityOf(&i_player);
        }
    }

    if (!i_data.HasData())
        return;

    WorldPacket packet;
    i_data.BuildPacket(&packet);
    i_player.SendDirectMessage(&packet);

    for (UnitContainerType::const_iterator it = i_visibleNow.begin(); it != i_visibleNow.end(); ++it)
        i_player.SendInitialVisiblePackets(*it);
}

void VisibleChangesNotifier::Visit(PlayerMapType &m)
{
    for (auto &source : m)
    {
        if (source == &i_object)
            continue;

        source->UpdateVisibilityOf(&i_object);

        if (!source->HasSharedVision())
            continue;

        for (auto &player : source->GetSharedVisionList())
            if (player->m_seer == source)
                player->UpdateVisibilityOf(&i_object);
    }
}

void VisibleChangesNotifier::Visit(CreatureMapType &m)
{
    for (auto &creature : m)
    {
        if (!creature->HasSharedVision())
            continue;

        for (auto &player : creature->GetSharedVisionList())
            if (player->m_seer == creature)
                player->UpdateVisibilityOf(&i_object);
    }
}

void VisibleChangesNotifier::Visit(DynamicObjectMapType &m)
{
    for (auto &source : m)
    {
        auto const caster = source->GetCaster();
        if (!caster || caster->GetTypeId() != TYPEID_PLAYER)
            continue;

        auto const player = caster->ToPlayer();
        if (player->m_seer == source)
            player->UpdateVisibilityOf(&i_object);
    }
}

void PlayerRelocationNotifier::Visit(PlayerMapType &m)
{
    for (auto &player : m)
    {
        vis_guids.erase(player->GetGUID());

        i_player.UpdateVisibilityOf(player, i_data, i_visibleNow);

        if (player->m_seer->isNeedNotify(NOTIFY_VISIBILITY_CHANGED))
            continue;

        player->UpdateVisibilityOf(&i_player);
    }
}

void PlayerRelocationNotifier::Visit(CreatureMapType &m)
{
    bool const relocatedForAI = (&i_player == i_player.m_seer);

    for (auto &creature : m)
    {
        vis_guids.erase(creature->GetGUID());

        i_player.UpdateVisibilityOf(creature, i_data, i_visibleNow);

        if (relocatedForAI && !creature->isNeedNotify(NOTIFY_VISIBILITY_CHANGED))
            if (creature->shouldCallMoveInLineOfSight(&i_player))
                movedInLos_.emplace_back(creature);
    }
    if (movedInLos_.empty())
        return;

    for (auto &creature : movedInLos_)
        creature->AI()->MoveInLineOfSight_Safe(&i_player);

    movedInLos_.clear();
}

void AIRelocationNotifier::Visit(CreatureMapType &m)
{
    uint32 start = getMSTime();
    if (unit_->GetTypeId() == TYPEID_UNIT)
    {
        for (auto &creature : m)
        {
            if (creature->shouldCallMoveInLineOfSight(unit_))
            {
                bool both = false;
                if (Creature* cUnit = static_cast<Creature*>(unit_))
                    both = cUnit->shouldCallMoveInLineOfSight(creature);
                movedInLos_.emplace_back(creature, both);
            }
        }
    }
    else
    {
        for (auto &creature : m)
            if (creature->shouldCallMoveInLineOfSight(unit_))
                movedInLos_.emplace_back(creature, false);
    }

    /* uint32 unitTotalDiff = 0;
    std::unordered_map<uint32, uint32>::iterator itr = sWorld->diffTimePerEntry.find(unit_->GetEntry());
    if (itr != sWorld->diffTimePerEntry.end())
        unitTotalDiff = itr->second;

    uint32 diff = GetMSTimeDiffToNow(start) + unitTotalDiff;
    sWorld->diffTimePerEntry[unit_->GetEntry()] = diff; */

    if (movedInLos_.empty())
        return;

    for (auto &pair : movedInLos_)
    {
        pair.first->AI()->MoveInLineOfSight_Safe(unit_);
        if (pair.second)
            static_cast<Creature*>(unit_)->AI()->MoveInLineOfSight_Safe(pair.first);
    }

    movedInLos_.clear();
}

void MessageDistDeliverer::Visit(PlayerMapType &m)
{
    for (auto &target : m)
    {
        if (!target->InSamePhase(i_phaseMask))
            continue;

        if (target->GetExactDist2dSq(i_source) > i_distSq)
            continue;

        // Send packet to all who are sharing the player's vision
        if (target->HasSharedVision())
        {
            for (auto &player : target->GetSharedVisionList())
                if (player->m_seer == target)
                    SendPacket(player);
        }

        if (target->m_seer == target || target->GetVehicle())
            SendPacket(target);
    }
}

void MessageDistDeliverer::Visit(CreatureMapType &m)
{
    for (auto &target : m)
    {
        if (!target->InSamePhase(i_phaseMask))
            continue;

        if (target->GetExactDist2dSq(i_source) > i_distSq)
            continue;

        // Send packet to all who are sharing the creature's vision
        if (target->HasSharedVision())
        {
            for (auto &player : target->GetSharedVisionList())
                if (player->m_seer == target)
                    SendPacket(player);
        }
    }
}

void MessageDistDeliverer::Visit(DynamicObjectMapType &m)
{
    for (auto &target : m)
    {
        if (!target->InSamePhase(i_phaseMask))
            continue;

        if (target->GetExactDist2dSq(i_source) > i_distSq)
            continue;

        auto const caster = target->GetCaster();
        if (!caster || caster->GetTypeId() != TYPEID_PLAYER)
            continue;

        // Send packet back to the caster if the caster has vision of dynamic object
        auto const player = caster->ToPlayer();
        if (player->m_seer == target)
            SendPacket(player);
    }
}

bool AnyDeadUnitObjectInRangeCheck::operator()(Player* u)
{
    return !u->IsAlive() && !u->HasAuraType(SPELL_AURA_GHOST) && i_searchObj->IsWithinDistInMap(u, i_range);
}

bool AnyDeadUnitObjectInRangeCheck::operator()(Corpse* u)
{
    return u->GetType() != CORPSE_BONES && i_searchObj->IsWithinDistInMap(u, i_range);
}

bool AnyDeadUnitObjectInRangeCheck::operator()(Creature* u)
{
    return !u->IsAlive() && i_searchObj->IsWithinDistInMap(u, i_range);
}

bool AnyDeadUnitSpellTargetInRangeCheck::operator()(Player* u)
{
    return AnyDeadUnitObjectInRangeCheck::operator()(u) && i_check(u);
}

bool AnyDeadUnitSpellTargetInRangeCheck::operator()(Corpse* u)
{
    return AnyDeadUnitObjectInRangeCheck::operator()(u) && i_check(u);
}

bool AnyDeadUnitSpellTargetInRangeCheck::operator()(Creature* u)
{
    return AnyDeadUnitObjectInRangeCheck::operator()(u) && i_check(u);
}

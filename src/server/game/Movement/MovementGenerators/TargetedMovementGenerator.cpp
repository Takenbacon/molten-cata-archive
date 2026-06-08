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

#include "ByteBuffer.h"
#include "TargetedMovementGenerator.h"
#include "Errors.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "World.h"
#include "MoveSplineInit.h"
#include "MoveSpline.h"
#include "Player.h"
#include "Spell.h"
#include "Transport.h"
#include "VehicleDefines.h"

template<class T, typename D>
void TargetedMovementGeneratorMedium<T, D>::_setTargetLocation(T* owner, bool updateDestination)
{
    if (!i_target.isValid() || !i_target->IsInWorld())
        return;

    if (owner->HasUnitState(UNIT_STATE_NOT_MOVE | UNIT_STATE_CASTING | UNIT_STATE_JUMPING) || owner->HasFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_DISABLE_TURN))
        return;

    if (owner->GetTypeId() == TYPEID_UNIT && !i_target->isInAccessiblePlaceFor(owner->ToCreature()))
        return;

    // We should use movement in transport based on transport coords to prevent problems due to even small desync
    if (owner->GetTransport() || i_target->GetTransport())
    {
        if (Transport* transport = i_target->GetTransport())
        {
            // Player enter to transport, but pet still aren't on the transport, updating pet transport
            if (owner->IsPet() && owner->GetOwner() == i_target.getTarget() && owner->GetTransGUID() != i_target->GetTransGUID())
            {
                if (owner->GetTransport())
                {
                    owner->ExitTransport();
                    owner->SendMovementUpdate();
                }

                owner->EnterTransport(transport);
                owner->SendMovementUpdate();
            }

            if (owner->GetTransport() == transport)
            {
                float x, y, z, angle = i_angle, dist = i_offset;

                if (!angle)
                    angle = i_target->GetTransOffsetPos()->GetAngle(owner->GetTransOffsetPos());
                else
                    angle += i_target->GetTransOffsetPos()->GetOrientation();

                if (!dist)
                    dist = CONTACT_DISTANCE;

                dist += i_target->GetObjectSize();

                x = i_target->GetTransOffsetX() + dist * std::cos(angle);
                y = i_target->GetTransOffsetY() + dist * std::sin(angle);
                z = i_target->GetTransOffsetZ();

                Movement::MoveSplineInit init(owner);
                init.DisableTransportPathTransformations();
                init.MoveTo(x, y, z, false, true);

                if (i_angle == 0)
                    init.SetFacing(i_target.getTarget());

                init.SetWalk(false);
                init.Launch();
            }
        }
        else if (owner->IsPet() && owner->GetOwner() == i_target.getTarget())
        {
            if (owner->GetTransport())
            {
                owner->ExitTransport();
                owner->SendMovementUpdate();

                float x, y, z, angle = i_angle, dist = i_offset;

                if (!angle)
                    angle = owner->GetAngle(i_target.getTarget());

                if (!dist)
                    dist = CONTACT_DISTANCE;

                i_target->GetContactPoint(owner, x, y, z);
                i_target->GetClosePoint(x, y, z, i_target->GetObjectSize(), dist, angle);

                Movement::MoveSplineInit init(owner);
                init.MoveTo(x, y, z, false, true);
                if (i_angle == 0)
                    init.SetFacing(i_target.getTarget());
                init.SetWalk(false);
                init.Launch();
            }
        }
        
        return; // Don't support movement of creatures outside their transport or inside foreign transport
    }

    float x, y, z;

    if (updateDestination || !i_path)
    {
        if (i_useExactPos)
        {
            i_target->GetPosition(x, y, z);

            if (i_target->IsFalling() || i_target->HasUnitState(UNIT_STATE_JUMPING))
                i_target->UpdateAllowedPositionZ(x, y, z);
        }
        else if (!i_offset)
        {
            // to nearest contact position
            i_target->GetContactPoint(owner, x, y, z);
        }
        else
        {
            float dist;
            float size;

            // Pets need special handling.
            // We need to subtract GetObjectSize() because it gets added back further down the chain
            //  and that makes pets too far away. Subtracting it allows pets to properly
            //  be (GetCombatReach() + i_offset) away.
            // Only applies when i_target is pet's owner otherwise pets and mobs end up
            //   doing a "dance" while fighting
            if (owner->IsPet() && i_target->GetTypeId() == TYPEID_PLAYER)
            {
                dist = i_target->GetCombatReach() + i_offset;
                size = i_target->GetCombatReach() - i_target->GetObjectSize();
            }
            else
            {
                dist = i_offset + 1.0f;
                size = owner->GetObjectSize();
            }

            if (i_target->IsWithinDistInMap(owner, dist))
                return;

            // follow owner
            float objsize = owner->GetObjectSize();
            if (owner->HasUnitState(UNIT_STATE_FOLLOW))
                objsize = owner->GetObjectSize() + i_target->GetObjectSize();

            if (i_angle == 0.f)
                i_angle = i_target->GetRelativeAngle(owner);

            Position pos;
            i_target->GetFirstCollisionPosition(pos, i_offset + objsize, i_angle, objsize);
            pos.GetPosition(x, y, z);
        }
    }
    else
    {
        // the destination has not changed, we just need to refresh the path (usually speed change)
        G3D::Vector3 const &end = i_path->GetEndPosition();
        x = end.x;
        y = end.y;
        z = end.z;
    }

    if (!i_path)
        i_path = new PathGenerator(owner);

    // allow pets to use shortcut if no path found when following their master
    bool isPet = (owner->IsPet() || owner->IsGuardian());
    bool forceDest = isPet && owner->HasUnitState(UNIT_STATE_FOLLOW);

    if (forceDest)
        i_path->SetPathLengthLimit(MOB_PATH_LENGTH_LIMIT);

    bool result = i_path->CalculatePath(x, y, z, forceDest);
    if (!result || (i_path->GetPathType() & PATHFIND_NOPATH) || (i_path->GetPathType() & PATHFIND_INCOMPLETE))
    {
        // Cant reach target
        if (!owner->GetEvadeTimer() && owner->ToCreature() && owner->HasUnitState(UNIT_STATE_CHASE) && !isPet)
        {
            // Timer for when the creature does a 'hard' reset and runs back
            owner->SetEvadeTimer(MOB_PATH_EVADE_TIME);

            // Prevent spells from being casted on the creature
            owner->AddUnitState(UNIT_STATE_EVADE);
        }

        // Only return on nopath/no result, because we want to path on incomplete, but also evade
        if (!result || (i_path->GetPathType() & PATHFIND_NOPATH))
            return;
    }

    if (!(i_path->GetPathType() & PATHFIND_INCOMPLETE))
    {
        // Clear evade state and timer if we can now reach target
        owner->SetEvadeTimer(0);
        owner->ClearUnitState(UNIT_STATE_EVADE);
    }

    D::_addUnitStateMove(owner);
    i_targetReached = false;
    i_recalculateTravel = false;

    Movement::MoveSplineInit init(owner);
    init.MovebyPath(i_path->GetPath());
    init.SetWalk(((D*)this)->EnableWalking());
    // Pet speed calculation
    if (isPet)
    {
        UnitMoveType moveType = Movement::SelectSpeedType(owner->m_movementInfo.GetMovementFlags());
        owner->UpdateSpeed(moveType, true);
        if (owner->HasUnitState(UNIT_STATE_FOLLOW) && !owner->IsInCombat())
        {
            float speed = owner->GetSpeed(moveType);
            float multi = 1.0f;
            if (i_path->GetPathLength() > 5.0f)
                multi += (i_path->GetPathLength() / 5) * 0.1f;
            else if (owner->GetSpeed(moveType) > i_target->GetSpeed(moveType) && i_target->GetSpeedRate(moveType) >= 1.0f)
                speed = i_target->GetSpeed(moveType);

            speed *= multi;
            // Follow movement speed is adjusted depending on distance to target
            init.SetVelocity(speed);

        if (!owner->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC) && owner->GetTypeId() == TYPEID_UNIT // creature which does not ignore aggro
            && i_path->GetPathLength() >= speed) // path takes >= 1 sec to complete
        {
            // dont pull mobs while on this path
            i_ignoredAggroOnPath = true;
            owner->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
        }
        }
    }
    // Using the same condition for facing target as the one that is used for SetInFront on movement end
    // - applies to ChaseMovementGenerator mostly
    if (i_angle == 0.f)
        init.SetFacing(i_target.getTarget());

    if (i_speed)
        init.SetVelocity(i_speed);

    if (owner->GetTypeId() == TYPEID_UNIT
        && owner->ToCreature()->CanSwim()
        && i_target->GetTypeId() == TYPEID_PLAYER
        && i_target->IsInWater()
        && owner->IsInWater())
        init.SetFly();

    init.Launch();
}

template<class T, typename D>
bool TargetedMovementGeneratorMedium<T, D>::DoUpdate(T* owner, uint32 time_diff)
{
    if (!i_target.isValid() || !i_target->IsInWorld())
        return false;

    if (!owner || !owner->IsAlive())
        return false;

    if (owner->HasUnitState(UNIT_STATE_NOT_MOVE))
    {
        D::_clearUnitStateMove(owner);
        return true;
    }

    // prevent movement while casting spells with cast time or channel time
    if (owner->HasUnitState(UNIT_STATE_CASTING) || owner->HasFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_DISABLE_TURN))
    {
        if (!owner->IsStopped())
            owner->StopMoving();
        return true;
    }

    // prevent crash after creature killed pet
    if (static_cast<D*>(this)->_lostTarget(owner))
    {
        D::_clearUnitStateMove(owner);
        return true;
    }

    if (owner->HasUnitState(UNIT_STATE_CHASE) && !owner->CanSeeOrDetect(i_target.getTarget()))
    {
        owner->AttackStop();
        return true;
    }

    // Check whether pet got send to cast a spell
    if (i_spell)
    {
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(i_spell);
        Spell* spell = new Spell(owner->ToUnit(), spellInfo, TRIGGERED_NONE);
        SpellCastResult result = spell->CheckPetCast(i_target.getTarget());
        if (result == SPELL_CAST_OK)
        {
            spell->prepare(&(spell->m_targets));
            // Reset i_spell here to prevent chaincasting.
            i_spell = 0;
        }
        else
        {
            spell->finish(false);
            delete spell;
        }
    }

    bool targetMoved = false;
    i_recheckDistance.Update(time_diff);
    if (i_recheckDistance.Passed())
    {
        i_recheckDistance.Reset(100);
        //More distance let have better performance, less distance let have more sensitive reaction at target move.
        float allowed_dist = owner->GetCombatReach() + sWorld->getRate(RATE_TARGET_POS_RECALCULATION_RANGE);

        G3D::Vector3 dest = owner->movespline->FinalDestination();

        if (i_useExactPos)
            allowed_dist = 0.0f;

        if (owner->movespline->onTransport)
            targetMoved = !i_target->GetTransOffsetPos()->IsInDist(dest.x, dest.y, dest.z, allowed_dist);
        else
            targetMoved = !i_target->IsWithinDist3d(dest.x, dest.y, dest.z, allowed_dist);

        // then, if the target is in range, check also Line of Sight.
        if (!targetMoved)
            targetMoved = !i_target->IsWithinLOSInMap(owner);
    }

    if (i_recalculateTravel || targetMoved)
        _setTargetLocation(owner, targetMoved);

    if (owner->movespline->Finalized())
    {
        static_cast<D*>(this)->MovementInform(owner);
        if (i_angle == 0.f && !owner->HasInArc(0.01f, i_target.getTarget()))
        {
            if (owner->GetTypeId() == TYPEID_PLAYER)
                owner->SetFacingToObject(i_target.getTarget());
            else
                owner->SetInFront(i_target.getTarget());
        }

        if (!i_targetReached)
        {
            i_targetReached = true;
            static_cast<D*>(this)->_reachTarget(owner);

            if (owner->HasUnitState(UNIT_STATE_FOLLOW))
                owner->SetFacingTo(i_target->GetOrientation());
        }
    }

    return true;
}

template<class T, typename D>
void TargetedMovementGeneratorMedium<T, D>::resetIgnoredAggroOnPath(T* owner)
{
    if (i_ignoredAggroOnPath)
    {
        owner->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
        i_ignoredAggroOnPath = false;
    }
}

//-----------------------------------------------//
template<class T>
void ChaseMovementGenerator<T>::_reachTarget(T* owner)
{
    if (owner->IsWithinMeleeRange(this->i_target.getTarget()))
        owner->Attack(this->i_target.getTarget(), true);
}

template<>
void ChaseMovementGenerator<Player>::DoInitialize(Player* owner)
{
    owner->AddUnitState(UNIT_STATE_CHASE | UNIT_STATE_CHASE_MOVE);
    _setTargetLocation(owner, true);
}

template<>
void ChaseMovementGenerator<Creature>::DoInitialize(Creature* owner)
{
    owner->SetWalk(false);
    owner->AddUnitState(UNIT_STATE_CHASE | UNIT_STATE_CHASE_MOVE);
    _setTargetLocation(owner, true);
}

template<class T>
void ChaseMovementGenerator<T>::DoFinalize(T* owner)
{
    owner->ClearUnitState(UNIT_STATE_CHASE | UNIT_STATE_CHASE_MOVE);
}

template<class T>
void ChaseMovementGenerator<T>::DoReset(T* owner)
{
    DoInitialize(owner);
}

template<class T>
void ChaseMovementGenerator<T>::MovementInform(T* /*unit*/)
{
}

template<>
void ChaseMovementGenerator<Creature>::MovementInform(Creature* unit)
{
    // Pass back the GUIDLow of the target. If it is pet's owner then PetAI will handle
    if (unit->AI())
        unit->AI()->MovementInform(CHASE_MOTION_TYPE, i_target.getTarget()->GetGUID().GetCounter());
}

//-----------------------------------------------//
template<>
bool FollowMovementGenerator<Creature>::EnableWalking() const
{
    return i_target.isValid() && i_target->IsWalking();
}

template<>
bool FollowMovementGenerator<Player>::EnableWalking() const
{
    return false;
}

template<>
void FollowMovementGenerator<Player>::DoInitialize(Player* owner)
{
    owner->AddUnitState(UNIT_STATE_FOLLOW | UNIT_STATE_FOLLOW_MOVE);
    _setTargetLocation(owner, true);
}

template<>
void FollowMovementGenerator<Creature>::DoInitialize(Creature* owner)
{
    owner->AddUnitState(UNIT_STATE_FOLLOW | UNIT_STATE_FOLLOW_MOVE);
    _setTargetLocation(owner, true);
}

template<class T>
void FollowMovementGenerator<T>::DoFinalize(T* owner)
{
    resetIgnoredAggroOnPath(owner);
    owner->ClearUnitState(UNIT_STATE_FOLLOW | UNIT_STATE_FOLLOW_MOVE);
}

template<class T>
void FollowMovementGenerator<T>::DoReset(T* owner)
{
    DoInitialize(owner);
    resetIgnoredAggroOnPath(owner);
}

template<class T>
void FollowMovementGenerator<T>::MovementInform(T* /*unit*/) {}
    
template<>
void FollowMovementGenerator<Creature>::MovementInform(Creature* unit)
{
    // Pass back the GUIDLow of the target. If it is pet's owner then PetAI will handle
    if (unit->AI())
        unit->AI()->MovementInform(FOLLOW_MOTION_TYPE, i_target.getTarget()->GetGUID().GetCounter());

    resetIgnoredAggroOnPath(unit);
}
//-----------------------------------------------//
template void TargetedMovementGeneratorMedium<Player, ChaseMovementGenerator<Player> >::_setTargetLocation(Player*, bool);
template void TargetedMovementGeneratorMedium<Player, FollowMovementGenerator<Player> >::_setTargetLocation(Player*, bool);
template void TargetedMovementGeneratorMedium<Creature, ChaseMovementGenerator<Creature> >::_setTargetLocation(Creature*, bool);
template void TargetedMovementGeneratorMedium<Creature, FollowMovementGenerator<Creature> >::_setTargetLocation(Creature*, bool);
template bool TargetedMovementGeneratorMedium<Player, ChaseMovementGenerator<Player> >::DoUpdate(Player*, uint32);
template bool TargetedMovementGeneratorMedium<Player, FollowMovementGenerator<Player> >::DoUpdate(Player*, uint32);
template bool TargetedMovementGeneratorMedium<Creature, ChaseMovementGenerator<Creature> >::DoUpdate(Creature*, uint32);
template bool TargetedMovementGeneratorMedium<Creature, FollowMovementGenerator<Creature> >::DoUpdate(Creature*, uint32);
template void TargetedMovementGeneratorMedium<Player, FollowMovementGenerator<Player> >::resetIgnoredAggroOnPath(Player*);
template void TargetedMovementGeneratorMedium<Creature, FollowMovementGenerator<Creature> >::resetIgnoredAggroOnPath(Creature*);

template void ChaseMovementGenerator<Player>::_reachTarget(Player*);
template void ChaseMovementGenerator<Creature>::_reachTarget(Creature*);
template void ChaseMovementGenerator<Player>::DoFinalize(Player*);
template void ChaseMovementGenerator<Creature>::DoFinalize(Creature*);
template void ChaseMovementGenerator<Player>::DoReset(Player*);
template void ChaseMovementGenerator<Creature>::DoReset(Creature*);
template void ChaseMovementGenerator<Player>::MovementInform(Player*);

template void FollowMovementGenerator<Player>::DoFinalize(Player*);
template void FollowMovementGenerator<Creature>::DoFinalize(Creature*);
template void FollowMovementGenerator<Player>::DoReset(Player*);
template void FollowMovementGenerator<Creature>::DoReset(Creature*);
template void FollowMovementGenerator<Player>::MovementInform(Player*);

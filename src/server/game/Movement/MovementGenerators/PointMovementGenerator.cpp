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

#include "PointMovementGenerator.h"
#include "Errors.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "ScriptedCreature.h"
#include "World.h"
#include "MoveSplineInit.h"
#include "MoveSpline.h"
#include "Player.h"
#include "CreatureGroups.h"

//----- Point Movement Generator
template<class T>
void PointMovementGenerator<T>::DoInitialize(T* unit)
{
    if (!unit->IsStopped())
        unit->StopMoving();

    unit->AddUnitState(UNIT_STATE_ROAMING | UNIT_STATE_ROAMING_MOVE | UNIT_STATE_CHARGING);

    Movement::MoveSplineInit init(unit);

    if (i_pathGen != NULL)
    {
        init.MovebyPath(i_pathGen->GetPath());
        // @TODO: It really should be using GetPathLength()
        // i_totalDistanceToTarget = i_pathGen->GetPathLength();
    }
    else
        init.MoveTo(i_x, i_y, i_z, i_generatePath);

    i_totalDistanceToTarget = unit->GetDistance(i_x, i_y, i_z);

    if (i_speed > 0.0f)
        init.SetVelocity(i_speed);

    init.Launch();

    // Call for creature group update
    if (Creature* creature = unit->ToCreature())
        if (creature->GetFormation() && creature->GetFormation()->getLeader() == creature)
            creature->GetFormation()->LeaderMoveTo(i_x, i_y, i_z);
}

template<class T>
bool PointMovementGenerator<T>::DoUpdate(T* unit, uint32 /*diff*/)
{
    if (!unit)
        return false;

    if (i_id != EVENT_CHARGE && unit->HasUnitState(UNIT_STATE_ROOT | UNIT_STATE_STUNNED))
    {
        unit->ClearUnitState(UNIT_STATE_ROAMING_MOVE | UNIT_STATE_CHARGING);
        return true;
    }

    unit->AddUnitState(UNIT_STATE_ROAMING_MOVE | UNIT_STATE_CHARGING);

    if (i_pathGen == NULL && i_recalculateSpeed && !unit->movespline->Finalized())
    {
        i_recalculateSpeed = false;
        Movement::MoveSplineInit init(unit);
        init.MoveTo(i_x, i_y, i_z, i_generatePath);
        if (i_speed > 0.0f) // Default value for point motion type is 0.0, if 0.0 spline will use GetSpeed on unit
            init.SetVelocity(i_speed);
        init.Launch();

        // Call for creature group update
        if (Creature* creature = unit->ToCreature())
            if (creature->GetFormation() && creature->GetFormation()->getLeader() == creature)
                creature->GetFormation()->LeaderMoveTo(i_x, i_y, i_z);
    }

    if (i_id == EVENT_CHARGE && i_targetGuid)
    {
        if (Unit* i_target = ObjectAccessor::GetUnit(*unit, i_targetGuid))
        {
            float dist = unit->GetDistance(i_x, i_y, i_z);

            // Recalculate half way through charge and or on spline finalize
            if (i_chargeRecalculationCount <= 2 && (unit->movespline->Finalized() || (!i_chargeRecalculationCount && dist <= i_totalDistanceToTarget / 2)))
            {
                i_chargeRecalculationCount++;

                if (!unit->IsWithinMeleeRange(i_target) && dist <= 7.0f && unit->IsWithinLOS(i_target->GetPositionX(), i_target->GetPositionY(), i_target->GetPositionZ()))
                {
                    // @TODO: Add support for non-mmaps path recalculation
                    PathGenerator path = PathGenerator(unit);
                    Position pos;
                    i_target->GetContactPoint(unit, pos.m_positionX, pos.m_positionY, pos.m_positionZ);
                    i_target->GetFirstCollisionPosition(pos, unit->GetMeleeRange(i_target), i_target->GetRelativeAngle(unit), unit->GetObjectSize());
                    bool result = path.CalculatePath(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ());
                    if (result && path.GetPathType() & PATHFIND_NORMAL)
                    {
                        Movement::MoveSplineInit init(unit);
                        init.MovebyPath(path.GetPath());
                        init.SetVelocity(i_speed);
                        init.Launch();
                    }
                }
            }
        }
    }

    return !unit->movespline->Finalized();
}

template<class T>
void PointMovementGenerator<T>::DoFinalize(T* unit)
{
    unit->ClearUnitState(UNIT_STATE_ROAMING | UNIT_STATE_ROAMING_MOVE | UNIT_STATE_CHARGING);

    if (unit->movespline->Finalized())
        MovementInform(unit);
}

template<class T>
void PointMovementGenerator<T>::DoReset(T* unit)
{
    if (!unit->IsStopped())
        unit->StopMoving();

    unit->AddUnitState(UNIT_STATE_ROAMING | UNIT_STATE_ROAMING_MOVE | UNIT_STATE_CHARGING);
}

template<class T>
void PointMovementGenerator<T>::MovementInform(T* /*unit*/)
{
}

template <> void PointMovementGenerator<Creature>::MovementInform(Creature* unit)
{
    if (unit->AI())
        unit->AI()->MovementInform(POINT_MOTION_TYPE, i_id);
}

template void PointMovementGenerator<Player>::DoInitialize(Player*);
template void PointMovementGenerator<Creature>::DoInitialize(Creature*);
template void PointMovementGenerator<Player>::DoFinalize(Player*);
template void PointMovementGenerator<Creature>::DoFinalize(Creature*);
template void PointMovementGenerator<Player>::DoReset(Player*);
template void PointMovementGenerator<Creature>::DoReset(Creature*);
template bool PointMovementGenerator<Player>::DoUpdate(Player*, uint32);
template bool PointMovementGenerator<Creature>::DoUpdate(Creature*, uint32);

void AssistanceMovementGenerator::Finalize(Unit* unit)
{
    unit->ToCreature()->SetNoCallAssistance(false);
    unit->ToCreature()->CallAssistance();
    if (unit->IsAlive())
        unit->GetMotionMaster()->MoveSeekAssistanceDistract(sWorld->getIntConfig(CONFIG_CREATURE_FAMILY_ASSISTANCE_DELAY));

    if (unit->ToCreature()->AI())
        unit->ToCreature()->AI()->MovementInform(ASSISTANCE_MOTION_TYPE, 0);
}

bool EffectMovementGenerator::Update(Unit* unit, uint32 diff)
{
    if (unit->movespline->Finalized())
    {
        if (m_timer > diff)
            m_timer -= diff;
        else
            return false;
    }

    return true;
}

void EffectMovementGenerator::Finalize(Unit* unit)
{
    if (unit->HasUnitState(UNIT_STATE_JUMPING))
        unit->ClearUnitState(UNIT_STATE_JUMPING);

    if (unit->GetTypeId() != TYPEID_UNIT)
        return;
        
    // Crash fix:
    // Creatures with this movement generator when being deleted will call this function, if said creature has a script
    // that adds an aura on its self on MovementInform (e.g. boss_azil), an assert will trigger due to !m_cleanupDone
    // m_inWorld is set to false prior to this being called when a creature is being deleted, preventing this crash.
    // Stack trace: https://gist.github.com/anonymous/6d637ee83db173d92d4d
    if (!unit->IsInWorld())
        return;

    // Need restore previous movement since we have no proper states system
    if (unit->IsAlive() && !unit->HasUnitState(UNIT_STATE_CONFUSED | UNIT_STATE_FLEEING))
    {
        Unit* victim = unit->GetVictim();
        bool combatMovementAllowed = true;

        if (combatMovementAllowed)
            if (Creature* creature = unit->ToCreature())
                if (ScriptedAI* ai = dynamic_cast<ScriptedAI*>(creature->GetAI()))
                    combatMovementAllowed = ai->IsCombatMovementAllowed();

        if (victim && combatMovementAllowed)
            unit->GetMotionMaster()->MoveChase(victim);
        // do not restore default movement generator if creature is in combat, this should prevent random&waypoint movement for passive creatures
        else if (combatMovementAllowed && !unit->IsInCombat())
            unit->GetMotionMaster()->Initialize();
    }

    if (unit->ToCreature()->AI())
        unit->ToCreature()->AI()->MovementInform(EFFECT_MOTION_TYPE, m_Id);
}

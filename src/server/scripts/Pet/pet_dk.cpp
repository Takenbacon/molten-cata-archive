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

/*
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "npc_pet_dk_".
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "CombatAI.h"
#include "Cell.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "ObjectVisitors.hpp"

class npc_pet_dk_ebon_gargoyle : public CreatureScript
{
    class ai_impl : public CasterAI
    {
        enum
        {
            SUMMON_GARGOYLE_1 = 49206,
            SUMMON_GARGOYLE_2 = 50514,
            DISMISS_GARGOYLE  = 50515,
            SPELL_DK_SANCTUARY = 54661
        };

    public:
        ai_impl(Creature* creature)
            : CasterAI(creature)
            , despawnTimer()
            , init()
        { }

        uint32 despawnTimer;
        bool init;

        void InitializeAI()
        {
            CasterAI::InitializeAI();
            ObjectGuid ownerGuid = me->GetOwnerGUID();
            if (!ownerGuid)
                return;
            // Not needed to be despawned now
            despawnTimer = 0;
            init = false;

            me->SetCanFly(true);
            me->ApplyModFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE, true);
            me->CastSpell(me, 54661, true);
            me->SetReactState(REACT_PASSIVE);
            me->SetSpeed(MOVE_RUN, 0.75f, true);
            Position pos;
            me->GetOwner()->GetContactPoint(me, pos.m_positionX, pos.m_positionY, pos.m_positionZ);
            me->GetMotionMaster()->MoveLand(0, pos);
            me->SetMovementLocked(true);
        }

        void JustDied(Unit* /*killer*/) override
        {
            // Stop Feeding Gargoyle when it dies
            if (Unit* owner = me->GetOwner())
                owner->RemoveAurasDueToSpell(SUMMON_GARGOYLE_2);
        }

        // Fly away when dismissed
        void SpellHit(Unit* source, SpellInfo const* spell) override
        {
            if (spell->Id != DISMISS_GARGOYLE || !me->IsAlive())
                return;

            Unit* owner = me->GetOwner();
            if (!owner || owner != source)
                return;

            TakeOffAndDespawn();
        }

        void TakeOffAndDespawn()
        {
            // remove other movements
            me->GetMotionMaster()->Clear();

            // Stop Fighting
            me->InterruptNonMeleeSpells(false);
            me->ApplyModFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE, true);

            // Sanctuary
            me->CastSpell(me, SPELL_DK_SANCTUARY, true);
            me->SetReactState(REACT_PASSIVE);

            // Fly Away
            me->SetCanFly(true);
            me->GetMotionMaster()->MoveTakeoff(1, me->GetPositionX()
                , me->GetPositionY()
                , me->GetPositionZ() + 20.0f);
            me->SetMovementLocked(true);
        }

        void EnterEvadeMode() override
        {
            if (me->IsInEvadeMode() || !me->IsAlive() || me->IsMovementLocked())
                return;

            Unit *owner = me->GetCharmerOrOwner();

            me->CombatStop(true);
            if (owner && !me->HasUnitState(UNIT_STATE_FOLLOW))
            {
                me->GetMotionMaster()->Clear(false);
                me->GetMotionMaster()->MoveFollow(owner, PET_FOLLOW_DIST, me->GetFollowAngle(), MOTION_SLOT_ACTIVE);
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (me->IsMovementLocked())
                return;

            if (!init && me->GetOwnerGUID() && !me->HasAuraType(SPELL_AURA_MOD_TAUNT))
            {
                // Find victim of Summon Gargoyle spell
                std::list<Unit*> targets;
                Trinity::AnyUnfriendlyUnitInObjectRangeCheck u_check(me, me, 30);
                Trinity::UnitListSearcher<Trinity::AnyUnfriendlyUnitInObjectRangeCheck> searcher(me, targets, u_check);
                Trinity::VisitAllNearbyObjects(me, 30, searcher);
                for (std::list<Unit*>::const_iterator iter = targets.begin(); iter != targets.end(); ++iter)
                {
                    if ((*iter)->GetAura(SUMMON_GARGOYLE_1, me->GetOwnerGUID()))
                    {
                        me->Attack((*iter), false);
                        break;
                    }
                }
                init = true;
            }

            if (me->HasAuraType(SPELL_AURA_MOD_TAUNT))
                init = false;

            if (despawnTimer > 0)
            {
                if (despawnTimer > diff)
                    despawnTimer -= diff;
                else
                    TakeOffAndDespawn();
                return;
            }

            CasterAI::UpdateAI(diff);
        }

        void MovementInform(uint32 type, uint32 id) override
        {
            // Receives notification when pet reaches stay or follow owner
            switch (type)
            {
                case EFFECT_MOTION_TYPE:
                {
                    switch (id)
                    {
                        case 0:
                        {
                            me->SetMovementLocked(false);
                            me->RemoveAura(SPELL_DK_SANCTUARY);
                            me->SetReactState(REACT_AGGRESSIVE);
                            me->UpdateSpeed(MOVE_RUN, false);
                            me->SetCanFly(false);
                            EnterEvadeMode();
                            me->ApplyModFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE, false);
                            break;
                        }
                        case 1:
                        {
                            me->DespawnOrUnsummon();
                            break;
                        }
                    }
                break;
            }
            default:
                break;
            }
        }
    };

public:
    npc_pet_dk_ebon_gargoyle()
        : CreatureScript("npc_pet_dk_ebon_gargoyle")
    { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new ai_impl(creature);
    }
};

void AddSC_deathknight_pet_scripts()
{
    new npc_pet_dk_ebon_gargoyle();
}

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
 * Scriptnames of files in this file should be prefixed with "npc_pet_mag_".
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "CombatAI.h"
#include "Pet.h"

class npc_pet_mage_mirror_image : public CreatureScript
{
    struct ai_impl : CasterAI
    {
        enum
        {
            CLONE_ME            = 45204,
            MASTERS_THREAT_LIST = 58838
        };

        ai_impl(Creature* creature)
            : CasterAI(creature)
        { }

        void Reset() override
        {
            Unit* owner = me->GetOwner();
            if (!owner)
                return;

            // Inherit Master's Threat List (not yet implemented)
            owner->CastSpell((Unit*)NULL, MASTERS_THREAT_LIST, true);
            // here mirror image casts on summoner spell (not present in client dbc) 49866
            // here should be auras (not present in client dbc): 35657, 35658, 35659, 35660 selfcasted by mirror images (stats related?)
            // Clone Me!
            owner->CastSpell(me, CLONE_ME, me->GetEntry() == 53438 ? true : false);
            me->CastSpell(owner, 41055, true);
            me->CastSpell(owner, 45206, true);
        }

        // Do not reload Creature templates on evade mode enter - prevent visual lost
        void EnterEvadeMode() override
        {
            if (me->IsInEvadeMode() || !me->IsAlive())
                return;

            Unit* owner = me->GetCharmerOrOwner();

            me->CombatStop(true);
            if (owner && !me->HasUnitState(UNIT_STATE_FOLLOW))
            {
                me->GetMotionMaster()->Clear(false);
                me->GetMotionMaster()->MoveFollow(owner, PET_FOLLOW_DIST, me->GetFollowAngle(), MOTION_SLOT_ACTIVE);
            }
        }
    };

public:
    npc_pet_mage_mirror_image()
        : CreatureScript("npc_pet_mage_mirror_image")
    { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new ai_impl(creature);
    }
};

void AddSC_mage_pet_scripts()
{
    new npc_pet_mage_mirror_image();
}

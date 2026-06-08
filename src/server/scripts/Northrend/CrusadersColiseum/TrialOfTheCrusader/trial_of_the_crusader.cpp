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

#include "ScriptMgr.h"
#include "trial_of_the_crusader.h"

class npc_trial_of_the_crusader_announcer : public CreatureScript
{
    public:
        npc_trial_of_the_crusader_announcer() : CreatureScript("npc_trial_of_the_crusader_announcer") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void sGossipSelect(Player* player, uint32 /*sender*/, uint32 action) override
            {
                if (action != 0)
                {
                    player->CLOSE_GOSSIP_MENU();

                    if (InstanceScript* instance = me->GetInstanceScript())
                        instance->DoAction(action);

                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    me->GetMotionMaster()->MoveSplinePath(1, false, true, 0.f, false, false);
                    me->DespawnOrUnsummon(me->GetSplineDuration());
                }
            }
        };
};

void AddSC_trial_of_the_crusader()
{
    new npc_trial_of_the_crusader_announcer();
}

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

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "Player.h"

#define FIRST_ENGINEER_SAY_1 "Ready for inspection, sir!"
#define FIRST_ENGINEER_SAY_2 "See that? Ironclad!"
#define SECOND_ENGINEER_SAY_1 "This baby is all mine! I call her, \"The Throttler.\""
#define SECOND_ENGINEER_SAY_2 "That's right. Takes a lickin' but keeps on kickin' butt!"
#define THIRD_ENGINEER_SAY_1 "Ready for inspection! ...Be gentle."
#define THIRD_ENGINEER_SAY_2 "Uh oh. Um. Oops."
#define THIRD_ENGINEER_SAY_3 "Look, look, it's okay! It's just a tiny little glitch. See?"
#define SIEGEWORKERS_SAY_1 "We'll get right on this, sir!"
#define SIEGEWORKERS_SAY_2 "Yes sir! Right away, sir!"
#define SIEGEWORKERS_SAY_3 "We're on it!"
#define DEMOLISHER_FALL "The demolisher falls apart when inspected."

class npc_hellscream_demolisher : public CreatureScript
{
public:
    npc_hellscream_demolisher() : CreatureScript("npc_hellscream_demolisher") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_hellscream_demolisherAI (creature);
    }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        player->CastSpell(creature, 79545, false);
        return true;
    }

    struct npc_hellscream_demolisherAI : public ScriptedAI
    {
        npc_hellscream_demolisherAI(Creature* c) : ScriptedAI(c) { }

        uint32 cooldown;

        void Reset() { cooldown = 0; }

        void UpdateAI(uint32 diff) override
        {
            if (cooldown < diff)
                cooldown = 0;
            else cooldown -= diff;
        }

        void MoveInLineOfSight(Unit* who)
        {
            ScriptedAI::MoveInLineOfSight(who);

            if(who->GetDistance(me) > 6.0f || cooldown > 0)
                return;

            if (Player * player = who->ToPlayer())
            {
                if (player->GetQuestStatus(26294) == QUEST_STATUS_INCOMPLETE)
                {
                    cooldown = 20000;
                    Creature* Chief = GetClosestCreatureWithEntry(me, 42671, 6.0f);
                    if (!Chief)
                        return;

                    switch(me->GetSpawnId())
                    {
                        case 239568: Chief->MonsterSay(FIRST_ENGINEER_SAY_1, 0, ObjectGuid::Empty); break;
                        case 242645/*16451988*/: Chief->MonsterSay(SECOND_ENGINEER_SAY_1, 0, ObjectGuid::Empty); break;
                        case 239493: Chief->MonsterSay(THIRD_ENGINEER_SAY_1, 0, ObjectGuid::Empty); break;
                    }
                }
            }
        }

        void SpellHit(Unit* pCaster, const SpellInfo * spell)
        {
            if (spell->Id == 79545 && pCaster->GetTypeId() == TYPEID_PLAYER)
            {
                Creature* Chief = GetClosestCreatureWithEntry(me, 42671, 6.0f);
                if (!Chief)
                    return;

                if(me->GetSpawnId() == 239493)
                {
                    static_cast<Player*>(pCaster)->KilledMonsterCredit(42674);
                    me->Kill(me);
                    Chief->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    Chief->MonsterSay(THIRD_ENGINEER_SAY_2, 0, ObjectGuid::Empty);
                }
                else if (me->GetSpawnId() == 239568)
                    Chief->MonsterSay(FIRST_ENGINEER_SAY_2, 0, ObjectGuid::Empty);
                else if (me->GetSpawnId() == 242645)
                    Chief->MonsterSay(SECOND_ENGINEER_SAY_2, 0, ObjectGuid::Empty);
            }
        }
    };
};

class npc_demolisher_chief : public CreatureScript
{
public:
    npc_demolisher_chief() : CreatureScript("npc_demolisher_chief") { }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        player->KilledMonsterCredit(42675);
        creature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
        creature->ForcedDespawn(10000);
        creature->CastSpell(creature, 79568, true, NULL, NULL, player->GetGUID());
        return true;
    }
};

void AddSC_orgrimmar()
{
    new npc_hellscream_demolisher();
    new npc_demolisher_chief();
}

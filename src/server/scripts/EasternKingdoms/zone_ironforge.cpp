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

/* ScriptData
SDName: Ironforge
SD%Complete: 0
SDComment:
SDCategory: Ironforge
EndScriptData */

/* ContentData
EndContentData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "Player.h"

/*######
# npc_daryl_riknussun
######*/

class npc_daryl_riknussun : public CreatureScript
{
public:
    npc_daryl_riknussun() : CreatureScript("npc_daryl_riknussun") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_daryl_riknussunAI(creature);
    }

    struct npc_daryl_riknussunAI : public ScriptedAI
    {
        npc_daryl_riknussunAI(Creature* creature) : ScriptedAI(creature) { }

        void MoveInLineOfSight(Unit* who)
        {
            if (me->IsWithinDistInMap(who, 10.0f))
            {
                if (Player* player = who->ToPlayer())
                    if (player->HasAura(99491))
                    {
                        player->KilledMonsterCredit(53574);
                        player->RemoveAura(99491);
                    }
            }
        }
    };
};

enum LiveBait
{
    QUEST_LIVE_BAIT             = 29347,
    SPELL_LIVE_BAIT_AURA        = 99424,
    SPELL_GRIMNURS_BAIT_AURA    = 99435,
    SPELL_CRAYFISH_VEHICLE      = 99425,
    SPELL_REMOVE_CRAYFISH_AURAS = 99466,
    NPC_COLD_WATER_CRAYFISH     = 53540,
    LIVE_BAIT_CREDIT            = 53551,
};

class AreaTrigger_at_helms_bed_lake : public AreaTriggerScript
{
    public:
        AreaTrigger_at_helms_bed_lake()
            : AreaTriggerScript("at_helms_bed_lake") { }

        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
        {
            if (player->GetQuestStatus(QUEST_LIVE_BAIT) == QUEST_STATUS_INCOMPLETE && player->HasAura(SPELL_GRIMNURS_BAIT_AURA))
            {
                player->CastSpell(player, SPELL_LIVE_BAIT_AURA, true);
                if (Creature* fish = player->SummonCreature(NPC_COLD_WATER_CRAYFISH, player->GetPositionX(), player->GetPositionZ(), player->GetPositionZ()))
                    player->CastSpell(fish, SPELL_CRAYFISH_VEHICLE, true);
            }
            return true;
        }
};

class npc_cook_ghilm : public CreatureScript
{
public:
    npc_cook_ghilm() : CreatureScript("npc_cook_ghilm") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_cook_ghilmAI(creature);
    }

    struct npc_cook_ghilmAI : public ScriptedAI
    {
        npc_cook_ghilmAI(Creature* creature) : ScriptedAI(creature) { }

        void MoveInLineOfSight(Unit* who) override
        {
            if (me->IsWithinDistInMap(who, 6.0f))
            {
                if (Player* player = who->ToPlayer())
                    if (player->HasAura(SPELL_LIVE_BAIT_AURA))
                    {
                        player->KilledMonsterCredit(LIVE_BAIT_CREDIT);
                        player->CastSpell(player, SPELL_REMOVE_CRAYFISH_AURAS, true);
                    }
            }
            ScriptedAI::MoveInLineOfSight(who);
        }
    };
};

void AddSC_ironforge()
{
    new npc_daryl_riknussun();
    new AreaTrigger_at_helms_bed_lake();
    new npc_cook_ghilm();
}

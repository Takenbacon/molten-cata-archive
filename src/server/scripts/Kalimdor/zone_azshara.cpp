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

#define AWOL_POS_1 "I'm sorry, sir!"
#define AWOL_POS_2_F "It won't happen again, ma'am."
#define AWOL_POS_2_M "It won't happen again, sir."

#define AWOL_NEG_1 "You're no superior of mine!"
#define AWOL_NEG_2 "You want some of this!?"

#define AWOL_DEF_1 "You cheat."
#define AWOL_DEF_2 "You fight well! I hope to have you by my side in the highlands."

class npc_awol_grunt : public CreatureScript
{
public:
    npc_awol_grunt() : CreatureScript("npc_awol_grunt") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_awol_gruntAI (creature);
    }

    struct npc_awol_gruntAI : public ScriptedAI
    {
        npc_awol_gruntAI(Creature* c) : ScriptedAI(c) { }

        void SpellHit(Unit* caster, const SpellInfo * spell)
        {
            if(spell->Id == 80017 && caster->GetTypeId() == TYPEID_PLAYER)
            {
                if(caster->ToPlayer()->GetQuestStatus(26374) != QUEST_STATUS_INCOMPLETE)
                    return;

                if(urand(0, 2))
                {
                    me->ForcedDespawn(2000);
                    me->MonsterSay(urand(0, 1) ? AWOL_POS_1 : caster->getGender() == GENDER_MALE ? AWOL_POS_2_M : AWOL_POS_2_F, 0, ObjectGuid::Empty);
                    caster->ToPlayer()->KilledMonsterCredit(42893);
                }
                else
                {
                    me->setFaction(14);
                    me->AI()->AttackStart(caster);
                    me->MonsterSay(urand(0, 1) ? AWOL_NEG_1 : AWOL_NEG_2, 0, ObjectGuid::Empty);
                }
            }
        }

        void DamageTaken(Unit* attacker, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (me->GetHealthPct() < 30)
            {
                if (Player * player = attacker->GetCharmerOrOwnerPlayerOrPlayerItself())
                {
                    me->MonsterSay(urand(0, 1) ? AWOL_DEF_1 : AWOL_DEF_2, 0, ObjectGuid::Empty);
                    player->KilledMonsterCredit(42893);
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();
                    me->RestoreFaction();
                    me->ForcedDespawn(2000);
                }
            }
        }
    };
};

#define FOREMAN_GOSSIP_HELLO "Nobody shorts Garrosh Hellscream. You finish those ships - and finish them right - or this gets personal."
static const char* FOREMAN_TEXT[7] =
{
    "Nobody tells me how to run my business here.",
    "It was just a couple of rivets. That ship had plenty!",
    "I'm sure it would've been seaworthy in calm waters.",
    "Less rivets mean a cleaner environment!",
    "...can we settle this with cash?",
    "Okay okay, stop! Stop! You make a compelling argument.",
    "I'll double the worker shifts and put in my own money to get those ships seaworthy and back on schedule. Count on it!"
};

class npc_bilgewater_foreman : public CreatureScript
{
public:
    npc_bilgewater_foreman() : CreatureScript("npc_bilgewater_foreman") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_bilgewater_foremanAI (creature);
    }

    struct npc_bilgewater_foremanAI : public ScriptedAI
    {
        npc_bilgewater_foremanAI(Creature* c) : ScriptedAI(c) { }

        uint8 health_pct;

        void Reset()
        {
            health_pct = 30;
            me->RestoreFaction();
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            Player * player = attacker->GetCharmerOrOwnerPlayerOrPlayerItself();
            if(!player)
                return;

            if (me->GetHealthPct() < 20)
            {
                damage = 0;
                player->KilledMonsterCredit(42798);
                me->MonsterSay(FOREMAN_TEXT[6], 0, ObjectGuid::Empty);
                me->RestoreFaction();
                EnterEvadeMode();
                return;
            }

            if(me->GetHealthPct() < (100-health_pct))
            {
                uint8 text = (health_pct / 10) - 2;
                me->MonsterSay(FOREMAN_TEXT[text], 0, ObjectGuid::Empty);
                health_pct += 10;
            }
        }
    };

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
    {
        player->PlayerTalkClass->ClearMenus();
        if (action == GOSSIP_ACTION_INFO_DEF+1)
        {
            player->CLOSE_GOSSIP_MENU();
            creature->MonsterSay(FOREMAN_TEXT[0], 0, ObjectGuid::Empty);
            creature->setFaction(14);
            creature->AI()->AttackStart(player);
        }
        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (player->GetQuestStatus(26337) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, FOREMAN_GOSSIP_HELLO, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF+1);

        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());

        return true;
    }
};

enum ProLiberation
{
    NPC_BILGEWATER_LABORER                           = 36722,
};

class go_twilight_cage : public GameObjectScript
{
public:
    go_twilight_cage() : GameObjectScript("go_twilight_cage") { }

    bool OnGossipHello(Player* player, GameObject* go)
    {
        go->UseDoorOrButton();
        if (Creature* prisoner = go->FindNearestCreature(NPC_BILGEWATER_LABORER, 5.0f))
        {
            if (player)
            {
                player->KilledMonsterCredit(NPC_BILGEWATER_LABORER);
                prisoner->DespawnOrUnsummon(6000);
            }
        }
        return true;
    }
};

enum eGormungan
{
    QUEST_BEFRIENDING_GIANTS                = 14377,
    BEFRIENDING_GIANTS_CREDIT               = 36333,
    GORMUNGAN_GOSSIP_TEXT_ID                = 14945,
};

static const std::string texts[7] =
{
    "I brought you something to eat.",
    "Do you know anything about azsharite?",
    "Those piles of blue-ish crystals we find on the gorund. <Gormungan's laugh, deep and long, rumbles the ground and causes distant rockslides.> ",
    "So the giants have been dropping the azsharite? But where does it come from?",
    "It's ... your droppings!? And the goblins have been running around scooping it up?",
    "How often do you, uh, \"go?\"",
    "15 to 25 years? Assistant Greely isn't going to want to hear that!"
};

class npc_gormungan : public CreatureScript
{
    public:
        npc_gormungan() : CreatureScript("npc_gormungan") { }

        bool OnGossipHello(Player* pPlayer, Creature* pCreature)
        {
            if (pPlayer->GetQuestStatus(QUEST_BEFRIENDING_GIANTS) == QUEST_STATUS_INCOMPLETE)
            {
                pPlayer->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, texts[0], GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
                pPlayer->SEND_GOSSIP_MENU(GORMUNGAN_GOSSIP_TEXT_ID, pCreature->GetGUID());
            }
            else
                pPlayer->SEND_GOSSIP_MENU(pPlayer->GetGossipTextId(pCreature), pCreature->GetGUID());

            return true;
        }

        bool OnGossipSelect(Player* pPlayer, Creature* pCreature, uint32 /*uiSender*/, uint32 uiAction)
        {
            pPlayer->PlayerTalkClass->ClearMenus();
            if (uiAction > GOSSIP_ACTION_INFO_DEF)
            {
                if (uiAction > GOSSIP_ACTION_INFO_DEF + 6)
                    pPlayer->KilledMonsterCredit(BEFRIENDING_GIANTS_CREDIT);
                else
                    pPlayer->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, texts[uiAction-GOSSIP_ACTION_INFO_DEF], GOSSIP_SENDER_MAIN, uiAction + 1);

                pPlayer->SEND_GOSSIP_MENU(GORMUNGAN_GOSSIP_TEXT_ID + uiAction - GOSSIP_ACTION_INFO_DEF , pCreature->GetGUID());
            }
        return true;
    }
};


void AddSC_azshara()
{
    new npc_awol_grunt();
    new npc_bilgewater_foreman();
    new go_twilight_cage();
    new npc_gormungan();
}

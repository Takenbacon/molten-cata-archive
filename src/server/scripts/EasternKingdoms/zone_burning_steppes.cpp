/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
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

/* ScriptData
SDName: Burning_Steppes
SD%Complete: 0
SDComment:
SDCategory: Burning Steppes
EndScriptData */


#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "Player.h"
#include "SpellAuraEffects.h"

static const std::string GOSSIP_OPTIONS[17] =
{
    "Investigate the hides",
    "",
    "",
    "",
    "Take one hide.",
    "Take two hides.",
    "Take three hides.",
    "Take four hides.",

    "Take one handfuls of mud.",
    "Take two handfuls of mud.",
    "Take three handfuls of mud.",
    "Take four handfuls of mud.",

    "Take one spool of thread.",
    "Take two spools of thread.",
    "Take three spools of thread.",
    "Take four spools of thread.",
};

static const uint32 questToRace[12] =
{
    /*QUEST_RACE_NONE             =*/ 0,
    /*QUEST_RACE_HUMAN            =*/ 28202,
    /*QUEST_RACE_ORC              =*/ 28428,
    /*QUEST_RACE_DWARF            =*/ 28202,
    /*QUEST_RACE_NIGHTELF         =*/ 28205,
    /*QUEST_RACE_UNDEAD_PLAYER    =*/ 28428,
    /*QUEST_RACE_TAUREN           =*/ 28429,
    /*QUEST_RACE_GNOME            =*/ 28204,
    /*QUEST_RACE_TROLL            =*/ 28431,
    /*QUEST_RACE_GOBLIN           =*/ 28430,
    /*QUEST_RACE_BLOODELF         =*/ 28431,
    /*QUEST_RACE_DRANEI           =*/ 28203, // worgen too
};

static const uint32 materialsToRace[12] =
{
    /*QUEST_RACE_NONE             =*/ 0,
    /*QUEST_RACE_HUMAN            =*/ ((2<<(1 << 2)) + (2<<(1 << 4)) + (2<<(1 << 2))),
    /*QUEST_RACE_ORC              =*/ ((2<<(1 << 2)) + (2<<(1 << 4)) + (2<<(1 << 2))),
    /*QUEST_RACE_DWARF            =*/ ((2<<(1 << 2)) + (2<<(1 << 4)) + (2<<(1 << 2))),
    /*QUEST_RACE_NIGHTELF         =*/ ((2<<(1 << 3)) + (2<<(1 << 2)) + (2<<(1 << 1))),
    /*QUEST_RACE_UNDEAD_PLAYER    =*/ ((2<<(1 << 2)) + (2<<(1 << 4)) + (2<<(1 << 2))),
    /*QUEST_RACE_TAUREN           =*/ ((2<<(1 << 4)) + (2<<(1 << 1)) + (2<<(1 << 3))),
    /*QUEST_RACE_GNOME            =*/ ((2<<(1 << 1)) + (2<<(1 << 3)) + (2<<(1 << 4))),
    /*QUEST_RACE_TROLL            =*/ ((2<<(1 << 3)) + (2<<(1 << 2)) + (2<<(1 << 1))),
    /*QUEST_RACE_GOBLIN           =*/ ((2<<(1 << 1)) + (2<<(1 << 3)) + (2<<(1 << 4))),
    /*QUEST_RACE_BLOODELF         =*/ ((2<<(1 << 3)) + (2<<(1 << 2)) + (2<<(1 << 1))),
    /*QUEST_RACE_DRANEI           =*/ ((2<<(1 << 4)) + (2<<(1 << 1)) + (2<<(1 << 3))), // worgen too
};


enum tailorsTable
{
    TABLE_TEXT                  = 17383,
    SPELL_DUMMY_AURA            = 92571,
};

class go_tailors_table : public GameObjectScript
{
public:
    go_tailors_table() : GameObjectScript("go_tailors_table") { }


    bool OnGossipHello(Player* player, GameObject* go) override
    {
        if (go->GetGoType() == GAMEOBJECT_TYPE_QUESTGIVER) /* != GAMEOBJECT_TYPE_QUESTGIVER) */
            player->PrepareQuestMenu(go->GetGUID()); /* return true*/

        uint8 race = player->getRace();
        if (race == RACE_WORGEN)
            race = RACE_DRAENEI;

        uint32 questId = questToRace[race];

        if (player->GetQuestStatus(questId) == QUEST_STATUS_INCOMPLETE)
        {
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_OPTIONS[0], GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 4);
            player->RemoveAurasDueToSpell(SPELL_DUMMY_AURA, player->GetGUID());
            player->CastSpell(player, SPELL_DUMMY_AURA , true);
        }

        player->SEND_GOSSIP_MENU(TABLE_TEXT, go->GetGUID());

        return true;
    }

    bool OnGossipSelect(Player* player, GameObject* go, uint32 sender, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();

        if (action < GOSSIP_ACTION_INFO_DEF)
            return false;

        if (action <= GOSSIP_ACTION_INFO_DEF + 12) // There is no options further
            for (uint32 i = 0; i < 4; ++i)
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_OPTIONS[action - GOSSIP_ACTION_INFO_DEF + i] , i+1, action + 4); // jump by 4 sets

        // Save selected option into aura
        if (action > GOSSIP_ACTION_INFO_DEF + 4)
            if (AuraEffect * dummyAura = player->GetAuraEffect(SPELL_DUMMY_AURA , EFFECT_0))
                dummyAura->setUserData(dummyAura->userData() + (2 << ((1 << sender))));

        // Send text based on steps (action - 1000) / 4 is 1-4
        player->SEND_GOSSIP_MENU(TABLE_TEXT + (action - GOSSIP_ACTION_INFO_DEF) / 4, go->GetGUID());

        return true;
    }
};

class npc_thelaron_direneedle : public CreatureScript
{
public:
    npc_thelaron_direneedle() : CreatureScript("npc_thelaron_direneedle") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (AuraEffect const * const eff = player->GetAuraEffect(SPELL_DUMMY_AURA, EFFECT_0))
        {
            uint8 race = player->getRace();
            if (race == RACE_WORGEN)
                race = RACE_DRAENEI;

            // Check whether required materalis fit what player selected
            if (materialsToRace[race] == uint32(eff->userData()))
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I have brought you some hide, mud and thread", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        }

        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*Sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();

        if (action == GOSSIP_ACTION_INFO_DEF + 1)
        {
            player->KilledMonsterCredit(47910);
            player->CLOSE_GOSSIP_MENU();
            creature->MonsterSay("This... this is peftect! This disguise shall be my masterpiece!", 0, ObjectGuid::Empty);
        }

        return true;
    }
};


void AddSC_burning_steppes()
{
    new go_tailors_table();
    new npc_thelaron_direneedle();
}

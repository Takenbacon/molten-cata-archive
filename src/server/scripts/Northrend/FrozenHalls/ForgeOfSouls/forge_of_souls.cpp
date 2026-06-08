/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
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

#include "ScriptedGossip.h"
#include "forge_of_souls.h"

class at_forge_of_souls_exit_portal : public AreaTriggerScript
{
public:
    at_forge_of_souls_exit_portal() : AreaTriggerScript("at_forge_of_souls_exit_portal") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
    {
        WorldLocation position;

        if (InstanceScript* instance = player->GetInstanceScript())
        {
            if (instance->GetBossState(DATA_DEVOURER_OF_SOULS) == IN_PROGRESS)
                return false;

            if (instance->GetBossState(DATA_DEVOURER_OF_SOULS) == DONE)
                position = WorldLocation(658, 435.743f, 212.413f, 528.709f, 6.25646f);
            else
                position = WorldLocation(571, 5667.72f, 2007.19f, 798.042f, 2.31535f);

            player->TeleportTo(position);
        }

        return false;
    }
};

enum Events
{
    EVENT_INTRO_1           = 1,
    EVENT_INTRO_2,
    EVENT_INTRO_3,
    EVENT_INTRO_4,
    EVENT_INTRO_5,
    EVENT_INTRO_6,
    EVENT_INTRO_7,
    EVENT_INTRO_8,
};


#define GOSSIP_SYLVANAS_ITEM    "What would you have of me, Banshee Queen?"
#define GOSSIP_JAINA_ITEM       "What would you have of me, my lady?"

enum Yells
{
    SAY_JAINA_INTRO_1                           = 0,
    SAY_JAINA_INTRO_2                           = 1,
    SAY_JAINA_INTRO_3                           = 2,
    SAY_JAINA_INTRO_4                           = 3,
    SAY_JAINA_INTRO_5                           = 4,
    SAY_JAINA_INTRO_6                           = 5,
    SAY_JAINA_INTRO_7                           = 6,
    SAY_JAINA_INTRO_8                           = 7,

    SAY_SYLVANAS_INTRO_1                        = 0,
    SAY_SYLVANAS_INTRO_2                        = 1,
    SAY_SYLVANAS_INTRO_3                        = 2,
    SAY_SYLVANAS_INTRO_4                        = 3,
    SAY_SYLVANAS_INTRO_5                        = 4,
    SAY_SYLVANAS_INTRO_6                        = 5,
};

enum Misc
{
    GOSSIP_SPEECHINTRO                           = 13525,
    ACTION_INTRO,
};

struct ForgeOfSoulsIntroAI : public ScriptedAI
{
    ForgeOfSoulsIntroAI(Creature* creature) : ScriptedAI(creature)
    {
        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
        inIntro = false;
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_INTRO && !inIntro)
        {
            inIntro = false;
            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            events.ScheduleEvent(EVENT_INTRO_1, 1000);
        }
    }

    virtual void ExecuteEvent(uint32 eventId) { }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (uint32 eventId = events.ExecuteEvent())
            ExecuteEvent(eventId);

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

    void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
    {
        player->PlayerTalkClass->ClearMenus();
        player->CLOSE_GOSSIP_MENU();
        DoAction(ACTION_INTRO);
    }

    void sQuestAccept(Player* player, const Quest* quest) override
    {
        DoAction(ACTION_INTRO);
    }

protected:
    bool inIntro;
    EventMap events;
};

/**************************************** SYLVANAS ************************************/

class npc_sylvanas_fos : public CreatureScript
{
public:
    npc_sylvanas_fos() : CreatureScript("npc_sylvanas_fos") { }

    struct npc_sylvanas_fosAI : public ForgeOfSoulsIntroAI
    {
        npc_sylvanas_fosAI(Creature* creature) : ForgeOfSoulsIntroAI(creature) { }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_INTRO_1:
                    Talk(SAY_SYLVANAS_INTRO_1);
                    events.ScheduleEvent(EVENT_INTRO_2, 11500);
                    break;
                case EVENT_INTRO_2:
                    Talk(SAY_SYLVANAS_INTRO_2);
                    events.ScheduleEvent(EVENT_INTRO_3, 10500);
                    break;
                case EVENT_INTRO_3:
                    Talk(SAY_SYLVANAS_INTRO_3);
                    events.ScheduleEvent(EVENT_INTRO_4, 9500);
                    break;
                case EVENT_INTRO_4:
                    Talk(SAY_SYLVANAS_INTRO_4);
                    events.ScheduleEvent(EVENT_INTRO_5, 10500);
                    break;
                case EVENT_INTRO_5:
                    Talk(SAY_SYLVANAS_INTRO_5);
                    events.ScheduleEvent(EVENT_INTRO_6, 9500);
                    break;
                case EVENT_INTRO_6:
                    Talk(SAY_SYLVANAS_INTRO_6);
                    // End of Intro
                    inIntro = false;
                    break;
            }
        }
    };

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SYLVANAS_ITEM, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SEND_GOSSIP_MENU(DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<npc_sylvanas_fosAI>(creature);
    }
};

/***************************************** JAINA **************************************/

class npc_jaina_fos : public CreatureScript
{
public:
    npc_jaina_fos() : CreatureScript("npc_jaina_fos") { }

    struct npc_jaina_fosAI: public ForgeOfSoulsIntroAI
    {
        npc_jaina_fosAI(Creature* creature) : ForgeOfSoulsIntroAI(creature) { }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (events.ExecuteEvent())
            {
                case EVENT_INTRO_1:
                    Talk(SAY_JAINA_INTRO_1);
                    events.ScheduleEvent(EVENT_INTRO_2, 8000);
                    break;
                case EVENT_INTRO_2:
                    Talk(SAY_JAINA_INTRO_2);
                    events.ScheduleEvent(EVENT_INTRO_3, 8500);
                    break;
                case EVENT_INTRO_3:
                    Talk(SAY_JAINA_INTRO_3);
                    events.ScheduleEvent(EVENT_INTRO_4, 8000);
                    break;
                case EVENT_INTRO_4:
                    Talk(SAY_JAINA_INTRO_4);
                    events.ScheduleEvent(EVENT_INTRO_5, 10000);
                    break;
                case EVENT_INTRO_5:
                    Talk(SAY_JAINA_INTRO_5);
                    events.ScheduleEvent(EVENT_INTRO_6, 8000);
                    break;
                case EVENT_INTRO_6:
                    Talk(SAY_JAINA_INTRO_6);
                    events.ScheduleEvent(EVENT_INTRO_7, 12000);
                    break;
                case EVENT_INTRO_7:
                    Talk(SAY_JAINA_INTRO_7);
                    events.ScheduleEvent(EVENT_INTRO_8, 8000);
                    break;
                case EVENT_INTRO_8:
                    Talk(SAY_JAINA_INTRO_8);
                    // End of Intro
                    inIntro = false;
                    break;
            }
        }
    };

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_JAINA_ITEM, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SEND_GOSSIP_MENU(DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<npc_jaina_fosAI>(creature);
    }
};

class spell_soul_sickness : public SpellScriptLoader
{
public:
    spell_soul_sickness() : SpellScriptLoader("spell_soul_sickness") { }

    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl);

        void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if (const AuraApplication* application = GetTargetApplication())
                if (application->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
                    if (Unit* target = GetTarget())
                        target->CastSpell(target, 69133, true);
        }

        void Register() override
        {
            OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_script_impl();
    }
};

void AddSC_forge_of_souls()
{
    new at_forge_of_souls_exit_portal();
    new npc_sylvanas_fos();
    new npc_jaina_fos();
    new spell_soul_sickness();
}

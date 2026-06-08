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

#include "ScriptedCreature.h"
#include "sunken_temple.h"

/*#####
# at_malfurion_Stormrage_trigger
#####*/

class at_malfurion_stormrage : public AreaTriggerScript
{
    public:
        at_malfurion_stormrage() : AreaTriggerScript("at_malfurion_stormrage") { }

        enum MalfurionMisc
        {
            NPC_MALFURION_STORMRAGE             = 15362,
            QUEST_ERANIKUS_TYRANT_OF_DREAMS     = 8733,
            QUEST_THE_CHARGE_OF_DRAGONFLIGHTS   = 8555,
        };

        bool OnTrigger(Player* player, const AreaTriggerEntry* /*at*/) override
        {
            if (player->GetInstanceScript() && !player->FindNearestCreature(NPC_MALFURION_STORMRAGE, 15.0f) &&
                player->GetQuestStatus(QUEST_THE_CHARGE_OF_DRAGONFLIGHTS) == QUEST_STATUS_REWARDED && player->GetQuestStatus(QUEST_ERANIKUS_TYRANT_OF_DREAMS) != QUEST_STATUS_REWARDED)
                player->SummonCreature(NPC_MALFURION_STORMRAGE, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(), -1.52f, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 100000);
            return false;
        }
};

class npc_hakkari_minion : public CreatureScript
{
public:
    npc_hakkari_minion() : CreatureScript("npc_hakkari_minion") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), corruptionTimer(0), randomMoveTimer(0) {}

        uint32 corruptionTimer;
        uint32 randomMoveTimer;

        void Reset() override
        {
            corruptionTimer = 3000;
            randomMoveTimer = 10000;
        }
        
        void InitializeAI() override
        {
            if (Player* player = me->SelectNearestPlayer(20.0f))
                AttackStart(player);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
            {
                if (randomMoveTimer)
                {
                    if (randomMoveTimer <= diff)
                    {
                        me->GetMotionMaster()->MoveRandom(10.0f);
                        randomMoveTimer = 0;
                    }
                    else
                        randomMoveTimer -= diff;
                }

                return;
            }

            if (corruptionTimer <= diff)
            {
                DoCastVictim(11672);    // Corruption
                corruptionTimer = 20000;
            }
            else
                corruptionTimer -= diff;

            DoMeleeAttackIfReady();
        }
    };
};

class npc_hakkari_bloodkeeper : public CreatureScript
{
public:
    npc_hakkari_bloodkeeper() : CreatureScript("npc_hakkari_bloodkeeper") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), shadowBoltTimer(0), randomMoveTimer(0) {}

        uint32 shadowBoltTimer;
        uint32 randomMoveTimer;

        void Reset() override
        {
            shadowBoltTimer = 0;
            randomMoveTimer = 10000;
        }

        void InitializeAI() override
        {
            if (Player* player = me->SelectNearestPlayer(20.0f))
                AttackStart(player);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
            {
                if (randomMoveTimer)
                {
                    if (randomMoveTimer <= diff)
                    {
                        me->GetMotionMaster()->MoveRandom(10.0f);
                        randomMoveTimer = 0;
                    }
                    else
                        randomMoveTimer -= diff;
                }

                return;
            }

            if (shadowBoltTimer <= diff)
            {
                DoCastVictim(12471);    // Shadow Bolt
                shadowBoltTimer = urand(3000, 5000);
            }
            else
                shadowBoltTimer -= diff;

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            DoMeleeAttackIfReady();
        }
    };
};

class npc_nightmare_suppressor : public CreatureScript
{
public:
    npc_nightmare_suppressor() : CreatureScript("npc_nightmare_suppressor") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), resetTimer(60000) {}

        uint32 resetTimer;

        void InitializeAI() override
        {
            me->SetReactState(REACT_DEFENSIVE);
            Talk(0);

            if (Creature* shade = me->FindNearestCreature(8440, 50.0f))
            {
                Position pos;
                shade->GetContactPoint(me, pos.m_positionX, pos.m_positionY, pos.m_positionZ, 12.0f);
                me->GetMotionMaster()->MoveSplinePoint(pos, 0.0f, false);
                me->m_Events.AddEvent(new DelayEventCastSpell(me, 12623, shade->GetGUID()), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
            {
                if (resetTimer <= diff)
                {
                    if (InstanceScript* instance = me->GetInstanceScript())
                        instance->SetData(DATA_HAKKAR_EVENT, FAIL);

                    me->DespawnOrUnsummon();
                }
                else
                    resetTimer -= diff;

                return;
            }

            DoMeleeAttackIfReady();
        }
    };
};

class npc_avatar_of_hakkar : public CreatureScript
{
public:
    npc_avatar_of_hakkar() : CreatureScript("npc_avatar_of_hakkar") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

        enum Hakkar
        {
            SAY_SPAWN                       = 0,
            SAY_SLAY                        = 1,
            SAY_DEATH                       = 2,

            SPELL_CAUSE_INSANITY            = 12888,
            SPELL_CURSE_OF_TONGUES          = 12889,
            SPELL_LASH                      = 31286,

            EVENT_CAUSE_INSANITY            = 1,
            EVENT_CURSE_OF_TONGUES          = 2,
            EVENT_LASH                      = 3
        };

        EventMap events;

        void InitializeAI() override
        {
            Talk(SAY_SPAWN);
        }

        void EnterEvadeMode() override
        {
            if (InstanceScript* instance = me->GetInstanceScript())
                instance->SetData(DATA_HAKKAR_EVENT, FAIL);

            ScriptedAI::EnterEvadeMode();
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(SAY_DEATH);

            if (InstanceScript* instance = me->GetInstanceScript())
                instance->SetData(DATA_HAKKAR_EVENT, DONE);
        }

        void KilledUnit(Unit* /*who*/) override
        {
            Talk(SAY_SLAY);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_CAUSE_INSANITY, 10000);
            events.ScheduleEvent(EVENT_CURSE_OF_TONGUES, 2000);
            events.ScheduleEvent(EVENT_LASH, 4000);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_CAUSE_INSANITY:
                        DoCast(SelectTarget(SELECT_TARGET_RANDOM, 1, 0.0f, true), SPELL_CAUSE_INSANITY);
                        events.ScheduleEvent(EVENT_CAUSE_INSANITY, 20000);
                        break;
                    case EVENT_CURSE_OF_TONGUES:
                        DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true), SPELL_CURSE_OF_TONGUES);
                        events.ScheduleEvent(EVENT_CURSE_OF_TONGUES, urand(10000, 20000));
                        break;
                    case EVENT_LASH:
                        DoCastVictim(SPELL_LASH);
                        events.ScheduleEvent(EVENT_LASH, 10000);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
};

/*#####
# go_atalai_statue
#####*/

class go_atalai_statue : public GameObjectScript
{
public:
    go_atalai_statue() : GameObjectScript("go_atalai_statue") { }

    bool OnGossipHello(Player* player, GameObject* go) override
    {
        if (InstanceScript* instance = player->GetInstanceScript())
            instance->SetData(EVENT_STATE, go->GetEntry());

        return false;
    }
};

class go_altar_of_hakkar : public GameObjectScript
{
public:
    go_altar_of_hakkar() : GameObjectScript("go_altar_of_hakkar") { }

    bool OnGossipSelect(Player* player, GameObject* go, uint32 /*sender*/, uint32 action) override
    {
        player->CLOSE_GOSSIP_MENU();

        if (InstanceScript* instance = player->GetInstanceScript())
            instance->SetData(REHEARSE_STATE, 1);

        return true;
    }
};

class go_sk_eternal_flame : public GameObjectScript
{
public:
    go_sk_eternal_flame() : GameObjectScript("go_sk_eternal_flame") { }

    bool OnGossipHello(Player* player, GameObject* go) override
    {
        if (InstanceScript* instance = player->GetInstanceScript())
            instance->SetData(DATA_HAKKAR_EVENT, SPECIAL);

        return false;
    }
};

class spell_sk_awaken_the_soulflayer : public SpellScriptLoader
{
public:
    spell_sk_awaken_the_soulflayer() : SpellScriptLoader("spell_sk_awaken_the_soulflayer") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleSendEvent(SpellEffIndex effIndex)
        {
            if (Unit* caster = GetCaster())
                if (InstanceScript* instance = caster->GetInstanceScript())
                    instance->SetData(DATA_HAKKAR_EVENT, IN_PROGRESS);
        };

        void Register() override
        {
            OnEffectHit += SpellEffectFn(spell_script_impl::HandleSendEvent, EFFECT_0, SPELL_EFFECT_SEND_EVENT);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

void AddSC_sunken_temple()
{
    new at_malfurion_stormrage();
    new npc_hakkari_minion();
    new npc_hakkari_bloodkeeper();
    new npc_nightmare_suppressor();
    new npc_avatar_of_hakkar();
    new go_atalai_statue();
    new go_altar_of_hakkar();
    new go_sk_eternal_flame();
    new spell_sk_awaken_the_soulflayer();
}

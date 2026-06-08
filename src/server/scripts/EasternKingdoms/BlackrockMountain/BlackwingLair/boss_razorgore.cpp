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
#include "GameObjectAI.h"
#include "CreatureTextMgr.h"
#include "blackwing_lair.h"

class boss_razorgore : public CreatureScript
{
    public:
        boss_razorgore() : CreatureScript("boss_razorgore") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, BOSS_RAZORGORE)
                , eggsDestroyed(false)
            { }

            enum
            {
                SAY_DEATH               = 3,

                SPELL_MINDCONTROL       = 42013,
                SPELL_CHANNEL           = 45537,
                SPELL_EGG_DESTROY       = 19873,

                SPELL_CLEAVE            = 22540,
                SPELL_WARSTOMP          = 24375,
                SPELL_FIREBALLVOLLEY    = 22425,
                SPELL_CONFLAGRATION     = 23023,

                EVENT_CLEAVE            = 1,
                EVENT_STOMP             = 2,
                EVENT_FIREBALL          = 3,
                EVENT_CONFLAGRATION     = 4
            };

            bool eggsDestroyed;

            void InitializeAI() override
            {
                me->AddExtraUnitMovementFlag(MOVEMENTFLAG2_NO_JUMPING);
                Reset();
            }

            void Reset() override
            {
                _Reset();
            }

            void EnterEvadeMode() override
            {
                instance->SetBossState(BOSS_RAZORGORE, FAIL);
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_EGGS_DESTROYED)
                {
                    eggsDestroyed = true;
                    me->RemoveAllAurasOnEvade();
                    me->SetHealth(me->GetMaxHealth());
                    me->CastSpell(me, 19818, false);

                    events.ScheduleEvent(EVENT_CLEAVE, 15000);
                    events.ScheduleEvent(EVENT_STOMP, 35000);
                    events.ScheduleEvent(EVENT_FIREBALL, 7000);
                    events.ScheduleEvent(EVENT_CONFLAGRATION, 12000);
                }
            }

            void AttackStart(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    BossAI::AttackStart(who);
            }

            void JustDied(Unit* /*killer*/) override
            {
                if (eggsDestroyed)
                {
                    _JustDied();
                    Talk(SAY_DEATH);
                    instance->SetData(DATA_RAZORGORE_EVENT, NOT_STARTED);
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdatePlayerVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_CLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, urand(7000, 10000));
                            break;
                        case EVENT_STOMP:
                            DoCastVictim(SPELL_WARSTOMP);
                            events.ScheduleEvent(EVENT_STOMP, urand(15000, 25000));
                            break;
                        case EVENT_FIREBALL:
                            DoCastVictim(SPELL_FIREBALLVOLLEY);
                            events.ScheduleEvent(EVENT_FIREBALL, urand(12000, 15000));
                            break;
                        case EVENT_CONFLAGRATION:
                            {
                                DoCastVictim(SPELL_CONFLAGRATION);

                                if (me->GetVictim() && me->EnsureVictim()->HasAura(SPELL_CONFLAGRATION))
                                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 100, true))
                                        me->TauntApply(target);

                                events.ScheduleEvent(EVENT_CONFLAGRATION, 30000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_razorgore_grethok_the_controller : public CreatureScript
{
    public:
        npc_razorgore_grethok_the_controller() : CreatureScript("npc_razorgore_grethok_the_controller") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    instance->SetData(DATA_RAZORGORE_EVENT, IN_PROGRESS);
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class go_razorgore_orb_of_domination : public GameObjectScript
{
    public:
        go_razorgore_orb_of_domination() : GameObjectScript("go_razorgore_orb_of_domination") { }

    private:
        bool OnGossipHello(Player* player, GameObject* go)
        {
            if (player->HasAura(23958))
                return true;

            return false;
        }
};

class go_razorgore_egg : public GameObjectScript
{
    public:
        go_razorgore_egg() : GameObjectScript("go_razorgore_egg") { }

    private:
        GameObjectAI* GetAI(GameObject* go) const override
        {
            return GetInstanceAI<go_script_impl>(go);
        }

        struct go_script_impl : public GameObjectAI
        {
            go_script_impl(GameObject* go) : GameObjectAI(go) { }

            enum
            {
                EVENT_DESPAWN   = 1,

                SAY_EGGS_BROKEN = 1,
            };

            EventMap events;

            bool GossipHello(Creature* creature) override
            {
                if (InstanceScript* instance = creature->GetInstanceScript())
                    instance->SetData(DATA_RAZORGORE_EVENT, SPECIAL);

                sCreatureTextMgr->SendChat(creature, SAY_EGGS_BROKEN);
                events.ScheduleEvent(EVENT_DESPAWN, 250);
                return false;
            }

            void UpdateAI(uint32 diff) override
            {
                if (events.Empty())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_DESPAWN)
                    go->Delete();
            }
        };
};

class spell_razorgore_dragon_orb : public SpellScriptLoader
{
    public:
        spell_razorgore_dragon_orb() : SpellScriptLoader("spell_razorgore_dragon_orb") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->CastSpell((Unit*)NULL, 19832, false);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_razorgore_possess : public SpellScriptLoader
{
    public:
        spell_razorgore_possess() : SpellScriptLoader("spell_razorgore_possess") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Creature* target = GetTarget()->ToCreature())
                    if (InstanceScript* instance = target->GetInstanceScript())
                        instance->SetData(DATA_RAZORGORE_ORB, NOT_STARTED);

                if (Unit* caster = GetCaster())
                    caster->CastSpell(caster, 23958, false);
            }

            void Register() override
            {
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_MOD_POSSESS, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_razorgore()
{
    new boss_razorgore();
    new npc_razorgore_grethok_the_controller();

    new go_razorgore_orb_of_domination();
    new go_razorgore_egg();

    new spell_razorgore_dragon_orb();
    new spell_razorgore_possess();
}

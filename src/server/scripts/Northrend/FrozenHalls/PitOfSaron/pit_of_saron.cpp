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

#include "ScriptedCreature.h"
#include "pit_of_saron.h"
#include "Vehicle.h"

class at_pos_event_triggers : public AreaTriggerScript
{
public:
    at_pos_event_triggers() : AreaTriggerScript("at_pos_event_triggers") { }

private:
    bool OnTrigger(Player* player, AreaTriggerEntry const* trigger) override
    {
        if (player->IsGameMaster())
            return false;

        if (InstanceScript* instance = player->GetInstanceScript())
        {
            switch (trigger->id)
            {
                case 5589:
                    instance->DoAction(ACTION_START_AMBUSH_EVENT);
                    break;
                case 5588:
                case 5599:
                case 5578:
                    instance->DoAction(ACTION_START_GAUNTLET_EVENT_1);
                    break;
                case 5579:
                    instance->DoAction(ACTION_START_GAUNTLET_EVENT_2);
                    break;
                case 5580:
                    instance->DoAction(ACTION_START_ICICLE_SHOWER);
                    break;
                case 5581:
                    instance->DoAction(ACTION_STOP_ICICLE_SHOWER);
                    break;
            }
        }

        return false;
    }
};

enum Spells
{
    // Ymirjar Flamebearer
    SPELL_FIREBALL              = 69583,
    SPELL_HELLFIRE              = 69586,
    SPELL_TACTICAL_BLINK        = 69584,

    // Iceborn Proto-Drake
    SPELL_FROST_BREATH          = 69527,

    // Geist Ambusher
    SPELL_LEAPING_FACE_MAUL     = 69504,

    // Tunnel Icicle
    SPELL_ICICLE_SUMMON         = 69424,
    SPELL_ICICLE_DAMAGE         = 69426,
    SPELL_ICICLE_FALL           = 69428
};

enum Events
{
    // Ymirjar Flamebearer
    EVENT_FIREBALL              = 1,
    EVENT_TACTICAL_BLINK        = 2
};

class npc_ymirjar_flamebearer : public CreatureScript
{
    public:
        npc_ymirjar_flamebearer() : CreatureScript("npc_ymirjar_flamebearer") { }

        struct npc_ymirjar_flamebearerAI: public ScriptedAI
        {
            npc_ymirjar_flamebearerAI(Creature* creature) : ScriptedAI(creature) { }

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                me->CallForHelp(20.0f);
                events.ScheduleEvent(EVENT_FIREBALL, 4000);
                events.ScheduleEvent(EVENT_TACTICAL_BLINK, 15000);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                while (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FIREBALL:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                DoCast(target, SPELL_FIREBALL);

                            events.RescheduleEvent(EVENT_FIREBALL, 5000);
                            break;
                        case EVENT_TACTICAL_BLINK:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                DoCast(target, SPELL_TACTICAL_BLINK);

                            DoCast(me, SPELL_HELLFIRE);
                            events.RescheduleEvent(EVENT_TACTICAL_BLINK, 12000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }

        private:
            EventMap events;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_ymirjar_flamebearerAI(creature);
        }
};

class npc_iceborn_protodrake : public CreatureScript
{
    public:
        npc_iceborn_protodrake() : CreatureScript("npc_iceborn_protodrake") { }

        struct npc_iceborn_protodrakeAI: public ScriptedAI
        {
            npc_iceborn_protodrakeAI(Creature* creature) : ScriptedAI(creature)
            {
                frostBreathCooldown = 5000;
            }

            void Reset() override
            {
                frostBreathCooldown = 5000;
            }

            void EnterCombat(Unit* /*who*/) override
            {
                if (Vehicle* vehicle = me->GetVehicleKit())
                    vehicle->RemoveAllPassengers();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (frostBreathCooldown < diff)
                {
                    DoCastVictim(SPELL_FROST_BREATH);
                    frostBreathCooldown = 10000;
                }
                else
                    frostBreathCooldown -= diff;

                DoMeleeAttackIfReady();
            }

        private:
            uint32 frostBreathCooldown;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_iceborn_protodrakeAI(creature);
        }
};

class npc_geist_ambusher : public CreatureScript
{
    public:
        npc_geist_ambusher() : CreatureScript("npc_geist_ambusher") { }

        struct npc_geist_ambusherAI: public ScriptedAI
        {
            npc_geist_ambusherAI(Creature* creature) : ScriptedAI(creature)
            {
                leapingFaceMaulCooldown = 9000;
            }

            void Reset() override
            {
                leapingFaceMaulCooldown = 9000;
            }

            void EnterCombat(Unit* who) override
            {
                if (who->GetTypeId() != TYPEID_PLAYER)
                    return;

                if (me->GetDistance(who) > 5.0f)
                    DoCast(who, SPELL_LEAPING_FACE_MAUL);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (leapingFaceMaulCooldown < diff)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, -5.0f, true))
                        DoCast(target, SPELL_LEAPING_FACE_MAUL);

                    leapingFaceMaulCooldown = urand(9000, 14000);
                }
                else
                    leapingFaceMaulCooldown -= diff;

                DoMeleeAttackIfReady();
            }

        private:
            uint32 leapingFaceMaulCooldown;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_geist_ambusherAI(creature);
        }
};

class npc_pos_invisible_icicle_trigger : public CreatureScript
{
public:
    npc_pos_invisible_icicle_trigger() : CreatureScript("npc_pos_invisible_icicle_trigger") { }

    struct creature_script_impl : public NullCreatureAI
    {
        creature_script_impl(Creature* creature) : NullCreatureAI(creature)
        {
            timer = 0;
        }

        void DoAction(int32 action) override
        {
            if (action == ACTION_START_ICICLE_SHOWER)
                timer = urand(1, 50000);
        }

        void UpdateAI(uint32 diff)
        {
            if (!timer)
                return;

            if (timer <= diff)
            {
                DoCast(SPELL_ICICLE_SUMMON);
                timer = urand(30000, 60000);
            }
            else
                timer -= diff;
        }

    private:
        uint32 timer;
    };

    CreatureAI *GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_pos_collapsing_icicle : public CreatureScript
{
public:
    npc_pos_collapsing_icicle() : CreatureScript("npc_pos_collapsing_icicle") { }

    struct creature_script_impl : public NullCreatureAI
    {
        creature_script_impl(Creature* creature) : NullCreatureAI(creature)
        {
            instance = me->GetInstanceScript();
            timer = 2500;
        }

        void SpellHitTarget(Unit* target, const SpellInfo* spell)
        {
            if (target && spell && target->GetTypeId() == TYPEID_PLAYER && spell->Id == 70827 && instance)
                instance->DoAction(ACTION_ICICLE_HIT_PLAYER);
        }

        void UpdateAI(uint32 diff)
        {
            if (timer)
            {
                if (timer <= diff)
                {
                    DoCast(SPELL_ICICLE_FALL);
                    DoCast(me, SPELL_ICICLE_DAMAGE, true);
                    timer = 0;
                }
                else
                    timer -= diff;
            }
        }

    private:
        InstanceScript* instance;
        uint32 timer;
    };

    CreatureAI *GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_pos_freed_slave : public CreatureScript
{
public:
    npc_pos_freed_slave() : CreatureScript("npc_pos_freed_slave") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (damage > me->GetHealth() && attacker->GetEntry() != NPC_SINDRAGOSA)
            {
                damage = 0;
                me->SetHealth(me->GetMaxHealth());
            }
        }
    };

    CreatureAI *GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class spell_trash_npc_glacial_strike : public SpellScriptLoader
{
    public:
        spell_trash_npc_glacial_strike() : SpellScriptLoader("spell_trash_npc_glacial_strike") { }

        class spell_trash_npc_glacial_strike_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_trash_npc_glacial_strike_AuraScript);

            void PeriodicTick(AuraEffect const* /*aurEff*/)
            {
                if (GetTarget()->IsFullHealth())
                {
                    GetTarget()->RemoveAura(GetId(), ObjectGuid::Empty, 0, AURA_REMOVE_BY_ENEMY_SPELL);
                    PreventDefaultAction();
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_trash_npc_glacial_strike_AuraScript::PeriodicTick, EFFECT_2, SPELL_AURA_PERIODIC_DAMAGE_PERCENT);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_trash_npc_glacial_strike_AuraScript();
        }
};

void AddSC_pit_of_saron()
{
    new at_pos_event_triggers();
    new npc_ymirjar_flamebearer();
    new npc_iceborn_protodrake();
    new npc_geist_ambusher();
    new npc_pos_invisible_icicle_trigger;
    new npc_pos_collapsing_icicle;
    new npc_pos_freed_slave();
    new spell_trash_npc_glacial_strike();
}

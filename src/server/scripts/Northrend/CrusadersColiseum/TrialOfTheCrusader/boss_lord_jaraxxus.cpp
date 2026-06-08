/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2006-2010 ScriptDev2 <https://scriptdev2.svn.sourceforge.net/>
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

enum Yells
{
    SAY_INTRO                           = 0,
    SAY_AGGRO                           = 1,
    EMOTE_LEGION_FLAME                  = 2,
    EMOTE_NETHER_PORTAL                 = 3,
    SAY_MISTRESS_OF_PAIN                = 4,
    EMOTE_INCINERATE                    = 5,
    SAY_INCINERATE                      = 6,
    EMOTE_INFERNAL_ERUPTION             = 7,
    SAY_INFERNAL_ERUPTION               = 8,
    SAY_KILL_PLAYER                     = 9,
    SAY_DEATH                           = 10,
    SAY_BERSERK                         = 11,
};

enum Summons
{
    NPC_LEGION_FLAME                    = 34784,
    NPC_INFERNAL_VOLCANO                = 34813,
    NPC_FEL_INFERNAL                    = 34815, // immune to all CC on Heroic (stuns, banish, interrupt, etc)
    NPC_NETHER_PORTAL                   = 34825,
    NPC_MISTRESS_OF_PAIN                = 34826
};

enum BossSpells
{
    SPELL_LEGION_FLAME                  = 66197, // player should run away from raid because he triggers Legion Flame
    SPELL_LEGION_FLAME_EFFECT           = 66201, // used by trigger npc
    SPELL_NETHER_POWER                  = 66228, // +20% of spell damage per stack, stackable up to 5/10 times, must be dispelled/stealed
    SPELL_FEL_LIGHTING                  = 66528, // jumps to nearby targets
    SPELL_FEL_FIREBALL                  = 66532, // does heavy damage to the tank, interruptable
    SPELL_INCINERATE_FLESH              = 66237, // target must be healed or will trigger Burning Inferno
    SPELL_BURNING_INFERNO               = 66242, // triggered by Incinerate Flesh
    SPELL_INFERNAL_ERUPTION             = 66258, // summons Infernal Volcano
    SPELL_INFERNAL_ERUPTION_EFFECT      = 66252, // summons Felflame Infernal (3 at Normal and inifinity at Heroic)
    SPELL_NETHER_PORTAL                 = 66269, // summons Nether Portal
    SPELL_NETHER_PORTAL_EFFECT          = 66263, // summons Mistress of Pain (1 at Normal and infinity at Heroic)

    SPELL_BERSERK                       = 64238, // unused

    // Mistress of Pain spells
    SPELL_SHIVAN_SLASH                  = 67098,
    SPELL_SPINNING_STRIKE               = 66283,
    SPELL_MISTRESS_KISS                 = 66336,
    SPELL_FEL_INFERNO                   = 67047,
    SPELL_FEL_STREAK                    = 66494,
    SPELL_LORD_HITTIN                   = 66326,   // special effect preventing more specific spells be cast on the same player within 10 seconds
    SPELL_MISTRESS_KISS_DAMAGE_SILENCE  = 66359,
};

enum Events
{
    // Lord Jaraxxus
    EVENT_FEL_FIREBALL                  = 1,
    EVENT_FEL_LIGHTNING                 = 2,
    EVENT_INCINERATE_FLESH              = 3,
    EVENT_NETHER_POWER                  = 4,
    EVENT_LEGION_FLAME                  = 5,
    EVENT_SUMMONO_NETHER_PORTAL         = 6,
    EVENT_SUMMON_INFERNAL_ERUPTION      = 7,

    // Mistress of Pain
    EVENT_SHIVAN_SLASH                  = 8,
    EVENT_SPINNING_STRIKE               = 9,
    EVENT_MISTRESS_KISS                 = 10,
};

class boss_jaraxxus : public CreatureScript
{
    public:
        boss_jaraxxus() : CreatureScript("boss_jaraxxus") { }

    private:
        struct boss_jaraxxusAI : public BossAI
        {
            boss_jaraxxusAI(Creature* creature) : BossAI(creature, BOSS_JARAXXUS) { }

            void InitializeAI() override
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_PASSIVE);
                Reset();
            }

            void JustReachedHome() override
            {
                instance->SetBossState(BOSS_JARAXXUS, FAIL);
                DoCast(me, SPELL_JARAXXUS_CHAINS);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_PASSIVE);
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_READY_TO_FIGHT)
                {
                    me->RemoveAllAurasOnEvade();
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->SetInCombatWithZone();
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_INFERNAL_VOLCANO:
                        {
                            summoned->SetReactState(REACT_PASSIVE);

                            if (!IsHeroic())
                                summoned->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_PACIFIED);
                            else
                                summoned->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_PACIFIED);

                            summoned->CastSpell(summoned, SPELL_INFERNAL_ERUPTION_EFFECT, false, NULL, NULL, me->GetGUID());
                        }
                        break;
                    case NPC_NETHER_PORTAL:
                        {
                            summoned->SetReactState(REACT_PASSIVE);

                            if (!IsHeroic())
                                summoned->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_PACIFIED);
                            else
                                summoned->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_PACIFIED);

                            summoned->CastSpell(summoned, SPELL_NETHER_PORTAL_EFFECT, false, NULL, NULL, me->GetGUID());
                        }
                        break;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/)
            {
                summons.Despawn(summoned);

                switch (summoned->GetEntry())
                {
                    case NPC_INFERNAL_VOLCANO:
                    case NPC_NETHER_PORTAL:
                        summoned->DespawnOrUnsummon();
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_FEL_FIREBALL, 5000);
                events.ScheduleEvent(EVENT_FEL_LIGHTNING, urand(10000, 15000));
                events.ScheduleEvent(EVENT_INCINERATE_FLESH, urand(20000, 25000));
                events.ScheduleEvent(EVENT_NETHER_POWER, 40000);
                events.ScheduleEvent(EVENT_LEGION_FLAME, 30000);
                events.ScheduleEvent(EVENT_SUMMONO_NETHER_PORTAL, 20000);
                events.ScheduleEvent(EVENT_SUMMON_INFERNAL_ERUPTION, 80000);
            }

            void KilledUnit(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_KILL_PLAYER);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FEL_FIREBALL:
                            DoCastVictim(SPELL_FEL_FIREBALL);
                            events.ScheduleEvent(EVENT_FEL_FIREBALL, urand(10000, 15000));
                            return;
                        case EVENT_FEL_LIGHTNING:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true, -SPELL_LORD_HITTIN))
                                    DoCast(target, SPELL_FEL_LIGHTING);

                                events.ScheduleEvent(EVENT_FEL_LIGHTNING, urand(10000, 15000));
                            }
                            return;
                        case EVENT_INCINERATE_FLESH:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.0f, true, -SPELL_LORD_HITTIN))
                                {
                                    Talk(EMOTE_INCINERATE, target);
                                    Talk(SAY_INCINERATE);
                                    DoCast(target, SPELL_INCINERATE_FLESH);
                                }

                                events.ScheduleEvent(EVENT_INCINERATE_FLESH, urand(20000, 25000));
                            }
                            return;
                        case EVENT_NETHER_POWER:
                            me->CastCustomSpell(SPELL_NETHER_POWER, SPELLVALUE_AURA_STACK, RAID_MODE<uint32>(5, 10, 5, 10), me, true);
                            events.ScheduleEvent(EVENT_NETHER_POWER, 40000);
                            return;
                        case EVENT_LEGION_FLAME:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.0f, true, -SPELL_LORD_HITTIN))
                                {
                                    Talk(EMOTE_LEGION_FLAME, target);
                                    DoCast(target, SPELL_LEGION_FLAME);
                                }

                                events.ScheduleEvent(EVENT_LEGION_FLAME, 30000);
                            }
                            return;
                        case EVENT_SUMMONO_NETHER_PORTAL:
                            Talk(EMOTE_NETHER_PORTAL);
                            Talk(SAY_MISTRESS_OF_PAIN);
                            DoCast(SPELL_NETHER_PORTAL);
                            events.ScheduleEvent(EVENT_SUMMONO_NETHER_PORTAL, 120000);
                            return;
                        case EVENT_SUMMON_INFERNAL_ERUPTION:
                            Talk(EMOTE_INFERNAL_ERUPTION);
                            Talk(SAY_INFERNAL_ERUPTION);
                            DoCast(SPELL_INFERNAL_ERUPTION);
                            events.ScheduleEvent(EVENT_SUMMON_INFERNAL_ERUPTION, 120000);
                            return;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<boss_jaraxxusAI>(creature);
        }
};

class npc_fel_infernal : public CreatureScript
{
    public:
        npc_fel_infernal() : CreatureScript("npc_fel_infernal") { }

    private:
        struct npc_fel_infernalAI : public ScriptedAI
        {
            npc_fel_infernalAI(Creature* creature) : ScriptedAI(creature) { }

            uint32 felStreakTimer;

            void Reset() override
            {
                felStreakTimer = 30000;
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (felStreakTimer <= diff)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                        DoCast(target, SPELL_FEL_STREAK);

                    felStreakTimer = 30000;
                }
                else
                    felStreakTimer -= diff;

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<npc_fel_infernalAI>(creature);
        }
};

class npc_mistress_of_pain : public CreatureScript
{
    public:
        npc_mistress_of_pain() : CreatureScript("npc_mistress_of_pain") { }

    private:
        struct npc_mistress_of_painAI : public ScriptedAI
        {
            npc_mistress_of_painAI(Creature* creature) : ScriptedAI(creature) { }

            InstanceScript* instance;
            EventMap events;

            void InitializeAI() override
            {
                Reset();

                if (InstanceScript* instance = me->GetInstanceScript())
                    instance->SetData(DATA_MISTRESS_OF_PAIN_COUNT, INCREASE);
            }

            void Reset() override
            {
                events.ScheduleEvent(EVENT_SHIVAN_SLASH, 30000);
                events.ScheduleEvent(EVENT_SPINNING_STRIKE, 30000);

                if (IsHeroic())
                    events.ScheduleEvent(EVENT_MISTRESS_KISS, 15000);

                me->SetInCombatWithZone();
            }

            void JustDied(Unit* /*killer*/) override
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    instance->SetData(DATA_MISTRESS_OF_PAIN_COUNT, DECREASE);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHIVAN_SLASH:
                            DoCastVictim(SPELL_SHIVAN_SLASH);
                            events.ScheduleEvent(EVENT_SHIVAN_SLASH, 30000);
                            return;
                        case EVENT_SPINNING_STRIKE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                                    DoCast(target, SPELL_SPINNING_STRIKE);

                                events.ScheduleEvent(EVENT_SPINNING_STRIKE, 30000);
                            }
                            return;
                        case EVENT_MISTRESS_KISS:
                            DoCast(me, SPELL_MISTRESS_KISS);
                            events.ScheduleEvent(EVENT_MISTRESS_KISS, 30000);
                            return;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<npc_mistress_of_painAI>(creature);
        }
};

class spell_mistress_kiss : public SpellScriptLoader
{
    public:
        spell_mistress_kiss() : SpellScriptLoader("spell_mistress_kiss") { }

    private:
        class spell_mistress_kiss_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_mistress_kiss_AuraScript);

            void HandleDummyTick(AuraEffect const* /*aurEff*/)
            {
                Unit* caster = GetCaster();
                Unit* target = GetTarget();

                if (caster && target)
                {
                    if (target->HasUnitState(UNIT_STATE_CASTING))
                    {
                        caster->CastSpell(target, SPELL_MISTRESS_KISS_DAMAGE_SILENCE, true);
                        target->RemoveAurasDueToSpell(GetSpellInfo()->Id);
                    }
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_mistress_kiss_AuraScript::HandleDummyTick, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_mistress_kiss_AuraScript();
        }
};

class spell_mistress_kiss_area : public SpellScriptLoader
{
    public:
        spell_mistress_kiss_area() : SpellScriptLoader("spell_mistress_kiss_area") { }

    private:
        class spell_mistress_kiss_area_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_mistress_kiss_area_SpellScript);

            class MistressKissTargetSelector
            {
                public:
                    MistressKissTargetSelector() { }

                    bool operator()(WorldObject* unit) const
                    {
                        if (unit->GetTypeId() == TYPEID_PLAYER)
                            if (unit->ToPlayer()->getPowerType() == POWER_MANA)
                                return false;

                        return true;
                    }
            };

            void FilterTargets(WorldObjectList& targets)
            {
                // get a list of players with mana
                targets.remove_if(MistressKissTargetSelector());

                if (targets.empty())
                    return;

                WorldObject* target = Trinity::Containers::SelectRandomContainerElement(targets);
                targets.clear();
                targets.push_back(target);
            }

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                GetCaster()->CastSpell(GetHitUnit(), uint32(GetEffectValue()), true);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_mistress_kiss_area_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_mistress_kiss_area_SpellScript::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_mistress_kiss_area_SpellScript();
        }
};

void AddSC_boss_jaraxxus()
{
    new boss_jaraxxus();
    new npc_fel_infernal();
    new npc_mistress_of_pain();

    new spell_mistress_kiss();
    new spell_mistress_kiss_area();
}

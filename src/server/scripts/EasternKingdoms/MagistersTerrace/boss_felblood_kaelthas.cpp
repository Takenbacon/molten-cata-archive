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
#include "magisters_terrace.h"

enum Says
{
    SAY_INTRO_1                 = 0,
    SAY_INTRO_2,
    SAY_PHOENIX,
    SAY_FLAMESTRIKE,
    SAY_GRAVITY_LAPSE,
    SAY_TIRED,
    SAY_RECAST_GRAVITY,
    SAY_DEATH,
};

enum Spells
{
    // Phase 1 spells
    SPELL_FIREBALL_NORMAL         = 44189,                 // Deals 2700-3300 damage at current target
    SPELL_FIREBALL_HEROIC         = 46164,                 //       4950-6050

    SPELL_PHOENIX                 = 44194,                 // Summons a phoenix (Doesn't work?)
    SPELL_PHOENIX_BURN            = 44197,                 // A spell Phoenix uses to damage everything around
    SPELL_REBIRTH_DMG             = 44196,                 // DMG if a Phoenix rebirth happen
    SPELL_PHOENIX_FIREBALL        = 29925,

    SPELL_FLAMESTRIKE1_NORMAL     = 44190,                 // Damage part
    SPELL_FLAMESTRIKE1_HEROIC     = 46163,                 // Heroic damage part
    SPELL_FLAMESTRIKE2            = 44191,                 // Flamestrike indicator before the damage
    SPELL_FLAMESTRIKE3            = 44192,                 // Summons the trigger + animation (projectile)

    SPELL_SHOCK_BARRIER           = 46165,                 // Heroic only; 10k damage shield, followed by Pyroblast
    SPELL_PYROBLAST               = 36819,                 // Heroic only; 45-55k fire damage

    // Phase 2 spells
    SPELL_GRAVITY_LAPSE_INITIAL   = 44224,                 // Cast at the beginning of every Gravity Lapse
    SPELL_GRAVITY_LAPSE_CHANNEL   = 44251,                 // Channeled; blue beam animation to every enemy in range
    SPELL_TELEPORT_CENTER         = 44218,                 // Should teleport people to the center. Requires DB entry in spell_target_position.
    SPELL_GRAVITY_LAPSE_FLY       = 44227,                 // Hastens flyspeed and allows flying for 1 minute. For some reason removes 44226.
    SPELL_GRAVITY_LAPSE_DOT       = 44226,                 // Knocks up in the air and applies a 300 DPS DoT.
    SPELL_ARCANE_SPHERE_PASSIVE   = 44263,                 // Passive auras on Arcane Spheres
    SPELL_POWER_FEEDBACK          = 44233                  // Stuns him, making him take 50% more damage for 10 seconds. Cast after Gravity Lapse
};

enum Creatures
{
    CREATURE_PHOENIX              = 24674,
    CREATURE_PHOENIX_EGG          = 24675,
    CREATURE_ARCANE_SPHERE        = 24708
};

class boss_felblood_kaelthas : public CreatureScript
{
public:
    boss_felblood_kaelthas() : CreatureScript("boss_felblood_kaelthas") { }

    CreatureAI* GetAI(Creature* c) const override
    {
        return GetInstanceAI<boss_felblood_kaelthasAI>(c);
    }

    struct boss_felblood_kaelthasAI : public BossAI
    {
        boss_felblood_kaelthasAI(Creature* creature) : BossAI(creature, DATA_KAELTHAS)
        {
            bFirstLapse = true;
            hasTaunted = false;
            startTimer = 0;
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_PACIFIED);
        }

        enum Kael
        {
            PHASE_1                       = 1,
            PHASE_2,

            EVENT_FIREBALL                = 1,
            EVENT_PYROBLAST,
            EVENT_SUMMON_PHOENIX,
            EVENT_FLAMESTRIKE,
            EVENT_GRAVITY_LAPSE,
            EVENT_SUMMON_ARCANE_SPHERES,
            EVENT_TIRED,

            ACTION_SET_PHOENIX_PHASE      = 0
        };
        
        uint32 startTimer;
        bool bFirstLapse;
        bool hasTaunted;
        GuidVector phoenixGUIDs;

        void Reset() override
        {
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_INTERRUPT_CAST, false);
            phoenixGUIDs.clear();
            _Reset();
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(SAY_DEATH);
            RemoveGravityLapse();
            _JustDied();
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.SetPhase(PHASE_1);
            events.ScheduleEvent(EVENT_FIREBALL, 0, 0, PHASE_1);
            events.ScheduleEvent(EVENT_SUMMON_PHOENIX, 10000, 0, PHASE_1);
            events.ScheduleEvent(EVENT_FLAMESTRIKE, 25000, 0, PHASE_1);
            if (IsHeroic())
                events.ScheduleEvent(EVENT_PYROBLAST, 60000, 0, PHASE_1);
            _EnterCombat();
        }
        
        void MoveInLineOfSight(Unit* who) override
        {
            if (!hasTaunted && me->IsWithinDistInMap(who, 35.0f))
            {
                Talk(SAY_INTRO_1);
                me->m_Events.AddEvent(new DelayEventTalkTo(me, SAY_INTRO_2, who->GetGUID(), false), me->m_Events.CalculateTime(18000));
                hasTaunted = true;
                startTimer = 26000;
            }

            ScriptedAI::MoveInLineOfSight(who);
        }

        void RemoveGravityLapse()
        {
            ThreatContainer::StorageType threatlist = me->getThreatManager().getThreatList();
            for (auto i = threatlist.begin(); i != threatlist.end(); ++i)
            {
                if (Unit* unit = ObjectAccessor::GetUnit(*me, (*i)->getUnitGuid()))
                {
                    unit->RemoveAurasDueToSpell(SPELL_GRAVITY_LAPSE_FLY);
                    unit->RemoveAurasDueToSpell(SPELL_GRAVITY_LAPSE_DOT);
                }
            }
        }

        void JustSummoned(Creature* summoned)
        {
            summons.Summon(summoned);

            switch (summoned->GetEntry())
            {
                case CREATURE_PHOENIX:
                    phoenixGUIDs.push_back(summoned->GetGUID());
                    if (Unit* victim = me->GetVictim())
                        summoned->AI()->AttackStart(victim);
                    if (events.IsInPhase(PHASE_2))
                        summoned->AI()->DoAction(ACTION_SET_PHOENIX_PHASE);
                    break;
                case CREATURE_ARCANE_SPHERE:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM))
                    {
                        summoned->TauntApply(target);
                        summoned->AI()->AttackStart(target);
                    }
                    break;
            }
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                // Phase 1
                case EVENT_FIREBALL:
                    DoCastVictim(IsHeroic() ? SPELL_FIREBALL_HEROIC : SPELL_FIREBALL_NORMAL);
                    events.ScheduleEvent(EVENT_FIREBALL, urand(2000, 6000), 0, PHASE_1);
                    break;
                case EVENT_PYROBLAST:
                    DoCast(me, SPELL_SHOCK_BARRIER, true);
                    DoCastVictim(SPELL_PYROBLAST);
                    events.ScheduleEvent(EVENT_PYROBLAST, 60000, 0, PHASE_1);
                    break;
                case EVENT_SUMMON_PHOENIX:
                    DoCast(SPELL_PHOENIX);
                    Talk(SAY_PHOENIX);
                    events.ScheduleEvent(EVENT_SUMMON_PHOENIX, 60000, 0, PHASE_1);
                case EVENT_FLAMESTRIKE:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true), SPELL_FLAMESTRIKE3, true);
                    Talk(SAY_FLAMESTRIKE);
                    events.ScheduleEvent(EVENT_FLAMESTRIKE, urand(15000, 20000), 0, PHASE_1);
                    break;
                // Phase 2
                case EVENT_GRAVITY_LAPSE:
                    if (bFirstLapse)
                    {
                        bFirstLapse = false;
                        Talk(SAY_GRAVITY_LAPSE);
                        instance->SetData(DATA_KAELTHAS_STATUES, IN_PROGRESS);
                    }
                    else
                        Talk(SAY_RECAST_GRAVITY);

                    DoCast(SPELL_GRAVITY_LAPSE_INITIAL);
                    events.ScheduleEvent(EVENT_SUMMON_ARCANE_SPHERES, 2500, PHASE_2);
                    events.ScheduleEvent(EVENT_TIRED, 30000, 0, PHASE_2);
                    events.ScheduleEvent(EVENT_GRAVITY_LAPSE, 40500, PHASE_2);
                    break;
                case EVENT_SUMMON_ARCANE_SPHERES:
                    DoCast(SPELL_GRAVITY_LAPSE_CHANNEL);
                    for (uint8 i = 0; i < 3; ++i)
                        DoSpawnCreature(CREATURE_ARCANE_SPHERE, 5, 5, 0, 0, TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 30000);
                    break;
                case EVENT_TIRED:
                    me->InterruptNonMeleeSpells(false);
                    RemoveGravityLapse();
                    Talk(SAY_TIRED);
                    DoCast(me, SPELL_POWER_FEEDBACK);
                    break;
            }
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/)  override
        {
            if (events.IsInPhase(PHASE_1) && me->HealthBelowPctDamaged(50, damage))
            {
                events.SetPhase(PHASE_2);

                me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_INTERRUPT_CAST, true);

                me->StopMoving();
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MoveIdle();

                me->InterruptNonMeleeSpells(false);
                SetCombatMovement(false);

                events.ScheduleEvent(EVENT_GRAVITY_LAPSE, 100, PHASE_2);
                events.ScheduleEvent(EVENT_TIRED, 30000, PHASE_2);

                for (auto& guid : phoenixGUIDs)
                    if (Creature* phoenix = ObjectAccessor::GetCreature(*me, guid))
                        phoenix->AI()->DoAction(ACTION_SET_PHOENIX_PHASE);
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (startTimer)
            {
                if (startTimer <= diff)
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_PACIFIED);
                    startTimer = 0;
                }
                else
                    startTimer -= diff;
            }

            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent(eventId);

            if (events.IsInPhase(PHASE_1))
                DoMeleeAttackIfReady();
        }
    };
};

class npc_felkael_flamestrike : public CreatureScript
{
public:
    npc_felkael_flamestrike() : CreatureScript("npc_felkael_flamestrike") { }

    CreatureAI* GetAI(Creature* c) const override
    {
        return new npc_felkael_flamestrikeAI(c);
    }

    struct npc_felkael_flamestrikeAI : public ScriptedAI
    {
        npc_felkael_flamestrikeAI(Creature* creature) : ScriptedAI(creature)
        {
            FlameStrikeTimer = 5000;
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            me->setFaction(14);
        }

        uint32 FlameStrikeTimer;

        void InitializeAI() override
        {
            DoCast(me, SPELL_FLAMESTRIKE2, true);
        }

        void MoveInLineOfSight(Unit* /*who*/) override { }

        void UpdateAI(uint32 diff) override
        {
            if (FlameStrikeTimer <= diff)
            {
                DoCast(me, IsHeroic() ? SPELL_FLAMESTRIKE1_HEROIC : SPELL_FLAMESTRIKE1_NORMAL, true);
                me->Kill(me);
            }
            else
                FlameStrikeTimer -= diff;
        }
    };
};

class npc_felkael_phoenix : public CreatureScript
{
public:
    npc_felkael_phoenix() : CreatureScript("npc_felkael_phoenix") { }

    CreatureAI* GetAI(Creature* c) const override
    {
        return GetInstanceAI<npc_felkael_phoenixAI>(c);
    }

    struct npc_felkael_phoenixAI : public ScriptedAI
    {
        npc_felkael_phoenixAI(Creature* creature) : ScriptedAI(creature)
        {
            fireballTimer = 0;
        }

        uint32 fireballTimer;

        void InitializeAI() override
        {
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
            me->SetDisableGravity(true);
            DoCast(me, SPELL_PHOENIX_BURN, true);
        }

        void DoAction(int32 /*action*/) override
        {
            me->SetCanFly(true);
            SetCombatMovement(false);
            fireballTimer = 1;
        }

        void JustDied(Unit* /*killer*/) override
        {
            DoCastAOE(SPELL_REBIRTH_DMG, true);
            me->SummonCreature(CREATURE_PHOENIX_EGG, 0.0f, 0.0f, 0.0f, 0.0f, TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 45000);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;
                     
            if (fireballTimer)
            {
                if (fireballTimer <= diff)
                {
                    DoCast(me, SPELL_PHOENIX_FIREBALL);
                    fireballTimer = urand(2000, 6000);
                }
                else
                    fireballTimer -= diff;
            }

            DoMeleeAttackIfReady();
        }
    };
};

class npc_felkael_phoenix_egg : public CreatureScript
{
public:
    npc_felkael_phoenix_egg() : CreatureScript("npc_felkael_phoenix_egg") { }

    CreatureAI* GetAI(Creature* c) const override
    {
        return new npc_felkael_phoenix_eggAI(c);
    }

    struct npc_felkael_phoenix_eggAI : public ScriptedAI
    {
        npc_felkael_phoenix_eggAI(Creature* creature) : ScriptedAI(creature)
        {
            HatchTimer = 10000;
            me->SetReactState(REACT_PASSIVE);
        }
        
        uint32 HatchTimer;

        void Reset() override
        {
            HatchTimer = 10000;
        }

        void MoveInLineOfSight(Unit* /*who*/) override { }

        void UpdateAI(uint32 diff) override
        {
            if (HatchTimer <= diff)
            {
                me->SummonCreature(CREATURE_PHOENIX, 0.0f, 0.0f, 0.0f, 0.0f, TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 60000);
                me->Kill(me);
            }
            else
                HatchTimer -= diff;
        }
    };
};

class npc_arcane_sphere : public CreatureScript
{
public:
    npc_arcane_sphere() : CreatureScript("npc_arcane_sphere") { }

    CreatureAI* GetAI(Creature* c) const override
    {
        return new npc_arcane_sphereAI(c);
    }

    struct npc_arcane_sphereAI : public ScriptedAI
    {
        npc_arcane_sphereAI(Creature* creature) : ScriptedAI(creature) 
        {
            ChangeTargetTimer = urand(5000, 15000);
        }

        uint32 ChangeTargetTimer;

        void InitializeAI() override
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            me->SetDisableGravity(true);
            me->SetCanFly(true);
            me->setFaction(14);
            me->SetSpeed(MOVE_FLIGHT, 0.5f);
            me->DespawnOrUnsummon(30000);
            ChangeTargetTimer = urand(6000, 12000);
            DoCast(me, SPELL_ARCANE_SPHERE_PASSIVE, true);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (ChangeTargetTimer <= diff)
            {
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true))
                {
                    me->TauntApply(target);
                    AttackStart(target);
                }

                ChangeTargetTimer = urand(5000, 15000);
            }
            else
                ChangeTargetTimer -= diff;
        }
    };
};

class spell_kaelthas_gravity_lapse_mt : public SpellScriptLoader
{
public:
    spell_kaelthas_gravity_lapse_mt() : SpellScriptLoader("spell_kaelthas_gravity_lapse_mt") {}

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void SelectTargets(std::list<WorldObject*>& targets)
        {
            if (Creature* kael = GetCreatureCaster())
            {
                uint32 spellId = 44219;
                for (auto& target : targets)
                    if (Player* player = target->ToPlayer())
                        kael->CastSpell(player, spellId++, true);
            }
        }

        void HandleScript(SpellEffIndex /*effIndex*/)
        {
            Unit* target = GetHitUnit();
            Creature* kael = GetCreatureCaster();

            if (!target || !kael)
                return;

            target->CastSpell(target, SPELL_GRAVITY_LAPSE_FLY, true);
            target->CastSpell(target, SPELL_GRAVITY_LAPSE_DOT, true);
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::SelectTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

void AddSC_boss_felblood_kaelthas()
{
    new boss_felblood_kaelthas();
    new npc_arcane_sphere();
    new npc_felkael_phoenix();
    new npc_felkael_phoenix_egg();
    new npc_felkael_flamestrike();
    new spell_kaelthas_gravity_lapse_mt();
}

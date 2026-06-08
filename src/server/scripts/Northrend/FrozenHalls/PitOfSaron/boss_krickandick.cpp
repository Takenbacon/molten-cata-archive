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

enum Spells
{
    SPELL_MIGHTY_KICK                           = 69021, // Ick's spell
    SPELL_SHADOW_BOLT                           = 69028, // Krick's spell
    SPELL_TOXIC_WASTE                           = 69024, // Krick's spell
    SPELL_EXPLOSIVE_BARRAGE_KRICK               = 69012, // Special spell 1
    SPELL_EXPLOSIVE_BARRAGE_ICK                 = 69263, // Special spell 1
    SPELL_POISON_NOVA                           = 68989, // Special spell 2
    SPELL_PURSUIT                               = 68987, // Special spell 3

    SPELL_EXPLOSIVE_BARRAGE_SUMMON              = 69015,
    SPELL_EXPLODING_ORB                         = 69017, // Visual on exploding orb
    SPELL_AUTO_GROW                             = 69020, // Grow effect on exploding orb
    SPELL_HASTY_GROW                            = 44851, // Need to check growing stacks
    SPELL_EXPLOSIVE_BARRAGE_DAMAGE              = 69019  // Damage done by orb while exploding
};

enum Yells
{
    // Krick
    SAY_KRICK_AGGRO                             = 0,
    SAY_KRICK_SLAY                              = 1,
    SAY_KRICK_BARRAGE_1                         = 2,
    SAY_KRICK_BARRAGE_2                         = 3,
    SAY_KRICK_POISON_NOVA                       = 4,
    SAY_KRICK_CHASE                             = 5,

    // Ick
    SAY_ICK_POISON_NOVA                         = 0,
    SAY_ICK_CHASE_1                             = 1,

    // OUTRO
    SAY_JAYNA_OUTRO_2                           = 0,
    SAY_JAYNA_OUTRO_4                           = 1,
    SAY_JAYNA_OUTRO_10                          = 2,
    SAY_SYLVANAS_OUTRO_2                        = 0,
    SAY_SYLVANAS_OUTRO_4                        = 1,
    SAY_SYLVANAS_OUTRO_10                       = 2,
    SAY_TYRANNUS_OUTRO_7                        = 1,
    SAY_TYRANNUS_OUTRO_9                        = 2
};

enum Events
{
    EVENT_MIGHTY_KICK           = 1,
    EVENT_SHADOW_BOLT           = 2,
    EVENT_TOXIC_WASTE           = 3,
    EVENT_SPECIAL               = 4, //special spell selection (one of event 5, 6 or 7)
    EVENT_PURSUIT               = 5,
    EVENT_POISON_NOVA           = 6,
    EVENT_EXPLOSIVE_BARRAGE     = 7 
};

enum Actions
{
    ACTION_DESPAWN_SUMMONS    = 1
};

class boss_ick : public CreatureScript
{
public:
    boss_ick() : CreatureScript("boss_ick") { }

    struct boss_ickAI : public BossAI
    {
        boss_ickAI(Creature* creature) : BossAI(creature, DATA_ICK) { }

        void Reset() override
        {
            events.Reset();
            instance->SetBossState(DATA_ICK, NOT_STARTED);
        }

        Creature* GetKrick()
        {
            return ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_KRICK));
        }

        void EnterCombat(Unit* /*who*/) override
        {
            _EnterCombat();

            if (Creature* krick = GetKrick())
                krick->AI()->Talk(SAY_KRICK_AGGRO);

            events.ScheduleEvent(EVENT_MIGHTY_KICK, 20000);
            events.ScheduleEvent(EVENT_TOXIC_WASTE, 5000);
            events.ScheduleEvent(EVENT_SHADOW_BOLT, 10000);
            events.ScheduleEvent(EVENT_SPECIAL, urand(30000, 35000));
        }

        void EnterEvadeMode() override
        {
            me->GetMotionMaster()->Clear();
            ScriptedAI::EnterEvadeMode();
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (Vehicle* vehicle = me->GetVehicleKit())
                vehicle->RemoveAllPassengers();

            if (Creature* krick = GetKrick())
                krick->AI()->DoAction(ACTION_DESPAWN_SUMMONS);

            instance->SetBossState(DATA_ICK, DONE);
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_TOXIC_WASTE:
                    if (Creature* krick = GetKrick())
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                            krick->CastSpell(target, SPELL_TOXIC_WASTE);

                    events.ScheduleEvent(EVENT_TOXIC_WASTE, urand(7000, 10000));
                    break;
                case EVENT_SHADOW_BOLT:
                    if (Creature* krick = GetKrick())
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1))
                            krick->CastSpell(target, SPELL_SHADOW_BOLT);

                    events.ScheduleEvent(EVENT_SHADOW_BOLT, 15000);
                    return;
                case EVENT_MIGHTY_KICK:
                    DoCastVictim(SPELL_MIGHTY_KICK);
                    events.ScheduleEvent(EVENT_MIGHTY_KICK, 25000);
                    return;
                case EVENT_SPECIAL:
                    events.ScheduleEvent(RAND(EVENT_EXPLOSIVE_BARRAGE, EVENT_POISON_NOVA, EVENT_PURSUIT), 1000);
                    events.ScheduleEvent(EVENT_SPECIAL, urand(23000, 28000));
                    break;
                case EVENT_EXPLOSIVE_BARRAGE:
                    if (Creature* krick = GetKrick())
                    {
                        krick->AI()->Talk(SAY_KRICK_BARRAGE_1);
                        krick->AI()->Talk(SAY_KRICK_BARRAGE_2);
                        krick->CastSpell(krick, SPELL_EXPLOSIVE_BARRAGE_KRICK, true);
                        DoCast(SPELL_EXPLOSIVE_BARRAGE_ICK);
                    }

                    events.DelayEvents(20000);
                    break;
                case EVENT_POISON_NOVA:
                    if (Creature* krick = GetKrick())
                        krick->AI()->Talk(SAY_KRICK_POISON_NOVA);

                    Talk(SAY_ICK_POISON_NOVA);
                    DoCast(SPELL_POISON_NOVA);
                    break;
                case EVENT_PURSUIT:
                    if (Creature* krick = GetKrick())
                        krick->AI()->Talk(SAY_KRICK_CHASE);

                    DoCast(SPELL_PURSUIT);
                    break;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetPitOfSaronAI<boss_ickAI>(creature);
    }
};

class boss_krick : public CreatureScript
{
public:
    boss_krick() : CreatureScript("boss_krick") { }

    struct boss_krickAI : public ScriptedAI
    {
        boss_krickAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()), summons(creature) { }

        void Reset() override
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
        }

        Creature* GetIck()
        {
            return ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ICK));
        }

        void KilledUnit(Unit* victim) override
        {
            if (victim->GetTypeId() != TYPEID_PLAYER)
                return;

            Talk(SAY_KRICK_SLAY);
        }

        void DoAction(int32 action) override
        {
            if (action == ACTION_DESPAWN_SUMMONS)
                summons.DespawnAll();
        }

        void JustSummoned(Creature* summon) override
        {
            summons.Summon(summon);

            if (summon->GetEntry() == NPC_EXPLODING_ORB)
            {
                summon->CastSpell(summon, SPELL_EXPLODING_ORB, true);
                summon->CastSpell(summon, SPELL_AUTO_GROW, true);
            }
        }

    private:
        InstanceScript* instance;
        SummonList summons;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetPitOfSaronAI<boss_krickAI>(creature);
    }
};

class spell_krick_explosive_barrage : public SpellScriptLoader
{
public:
    spell_krick_explosive_barrage() : SpellScriptLoader("spell_krick_explosive_barrage") { }

    class spell_krick_explosive_barrage_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_krick_explosive_barrage_AuraScript);

        void HandlePeriodicTick(AuraEffect const* /*aurEff*/)
        {
            PreventDefaultAction();
            if (Unit* caster = GetCaster())
                if (caster->GetTypeId() == TYPEID_UNIT)
                {
                    Map::PlayerList const &players = caster->GetMap()->GetPlayers();
                    for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                        if (Player* player = itr->GetSource())
                            if (player->IsWithinDist(caster, 60.0f))
                                caster->CastSpell(player, SPELL_EXPLOSIVE_BARRAGE_SUMMON, true);
                }
        }

        void Register() override
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(spell_krick_explosive_barrage_AuraScript::HandlePeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new spell_krick_explosive_barrage_AuraScript();
    }
};

class spell_ick_explosive_barrage : public SpellScriptLoader
{
public:
    spell_ick_explosive_barrage() : SpellScriptLoader("spell_ick_explosive_barrage") { }

    class spell_ick_explosive_barrage_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_ick_explosive_barrage_AuraScript);

        void HandleEffectApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if (Unit* caster = GetCaster())
                if (caster->GetTypeId() == TYPEID_UNIT)
                    caster->GetMotionMaster()->MoveIdle();
        }

        void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if (Unit* caster = GetCaster())
                if (caster->GetTypeId() == TYPEID_UNIT)
                {
                    caster->GetMotionMaster()->Clear();
                    caster->GetMotionMaster()->MoveChase(caster->GetVictim());
                }
        }

        void Register() override
        {
            OnEffectApply += AuraEffectApplyFn(spell_ick_explosive_barrage_AuraScript::HandleEffectApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            OnEffectRemove += AuraEffectRemoveFn(spell_ick_explosive_barrage_AuraScript::HandleEffectRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new spell_ick_explosive_barrage_AuraScript();
    }
};

class spell_exploding_orb_hasty_grow : public SpellScriptLoader
{
public:
    spell_exploding_orb_hasty_grow() : SpellScriptLoader("spell_exploding_orb_hasty_grow") { }

    class spell_exploding_orb_hasty_grow_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_exploding_orb_hasty_grow_AuraScript);

        void OnStackChange(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if (GetStackAmount() == 15)
            {
                Unit* target = GetTarget(); // store target because aura gets removed

                target->CastSpell(target, SPELL_EXPLOSIVE_BARRAGE_DAMAGE, false);
                target->RemoveAurasDueToSpell(SPELL_HASTY_GROW);
                target->RemoveAurasDueToSpell(SPELL_AUTO_GROW);
                target->RemoveAurasDueToSpell(SPELL_EXPLODING_ORB);

                if (Creature* creature = target->ToCreature())
                    creature->DespawnOrUnsummon();
            }
        }

        void Register() override
        {
            AfterEffectApply += AuraEffectApplyFn(spell_exploding_orb_hasty_grow_AuraScript::OnStackChange, EFFECT_0, SPELL_AURA_MOD_SCALE, AURA_EFFECT_HANDLE_REAPPLY);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new spell_exploding_orb_hasty_grow_AuraScript();
    }
};

class spell_krick_pursuit : public SpellScriptLoader
{
public:
    spell_krick_pursuit() : SpellScriptLoader("spell_krick_pursuit") { }

    class spell_krick_pursuit_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_krick_pursuit_SpellScript);

        void HandleScriptEffect(SpellEffIndex /*effIndex*/)
        {
            if (Creature* caster = GetCreatureCaster())
            {
                caster->AI()->Talk(SAY_ICK_CHASE_1, GetHitUnit());
                caster->AddThreat(GetHitUnit(), float(GetEffectValue()));
            }
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_krick_pursuit_SpellScript::HandleScriptEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    class spell_krick_pursuit_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_krick_pursuit_AuraScript);

        void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if (Unit* caster = GetCaster())
                if (Creature* creCaster = caster->ToCreature())
                    creCaster->AddThreat(GetTarget(), -5100000.0f);
        }

        void Register() override
        {
            OnEffectRemove += AuraEffectRemoveFn(spell_krick_pursuit_AuraScript::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_krick_pursuit_SpellScript();
    }

    AuraScript* GetAuraScript() const override
    {
        return new spell_krick_pursuit_AuraScript();
    }
};

class spell_krick_pursuit_confusion : public SpellScriptLoader
{
public:
    spell_krick_pursuit_confusion() : SpellScriptLoader("spell_krick_pursuit_confusion") { }

    class spell_krick_pursuit_confusion_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_krick_pursuit_confusion_AuraScript);

        void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            GetTarget()->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
            GetTarget()->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
        }

        void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            GetTarget()->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, false);
            GetTarget()->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, false);
        }

        void Register() override
        {
            OnEffectApply += AuraEffectApplyFn(spell_krick_pursuit_confusion_AuraScript::OnApply, EFFECT_2, SPELL_AURA_LINKED, AURA_EFFECT_HANDLE_REAL);
            OnEffectRemove += AuraEffectRemoveFn(spell_krick_pursuit_confusion_AuraScript::OnRemove, EFFECT_2, SPELL_AURA_LINKED, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new spell_krick_pursuit_confusion_AuraScript();
    }
};

void AddSC_boss_ick()
{
    new boss_ick();
    new boss_krick();
    new spell_krick_explosive_barrage();
    new spell_ick_explosive_barrage();
    new spell_exploding_orb_hasty_grow();
    new spell_krick_pursuit();
    new spell_krick_pursuit_confusion();
}

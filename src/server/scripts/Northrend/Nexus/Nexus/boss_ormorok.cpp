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
#include "nexus.h"

enum Spells
{
    SPELL_SPELL_REFLECTION                      = 47981,
    SPELL_TRAMPLE                               = 48016,
    SPELL_FRENZY                                = 48017,
    SPELL_SUMMON_CRYSTALLINE_TANGLER            = 61564,
    SPELL_CRYSTAL_SPIKES                        = 47958,
};

enum Yells
{
    SAY_AGGRO                                   = 1,
    SAY_DEATH                                   = 2,
    SAY_REFLECT                                 = 3,
    SAY_CRYSTAL_SPIKES                          = 4,
    SAY_KILL                                    = 5,
    SAY_FRENZY                                  = 6
};

enum Events
{
    EVENT_CRYSTAL_SPIKES                        = 1,
    EVENT_TRAMPLE                               = 2,
    EVENT_SPELL_REFLECTION                      = 3,
    EVENT_CRYSTALLINE_TANGLER                   = 4,
};

class OrmorokTanglerPredicate
{
   public:
      OrmorokTanglerPredicate(Unit* unit) : me(unit) { }

    bool operator() (WorldObject* object) const
    {
        return object->GetDistance2d(me) >= 5.0f;
    }

private:
    Unit* me;
};

class boss_ormorok : public CreatureScript
{
public:
    boss_ormorok() : CreatureScript("boss_ormorok") { }

    struct boss_ormorokAI : public BossAI
    {
        boss_ormorokAI(Creature* creature) : BossAI(creature, DATA_ORMOROK), frenzy(false) { }

        void Reset() override
        {
            _Reset();
            frenzy = false;
        }

        void EnterCombat(Unit* /*who*/) override
        {
            _EnterCombat();

            events.ScheduleEvent(EVENT_CRYSTAL_SPIKES, 12000);
            events.ScheduleEvent(EVENT_TRAMPLE, 10000);
            events.ScheduleEvent(EVENT_SPELL_REFLECTION, 30000);
            if (IsHeroic())
                events.ScheduleEvent(EVENT_CRYSTALLINE_TANGLER, 17000);

            Talk(SAY_AGGRO);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (!frenzy && HealthBelowPct(25))
            {
                Talk(SAY_FRENZY);
                DoCast(me, SPELL_FRENZY);
                frenzy = true;
            }
        }

        void JustDied(Unit* /*killer*/) override
        {
            _JustDied();
            Talk(SAY_DEATH);
        }

        void KilledUnit(Unit* who) override
        {
            if (who->GetTypeId() == TYPEID_PLAYER)
                Talk(SAY_KILL);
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
                    case EVENT_TRAMPLE:
                        DoCast(me, SPELL_TRAMPLE);
                        events.ScheduleEvent(EVENT_TRAMPLE, 10000);
                        break;
                    case EVENT_SPELL_REFLECTION:
                        Talk(SAY_REFLECT);
                        DoCast(me, SPELL_SPELL_REFLECTION);
                        events.ScheduleEvent(EVENT_SPELL_REFLECTION, 30000);
                        break;
                    case EVENT_CRYSTAL_SPIKES:
                        Talk(SAY_CRYSTAL_SPIKES);
                        DoCast(SPELL_CRYSTAL_SPIKES);
                        events.ScheduleEvent(EVENT_CRYSTAL_SPIKES, 12000);
                        break;
                    case EVENT_CRYSTALLINE_TANGLER:
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, OrmorokTanglerPredicate(me)))
                            DoCast(target, SPELL_SUMMON_CRYSTALLINE_TANGLER);

                        events.ScheduleEvent(EVENT_CRYSTALLINE_TANGLER, 17000);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

    private:
        bool frenzy;

    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_ormorokAI>(creature);
    }
};

enum CrystalSpikes
{
    NPC_CRYSTAL_SPIKE_INITIAL        = 27101,
    NPC_CRYSTAL_SPIKE_TRIGGER        = 27079,
    NPC_CRYSTAL_SPIKE_KNOCKBACK      = 27099,

    DATA_COUNT                       = 1,
    MAX_COUNT                        = 5,

    SPELL_CRYSTAL_SPIKE_DAMAGE       = 47944,
    SPELL_CRYSTAL_SPIKE_DAMAGE_H     = 57067,

    GO_CRYSTAL_SPIKE_TRAP            = 188537,
};

uint32 const crystalSpikeSummon[3] =
{
        47936,
        47942,
        47943
};

class npc_crystal_spike_trigger : public CreatureScript
{
public:
    npc_crystal_spike_trigger() : CreatureScript("npc_crystal_spike_trigger") { }

    struct npc_crystal_spike_triggerAI : public ScriptedAI
    {
        npc_crystal_spike_triggerAI(Creature* creature) : ScriptedAI(creature)
        {
            _count = 0;
            despawntimer = 0;
            activateTimer = 0;
        }

        void IsSummonedBy(Unit* owner) override
        {
            despawntimer = 2000;

            switch (me->GetEntry())
            {
                case NPC_CRYSTAL_SPIKE_INITIAL:
                     _count = 0;
                     me->SetFacingToObject(owner);
                     break;
                case NPC_CRYSTAL_SPIKE_TRIGGER:
                    if (Creature* trigger = owner->ToCreature())
                        _count = trigger->AI()->GetData(DATA_COUNT) + 1;

                    activateTimer = 1500;
                    despawntimer = 1500;
                    break;
                default:
                    _count = MAX_COUNT;
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            return type == DATA_COUNT ? _count : 0;
        }

        void UpdateAI(uint32 diff) override
        {
            if (activateTimer)
            {
                if (activateTimer <= diff)
                {
                    if (GameObject* trap = me->FindNearestGameObject(GO_CRYSTAL_SPIKE_TRAP, 1.0f))
                    {
                        trap->SetLootState(GO_READY);
                        trap->UseDoorOrButton(10000, false, me);
                        activateTimer = 0;
                    }
                }
                else
                    activateTimer -= diff;
            }

            if (despawntimer <= diff)
            {
                if (me->GetEntry() == NPC_CRYSTAL_SPIKE_TRIGGER)
                    if (GameObject* trap = me->FindNearestGameObject(GO_CRYSTAL_SPIKE_TRAP, 1.0f))
                        trap->Delete();

                if (me->GetEntry() == NPC_CRYSTAL_SPIKE_KNOCKBACK)
                    DoCast(IsHeroic() ? SPELL_CRYSTAL_SPIKE_DAMAGE_H : SPELL_CRYSTAL_SPIKE_DAMAGE);

                me->DespawnOrUnsummon(100);
            }
            else
                despawntimer -= diff;
        }

    private:
        uint32 _count;
        uint32 despawntimer;
        uint32 activateTimer;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_crystal_spike_triggerAI(creature);
    }
};

class spell_crystal_spike : public SpellScriptLoader
{
public:
    spell_crystal_spike() : SpellScriptLoader("spell_crystal_spike") { }

    class spell_crystal_spike_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_crystal_spike_AuraScript);

        void HandlePeriodic(AuraEffect const* /*aurEff*/)
        {
            Unit* target = GetTarget();
            if (target->GetEntry() == NPC_CRYSTAL_SPIKE_INITIAL || target->GetEntry() == NPC_CRYSTAL_SPIKE_TRIGGER)
                if (Creature* trigger = target->ToCreature())
                {
                    uint32 spell = target->GetEntry() == NPC_CRYSTAL_SPIKE_INITIAL ? crystalSpikeSummon[0] : crystalSpikeSummon[urand(0, 2)];
                    if (trigger->AI()->GetData(DATA_COUNT) < MAX_COUNT)
                        trigger->CastSpell(trigger, spell, true);
                }
        }

        void Register() override
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(spell_crystal_spike_AuraScript::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new spell_crystal_spike_AuraScript();
    }
};

class npc_crystalline_frayer : public CreatureScript
{
public:
    npc_crystalline_frayer() : CreatureScript("npc_crystalline_frayer") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), seedPodTimer(0) { }

        enum
        {
            SPELL_CRYSTAL_BLOOM             = 48058,
            SPELL_ENSNARE                   = 48053,

            EVENT_CRYSTAL_BLOOM             = 1,
            EVENT_ENSNARE                   = 2,

            SPELL_AURA_OF_REGENERATION      = 52067,
            SPELL_SUMMON_SEED_POD           = 52796,
            SPELL_SEED_POD                  = 48082
        };

        void Reset()
        {
            seedPodTimer = 0;
            events.Reset();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (damage < me->GetHealth())
                return;

            damage = me->GetHealth() - 1;
            seedPodTimer = 90000;

            events.Reset();
            me->RemoveAllAurasOnEvade();
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC);

            DoCast(me, SPELL_SUMMON_SEED_POD, true);
            DoCast(me, SPELL_SEED_POD, true);
            DoCast(me, SPELL_AURA_OF_REGENERATION, true);

            me->setFaction(35);
            me->DeleteThreatList();
            me->CombatStop(true);
            me->SetLootRecipient(NULL);
            me->ResetPlayerDamageReq();
        }

        void EnterEvadeMode() override
        {
            if (me->HasAura(SPELL_SEED_POD))
                return;

            ScriptedAI::EnterEvadeMode();
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_CRYSTAL_BLOOM, 0);
            events.ScheduleEvent(EVENT_ENSNARE, urand(5000, 6000));
        }

        void ExecuteEvent(uint32 eventId)
        {
            switch (eventId)
            {
                case EVENT_CRYSTAL_BLOOM:
                    DoCast(SPELL_CRYSTAL_BLOOM);
                    events.ScheduleEvent(EVENT_CRYSTAL_BLOOM, 10000);
                    break;
                case EVENT_ENSNARE:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM), SPELL_ENSNARE);
                    events.ScheduleEvent(EVENT_ENSNARE, urand(5000, 6000));
                    break;
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (seedPodTimer)
            {
                if (seedPodTimer <= diff)
                {
                    seedPodTimer = 0;

                    me->RestoreFaction();
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC);

                    if (Unit* target = me->SelectNearestTarget(20.0f))
                        AttackStart(target);
                }
                else
                    seedPodTimer -= diff;
            }

            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent(eventId);

            DoMeleeAttackIfReady();
        }

        bool isSeedPod;
        uint32 seedPodTimer;
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

void AddSC_boss_ormorok()
{
    new boss_ormorok();
    new npc_crystal_spike_trigger();
    new npc_crystalline_frayer();
    new spell_crystal_spike();
}

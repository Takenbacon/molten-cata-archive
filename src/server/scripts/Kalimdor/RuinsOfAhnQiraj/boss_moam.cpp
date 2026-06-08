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

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ruins_of_ahnqiraj.h"

enum Texts
{
    EMOTE_AGGRO             = 0,
    EMOTE_MANA_FULL         = 1
};

enum Spells
{
    SPELL_TRAMPLE               = 15550,
    SPELL_DRAIN_MANA            = 25671,
    SPELL_ARCANE_ERUPTION       = 25672,
    SPELL_SUMMON_MANA_FIEND_1   = 25681, // TARGET_DEST_CASTER_FRONT
    SPELL_SUMMON_MANA_FIEND_2   = 25682, // TARGET_DEST_CASTER_LEFT
    SPELL_SUMMON_MANA_FIEND_3   = 25683, // TARGET_DEST_CASTER_RIGHT
    SPELL_ENERGIZE              = 25685
};

enum Events
{
    EVENT_TRAMPLE           = 1,
    EVENT_DRAIN_MANA        = 2,
    EVENT_STONE_PHASE       = 3,
    EVENT_STONE_PHASE_END   = 4,
    EVENT_WIDE_SLASH        = 5,
};

enum Actions
{
    ACTION_STONE_PHASE_START = 1,
    ACTION_STONE_PHASE_END   = 2,
};

class boss_moam : public CreatureScript
{
    public:
        boss_moam() : CreatureScript("boss_moam") { }

        struct boss_moamAI : public BossAI
        {
            boss_moamAI(Creature* creature) : BossAI(creature, DATA_MOAM)
            {
                Initialize();
            }

            void InitializeAI()
            {
                SetImmuneToPullPushEffects(true);
                Reset();
            }

            void Initialize()
            {
                _isStonePhase = false;
            }

            void Reset() override
            {
                _Reset();
                me->SetPower(POWER_MANA, 0);
                me->SetRegeneratingMana(false);
                Initialize();
                //events.ScheduleEvent(EVENT_WIDE_SLASH, 11000);
            }

            void EnterCombat(Unit* /*pWho*/)
            {
                events.ScheduleEvent(EVENT_STONE_PHASE, 90000);
                events.ScheduleEvent(EVENT_DRAIN_MANA, 5000);
                events.ScheduleEvent(EVENT_TRAMPLE, 8000);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!_isStonePhase && HealthBelowPct(45))
                {
                    _isStonePhase = true;
                    DoAction(ACTION_STONE_PHASE_START);
                }
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_STONE_PHASE_END:
                    {
                        me->RemoveAurasDueToSpell(SPELL_ENERGIZE);
                        events.ScheduleEvent(EVENT_STONE_PHASE, 90000);
                        _isStonePhase = false;
                        break;
                    }
                    case ACTION_STONE_PHASE_START:
                    {
                        DoCast(me, SPELL_SUMMON_MANA_FIEND_1);
                        DoCast(me, SPELL_SUMMON_MANA_FIEND_2);
                        DoCast(me, SPELL_SUMMON_MANA_FIEND_3);
                        DoCast(me, SPELL_ENERGIZE);
                        events.ScheduleEvent(EVENT_STONE_PHASE_END, 90000);
                        break;
                    }
                    default:
                        break;
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->GetPower(POWER_MANA) >= me->CountPctFromMaxPower(POWER_MANA, 99))
                {
                    if (!me->HasAura(SPELL_ENERGIZE))
                    {
                        if (_isStonePhase)
                            DoAction(ACTION_STONE_PHASE_END);
                        DoCast(me, SPELL_ARCANE_ERUPTION, true);
                        me->SetPower(POWER_MANA, 0);

                        Talk(EMOTE_MANA_FULL, ObjectGuid(), false, 100.f);
                    }
                }

                if (_isStonePhase)
                {
                    if (events.ExecuteEvent() == EVENT_STONE_PHASE_END)
                        DoAction(ACTION_STONE_PHASE_END);
                    return;
                }

                // Messing up mana-drain channel
                //if (me->HasUnitState(UNIT_STATE_CASTING))
                //    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_STONE_PHASE:
                            DoAction(ACTION_STONE_PHASE_START);
                            break;
                        case EVENT_DRAIN_MANA:
                        {
                            if (_isStonePhase)
                            {
                                events.ScheduleEvent(EVENT_DRAIN_MANA, 6000);
                                return;
                            }
                            std::list<Unit*> targetList;
                            {
                                ThreatContainer::StorageType const& threatlist = me->getThreatManager().getThreatList();
                                for (ThreatContainer::StorageType::const_iterator itr = threatlist.cbegin(); itr != threatlist.cend(); ++itr)
                                    if ((*itr)->getTarget()->GetTypeId() == TYPEID_PLAYER && (*itr)->getTarget()->getPowerType() == POWER_MANA)
                                        targetList.push_back((*itr)->getTarget());
                            }

                            if (!targetList.empty())
                                Trinity::Containers::RandomResizeList(targetList, 5);

                            for (std::list<Unit*>::iterator itr = targetList.begin(); itr != targetList.end(); ++itr)
                                DoCast(*itr, SPELL_DRAIN_MANA, true);

                            events.ScheduleEvent(EVENT_DRAIN_MANA, 6000);
                            break;
                        }
                        case EVENT_TRAMPLE:
                            if (!_isStonePhase)
                                DoCastVictim(SPELL_TRAMPLE);
                            events.ScheduleEvent(EVENT_TRAMPLE, 8000 + rand() % 6000);
                            break;
                        default:
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        private:
            bool _isStonePhase;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_moamAI(creature);
        }
};

enum ObsidianEvents
{
    EVENT_AOE_MANA_DRAIN    =1,
    EVENT_ERUPTION          =2
};

class npc_obsidian_destroyer : public CreatureScript
{
public:
    npc_obsidian_destroyer() : CreatureScript("npc_obsidian_destroyer") { }

    struct npc_obsidian_destroyerAI : public ScriptedAI
    {
        npc_obsidian_destroyerAI(Creature* creature) : ScriptedAI(creature)
        { }

        void Reset() override
        {
            me->SetRegeneratingMana(false);
            me->SetPower(POWER_MANA, 0);
        }

        void EnterCombat(Unit* /*victim*/) override
        {
            me->SetRegeneratingMana(true);
            events.ScheduleEvent(EVENT_AOE_MANA_DRAIN, 6000);
        }

        EventMap events;

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (me->GetPower(POWER_MANA) >= me->CountPctFromMaxPower(POWER_MANA, 99))
            {
                DoCast(me->GetVictim(), SPELL_ARCANE_ERUPTION, true);
                me->SetPower(POWER_MANA, 0);
            }

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                // Copied over from Moam
                case EVENT_AOE_MANA_DRAIN:
                    std::list<Unit*> targetList;
                    {
                        ThreatContainer::StorageType const& threatlist = me->getThreatManager().getThreatList();
                        for (ThreatContainer::StorageType::const_iterator itr = threatlist.cbegin(); itr != threatlist.cend(); ++itr)
                            if ((*itr)->getTarget()->GetTypeId() == TYPEID_PLAYER && (*itr)->getTarget()->getPowerType() == POWER_MANA)
                                targetList.push_back((*itr)->getTarget());
                    }

                    if (!targetList.empty())
                        Trinity::Containers::RandomResizeList(targetList, 5);

                    for (std::list<Unit*>::iterator itr = targetList.begin(); itr != targetList.end(); ++itr)
                        DoCast(*itr, SPELL_DRAIN_MANA, true);

                    events.ScheduleEvent(EVENT_AOE_MANA_DRAIN, 6000);
                    break;
                }
            }
            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_obsidian_destroyerAI(creature);
    }
};

class spell_energize_moam : public SpellScriptLoader
{
public:
    spell_energize_moam() : SpellScriptLoader("spell_energize_moam") {}

    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl);

        void HandleEffectUpdate(AuraEffect const* /*aurEff*/)
        {
            if (Unit* m_owner = GetUnitOwner())
            {
                if (m_owner->GetPower(POWER_MANA) >= m_owner->CountPctFromMaxPower(POWER_MANA, 99))
                {
                    Remove();
                }
            }
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_impl::HandleEffectUpdate, EFFECT_1, SPELL_AURA_PERIODIC_ENERGIZE);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_impl();
    }
};

void AddSC_boss_moam()
{
    new boss_moam();
    new npc_obsidian_destroyer();
    new spell_energize_moam();
}

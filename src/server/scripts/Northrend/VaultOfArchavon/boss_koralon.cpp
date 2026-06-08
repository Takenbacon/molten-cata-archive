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
#include "vault_of_archavon.h"

enum Events
{
    // Koralon
    EVENT_BURNING_BREATH                = 1,
    EVENT_BURNING_FURY,
    EVENT_FLAME_CINDER,
    EVENT_METEOR_FISTS,
    EVENT_BERSERK,

    // Flame Warder
    EVENT_FW_LAVA_BIRST,
    EVENT_FW_METEOR_FISTS
};

enum Spells
{
    // Spells Koralon
    SPELL_BURNING_BREATH                        = 66665,
    SPELL_BURNING_FURY                          = 66721,
    SPELL_FLAME_CINDER                          = 66682,
    SPELL_METEOR_FISTS                          = 66725,
    SPELL_METEOR_FISTS_DAMAGE                   = 66765,
    SPELL_BERSERK                               = 26662,

    // Spells Flame Warder
    SPELL_FW_LAVA_BIRST                         = 66813,
    SPELL_FW_METEOR_FISTS                       = 66808,
    SPELL_FW_METEOR_FISTS_DAMAGE                = 66809
};

enum Other
{
    ENTRY_BURNING_BREATH_STALKER                = 35015
};

class DelayEventGoAround : public BasicEvent
{
public:
    DelayEventGoAround(Creature* creature, Position position) : stalker(creature), pos(position) { }

private:
    bool Execute(uint64 /*time*/, uint32 /*diff*/)
    {
        stalker->GetMotionMaster()->MoveCirclePath(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), 8.0f, true, 20, false, false, 25.0f);
        return true;
    }

private:
    Creature* stalker;
    Position pos;
};

class boss_koralon : public CreatureScript
{
    public:
        boss_koralon() : CreatureScript("boss_koralon") { }

        struct boss_koralonAI : public BossAI
        {
            boss_koralonAI(Creature* creature) : BossAI(creature, DATA_KORALON) { }

            void EnterCombat(Unit* /*who*/) override
            {
                DoCast(me, SPELL_BURNING_FURY);

                events.ScheduleEvent(EVENT_BURNING_FURY, 20000);
                events.ScheduleEvent(EVENT_BURNING_BREATH, 12500);
                events.ScheduleEvent(EVENT_METEOR_FISTS, 45000);
                events.ScheduleEvent(EVENT_FLAME_CINDER, 30000);
                events.ScheduleEvent(EVENT_BERSERK, 300000);

                _EnterCombat();
            }

            void SpawnBurningBreathStalker()
            {
                if (Creature* stalker = me->SummonCreature(ENTRY_BURNING_BREATH_STALKER, me->GetNearPosition(8.0f, 0.0f), TEMPSUMMON_TIMED_DESPAWN, 4500))
                {
                    stalker->AddUnitState(UNIT_STATE_IGNORE_PATHFINDING);
                    stalker->m_Events.AddEvent(new DelayEventGoAround(stalker, me->GetPosition()), stalker->m_Events.CalculateTime(1500));
                }
            }

            void ExecuteEvent(uint32 eventId) override
            {
                switch (eventId)
                {
                    case EVENT_BURNING_FURY:
                        DoCast(me, SPELL_BURNING_FURY);
                        events.ScheduleEvent(EVENT_BURNING_FURY, 20000);
                        break;
                    case EVENT_BURNING_BREATH:
                        SpawnBurningBreathStalker();
                        DoCast(SPELL_BURNING_BREATH);
                        events.ScheduleEvent(EVENT_BURNING_BREATH, 45000);
                        break;
                    case EVENT_METEOR_FISTS:
                        DoCast(me, SPELL_METEOR_FISTS);
                        events.ScheduleEvent(EVENT_METEOR_FISTS, 47000);
                        break;
                    case EVENT_FLAME_CINDER:
                        DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true), SPELL_FLAME_CINDER);
                        events.ScheduleEvent(EVENT_FLAME_CINDER, 30000);
                        break;
                    case EVENT_BERSERK:
                        DoCast(SPELL_BERSERK);
                        break;
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_koralonAI(creature);
        }
};

/*######
##  Npc Flame Warder
######*/
class npc_flame_warder : public CreatureScript
{
    public:
        npc_flame_warder() : CreatureScript("npc_flame_warder") { }

        struct npc_flame_warderAI : public ScriptedAI
        {
            npc_flame_warderAI(Creature* creature) : ScriptedAI(creature) { }

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                DoZoneInCombat();
                events.ScheduleEvent(EVENT_FW_LAVA_BIRST, 5000);
                events.ScheduleEvent(EVENT_FW_METEOR_FISTS, 10000);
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
                        case EVENT_FW_LAVA_BIRST:
                            DoCastVictim(SPELL_FW_LAVA_BIRST);
                            events.ScheduleEvent(EVENT_FW_LAVA_BIRST, 15000);
                            break;
                        case EVENT_FW_METEOR_FISTS:
                            DoCast(me, SPELL_FW_METEOR_FISTS);
                            events.ScheduleEvent(EVENT_FW_METEOR_FISTS, 20000);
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
            return new npc_flame_warderAI(creature);
        }
};

class spell_koralon_meteor_fists : public SpellScriptLoader
{
    public:
        spell_koralon_meteor_fists() : SpellScriptLoader("spell_koralon_meteor_fists") { }

        class spell_koralon_meteor_fists_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_koralon_meteor_fists_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_METEOR_FISTS_DAMAGE))
                    return false;
                return true;
            }

            void TriggerFists(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                GetTarget()->CastSpell(eventInfo.GetProcTarget(), SPELL_METEOR_FISTS_DAMAGE, true, NULL, aurEff);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_koralon_meteor_fists_AuraScript::TriggerFists, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_koralon_meteor_fists_AuraScript();
        }
};

class spell_koralon_meteor_fists_damage : public SpellScriptLoader
{
    public:
        spell_koralon_meteor_fists_damage() : SpellScriptLoader("spell_koralon_meteor_fists_damage") { }

        class spell_koralon_meteor_fists_damage_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_koralon_meteor_fists_damage_SpellScript);

        public:
            spell_koralon_meteor_fists_damage_SpellScript()
            {
                _chainTargets = 0;
            }

        private:
            void FilterTargets(WorldObjectList& targets)
            {
                _chainTargets = targets.size();
            }

            void CalculateSplitDamage()
            {
                if (_chainTargets)
                    SetHitDamage(GetHitDamage() / (_chainTargets + 1));
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_koralon_meteor_fists_damage_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_TARGET_ENEMY);
                OnHit += SpellHitFn(spell_koralon_meteor_fists_damage_SpellScript::CalculateSplitDamage);
            }

        private:
            uint8 _chainTargets;
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_koralon_meteor_fists_damage_SpellScript();
        }
};

class spell_flame_warder_meteor_fists : public SpellScriptLoader
{
    public:
        spell_flame_warder_meteor_fists() : SpellScriptLoader("spell_flame_warder_meteor_fists") { }

        class spell_flame_warder_meteor_fists_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_flame_warder_meteor_fists_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_FW_METEOR_FISTS_DAMAGE))
                    return false;
                return true;
            }

            void TriggerFists(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                GetTarget()->CastSpell(eventInfo.GetProcTarget(), SPELL_FW_METEOR_FISTS_DAMAGE, true, NULL, aurEff);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_flame_warder_meteor_fists_AuraScript::TriggerFists, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_flame_warder_meteor_fists_AuraScript();
        }
};

void AddSC_boss_koralon()
{
    new boss_koralon();
    new npc_flame_warder();
    new spell_koralon_meteor_fists();
    new spell_koralon_meteor_fists_damage();
    new spell_flame_warder_meteor_fists();
}

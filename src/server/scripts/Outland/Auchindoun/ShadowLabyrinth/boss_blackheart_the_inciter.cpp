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
#include "shadow_labyrinth.h"

enum BlackheartTheInciter
{
    SPELL_INCITE_CHAOS          = 33676,
    SPELL_INCITE_CHAOS_AURA     = 33684,    // Debuff applied to each member of the party
    ENTRY_BLACKHEART_DUMMY      = 19300,    // First of the 5 npcs used to Charm players

    SPELL_CHARGE                = 33709,
    SPELL_WAR_STOMP             = 33707,

    SAY_INTRO                   = 0,
    SAY_AGGRO                   = 1,
    SAY_SLAY                    = 2,
    SAY_HELP                    = 3,
    SAY_DEATH                   = 4,

    EVENT_INCITE_CHAOS          = 1,
    EVENT_CHARGE_ATTACK         = 2,
    EVENT_WAR_STOMP             = 3,

    ACTION_CHAOS_OVER           = 1
};

class boss_blackheart_the_inciter : public CreatureScript
{
    public:
        boss_blackheart_the_inciter() : CreatureScript("boss_blackheart_the_inciter") { }

        struct boss_blackheart_the_inciterAI : public BossAI
        {
            boss_blackheart_the_inciterAI(Creature* creature) : BossAI(creature, DATA_BLACKHEART_THE_INCITER) 
            {
                bChaos = false;
            }

            void Reset() override
            {
                _Reset();
                bChaos = false;
            }
            
            void EnterCombat(Unit* /*who*/) override
            {
                me->CallForHelp(200.0f);

                _EnterCombat();

                events.ScheduleEvent(EVENT_INCITE_CHAOS, 20000);
                events.ScheduleEvent(EVENT_CHARGE_ATTACK, 5000);
                events.ScheduleEvent(EVENT_WAR_STOMP, 15000);

                Talk(SAY_AGGRO);
            }

            void EnterEvadeMode() override
            {
                if (bChaos)
                    return;

                BossAI::EnterEvadeMode();
            }

            void KilledUnit(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_SLAY);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_CHAOS_OVER && bChaos)
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_PACIFIED);
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_NONE);
                    DoResetThreat();
                    bChaos = false;
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (bChaos || !UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_INCITE_CHAOS:
                        {
                            if (!SelectTarget(SELECT_TARGET_TOPAGGRO, 1))
                                return;

                            bChaos = true;
                            DoCast(SPELL_INCITE_CHAOS);
                            me->AttackStop();
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_PACIFIED);
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_LAUGH);

                            events.ScheduleEvent(EVENT_INCITE_CHAOS, 40000);
                            break;
                        }
                        case EVENT_CHARGE_ATTACK:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                DoCast(target, SPELL_CHARGE);
                            events.ScheduleEvent(EVENT_CHARGE, urand(15000, 25000));
                            break;
                        case EVENT_WAR_STOMP:
                            DoCast(me, SPELL_WAR_STOMP);
                            events.ScheduleEvent(EVENT_WAR_STOMP, urand(18000, 24000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }

        private:
            bool bChaos;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetShadowLabyrinthAI<boss_blackheart_the_inciterAI>(creature);
        }
};

class spell_incite_chaos : public SpellScriptLoader
{
public:
    spell_incite_chaos() : SpellScriptLoader("spell_incite_chaos") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        // A hacky way to use OnObjectAreaTargetSelect to actually implement the effect,
        // it provides a targetlist
        void Effect(WorldObjectList& targets)
        {
            if (!GetCreatureCaster())
                return;

            uint8 i = 0;
            for (auto& target : targets)
                if (Player* player = target->ToPlayer())
                    if (Creature* inciter = GetCaster()->SummonCreature(ENTRY_BLACKHEART_DUMMY + i++, player->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 20000))
                    {
                        inciter->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PACIFIED);
                        inciter->SetVisible(false);
                        inciter->CastSpell(player, SPELL_INCITE_CHAOS_AURA, true);
                    }
        }

        void Register() override
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::Effect, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

class spell_incite_chaos_aura : public SpellScriptLoader
{
public:
    spell_incite_chaos_aura() : SpellScriptLoader("spell_incite_chaos_aura") { }

private:
    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl);

        void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if (Unit* target = GetTarget())
                if (Creature* blackheart = target->FindNearestCreature(18667, 200.0f))
                {
                    blackheart->AI()->DoAction(ACTION_CHAOS_OVER);
                    blackheart->AddThreat(target, 100.0f);
                }
        }

        void Register() override
        {
            OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_MOD_CHARM, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_script_impl();
    }
};

void AddSC_boss_blackheart_the_inciter()
{
    new boss_blackheart_the_inciter();
    new spell_incite_chaos();
    new spell_incite_chaos_aura();
}

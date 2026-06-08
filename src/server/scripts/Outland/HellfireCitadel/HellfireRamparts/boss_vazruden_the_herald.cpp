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
#include "hellfire_ramparts.h"

enum
{
    ACTION_SUMMON_BOSSES          = 1,
    ACTION_CHANGE_POSITION        = 2,
    ACTION_NAZAN_LAND             = 3,
    ACTION_RESET_ENCOUNTER        = 4,

    SAY_INTRO                     = 0,

    SAY_WIPE                      = 0,
    SAY_AGGRO                     = 1,
    SAY_KILL                      = 2,
    SAY_DIE                       = 3,

    EMOTE                         = 0,

    SPELL_FIREBALL                = 34653,
    SPELL_FIREBALL_H              = 36920,
    SPELL_CONE_OF_FIRE            = 30926,
    SPELL_CONE_OF_FIRE_H          = 36921,
    SPELL_SUMMON_LIQUID_FIRE      = 23971,
    SPELL_SUMMON_LIQUID_FIRE_H    = 30928,
    SPELL_BELLOWING_ROAR          = 39427,

    SPELL_REVENGE                 = 19130,
    SPELL_REVENGE_H               = 40392,
    SPELL_SHIELD_SLAM             = 30688,
    SPELL_VAZRUDENS_MARK          = 30689,

    SPELL_KIDNEY_SHOT             = 30621,

    EVENT_SHIELD_SLAM             = 1,
    EVENT_REVENGE,
    EVENT_VAZRUDENS_MARK,

    EVENT_FLIGHT_POSITION,
    EVENT_FIREBALL,
    EVENT_CONE_OF_FIRE,
    EVENT_BELLOWING_ROAR
};

Position const VazrudenMiddle = { -1406.5f, 1746.5f, 81.2f, 5.48f };

Position const NazanPositions[2] =
{
    { -1430.0f, 1705.0f, 112.0f, 0.96f },
    { -1377.0f, 1760.0f, 112.0f, 3.95f }
};

class boss_nazan : public CreatureScript
{
    public:
        boss_nazan() : CreatureScript("boss_nazan") { }

        struct boss_nazanAI : public BossAI
        {
            boss_nazanAI(Creature* creature) : BossAI(creature, DATA_NAZAN) { }

            void Reset() override
            {
                flightPosition = 0;
                landed = false;
                SetCombatMovement(false);
                me->SetDisableGravity(true);
                DoZoneInCombat();
                DoAction(ACTION_CHANGE_POSITION);
                events.ScheduleEvent(EVENT_FIREBALL, me->GetSplineDuration() + 250);
            }

            void EnterEvadeMode() override
            {
                instance->SetBossState(DATA_NAZAN, SPECIAL);
                me->DespawnOrUnsummon();
            }

            void DoAction(int32 param) override
            {
                if (param == ACTION_NAZAN_LAND && !landed)
                {
                    landed = true;
                    Talk(EMOTE);
                    SetCombatMovement(true);
                    me->SetDisableGravity(false);
                    if (me->GetVictim()) DoStartMovement(me->GetVictim());
                    events.CancelEvent(EVENT_FLIGHT_POSITION);
                    events.ScheduleEvent(EVENT_CONE_OF_FIRE, 10000);
                    if (IsHeroic()) events.ScheduleEvent(EVENT_BELLOWING_ROAR, 25000);
                }
                else if (param == ACTION_CHANGE_POSITION)
                {
                    me->GetMotionMaster()->MoveSplinePoint(flightPosition ? NazanPositions[1] : NazanPositions[0], 17.0f, false, true);
                    flightPosition = !flightPosition;
                }
            }
            
            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (!landed && HealthBelowPct(20))
                    DoAction(ACTION_NAZAN_LAND);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FLIGHT_POSITION:
                            DoAction(ACTION_CHANGE_POSITION);
                            events.RescheduleEvent(EVENT_FIREBALL, me->GetSplineDuration() + 250);
                            events.ScheduleEvent(EVENT_FLIGHT_POSITION, 30000);
                            break;
                        case EVENT_FIREBALL:
                            DoCastVictim(IsHeroic() ? SPELL_FIREBALL_H : SPELL_FIREBALL);
                            events.ScheduleEvent(EVENT_FIREBALL, urand(4000, 7000));
                            break;
                        case EVENT_CONE_OF_FIRE:
                            DoCast(IsHeroic() ? SPELL_CONE_OF_FIRE_H : SPELL_CONE_OF_FIRE);
                            events.ScheduleEvent(EVENT_CONE_OF_FIRE, urand(12000, 15000));
                            break;
                        case EVENT_BELLOWING_ROAR:
                            DoCast(SPELL_BELLOWING_ROAR);
                            events.ScheduleEvent(EVENT_BELLOWING_ROAR, 45000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }

            private:
                bool flightPosition;
                bool landed;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_nazanAI(creature);
        }
};

class boss_vazruden : public CreatureScript
{
    public:
        boss_vazruden() : CreatureScript("boss_vazruden") { }

        struct boss_vazrudenAI : public BossAI
        {
            boss_vazrudenAI(Creature* creature) : BossAI(creature, DATA_VAZRUDEN) { }
            
            void Reset() override { }

            void EnterCombat(Unit* who) override
            {
                me->m_Events.AddEvent(new DelayEventTalkTo(me, SAY_AGGRO, who->GetGUID(), false), me->m_Events.CalculateTime(8000));
                
                revengeCD = false;
                nazanLanded = false;
                events.ScheduleEvent(EVENT_SHIELD_SLAM, 5000);
                events.ScheduleEvent(EVENT_VAZRUDENS_MARK, 10000);

                _EnterCombat();
            }

            void HitOutcome(MeleeHitOutcome outcome, bool incoming) override
            {
                if (incoming && !revengeCD)
                {
                    switch (outcome)
                    {
                        case MELEE_HIT_DODGE:
                        case MELEE_HIT_PARRY:
                        case MELEE_HIT_BLOCK:
                            DoCastVictim(IsHeroic() ? SPELL_REVENGE_H : SPELL_REVENGE);
                            revengeCD = true;
                            events.ScheduleEvent(EVENT_REVENGE, 4000);
                            break;
                    }
                }
            }

            void EnterEvadeMode() override
            {
                Talk(SAY_WIPE);
                instance->SetBossState(DATA_VAZRUDEN, SPECIAL);
                me->DespawnOrUnsummon();
            }

            void KilledUnit(Unit* who) override
            {
                Talk(SAY_KILL);
            }

            void JustDied(Unit* killer) override
            {
                Talk(SAY_DIE);

                _JustDied();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (!nazanLanded && HealthBelowPct(40))
                {
                    if (Creature* nazan = me->FindNearestCreature(NPC_NAZAN, 100.0f))
                    {
                        nazanLanded = true;
                        nazan->AI()->DoAction(ACTION_NAZAN_LAND);
                    }
                }                        

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHIELD_SLAM:
                            DoCastVictim(SPELL_SHIELD_SLAM);
                            events.ScheduleEvent(EVENT_SHIELD_SLAM, 10000);
                            break;
                        case EVENT_VAZRUDENS_MARK:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM))
                                DoCast(target, SPELL_VAZRUDENS_MARK);
                            events.ScheduleEvent(EVENT_VAZRUDENS_MARK, 20000);
                            break;
                        case EVENT_REVENGE:
                            revengeCD = false;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }

            private:
                bool revengeCD;
                bool nazanLanded;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_vazrudenAI(creature);
        }
};

class boss_vazruden_the_herald : public CreatureScript
{
    public:
        boss_vazruden_the_herald() : CreatureScript("boss_vazruden_the_herald") { }

        struct boss_vazruden_the_heraldAI : public ScriptedAI
        {
            boss_vazruden_the_heraldAI(Creature* creature) : ScriptedAI(creature) { }

            void InitializeAI() override
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                {
                    instance->SetBossState(DATA_NAZAN, SPECIAL);
                    instance->SetBossState(DATA_VAZRUDEN, SPECIAL);
                }

                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PACIFIED | UNIT_FLAG_NON_ATTACKABLE);
                me->SetDisableGravity(true);
                countDeadSentries = 0;
            }

            void DoAction (int32 param) override
            {
                if (param == ACTION_SUMMON_BOSSES)
                {
                    me->SetVisible(false);
                    me->AddUnitState(UNIT_STATE_ROOT);

                    if (Creature* Vazruden = me->SummonCreature(NPC_VAZRUDEN, VazrudenMiddle, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 6000000))
                        if (Player* target = ObjectAccessor::GetPlayer(*me, targetGUID))
                            Vazruden->AI()->AttackStart(target);

                    Creature* Nazan = me->SummonCreature(NPC_NAZAN, me->GetPosition(), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 6000000);
                }
                else if (param == ACTION_RESET_ENCOUNTER)
                {
                    float x, y, z;
                    me->GetRespawnPosition(x, y, z);
                    me->SetHomePosition(x, y, z, 0.0f);
                    me->SetVisible(true);
                    me->ClearUnitState(UNIT_STATE_ROOT);
                    countDeadSentries = 0;
                }
            }
            
            void SentryDownBy(ObjectGuid killerguid)
            {
                countDeadSentries++;

                if (countDeadSentries == 2)
                {
                    targetGUID = killerguid;
                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MoveSplinePoint(VazrudenMiddle.m_positionX, VazrudenMiddle.m_positionY, VazrudenMiddle.m_positionZ + 5.0f, 10.0f, false, true);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_BOSSES), me->m_Events.CalculateTime(me->GetSplineDuration()));
                    Talk(SAY_INTRO);
                }
            }

            private:
                uint8 countDeadSentries;
                ObjectGuid targetGUID;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_vazruden_the_heraldAI(creature);
        }
};

class npc_hellfire_sentry : public CreatureScript
{
    public:
        npc_hellfire_sentry() : CreatureScript("npc_hellfire_sentry") { }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void Reset() override
            {
                KidneyShot_Timer = urand(3000, 7000);
            }

            void JustDied(Unit* killer) override
            {
                if (Creature* herald = me->FindNearestCreature(NPC_VAZRUDEN_HERALD, 200.0f))
                    ENSURE_AI(boss_vazruden_the_herald::boss_vazruden_the_heraldAI, herald->AI())->SentryDownBy(killer->GetGUID());
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (KidneyShot_Timer <= diff)
                {
                    DoCastVictim(SPELL_KIDNEY_SHOT);
                    KidneyShot_Timer = 20000;
                }
                else KidneyShot_Timer -= diff;

                DoMeleeAttackIfReady();
            }

            private:
                uint32 KidneyShot_Timer;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }
};

class spell_nazan_fireball : public SpellScriptLoader
{
public:
    spell_nazan_fireball() : SpellScriptLoader("spell_nazan_fireball") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleScriptEffect(SpellEffIndex /*effindex*/)
        {
            if (Unit* target = GetHitUnit())
            {
                switch (GetSpellInfo()->Id)
                {
                    case SPELL_FIREBALL:
                        target->CastSpell(target, SPELL_SUMMON_LIQUID_FIRE, true);
                        break;
                    case SPELL_FIREBALL_H:
                        target->CastSpell(target, SPELL_SUMMON_LIQUID_FIRE_H, true);
                        break;
                }
            }
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScriptEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

class spell_vazrudens_mark : public SpellScriptLoader
{
public:
    spell_vazrudens_mark() : SpellScriptLoader("spell_vazrudens_mark") { }

    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl);
        
        void OnPeriodic(AuraEffect const* aurEff)
        {
            PreventDefaultAction();

            if (Unit* target = GetTarget())
            {
                target->CastSpell(target, 30690, true);
            }
        }

        void Register() override
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };
    
    AuraScript* GetAuraScript() const override
    {
        return new aura_script_impl();
    }
};

void AddSC_boss_vazruden_the_herald()
{
    new boss_vazruden_the_herald();
    new boss_vazruden();
    new boss_nazan();
    new npc_hellfire_sentry();
    new spell_nazan_fireball();
    new spell_vazrudens_mark();
}
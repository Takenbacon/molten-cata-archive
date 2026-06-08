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

enum GrandmasterVorpil
{
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    SAY_HELP                        = 2,
    SAY_SLAY                        = 3,
    SAY_DEATH                       = 4,

    SPELL_RAIN_OF_FIRE              = 33617,
    H_SPELL_RAIN_OF_FIRE            = 39363,

    SPELL_DRAW_SHADOWS              = 33563,
    SPELL_SHADOWBOLT_VOLLEY         = 33841,
    SPELL_BANISH                    = 38791,

    NPC_VOID_TRAVELER               = 19226,

    EVENT_SHADOWBOLT_VOLLEY         = 1,
    EVENT_BANISH                    = 2,
    EVENT_DRAW_SHADOWS              = 3,
    EVENT_SUMMON_TRAVELER           = 4,

    ACTION_RAIN_FIRE                = 1,

    SPELL_SACRIFICE                 = 33587,
    SPELL_SHADOW_NOVA               = 33846,
    SPELL_EMPOWERING_SHADOWS        = 33783,

    NPC_VOID_PORTAL                 = 19224,
    SPELL_SUMMON_PORTAL             = 33566,
    SPELL_VOID_PORTAL_VISUAL        = 33569
};

Position const VorpilPosition = { -252.8820f, -264.3030f, 17.1f, 0.0f };

float VoidPortalCoords[5][3] =
{
    {-283.5894f, -239.5718f, 12.7f},
    {-306.5853f, -258.4539f, 12.7f},
    {-295.8789f, -269.0899f, 12.7f},
    {-209.3401f, -262.7564f, 17.1f},
    {-261.4533f, -297.3298f, 17.1f}
};

class boss_grandmaster_vorpil : public CreatureScript
{
    public:
        boss_grandmaster_vorpil() : CreatureScript("boss_grandmaster_vorpil") { }

        struct boss_grandmaster_vorpilAI : public BossAI
        {
            boss_grandmaster_vorpilAI(Creature* creature) : BossAI(creature, DATA_GRANDMASTER_VORPIL) 
            {
                bIntro = false;
                bDrawShadows = false;
            }

            void SummonPortals()
            {
                for (uint8 i = 0; i < 5; ++i)
                    if (Creature* portal = me->SummonCreature(NPC_VOID_PORTAL, VoidPortalCoords[i][0], VoidPortalCoords[i][1], VoidPortalCoords[i][2], 0, TEMPSUMMON_CORPSE_DESPAWN, 3000000))
                    {
                        portal->CastSpell(portal, SPELL_VOID_PORTAL_VISUAL, true);
                        portal->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PACIFIED);
                        portal->AddUnitState(UNIT_STATE_ROOT);
                    }
            }

            void spawnVoidTraveler()
            {
                uint8 pos = urand(0, 4);
                me->SummonCreature(NPC_VOID_TRAVELER, VoidPortalCoords[pos][0], VoidPortalCoords[pos][1], VoidPortalCoords[pos][2], 0, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
                
                if (urand(0, 4) < 1)
                    Talk(SAY_HELP);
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

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();

                events.ScheduleEvent(EVENT_SHADOWBOLT_VOLLEY, urand(7000, 14000));
                events.ScheduleEvent(EVENT_DRAW_SHADOWS, 45000);
                events.ScheduleEvent(EVENT_SUMMON_TRAVELER, 5000);
                if (IsHeroic())
                    events.ScheduleEvent(EVENT_BANISH, 17000);

                Talk(SAY_AGGRO);

                SummonPortals();
            }

            void MoveInLineOfSight(Unit* who) override
            {
                if (!bIntro && me->IsWithinLOSInMap(who) && me->IsWithinDistInMap(who, 100.0f) && me->IsValidAttackTarget(who))
                {
                    Talk(SAY_INTRO);
                    bIntro = true;
                }

                BossAI::MoveInLineOfSight(who);
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_RAIN_FIRE && bDrawShadows)
                {
                    bDrawShadows = false;
                    me->NearTeleportTo(VorpilPosition);
                    DoCast(IsHeroic() ? H_SPELL_RAIN_OF_FIRE : SPELL_RAIN_OF_FIRE);
                }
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
                        case EVENT_SHADOWBOLT_VOLLEY:
                            DoCast(SPELL_SHADOWBOLT_VOLLEY);
                            events.ScheduleEvent(EVENT_SHADOWBOLT_VOLLEY, urand(15000, 30000));
                            break;
                        case EVENT_BANISH:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f))
                                 DoCast(target, SPELL_BANISH);
                            events.ScheduleEvent(EVENT_BANISH, 16000);
                            break;
                        case EVENT_DRAW_SHADOWS:
                            bDrawShadows = true;
                            DoCast(me, SPELL_DRAW_SHADOWS, true);
                            events.RescheduleEvent(EVENT_SHADOWBOLT_VOLLEY, 6000);
                            events.ScheduleEvent(EVENT_DRAW_SHADOWS, 30000);
                            break;
                        case EVENT_SUMMON_TRAVELER:
                            spawnVoidTraveler();
                            // Summons faster when below 20%
                            if (HealthBelowPct(20))
                                events.ScheduleEvent(EVENT_SUMMON_TRAVELER, 5000);
                            else
                                events.ScheduleEvent(EVENT_SUMMON_TRAVELER, 10000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }

            private:
                bool bIntro;
                bool bDrawShadows;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetShadowLabyrinthAI<boss_grandmaster_vorpilAI>(creature);
        }
};

class npc_voidtraveler : public CreatureScript
{
    public:
        npc_voidtraveler() : CreatureScript("npc_voidtraveler") { }

        struct npc_voidtravelerAI : public ScriptedAI
        {
            npc_voidtravelerAI(Creature* creature) : ScriptedAI(creature)
            {
                moveTimer = 0;
                bSacrificed = false;
                instance = creature->GetInstanceScript();
            }

            void InitializeAI() override
            {
                me->SetSpeed(MOVE_RUN, 0.7f);
                me->SetReactState(REACT_PASSIVE);

                if (Creature* vorpil = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_GRANDMASTER_VORPIL)))
                    me->GetMotionMaster()->MoveFollow(vorpil, 0, 0);
            }
            
            void EnterCombat(Unit* /*who*/) override { }

            void UpdateAI(uint32 diff) override
            {
                if (moveTimer <= diff)
                {
                    Creature* vorpil = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_GRANDMASTER_VORPIL));
                    
                    if (!vorpil)
                        return;

                    if (bSacrificed)
                    {
                        DoCast(vorpil, SPELL_EMPOWERING_SHADOWS, true);
                        DoCast(me, SPELL_SHADOW_NOVA, true);
                        me->Kill(me);
                        return;
                    }

                    if (me->IsWithinDist(vorpil, 5.0f))
                    {
                        DoCast(me, SPELL_SACRIFICE, false);
                        bSacrificed = true;
                        moveTimer = 500;
                        return;
                    }

                    moveTimer = 1000;
                }
                else
                    moveTimer -= diff;
            }

        private:
            InstanceScript* instance;
            uint32 moveTimer;
            bool bSacrificed;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetShadowLabyrinthAI<npc_voidtravelerAI>(creature);
        }
};

class spell_vorpil_draw_shadows : public SpellScriptLoader
{
public:
    spell_vorpil_draw_shadows() : SpellScriptLoader("spell_vorpil_draw_shadows") { }

    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl);

        void HandlePeriodicTick(AuraEffect const* /*aurEff*/)
        {
            PreventDefaultAction();

            Unit* caster = GetCaster();
            Unit* target = GetTarget();

            if (caster && caster->ToCreature() && target)
            {
                target->NearTeleportTo(VorpilPosition);
                caster->ToCreature()->AI()->DoAction(ACTION_RAIN_FIRE);
            }
        }

        void Register() override
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodicTick, EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_script_impl();
    }
};

void AddSC_boss_grandmaster_vorpil()
{
    new boss_grandmaster_vorpil();
    new npc_voidtraveler();
    new spell_vorpil_draw_shadows();
}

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

#include "ScriptMgr.h"
#include "serpent_shrine.h"

enum
{
    TYPE_MINION_ID  = 1,
};

const Position AmbusherSP[6] =
{
    { 77.4541f, -329.743f, -22.572f, 0.f },
    { 106.646f, -347.532f, -22.575f, 0.f },
    { 102.481f, -467.565f, -22.575f, 0.f },
    { 83.3871f, -497.400f, -22.575f, 0.f },
    { 27.9904f, -512.468f, -22.575f, 0.f },
    { -37.827f, -494.779f, -22.575f, 0.f },
};

const Position GuardianSP[3] =
{
    { 101.4820f, -432.961f, -22.575f, 0.f },
    { 28.02170f, -353.998f, -22.575f, 0.f },
    { -28.2179f, -415.494f, -22.575f, 0.f },
};

class boss_the_lurker_below : public CreatureScript
{
    public:
        boss_the_lurker_below() : CreatureScript("boss_the_lurker_below") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<boss_the_lurker_belowAI>(creature);
        }

        struct boss_the_lurker_belowAI : public BossAI
        {
            boss_the_lurker_belowAI(Creature* creature) : BossAI(creature, BOSS_THE_LURKER_BELOW) { }

            enum
            {
                EVENT_EMERGED_PHASE     = 1,
                EVENT_SPOUT             = 2,
                EVENT_WHIRL             = 3,
                EVENT_WATER_BOLT        = 4,
                EVENT_GEYSER            = 5,
                EVENT_SUBMERGED_PHASE   = 6,

                SPELL_SPOUT             = 37431,
                SPELL_SPOUT_PERIODIC    = 37429,
                SPELL_KNOCKBACK         = 19813,
                SPELL_GEYSER            = 37478,
                SPELL_WHIRL             = 37660,
                SPELL_WATERBOLT         = 37138,

                NPC_COILFANG_GUARDIAN   = 21873,
                NPC_COILFANG_AMBUSHER   = 21865,

                ACTION_EMERGE_START     = 1,
                ACTION_EMERGE_DONE      = 2,
                ACTION_SUBMERGE_START   = 3,
                ACTION_SUBMERGE_DONE    = 4,
                ACTION_SPOUT_DONE       = 5,

                EMOTE_SPOUT             = 1,
            };

            bool spawned;
            bool spout;

            void InitializeAI()
            {
                spawned = false;
                me->SetVisible(false);
                me->SetDisableGravity(true);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                me->SetFlag(UNIT_NPC_EMOTESTATE, EMOTE_STATE_SUBMERGED);
                SetCombatMovement(false);
                Reset();
            }

            void Reset() override
            {
                _Reset();

                if (spawned)
                {
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_NPC_EMOTESTATE, EMOTE_STATE_SUBMERGED);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                }

                spout = false;
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        spawned = true;
                        me->SetVisible(true);
                        me->HandleEmoteCommand(EMOTE_ONESHOT_EMERGE);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EMERGE_START), me->m_Events.CalculateTime(500));
                        break;
                    case ACTION_EMERGE_START:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_EMERGE);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EMERGE_DONE), me->m_Events.CalculateTime(4000));
                        break;
                    case ACTION_EMERGE_DONE:
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->RemoveFlag(UNIT_NPC_EMOTESTATE, EMOTE_STATE_SUBMERGED);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                        break;
                    case ACTION_SUBMERGE_START:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_SUBMERGE);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUBMERGE_DONE), me->m_Events.CalculateTime(4000));
                        break;
                    case ACTION_SUBMERGE_DONE:
                        me->SetFlag(UNIT_NPC_EMOTESTATE, EMOTE_STATE_SUBMERGED);
                        break;
                    case ACTION_SPOUT_DONE:
                        spout = false;
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->RemoveAura(SPELL_SPOUT_PERIODIC);
                        events.RescheduleEvent(EVENT_WHIRL, 1000);
                        events.RescheduleEvent(EVENT_WATER_BOLT, 5000);
                        events.RescheduleEvent(EVENT_GEYSER, urand(8000, 12000));
                        events.ScheduleEvent(EVENT_SPOUT, 45000);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_WATER_BOLT, 15000);
                events.ScheduleEvent(EVENT_WHIRL, 18000);
                events.ScheduleEvent(EVENT_GEYSER, urand(15000, 20000));
                events.ScheduleEvent(EVENT_SPOUT, 45000);
                events.ScheduleEvent(EVENT_SUBMERGED_PHASE, 90000);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING) || spout)
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SUBMERGED_PHASE:
                            {
                                for (uint8 i = 0; i < 6; ++i)
                                    if (Creature* ambusher = me->SummonCreature(NPC_COILFANG_AMBUSHER, AmbusherSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                                        if (ambusher->IsAIEnabled())
                                            ambusher->AI()->SetData(TYPE_MINION_ID, i);

                                for (uint8 i = 0; i < 3; ++i)
                                    if (Creature* guardian = me->SummonCreature(NPC_COILFANG_GUARDIAN, GuardianSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                                        if (guardian->IsAIEnabled())
                                            guardian->AI()->SetData(TYPE_MINION_ID, i);

                                me->SetReactState(REACT_PASSIVE);
                                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                                AttackStop();
                                DoAction(ACTION_SUBMERGE_START);
                                events.Reset();
                                events.ScheduleEvent(EVENT_EMERGED_PHASE, 60000);
                            }
                            break;
                        case EVENT_EMERGED_PHASE:
                            DoAction(ACTION_EMERGE_START);
                            events.ScheduleEvent(EVENT_SPOUT, 4500);
                            events.ScheduleEvent(EVENT_SUBMERGED_PHASE, 120000);
                            break;
                        case EVENT_SPOUT:
                            spout = true;
                            Talk(EMOTE_SPOUT);
                            me->SetReactState(REACT_PASSIVE);
                            AttackStop();
                            me->CastSpell(me, SPELL_SPOUT, false);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SPOUT_DONE), me->m_Events.CalculateTime(23000), true, DEFAULT_BASIC_EVENT_ID);
                            break;
                        case EVENT_WATER_BOLT:
                            {
                                if (!me->IsWithinMeleeRange(me->GetVictim()))
                                {
                                    auto const& threatlist = me->getThreatManager().getThreatList();

                                    for (auto ref : threatlist)
                                    {
                                        if (Unit* target = ObjectAccessor::GetUnit((*me), ref->getUnitGuid()))
                                        {
                                            if (me->IsWithinMeleeRange(target))
                                            {
                                                me->AddThreat(target, me->getThreatManager().getThreat(me->GetVictim()));
                                                me->getThreatManager().modifyThreatPercent(me->GetVictim(), -100);
                                                AttackStart(target);
                                                events.ScheduleEvent(EVENT_WATER_BOLT, 1000);
                                                return;
                                            }
                                        }
                                    }

                                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.f, true))
                                        me->CastSpell(target, SPELL_WATERBOLT, false);
                                }

                                events.ScheduleEvent(EVENT_WATER_BOLT, 1000);
                            }
                            break;
                        case EVENT_WHIRL:
                            DoCast(me, SPELL_WHIRL);
                            events.ScheduleEvent(EVENT_WHIRL, 18000);
                            break;
                        case EVENT_GEYSER:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.f, true))
                                    me->CastSpell(target, SPELL_GEYSER, false);

                                events.ScheduleEvent(EVENT_GEYSER, urand(15000, 20000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_lurker_coilfang_ambusher : public CreatureScript
{
    public:
        npc_lurker_coilfang_ambusher() : CreatureScript("npc_lurker_coilfang_ambusher") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_lurker_coilfang_ambusherAI(creature);
        }

        struct npc_lurker_coilfang_ambusherAI : public ScriptedAI
        {
            npc_lurker_coilfang_ambusherAI(Creature* creature)
                : ScriptedAI(creature)
                , minionId(0)
            { }

            enum
            {
                EVENT_SHOOT                 = 1,
                EVENT_SPREAD_SHOT           = 2,

                SPELL_SPREAD_SHOT           = 37790,
                SPELL_SHOOT                 = 37770,

                ACTION_JUMP_FROM_WATER      = 1,
                ACTION_CONTINUE_MOVEMENT    = 2,
                ACTION_START_FIGHT          = 3,
            };

            EventMap events;
            uint8 minionId;

            void InitializeAI()
            {
                SetCombatMovement(false);
                me->SetReactState(REACT_PASSIVE);
                Reset();
            }

            void Reset() override
            {
                events.Reset();
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_MINION_ID)
                {
                    minionId = data;
                    me->GetMotionMaster()->MoveSplinePath(data, true);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_JUMP_FROM_WATER), me->m_Events.CalculateTime(me->GetSplineDuration()));
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_JUMP_FROM_WATER:
                        {
                            static const float JumpPos[6][3] =
                            {
                                { 69.3164f, -364.394f, -19.7200f },
                                { 80.3400f, -369.944f, -19.7216f },
                                { 72.8332f, -464.441f, -19.7934f },
                                { 60.6315f, -476.522f, -19.7934f },
                                { 13.1860f, -476.739f, -19.7934f },
                                { -6.6544f, -470.359f, -19.7934f },
                            };

                            me->GetMotionMaster()->MoveJump(JumpPos[minionId][0], JumpPos[minionId][1], JumpPos[minionId][2], 10.f, 5.f);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CONTINUE_MOVEMENT), me->m_Events.CalculateTime(me->GetSplineDuration() + 50));
                        }
                        break;
                    case ACTION_CONTINUE_MOVEMENT:
                        me->GetMotionMaster()->MoveSplinePath(minionId + 6, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_FIGHT), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                    case ACTION_START_FIGHT:
                        me->SetReactState(REACT_AGGRESSIVE);
                        events.ScheduleEvent(EVENT_SHOOT, 0);
                        events.ScheduleEvent(EVENT_SPREAD_SHOT, urand(8000, 12000));
                        break;
                }
            }

            void AttackStart(Unit* who)
            {
                me->Attack(who, false);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHOOT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                    me->CastSpell(target, SPELL_SHOOT, false);

                                events.ScheduleEvent(EVENT_SHOOT, 1500);
                            }
                            break;
                        case EVENT_SPREAD_SHOT:
                            DoCastAOE(SPELL_SPREAD_SHOT);
                            events.ScheduleEvent(EVENT_SPREAD_SHOT, urand(8000, 12000));
                            break;
                    }
                }
            }
        };
};

class npc_lurker_coilfang_guardian : public CreatureScript
{
    public:
        npc_lurker_coilfang_guardian() : CreatureScript("npc_lurker_coilfang_guardian") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_lurker_coilfang_ambusherAI(creature);
        }

        struct npc_lurker_coilfang_ambusherAI : public ScriptedAI
        {
            npc_lurker_coilfang_ambusherAI(Creature* creature)
                : ScriptedAI(creature)
                , minionId(0)
            { }

            enum
            {
                EVENT_ARCINGSMASH           = 1,
                EVENT_HAMSTRING             = 2,
                EVENT_RANDOM_SPEACH         = 3,

                SPELL_ARCINGSMASH           = 39144,
                SPELL_HAMSTRING             = 26211,

                SAY_RANDOM                  = 0,

                ACTION_JUMP_FROM_WATER      = 1,
                ACTION_START_FIGHT          = 2,
            };

            EventMap events;
            uint8 minionId;

            void InitializeAI()
            {
                me->SetReactState(REACT_PASSIVE);
                Reset();
            }

            void Reset() override
            {
                events.Reset();
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_MINION_ID)
                {
                    minionId = data;
                    me->GetMotionMaster()->MoveSplinePath(data, true);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_JUMP_FROM_WATER), me->m_Events.CalculateTime(me->GetSplineDuration()));
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_JUMP_FROM_WATER:
                        {
                            static const float JumpPos[3][3] =
                            {
                                { 66.5796f, -422.590f, -19.6330f },
                                { 31.3193f, -386.588f, -19.3064f },
                                { 8.91998f, -423.240f, -19.8322f },
                            };

                            me->GetMotionMaster()->MoveJump(JumpPos[minionId][0], JumpPos[minionId][1], JumpPos[minionId][2], 10.f, 7.f);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_FIGHT), me->m_Events.CalculateTime(me->GetSplineDuration() + 50));
                        }
                        break;
                    case ACTION_START_FIGHT:
                        me->SetDisableGravity(false);
                        me->SetReactState(REACT_AGGRESSIVE);
                        events.ScheduleEvent(EVENT_HAMSTRING, 2000);
                        events.ScheduleEvent(EVENT_ARCINGSMASH, 5000);
                        events.ScheduleEvent(EVENT_RANDOM_SPEACH, urand(3500, 7000));
                        break;
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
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
                        case EVENT_HAMSTRING:
                            me->CastSpell(me->GetVictim(), SPELL_ARCINGSMASH, false);
                            events.ScheduleEvent(EVENT_HAMSTRING, 15000);
                            break;
                        case EVENT_ARCINGSMASH:
                            me->CastSpell(me->GetVictim(), SPELL_ARCINGSMASH, false);
                            events.ScheduleEvent(EVENT_ARCINGSMASH, 10000);
                            break;
                        case EVENT_RANDOM_SPEACH:
                            Talk(SAY_RANDOM);
                            events.ScheduleEvent(EVENT_RANDOM_SPEACH, urand(10000, 20000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class go_strange_pool : public GameObjectScript
{
    public:
        go_strange_pool() : GameObjectScript("go_strange_pool") { }

    private:
        enum
        {
            SPELL_LURKER_SPAWN_TRIGGER = 54587,
        };

        bool OnGossipHello(Player* player, GameObject* go) override
        {
            if (roll_chance_i(25))
            {
                go->CastSpell(player, SPELL_LURKER_SPAWN_TRIGGER);
                go->Delete();
            }

            return true;
        }
};

class spell_lurker_spout : public SpellScriptLoader
{
    public:
        spell_lurker_spout() : SpellScriptLoader("spell_lurker_spout") {  }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_SPOUT = 37429,
            };

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, SPELL_SPOUT, false);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_lurker_spout_periodic : public SpellScriptLoader
{
    public:
        spell_lurker_spout_periodic() : SpellScriptLoader("spell_lurker_spout_periodic") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_SPOUT = 37433,
            };

            void HandleTick(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                {
                    target->SetFacingTo(target->GetOrientation() + 0.08726f);
                    target->CastSpell((Unit*)NULL, SPELL_SPOUT, true);
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_lurker_spout_damage : public SpellScriptLoader
{
    public:
        spell_lurker_spout_damage() : SpellScriptLoader("spell_lurker_spout_damage") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_SPOUT_PROTECTION_AURA = 1037433
            };

            WorldObjectList m_targets;

            class SpoutFilter
            {
                public:
                    SpoutFilter(Unit* caster)
                        : m_caster(caster)
                    { }

                    bool operator()(WorldObject const *object) const
                    {
                        if (m_caster->HasInLine(object, 3.f) && m_caster->GetDistance2d(object) <= 50.f)
                            return false;

                        return true;
                    }

                private:
                    Unit* m_caster;
            };

            class ProtectionFilter
            {
                public:
                    ProtectionFilter() { }

                    bool operator()(WorldObject* object) const
                    {
                        if (Unit* target = object->ToUnit())
                            return target->HasAura(SPELL_SPOUT_PROTECTION_AURA);

                        return true;
                    }
            };

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    targets.remove_if(SpoutFilter(caster));

                m_targets = targets;
                targets.remove_if(ProtectionFilter());
            }

            void FillTargetsSubsequential(WorldObjectList& targets)
            {
                targets.swap(m_targets);
            }

            void ApplyProtection()
            {
                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, SPELL_SPOUT_PROTECTION_AURA, true);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_CONE_ENEMY_24);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FillTargetsSubsequential, EFFECT_1, TARGET_UNIT_CONE_ENEMY_24);
                AfterHit += SpellHitFn(spell_script_impl::ApplyProtection);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_the_lurker_below()
{
    new boss_the_lurker_below();
    new npc_lurker_coilfang_ambusher();
    new npc_lurker_coilfang_guardian();

    new go_strange_pool();

    new spell_lurker_spout();
    new spell_lurker_spout_periodic();
    new spell_lurker_spout_damage();
}

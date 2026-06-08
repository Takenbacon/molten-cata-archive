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
#include "naxxramas.h"

enum
{
    TYPE_THE_HUNDRED_CLUB       = 21462147,

    ACTION_ACHIEVEMENT_FAILED   = -100,
};

const GOPosition SapphironBirthSP = { 3522.565f, -5236.76f, 137.6257f, 4.485497f, 0.f, 0.f, -0.782608f, 0.6225148f };

class boss_sapphiron : public CreatureScript
{
    public:
        boss_sapphiron() : CreatureScript("boss_sapphiron") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_sapphironAI(creature);
        }

        struct boss_sapphironAI : public BossAI
        {
            boss_sapphironAI(Creature* creature) : BossAI(creature, BOSS_SAPPHIRON) { }

            enum
            {
                EVENT_CLEAVE                = 2,
                EVENT_TAIL                  = 3,
                EVENT_DRAIN                 = 4,
                EVENT_BLIZZARD              = 5,
                EVENT_FLIGHT                = 6,
                EVENT_LIFTOFF               = 7,
                EVENT_ICEBOLT               = 8,
                EVENT_BREATH                = 9,
                EVENT_EXPLOSION             = 10,
                EVENT_LAND                  = 11,
                EVENT_GROUND                = 12,

                SPELL_FROST_AURA            = 28531,
                SPELL_CLEAVE                = 19983,
                SPELL_TAIL_SWEEP            = 55697,
                SPELL_SUMMON_BLIZZARD       = 28560,
                SPELL_LIFE_DRAIN            = 28542,
                SPELL_ICEBOLT               = 28522,
                SPELL_ICEBOLT_TRIGGER       = 28526,
                SPELL_FROST_BREATH_PORTAL   = 29318,
                SPELL_FROST_BREATH          = 28524,
                SPELL_FROST_MISSILE         = 30101,
                SPELL_BERSERK               = 26662,
                SPELL_DIES                  = 29357,
                SPELL_CHILL                 = 28547,
                SPELL_CHECK_ACHIEVEMENT     = 60539,

                EMOTE_AIR_PHASE             = 0,
                EMOTE_GROUND_PHASE          = 1,
                EMOTE_BREATH                = 2,
                EMOTE_ENRAGE                = 3,

                ACTION_BERSERK              = 1,
                ACTION_CHECK_RESISTANCE     = 2,

                NPC_BLIZZARD                = 16474,
            };

            uint8 iceboltCount;
            bool canTheHundredClub;

            void InitializeAI() override
            {
                Reset();
                canTheHundredClub = true;

                if (me->IsAlive())
                {
                    me->SummonGameObject(GO_BIRTH, SapphironBirthSP);
                    me->SetVisible(false);
                    me->SetReactState(REACT_PASSIVE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                }
            }

            void Reset() override
            {
                _Reset();
                iceboltCount = 0;
                canTheHundredClub = true;
                me->SetDisableGravity(false);
                me->SetReactState(REACT_AGGRESSIVE);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID + 1);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_ICEBOLT);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        me->SetVisible(true);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->SetReactState(REACT_AGGRESSIVE);
                        break;
                    case ACTION_BERSERK:
                        Talk(EMOTE_ENRAGE);
                        DoCast(me, SPELL_BERSERK, true);
                        break;
                    case ACTION_CHECK_RESISTANCE:
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CHECK_RESISTANCE), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID + 1);
                        DoCastAOE(SPELL_CHECK_ACHIEVEMENT);
                        break;
                    case ACTION_ACHIEVEMENT_FAILED:
                        canTheHundredClub = false;
                        me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID + 1);
                        break;
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                if (summoned->GetEntry() == NPC_BLIZZARD)
                    summoned->GetMotionMaster()->MoveRandom(40);
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == TYPE_THE_HUNDRED_CLUB)
                    return uint32(canTheHundredClub);

                return 0;
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                me->CastSpell(me, SPELL_FROST_AURA, true);
                events.ScheduleEvent(EVENT_CLEAVE, urand(5000, 15000));
                events.ScheduleEvent(EVENT_TAIL, urand(5000, 15000));
                events.ScheduleEvent(EVENT_DRAIN, 24000);
                events.ScheduleEvent(EVENT_BLIZZARD, urand(5000, 10000));
                events.ScheduleEvent(EVENT_FLIGHT, 45000);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CHECK_RESISTANCE), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BERSERK), me->m_Events.CalculateTime(900000), true, DEFAULT_BASIC_EVENT_ID);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                me->CastSpell(me, SPELL_DIES, true);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID + 1);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_ICEBOLT);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim() || !CheckInRoom())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_CLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, urand(5000, 15000));
                            return;
                        case EVENT_TAIL:
                            DoCastAOE(SPELL_TAIL_SWEEP);
                            events.ScheduleEvent(EVENT_TAIL, urand(5000, 15000));
                            return;
                        case EVENT_DRAIN:
                            DoCastAOE(SPELL_LIFE_DRAIN);
                            events.ScheduleEvent(EVENT_DRAIN, 24000);
                            return;
                        case EVENT_BLIZZARD:
                            DoCastAOE(SPELL_SUMMON_BLIZZARD);
                            events.ScheduleEvent(EVENT_BLIZZARD, RAID_MODE(20000, 7000));
                            return;
                        case EVENT_FLIGHT:
                            {
                                if (HealthAbovePct(10))
                                {
                                    me->SetReactState(REACT_PASSIVE);
                                    AttackStop();

                                    Position pos = me->GetHomePosition();
                                    me->GetMotionMaster()->MoveSplinePoint(pos, 0.f, false, false, NULL, pos.GetOrientation());

                                    events.Reset();
                                    events.ScheduleEvent(EVENT_LIFTOFF, me->GetSplineDuration() + 250);
                                }
                            }
                            return;
                        case EVENT_LIFTOFF:
                            Talk(EMOTE_AIR_PHASE);
                            me->HandleEmoteCommand(EMOTE_ONESHOT_LIFTOFF);
                            me->SetDisableGravity(true);
                            iceboltCount = RAID_MODE(2, 3);
                            events.ScheduleEvent(EVENT_ICEBOLT, 1500);
                            return;
                        case EVENT_ICEBOLT:
                            --iceboltCount;
                            DoCast(SPELL_ICEBOLT_TRIGGER);
                            events.ScheduleEvent(iceboltCount ? EVENT_ICEBOLT : EVENT_BREATH, 3000);
                            return;
                        case EVENT_BREATH:
                            Talk(EMOTE_BREATH);
                            DoCast(SPELL_FROST_MISSILE);
                            events.ScheduleEvent(EVENT_EXPLOSION, 8000);
                            return;
                        case EVENT_EXPLOSION:
                            DoCastAOE(SPELL_FROST_BREATH);
                            DoCastAOE(SPELL_FROST_BREATH_PORTAL);
                            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_ICEBOLT);
                            events.ScheduleEvent(EVENT_LAND, 3000);
                            return;
                        case EVENT_LAND:
                            Talk(EMOTE_GROUND_PHASE);
                            me->HandleEmoteCommand(EMOTE_ONESHOT_LAND);
                            me->SetDisableGravity(false);
                            events.ScheduleEvent(EVENT_GROUND, 2000);
                            return;
                        case EVENT_GROUND:
                            me->SetReactState(REACT_AGGRESSIVE);
                            events.Reset();
                            events.ScheduleEvent(EVENT_CLEAVE, urand(5000, 15000));
                            events.ScheduleEvent(EVENT_TAIL, urand(5000, 15000));
                            events.ScheduleEvent(EVENT_DRAIN, 24000);
                            events.ScheduleEvent(EVENT_BLIZZARD, urand(5000, 10000));
                            events.ScheduleEvent(EVENT_FLIGHT, 45000);
                            return;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_sapphiron_blizzard : public CreatureScript
{
    public:
        npc_sapphiron_blizzard() : CreatureScript("npc_sapphiron_blizzard") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SPELL_BLIZZARD = 28534,
            };

            ObjectGuid targetGUID;
            uint32 changeTargetTimer;

            void Reset() override
            {
                targetGUID.Clear();
                changeTargetTimer = 0;
                DoCast(me, SPELL_BLIZZARD);
            }

            void UpdateAI(uint32 diff) override
            {
                if (changeTargetTimer <= diff)
                {
                    Unit* target = NULL;

                    if (targetGUID.IsEmpty())
                    {
                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        {
                            if (summoner->IsAIEnabled())
                            {
                                target = summoner->GetAI()->SelectTarget(SELECT_TARGET_RANDOM, 0, -15.f, true);

                                if (!target)
                                    target = summoner->GetAI()->SelectTarget(SELECT_TARGET_FARTHEST, 0, 0.f, true);
                            }
                        }
                    }

                    if (target)
                    {
                        targetGUID = target->GetGUID();
                        me->getThreatManager().resetAllAggro();
                        me->AddThreat(target, std::numeric_limits<float>::max());
                        me->GetMotionMaster()->MoveSplinePoint(*target, 0.f, true, false, NULL, 0.f, false, true);
                    }
                    else
                    {
                        targetGUID.Clear();

                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        {
                            float angle = summoner->GetAngle(me);
                            angle += frand(float(-M_PI / 2), float(M_PI / 2));

                            Position pos = me->GetPosition();
                            me->MovePosition(pos, 40.f, angle);
                            me->GetMotionMaster()->MoveSplinePoint(pos, 0.f, true, false, NULL, 0.f, false, true);
                        }
                    }

                    uint32 maxTimer = me->GetSplineDuration();
                    uint32 minTimer = std::min<uint32>(5000, maxTimer);

                    changeTargetTimer = urand(minTimer, maxTimer);
                }
                else
                    changeTargetTimer -= diff;
            }
        };
};

class achievement_the_hundred_club : public AchievementCriteriaScript
{
    public:
        achievement_the_hundred_club() : AchievementCriteriaScript("achievement_the_hundred_club") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            return target && target->GetAI()->GetData(TYPE_THE_HUNDRED_CLUB);
        }
};

class spell_sapphiron_icebolt_trigger : public SpellScriptLoader
{
    public:
        spell_sapphiron_icebolt_trigger() : SpellScriptLoader("spell_sapphiron_icebolt_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_ICEBOLT = 28522,
            };

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetHitUnit())
                    if (caster->IsAIEnabled())
                        if (Unit* target = caster->GetAI()->SelectTarget(SELECT_TARGET_RANDOM, 0, 0.f, true, -SPELL_ICEBOLT))
                            caster->CastSpell(target, SPELL_ICEBOLT, true);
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

class spell_sapphiron_icebolt_aura : public SpellScriptLoader
{
    public:
        spell_sapphiron_icebolt_aura() : SpellScriptLoader("spell_sapphiron_icebolt_aura") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                GO_ICEBLOCK = 181247,
            };

            class IceBlockEvent : public BasicEvent
            {
                public:
                    IceBlockEvent(Unit* target, ObjectGuid casterGUID, aura_script_impl* script)
                        : m_target(target)
                        , m_casterGUID(casterGUID)
                        , m_script(script)
                    { }

                    bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
                    {
                        if (Unit* caster = ObjectAccessor::GetUnit(*m_target, m_casterGUID))
                            if (GameObject* iceblock = caster->SummonGameObject(GO_ICEBLOCK, m_target->GetPositionX(), m_target->GetPositionY(), m_target->GetPositionZ(), 0, 0, 0, 0, 0, 25))
                                m_script->SetIceBlockGuid(iceblock->GetGUID());

                        return true;
                    }

                private:
                    Unit* m_target;
                    ObjectGuid m_casterGUID;
                    aura_script_impl* m_script;
            };

            void SetIceBlockGuid(ObjectGuid guid)
            {
                iceBlockGUID = guid;
            }

        private:
            ObjectGuid iceBlockGUID;

            void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Unit* caster = GetCaster();
                Unit* target = GetTarget();

                if (caster && target)
                {
                    target->StopMoving();
                    float x, y, z, o;
                    target->GetPosition(x, y, z, o);
                    target->GetMap()->GetHeight(x, y, z);
                    target->NearTeleportTo(x, y, z, o);
                    target->m_Events.AddEvent(new IceBlockEvent(target, caster->GetGUID(), this), target->m_Events.CalculateTime(500), true, DEFAULT_BASIC_EVENT_ID);
                }
            }

            void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                {
                    target->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);

                    if (GameObject* go = ObjectAccessor::GetGameObject(*target, iceBlockGUID))
                        go->Delete();
                }
            }

            void Register() override
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::HandleApply, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::HandleRemove, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_sapphiron_summon_blizzard : public SpellScriptLoader
{
    public:
        spell_sapphiron_summon_blizzard() : SpellScriptLoader("spell_sapphiron_summon_blizzard") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_SUMMON_BLIZZARD = 28561,
            };

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, SPELL_SUMMON_BLIZZARD, true);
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

class spell_sapphiron_achievement_check : public SpellScriptLoader
{
    public:
        spell_sapphiron_achievement_check() : SpellScriptLoader("spell_sapphiron_achievement_check") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                MAX_FROST_RESISTANCE = 100,
            };

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && caster->IsAIEnabled() && target && target->GetResistance(SPELL_SCHOOL_FROST) > MAX_FROST_RESISTANCE)
                    caster->GetAI()->DoAction(ACTION_ACHIEVEMENT_FAILED);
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

void AddSC_boss_sapphiron()
{
    new boss_sapphiron();
    new npc_sapphiron_blizzard();

    new achievement_the_hundred_club();

    new spell_sapphiron_icebolt_trigger();
    new spell_sapphiron_icebolt_aura();
    new spell_sapphiron_summon_blizzard();
    new spell_sapphiron_achievement_check();
}

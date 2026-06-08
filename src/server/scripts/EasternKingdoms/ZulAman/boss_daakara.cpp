#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "zulaman.h"
#include "Util.h"

const Position RoomCenter = { 120.172f, 706.444f, 45.11136f, 0.0f };

const Position SpiritSP[4] =
{
    { 134.600f, 724.341f, 45.1947f, 4.06662f },
    { 149.657f, 705.750f, 45.1948f, 3.10669f },
    { 105.526f, 724.926f, 45.1947f, 5.35816f },
    { 91.1330f, 705.753f, 45.1947f, 0.01745f },
};

class boss_daakara : public CreatureScript
{
    public:
        boss_daakara() : CreatureScript("boss_daakara") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_DAAKARA_EVENT) { }

            enum
            {
                EVENT_DRAIN_SPIRIT_POWER        = 1,
                EVENT_MOVE_TO_BEAR              = 2,
                EVENT_MOVE_TO_LYNX              = 4,
                EVENT_MOVE_TO_EAGLE             = 6,
                EVENT_MOVE_TO_DRAGONHAWK        = 8,
                EVENT_TRANSFORM_TO_BEAR         = 11,
                EVENT_TRANSFORM_TO_LYNX         = 12,
                EVENT_TRANSFORM_TO_EAGLE        = 13,
                EVENT_TRANSFORM_TO_DRAGONHAWK   = 14,
                EVENT_SURGE                     = 15,
                EVENT_CREEPING_PARALYSIS        = 16,
                EVENT_NEARLY_OVERPOWERED_BLOW   = 17,
                EVENT_CLAW_RAGE_CHARGE          = 18,
                EVENT_CLAW_RAGE                 = 19,
                EVENT_LYNX_RUSH                 = 21,
                EVENT_FLAME_WHIRL               = 22,
                EVENT_PILLAR_OF_FIRE            = 23,
                EVENT_FLAME_BREATH              = 24,
                EVENT_RETURN_TO_FIGHT           = 25,
                EVENT_SWEEPING_WINDS            = 26,
                EVENT_LIGHTNING_TOTEM           = 27,
                EVENT_BERSERK                   = 28,
                EVENT_GRIEVOUS_THROW            = 29,
                EVENT_WHIRLWIND                 = 30,
                EVENT_CHECK_ROOM_POSITION       = 31,

                DAAKARA_YELL_EVENT              = 0,
                DAAKARA_YELL_START              = 1,
                DAAKARA_YELL_BEAR               = 2,
                DAAKARA_EMOTE_BEAR              = 3,
                DAAKARA_YELL_LYNX               = 4,
                DAAKARA_EMOTE_LYNX              = 5,
                DAAKARA_YELL_EAGLE              = 6,
                DAAKARA_EMOTE_EAGLE             = 7,
                DAAKARA_YELL_DRAGONHAWK         = 8,
                DAAKARA_EMOTE_DRAGONHAWK        = 9,
                DAAKARA_YELL_DRAGONHAWK_FIRE    = 10,
                DAAKARA_YELL_ENRAGE             = 11,
                DAAKARA_YELL_KILL_PLAYER        = 12,
                DAAKARA_YELL_DIED               = 13,

                PHASE_TROLL                     = 1,
                PHASE_SPIRIT_FIRST              = 2,
                PHASE_SPIRIT_SECOND             = 3,
            };

            ObjectGuid spiritGUID[4];
            uint8 currEventHP;
            uint8 spiritId;

            void InitializeAI()
            {
                const uint32 SpiritEntry[4] =
                {
                    23878,
                    23877,
                    23880,
                    23879,
                };

                for (int i = 0; i < 4; ++i)
                    if (Creature* spirit = me->SummonCreature(SpiritEntry[i], SpiritSP[i]))
                        spiritGUID[i] = spirit->GetGUID();

                Reset();
            }

            void Reset()
            {
                _Reset();
                spiritId = 0;
                currEventHP = 80;
                me->SetReactState(REACT_AGGRESSIVE);
                me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 69916);

                for (int i = 0; i < 4; ++i)
                {
                    if (Creature* spirit = ObjectAccessor::GetCreature(*me, spiritGUID[i]))
                    {
                        spirit->RemoveAllAuras();
                        spirit->CastSpell(spirit, 42466, false);
                    }
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealthPct() <= currEventHP && !me->IsInEvadeMode())
                {
                    uint8 spirit = 0;

                    switch (currEventHP)
                    {
                        case 80:
                            currEventHP = 40;
                            spirit = RAND(EVENT_MOVE_TO_BEAR, EVENT_MOVE_TO_LYNX);
                            events.SetPhase(PHASE_SPIRIT_FIRST);
                            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 0);
                            break;
                        case 40:
                            {
                                if (Creature* spirit = ObjectAccessor::GetCreature(*me, spiritGUID[spiritId]))
                                    spirit->CastSpell(spirit, 42520, false);

                                me->RemoveAurasByType(SPELL_AURA_TRANSFORM);
                                spirit = RAND(EVENT_MOVE_TO_EAGLE, EVENT_MOVE_TO_DRAGONHAWK);
                                currEventHP = 0;
                                events.SetPhase(PHASE_SPIRIT_SECOND);
                            }
                            break;
                    }

                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();
                    me->CastStop();
                    Talk(spirit);
                    me->GetMotionMaster()->MovePoint(spirit, RoomCenter);
                    events.ScheduleEvent(spirit, me->GetSplineDuration());
                    events.ScheduleEvent(EVENT_DRAIN_SPIRIT_POWER, me->GetSplineDuration() + 500);
                }
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 24187:
                        summoned->SetReactState(REACT_PASSIVE);
                        summoned->CastSpell(summoned, 43218, false);
                        summoned->CastSpell(summoned, 40031, false);
                        break;
                    case 23878:
                    case 23877:
                    case 23880:
                    case 23879:
                        return;

                }

                summons.Summon(summoned);
                summoned->SetInCombatWithZone();
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(DAAKARA_YELL_START);
                events.SetPhase(PHASE_TROLL);
                events.ScheduleEvent(EVENT_BERSERK, 660000);
                events.ScheduleEvent(EVENT_GRIEVOUS_THROW, urand(3000, 7000), 0, PHASE_TROLL);
                events.ScheduleEvent(EVENT_WHIRLWIND, urand(3000, 7000), 0, PHASE_TROLL);
                events.ScheduleEvent(EVENT_CHECK_ROOM_POSITION, 1000);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(DAAKARA_YELL_KILL_PLAYER);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(DAAKARA_YELL_DIED);
                me->CastSpell((Unit*)NULL, 42567, false);
            }

            void UpdateAI(uint32 diff)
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
                        case EVENT_MOVE_TO_BEAR:
                            spiritId = 0;
                            Talk(DAAKARA_EMOTE_BEAR);
                            events.ScheduleEvent(EVENT_TRANSFORM_TO_BEAR, 3500, 0, PHASE_SPIRIT_FIRST);
                            break;
                        case EVENT_MOVE_TO_LYNX:
                            spiritId = 1;
                            Talk(DAAKARA_EMOTE_LYNX);
                            events.ScheduleEvent(EVENT_TRANSFORM_TO_LYNX, 3500, 0, PHASE_SPIRIT_FIRST);
                            break;
                        case EVENT_MOVE_TO_EAGLE:
                            spiritId = 2;
                            Talk(DAAKARA_EMOTE_EAGLE);
                            events.ScheduleEvent(EVENT_TRANSFORM_TO_EAGLE, 3500, 0, PHASE_SPIRIT_SECOND);
                            break;
                        case EVENT_MOVE_TO_DRAGONHAWK:
                            spiritId = 3;
                            Talk(DAAKARA_EMOTE_DRAGONHAWK);
                            events.ScheduleEvent(EVENT_TRANSFORM_TO_DRAGONHAWK, 3500, 0, PHASE_SPIRIT_SECOND);
                            break;
                        case EVENT_DRAIN_SPIRIT_POWER:
                            {
                                if (Creature* spirit = ObjectAccessor::GetCreature(*me, spiritGUID[spiritId]))
                                {
                                    me->SetFacingTo(me->GetAngle(spirit));
                                    spirit->CastSpell(me, 42542, false);
                                }
                            }
                            break;
                        case EVENT_TRANSFORM_TO_BEAR:
                            me->CastSpell(me, 42594, false);
                            me->SetReactState(REACT_AGGRESSIVE);
                            events.ScheduleEvent(EVENT_SURGE, urand(5000, 10000), 0, PHASE_SPIRIT_FIRST);
                            events.ScheduleEvent(EVENT_NEARLY_OVERPOWERED_BLOW, urand(3000, 7000), 0, PHASE_SPIRIT_FIRST);
                            events.ScheduleEvent(EVENT_CREEPING_PARALYSIS, urand(3000, 7000), 0, PHASE_SPIRIT_FIRST);
                            break;
                        case EVENT_SURGE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_FARTHEST, 0, 80.0f, true))
                                    me->CastSpell(target, 42402, false);

                                events.ScheduleEvent(EVENT_SURGE, urand(7000, 21000), 0, PHASE_SPIRIT_FIRST);
                            }
                            break;
                        case EVENT_NEARLY_OVERPOWERED_BLOW:
                            me->CastSpell(me->GetVictim(), 43456, false);
                            events.ScheduleEvent(EVENT_NEARLY_OVERPOWERED_BLOW, urand(3000, 7000), 0, PHASE_SPIRIT_FIRST);
                            break;
                        case EVENT_CREEPING_PARALYSIS:
                            me->CastSpell((Unit*)NULL, 43095, false);
                            events.ScheduleEvent(EVENT_CREEPING_PARALYSIS, urand(10000, 30000), 0, PHASE_SPIRIT_FIRST);
                            break;
                        case EVENT_TRANSFORM_TO_LYNX:
                            me->CastSpell(me, 42607, false);
                            me->CastSpell(me, 97686, true);
                            me->SetReactState(REACT_AGGRESSIVE);
                            events.ScheduleEvent(EVENT_LYNX_RUSH, 1000, 0, PHASE_SPIRIT_FIRST);
                            events.ScheduleEvent(EVENT_CLAW_RAGE_CHARGE, urand(7000, 12000), 0, PHASE_SPIRIT_FIRST);
                            break;
                        case EVENT_CLAW_RAGE_CHARGE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 80.0f, true))
                                {
                                    me->getThreatManager().resetAllAggro();
                                    me->getThreatManager().addThreat(target, 100.f);
                                    AttackStart(target);
                                    me->CastSpell(target, 42583, false);
                                }

                                events.CancelEvent(EVENT_LYNX_RUSH);
                                events.ScheduleEvent(EVENT_CLAW_RAGE, me->GetSplineDuration(), 0, PHASE_SPIRIT_FIRST);
                            }
                            break;
                        case EVENT_CLAW_RAGE:
                            me->CastSpell(me, 43149, false);
                            events.ScheduleEvent(EVENT_LYNX_RUSH, 7000, 0, PHASE_SPIRIT_FIRST);
                            events.ScheduleEvent(EVENT_CLAW_RAGE_CHARGE, urand(10000, 21000), 0, PHASE_SPIRIT_FIRST);
                            break;
                        case EVENT_LYNX_RUSH:
                            me->CastSpell((Unit*)NULL, 43152, true);
                            events.ScheduleEvent(EVENT_LYNX_RUSH, 1000, 0, PHASE_SPIRIT_FIRST);
                            break;
                        case EVENT_TRANSFORM_TO_EAGLE:
                            me->CastSpell(me, 43983, false);
                            me->CastSpell(me, 97649, false);
                            me->CastSpell(me, 42606, false);
                            me->SetReactState(REACT_AGGRESSIVE);
                            events.ScheduleEvent(EVENT_SWEEPING_WINDS, urand(3000, 7000), 0, PHASE_SPIRIT_SECOND);
                            events.ScheduleEvent(EVENT_LIGHTNING_TOTEM, urand(3000, 7000), 0, PHASE_SPIRIT_SECOND);
                            break;
                        case EVENT_LIGHTNING_TOTEM:
                            me->CastSpell((Unit*)NULL, 97930, false);
                            events.ScheduleEvent(EVENT_LIGHTNING_TOTEM, urand(5000, 10000), 0, PHASE_SPIRIT_SECOND);
                            break;
                        case EVENT_SWEEPING_WINDS:
                            me->CastSpell((Unit*)NULL, 97647, false);
                            events.ScheduleEvent(EVENT_SWEEPING_WINDS, urand(9000, 18000), 0, PHASE_SPIRIT_SECOND);
                            break;
                        case EVENT_TRANSFORM_TO_DRAGONHAWK:
                            me->CastSpell(me, 42608, false);
                            me->SetReactState(REACT_AGGRESSIVE);
                            events.ScheduleEvent(EVENT_FLAME_WHIRL, urand(3000, 7000), 0, PHASE_SPIRIT_SECOND);
                            events.ScheduleEvent(EVENT_PILLAR_OF_FIRE, urand(3000, 7000), 0, PHASE_SPIRIT_SECOND);
                            events.ScheduleEvent(EVENT_FLAME_BREATH, urand(5000, 12000), 0, PHASE_SPIRIT_SECOND);
                            break;
                        case EVENT_FLAME_WHIRL:
                            me->CastSpell(me, 43213, false);
                            events.ScheduleEvent(EVENT_FLAME_WHIRL, urand(3000, 7000), 0, PHASE_SPIRIT_SECOND);
                            break;
                        case EVENT_PILLAR_OF_FIRE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 80.0f, true))
                                    me->CastSpell(target, 43216, false);

                                events.ScheduleEvent(EVENT_PILLAR_OF_FIRE, urand(3000, 7000), 0, PHASE_SPIRIT_SECOND);
                            }
                            break;
                        case EVENT_FLAME_BREATH:
                            {
                                Talk(DAAKARA_YELL_DRAGONHAWK_FIRE);
                                me->SetReactState(REACT_PASSIVE);
                                AttackStop();

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true))
                                {
                                    me->SetFacingTo(me->GetAngle(target));
                                    me->CastSpell(me, 97855, false);
                                }

                                events.ScheduleEvent(EVENT_RETURN_TO_FIGHT, 250);
                                events.ScheduleEvent(EVENT_FLAME_BREATH, urand(7000, 21000), 0, PHASE_SPIRIT_SECOND);
                            }
                            break;
                        case EVENT_RETURN_TO_FIGHT:
                            me->SetReactState(REACT_AGGRESSIVE);
                            break;
                        case EVENT_BERSERK:
                            Talk(DAAKARA_YELL_ENRAGE);
                            me->CastSpell(me, 45078, false);
                            break;
                        case EVENT_GRIEVOUS_THROW:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 80.0f, true, -97639))
                                    me->CastSpell(target, 97639, false);

                                events.ScheduleEvent(EVENT_GRIEVOUS_THROW, urand(3000, 7000), 0, PHASE_TROLL);
                            }
                            break;
                        case EVENT_WHIRLWIND:
                            me->StopMoving();
                            me->CastSpell(me, 17207, false);
                            events.ScheduleEvent(EVENT_WHIRLWIND, urand(3000, 7000), 0, PHASE_TROLL);
                            break;
                        case EVENT_CHECK_ROOM_POSITION:
                            {
                                if (me->GetExactDist2dSq(RoomCenter.GetPositionX(), RoomCenter.GetPositionY()) > 2500.0f)
                                {
                                    ScriptedAI::EnterEvadeMode();
                                    return;
                                }

                                events.ScheduleEvent(EVENT_CHECK_ROOM_POSITION, 1000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_daakara_lynx : public CreatureScript
{
    public:
        boss_daakara_lynx() : CreatureScript("boss_daakara_lynx") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_FERAL_SWIPE = 1,
            };

            EventMap events;

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_FERAL_SWIPE, 1000);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_FERAL_SWIPE)
                {
                    me->CastSpell(me->GetVictim(), 97479, false);
                    events.ScheduleEvent(EVENT_FERAL_SWIPE, urand(2000, 5000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_daakara_feather_vortex : public CreatureScript
{
    public:
        npc_daakara_feather_vortex() : CreatureScript("npc_daakara_feather_vortex") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void InitializeAI()
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* daakara = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_DAAKARA)))
                        if (daakara->IsAIEnabled())
                            daakara->AI()->JustSummoned(me);

                me->CastSpell(me, 97835, false);
                me->CastSpell(me, 43120, false);
                me->SetReactState(REACT_PASSIVE);
                me->GetMotionMaster()->MoveRandom(10.f);
            }

            void SpellHit(Unit* caster, const SpellInfo* spell)
            {
                if (spell->Id == 42577)
                    me->CastSpell(caster, 97646, false);
            }
        };
};

class spell_daakara_lynx_rush_targeting : public SpellScriptLoader
{
    public:
        spell_daakara_lynx_rush_targeting() : SpellScriptLoader("spell_daakara_lynx_rush_targeting") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void Rush(SpellEffIndex /*effIndex*/)
            {
                GetCaster()->CastSpell(GetHitUnit(), 97673, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::Rush, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_daakara_claw_rage_periodic : public SpellScriptLoader
{
    public:
        spell_daakara_claw_rage_periodic() : SpellScriptLoader("spell_daakara_claw_rage_periodic") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void HandleTick(AuraEffect const* /*aurEff*/)
            {
                // TODO: this is hack, need to remove after trigger to victim will be implemented
                PreventDefaultAction();
                GetCaster()->CastSpell(GetCaster()->GetVictim(), GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, false);
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_daakara_script_cast : public SpellScriptLoader
{
    public:
        spell_daakara_script_cast() : SpellScriptLoader("spell_daakara_script_cast") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void CastSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, GetSpellInfo()->Effects[0].BasePoints, false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CastSpell, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_daakara_sweeping_winds_dummy : public SpellScriptLoader
{
    public:
        spell_daakara_sweeping_winds_dummy() : SpellScriptLoader("spell_daakara_sweeping_winds_dummy") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void SummonTargeting(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (!GetCaster()->IsSummon())
                    return;

                if (Unit* summoner = GetCaster()->ToTempSummon()->GetSummoner())
                {
                    float x, y, z;
                    summoner->GetPosition(x, y, z);
                    GetCaster()->CastSpell(x, y, z, GetSpellInfo()->Effects[0].BasePoints, false);
                    GetCaster()->GetMotionMaster()->MovePoint(0, x, y, z);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::SummonTargeting, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_daakara_return_to_the_spirit_realm : public SpellScriptLoader
{
    public:
        spell_daakara_return_to_the_spirit_realm() : SpellScriptLoader("spell_daakara_return_to_the_spirit_realm") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void OnApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                const_cast<AuraEffect*>(aurEff)->SetPeriodicTimer(5000);
            }

            void HandlePeriodicTick(AuraEffect const* /*aurEff*/)
            {
                GetTarget()->CastSpell(GetTarget(), 44036, true);
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_daakara_grievous_throw : public SpellScriptLoader
{
    public:
        spell_daakara_grievous_throw() : SpellScriptLoader("spell_daakara_grievous_throw") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void HandlePeriodicTick(AuraEffect const* /*aurEff*/)
            {
                if (GetTarget()->GetHealth() == GetTarget()->GetMaxHealth())
                {
                    PreventDefaultAction();
                    Remove(AURA_REMOVE_BY_DEFAULT);
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_daakara_energy_storm : public SpellScriptLoader
{
    public:
        spell_daakara_energy_storm() : SpellScriptLoader("spell_daakara_energy_storm") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    target->CastSpell(caster, 97646, false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_daakara_incinerate_blue_visual : public SpellScriptLoader
{
    public:
        spell_daakara_incinerate_blue_visual() : SpellScriptLoader("spell_daakara_incinerate_blue_visual") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    target->CastSpell(target, 44035, false);
            }

            void Register() override
            {
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_daakara()
{
    new boss_daakara();
    new boss_daakara_lynx();
    new npc_daakara_feather_vortex();

    new spell_daakara_lynx_rush_targeting();
    new spell_daakara_claw_rage_periodic();
    new spell_daakara_script_cast();
    new spell_daakara_sweeping_winds_dummy();
    new spell_daakara_return_to_the_spirit_realm();
    new spell_daakara_grievous_throw();
    new spell_daakara_energy_storm();
    new spell_daakara_incinerate_blue_visual();
}

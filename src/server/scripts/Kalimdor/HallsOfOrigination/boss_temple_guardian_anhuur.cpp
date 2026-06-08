#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "halls_of_origination.h"

enum
{
    ACTION_DISABLE_BEACON_BEAMS = 1,
    ACTION_INTERRUPT            = 2,

    TYPE_ACHIEVEMENT_DATA       = 1,
};

const float StalkersSP[14][3]=
{
    {-677.77f, 335.25f, 64.900f},{-656.18f, 350.31f, 85.463f},{-656.38f, 319.01f, 85.690f},
    {-603.56f, 335.25f, 65.392f},{-625.23f, 350.62f, 85.619f},{-625.42f, 319.31f, 85.608f},
    {-661.81f, 368.49f, 101.70f},{-662.21f, 373.78f, 101.62f},{-619.53f, 368.25f, 102.64f},
    {-619.62f, 373.23f, 102.70f},{-619.06f, 296.10f, 102.91f},{-619.46f, 301.63f, 102.95f},
    {-662.52f, 301.93f, 102.84f},{-662.13f, 296.62f, 102.77f},
};

const float SnakeSP[20][3]=
{
    {-633.816f, 374.145f, 55.1210f},{-619.168f, 308.812f, 53.5229f},{-614.459f, 361.229f, 53.1930f},
    {-682.656f, 343.953f, 53.7329f},{-667.711f, 328.395f, 53.3219f},{-671.909f, 350.258f, 53.9588f},
    {-623.489f, 363.519f, 52.9388f},{-607.217f, 349.877f, 53.8475f},{-652.322f, 360.569f, 53.4267f},
    {-657.138f, 373.220f, 53.3603f},{-612.709f, 316.856f, 54.1531f},{-671.829f, 314.161f, 52.9591f},
    {-626.578f, 363.215f, 53.0307f},{-683.521f, 344.481f, 53.7145f},{-651.335f, 373.094f, 52.9502f},
    {-661.667f, 338.780f, 53.0333f},{-659.772f, 337.140f, 52.9502f},{-659.788f, 307.599f, 53.6833f},
    {-616.398f, 345.109f, 53.0165f},{-612.537f, 331.520f, 53.0249f},
};

class boss_temple_guardian_anhuur : public CreatureScript
{
    public:
        boss_temple_guardian_anhuur() : CreatureScript("boss_temple_guardian_anhuur") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_ANHUUR) { }

            enum
            {
                EVENT_SEARING_FLAME         = 1,
                EVENT_REVERBERATING_HYMN    = 2,
                EVENT_DIVINE_RECKONING      = 3,
                EVENT_ACHIEVEMENT_FAIL      = 4,

                SPELL_DIVINE_RECKONING      = 75592,
                SPELL_REVERBERATING_HYMN    = 75322,
                SPELL_SHIELD_OF_LIGHT       = 74938,
                SPELL_SEARING_FLAME         = 75115,
                SPELL_BEAM_LEFT_VISUAL      = 83697,
                SPELL_BEAM_RIGHT_VISUAL     = 83698,
                SPELL_BEAM_LEFT_CHANNEL     = 74930,
                SPELL_BEAM_RIGHT_CHANNEL    = 76573,
                SPELL_DISABLE_BEAMS_LEFT    = 76606,
                SPELL_DISABLE_BEAMS_RIGHT   = 76608,
                SPELL_BURNING_LIGHT         = 75194,
                SPELL_TELEPORT              = 74969,
                SPELL_ACTIVATE_BEACONS      = 76599,

                NPC_PIT_VIPER               = 39444,
                NPC_SEARING_LIGHT           = 40283,
                NPC_CAVE_IN_STALKER         = 40183,

                GO_BEACON_LEFT              = 203133,
                GO_BEACON_RIGHT             = 203136,

                GO_BEACON_LEFT_H            = 207218,
                GO_BEACON_RIGHT_H           = 207219,

                ANHUUR_YELL_DIED            = 0,
                ANHUUR_YELL_START           = 1,
                ANHUUR_YELL_SHIELD_OF_LIGHT = 2,
                ANHUUR_YELL_KILL_PLAYER     = 3,
                ANHUUR_EMOTE_PROTECTED      = 4,
                ANHUUR_EMOTE_NOT_PROTECTED  = 5,

                GROUND_LEFT                 = 0,
                GROUND_RIGHT                = 3,
                HIGH_ORB_FIRST              = 6,
                HIGH_ORB_LAST               = 12,
                HIGH_ORB_MULT               = 2,
            };

            ObjectGuid stalkerGUID[14];
            ObjectGuid snakeGUID[20];
            uint8 hymnHpPtc;
            uint8 disabledBeaconCount;
            bool achievement;

            void InitializeAI()
            {
                for (int i = 0; i < 14; ++i)
                    if (Creature* stalker = me->SummonCreature(NPC_CAVE_IN_STALKER, StalkersSP[i][0], StalkersSP[i][1], StalkersSP[i][2]))
                        stalkerGUID[i] = stalker->GetGUID();

                for (int i = 0; i < 20; ++i)
                    if (Creature* snake = me->SummonCreature(NPC_PIT_VIPER, SnakeSP[i][0], SnakeSP[i][1], SnakeSP[i][2]))
                        snakeGUID[i] = snake->GetGUID();

                me->setActive(true);
                Reset();
            }

            void Reset()
            {
                _Reset();
                ActivateGO();
                RespawnSnakes();
                ResetStalkers();
                achievement = true;
                disabledBeaconCount = 0;
                hymnHpPtc = 66;
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_ACHIEVEMENT_DATA)
                    return uint8(achievement);

                return 0;
            }

            void RespawnSnakes()
            {
                for (int i = 0; i < 20; ++i)
                {
                    if (Creature* snake = ObjectAccessor::GetCreature(*me, snakeGUID[i]))
                    {
                        snake->Respawn();
                        snake->GetMotionMaster()->MoveTargetedHome();
                    }
                }
            }

            void ResetStalkers()
            {
                for (int i = 0; i < 14; ++i)
                    if (Creature* stalker = ObjectAccessor::GetCreature(*me, stalkerGUID[i]))
                        stalker->RemoveAllAuras();
            }

            void ActivateGO()
            {
                if (GameObject* go = me->FindNearestGameObject(IsHeroic() ? GO_BEACON_LEFT_H : GO_BEACON_LEFT, 50.0f))
                {
                    go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_IN_USE);
                    go->SetGoState(GO_STATE_ACTIVE);
                }

                if (GameObject* go = me->FindNearestGameObject(IsHeroic() ? GO_BEACON_RIGHT_H : GO_BEACON_RIGHT, 50.0f))
                {
                    go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_IN_USE);
                    go->SetGoState(GO_STATE_ACTIVE);
                }
            }

            void JustSummoned(Creature* summoned)
            {
                if (summoned->GetEntry() == NPC_SEARING_LIGHT)
                {
                    uint32 id = 0;
                    float dist = std::numeric_limits<float>::max();

                    for (uint32 currId = HIGH_ORB_FIRST; currId <= HIGH_ORB_LAST; currId += HIGH_ORB_MULT)
                    {
                        float curr_dist = summoned->GetExactDist2dSq(StalkersSP[currId][0], StalkersSP[currId][1]);

                        if (curr_dist < dist)
                        {
                            dist = curr_dist;
                            id = currId;
                        }
                    }

                    if (id)
                        for (int i = 0; i < 2; ++i)
                            if (Creature* stalker = Unit::GetCreature(*me, stalkerGUID[id + i]))
                                stalker->CastSpell((Unit*)NULL, SPELL_BURNING_LIGHT, true, NULL, NULL, me->GetGUID());
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_DISABLE_BEACON_BEAMS:
                        {
                            ++disabledBeaconCount;

                            if (disabledBeaconCount == 2)
                            {
                                disabledBeaconCount = 0;
                                Talk(ANHUUR_EMOTE_NOT_PROTECTED);
                                me->RemoveAura(SPELL_SHIELD_OF_LIGHT);
                            }
                        }
                        break;
                    case ACTION_INTERRUPT:
                        me->SetReactState(REACT_AGGRESSIVE);
                        events.Reset();
                        events.ScheduleEvent(EVENT_SEARING_FLAME, 2000);
                        events.ScheduleEvent(EVENT_DIVINE_RECKONING, 3000);
                        break;
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (hymnHpPtc && uint8(me->GetHealthPct()) <= hymnHpPtc)
                {
                    Talk(ANHUUR_YELL_SHIELD_OF_LIGHT);
                    Talk(ANHUUR_EMOTE_PROTECTED);
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();
                    RespawnSnakes();
                    me->CastSpell(me, SPELL_TELEPORT, false);
                    hymnHpPtc -= 33;
                    events.Reset();
                    events.ScheduleEvent(EVENT_REVERBERATING_HYMN, 100);
                    events.ScheduleEvent(EVENT_ACHIEVEMENT_FAIL, 15000);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(ANHUUR_YELL_START);
                ActivateGO();
                events.ScheduleEvent(EVENT_SEARING_FLAME, 2000);
                events.ScheduleEvent(EVENT_DIVINE_RECKONING, 3000);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(ANHUUR_YELL_KILL_PLAYER);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(ANHUUR_YELL_DIED);
                ActivateGO();
                RespawnSnakes();
                ResetStalkers();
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
                        case EVENT_DIVINE_RECKONING:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 100.0f, true))
                                    me->CastSpell(target, SPELL_DIVINE_RECKONING, false, NULL, NULL, me->GetGUID());

                                events.ScheduleEvent(EVENT_DIVINE_RECKONING, urand(10000, 25000));
                            }
                            break;
                        case EVENT_SEARING_FLAME:
                            me->CastSpell((Unit*)NULL, SPELL_SEARING_FLAME, false, NULL, NULL, me->GetGUID());
                            events.ScheduleEvent(EVENT_SEARING_FLAME, urand(12500, 25000));
                            break;
                        case EVENT_REVERBERATING_HYMN:
                            {
                                me->CastSpell(me, SPELL_ACTIVATE_BEACONS, false);
                                me->CastSpell(me, SPELL_SHIELD_OF_LIGHT, false);
                                me->CastSpell(me, SPELL_REVERBERATING_HYMN, true);

                                if (Creature* stalker = Unit::GetCreature(*me, stalkerGUID[GROUND_LEFT]))
                                {
                                    stalker->CastSpell(stalker, SPELL_BEAM_LEFT_VISUAL, false);
                                    stalker->CastSpell(me, SPELL_BEAM_LEFT_CHANNEL, false);
                                }

                                if (Creature* stalker = Unit::GetCreature(*me, stalkerGUID[GROUND_RIGHT]))
                                {
                                    stalker->CastSpell(stalker, SPELL_BEAM_RIGHT_VISUAL, false);
                                    stalker->CastSpell(me, SPELL_BEAM_RIGHT_CHANNEL, false);
                                }
                            }
                            break;
                        case EVENT_ACHIEVEMENT_FAIL:
                            achievement = false;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_anhuur_pit_viper : public CreatureScript
{
    public:
        npc_anhuur_pit_viper() : CreatureScript("npc_anhuur_pit_viper") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_POISON_FANGS  = 1,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void JustReachedHome()
            {
                me->GetMotionMaster()->MoveRandom(15.0f);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_POISON_FANGS, urand(2000, 5000));
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (events.ExecuteEvent() == EVENT_POISON_FANGS)
                {
                    me->CastSpell(me->GetVictim(), 74538, false);
                    events.ScheduleEvent(EVENT_POISON_FANGS, urand(15000, 35000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_anhuur_reverberating_hymn : public SpellScriptLoader
{
    public:
        spell_anhuur_reverberating_hymn() : SpellScriptLoader("spell_anhuur_reverberating_hymn") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Creature* anhuur = GetCaster()->ToCreature())
                    if (anhuur->IsAIEnabled())
                        anhuur->AI()->DoAction(ACTION_INTERRUPT);
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_anhuur_activate_beacons : public SpellScriptLoader
{
    public:
        spell_anhuur_activate_beacons() : SpellScriptLoader("spell_anhuur_activate_beacons") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void Activate(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (GameObject* go = GetHitGObj())
                {
                    go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_IN_USE);
                    go->SetGoState(GO_STATE_READY);
                    go->SetLootState(GO_JUST_DEACTIVATED);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::Activate, EFFECT_0, SPELL_EFFECT_ACTIVATE_OBJECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_anhuur_disable_beacon_beams : public SpellScriptLoader
{
    public:
        spell_anhuur_disable_beacon_beams() : SpellScriptLoader("spell_anhuur_disable_beacon_beams") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                {
                    target->RemoveAura(GetSpellInfo()->Effects[effIndex].BasePoints);
                    target->CastStop();

                    if (InstanceScript* instance = target->GetInstanceScript())
                        if (Creature* anhuur = Unit::GetCreature(*target, instance->GetGuidData(DATA_ANHUUR)))
                            if (anhuur->IsAIEnabled())
                                anhuur->AI()->DoAction(ACTION_DISABLE_BEACON_BEAMS);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_anhuur_divine_reckoning : public SpellScriptLoader
{
    public:
        spell_anhuur_divine_reckoning() : SpellScriptLoader("spell_anhuur_divine_reckoning") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void OnPeriodic(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();
                Unit* caster = GetCaster();
                Unit* target = GetTarget();

                if (caster && target)
                    caster->CastSpell(target, GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, true, NULL, NULL, caster->GetGUID());
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class achievement_anhuur_i_hate_that_song : public AchievementCriteriaScript
{
    public:
        achievement_anhuur_i_hate_that_song() : AchievementCriteriaScript("achievement_anhuur_i_hate_that_song") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target)
        {
            if (target && target->IsAIEnabled())
                return bool(target->GetAI()->GetData(TYPE_ACHIEVEMENT_DATA));

            return false;
        }
};

void AddSC_boss_temple_guardian_anhuur()
{
    new boss_temple_guardian_anhuur();
    new npc_anhuur_pit_viper();

    new achievement_anhuur_i_hate_that_song();

    new spell_anhuur_reverberating_hymn();
    new spell_anhuur_activate_beacons();
    new spell_anhuur_disable_beacon_beams();
    new spell_anhuur_divine_reckoning();
}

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
#include "MoveSplineInit.h"
#include "ulduar.h"

enum
{
    ACTION_CRAZY_CAT_LADY   = -1,
    ACTION_DEFENDER_DIED    = -2,

    DATA_NINE_LIVES         = 30763077,
    DATA_CRAZY_CAT_LADY     = 30063007,
};

class boss_auriaya : public CreatureScript
{
    public:
        boss_auriaya() : CreatureScript("boss_auriaya") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_AURIAYA) { }

            enum
            {
                EVENT_SCREECH                   = 1,
                EVENT_BLAST                     = 2,
                EVENT_TERRIFYING                = 3,
                EVENT_SUMMON                    = 4,
                EVENT_DEFENDER                  = 5,
                EVENT_ACTIVATE_DEFENDER         = 6,
                EVENT_BERSERK                   = 8,

                SPELL_SENTINEL_BLAST            = 64389,
                SPELL_SONIC_SCREECH             = 64422,
                SPELL_TERRIFYING_SCREECH        = 64386,
                SPELL_SUMMON_SWARMING_GUARDIAN  = 64396,
                SPELL_ACTIVATE_DEFENDER         = 64449,
                SPELL_DEFENDER_TRIGGER          = 64448,
                SPELL_SUMMON_DEFENDER           = 64447,
                SPELL_BERSERK                   = 47008,

                NPC_FERAL_DEFENDER              = 34035,
                NPC_FERAL_DEFENDER_TRIGGER      = 34096,
                NPC_SEEPING_TRIGGER             = 34098,

                SAY_AGGRO                       = 0,
                SAY_SLAY                        = 1,
                SAY_DEATH                       = 2,
                SAY_BERSERK                     = 3,
                EMOTE_FEAR                      = 4,
                EMOTE_DEFENDER                  = 5,
            };

            ObjectGuid defenderGUID;
            bool crazyCatLady;
            bool nineLives;

            void Reset() override
            {
                _Reset();
                DespawnCreature(defenderGUID);
                defenderGUID.Clear();
                crazyCatLady = true;
                nineLives = false;
            }

            void EnterEvadeMode() override
            {
                float x, y, z, ori;
                me->GetRespawnPosition(x, y, z, &ori);
                me->SetHomePosition(x, y, z, ori);
                BossAI::EnterEvadeMode();
            }

            void JustSummoned(Creature* summoned) override
            {
                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                switch (summoned->GetEntry())
                {
                    case NPC_FERAL_DEFENDER_TRIGGER:
                        DoCast(summoned, SPELL_ACTIVATE_DEFENDER);
                        break;
                    case NPC_FERAL_DEFENDER:
                        defenderGUID = summoned->GetGUID();
                        break;
                }
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_CRAZY_CAT_LADY:
                        crazyCatLady = false;
                        break;
                    case ACTION_DEFENDER_DIED:
                        nineLives = false;
                        break;
                }
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_NINE_LIVES:
                        return nineLives ? 1 : 0;
                    case DATA_CRAZY_CAT_LADY:
                        return crazyCatLady ? 1 : 0;
                }

                return 0;
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_TERRIFYING, 35000);
                events.ScheduleEvent(EVENT_SCREECH, 45000);
                events.ScheduleEvent(EVENT_DEFENDER, 60000);
                events.ScheduleEvent(EVENT_SUMMON, 70000);
                events.ScheduleEvent(EVENT_BERSERK, 600000);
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
                        case EVENT_SCREECH:
                            DoCast(SPELL_SONIC_SCREECH);
                            events.ScheduleEvent(EVENT_SCREECH, 25000);
                            break;
                        case EVENT_TERRIFYING:
                            Talk(EMOTE_FEAR);
                            DoCastAOE(SPELL_TERRIFYING_SCREECH);
                            events.ScheduleEvent(EVENT_BLAST, 500);
                            break;
                        case EVENT_BLAST:
                            DoCastAOE(SPELL_SENTINEL_BLAST);
                            events.ScheduleEvent(EVENT_TERRIFYING, urand(25000, 35000));
                            break;
                        case EVENT_DEFENDER:
                            Talk(EMOTE_DEFENDER);
                            DoCast(SPELL_DEFENDER_TRIGGER);
                            break;
                        case EVENT_SUMMON:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                                    DoCast(target, SPELL_SUMMON_SWARMING_GUARDIAN);

                                events.ScheduleEvent(EVENT_SUMMON, urand(30000, 45000));
                            }
                            break;
                        case EVENT_BERSERK:
                            DoCast(me, SPELL_BERSERK, true);
                            Talk(SAY_BERSERK);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_auriaya_feral_defender : public CreatureScript
{
    public:
        npc_auriaya_feral_defender() : CreatureScript("npc_auriaya_feral_defender") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_FERAL_POUNCE                      = 1,
                EVENT_RUSH                              = 2,
                EVENT_RESPAWN                           = 3,
                EVENT_REVIVE                            = 4,
                EVENT_DROWNED_ANIM                      = 5,

                SPELL_FERAL_RUSH                        = 64496,
                SPELL_FERAL_POUNCE                      = 64478,
                SPELL_SUMMON_ESSENCE                    = 64457,
                SPELL_CLEARALLDEBUFFS                   = 34098,
                SPELL_PERMANENT_FEIGN_DEATH             = 58951,
                SPELL_FULL_HEAL                         = 64460,
                SPELL_DROWNED_STATE                     = 64462,
                SPELL_FERAL_ESSENCE_APPLICATION_REMOVAL = 64456,
                SPELL_FERAL_ESSENCE                     = 64455,
            };

            EventMap events;
            bool haveLives;
            bool died;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset() override
            {
                died = false;
                haveLives = true;
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_FERAL_POUNCE, 5000);
                events.ScheduleEvent(EVENT_RUSH, 10000);
                me->CastCustomSpell(SPELL_FERAL_ESSENCE, SPELLVALUE_AURA_STACK, 8, me, true);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (haveLives && damage >= me->GetHealth())
                {
                    damage = me->GetHealth() - 1;

                    if (!died)
                    {
                        died = true;
                        events.Reset();
                        events.ScheduleEvent(EVENT_RESPAWN, 3000);
                        AttackStop();
                        me->CastSpell(me, SPELL_CLEARALLDEBUFFS, false);
                        me->CastSpell(me, SPELL_PERMANENT_FEIGN_DEATH, false);
                        me->CastSpell((Unit*)NULL, SPELL_SUMMON_ESSENCE, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                    }
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();

                if (Unit* auriaya = me->ToTempSummon()->GetSummoner())
                    if (auriaya->IsAIEnabled())
                        auriaya->GetAI()->DoAction(ACTION_DEFENDER_DIED);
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
                        case EVENT_FERAL_POUNCE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                                {
                                    AttackStart(target);
                                    DoCast(target, SPELL_FERAL_POUNCE);
                                }

                                events.ScheduleEvent(EVENT_FERAL_POUNCE, urand(10000, 12000));
                            }
                            break;
                        case EVENT_RUSH:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                                {
                                    AttackStart(target);
                                    DoCast(target, SPELL_FERAL_RUSH);
                                }

                                events.ScheduleEvent(EVENT_RUSH, urand(10000, 12000));
                            }
                            break;
                        case EVENT_RESPAWN:
                            {
                                float x, y, z;
                                me->GetPosition(x, y, z);

                                Movement::MoveSplineInit init(me);
                                init.MoveTo(x, y, z + 2.5f, false);
                                init.SetOrientationFixed(true);
                                init.SetVelocity(0.5f);
                                init.SetWalk(true);
                                init.SetFly();
                                init.Launch();

                                events.ScheduleEvent(EVENT_DROWNED_ANIM, 500);
                                events.ScheduleEvent(EVENT_REVIVE, me->GetSplineDuration());
                            }
                            break;
                        case EVENT_DROWNED_ANIM:
                            me->CastSpell(me, SPELL_DROWNED_STATE, false);
                            break;
                        case EVENT_REVIVE:
                            {
                                died = false;
                                me->RemoveAura(SPELL_DROWNED_STATE);
                                me->RemoveAura(SPELL_PERMANENT_FEIGN_DEATH);
                                me->CastSpell(me, SPELL_FERAL_ESSENCE_APPLICATION_REMOVAL, false);
                                me->CastSpell(me, SPELL_FULL_HEAL, false);
                                events.ScheduleEvent(EVENT_RUSH, 0);
                                events.ScheduleEvent(EVENT_FERAL_POUNCE, 5000);

                                if (!me->HasAura(SPELL_FERAL_ESSENCE))
                                    haveLives = false;
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_auriaya_sanctum_sentry : public CreatureScript
{
    public:
        npc_auriaya_sanctum_sentry() : CreatureScript("npc_auriaya_sanctum_sentry") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_RIP           = 1,
                EVENT_POUNCE        = 2,

                SPELL_SAVAGE_POUNCE = 64666,
                SPELL_RIP_FLESH     = 64375,
                SPELL_STRENGHT_PACK = 64369,
            };

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                DoCast(me, SPELL_STRENGHT_PACK, true);
                events.ScheduleEvent(EVENT_RIP, urand(4000, 8000));
                events.ScheduleEvent(EVENT_POUNCE, urand(12000, 15000));
            }

            void JustDied(Unit* /*killer*/) override
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* auriaya = ObjectAccessor::GetCreature(*me, instance->GetGuidData(BOSS_AURIAYA)))
                        auriaya->AI()->DoAction(ACTION_CRAZY_CAT_LADY);

                events.Reset();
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
                        case EVENT_RIP:
                            DoCastVictim(SPELL_RIP_FLESH);
                            events.ScheduleEvent(EVENT_RIP, urand(12000, 15000));
                            break;
                        case EVENT_POUNCE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                                {
                                    AttackStart(target);
                                    DoCast(target, SPELL_SAVAGE_POUNCE);
                                }

                                events.ScheduleEvent(EVENT_POUNCE, urand(12000, 17000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_auriaya_feral_essence_application_removal : public SpellScriptLoader
{
    public:
        spell_auriaya_feral_essence_application_removal() : SpellScriptLoader("spell_auriaya_feral_essence_application_removal") {  }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                if (Unit* target = GetHitUnit())
                    target->RemoveAuraFromStack(GetEffectValue());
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

class spell_auriaya_spell_target_player_pet_only : public SpellScriptLoader
{
    public:
        spell_auriaya_spell_target_player_pet_only() : SpellScriptLoader("spell_auriaya_spell_target_player_pet_only") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            WorldObjectList m_targets;

            class PlayerOrPetCheck
            {
                public:
                    bool operator()(WorldObject* object) const
                    {
                        if (object->GetTypeId() != TYPEID_PLAYER)
                            if (!object->ToCreature()->IsPet())
                                return true;

                        return false;
                    }
            };

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                targets.remove_if(PlayerOrPetCheck());
                m_targets = targets;
            }

            void FillTargetsSubsequential(WorldObjectList& targets)
            {
                targets.swap(m_targets);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FillTargetsSubsequential, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class achievement_nine_lives : public AchievementCriteriaScript
{
    public:
        achievement_nine_lives() : AchievementCriteriaScript("achievement_nine_lives") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
        {
            return target && target->IsAIEnabled() && target->GetAI()->GetData(DATA_NINE_LIVES);
        }
};

class achievement_crazy_cat_lady : public AchievementCriteriaScript
{
    public:
        achievement_crazy_cat_lady() : AchievementCriteriaScript("achievement_crazy_cat_lady") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
        {
            return target && target->IsAIEnabled() && target->GetAI()->GetData(DATA_CRAZY_CAT_LADY);
        }
};

void AddSC_boss_auriaya()
{
    new boss_auriaya();
    new npc_auriaya_feral_defender();
    new npc_auriaya_sanctum_sentry();

    new spell_auriaya_feral_essence_application_removal();
    new spell_auriaya_spell_target_player_pet_only();

    new achievement_nine_lives();
    new achievement_crazy_cat_lady();
}

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "ScriptedEscortAI.h"
#include "Vehicle.h"
#include "SpellAuras.h"
#include "SpellAuraEffects.h"
#include "Language.h"
#include "ScriptedFollowerAI.h"
#include "CreatureTextMgr.h"
#include "kezan.h"

class npc_lost_isles_pterrordax_scavenger : public CreatureScript
{
    public:
        npc_lost_isles_pterrordax_scavenger() : CreatureScript("npc_lost_isles_pterrordax_scavenger") {}

    private:
        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            void InitializeAI() override
            {
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }
        };
};

class npc_lost_isles_bomb_throwing_monkey : public CreatureScript
{
    public:
        npc_lost_isles_bomb_throwing_monkey() : CreatureScript("npc_lost_isles_bomb_throwing_monkey") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            enum
            {
                SPELL_THROW_BOMB_VISUAL        = 66142,
                SPELL_NITRO_POTASSIUM_BANANAS  = 67917,
                SPELL_EXPLODING_BANANAS        = 67919,

                NPC_MONKEY_BUSINESS_CREDIT     = 35760,

                EVENT_THROW_BOMB               = 1,
            };

            EventMap events;

            void Reset() override
            {
                events.Reset();
                events.ScheduleEvent(EVENT_THROW_BOMB, urand(9, 15) * IN_MILLISECONDS);
            }

            void SpellHit(Unit* caster, const SpellInfo* spell) override
            {
                if(spell->Id == SPELL_NITRO_POTASSIUM_BANANAS)
                {
                    if(me->isMoving())
                        me->StopMoving();

                    if(caster->GetTypeId() == TYPEID_PLAYER && caster->ToPlayer()->GetQuestStatus(QUEST_MONKEY_BUSINESS) == QUEST_STATUS_INCOMPLETE)
                        caster->ToPlayer()->KilledMonsterCredit(NPC_MONKEY_BUSINESS_CREDIT);

                    me->CastSpell(me, SPELL_EXPLODING_BANANAS, false);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.Reset();
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_THROW_BOMB)
                {
                    me->CastSpell((Unit*)NULL, SPELL_THROW_BOMB_VISUAL, false);
                    events.ScheduleEvent(EVENT_THROW_BOMB, urand(7, 15) * IN_MILLISECONDS);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_lost_isles_evol_fingers_beach : public CreatureScript
{
    public:
        npc_lost_isles_evol_fingers_beach() : CreatureScript("npc_lost_isles_evol_fingers_beach") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            enum
            {
                SPELL_VOIDWALER     = 5108,
                SPELL_SHADOW_BOLT   = 68047,

                EVENT_SHADOW_BOLT   = 1
            };

            EventMap events;

            void InitializeAI() override
            {
                me->CastSpell((Unit*)NULL, SPELL_VOIDWALER, false);
                Reset();
            }

            void Reset() override
            {
                events.Reset();
                events.ScheduleEvent(EVENT_SHADOW_BOLT, 1 * IN_MILLISECONDS);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.Reset();
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                if(me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                events.Update(diff);

                if(events.ExecuteEvent() == EVENT_SHADOW_BOLT)
                {
                    me->CastSpell((Unit*)NULL, SPELL_SHADOW_BOLT, false);
                    events.ScheduleEvent(EVENT_SHADOW_BOLT, 2.54 * IN_MILLISECONDS);
                }
            }
    };
};

class npc_lost_isles_bamm_megabomb_beach : public CreatureScript
{
    public:
        npc_lost_isles_bamm_megabomb_beach() : CreatureScript("npc_lost_isles_bamm_megabomb_beach") {}

        enum eTalks
        {
            TALK_QA         = 0,
            TALK_QC         = 1,

            SPELL_SHOOTING  = 65977,

            EVENT_SHOOTING  = 1,
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if(quest->GetQuestId() == QUEST_MONKEY_BUSINESS)
                if(creature->IsAIEnabled())
                    creature->AI()->Talk(TALK_QA, player->GetGUID(), true);

            return true;
        }

        bool OnQuestComplete(Player* player, Creature* creature, Quest const* quest) override
        {
            if(quest->GetQuestId() == QUEST_MONKEY_BUSINESS)
                if(creature->IsAIEnabled())
                    creature->AI()->Talk(TALK_QC, player->GetGUID(), true);

            return true;
        }

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            EventMap events;

            void Reset() override
            {
                events.Reset();
                events.ScheduleEvent(EVENT_SHOOTING, frand(2.5, 5) * IN_MILLISECONDS);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.Reset();
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if(events.ExecuteEvent() == EVENT_SHOOTING)
                {
                    me->CastSpell((Unit*)NULL, SPELL_SHOOTING, false);
                    events.ScheduleEvent(EVENT_SHOOTING, urand(4, 7) * IN_MILLISECONDS);
                }
            }
        };
};

class npc_lost_isles_prince_gallywix_beach : public CreatureScript
{
    public:
        npc_lost_isles_prince_gallywix_beach() : CreatureScript("npc_lost_isles_prince_gallywix_beach") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            enum
            {
                EVENT_TALK  = 1,
                TALK_RANDOM = 0,
            };

            EventMap events;

            void Reset() override
            {
                events.Reset();
                events.ScheduleEvent(EVENT_TALK, 5 * IN_MILLISECONDS);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.Reset();
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if(events.ExecuteEvent() == EVENT_TALK)
                {
                    sCreatureTextMgr->SendChat(me, TALK_RANDOM, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 100.f);
                    events.ScheduleEvent(EVENT_TALK, 300 * IN_MILLISECONDS);
                }
            }
        };
};

class npc_lost_isles_maxx_avalanche_beach : public CreatureScript
{
    public:
        npc_lost_isles_maxx_avalanche_beach() : CreatureScript("npc_lost_isles_maxx_avalanche_beach") {}

        enum
        {
            EVENT_TALK              = 1,
            EVENT_AURAS             = 2,

            TALK_QA                  = 0,
            TALK_MATRIARCH           = 1,

            SPELL_FLAMETONGUE_WEAPON = 78273,
            SPELL_LITGHTNING_SHIELD  = 12550,
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if(quest->GetQuestId() == QUEST_ITS_OUR_PROBLEM_NOW)
                if(creature->IsAIEnabled())
                    creature->AI()->Talk(TALK_QA, player->GetGUID(), true);

            return true;
        }

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            EventMap events;

            void Reset() override
            {
                events.Reset();
                events.ScheduleEvent(EVENT_TALK, 5 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_AURAS, 2 * IN_MILLISECONDS);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.Reset();
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if(uint32 eventId = events.ExecuteEvent())
                {
                    switch(eventId)
                    {
                        case EVENT_TALK:
                            Talk(TALK_MATRIARCH);
                            events.ScheduleEvent(EVENT_TALK, urand(160, 220) * IN_MILLISECONDS);
                            break;
                        case EVENT_AURAS:
                            me->CastSpell(me, SPELL_LITGHTNING_SHIELD, false);
                            me->CastSpell(me, SPELL_FLAMETONGUE_WEAPON, false);
                            events.ScheduleEvent(EVENT_AURAS, 600 * IN_MILLISECONDS);
                            break;
                    }
                }
            }
        };
};

class npc_lost_isles_coach_crosschek_beach : public CreatureScript
{
    public:
        npc_lost_isles_coach_crosschek_beach() : CreatureScript("npc_lost_isles_coach_crosschek_beach") {}

        enum eEvents
        {
            EVENT_TALK = 1,

            TALK_SUITS = 0,
            TALK_QA    = 1,
            TALK_QA_2  = 2,
            TALK_QA_3  = 3,
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if (creature->IsAIEnabled())
            {
                switch (quest->GetQuestId())
                {
                    case QUEST_ZOMBIES_VS_BOOSTER_ROCKET_BOOTS:
                        creature->AI()->Talk(TALK_QA, player->GetGUID(), true);
                        break;
                    case QUEST_ROCKET_BOOT_BOOST:
                        creature->AI()->Talk(TALK_QA_2, player->GetGUID(), true);
                        break;
                    case QUEST_THE_ULTIMATE_FOOTBOOMB_UNIFORM:
                        creature->AI()->Talk(TALK_QA_3, player->GetGUID(), true);
                        break;
                }
            }

            return true;
        }

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            EventMap events;

            void Reset() override
            {
                events.Reset();
                events.ScheduleEvent(EVENT_TALK, 8 * IN_MILLISECONDS);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.Reset();
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if(events.ExecuteEvent() == EVENT_TALK)
                {
                    Talk(TALK_SUITS);
                    events.ScheduleEvent(EVENT_TALK, urand(160, 220) * IN_MILLISECONDS);
                }
            }
        };
};

class spell_lost_isles_goblin_escape_pods_summons_controller : public SpellScriptLoader
{
    public:
        spell_lost_isles_goblin_escape_pods_summons_controller() : SpellScriptLoader("spell_lost_isles_goblin_escape_pods_summons_controller") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                enum
                {
                    SPELL_PRINCE_CONTROLLER_AURA = 67433,
                    SPELL_SUMMON_PRINCE          = 67845,
                    SPELL_SUMMON_SURVIVOR        = 66137,
                    SPELL_SUMMON_SURVIOR_DEAD    = 66138,
                };

                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                {
                    if (target->HasAura(SPELL_PRINCE_CONTROLLER_AURA))
                        target->CastSpell((Unit*)NULL, SPELL_SUMMON_PRINCE, true);
                    else
                        target->CastSpell((Unit*)NULL, urand(0, 1) ? SPELL_SUMMON_SURVIVOR : SPELL_SUMMON_SURVIOR_DEAD, true);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class npc_lost_isles_captured_goblin : public CreatureScript
{
    public:
        npc_lost_isles_captured_goblin() : CreatureScript("npc_lost_isles_captured_goblin") {}

        enum
        {
            TALK_THANKS              = 0,
            SPELL_EMOTESTATE_SWIMING = 37744,
            ACTION_START_SWIMING     = 1,
        };

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            void IsSummonedBy(Unit* summoner) override
            {
                if (Player* player = summoner->ToPlayer())
                    player->KilledMonsterCredit(34748);

                Talk(TALK_THANKS, summoner->GetGUID());
                me->SetReactState(REACT_PASSIVE);
                me->CastSpell(me, SPELL_EMOTESTATE_SWIMING, false);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_SWIMING), me->m_Events.CalculateTime(3000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_START_SWIMING)
                {
                    me->RemoveAura(SPELL_EMOTESTATE_SWIMING);
                    Movement::MoveSplineInit init(me);
                    init.MoveTo(571.281f, 3181.45f, -2.830002f);
                    init.SetVelocity(5.0f);
                    init.SetFly();
                    init.Launch();

                    me->DespawnOrUnsummon(me->GetSplineDuration());
                }
            }
        };
};

class npc_lost_isles_trade_prince_gallywix_qgep : public CreatureScript
{
    public:
        npc_lost_isles_trade_prince_gallywix_qgep() : CreatureScript("npc_lost_isles_trade_prince_gallywix_qgep") {}

        enum
        {
            TALK_THANKS                     = 0,

            SPELL_EMOTESTATE_SWIMING        = 37744,
            SPELL_PRINCE_CONTROLLER_AURA    = 67433,

            ACTION_START_SWIMING            = 1,
        };

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            void IsSummonedBy(Unit* summoner) override
            {
                if (Player* player = summoner->ToPlayer())
                    player->KilledMonsterCredit(34748);

                if (summoner->HasAura(SPELL_PRINCE_CONTROLLER_AURA))
                    summoner->RemoveAura(SPELL_PRINCE_CONTROLLER_AURA);

                Talk(TALK_THANKS, summoner->GetGUID(), true);
                me->SetReactState(REACT_PASSIVE);
                me->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, summoner->GetGUID());
                me->setActive(true);
                me->CastSpell(me, SPELL_EMOTESTATE_SWIMING, false);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_SWIMING), me->m_Events.CalculateTime(5000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_START_SWIMING)
                {
                    me->RemoveAura(SPELL_EMOTESTATE_SWIMING);
                    Movement::MoveSplineInit init(me);
                    init.MoveTo(574.303f, 3170.926f, -0.9899795f);
                    init.SetVelocity(5.0f);
                    init.SetFly();
                    init.Launch();

                    me->DespawnOrUnsummon(me->GetSplineDuration());
                }
            }
        };
};

class npc_lost_isles_geargrinder_gizmo_qgep : public CreatureScript
{
    public:
        npc_lost_isles_geargrinder_gizmo_qgep() : CreatureScript("npc_lost_isles_geargrinder_gizmo_qgep") {}

        enum eTalks
        {
            TALK_QA                       = 0,

            SPELL_PRINCE_CONTROLLER_AURA  = 67433,
            SPELL_THERMOHYDRATIC_FLIPPERS = 68258,
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if(quest->GetQuestId() == QUEST_GOBLIN_ESCAPE_PODS)
            {
                player->CastSpell(player, SPELL_PRINCE_CONTROLLER_AURA, false);
                player->CastSpell(player, SPELL_THERMOHYDRATIC_FLIPPERS, false);

                if(creature->IsAIEnabled())
                   creature->AI()->Talk(TALK_QA, player->GetGUID(), true);
            }

            return true;
        }
};

class npc_lost_isles_sassy_hardwrench_qgosb : public CreatureScript
{
    public:
        npc_lost_isles_sassy_hardwrench_qgosb() : CreatureScript("npc_lost_isles_sassy_hardwrench_qgosb") {}

        enum
        {
            TALK_QA                                 = 0,
            TALK_QA2                                = 1,

            SPELL_THERMOHYDRATIC_FLIPPERS           = 68258,
            SPELL_THERMOHYDRATIC_FLIPPERS_VISUAL    = 68256
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if (creature->IsAIEnabled())
            {
                switch (quest->GetQuestId())
                {
                    case QUEST_GET_OUR_STUFF_BACK:
                        creature->AI()->Talk(TALK_QA, player->GetGUID(), true);
                        break;
                    case QUEST_ENEMY_OF_MY_ENEMY:
                        creature->AI()->Talk(TALK_QA2, player->GetGUID(), true);
                        break;
                }
            }

            return true;
        }

        bool OnQuestReward(Player* player, Creature* creature, Quest const* quest, uint32 /*opt*/)
        {
            if (quest->GetQuestId() == QUEST_GOBLIN_ESCAPE_PODS)
            {
                player->RemoveAura(SPELL_THERMOHYDRATIC_FLIPPERS);
                player->RemoveAura(SPELL_THERMOHYDRATIC_FLIPPERS_VISUAL);
            }

            return true;
        }
};

class spell_lost_isles_summon_dead_goblin_survivor : public SpellScriptLoader
{
    public:
        spell_lost_isles_summon_dead_goblin_survivor() : SpellScriptLoader("spell_lost_isles_summon_dead_goblin_survivor") { }

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                Position offset = { 0.0f, 0.0f, -0.7f, 0.0f };
                const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
                GetHitDest()->RelocateOffset(offset);
            }

            void Register()
            {
                OnEffectLaunch += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_lost_isles_thermohydratic_flippers_periodic : public SpellScriptLoader
{
    public:
        spell_lost_isles_thermohydratic_flippers_periodic() : SpellScriptLoader("spell_lost_isles_thermohydratic_flippers_periodic") { }

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

        public:
            aura_script_impl()
                : isInWater(false)
            { }

        private:
            bool isInWater;

            void HandlePeriodic(AuraEffect const* /*aurEff*/)
            {
                enum
                {
                    SPELL_THERMOHYDRATIC_FLIPPERS_VISUAL = 68256
                };

                PreventDefaultAction();

                if (Unit* target = GetTarget())
                {
                    if (isInWater != target->IsInWater())
                    {
                        isInWater = target->IsInWater();

                        if (isInWater)
                            target->CastSpell(target, SPELL_THERMOHYDRATIC_FLIPPERS_VISUAL, true);
                        else
                            target->RemoveAura(SPELL_THERMOHYDRATIC_FLIPPERS_VISUAL);
                    }
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_lost_isles_exploding_bananas_qmb: public SpellScriptLoader
{
    public:
        spell_lost_isles_exploding_bananas_qmb() : SpellScriptLoader("spell_lost_isles_exploding_bananas_qmb") { }

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (Creature* creature = target->ToCreature())
                        creature->ToCreature()->DespawnOrUnsummon(3 * IN_MILLISECONDS);
            }

            void Register() override
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_lost_isles_ktc_snapflash_qctu : public SpellScriptLoader
{
    public:
        spell_lost_isles_ktc_snapflash_qctu() : SpellScriptLoader("spell_lost_isles_ktc_snapflash_qctu") { }

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);
        
            void HandleEffect(SpellEffIndex effIndex)
            {
                enum
                {
                    SPELL_CAST_TO_PLAYER = 68279
                };

                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    target->CastSpell(caster, SPELL_CAST_TO_PLAYER, false);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_lost_isles_ktc_snapflash_effect_qctu : public SpellScriptLoader
{
    public:
        spell_lost_isles_ktc_snapflash_effect_qctu() : SpellScriptLoader("spell_lost_isles_ktc_snapflash_effect_qctu") { }

        enum eEnties
        {
            ENTRY_BUNNY_1       = 37872,
            ENTRY_BUNNY_2       = 37895,
            ENTRY_BUNNY_3       = 37896,
            ENTRY_BUNNY_4       = 37897
        };

        enum eEffectSpells
        {
            SPELL_SCREEN_EFFECT  = 70649,
            SPELL_BIND_SIGHT     = 70641,
            SPELL_SNAPFLASH      = 68281
        };

        enum eRemoveSeeSpells
        {
            SPELL_REMOVE_SEE_1   = 68349,
            SPELL_REMOVE_SEE_2   = 68936,
            SPELL_REMOVE_SEE_3   = 68943,
            SPELL_REMOVE_SEE_4   = 68937
        };

        enum eSeeSpells
        {
            SPELL_SEE_1          = 70661,
            SPELL_SEE_2          = 70678,
            SPELL_SEE_3          = 70680,
            SPELL_SEE_4          = 70681
        };

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Player* player = GetHitPlayer();

			    if (!(caster && player))
                    return;
				
                switch(caster->GetEntry())
                {
                    case ENTRY_BUNNY_1:
                        {
                            if(player->HasAura(SPELL_SEE_1))
                            {
                                player->CastSpell(player, SPELL_SCREEN_EFFECT, false);
                                player->CastSpell((Unit*)NULL, SPELL_BIND_SIGHT, false);
                                player->CastSpell(player, SPELL_SNAPFLASH, false);
                                player->CastSpell(player, SPELL_REMOVE_SEE_1, false);
                                player->KilledMonsterCredit(caster->GetEntry(), caster->GetGUID());
                            }
                        }
                        break;
                    case ENTRY_BUNNY_2:
                        {
                            if(player->HasAura(SPELL_SEE_2))
                            {
                                player->CastSpell(player, SPELL_SCREEN_EFFECT, false);
                                player->CastSpell((Unit*)NULL, SPELL_BIND_SIGHT, false);
                                player->CastSpell(player, SPELL_SNAPFLASH, false);
                                player->CastSpell(player, SPELL_REMOVE_SEE_2, false);
                                player->KilledMonsterCredit(caster->GetEntry(), caster->GetGUID());
                            }
                        }
                        break;
                    case ENTRY_BUNNY_3:
                        {
                            if(player->HasAura(SPELL_SEE_3))
                            {
                                player->CastSpell(player, SPELL_SCREEN_EFFECT, false);
                                player->CastSpell((Unit*)NULL, SPELL_BIND_SIGHT, false);
                                player->CastSpell(player, SPELL_SNAPFLASH, false);
                                player->CastSpell(player, SPELL_REMOVE_SEE_3, false);
                                player->KilledMonsterCredit(caster->GetEntry(), caster->GetGUID());
                            }
                        }
                        break;
                    case ENTRY_BUNNY_4:
                        {
                            if(player->HasAura(SPELL_SEE_4))
                            {
                                player->CastSpell(player, SPELL_SCREEN_EFFECT, false);
                                player->CastSpell((Unit*)NULL, SPELL_BIND_SIGHT, false);
                                player->CastSpell(player, SPELL_SNAPFLASH, false);
                                player->CastSpell(player, SPELL_REMOVE_SEE_4, false);
                                player->KilledMonsterCredit(caster->GetEntry(), caster->GetGUID());
                            }
                        }
                        break;
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class npc_lost_isles_frightened_miner_qmt : public CreatureScript
{
    public:
        npc_lost_isles_frightened_miner_qmt() : CreatureScript("npc_lost_isles_frightened_miner_qmt") {}

        enum
        {
            TALK_1               = 0,
            TALK_2               = 1,
            TALK_3               = 2,
            TALK_4               = 3,
            TALK_5               = 4,
            TALK_6               = 5,

            EVENT_READY           = 1,
            EVENT_FIRST_PAUSE     = 2,
            EVENT_SECOND_PAUSE    = 3,
            EVENT_THIRD_PAUSE     = 4,
            EVENT_FOURTH_PAUSE    = 5,
            EVENT_DONE            = 6,

            SPELL_CART_SUMMON     = 68064,
            SPELL_CART_TRANSFORM  = 68065,
            SPELL_CHAIN           = 68122,

            NPC_CART              = 35814,
            NPC_QMT_CREADIT       = 35816
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public npc_escortAI
        {
            creature_script_impl(Creature* creature) : npc_escortAI(creature), summons(me) {}

            EventMap events;
            SummonList summons;

            void InitializeAI() override
            {
                ASSERT(me->IsSummon());
                me->SetRegeneratingHealth(false);
            }

            void IsSummonedBy(Unit* summoner) override
            {
                Talk(TALK_1, summoner->GetGUID(), true);
                me->CastSpell((Unit*)NULL, SPELL_CART_SUMMON, false);
                events.ScheduleEvent(EVENT_READY, 1 * IN_MILLISECONDS);
            }

            void JustSummoned(Creature* summon) override
            {
                summons.Summon(summon);

                if(summon->GetEntry() == NPC_CART)
                {
                    summon->CastSpell(me, SPELL_CHAIN, true);
                    summon->CastSpell((Unit*)NULL, SPELL_CART_TRANSFORM, true);
                    summon->GetMotionMaster()->Clear();
                    summon->GetMotionMaster()->MoveFollow(me, PET_FOLLOW_DIST, PET_FOLLOW_ANGLE);
                }
            }

            void WaypointReached(uint32 point) override
            {
                switch(point)
                {
                    case 6:
                        SetEscortPaused(true);
                        Talk(TALK_2);
                        events.ScheduleEvent(EVENT_FIRST_PAUSE, 5 * IN_MILLISECONDS);
                        break;
                    case 10:
                        me->SetReactState(REACT_PASSIVE);
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_WORK_MINING);
                        SetEscortPaused(true);
                        events.ScheduleEvent(EVENT_SECOND_PAUSE, 10 * IN_MILLISECONDS);
                        break;
                    case 14:
                        me->SetReactState(REACT_PASSIVE);
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_WORK_MINING);
                        SetEscortPaused(true);
                        events.ScheduleEvent(EVENT_THIRD_PAUSE, 10 * IN_MILLISECONDS);
                        break;
                    case 19:
                        me->SetReactState(REACT_PASSIVE);
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_WORK_MINING);
                        SetEscortPaused(true);
                        events.ScheduleEvent(EVENT_FOURTH_PAUSE, 10 * IN_MILLISECONDS);
                        break;
                    case 25:
                        me->SetReactState(REACT_PASSIVE);
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_WORK_MINING);
                        SetEscortPaused(true);
                        events.ScheduleEvent(EVENT_DONE, 10 * IN_MILLISECONDS);
                        break;
                    case 32:
                        me->DespawnOrUnsummon();
                        break;
                }
            }

            void UpdateAI(uint32 diff) override
            {
                npc_escortAI::UpdateAI(diff);

                events.Update(diff);

                if(uint32 eventId = events.ExecuteEvent())
                {
                    switch(eventId)
                    {
                        case EVENT_READY:
                            Start(true, false, me->GetOwnerGUID());
                            me->SetReactState(REACT_DEFENSIVE);
                            break;
                        case EVENT_FIRST_PAUSE:
                            SetEscortPaused(false);
                            break;
                        case EVENT_SECOND_PAUSE:
                            Talk(TALK_3, me->ToTempSummon()->GetSummonerGUID(), true);
                            me->SetReactState(REACT_DEFENSIVE);
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                            SetEscortPaused(false);
                            break;
                        case EVENT_THIRD_PAUSE:
                            Talk(TALK_4, me->ToTempSummon()->GetSummonerGUID(), true);
                            me->SetReactState(REACT_DEFENSIVE);
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                            SetEscortPaused(false);
                            break;
                        case EVENT_FOURTH_PAUSE:
                            Talk(TALK_5, me->ToTempSummon()->GetSummonerGUID(), true);
                            me->SetReactState(REACT_DEFENSIVE);
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                            SetEscortPaused(false);
                            break;
                        case EVENT_DONE:
                            {
                                if (Player* summoner = me->ToTempSummon()->GetSummonerPlayer())
                                {
                                    Talk(TALK_6, summoner->GetGUID(), true);
                                    summoner->KilledMonsterCredit(NPC_QMT_CREADIT);
                                }

                                me->SetReactState(REACT_DEFENSIVE);
                                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                                SetEscortPaused(false);
                                SetRun();
                            }
                            break;
                    }
                }
            }
        };
};

class npc_lost_isles_foreman_dampwick_qmt : public CreatureScript
{
    public:
        npc_lost_isles_foreman_dampwick_qmt() : CreatureScript("npc_lost_isles_foreman_dampwick_qmt") {}

        enum
        {
            SPELL_SEE_1                 = 70661,
            SPELL_SEE_2                 = 70678,
            SPELL_SEE_3                 = 70680,
            SPELL_SEE_4                 = 70681,
            SPELL_QMT_ACCEPT            = 68061
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            switch(quest->GetQuestId())
            {
                case QUEST_CAPTURING_THE_UNKNOWN:
                    player->CastSpell(player, SPELL_SEE_1, false);
                    player->CastSpell(player, SPELL_SEE_2, false);
                    player->CastSpell(player, SPELL_SEE_3, false);
                    player->CastSpell(player, SPELL_SEE_4, false);
                    break;
                case QUEST_MINER_TROUBLES:
                    player->CastSpell(player, SPELL_QMT_ACCEPT, false);
                    break;
            }

            player->SaveToDB();
            return true;
        }
};

class npc_lost_isles_pygmy_witchdoctor_qmt : public CreatureScript
{
    public:
        npc_lost_isles_pygmy_witchdoctor_qmt() : CreatureScript("npc_lost_isles_pygmy_witchdoctor_qmt") {}

        enum
        {
            TALK_RANDOM       = 0,

            EVENT_SHODOW_BOLT = 1,
            EVENT_HEX         = 2,
            EVENT_HEAL        = 3,
            EVENT_RANDOM_TALK = 4,

            SPELL_CHANNELING  = 51733,
            SPELL_SHADOW_BOLT = 9613,
            SPELL_HEX         = 18503,
            SPELL_HEAL        = 11986,

            NPC_CART          = 35814,
            NPC_QMT_CREADIT   = 35816
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            EventMap events;
            EventMap commonEvents;

            void Reset() override
            {
                me->CastSpell(me, SPELL_CHANNELING, false);
                events.Reset();
                commonEvents.Reset();
                commonEvents.ScheduleEvent(EVENT_RANDOM_TALK, urand(20000, 120000));
            }

            void EnterCombat(Unit* who) override
            {
                me->RemoveAura(SPELL_CHANNELING);
                events.ScheduleEvent(EVENT_SHODOW_BOLT, 0);
                events.ScheduleEvent(EVENT_HEAL, 6 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_HEX, 12 * IN_MILLISECONDS);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
                commonEvents.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                {
                    commonEvents.Update(diff);

                    if (commonEvents.ExecuteEvent() == EVENT_RANDOM_TALK)
                    {
                        Talk(TALK_RANDOM);
                        commonEvents.ScheduleEvent(EVENT_RANDOM_TALK, urand(20000, 120000));
                    }

                    return;
                }

                events.Update(diff);

                if(me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if(uint32 eventId = events.ExecuteEvent())
                {
                    switch(eventId)
                    {
                        case EVENT_SHODOW_BOLT:
                            me->CastSpell(me->GetVictim(), SPELL_SHADOW_BOLT, false);
                            events.ScheduleEvent(EVENT_SHODOW_BOLT, 3.05 * IN_MILLISECONDS);
                            break;
                        case EVENT_HEAL:
                             me->CastSpell(me, SPELL_HEAL, false);
                             events.ScheduleEvent(EVENT_HEAL, 6 * IN_MILLISECONDS);
                            break;
                        case EVENT_HEX:
                             me->CastSpell(me->GetVictim(), SPELL_HEX, false);
                             events.ScheduleEvent(EVENT_HEX, 12 * IN_MILLISECONDS);
                             break;
                    }
                }
            }
        };
};

struct npc_lost_isles_orc_shooter_qwwAI : public ScriptedAI
{
    npc_lost_isles_orc_shooter_qwwAI(Creature* creature) : ScriptedAI(creature) {}

    enum
    {
        SPELL_SHOOTING     = 15620,
        EVENT_SHOOTING     = 1,
        NPC_POISON_SPITTER = 35896,
    };

    EventMap events;

    void InitializeAI() override
    {
        me->setActive(true);
        events.ScheduleEvent(EVENT_SHOOTING, 2 * IN_MILLISECONDS);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
    {
        if (attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
        {
            if (me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
            {
                damage = 0;
                me->getThreatManager().addThreat(attacker, 0.f);
            }
        }
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (events.ExecuteEvent() == EVENT_SHOOTING)
        {
            std::list<Creature*> spitters;
            me->GetCreatureListWithEntryInGrid(spitters, NPC_POISON_SPITTER, 30.0f);

            if (!spitters.empty())
            {
                Trinity::Containers::RandomResizeList(spitters, 1);

                for (auto creature : spitters)
                    me->CastSpell(creature, SPELL_SHOOTING, false);
            }

            events.ScheduleEvent(EVENT_SHOOTING, 2 * IN_MILLISECONDS);
        }
    }
};

class npc_lost_isles_kilag_gorefang_qww: public CreatureScript
{
    public:
        npc_lost_isles_kilag_gorefang_qww() : CreatureScript("npc_lost_isles_kilag_gorefang_qww") {}

        enum
        {
            TALK_QA            = 0,
            TALK_QC            = 1,

            SPELL_WEED_WHACKER = 68212,
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if(quest->GetQuestId() == QUEST_WEED_WHACKER)
                if(creature->IsAIEnabled())
                    creature->AI()->Talk(TALK_QA, player->GetGUID(), true);

            player->SaveToDB();
            return true;
        }

        bool OnQuestComplete(Player* player, Creature* creature, Quest const* quest) override
        {
            if(quest->GetQuestId() == QUEST_WEED_WHACKER)
            {
                player->RemoveAura(SPELL_WEED_WHACKER);

                if(creature->IsAIEnabled())
                    creature->AI()->Talk(TALK_QC, player->GetGUID(), true);
            }

            player->SaveToDB();
            return true;
        }

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_lost_isles_orc_shooter_qwwAI(creature);
        }
};

class npc_lost_isles_orc_scout_qww : public CreatureScript
{
    public:
        npc_lost_isles_orc_scout_qww() : CreatureScript("npc_lost_isles_orc_scout_qww") {}

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_lost_isles_orc_shooter_qwwAI(creature);
        }
};

class npc_lost_isles_poison_spitter_qww : public CreatureScript
{
    public:
        npc_lost_isles_poison_spitter_qww() : CreatureScript("npc_lost_isles_poison_spitter_qww") {}

        enum
        {
            SPELL_POISON      = 68207,
            SPELL_NATURE      = 68208,
            SPELL_FROST       = 68209,
            SPELL_SHOOTING    = 15620,

            NPC_POISON_SPITTER = 35896
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            void InitializeAI() override
            {
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IN_COMBAT | UNIT_FLAG_DISABLE_MOVE);
            }

            void SpellHit(Unit* caster, const SpellInfo* spell) override
            {
                if(spell->Id == SPELL_SHOOTING)
                {
                    if(!me->HasUnitState(UNIT_STATE_CASTING))
                    {
                        switch(urand(0, 2))
                        {
                            case 0:
                                me->CastSpell(caster, SPELL_POISON, false);
                                break;
                            case 1:
                                me->CastSpell(caster, SPELL_NATURE, false);
                                break;
                            case 2:
                                me->CastSpell(caster, SPELL_FROST, false);
                                break;
                        }
                    }
                }
            }
        };
};

class npc_lost_isles_ww_channel_bunny : public CreatureScript
{
    public:
        npc_lost_isles_ww_channel_bunny() : CreatureScript("npc_lost_isles_ww_channel_bunny") {}

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        enum eSpells
        {
            SPELL_RIDE    = 68217,
            SPELL_CHANNEL = 68214
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            void IsSummonedBy(Unit* summoner) override
            {
                me->CastSpell(summoner, SPELL_RIDE, false);
                me->CastSpell(summoner, SPELL_CHANNEL, false);
            }
        };
};

class npc_lost_isles_stangle_vine_qww : public CreatureScript
{
    public:
        npc_lost_isles_stangle_vine_qww() : CreatureScript("npc_lost_isles_stangle_vine_qww") {}

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        enum eTalks
        {
            TALK_RANDOM  = 0,
            NPC_ORC_SCOUT = 36042
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            void InitializeAI() override
            {
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IN_COMBAT | UNIT_FLAG_DISABLE_MOVE);
            }

            void PassengerBoarded(Unit* who, int8 seatId, bool apply)
            {
                if(!apply)
                {
                    if(Creature* creature = who->ToCreature())
                    {
                        if (creature->GetEntry() == NPC_ORC_SCOUT)
                        {
                            creature->DespawnOrUnsummon(3 * IN_MILLISECONDS);

                            if (creature->IsAIEnabled())
                                creature->AI()->Talk(TALK_RANDOM, me->GetGUID());
                        }
                    }
                }
            }
        };
};

class spell_lost_isles_weed_whacker_qww : public SpellScriptLoader
{
    public:
        spell_lost_isles_weed_whacker_qww() : SpellScriptLoader("spell_lost_isles_weed_whacker_qww") { }

        enum
        {
            SPELL_WEED_WHACKER_EFFECT = 68212,
            SPELL_SUMMON_BUNNY        = 68216,
		    SPELL_DESPAWN_BUNNY       = 68215 
        };

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleDummyLaunch(SpellEffIndex effIndex)
            {
		        PreventHitDefaultEffect(effIndex);
			
                if (Unit* caster = GetCaster())
                {
                    if (!caster->HasAura(SPELL_WEED_WHACKER_EFFECT))
                    {
                        caster->CastSpell((Unit*)NULL, SPELL_WEED_WHACKER_EFFECT, false);
                        caster->CastSpell(caster, SPELL_SUMMON_BUNNY, false);
                    }
                    else
                    {
                        caster->CastSpell((Unit*)NULL, SPELL_DESPAWN_BUNNY, false);
                        caster->RemoveAura(SPELL_WEED_WHACKER_EFFECT);
                    }
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleDummyLaunch, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class SummonerCheck
{
    public:
        SummonerCheck(Unit* caster)
            : m_caster(caster)
        { }

        bool operator()(WorldObject* object)
        {
            if (Creature* creature = object->ToCreature())
                return !(creature->IsSummon() && creature->ToTempSummon()->GetSummonerGUID() == m_caster->GetGUID());

            return true;
        }

    private:
        Unit* m_caster;
};

class spell_lost_isles_despawn_bunny_qww : public SpellScriptLoader
{
    public:
        spell_lost_isles_despawn_bunny_qww() : SpellScriptLoader("spell_lost_isles_despawn_bunny_qww") { }

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Creature* target = GetHitCreature())
                    target->DespawnOrUnsummon();
            }

            void FilterTargets(WorldObjectList& targets)
            {
                if(Unit* caster = GetCaster())
                    targets.remove_if(SummonerCheck(caster));
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class npc_lost_isles_aggra_qbta : public CreatureScript
{
public:
    npc_lost_isles_aggra_qbta() : CreatureScript("npc_lost_isles_aggra_qbta") {}

    enum
    {
        TALK_QA                = 0,
        TALK_QA2               = 1,
    };

    bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
    {
        switch(quest->GetQuestId())
        {
            case QUEST_VICIOUS_VALE:
                {
                    if (creature->IsAIEnabled())
                        creature->AI()->Talk(TALK_QA, player->GetGUID(), true);
                }
                break;
            case QUEST_FORWARD_MOVEMENT:
                {
                    if (creature->IsAIEnabled())
                        creature->AI()->Talk(TALK_QA2, player->GetGUID(), true);

                    player->RemoveAura(SPELL_PHASE_01);
                    player->CastSpell(player, SPELL_PHASE_02, false);
                    player->SaveToDB();
                }
               break;
        }

        return true;
    }
};

class npc_lost_isles_kilag_gorefang_qii: public CreatureScript
{
    public:
        npc_lost_isles_kilag_gorefang_qii() : CreatureScript("npc_lost_isles_kilag_gorefang_qii") {}

        enum
        {
            TALK_QA                   = 0,
            TALK_QA2                  = 1,

            SPELL_QII_ACCEPT           = 68344,
            SPELL_QII_DESPAWN_SCOUT    = 68337,
            SPELL_INFRARED_HEAT_FOCALS = 69303,
            SPELL_ORC_SCOUT            = 68338,
            SPELL_TO_THE_CLIFFS_QA     = 68973,
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            switch(quest->GetQuestId())
            {
                case QUEST_INFRARED_INFRADEAD:
                    {
                        if (creature->IsAIEnabled())
                            creature->AI()->Talk(TALK_QA, player->GetGUID(), true);

                        player->CastSpell(player, SPELL_QII_ACCEPT, false);
                    }
                    break;
                case QUEST_TO_THE_CLIFFS:
                    {
                        if (creature->IsAIEnabled())
                            creature->AI()->Talk(TALK_QA2, player->GetGUID(), true);

                        player->RemoveAura(SPELL_PHASE_02);
                        player->CastSpell(player, SPELL_PHASE_03, false);
                        player->CastSpell(player, SPELL_TO_THE_CLIFFS_QA, false);
                    }
                    break;
            }

            player->SaveToDB();
            return true;
        }

        bool OnQuestComplete(Player* player, Creature* creature, Quest const* quest) override
        {
            if(quest->GetQuestId() == QUEST_INFRARED_INFRADEAD)
            {
                player->RemoveAura(SPELL_INFRARED_HEAT_FOCALS);
                player->RemoveAura(SPELL_ORC_SCOUT);
                player->CastSpell(player, SPELL_QII_DESPAWN_SCOUT, false);
            }

            player->SaveToDB();
            return true;
        }
};

class spell_lost_isles_despawn_orc_scout_qii : public SpellScriptLoader
{
    public:
        spell_lost_isles_despawn_orc_scout_qii() : SpellScriptLoader("spell_lost_isles_despawn_orc_scout_qii") { }

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Creature* target = GetHitCreature())
                    target->DespawnOrUnsummon();
            }

            void FilterTargets(WorldObjectList& targets)
            {
                if(Unit* caster = GetCaster())
                    targets.remove_if(SummonerCheck(caster));
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class npc_lost_isles_orc_scout_qii : public CreatureScript
{
    public:
        npc_lost_isles_orc_scout_qii() : CreatureScript("npc_lost_isles_orc_scout_qii") {}

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            TALK_SUMMONED        = 0,

            SPELL_BATTLE_SHOUT   = 69305,
            SPELL_REND           = 11977,
            SPELL_HEROC_STRIKE   = 25710,
            SPELL_THUNDERCLAP    = 8078,
            SPELL_ORC_SCOUT      = 68338,

            EVENT_BATTLE_SHOUT   = 1,
            EVENT_REND           = 2,
            EVENT_HEROIC_STRIKE  = 3,
            EVENT_THUNDERCLAP    = 4
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void IsSummonedBy(Unit* summoner) override
            {
                Talk(TALK_SUMMONED, summoner->GetGUID(), true);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_BATTLE_SHOUT, 3 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_REND, urand(5, 7) * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_HEROIC_STRIKE, urand(8, 10) * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_THUNDERCLAP, urand(11, 13) * IN_MILLISECONDS);
            }

            void JustDied(Unit* /*killer*/) override
            {
                if(Unit* owner = me->ToTempSummon()->GetOwner())
                    owner->RemoveAura(SPELL_ORC_SCOUT);

                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                if(!UpdateVictim() || me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                events.Update(diff);

                if(uint32 eventId = events.ExecuteEvent())
                {
                    switch(eventId)
                    {
                        case EVENT_BATTLE_SHOUT:
                            me->CastSpell((Unit*)NULL, SPELL_BATTLE_SHOUT, false);
                            events.ScheduleEvent(EVENT_BATTLE_SHOUT, 20 * IN_MILLISECONDS);
                            break;
                        case EVENT_REND:
                            me->CastSpell((Unit*)NULL, SPELL_REND, false);
                            events.ScheduleEvent(EVENT_REND, urand(5, 7) * IN_MILLISECONDS);
                            break;
                        case EVENT_HEROIC_STRIKE:
                            me->CastSpell((Unit*)NULL, SPELL_HEROC_STRIKE, false);
                            events.ScheduleEvent(EVENT_HEROIC_STRIKE, urand(8, 10) * IN_MILLISECONDS);
                            break;
                        case EVENT_THUNDERCLAP:
                            me->CastSpell((Unit*)NULL, SPELL_THUNDERCLAP, false);
                            events.ScheduleEvent(EVENT_THUNDERCLAP, urand(11, 13) * IN_MILLISECONDS);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_lost_isles_si_assasin_qii : public CreatureScript
{
    public:
        npc_lost_isles_si_assasin_qii() : CreatureScript("npc_lost_isles_si_assasin_qii") {}

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            SPELL_SINISTER_STRIKE = 14873,
            SPELL_INVISIBLE_AURA  = 68322,
            SPELL_HEAT_SIGNATURE  = 76354,

            EVENT_SINISTER_STRIKE = 1
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            EventMap events;

            void InitializeAI() override
            {
                me->CastSpell((Unit*)NULL, SPELL_INVISIBLE_AURA, false);
                me->CastSpell((Unit*)NULL, SPELL_HEAT_SIGNATURE, false);
            }

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* who) override
            {
                events.ScheduleEvent(EVENT_SINISTER_STRIKE, 3 * IN_MILLISECONDS);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                if(!UpdateVictim())
                    return;

                events.Update(diff);

                if(events.ExecuteEvent() == EVENT_SINISTER_STRIKE)
                {
                    me->CastSpell((Unit*)NULL, SPELL_SINISTER_STRIKE, false);
                    events.ScheduleEvent(EVENT_SINISTER_STRIKE, urand(3, 7) * IN_MILLISECONDS);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_lost_isles_bastia_qttc : public CreatureScript
{
    public:
        npc_lost_isles_bastia_qttc() : CreatureScript("npc_lost_isles_bastia_qttc") {}

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) {}

            enum
            {
                ACTION_JUMP         = 2,

                SPELL_RIDING_BASTIA = 68974
            };

            void IsSummonedBy(Unit* summoner) override
            {
                summoner->CastSpell(me, SPELL_RIDING_BASTIA, false);
                me->GetMotionMaster()->MoveSplinePath(1, false, true, 14.0f);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_JUMP), me->m_Events.CalculateTime(me->GetSplineDuration()));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_JUMP)
                {
                    me->GetMotionMaster()->MoveJump(1079.635f, 3239.743f, 81.517f, 15.0f, 17.0f);
                    me->DespawnOrUnsummon(me->GetSplineDuration() + 500);
                }
            }
        };
};

class AggroEvent : public BasicEvent
{
    public:
        AggroEvent(Creature* creature)
            : _creature(creature)
        { }

    private:
        bool Execute(uint64 /*time*/, uint32 /*diff*/)
        {
            if (!_creature->IsInCombat())
                _creature->CastCustomSpell(43263, SPELLVALUE_MAX_TARGETS, 1);

            return true;
        }

        Creature* _creature;
};

class npc_lost_isles_generic_qgttg : public CreatureScript
{
    public:
        npc_lost_isles_generic_qgttg() : CreatureScript("npc_lost_isles_generic_qgttg") {}

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            void Reset()
            {
                me->m_Events.AddEvent(new AggroEvent(me), me->m_Events.CalculateTime(500));
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
                {
                    if (me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
                    {
                        damage = 0;
                        me->getThreatManager().addThreat(attacker, 0.f);
                    }
                }
                else if (Unit* victim = me->GetVictim())
                {
                    if (victim->GetTypeId() == TYPEID_UNIT)
                    {
                        me->getThreatManager().resetAllAggro();
                        me->getThreatManager().addThreat(attacker, std::numeric_limits<float>::max());
                        AttackStart(attacker);
                    }
                }
            }
        };
};

class npc_lost_isles_gyrochoppa_pilot_qgttg : public CreatureScript
{
    public:
        npc_lost_isles_gyrochoppa_pilot_qgttg() : CreatureScript("npc_lost_isles_gyrochoppa_pilot_qgttg") {}

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            enum
            {
                TALK_AGGRO = 0
            };

            void Reset() override
            {
                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_USE_STANDING);
            }

            void EnterCombat(Unit* who) override
            {
                Talk(TALK_AGGRO, who->GetGUID());
                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
            }
        };
};

class npc_lost_isles_gyrochoppa_questgiver_qpc: public CreatureScript
{
    public:
        npc_lost_isles_gyrochoppa_questgiver_qpc() : CreatureScript("npc_lost_isles_gyrochoppa_questgiver_qpc") {}

        enum
        {
            SPELL_PRECIOUS_CARGO_AGGRO = 68386,
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if(quest->GetQuestId() == QUEST_PRECIOUS_CARGO)
                player->CastSpell(player, SPELL_PRECIOUS_CARGO_AGGRO, false);

            return true;
        }
};

class npc_lost_isles_gyrochoppa_vehicle_qpc : public CreatureScript
{
    public:
        npc_lost_isles_gyrochoppa_vehicle_qpc() : CreatureScript("npc_lost_isles_gyrochoppa_vehicle_qpc") {}

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) {}

            enum
            {
                SPELL_PRECIOUS_CARGO_AGGRO = 68386,
                SPELL_RIDE_GYROCHOPPA      = 68387,
                SPELL_EXPLOSION            = 69081,
                SPELL_EJECT_PASSENGERS     = 68576,

                ACTION_DONE                = 1
            };

            void IsSummonedBy(Unit* summoner) override
            {
                summoner->CastSpell(me, SPELL_RIDE_GYROCHOPPA, false);
                me->GetMotionMaster()->MoveSplinePath(1, true, true, 24.0f);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DONE), me->m_Events.CalculateTime(me->GetSplineDuration()));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_DONE)
                {
                    me->CastSpell(me, SPELL_EJECT_PASSENGERS, true);

                    if (Unit* summoner = me->ToTempSummon()->GetOwner())
                        summoner->CastSpell(summoner, SPELL_EXPLOSION, false);

                    me->DespawnOrUnsummon();
                }
            }
        };
};

class npc_lost_isles_arcane_wizard_qpc : public CreatureScript
{
    public:
        npc_lost_isles_arcane_wizard_qpc() : CreatureScript("npc_lost_isles_arcane_wizard_qpc") {}

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            SPELL_ARCANE_CHANNELING = 54219,
            SPELL_FIREBALL          = 9053,

            EVENT_FIREBALL          = 1,

            NPC_THRALL_CREDIT       = 36145,

            GO_ARCANE_CAGE          = 195704,
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            EventMap events;

            void Reset() override
            {
                events.Reset();
                me->CastSpell((Unit*)NULL, SPELL_ARCANE_CHANNELING, false);
            }

            void EnterCombat(Unit* who) override
            {
                if(me->HasAura(SPELL_ARCANE_CHANNELING))
                    me->RemoveAura(SPELL_ARCANE_CHANNELING);

                events.ScheduleEvent(EVENT_FIREBALL, 2 * IN_MILLISECONDS);
            }

            void JustDied(Unit* killer) override
            {
                events.Reset();

                if(GameObject* cage = me->FindNearestGameObject(GO_ARCANE_CAGE, 50.0f))
                    if(cage->GetGoState() == GO_STATE_READY)
                        cage->UseDoorOrButton();

                if(killer->GetTypeId() == TYPEID_PLAYER)
                    if(killer->ToPlayer()->GetQuestStatus(QUEST_PRECIOUS_CARGO) == QUEST_STATUS_INCOMPLETE)
                        killer->ToPlayer()->KilledMonsterCredit(NPC_THRALL_CREDIT);
            }

            void UpdateAI(uint32 diff) override
            {
                if(!UpdateVictim())
                    return;

                events.Update(diff);

                if(events.ExecuteEvent() == EVENT_FIREBALL)
                {
                    me->CastSpell((Unit*)NULL, SPELL_FIREBALL, false);
                    events.ScheduleEvent(EVENT_FIREBALL, urand(5, 7) * IN_MILLISECONDS);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_lost_isles_thrall_qmmut : public CreatureScript
{
    public:
        npc_lost_isles_thrall_qmmut() : CreatureScript("npc_lost_isles_thrall_qmmut") {}

        enum
        {
            SPELL_RAIN           = 82651, // HACK!!

            TALk_QA              = 0
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if(quest->GetQuestId() == QUEST_MEET_ME_UP_TOP)
            {
                if(creature->IsAIEnabled())
                    creature->AI()->Talk(TALk_QA, player->GetGUID(), true);

                player->RemoveAura(SPELL_PHASE_03);
                player->CastSpell(player, SPELL_PHASE_04, false);
                player->CastSpell(player, SPELL_RAIN, false);
            }

            return true;
        }
};

class npc_lost_isles_thrall_qwr : public CreatureScript
{
    public:
        npc_lost_isles_thrall_qwr() : CreatureScript("npc_lost_isles_thrall_qwr") {}

        enum
        {
            SPELL_QWR_ACCEPT           = 68408,
            SPELL_LIGHTNING_CHANNELING = 71043,
            SPELL_CHAIN                = 68440,

            TALk_RANDOM                = 0,

            EVENT_RANDOM_TALK          = 1,
            EVENT_CHAIN                = 2
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if(quest->GetQuestId() == QUEST_WERCHIEFS_REVENGE)
                player->CastSpell(player, SPELL_QWR_ACCEPT, false);

            return true;
        }

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_lost_isles_thrall_qwrAI(creature);
        }

        struct npc_lost_isles_thrall_qwrAI : public ScriptedAI
        {
            npc_lost_isles_thrall_qwrAI(Creature* creature) : ScriptedAI(creature) {}

            EventMap events;

            void Reset()
            {
                me->CastSpell((Unit*)NULL, SPELL_LIGHTNING_CHANNELING, false);
                events.Reset();
                events.ScheduleEvent(EVENT_RANDOM_TALK, 14 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_CHAIN, 35 * IN_MILLISECONDS);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if(uint32 eventId = events.ExecuteEvent())
                {
                    switch(eventId)
                    {
                        case EVENT_RANDOM_TALK:
                            Talk(TALk_RANDOM);
                            events.ScheduleEvent(EVENT_RANDOM_TALK, 14 * IN_MILLISECONDS);
                            break;
                        case EVENT_CHAIN:
                            me->CastSpell((Unit*)NULL, SPELL_CHAIN, false);
                            events.ScheduleEvent(EVENT_CHAIN, 35 * IN_MILLISECONDS);
                            break;
                    }
                }
            }
        };
};

class npc_lost_isles_inisible_stalker_qwr : public CreatureScript
{
    public:
        npc_lost_isles_inisible_stalker_qwr() : CreatureScript("npc_lost_isles_inisible_stalker_qwr") {}

        enum
        {
            SPELL_CHAIN = 68441,
            SPELL_FIRE  = 42345,

            EVENT_CHAIN = 1
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            EventMap events;

            void Reset() override
            {
                events.Reset();
                events.ScheduleEvent(EVENT_CHAIN, 35 * IN_MILLISECONDS);
            }

            void UpdateAI(uint32 diff) override // HACK! Need to fix spell_lost_isles_chain, when spell_lost_isles_chain hits stalker, stalker casts spell spell_lost_isles_fire,but chain spells not works with 38 target :(
            {
                events.Update(diff);

                if(events.ExecuteEvent() == EVENT_CHAIN)
                {
                    me->CastSpell((Unit*)NULL, SPELL_CHAIN, false);
                    me->CastSpell((Unit*)NULL, SPELL_FIRE, false);
                    events.ScheduleEvent(EVENT_CHAIN, 14 * IN_MILLISECONDS);
                }
            }
        };
};

enum
{
    ACTION_DONE         = -1,
    ACTION_CYCLIC_PATH  = -2,
};

class npc_lost_isles_cyclone_of_elements_qwr : public CreatureScript
{
    public:
        npc_lost_isles_cyclone_of_elements_qwr() : CreatureScript("npc_lost_isles_cyclone_of_elements_qwr") {}

        enum
        {
            SPELL_RIDE_CYCLONE  = 68436,
            SPELL_RAIN          = 82651, // HACK!!
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) {}

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_DONE:
                        {
                            if(Unit* owner = me->ToTempSummon()->GetOwner())
                                if(owner->HasAura(SPELL_RAIN))
                                    owner->RemoveAura(SPELL_RAIN);

                            me->GetMotionMaster()->MoveSplinePath(3, true, true, 21.5f);
                            me->DespawnOrUnsummon(me->GetSplineDuration());
                        }
                        break;
                    case ACTION_CYCLIC_PATH:
                        me->GetMotionMaster()->MoveSplinePath(1, true, true, 13.0f, true);
                        break;
                }
            }

            void IsSummonedBy(Unit* summoner) override
            {
                summoner->CastSpell(me, SPELL_RIDE_CYCLONE, false);
                me->GetMotionMaster()->MoveSplinePath(2, true, true, 12.0f);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CYCLIC_PATH), me->m_Events.CalculateTime(me->GetSplineDuration() - 250));
            }
        };
};

class spell_lost_isles_cyclone_of_elements_qwr_periodic : public SpellScriptLoader
{
    public:
        spell_lost_isles_cyclone_of_elements_qwr_periodic() : SpellScriptLoader("spell_lost_isles_cyclone_of_elements_qwr_periodic") { }

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

        public:
            aura_script_impl()
                : m_done(false)
            { }

        private:
            bool m_done;

            void HandlePeriodic(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                {
                    if (Player* player = target->ToPlayer())
                    {
                        if (player->GetQuestStatus(QUEST_WERCHIEFS_REVENGE) == QUEST_STATUS_COMPLETE && !m_done)
                        {
                            m_done = true;

                            if (Unit* base = target->GetVehicleBase())
                                if (base->IsAIEnabled())
                                    base->GetAI()->DoAction(ACTION_DONE);
                        }
                        else if (player->GetQuestStatus(QUEST_WERCHIEFS_REVENGE) == QUEST_STATUS_NONE)
                            if (Creature* vehicleBase = target->GetVehicleCreatureBase())
                                vehicleBase->DespawnOrUnsummon();
                    }
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class npc_lost_isles_sassy_hardwrench_quua : public CreatureScript
{
    public:
        npc_lost_isles_sassy_hardwrench_quua() : CreatureScript("npc_lost_isles_sassy_hardwrench_quua") {}

        enum
        {
            SPELL_QA             = 68815,
            TALk_QA               = 0
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if(quest->GetQuestId() == QUEST_UP_UP_AND_AWAY)
            {
                if(creature->IsAIEnabled())
                    creature->AI()->Talk(TALk_QA, player->GetGUID(), true);

                creature->CastSpell((Unit*)NULL, SPELL_QA, false);
            }

            return true;
        }
};

class npc_lost_isles_trade_prince_gallywix_quua : public CreatureScript
{
    public:
        npc_lost_isles_trade_prince_gallywix_quua() : CreatureScript("npc_lost_isles_trade_prince_gallywix_quua") {}

        enum
        {
            TALK_1             = 0,
            TALK_2             = 1,
            TALK_3             = 2,

            EVENT_TALK_2        = 1,
            EVENT_TALK_3        = 2,
            EVENT_AWAY          = 3,
            EVENT_SUUMON        = 4,

            SPELL_SUMMON_ROCKET = 68806
        };

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            EventMap events;

            void IsSummonedBy(Unit* summoner) override
            {
                Talk(TALK_1, summoner->GetGUID());
                events.ScheduleEvent(EVENT_TALK_2, 7.4 * IN_MILLISECONDS);
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if(uint32 eventId = events.ExecuteEvent())
                {
                    switch(eventId)
                    {
                        case EVENT_TALK_2:
                            Talk(TALK_2);
                            events.ScheduleEvent(EVENT_TALK_3, 10.4 * IN_MILLISECONDS);
                            break;
                        case EVENT_TALK_3:
                            Talk(TALK_3);
                            events.ScheduleEvent(EVENT_AWAY, 6.5 * IN_MILLISECONDS);
                            break;
                        case EVENT_AWAY:
                            {
                                Movement::MoveSplineInit init(me);
                                init.MoveTo(870.494f, 2741.229f, 122.870f);
                                init.Launch();

                                events.ScheduleEvent(EVENT_SUUMON, me->GetSplineDuration());
                            }
                            break;
                        case EVENT_SUUMON:
                            me->CastSpell(me, SPELL_SUMMON_ROCKET, false);
                            break;
                    }
                }
            }
        };
};

class npc_lost_isles_sling_rocket_quua : public CreatureScript
{
    public:
        npc_lost_isles_sling_rocket_quua() : CreatureScript("npc_lost_isles_sling_rocket_quua") {}

        CreatureAI * GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* c) : VehicleAI(c) {}

            enum eSpells
            {
                SPELL_EXPLOSION         = 68813,
                SPELL_ROCKET_BLAST      = 66110,
                SPELL_EJECT_PASSENGERS  = 68576,

                ACTION_DONE             = 1,
            };

            void IsSummonedBy(Unit* summoner) override
            {
                me->CastSpell((Unit*)NULL, SPELL_ROCKET_BLAST, false);
                me->GetMotionMaster()->MoveSplinePath(1, true, true, 20.0f);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DONE), me->m_Events.CalculateTime(me->GetSplineDuration()));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_DONE)
                {
                    me->CastSpell(me, SPELL_EJECT_PASSENGERS, true);

                    if (Unit* owner = me->ToTempSummon()->GetOwner())
                    {
                        if (owner->GetTypeId() == TYPEID_PLAYER)
                            owner->CastSpell(owner, SPELL_EXPLOSION, false);
                        else if (owner->ToCreature())
                            owner->ToCreature()->DespawnOrUnsummon();
                    }

                    me->DespawnOrUnsummon();
                }
            }
        };
};

class go_lost_isles_rocket_sling_quua : public GameObjectScript
{
    public:
        go_lost_isles_rocket_sling_quua() : GameObjectScript("go_lost_isles_rocket_sling_quua") { }

        enum
        {
            SPELL_SUMMON_SLING_ROCKET = 68806,
            MENU_ROCKET_SLING         = 14985
        };

        bool OnGossipSelect(Player* player, GameObject* go, uint32 sender, uint32 action) override
        {
            if(action == GOSSIP_ACTION_INFO_DEF + 1)
                player->CastSpell(player, SPELL_SUMMON_SLING_ROCKET, false);

            player->CLOSE_GOSSIP_MENU();
            return true;
        }

        bool OnGossipHello(Player* player, GameObject* go) override
        {
            if((player->GetQuestStatus(QUEST_UP_UP_AND_AWAY) == QUEST_STATUS_INCOMPLETE))
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Up, up & Away!", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

            player->SEND_GOSSIP_MENU(MENU_ROCKET_SLING, go->GetGUID());
            return true;
        }
};

class npc_lost_isles_foreman_dampwick_qitib : public CreatureScript
{
    public:
        npc_lost_isles_foreman_dampwick_qitib() : CreatureScript("npc_lost_isles_foreman_dampwick_qitib") {}

        enum
        {
            SPELL_QA    = 68815,
            TALk_QA     = 0
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if(quest->GetQuestId() == QUEST_ITS_A_TOWN_A_BOX)
                if(creature->IsAIEnabled())
                    creature->AI()->Talk(TALk_QA, player->GetGUID(), true);

            return true;
        }
};

class spell_lost_isles_town_in_a_box_plunger : public SpellScriptLoader
{
    public:
        spell_lost_isles_town_in_a_box_plunger() : SpellScriptLoader("spell_lost_isles_town_in_a_box_plunger") {}

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void HandleAfterCast()
            {
                if (Unit* caster = GetCaster())
                {
                    if (Player* player = caster->ToPlayer())
                    {
                        player->RemoveAura(SPELL_PHASE_04);
                        player->SaveToDB();
                    }
                }
            }

            void Register()
            {
                AfterCast += SpellCastFn(spell_script_impl::HandleAfterCast);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class npc_lost_isles_maxx_avalanche_wild_overlook : public CreatureScript
{
    public:
        npc_lost_isles_maxx_avalanche_wild_overlook() : CreatureScript("npc_lost_isles_maxx_avalanche_wild_overlook") {}

        enum eEvents
        {
            EVENT_AURAS                 = 1,

            SPELL_FLAMETONGUE_WEAPON    = 78273,
            SPELL_LITGHTNING_SHIELD     = 12550
        };

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            EventMap events;

            void InitializeAI() override
            {
                events.ScheduleEvent(EVENT_AURAS, 2 * IN_MILLISECONDS);
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if(events.ExecuteEvent() == EVENT_AURAS)
                {
                    me->CastSpell(me, SPELL_LITGHTNING_SHIELD, false);
                    me->CastSpell(me, SPELL_FLAMETONGUE_WEAPON, false);
                    events.ScheduleEvent(EVENT_AURAS, 600 * IN_MILLISECONDS);
                }
            }
        };
};

class npc_lost_isles_evol_fingers_wild_overlook : public CreatureScript
{
    public:
        npc_lost_isles_evol_fingers_wild_overlook() : CreatureScript("npc_lost_isles_evol_fingers_wild_overlook") {}

        enum eEvents
        {
            EVENT_RANDOM_TALK = 1,
            TALK_RANDOM       = 0
        };

        CreatureAI * GetAI(Creature* creature) const
        {
            return new npc_lost_isles_evol_fingers_wild_overlookAI(creature);
        }

        struct npc_lost_isles_evol_fingers_wild_overlookAI : public ScriptedAI
        {
            npc_lost_isles_evol_fingers_wild_overlookAI(Creature* creature) : ScriptedAI(creature) {}

            EventMap events;

            void InitializeAI() override
            {
                events.ScheduleEvent(EVENT_RANDOM_TALK, 2 * IN_MILLISECONDS);
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if(events.ExecuteEvent() == EVENT_RANDOM_TALK)
                {
                    Talk(TALK_RANDOM);
                    events.ScheduleEvent(EVENT_RANDOM_TALK, 120 * IN_MILLISECONDS);
                }
            }
        };
};

class npc_lost_isles_terraptor_matriarch_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_terraptor_matriarch_lost_isles() : CreatureScript("npc_lost_isles_terraptor_matriarch_lost_isles") {}

        enum
        {
            EVENT_ROAR  = 1,
            EVENT_WOUND = 2,

            SPELL_ROAR  = 36629,
            SPELL_WOUND = 35321
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            EventMap events;

            void InitializeAI() override
            {
                me->setActive(true);
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* who) override
            {
                events.ScheduleEvent(EVENT_ROAR, urand(17, 25) * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_WOUND, urand(12, 20) * IN_MILLISECONDS);
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                if(!UpdateVictim())
                    return;

                events.Update(diff);

                if(uint32 eventId = events.ExecuteEvent())
                {
                    switch(eventId)
                    {
                        case EVENT_ROAR:
                            me->CastSpell((Unit*)NULL, SPELL_ROAR, false);
                            events.ScheduleEvent(EVENT_ROAR, urand(17, 25) * IN_MILLISECONDS);
                            break;
                        case EVENT_WOUND:
                            me->CastSpell((Unit*)NULL, SPELL_WOUND, false);
                            events.ScheduleEvent(EVENT_WOUND, urand(12, 20) * IN_MILLISECONDS);
                            break;
                    }
                }
            }
        };
};

class npc_lost_isles_evol_fingers_town_in_one_box : public CreatureScript
{
    public:
        npc_lost_isles_evol_fingers_town_in_one_box() : CreatureScript("npc_lost_isles_evol_fingers_town_in_one_box") {}

        enum
        {
            SPELL_VOIDWALER     = 5108,
            SPELL_SHADOWN_BOLT  = 73538,
            SPELL_CORRUPTION    = 172,

            EVENT_SHADOW_BOLT   = 1,
            EVENT_CORRUPTION    = 2
        };

        CreatureAI * GetAI(Creature* creature) const
        {
            return new npc_lost_isles_evol_fingers_town_in_one_boxAI(creature);
        }

        struct npc_lost_isles_evol_fingers_town_in_one_boxAI : public ScriptedAI
        {
            npc_lost_isles_evol_fingers_town_in_one_boxAI(Creature* creature) : ScriptedAI(creature) {}

            EventMap events;

            void InitializeAI() override
            {
                me->CastSpell((Unit*)NULL, SPELL_VOIDWALER, false);
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* who) override
            {
                events.ScheduleEvent(EVENT_SHADOW_BOLT, urand(4, 6) * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_CORRUPTION, urand(3, 7) * IN_MILLISECONDS);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if(attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
                {
                    if(me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
                    {
                        damage = 0;
                        me->getThreatManager().addThreat(attacker, 0.f);
                    }
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if(!UpdateVictim())
                    return;

                events.Update(diff);

                if(me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if(uint32 eventId = events.ExecuteEvent())
                {
                    switch(eventId)
                    {
                        case EVENT_SHADOW_BOLT:
                            me->CastSpell(me->GetVictim(), SPELL_SHADOWN_BOLT, false);
                            events.ScheduleEvent(EVENT_SHADOW_BOLT, urand(4, 6) * IN_MILLISECONDS);
                            break;
                        case EVENT_CORRUPTION:
                            me->CastSpell(me->GetVictim(), SPELL_CORRUPTION, false);
                            events.ScheduleEvent(EVENT_CORRUPTION, urand(3, 7) * IN_MILLISECONDS);
                            break;
                    }
                }
            }
        };
};

class npc_lost_isles_foreman_dampwick_qhny : public CreatureScript
{
    public:
        npc_lost_isles_foreman_dampwick_qhny() : CreatureScript("npc_lost_isles_foreman_dampwick_qhny") {}

        enum
        {
            TALk_QA     = 0,
            TALK_QA_2   = 1
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if (creature->IsAIEnabled())
            {
                switch (quest->GetQuestId())
                {
                    case QUEST_HOBART_NEEDS_YOU:
                        creature->AI()->Talk(TALk_QA, player->GetGUID(), true);
                        break;
                    case QUEST_THREE_LITTLE_PYGMIES:
                        creature->AI()->Talk(TALK_QA_2, player->GetGUID(), true);
                        break;
                }
            }

            return true;
        }

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if(attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
                {
                    if(me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
                    {
                        damage = 0;
                        me->getThreatManager().addThreat(attacker, 0.f);
                    }
                }
            }
        };
};

class npc_lost_isles_hobart_grapplehammer_qcc : public CreatureScript
{
    public:
        npc_lost_isles_hobart_grapplehammer_qcc() : CreatureScript("npc_lost_isles_hobart_grapplehammer_qcc") {}

        enum
        {
            TALk_QA             = 0,
            TALK_QA_TBEE        = 1,
            TALk_EGG_EVENT_1    = 2,
            TALK_EGG_EVENT_2    = 3,
            TALK_QA_2           = 4,
            TALK_QA_3           = 5,
            TALK_QA_4           = 6,

            TALK_QC             = 0,

            NPC_BAMM_MEGABOMB   = 38122,
            NPC_BUNNY           = 24021,
            NPC_GREELY          = 38124,

            EVENT_EGG_FOUNTAIN  = 1,
            EVENT_TALK_1        = 2,
            EVENT_TALK_2        = 3,
            EVENT_TALK_3        = 4,
            EVENT_TALK_4        = 5,
            EVENT_CANCEL_EVENT  = 6,

            ACTION_EGG_FOUNTAIN = 1,

            SPELL_EGG_FOUNTAIN = 71608
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if (creature->IsAIEnabled())
            {
                switch (quest->GetQuestId())
                {
                    case QUEST_CLUSTER_CLUCK:
                        creature->AI()->Talk(TALk_QA, player->GetGUID(), true);
                        break;
                    case QUEST_THE_BIGGEST_EGG_EVER:
                        creature->AI()->Talk(TALK_QA_TBEE, player->GetGUID(), true);
                        break;
                    case QUEST_CHILDREN_OF_TURTLE_GOD:
                        creature->AI()->Talk(TALK_QA_2, player->GetGUID(), true);
                        break;
                    case QUEST_VOLCANOTH:
                        creature->AI()->Talk(TALK_QA_3, player->GetGUID(), true);
                        break;
                    case QUEST_ESCAPE_VELOCITY:
                        creature->AI()->Talk(TALK_QA_4, player->GetGUID(), true);
                        break;
                }
            }

            return true;
        }

        bool OnQuestComplete(Player* player, Creature* creature, Quest const* quest) override
        {
            if(quest->GetQuestId() == QUEST_CLUSTER_CLUCK)
                if(Creature* bamm = creature->FindNearestCreature(NPC_BAMM_MEGABOMB, 15.0f))
                    if(bamm->IsAIEnabled())
                        bamm->AI()->Talk(TALK_QC, player->GetGUID(), true);

            return true;
        }

        bool OnQuestReward(Player* /*player*/, Creature* creature, Quest const* quest, uint32 /*item*/) override
        {
            if(quest->GetQuestId() == QUEST_THE_BIGGEST_EGG_EVER)
            {
                if(creature->IsAIEnabled())
                {
                    creature->AI()->Talk(TALk_EGG_EVENT_1);
                    creature->AI()->DoAction(ACTION_EGG_FOUNTAIN);
                }
            }

            return true;
        }

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            EventMap events;

            void DoAction(int32 actionId) override
            {
                if(actionId == ACTION_EGG_FOUNTAIN)
                    events.ScheduleEvent(EVENT_TALK_1, 4 * IN_MILLISECONDS);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if(attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
                {
                    if(me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
                    {
                        damage = 0;
                        me->getThreatManager().addThreat(attacker, 0.f);
                    }
                }
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if(uint32 eventId = events.ExecuteEvent())
                {
                    switch(eventId)
                    {
                        case EVENT_TALK_1:
                            {
                                if (Creature* greely = me->FindNearestCreature(NPC_GREELY, 12.0f))
                                    greely->AI()->Talk(0);

                                events.ScheduleEvent(EVENT_TALK_2, 5 * IN_MILLISECONDS);
                            }
                            break;
                        case EVENT_TALK_2:
                            {
                                if (Creature* greely = me->FindNearestCreature(NPC_GREELY, 12.0f))
                                    greely->AI()->Talk(1);

                                events.ScheduleEvent(EVENT_TALK_3, 6 * IN_MILLISECONDS);
                            }
                            break;
                        case EVENT_TALK_3:
                            {
                                if (Creature* greely = me->FindNearestCreature(NPC_GREELY, 12.0f))
                                    greely->AI()->Talk(2);

                                events.ScheduleEvent(EVENT_EGG_FOUNTAIN, 5 * IN_MILLISECONDS);
                                events.ScheduleEvent(EVENT_TALK_4, 7 * IN_MILLISECONDS);
                            }
                            break;
                        case EVENT_TALK_4:
                           Talk(TALK_EGG_EVENT_2);
                           events.ScheduleEvent(EVENT_CANCEL_EVENT, 7 * IN_MILLISECONDS);
                           break;
                        case EVENT_CANCEL_EVENT:
                           events.CancelEvent(EVENT_EGG_FOUNTAIN);
                           break;
                        case EVENT_EGG_FOUNTAIN:
                            {
                                std::list<Creature*> bunnies;
                                me->GetCreatureListWithEntryInGrid(bunnies, NPC_BUNNY, 30.0f);

                                for (auto creature : bunnies)
                                    creature->CastSpell((Unit*)NULL, SPELL_EGG_FOUNTAIN, false);

                                events.ScheduleEvent(EVENT_EGG_FOUNTAIN, 1 * IN_MILLISECONDS);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_lost_isles_maxx_avalanche_town_in_one_box : public CreatureScript
{
    public:
        npc_lost_isles_maxx_avalanche_town_in_one_box() : CreatureScript("npc_lost_isles_maxx_avalanche_town_in_one_box") {}

        enum
        {
            EVENT_AURAS                 = 1,
            EVENT_LIGHTNING_BOLT        = 2,
            EVENT_FLAME_SHOCK           = 3,

            SPELL_FLAMETONGUE_WEAPON    = 78273,
            SPELL_LITGHTNING_SHIELD     = 12550,
            SPELL_STONE_SKIN_TOTEM      = 78222,
            SPELL_LIGHTNING_BOLT        = 57780,
            SPELL_FLAME_SHOCK           = 15039,
        };

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            EventMap comsmeticEvents;
            EventMap events;

            void Reset() override
            {
                events.Reset();
                comsmeticEvents.ScheduleEvent(EVENT_AURAS, 2 * IN_MILLISECONDS);
            }

            void EnterCombat(Unit* who) override
            {
                comsmeticEvents.Reset();
                events.ScheduleEvent(EVENT_FLAME_SHOCK, urand(6, 8) * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_LIGHTNING_BOLT, urand(6, 8) * IN_MILLISECONDS);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if(attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
                {
                    if(me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
                    {
                        damage = 0;
                        me->getThreatManager().addThreat(attacker, 0.f);
                    }
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
                comsmeticEvents.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                {
                    comsmeticEvents.Update(diff);

                    if (comsmeticEvents.ExecuteEvent() == EVENT_AURAS)
                    {
                        me->CastSpell(me, SPELL_LITGHTNING_SHIELD, false);
                        me->CastSpell(me, SPELL_FLAMETONGUE_WEAPON, false);
                        me->CastSpell((Unit*)NULL, SPELL_STONE_SKIN_TOTEM, false);
                        comsmeticEvents.ScheduleEvent(EVENT_AURAS, 300 * IN_MILLISECONDS);
                    }

                    return;
                }

                events.Update(diff);

                if(uint32 eventId = events.ExecuteEvent())
                {
                    switch(eventId)
                    {
                        case EVENT_FLAME_SHOCK:
                            me->CastSpell(me->GetVictim(), SPELL_FLAME_SHOCK, false);
                            events.ScheduleEvent(EVENT_FLAME_SHOCK, urand(6, 8) * IN_MILLISECONDS);
                            break;
                        case EVENT_LIGHTNING_BOLT:
                            me->CastSpell(me->GetVictim(), SPELL_LIGHTNING_BOLT, false);
                            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, urand(6, 8) * IN_MILLISECONDS);
                            break;
                    }
                }
            }
        };
};

class npc_lost_isles_wild_clucker_qcc : public CreatureScript
{
    public:
        npc_lost_isles_wild_clucker_qcc() : CreatureScript("npc_lost_isles_wild_clucker_qcc") {}

        enum eSpells
        {
            SPELL_REMOTE_CONTROL_FIREWORKS  = 71170,
            SPELL_FIREWORKS_VISUAL          = 74177,

            NPC_CLUSTER_CLUCK_QUEST_CREDIT  = 38117,

            ACTION_FLY                      = 1
        };

        CreatureAI * GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            void SpellHit(Unit* caster, const SpellInfo* spell) override
            {
                if(spell->Id == SPELL_REMOTE_CONTROL_FIREWORKS)
                {
                    if (caster->GetTypeId() == TYPEID_PLAYER && caster->ToPlayer()->GetQuestStatus(QUEST_CLUSTER_CLUCK) == QUEST_STATUS_INCOMPLETE)
                        caster->ToPlayer()->KilledMonsterCredit(NPC_CLUSTER_CLUCK_QUEST_CREDIT);

                    if(me->isMoving())
                        me->StopMoving();

                    me->CastSpell((Unit*)NULL, SPELL_FIREWORKS_VISUAL, false);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FLY), me->m_Events.CalculateTime(2000));
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_FLY)
                {
                    Movement::MoveSplineInit init(me);
                    init.MoveTo(903.623f, 2334.743f, 5.035f);
                    init.SetFly();
                    init.SetVelocity(18.0f);
                    init.Launch();

                    me->DespawnOrUnsummon(me->GetSplineDuration());
                }
            }
        };
};

class npc_lost_isles_bamm_megabomb_qtu : public CreatureScript
{
    public:
        npc_lost_isles_bamm_megabomb_qtu() : CreatureScript("npc_lost_isles_bamm_megabomb_qtu") {}

        enum eQuests
        {
            TALk_QA     = 1,
            SPELL_SHOT  = 71509,
            EVENT_SHOT  = 1
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if(quest->GetQuestId() == QUEST_TRADING_UP)
                if(creature->IsAIEnabled())
                    creature->AI()->Talk(TALk_QA, player->GetGUID(), true);

            return true;
        }

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void EnterCombat(Unit* who) override
            {
                events.ScheduleEvent(EVENT_SHOT, urand(3, 5) * IN_MILLISECONDS);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if(attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
                {
                    if(me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
                    {
                        damage = 0;
                        me->getThreatManager().addThreat(attacker, 0.f);
                    }
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if(!UpdateVictim())
                    return;

                events.Update(diff);

                if(events.ExecuteEvent() == EVENT_SHOT)
                {
                    me->CastSpell(me->GetVictim(), SPELL_SHOT, false);
                    events.ScheduleEvent(EVENT_SHOT, urand(3, 5) * IN_MILLISECONDS);
                }
            }
        };
};

enum
{
    ACTION_RAPTOR_ON_EGG    = -1,
};

class npc_lost_isles_wild_clucker_egg_qtu : public CreatureScript
{
    public:
        npc_lost_isles_wild_clucker_egg_qtu() : CreatureScript("npc_lost_isles_wild_clucker_egg_qtu") {}

        enum eNpc
        {
            NPC_SPINY_RAPTOR = 38187
        };

        CreatureAI * GetAI(Creature* creature) const
        {
            return new npc_lost_isles_wild_clucker_egg_qtuAI(creature);
        }

        struct npc_lost_isles_wild_clucker_egg_qtuAI : public ScriptedAI
        {
            npc_lost_isles_wild_clucker_egg_qtuAI(Creature* c) : ScriptedAI(c) {}

            void IsSummonedBy(Unit* summoner) override
            {
                if(Creature* raptor = me->FindNearestCreature(NPC_SPINY_RAPTOR, 70.0f))
                {
                    if(raptor->IsInCombat())
                    {
                        raptor->CombatStop(true);
                        raptor->DeleteThreatList();
                    }

                    raptor->SetReactState(REACT_PASSIVE);
                    raptor->AttackStop();
                    raptor->GetMotionMaster()->MovePoint(0, *me);
                    raptor->m_Events.AddEvent(new DelayEventDoAction(raptor, ACTION_RAPTOR_ON_EGG), me->m_Events.CalculateTime(raptor->GetSplineDuration()));
                }
            }
        };
};

class npc_lost_isles_spiny_raptor_qtu: public CreatureScript
{
    public:
        npc_lost_isles_spiny_raptor_qtu() : CreatureScript("npc_lost_isles_spiny_raptor_qtu") {}

        enum eSpells
        {
            SPELL_EXPLOSION     = 35309,
            SPELL_SUMMON_EGG    = 66726,
            SPELL_FEIGN_DEATH   = 29266,

            GO_RAPTOR_TRAP      = 201972,

            ACTION_KILL         = 1
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_RAPTOR_ON_EGG:
                         {
                            me->CastSpell((Unit*)NULL, SPELL_EXPLOSION, false);
                            me->CastSpell((Unit*)NULL, SPELL_SUMMON_EGG, false);

                            if(GameObject* trap = me->FindNearestGameObject(GO_RAPTOR_TRAP, 1.0f))
                                if(trap->GetGoState() == GO_STATE_READY)
                                   trap->UseDoorOrButton();

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_KILL), me->m_Events.CalculateTime(0.4 * IN_MILLISECONDS));
                        }
                        break;
                    case ACTION_KILL:
                        me->DespawnOrUnsummon(5 * IN_MILLISECONDS);
                        me->CastSpell((Unit*)NULL, 29266, false);
                        break;
                }
            }
        };
};

class npc_lost_isles_ravenous_lurker_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_ravenous_lurker_lost_isles() : CreatureScript("npc_lost_isles_ravenous_lurker_lost_isles") {}

        enum eEvents
        {
            EVENT_VICIOUS_BITE = 1,
            SPELL_VICIOUS_BITE = 69203
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            EventMap events;

            void InitializeAI() override
            {
                me->setActive(true);
                Reset();
            }

            void Reset() override
            {
                events.Reset();
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void EnterCombat(Unit* who) override
            {
                events.ScheduleEvent(EVENT_VICIOUS_BITE, 5 * IN_MILLISECONDS);
            }

            void UpdateAI(uint32 diff) override
            {
                if(!UpdateVictim())
                    return;

                events.Update(diff);

                if(events.ExecuteEvent() == EVENT_VICIOUS_BITE)
                {
                    me->CastSpell((Unit*)NULL, SPELL_VICIOUS_BITE, false);
                    events.ScheduleEvent(EVENT_VICIOUS_BITE, urand(15, 18) * IN_MILLISECONDS);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_lost_isles_the_hammer_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_the_hammer_lost_isles() : CreatureScript("npc_lost_isles_the_hammer_lost_isles") {}

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            void InitializeAI() override
            {
                me->setActive(true);
            }
        };
};

class npc_lost_isles_megachicken_qbee : public CreatureScript
{
    public:
        npc_lost_isles_megachicken_qbee() : CreatureScript("npc_lost_isles_megachicken_qbee") {}

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            SPELL_BARRAGE_AURA          = 71416,
            SPELL_OVERLOAD              = 71423,
            SPELL_SUMMON_EGG            = 71395,
            SPELL_VISUAL_BUNNY          = 71422,
            SPELL_DEADLY_EGG_BARRAGE    = 71657,

            EVENT_DEADLY_EGG_BARRAGE    = 1,
            ACTION_REMOVE_AURAS         = 2,
        };

        struct creature_script_impl : public npc_escortAI
        {
            creature_script_impl(Creature* creature) : npc_escortAI(creature) {}

            EventMap events;

            void InitializeAI() override
            {
                me->setActive(true);
                Start();
            }

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* who) override
            {
                events.ScheduleEvent(EVENT_DEADLY_EGG_BARRAGE, 5 * IN_MILLISECONDS);
            }

            void JustDied(Unit* killer) override
            {
                events.Reset();
                me->CastSpell(me, SPELL_SUMMON_EGG, false);
                me->CastSpell(me, SPELL_VISUAL_BUNNY, false);
            }

            void WaypointReached(uint32 point) override
            {
                if(roll_chance_i(45))
                {
                    SetEscortPaused(true);
                    me->CastSpell((Unit*)NULL, SPELL_BARRAGE_AURA, false);
                    me->CastSpell((Unit*)NULL, SPELL_OVERLOAD, false);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_CUSTOM_SPELL_02);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REMOVE_AURAS), me->m_Events.CalculateTime(6000));
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_REMOVE_AURAS)
                {
                    me->RemoveAura(SPELL_OVERLOAD);
                    me->RemoveAura(SPELL_BARRAGE_AURA);
                    SetEscortPaused(false);
                }
            }

            void UpdateAI(uint32 diff) override
            {
                npc_escortAI::UpdateAI(diff);

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_DEADLY_EGG_BARRAGE)
                {
                    me->CastSpell((Unit*)NULL, SPELL_DEADLY_EGG_BARRAGE, false);
                    events.ScheduleEvent(EVENT_DEADLY_EGG_BARRAGE, 5 * IN_MILLISECONDS);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class go_lost_isles_mechashark_xsteam_controller_qgisc : public GameObjectScript
{
    public:
        go_lost_isles_mechashark_xsteam_controller_qgisc() : GameObjectScript("go_lost_isles_mechashark_xsteam_controller_qgisc") {}

        enum eSpells
        {
            SPELL_CONTROLLER                  = 71662,
            SPELL_AURA_CONTROLLER             = 71648,
        };

        bool OnGossipHello(Player* player, GameObject* pGO) override
        {
            if (player->GetQuestStatus(QUEST_A_GOBLIN_IN_SHARKS_CLOTHING) == QUEST_STATUS_INCOMPLETE && !player->HasAura(SPELL_AURA_CONTROLLER))
               player->CastSpell(player, SPELL_CONTROLLER, false);

            return false;
        }
};

class npc_lost_isles_mechashark_xteam_qgisc : public CreatureScript
{
    public:
        npc_lost_isles_mechashark_xteam_qgisc() : CreatureScript("npc_lost_isles_mechashark_xteam_qgisc") {}

        enum
        {
            EVENT_LEAVING_COUNTDOWN     = 1,

            SPELL_LEAVING_DIRE_STRAIT   = 71749,
            SPELL_INVOLUNTARY_EXIT      = 71685,

            ACTION_START_COUNTDOWN      = 1,
            ACTION_STOP_COUNTDOWN       = 2
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) {}

            EventMap events;

            void DoAction(int32 actionId) override
            {
                switch(actionId)
                {
                    case ACTION_START_COUNTDOWN:
                        events.ScheduleEvent(EVENT_LEAVING_COUNTDOWN, 15 * IN_MILLISECONDS);
                        me->CastSpell((Unit*)NULL, SPELL_LEAVING_DIRE_STRAIT, false);
                        break;
                    case ACTION_STOP_COUNTDOWN:
                        {
                            events.CancelEvent(EVENT_LEAVING_COUNTDOWN);
                            me->RemoveAura(SPELL_LEAVING_DIRE_STRAIT);

                            if (Unit* owner = me->ToTempSummon()->GetSummoner())
                                owner->RemoveAura(SPELL_LEAVING_DIRE_STRAIT);
                        }
                        break;
                }
            }

            void PassengerBoarded(Unit* who, int8 seatId, bool apply)
            {
                if(!apply)
                {
                    who->CastSpell((Unit*)NULL, SPELL_INVOLUNTARY_EXIT, false);

                    if(who->HasAura(SPELL_LEAVING_DIRE_STRAIT))
                        who->RemoveAura(SPELL_LEAVING_DIRE_STRAIT);
                }
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if(events.ExecuteEvent() == EVENT_LEAVING_COUNTDOWN)
                    me->DespawnOrUnsummon();

                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class spell_lost_isles_mechashark_water_controller_qgisc : public SpellScriptLoader
{
    public:
        spell_lost_isles_mechashark_water_controller_qgisc() : SpellScriptLoader("spell_lost_isles_mechashark_water_controller_qgisc") { }

        enum
        {
            AREA_DIRE_STRAIT      = 4816,

            ACTION_START_COUNTDOWN = 1,
            ACTION_STOP_COUNTDOWN  = 2
        };

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

        public:
            aura_script_impl()
                : m_countdown(false)
            { }

        private:
            bool m_countdown;

            void HandlePeriodic(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* caster = GetCaster())
                {
                    uint16 area = caster->GetAreaId();

                    if (area != AREA_DIRE_STRAIT)
                    {
                        if (!m_countdown)
                        {
                            if (caster->ToCreature())
                            {
                                if (caster->IsAIEnabled())
                                {
                                    m_countdown = true;
                                    caster->GetAI()->DoAction(ACTION_START_COUNTDOWN);
                                }
                            }
                        }
                    }
                    else
                    {
                        if (m_countdown)
                        {
                            if (caster->ToCreature())
                            {
                                if (caster->IsAIEnabled())
                                {
                                    m_countdown = false;
                                    caster->GetAI()->DoAction(ACTION_STOP_COUNTDOWN);
                                }
                            }
                        }
                    }

                    if (!caster->IsInWater())
                        if (caster->ToCreature())
                            caster->ToCreature()->DespawnOrUnsummon();
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class npc_lost_isles_assistant_greely_qgisc : public CreatureScript
{
    public:
        npc_lost_isles_assistant_greely_qgisc() : CreatureScript("npc_lost_isles_assistant_greely_qgisc") {}

        enum eQuests
        {
            TALk_QA   = 3,
            TALK_QA_2 = 4,
            TALK_QA_3 = 5,

            SPELL_DETECT_ISVISIBLITY   = 79549,
            SPELL_SUMMON_ASSISTANT     = 73603,
            SPELL_SUMMON_UNIFORM       = 89164,
            SPELL_ACE_CONTROLLER       = 73633,
            SPELL_IZZY_CONTROLLER      = 73635,
            SPELL_GOBBER_CONTROLLER    = 73637,
            SPELL_ASSISTANT_CONTROLLER = 73616
        };

        bool OnQuestReward(Player* player, Creature* creature, Quest const* quest, uint32 /*item*/) override
        {
            if (quest->GetQuestId() == QUEST_KAJACOLA_GIVES_YOU_IDEAS)
                player->RemoveAura(SPELL_DETECT_ISVISIBLITY);

            player->SaveToDB();
            return true;
        }

        bool OnQuestComplete(Player* player, Creature* creature, Quest const* quest) override
        {
            if (quest->GetQuestId() == QUEST_WILD_MINE_CART_RIDE)
            {
                player->RemoveAura(SPELL_ACE_CONTROLLER);
                player->RemoveAura(SPELL_IZZY_CONTROLLER);
                player->RemoveAura(SPELL_GOBBER_CONTROLLER);
                player->RemoveAura(SPELL_ASSISTANT_CONTROLLER);
            }

            player->SaveToDB();
            return true;
        }

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if (creature->IsAIEnabled())
            {
                switch (quest->GetQuestId())
                {
                    case QUEST_A_GOBLIN_IN_SHARKS_CLOTHING:
                        creature->AI()->Talk(TALk_QA, player->GetGUID(), true);
                        break;
                    case QUEST_ROCKN_POWER:
                        creature->AI()->Talk(TALK_QA_2, player->GetGUID(), true);
                        break;
                    case QUEST_SHREDDER_SHUTTDOWN:
                        creature->AI()->Talk(TALK_QA_3, player->GetGUID(), true);
                        break;
                    case QUEST_THE_SLAVE_PITS:
                        player->CastSpell(player, SPELL_SUMMON_UNIFORM, false);
                        break;
                }
            }

            return true;
        }
};

class npc_lost_isles_megs_dreadshredder_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_megs_dreadshredder_lost_isles() : CreatureScript("npc_lost_isles_megs_dreadshredder_lost_isles") {}

        enum
        {
            TALk_QA   = 0,
            TALK_QA_2 = 1,
            TALK_QA_3 = 2,

            SPELL_QSOE_ACCEPT   = 72001,
		    SPELL_DESPAW_NAGAS  = 72085,
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if (creature->IsAIEnabled())
            {
                switch (quest->GetQuestId())
                {
                    case QUEST_BILGEWATER_CARTEL_REPRESENT:
                        creature->AI()->Talk(TALk_QA, player->GetGUID(), true);
                        break;
                    case QUEST_IRRESISTIBLE_POOL_PONY:
                        creature->AI()->Talk(TALK_QA_2, player->GetGUID(), true);
                        break;
                    case QUEST_SURRENDER_OR_ELSE:
                        player->CastSpell(player, SPELL_QSOE_ACCEPT, false);
                        break;
                    case QUEST_GET_BACK_TO_TOWN:
                        creature->AI()->Talk(TALK_QA_3, player->GetGUID(), true);
                        player->RemoveAura(SPELL_PHASE_05);
                        player->CastSpell(player, SPELL_PHASE_06, false);
                        break;
                }
            }

            player->SaveToDB();
            return true;
        }
	
	    bool OnQuestComplete(Player* player, Creature* creature, Quest const* quest) override
        {
            if (quest->GetQuestId() == QUEST_IRRESISTIBLE_POOL_PONY)
			    player->CastSpell(player, SPELL_DESPAW_NAGAS, false);
		
		    player->SaveToDB();
            return true;
	    }

        CreatureAI * GetAI(Creature* creature) const
        {
            return new npc_lost_isles_megs_dreadshredder_lost_islesAI(creature);
        }

        struct npc_lost_isles_megs_dreadshredder_lost_islesAI : public ScriptedAI
        {
            npc_lost_isles_megs_dreadshredder_lost_islesAI(Creature* c) : ScriptedAI(c) {}

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if(attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
                {
                    if(me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
                    {
                        damage = 0;
                        me->getThreatManager().addThreat(attacker, 0.f);
                    }
                }
            }
        };
};

class npc_lost_isles_brett_mcquid_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_brett_mcquid_lost_isles() : CreatureScript("npc_lost_isles_brett_mcquid_lost_isles") {}

        enum eQuests
        {
            TALk_QA = 0,
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if(quest->GetQuestId() == QUEST_NAGA_HIDE)
                if(creature->IsAIEnabled())
                    creature->AI()->Talk(TALk_QA, player->GetGUID(), true);

            return true;
        }
};

class go_lost_isles_naga_banner_qbcr : public GameObjectScript
{
    public:
        go_lost_isles_naga_banner_qbcr() : GameObjectScript("go_lost_isles_naga_banner_qbcr") {}

        enum eSpells
        {
            SPELL_BILGEWATER_CARTEL_BANNER = 71855
        };

        bool OnGossipHello(Player* player, GameObject* pGO) override
        {
            player->CastSpell(player, SPELL_BILGEWATER_CARTEL_BANNER, false);

            return false;
        }
};

const int32 NagasummonspellsQIPP[1][4] =
{
    { 71919, 71918, 83115, 83116 }
};

class npc_lost_isles_naga_hatchling_qiip : public CreatureScript
{
    public:
        npc_lost_isles_naga_hatchling_qiip() : CreatureScript("npc_lost_isles_naga_hatchling_qiip") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            NPC_QIIP_QUEST_CREDIT = 38413,
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            void OnSpellClick(Unit* clicker, bool& result) override
            {
                if(result)
                {
                    if (Player* player = clicker->ToPlayer())
                    {
                        if (player->GetQuestStatus(QUEST_IRRESISTIBLE_POOL_PONY) == QUEST_STATUS_INCOMPLETE)
                        {
                            for(int8 i = 0; i < irand(1, 4); ++i)
                                clicker->CastSpell(clicker, NagasummonspellsQIPP[0][i], false);

                            me->DespawnOrUnsummon();
                            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                        }
                    }
                }
            }
        };
};

class npc_lost_isles_naga_hatching_summon_qiip : public CreatureScript
{
    public:
        npc_lost_isles_naga_hatching_summon_qiip() : CreatureScript("npc_lost_isles_naga_hatching_summon_qiip") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum eSpells
        {
            SPELL_PROXIMITY_CONTROL = 71917,
            NPC_QIIP_QUEST_CREDIT   = 38413,
        };

        struct creature_script_impl : public FollowerAI
        {
            creature_script_impl(Creature* c) : FollowerAI(c) {}

            void IsSummonedBy(Unit* summoner) override
            {
                if (Player* player = summoner->ToPlayer())
                {
                    if (player->GetQuestStatus(QUEST_IRRESISTIBLE_POOL_PONY) == QUEST_STATUS_INCOMPLETE)
                        summoner->ToPlayer()->KilledMonsterCredit(NPC_QIIP_QUEST_CREDIT);

                    me->CastSpell(me, SPELL_PROXIMITY_CONTROL, false);
                    me->SetSpeed(MOVE_WALK, 1.5f);
                    me->SetSpeed(MOVE_SWIM, 2.0f);

                    SetFollowAngle(frand(M_PI - M_PI / 4, M_PI + M_PI / 4));
                    SetMaxFollowDist(50.f);
                    SetIngoreLeaderGroup(true);
                    StartFollow(player);
                }
            }
        };
};

class spell_lost_isles_despawn_nagas_qipp : public SpellScriptLoader
{
    public:
        spell_lost_isles_despawn_nagas_qipp() : SpellScriptLoader("spell_lost_isles_despawn_nagas_qipp") { }

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Creature* target = GetHitCreature())
                    target->DespawnOrUnsummon();
            }

            void FilterTargets(WorldObjectList& targets)
            {
                if(Unit* caster = GetCaster())
                    targets.remove_if(SummonerCheck(caster));
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class npc_lost_isles_ace_qsoe : public CreatureScript
{
    public:
        npc_lost_isles_ace_qsoe() : CreatureScript("npc_lost_isles_ace_qsoe") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new npc_lost_isles_ace_qsoeAI(creature);
        }

        enum eSpells
        {
            SPELL_SUMMON_NAGAS  = 72073,
            SPELL_GOBLIN_BANNER = 72077,

            TALK_1 = 0,
            TALK_2 = 1,
            TALK_3 = 2,
            TALK_4 = 3,

            EVENT_MOVE            = 1,
            EVENT_MOVE_DONE       = 2,
            EVENT_SUMMON_FACELESS = 3,
            EVENT_DESPAWN         = 4,

            NPC_FACELESS_OF_THE_DEEP = 38448,
            NPC_VOID_ZONE            = 38450
        };

        struct npc_lost_isles_ace_qsoeAI : public ScriptedAI
        {
            npc_lost_isles_ace_qsoeAI(Creature* c) : ScriptedAI(c), summons(me) {}

            EventMap events;
            SummonList summons;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void IsSummonedBy(Unit* summoner) override
            {
                me->SetCustomVisibility(CUSTOM_VISIBILITY_SEER | CUSTOM_VISIBILITY_CREATURE, summoner->GetGUID());
                me->CastSpell((Unit*)NULL, SPELL_SUMMON_NAGAS, false);
                me->CastSpell(me, SPELL_GOBLIN_BANNER, false);
                Talk(TALK_1, summoner->GetGUID());
                events.ScheduleEvent(EVENT_MOVE, 6 * IN_MILLISECONDS);
            }

            void JustSummoned(Creature* summon)
            {
                summons.Summon(summon);
			    me->SetCustomVisibility(CUSTOM_VISIBILITY_SEER | CUSTOM_VISIBILITY_CREATURE, me->ToTempSummon()->GetSummonerGUID());
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if(uint32 eventId = events.ExecuteEvent())
                {
                    switch(eventId)
                    {
                        case EVENT_MOVE:
                            {
                                Talk(TALK_2, me->ToTempSummon()->GetSummonerGUID(), true);
                                me->GetMotionMaster()->MoveSplinePath(1, false, true, 5.0f);
                                events.ScheduleEvent(EVENT_MOVE_DONE, me->GetSplineDuration());
                            }
                            break;
                        case EVENT_DESPAWN:
                            {
                                Talk(TALK_4, me->ToTempSummon()->GetSummonerGUID());
                                Movement::MoveSplineInit init(me);
                                init.MoveTo(251.278f, 1946.903f, -0.596f);
                                init.SetVelocity(6.0f);
                                init.Launch();
                                me->DespawnOrUnsummon(me->GetSplineDuration());
                            }
                            break;
                        case EVENT_MOVE_DONE:
                            Talk(TALK_3, me->ToTempSummon()->GetSummonerGUID());
                            events.ScheduleEvent(EVENT_SUMMON_FACELESS, 1 * IN_MILLISECONDS);
                            break;
                        case EVENT_SUMMON_FACELESS:
                            {
                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    summoner->SummonCreature(NPC_FACELESS_OF_THE_DEEP, 132.3455f, 1938.528f, -2.433363f);

                                events.ScheduleEvent(EVENT_DESPAWN, 9 * IN_MILLISECONDS);
                            }
                            break;
                    }
                }
            }
    };
};

class npc_lost_isles_faceless_of_darkness_qsoe : public CreatureScript
{
    public:
        npc_lost_isles_faceless_of_darkness_qsoe() : CreatureScript("npc_lost_isles_faceless_of_darkness_qsoe") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            SPELL_ABSORPTION_SHIELD = 72055,
            SPELL_BEAM_EFFECT       = 72076,
            SPELL_FREEZE_ANIM       = 72126,
            SPELL_KILL_CREDIT       = 72035,
            SPELL_SHADOW_CRASH      = 75903,

            TALK_1                  = 0,
            TALK_2                  = 1,
            TALK_3                  = 2,
            TALK_AGGRO              = 3,

            EVENT_BEAM              = 1,
            EVENT_JUMP              = 2,
            EVENT_TALK_2            = 3,
            EVENT_TALK_3            = 4,
            EVENT_SHADOW_CRASH      = 5,

            NPC_VOID_ZONE           = 38450,
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            EventMap events;
            EventMap comsmeticEvents;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void IsSummonedBy(Unit* summoner) override
            {
			    me->SetCustomVisibility(CUSTOM_VISIBILITY_SEER | CUSTOM_VISIBILITY_CREATURE, summoner->GetGUID());
                me->SetReactState(REACT_PASSIVE);
                me->SummonCreature(NPC_VOID_ZONE, 131.5642f, 1938.316f, 8.622858f, me->GetOrientation(), TEMPSUMMON_TIMED_DESPAWN, 14 * IN_MILLISECONDS);
                me->CastSpell(me, SPELL_ABSORPTION_SHIELD, false);
                me->CastSpell(me, SPELL_FREEZE_ANIM, false);
                Talk(TALK_1, summoner->GetGUID());

                Movement::MoveSplineInit init(me);
                init.MoveTo(132.3455f, 1938.528f, 17.56664f);
                init.SetVelocity(2.0f);
                init.Launch();

                comsmeticEvents.ScheduleEvent(EVENT_BEAM, 1 * IN_MILLISECONDS);
                comsmeticEvents.ScheduleEvent(EVENT_JUMP, 14 * IN_MILLISECONDS);
                comsmeticEvents.ScheduleEvent(EVENT_TALK_2, 6 * IN_MILLISECONDS);
            }

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* who) override
            {
                Talk(TALK_AGGRO, me->ToTempSummon()->GetSummonerGUID(), true);
                events.ScheduleEvent(EVENT_SHADOW_CRASH, 6 * IN_MILLISECONDS);
            }

            void JustDied(Unit* killer) override
            {
                if (Player* player = ObjectAccessor::GetPlayer(*me, me->ToTempSummon()->GetSummonerGUID()))
                    if(player->GetQuestStatus(QUEST_SURRENDER_OR_ELSE) == QUEST_STATUS_INCOMPLETE)
                        player->CastSpell(killer, SPELL_KILL_CREDIT, false);
            }

            void UpdateAI(uint32 diff) override
            {
                if(!UpdateVictim())
                {
                    comsmeticEvents.Update(diff);

                    if(uint32 eventId = comsmeticEvents.ExecuteEvent())
                    {
                        switch(eventId)
                        {
                            case EVENT_BEAM:
                                me->CastSpell(me, SPELL_BEAM_EFFECT, false);
                                comsmeticEvents.ScheduleEvent(EVENT_BEAM, 0.2 * IN_MILLISECONDS);
                                break;
                            case EVENT_JUMP:
                                me->SetReactState(REACT_AGGRESSIVE);
								me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_NON_ATTACKABLE);
                                me->GetMotionMaster()->MoveJump(169.4754f, 1940.462f, 4.841922f, 15.0f, 20.0f);
                                me->RemoveAura(SPELL_FREEZE_ANIM);
                                comsmeticEvents.CancelEvent(EVENT_BEAM);
                                break;
                            case EVENT_TALK_2:
                                Talk(TALK_2, me->ToTempSummon()->GetSummonerGUID(), true);
                                comsmeticEvents.ScheduleEvent(EVENT_TALK_3, 7 * IN_MILLISECONDS);
                                break;
                            case EVENT_TALK_3:
                                Talk(TALK_3, me->ToTempSummon()->GetSummonerGUID(), true);
                                break;
                        }
                    }

                    return;
                }

                events.Update(diff);

                if(events.ExecuteEvent() == EVENT_SHADOW_CRASH)
                {
                    me->CastSpell((Unit*)NULL, SPELL_SHADOW_CRASH, false);
                    events.ScheduleEvent(EVENT_SHADOW_CRASH, urand(5, 8) * IN_MILLISECONDS);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_lost_isles_vashjelan_siren_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_vashjelan_siren_lost_isles() : CreatureScript("npc_lost_isles_vashjelan_siren_lost_isles") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            SPELL_WATER_COSMETIC = 71802,

            EVENT_WATER_COSMETIC = 1
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            EventMap events;

            void InitializeAI() override
            {
                events.ScheduleEvent(EVENT_WATER_COSMETIC, 1 * IN_MILLISECONDS);
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if(events.ExecuteEvent() == EVENT_WATER_COSMETIC)
                {
                    me->CastSpell((Unit*)NULL, SPELL_WATER_COSMETIC, false);
                    events.ScheduleEvent(EVENT_WATER_COSMETIC, urand(4, 6) * IN_MILLISECONDS);
                }

                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_lost_isles_izzy_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_izzy_lost_isles() : CreatureScript("npc_lost_isles_izzy_lost_isles") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            EVENT_SUMMON_PYGMY_WARRIOR      = 1,

            NPC_OOMLOT_WARRIOR              = 38531,
            NPC_MORALE_BOOST_QUEST_CREDIT   = 38647,

            SPELL_PYGMY_HELMET              = 66987,
            SPELL_KAJA_COLA_ZERO_ONE        = 73583,
            SPELL_IZZY_FREED                = 73613,
            SPELL_DETECT_IZZY               = 73595,

            TALK_QA                         = 0,
            TALK_QA2                        = 1
        };

        bool OnQuestComplete(Player* player, Creature* creature, Quest const* quest) override
        {
            player->RemoveAura(SPELL_PYGMY_HELMET);
            player->SaveToDB();
            return true;
        }

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if (creature->IsAIEnabled())
            {
                switch (quest->GetQuestId())
                {
                    case QUEST_FREE_THE_CAPTIVES:
                        creature->AI()->Talk(TALK_QA, player->GetGUID(), true);
                        break;
                    case QUEST_OOMLOT_DEALT_WITH:
                        creature->AI()->Talk(TALK_QA2, player->GetGUID(), true);
                        player->RemoveAura(SPELL_PHASE_06);
                        player->CastSpell(player, SPELL_PHASE_07, false);
                        break;
                }
            }

            player->SaveToDB();
            return true;
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            EventMap events;

            void InitializeAI() override
            {
                me->setActive(true);

                if(me->GetPhaseMask() == 4096)
                    events.ScheduleEvent(EVENT_SUMMON_PYGMY_WARRIOR, 1 * IN_MILLISECONDS);
            }

            void SpellHit(Unit* caster, const SpellInfo* spell) override
            {
                if (spell->Id == SPELL_KAJA_COLA_ZERO_ONE)
                {
                    if (Player* player = caster->ToPlayer())
                    {
                        if (player->GetQuestStatus(QUEST_MORALE_BOOST) == QUEST_STATUS_INCOMPLETE)
                        {
                            caster->ToPlayer()->KilledMonsterCredit(NPC_MORALE_BOOST_QUEST_CREDIT);
                            caster->CastSpell(caster, SPELL_IZZY_FREED, false);
                            caster->RemoveAura(SPELL_DETECT_IZZY);
                        }
                    }
                }
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if(events.ExecuteEvent() == EVENT_SUMMON_PYGMY_WARRIOR)
                {
                    me->SummonCreature(NPC_OOMLOT_WARRIOR, 778.994f, 1940.536f, 103.366f, me->GetOrientation(), TEMPSUMMON_TIMED_DESPAWN, 90 * IN_MILLISECONDS);
                    events.ScheduleEvent(EVENT_SUMMON_PYGMY_WARRIOR, 1 * IN_MILLISECONDS);
                }

                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_lost_isles_b_c_eliminator_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_b_c_eliminator_lost_isles() : CreatureScript("npc_lost_isles_b_c_eliminator_lost_isles") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
	
        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* c) : VehicleAI(c) {}

		    void InitializeAI() override
		    {
		        me->AddExtraUnitMovementFlag(MOVEMENTFLAG2_FULL_SPEED_PITCHING);
                me->AddExtraUnitMovementFlag(MOVEMENTFLAG2_ALWAYS_ALLOW_PITCHING);
			    me->SetControlled(true, UNIT_STATE_ROOT);
		    }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if(attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
                {
                    if(me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
                    {
                        damage = 0;
                        me->getThreatManager().addThreat(attacker, 0.f);
                    }
                }
            }
        };
};

class npc_lost_isles_oomlot_warrior_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_oomlot_warrior_lost_isles() : CreatureScript("npc_lost_isles_oomlot_warrior_lost_isles") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new npc_lost_isles_oomlot_warrior_lost_islesAI(creature);
        }

        enum eEvents
        {
            EVENT_MOVE_DONE = 1,
            NPC_UNDER_ATTACK_KILL_CREDIT = 38536,
        };

        struct npc_lost_isles_oomlot_warrior_lost_islesAI : public npc_escortAI
        {
            npc_lost_isles_oomlot_warrior_lost_islesAI(Creature* c) : npc_escortAI(c) {}

            EventMap events;

            void IsSummonedBy(Unit* summoner) override
            {
                me->SetReactState(REACT_DEFENSIVE);
                me->setActive(true);
                Start(true, true);
                SetDespawnAtEnd(false);
            }

            void JustDied(Unit* killer) override
            {
                Player* player = NULL;

                if (killer->GetTypeId() == TYPEID_PLAYER)
                    player = killer->ToPlayer();
                else if (killer->IsVehicle())
                {
                    if (Vehicle* vehicle = killer->GetVehicleKit())
                        if (Unit* passenger = vehicle->GetPassenger(0))
                            player = passenger->ToPlayer();
                }

                if (player && player->GetQuestStatus(QUEST_TOWN_IN_A_BOX_UNDER_ATTACK) == QUEST_STATUS_INCOMPLETE)
                    player->KilledMonsterCredit(NPC_UNDER_ATTACK_KILL_CREDIT);
            }

            void WaypointReached(uint32 point) override
            {
                switch(point)
                {
                    case 7:
                        me->SetReactState(REACT_PASSIVE);
                        break;
                    case 8:
                        events.ScheduleEvent(EVENT_MOVE_DONE, 1 * IN_MILLISECONDS);
                        break;
                }
            }

            void UpdateAI(uint32 diff) override
            {
                npc_escortAI::UpdateAI(diff);

                events.Update(diff);

                if(events.ExecuteEvent() == EVENT_MOVE_DONE)
                {
                    me->SetHomePosition(*me);

                    if(Unit* target = me->SelectNearbyTarget((Unit*)NULL, 50.0f))
                    {
                        me->getThreatManager().addThreat(target, std::numeric_limits<float>::max());
                        AttackStart(target);
                    }
                }

                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_lost_isles_sassy_hardwrench_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_sassy_hardwrench_lost_isles() : CreatureScript("npc_lost_isles_sassy_hardwrench_lost_isles") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            SPELL_SUMMON_BOMBER = 73431,
            SPELL_ROCKET_BOOTS  = 74028,
            SPELL_TELEPORT      = 74029,

            TALK_QA   = 0,
            TALK_QA_2 = 1,
            TALK_QA_3 = 2,
            TALK_QA_4 = 3,
            TALK_QA_5 = 4,

            MENU_UP_TO_THE_SKIES = 11146
        };

        bool OnGossipSelect(Player* player, Creature* /*creature*/, uint32 /*sender*/, uint32 action) override
        {
            player->PlayerTalkClass->ClearMenus();

            if(action == GOSSIP_ACTION_INFO_DEF + 1)
                player->CastSpell(player, SPELL_SUMMON_BOMBER, false);

            if (action == GOSSIP_ACTION_INFO_DEF + 2)
            {
                player->CastSpell(player, SPELL_TELEPORT, false);
                player->SaveToDB();
            }

            player->CLOSE_GOSSIP_MENU();
            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            if(creature->IsQuestGiver())
                player->PrepareQuestMenu(creature->GetGUID());

            if((player->GetQuestStatus(QUEST_THE_PRIDE_OF_KEZAN) == QUEST_STATUS_INCOMPLETE))
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Get me up into the skies, Sassy!", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

            if ((player->GetQuestStatus(QUEST_WARCHIEFS_EMISSARY) == QUEST_STATUS_COMPLETE))
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Sassy, let's set sail for Orgrimmar before the island blows for good!", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);

            player->SEND_GOSSIP_MENU(MENU_UP_TO_THE_SKIES, creature->GetGUID());
            return true;
        }

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if (creature->IsAIEnabled())
            {
                switch (quest->GetQuestId())
                {
                    case QUEST_TOWN_IN_A_BOX_UNDER_ATTACK:
                        creature->AI()->Talk(TALK_QA, player->GetGUID(), true);
                        break;
                    case QUEST_MINE_DISPOSAL_THE_GOBLIN_WAY:
                        creature->AI()->Talk(TALK_QA_2, player->GetGUID(), true);
                        break;
                    case QUEST_WHATS_KIND_OF_NAME_CANDY:
                        creature->AI()->Talk(TALK_QA_3, player->GetGUID(), true);
                        break;
                    case QUEST_FINAL_CONFRONTATION:
                        creature->AI()->Talk(TALK_QA_4, player->GetGUID(), true);
                        break;
                    case QUEST_VICTORY:
                        player->CastSpell(player, SPELL_ROCKET_BOOTS, false);
                        player->CastSpell(player, SPELL_PHASE_10, false);
                        player->RemoveAura(SPELL_PHASE_09);
                        break;
                    case QUEST_WARCHIEF_WANTS_YOU:
                        creature->AI()->Talk(TALK_QA_5, player->GetGUID(), true);
                        break;
                }
            }

            player->SaveToDB();
            return true;
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if(attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
                {
                    if(me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
                    {
                        damage = 0;
                        me->getThreatManager().addThreat(attacker, 0.f);
                    }
                }
            }
        };
};

class npc_lost_isles_town_in_one_box_generic_ai_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_town_in_one_box_generic_ai_lost_isles() : CreatureScript("npc_lost_isles_town_in_one_box_generic_ai_lost_isles") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if(attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
                {
                    if(me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
                    {
                        damage = 0;
                        me->getThreatManager().addThreat(attacker, 0.f);
                    }
                }
            }
        };
};

class npc_lost_isles_warrior_matic_nx_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_warrior_matic_nx_lost_isles() : CreatureScript("npc_lost_isles_warrior_matic_nx_lost_isles") {}

        enum eSpells
        {
            SPELL_HEROIC_STRIKE = 25710,
            SPELL_SUNDER_ARMOR  = 7386,
            SPELL_THUNDER_CLAP  = 8078,

            EVENT_HEROIC_STRIKE = 1,
            EVENT_SUNDER_ARMOR  = 2,
            EVENT_THUNDER_CLAP  = 3
        };

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            EventMap events;

            void EnterCombat(Unit* who) override
            {
                events.ScheduleEvent(EVENT_THUNDER_CLAP, urand(8, 11) * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_HEROIC_STRIKE, urand(5, 8) * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(6, 10) * IN_MILLISECONDS);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if(attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
                {
                    if(me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
                    {
                        damage = 0;
                        me->getThreatManager().addThreat(attacker, 0.f);
                    }
                }
            }

            void Reset() override
            {
                events.Reset();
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

                if(uint32 eventId = events.ExecuteEvent())
                {
                    switch(eventId)
                    {
                        case EVENT_THUNDER_CLAP:
                            me->CastSpell((Unit*)NULL, SPELL_THUNDER_CLAP, false);
                            events.ScheduleEvent(EVENT_THUNDER_CLAP, urand(8, 12) * IN_MILLISECONDS);
                            break;
                        case EVENT_HEROIC_STRIKE:
                             me->CastSpell((Unit*)NULL, SPELL_HEROIC_STRIKE, false);
                             events.ScheduleEvent(EVENT_HEROIC_STRIKE, urand(5, 8) * IN_MILLISECONDS);
                             break;
                        case EVENT_SUNDER_ARMOR:
                             me->CastSpell((Unit*)NULL, SPELL_SUNDER_ARMOR, false);
                             events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(6, 10) * IN_MILLISECONDS);
                             break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_lost_isles_oomlot_shaman_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_oomlot_shaman_lost_isles() : CreatureScript("npc_lost_isles_oomlot_shaman_lost_isles") {}

        enum eSpells
        {
            SPELL_ENVELOPING_WIND = 72518,
            SPELL_DUMMY_ON_DEATH  = 72580
        };

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            void InitializeAI() override
            {
                me->CastSpell((Unit*)NULL, SPELL_ENVELOPING_WIND, false);
            }

            void JustDied(Unit* killer) override
            {
                me->CastSpell((Unit*)NULL, SPELL_DUMMY_ON_DEATH, false);
            }
        };
};

class npc_lost_isles_goblin_captive_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_goblin_captive_lost_isles() : CreatureScript("npc_lost_isles_goblin_captive_lost_isles") {}

        enum eSpells
        {
            SPELL_SUMMON_SHAMAN    = 72243,
            SPELL_ENVELOPING_WINDS = 72522,
            SPELL_DUMMY_ON_DEATH   = 72580,

            TALK_THANKS = 0
        };

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            void InitializeAI() override
            {
                me->CastSpell(me, SPELL_ENVELOPING_WINDS, false);
                me->CastSpell((Unit*)NULL, SPELL_SUMMON_SHAMAN, false);
            }

            void SpellHit(Unit* caster, const SpellInfo* spell) override
            {
                if(spell->Id == SPELL_DUMMY_ON_DEATH)
                {
                    Talk(TALK_THANKS);

                    if(me->HasAura(SPELL_ENVELOPING_WINDS))
                        me->RemoveAura(SPELL_ENVELOPING_WINDS);

                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MoveRandom(15.0f);
                    me->DespawnOrUnsummon(1.5 * IN_MILLISECONDS);
                }
            }
        };
};

class spell_lost_isles_super_booster_rocket_boots_qzvsbrb : public SpellScriptLoader
{
    public:
        spell_lost_isles_super_booster_rocket_boots_qzvsbrb() : SpellScriptLoader("spell_lost_isles_super_booster_rocket_boots_qzvsbrb") { }

        enum eSpells
        {
            SPELL_SUMMON_SPELL = 72889,
            SPELL_BOOTS_AURA   = 72887
        };

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    if(!caster->HasAura(SPELL_BOOTS_AURA))
                        caster->CastSpell(caster, SPELL_SUMMON_SPELL, false);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class GoblinZombieTargetSelector
{
    public:
        GoblinZombieTargetSelector() { }

        enum eNPC
        {
            NPC_GOBLIN_ZOMBIE = 38753
        };

        bool operator()(WorldObject* object)
        {
            if(Creature* cre = object->ToCreature())
                if(cre->GetEntry() == NPC_GOBLIN_ZOMBIE)
                   return false;

            return true;
        }
};

class npc_lost_isles_goblin_zombie_qzvsbb : public CreatureScript
{
    public:
        npc_lost_isles_goblin_zombie_qzvsbb() : CreatureScript("npc_lost_isles_goblin_zombie_qzvsbb") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum eQuests
        {
            NPC_QZVSBRB_KILL_CREDIT = 38807
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            void JustDied(Unit* killer) override
            {
                Player* player = NULL;

                if (killer->GetTypeId() == TYPEID_PLAYER)
                    player = killer->ToPlayer();
                else if (killer->IsVehicle())
                {
                    if (Vehicle* vehicle = killer->GetVehicleKit())
                        if (Unit* passenger = vehicle->GetPassenger(0))
                            player = passenger->ToPlayer();
                }

                if (player && player->GetQuestStatus(QUEST_ZOMBIES_VS_SUPER_BOOSTER_ROCKET_BOOTS) == QUEST_STATUS_INCOMPLETE)
                    player->KilledMonsterCredit(NPC_QZVSBRB_KILL_CREDIT);
            }
        };
};

class npc_lost_isles_gaahl_qzvsbb : public CreatureScript
{
    public:
        npc_lost_isles_gaahl_qzvsbb() : CreatureScript("npc_lost_isles_gaahl_qzvsbb") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            enum
            {
                SPELL_FROST_SHOCK               = 12548,
                SPELL_ZOMBIE_TRANSFORMATION     = 72935,

                EVENT_FROST_SHOCK               = 1,
                ACTION_ZOMBIE_TRANSFORMATION    = 2,

                NPC_GOBLIN_CAPTIVE              = 38812
            };

            EventMap events;

            void InitializeAI() override
            {
                me->setActive(true);
                Reset();
            }

            void Reset() override
            {
                events.Reset();
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ZOMBIE_TRANSFORMATION), me->m_Events.CalculateTime(2000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ZOMBIE_TRANSFORMATION && !me->IsInCombat())
                    if (Creature* captive = me->FindNearestCreature(NPC_GOBLIN_CAPTIVE, 20.0f))
                        me->CastSpell(captive, SPELL_ZOMBIE_TRANSFORMATION, false);
            }

            void EnterCombat(Unit* who) override
            {
                events.ScheduleEvent(EVENT_FROST_SHOCK, 3 * IN_MILLISECONDS);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                if(!UpdateVictim())
                    return;

                events.Update(diff);

                if(events.ExecuteEvent() == EVENT_FROST_SHOCK)
                {
                    me->CastSpell((Unit*)NULL, SPELL_FROST_SHOCK, false);
                    events.ScheduleEvent(EVENT_FROST_SHOCK, 8 * IN_MILLISECONDS);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_lost_isles_malmo_qzvsbb : public CreatureScript
{
    public:
        npc_lost_isles_malmo_qzvsbb() : CreatureScript("npc_lost_isles_malmo_qzvsbb") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            SPELL_LIGHTNING_BOLT            = 57780,
            SPELL_ZOMBIE_TRANSFORMATION     = 72935,

            EVENT_LIGHTNING_BOLT            = 1,
            ACTION_ZOMBIE_TRANSFORMATION    = 2,

            NPC_GOBLIN_CAPTIVE              = 50311,
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            EventMap events;

            void InitializeAI() override
            {
                me->setActive(true);
                Reset();
            }

            void Reset() override
            {
                events.Reset();
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ZOMBIE_TRANSFORMATION), me->m_Events.CalculateTime(2000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ZOMBIE_TRANSFORMATION && !me->IsInCombat())
                    if (Creature* captive = me->FindNearestCreature(NPC_GOBLIN_CAPTIVE, 20.0f))
                        me->CastSpell(captive, SPELL_ZOMBIE_TRANSFORMATION, false);
            }

            void EnterCombat(Unit* who) override
            {
                events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 3 * IN_MILLISECONDS);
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

                if(events.ExecuteEvent() == EVENT_LIGHTNING_BOLT)
                {
                    me->CastSpell((Unit*)NULL, SPELL_LIGHTNING_BOLT, false);
                    events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 6 * IN_MILLISECONDS);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_lost_isles_teloch_qzvsbb : public CreatureScript
{
    public:
        npc_lost_isles_teloch_qzvsbb() : CreatureScript("npc_lost_isles_teloch_qzvsbb") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            SPELL_SEARING_TOTEM             = 39591,
            SPELL_ZOMBIE_TRANSFORMATION     = 72935,

            EVENT_SEARING_TOTEM             = 1,
            ACTION_ZOMBIE_TRANSFORMATION    = 2,

            NPC_GOBLIN_CAPTIVE              = 50310,
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            EventMap comsmeticEvents;
            EventMap events;

            void InitializeAI() override
            {
                me->setActive(true);
                Reset();
            }

            void Reset() override
            {
                events.Reset();
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ZOMBIE_TRANSFORMATION), me->m_Events.CalculateTime(2000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ZOMBIE_TRANSFORMATION && !me->IsInCombat())
                    if (Creature* captive = me->FindNearestCreature(NPC_GOBLIN_CAPTIVE, 20.0f))
                        me->CastSpell(captive, SPELL_ZOMBIE_TRANSFORMATION, false);
            }

            void EnterCombat(Unit* who) override
            {
                events.ScheduleEvent(EVENT_SEARING_TOTEM, 3 * IN_MILLISECONDS);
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

                if(events.ExecuteEvent() == EVENT_SEARING_TOTEM)
                    me->CastSpell((Unit*)NULL, SPELL_SEARING_TOTEM, false);

                DoMeleeAttackIfReady();
            }
        };
};

class npc_lost_isles_volcanoth_champion : public CreatureScript
{
    public:
        npc_lost_isles_volcanoth_champion() : CreatureScript("npc_lost_isles_volcanoth_champion") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            void Reset()
            {
                me->m_Events.AddEvent(new AggroEvent(me), me->m_Events.CalculateTime(500));
            }
        };
};

class npc_lost_isles_volcanoth_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_volcanoth_lost_isles() : CreatureScript("npc_lost_isles_volcanoth_lost_isles") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            EVENT_COSMETIC_BREATH = 1,
            EVENT_VOLCANIC_BREATH = 2,

            SPELL_COSMETIC_BREATH = 73016,
            SPELL_VOLCANIC_BREATH = 73097,
            SPELL_KILL_CREDIT     = 73060
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            EventMap events;
            EventMap comsmeticEvents;

            void InitializeAI() override
            {
                me->setActive(true);
                Reset();
            }

            void Reset() override
            {
                events.Reset();
                comsmeticEvents.ScheduleEvent(EVENT_COSMETIC_BREATH, 40 * IN_MILLISECONDS);
            }

            void EnterCombat(Unit* who) override
            {
                comsmeticEvents.Reset();
                events.ScheduleEvent(EVENT_VOLCANIC_BREATH, 5 * IN_MILLISECONDS);
            }

            void JustDied(Unit* killer) override
            {
                events.Reset();
                comsmeticEvents.Reset();
                me->CastSpell((Unit*)NULL, SPELL_KILL_CREDIT, false);
            }

            void UpdateAI(uint32 diff) override
            {
                if(!UpdateVictim())
                {
                    comsmeticEvents.Update(diff);

                    if(comsmeticEvents.ExecuteEvent() == EVENT_COSMETIC_BREATH)
                    {
                        me->CastSpell((Unit*)NULL, SPELL_COSMETIC_BREATH, false);
                        comsmeticEvents.ScheduleEvent(EVENT_COSMETIC_BREATH, 40 * IN_MILLISECONDS);
                    }

                    return;
                }

                events.Update(diff);

                if(events.ExecuteEvent() == EVENT_VOLCANIC_BREATH)
                {
                    me->CastSpell((Unit*)NULL, SPELL_VOLCANIC_BREATH, false);
                    events.ScheduleEvent(EVENT_VOLCANIC_BREATH, 30 * IN_MILLISECONDS);
                }
            }
        };
};

class spell_lost_isles_volcanoth_kill_credit_qvolcanoth : public SpellScriptLoader
{
    public:
        spell_lost_isles_volcanoth_kill_credit_qvolcanoth() : SpellScriptLoader("spell_lost_isles_volcanoth_kill_credit_qvolcanoth") { }

        enum eSpells
        {
            SPELL_IMMINENT_DEATH          = 73090,
            SPELL_SUMMON_EXPSLOSION_BUNNY = 73194,
            SPELL_DUMMY_TO_SASSY          = 73156,
            SPELL_EATHQUAKE               = 72993
        };

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Player* target = GetHitPlayer())
                {
                    target->RemoveAura(SPELL_PHASE_07);
                    target->CastSpell(target, SPELL_PHASE_08, false);
                    target->CastSpell(target, SPELL_IMMINENT_DEATH, false);
                    target->CastSpell(target, SPELL_DUMMY_TO_SASSY, false);
                    target->CastSpell(target, SPELL_SUMMON_EXPSLOSION_BUNNY, false);
                    target->CastSpell(target, SPELL_EATHQUAKE, false);
                    target->SaveToDB();
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_lost_isles_bootzooka_qvolcanoth : public SpellScriptLoader
{
    public:
        spell_lost_isles_bootzooka_qvolcanoth() : SpellScriptLoader("spell_lost_isles_bootzooka_qvolcanoth") { }

        enum eSpells
        {
            SPELL_BOOZOOKA_COSMETIC = 73000
        };

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleAfterCast()
            {
                if (Unit* caster = GetCaster())
                    caster->CastSpell(caster, SPELL_BOOZOOKA_COSMETIC, false);
            }

            void Register() override
            {
                AfterCast += SpellCastFn(spell_script_impl::HandleAfterCast);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_lost_isles_fire_jet_periodic_qvolcanoth : public SpellScriptLoader
{
    public:
        spell_lost_isles_fire_jet_periodic_qvolcanoth() : SpellScriptLoader("spell_lost_isles_fire_jet_periodic_qvolcanoth") { }

        enum
        {
            NPC_BUNNY_TARGET = 38908,
            SPELL_COSMETIC_BREATH = 73016
        };

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

        public:
            aura_script_impl()
                : active(false)
            { }

        private:
            bool active;

            void CalcPeriodic(AuraEffect const* /*aurEff*/, bool& isPeriodic, int32& amplitude)
            {
                isPeriodic = true;
                amplitude = 2 * IN_MILLISECONDS;
            }

            void HandleDummyTick(AuraEffect const* aurEff)
            {
                Unit* caster = GetCaster();

                std::list<Creature*> bunnies;
                caster->GetCreatureListWithEntryInGrid(bunnies, NPC_BUNNY_TARGET, 100.0f);

                for (auto creature : bunnies)
                {
                    if(!active)
                    {
                        active = true;
                        if(!creature->isActiveObject())
                            creature->setActive(true);
                    }

                    creature->CastSpell((Unit*)NULL, SPELL_COSMETIC_BREATH, false);
                }
            }

            void Register() override
            {
                DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(aura_script_impl::CalcPeriodic, EFFECT_0, SPELL_AURA_DUMMY);
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleDummyTick, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class npc_lost_isles_volcanoth_dead_explosion_bunny_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_volcanoth_dead_explosion_bunny_lost_isles() : CreatureScript("npc_lost_isles_volcanoth_dead_explosion_bunny_lost_isles") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum eSpells
        {
            SPELL_DEAD_EXPLOSION = 73193
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            void InitializeAI() override
            {
                me->setActive(true);
                me->CastSpell((Unit*)NULL, SPELL_DEAD_EXPLOSION, false);
            }
        };
};

class npc_lost_isles_sassy_hardwrench_qvolcanoth_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_sassy_hardwrench_qvolcanoth_lost_isles() : CreatureScript("npc_lost_isles_sassy_hardwrench_qvolcanoth_lost_isles") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum eSpells
        {
            SPELL_DUMMY_TO_SASSY     = 73156,
            SPELL_VOLCANOTH_COMPLETE = 74103,
            SPELL_OLD_FRIENDS_ACCEPT = 73135,

            TALK_GET_OVER           = 0,
        };

        bool OnQuestComplete(Player* player, Creature* creature, Quest const* quest) override
        {
            if(quest->GetQuestId() == QUEST_VOLCANOTH)
                player->CastSpell(player, SPELL_VOLCANOTH_COMPLETE, false);

            return true;
        }

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if(quest->GetQuestId() == QUEST_OLD_FRIENDS)
                creature->CastSpell(player, SPELL_OLD_FRIENDS_ACCEPT, false);

            return true;
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            void SpellHit(Unit* caster, const SpellInfo* spell) override
            {
                if(spell->Id == SPELL_DUMMY_TO_SASSY)
                    Talk(TALK_GET_OVER, caster->GetGUID(), true);
            }
        };
};

class spell_lost_isles_quest_old_friends_accept : public SpellScriptLoader
{
    public:
        spell_lost_isles_quest_old_friends_accept() : SpellScriptLoader("spell_lost_isles_quest_old_friends_accept") { }

        enum eSpells
        {
            SPELL_SUMMON_FLYING_BOMBMER = 73105
        };

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, SPELL_SUMMON_FLYING_BOMBMER, false);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class npc_lost_isles_flying_bomber_qof : public CreatureScript
{
    public:
        npc_lost_isles_flying_bomber_qof() : CreatureScript("npc_lost_isles_flying_bomber_qof") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum eEvents
        {
            EVENT_FIRST_TALK        = 1,
            EVENT_SECOND_TALK       = 2,
            EVENT_THIRD_TALK        = 3,
            EVENT_FOURTH_TALK       = 4,
            EVENT_FIFTH_TALK        = 5,
            EVENT_SPLINE_DONE       = 6,

            TALK_1                  = 0,
            TALK_2                  = 1,
            TALK_3                  = 2,
            TALK_4                  = 3,
            TALK_5                  = 4,

            SPELL_DESPAWN_summons   = 73153,
        };

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* c) : VehicleAI(c) {}

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void IsSummonedBy(Unit* summoner) override
            {
                me->GetMotionMaster()->MoveSplinePath(1, true, true, 27.0f);
                events.ScheduleEvent(EVENT_FIRST_TALK, 1 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_SPLINE_DONE, me->GetSplineDuration());
            }

            void SassyTalkToSummoner(uint8 textId)
            {
                if(Vehicle* vehicle = me->GetVehicleKit())
                    if(Unit* passenger = vehicle->GetPassenger(0))
                        if(Creature* sassy = passenger->ToCreature())
                            sassy->AI()->Talk(textId, me->ToTempSummon()->GetSummonerGUID(), true);
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if(uint32 eventId = events.ExecuteEvent())
                {
                    switch(eventId)
                    {
                        case EVENT_FIRST_TALK:
                            SassyTalkToSummoner(TALK_1);
                            events.ScheduleEvent(EVENT_SECOND_TALK, 6 * IN_MILLISECONDS);
                            break;
                        case EVENT_SECOND_TALK:
                            SassyTalkToSummoner(TALK_2);
                            events.ScheduleEvent(EVENT_THIRD_TALK, 53 * IN_MILLISECONDS);
                            break;
                        case EVENT_THIRD_TALK:
                            SassyTalkToSummoner(TALK_3);
                            events.ScheduleEvent(EVENT_FOURTH_TALK, 7 * IN_MILLISECONDS);
                            break;
                        case EVENT_FOURTH_TALK:
                            SassyTalkToSummoner(TALK_4);
                            events.ScheduleEvent(EVENT_FIFTH_TALK, 11 * IN_MILLISECONDS);
                            break;
                        case EVENT_FIFTH_TALK:
                            SassyTalkToSummoner(TALK_5);
                            break;
                        case EVENT_SPLINE_DONE:
                            {
                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    summoner->CastSpell((Unit*)NULL, SPELL_DESPAWN_summons, false);
                            }
                            break;
                    }
                }
            }
        };
};

class spell_lost_isles_despawn_flying_bomber_qof : public SpellScriptLoader
{
    public:
        spell_lost_isles_despawn_flying_bomber_qof() : SpellScriptLoader("spell_lost_isles_despawn_flying_bomber_qof") { }

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if(Creature* target = GetHitCreature())
                    target->ToCreature()->DespawnOrUnsummon();
            }

            void FilterTargets(WorldObjectList& targets)
            {
                if(Unit* caster = GetCaster())
                    targets.remove_if(SummonerCheck(caster));
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class npc_lost_isles_gnomeregan_stealth_flighter_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_gnomeregan_stealth_flighter_lost_isles() : CreatureScript("npc_lost_isles_gnomeregan_stealth_flighter_lost_isles") {}

        enum eNpc
        {
            NPC_GNOMEREGAN_STEALTH_FLIGHTER = 39039,
            SPELL_SUMMON_PARATROOPER = 73327,
            EVENT_SUMMON_PARATROOPER = 1
        };

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            EventMap events;

            void InitializeAI() override
            {
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
                events.ScheduleEvent(EVENT_SUMMON_PARATROOPER, urand(30, 60) * IN_MILLISECONDS);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if(me->GetHealth() <= damage)
                {
                    events.Reset();
                    me->DespawnOrUnsummon(3.5 * IN_MILLISECONDS);
                    me->CastSpell(me, SPELL_SUMMON_PARATROOPER, false);
                }
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if(events.ExecuteEvent() == EVENT_SUMMON_PARATROOPER)
                {
                    LiquidData liquid_status;
                    ZLiquidStatus res = me->GetMap()->getLiquidStatus(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), MAP_ALL_LIQUIDS, &liquid_status);

                    if(res == MAP_LIQUID_TYPE_NO_WATER)
                        me->CastSpell(me, SPELL_SUMMON_PARATROOPER, false);

                    events.ScheduleEvent(EVENT_SUMMON_PARATROOPER, urand(30, 60) * IN_MILLISECONDS);
                }
            }
        };
};

class npc_lost_isles_alliance_paratrooper_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_alliance_paratrooper_lost_isles() : CreatureScript("npc_lost_isles_alliance_paratrooper_lost_isles") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            SPELL_COSMETIC_PARACHUTE    = 73363,
            ACTION_GROUNDED             = 1,
            NPC_ORC_BATTLESWORN         = 39044
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            EventMap events;

            void IsSummonedBy(Unit* summoner) override
            {
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->CastSpell(me, SPELL_COSMETIC_PARACHUTE, false);
                me->setActive(true);

                Movement::MoveSplineInit init(me);
                init.SetFly();
                init.MoveTo(me->GetPositionX(), me->GetPositionY(), me->GetMap()->GetHeight(me->GetPhaseMask(), me->GetPositionX(), me->GetPositionY(), MAX_HEIGHT));
                init.SetVelocity(10.0f);
                init.SetAnimation(Movement::ToGround);
                init.Launch();

                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_GROUNDED), me->m_Events.CalculateTime(me->GetSplineDuration()));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_GROUNDED)
                {
                    if (me->GetDistance2d(1716.258f, 2880.982f) > me->GetDistance2d(1856.252f, 2766.610f))
                        me->GetMotionMaster()->MovePoint(1, 1856.252f, 2766.610f, 12.878f);
                    else
                        me->GetMotionMaster()->MovePoint(1, 1716.258f, 2880.982f, 9.849f);

                    me->SetReactState(REACT_DEFENSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->RemoveAura(SPELL_COSMETIC_PARACHUTE);
                }
            }

            void MovementInform(uint32 type, uint32 id) override
            {
                if(type == POINT_MOTION_TYPE && id == 1)
                {
                    me->SetHomePosition(*me);

                    if (Unit* target = me->SelectNearbyTarget((Unit*)NULL, 30.0f))
                        AttackStart(target);
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_lost_isles_aggra_lost_isles_wl : public CreatureScript
{
    public:
        npc_lost_isles_aggra_lost_isles_wl() : CreatureScript("npc_lost_isles_aggra_lost_isles_wl") {}

        enum eQuests
        {
            TALK_QA = 0,
            TALK_QR = 1
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if (quest->GetQuestId() == QUEST_THE_HEADS_OF_SI_7 && creature->IsAIEnabled())
                creature->AI()->Talk(TALK_QA, player->GetGUID(), true);

            return true;
        }

        bool OnQuestReward(Player* player, Creature* creature, Quest const* quest, uint32 /*item*/) override
        {
            if (quest->GetQuestId() == QUEST_THE_HEADS_OF_SI_7 && creature->IsAIEnabled())
                creature->AI()->Talk(TALK_QR, player->GetGUID(), true);

            return true;
        }
};

enum
{
    ACTION_COUNTDOWN        = -1,
    ACTION_STOP_COUNTDOWN   = -2
};

class npc_lost_isles_pride_of_kezan_qtpok : public CreatureScript
{
    public:
        npc_lost_isles_pride_of_kezan_qtpok() : CreatureScript("npc_lost_isles_pride_of_kezan_qtpok") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            SPELL_LEAVING_AREA_WARRING = 73428,
            SPELL_PARACHUTE            = 73455,
            SPELL_EJECT_PASSENGERS     = 68576,

            EVENT_ZONE_CHECK = 1,
            EVENT_COUNTDOWN  = 2,

            ZONE_TRANQUIL_COAST    = 4914,
        };

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* c) : VehicleAI(c) {}

            EventMap events;
            bool countdown;

            void InitializeAI() override
            {
                ASSERT(me->IsSummon());
                countdown = false;
			    me->SetCanFly(true);
                me->SetDisableGravity(true);
			    me->SetSpeed(MOVE_FLIGHT, 3.f);
            }

            void IsSummonedBy(Unit* summoner) override
            {
                events.ScheduleEvent(EVENT_ZONE_CHECK, 1 * IN_MILLISECONDS);
            }

            void DoAction(int32 actionId) override
            {
                switch(actionId)
                {
                    case ACTION_COUNTDOWN:
                        countdown = true;
                        events.ScheduleEvent(EVENT_COUNTDOWN, 15 * IN_MILLISECONDS);
                        break;
                    case ACTION_STOP_COUNTDOWN:
                        countdown = false;
                        events.CancelEvent(EVENT_COUNTDOWN);
                        break;
                }
            }

            void PassengerBoarded(Unit* who, int8 seatId, bool apply)
            {
                if(!apply)
                {
                    me->CastSpell((Unit*)NULL, SPELL_PARACHUTE, false);
                    who->RemoveAura(SPELL_LEAVING_AREA_WARRING);
                }
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if(uint32 eventId = events.ExecuteEvent())
                {
                    switch(eventId)
                    {
                        case EVENT_COUNTDOWN:
                            me->DespawnOrUnsummon(2 * IN_MILLISECONDS);
                            me->CastSpell(me, SPELL_EJECT_PASSENGERS, TRIGGERED_FULL_MASK);
                            break;
                        case EVENT_ZONE_CHECK:
                            {
                                if (me->GetAreaId() != ZONE_TRANQUIL_COAST)
                                {
                                    if (!countdown)
                                        if (!me->HasAura(SPELL_LEAVING_AREA_WARRING))
                                            me->CastSpell((Unit*)NULL, SPELL_LEAVING_AREA_WARRING, false);
                                }
                                else
                                {
                                    if (me->HasAura(SPELL_LEAVING_AREA_WARRING))
                                    {
                                        me->RemoveAura(SPELL_LEAVING_AREA_WARRING);

                                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                            summoner->RemoveAura(SPELL_LEAVING_AREA_WARRING);
                                    }
                                }

                                events.ScheduleEvent(EVENT_ZONE_CHECK, 1 * IN_MILLISECONDS);
                            }
                            break;
                    }
                }
            }
        };
};

class spell_lost_isles_leaving_area_warring_qtpok : public SpellScriptLoader
{
    public:
        spell_lost_isles_leaving_area_warring_qtpok() : SpellScriptLoader("spell_lost_isles_leaving_area_warring_qtpok") { }

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* owner = GetTarget())
                    if(owner->IsAIEnabled())
                        owner->GetAI()->DoAction(ACTION_COUNTDOWN);
            }

            void OnRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* owner = GetTarget())
                    if (owner->IsAIEnabled())
                        owner->GetAI()->DoAction(ACTION_STOP_COUNTDOWN);
            }

            void Register() override
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class npc_lost_isles_kilag_gorefang_qlr : public CreatureScript
{
    public:
        npc_lost_isles_kilag_gorefang_qlr() : CreatureScript("npc_lost_isles_kilag_gorefang_qlr") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum eSpells
        {
            SPELL_QLR_ACCEPT = 73532,
            TALK_QA = 0
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if(quest->GetQuestId() == QUEST_LETS_RIDE)
            {
                player->CastSpell(player, SPELL_QLR_ACCEPT, false);

                if(creature->IsAIEnabled())
                    creature->AI()->Talk(TALK_QA, player->GetGUID(), true);
            }

            return true;
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if(attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
                {
                    if(me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
                    {
                        damage = 0;
                        me->getThreatManager().addThreat(attacker, 0.f);
                    }
                }
            }
        };
};

class npc_lost_isles_bastia_qlr: public CreatureScript
{
    public:
        npc_lost_isles_bastia_qlr() : CreatureScript("npc_lost_isles_bastia_qlr") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum eSpells
        {
            SPELL_EJECT_PASSENGERS  = 68576,

            ACTION_JUMP             = 1,
            ACTION_AFTER_JUMP       = 2,
            ACTION_DONE             = 3
        };

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* c) : VehicleAI(c) {}

            EventMap events;

            void IsSummonedBy(Unit* summoner) override
            {
                me->GetMotionMaster()->MoveSplinePath(1, false, true, 15.0f);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_JUMP), me->m_Events.CalculateTime(me->GetSplineDuration()));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_JUMP:
                        me->GetMotionMaster()->MoveJump(1821.380f, 2234.546f, 181.943f, 20.0f, 25.0f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AFTER_JUMP), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                    case ACTION_AFTER_JUMP:
                        me->GetMotionMaster()->MoveSplinePath(2, false, true, 15.0f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DONE), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                    case ACTION_DONE:
                        me->CastSpell(me, SPELL_EJECT_PASSENGERS, TRIGGERED_FULL_MASK);
                        break;
                }
            }
        };
};

class npc_lost_isles_slinky_sharpshiv_lost_isles : public CreatureScript
{
    public:
	    npc_lost_isles_slinky_sharpshiv_lost_isles() : CreatureScript("npc_lost_isles_slinky_sharpshiv_lost_isles") {}

	    CreatureAI * GetAI(Creature* creature) const
	    {
		    return new creature_script_impl(creature);
	    }

        enum
        {
            TALK_QA = 0,

            SPELL_DETECT_ISVISIBLITY = 79549,
            SPELL_DETECT_ACE         = 73593,
            SPELL_DETECT_IZZY        = 73595,
            SPELL_DETECT_GOBBER      = 73597
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if (quest->GetQuestId() == QUEST_THE_GALLYWIX_LABOR_MINE)
            {
                player->CastSpell(player, SPELL_DETECT_ISVISIBLITY, false);
                player->CastSpell(player, SPELL_DETECT_ACE, false);
                player->CastSpell(player, SPELL_DETECT_IZZY, false);
                player->CastSpell(player, SPELL_DETECT_GOBBER, false);

                if (creature->IsAIEnabled())
                    creature->AI()->Talk(TALK_QA, player->GetGUID(), true);
            }

            player->SaveToDB();
            return true;
        }

	    struct creature_script_impl : public ScriptedAI
	    {
		    creature_script_impl(Creature* c) : ScriptedAI(c) {}

		    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
		    {
			    if (attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
			    {
				    if (me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
				    {
					    damage = 0;
					    me->getThreatManager().addThreat(attacker, 0.f);
				    }
			    }
		    }
	    };
};

class npc_lost_isles_quest_morale_boost_generic_ai_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_quest_morale_boost_generic_ai_lost_isles() : CreatureScript("npc_lost_isles_quest_morale_boost_generic_ai_lost_isles") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            SPELL_KAJA_COLA                         = 73599,
            SPELL_KAJA_COLA_ZERO_ONE                = 73583,
            SPELL_ACE_FREED                         = 73602,
            SPELL_GOBBER_FREED                      = 73614,
            SPELL_DETECT_GOBBER                     = 73597,
            SPELL_DETECT_ACE                        = 73593,

            NPC_MORALE_BOOST_QUEST_CREDIT           = 38409,
            NPC_MORALE_BOOST_QUEST_CREDIT_GOBBER    = 38746,
            NPC_MORALE_BOOST_QUEST_CREDIT_ACE       = 38441,
            NPC_KEZAN_CITIZEN                       = 38745,
            NPC_GOBLIN_SURVIVOR                     = 38409,
            NPC_ACE                                 = 38441,
            NPC_GOBBER                              = 38746,

            ACTION_KAJA_COLA                        = 1,

            TALK_KAJA_COLA                          = 0
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            EventMap events;

            void SpellHit(Unit* caster, const SpellInfo* spell) override
            {
                switch (spell->Id)
                {
                    case SPELL_KAJA_COLA_ZERO_ONE:
                        {
                            if (Player* player = caster->ToPlayer())
                            {
                                if (player->GetQuestStatus(QUEST_MORALE_BOOST) == QUEST_STATUS_INCOMPLETE)
                                {
                                    switch (me->GetEntry())
                                    {
                                        case NPC_KEZAN_CITIZEN:
                                        case NPC_GOBLIN_SURVIVOR:
                                            caster->ToPlayer()->KilledMonsterCredit(NPC_MORALE_BOOST_QUEST_CREDIT);
                                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_KAJA_COLA), me->m_Events.CalculateTime(1000));
                                            break;
                                        case NPC_ACE:
                                            caster->ToPlayer()->KilledMonsterCredit(NPC_MORALE_BOOST_QUEST_CREDIT_ACE);
                                            caster->CastSpell(caster, SPELL_ACE_FREED, false);
                                            caster->RemoveAura(SPELL_DETECT_ACE);
                                            break;
                                        case NPC_GOBBER:
                                            caster->ToPlayer()->KilledMonsterCredit(NPC_MORALE_BOOST_QUEST_CREDIT_GOBBER);
                                            caster->CastSpell(caster, SPELL_GOBBER_FREED, false);
                                            caster->RemoveAura(SPELL_DETECT_GOBBER);
                                            break;
                                    }
                                }
                            }
                        }
                        break;
                    case SPELL_KAJA_COLA:
                        Talk(TALK_KAJA_COLA, caster->GetGUID(), true);
                        me->GetMotionMaster()->MoveRandom(15.0f);
                        me->DespawnOrUnsummon(5 * IN_MILLISECONDS);
                        break;
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_KAJA_COLA)
                    me->CastSpell(me, SPELL_KAJA_COLA, false);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
                {
                    if (me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
                    {
                        damage = 0;
                        me->getThreatManager().addThreat(attacker, 0.f);
                    }
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

struct their_minds_followerAI : public FollowerAI
{
    their_minds_followerAI(Creature* creature, uint8 followerId)
        : FollowerAI(creature)
        , m_followerId(followerId)
    { }

    enum
    {
        SPELL_KAJA_COLA     = 73599,
        TALK_KAJA_COLA_HIT  = 0,
        ACTION_KAJA_COLA    = 1
    };

    EventMap events;
    uint8 m_followerId;

    void InitializeAI()
    {
        ASSERT(me->IsSummon());
    }

    void IsSummonedBy(Unit* summoner) override
    {
        if (Player* player = summoner->ToPlayer())
        {
            player->DespawnAllSummonsWithEntry(me->GetEntry());

            if (player->AddSummonedCreature(me))
            {
                me->SetReactState(REACT_PASSIVE);
                me->SetCustomVisibility(CUSTOM_VISIBILITY_SEER | CUSTOM_VISIBILITY_CREATURE, summoner->GetGUID());

                static const float FollowAngle[3] =
                {
                    M_PI - M_PI / 4,
                    M_PI + M_PI / 4,
                    M_PI,
                };

                SetFollowAngle(FollowAngle[m_followerId]);
                SetMaxFollowDist(50.f);
                SetIngoreLeaderGroup(true);
                StartFollow(player);

                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_KAJA_COLA), me->m_Events.CalculateTime(0.5 * IN_MILLISECONDS));
                return;
            }
        }

        me->DespawnOrUnsummon();
    }

    void DespawnOnDistanceFail()
    {
        if (Player* player = me->ToTempSummon()->GetSummonerPlayer())
        {
            player->DeleteSummonedWithGuid(me->GetEntry(), me->GetGUID());
            player->CastSpell((Unit*)NULL, QuestMoraleBoostSummonSpellEntry[m_followerId], false);
        }
    }

    void OnDespawn() override
    {
        if (Player* player = me->ToTempSummon()->GetSummonerPlayer())
            player->DeleteSummonedWithGuid(me->GetEntry(), me->GetGUID());
    }

    void SpellHit(Unit* caster, const SpellInfo* spell) override
    {
        if (spell->Id == SPELL_KAJA_COLA)
            Talk(TALK_KAJA_COLA_HIT, me->ToTempSummon()->GetSummonerGUID(), true);
    }

    void DoAction(int32 action)
    {
        if (action == ACTION_KAJA_COLA)
            me->CastSpell(me, SPELL_KAJA_COLA, false);
    }
};

class npc_lost_isles_free_their_minds_follower : public CreatureScript
{
public:
    npc_lost_isles_free_their_minds_follower(const char* scriptName, uint8 followerId)
        : CreatureScript(scriptName)
        , m_followerId(followerId)
    { }

private:
    uint8 m_followerId;

    CreatureAI * GetAI(Creature* creature) const
    {
        return new their_minds_followerAI(creature, m_followerId);
    }
};

class npc_lost_isles_assistant_greely_summoned_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_assistant_greely_summoned_lost_isles() : CreatureScript("npc_lost_isles_assistant_greely_summoned_lost_isles") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            TALK_MORALE_BOOST   = 1,
            TALK_LATEOT         = 2,

            SPELL_KAJA_COLA     = 73599,
            TALK_KAJA_COLA_HIT  = 0,
            ACTION_KAJA_COLA    = 1
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if (creature->IsAIEnabled())
            {
                switch (quest->GetQuestId())
                {
                    case QUEST_MORALE_BOOST:
                        creature->AI()->Talk(TALK_MORALE_BOOST, player->GetGUID(), true);
                        break;
                    case QUEST_LIGHT_AT_THE_END_OF_TUNNEL:
                        creature->AI()->Talk(TALK_LATEOT, player->GetGUID(), true);
                        break;
                }
            }

            return true;
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void IsSummonedBy(Unit* summoner) override
            {
                me->SetReactState(REACT_PASSIVE);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_KAJA_COLA), me->m_Events.CalculateTime(0.5 * IN_MILLISECONDS));
            }

            void SpellHit(Unit* caster, const SpellInfo* spell) override
            {
                if (spell->Id == SPELL_KAJA_COLA)
                    Talk(TALK_KAJA_COLA_HIT, me->ToTempSummon()->GetSummonerGUID(), true);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_KAJA_COLA)
                    me->CastSpell(me, SPELL_KAJA_COLA, false);
            }
        };
};

class npc_lost_isles_blastshadow_the_brutemaster_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_blastshadow_the_brutemaster_lost_isles() : CreatureScript("npc_lost_isles_blastshadow_the_brutemaster_lost_isles") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum eTalks
        {
            TALK_AGGRO = 0,

            SPELL_SUMMON_DELICIA  = 170467,
            SPELL_SHADOW_BOLT     = 9613,
            SPELL_ON_DEATH        = 73723,
            SPELL_SUMMON_CHEST    = 73703,
            SPELL_SOULSTONE       = 73702,
            SPELL_DUMMY_ASSISTANT = 73711,

            EVENT_SHADOW_BOLT = 1,

            NPC_KILL_CREDIT = 39276
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            EventMap events;

            void InitializeAI() override
            {
                me->CastSpell(me, SPELL_SUMMON_DELICIA, false);
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* who) override
            {
                Talk(TALK_AGGRO);
                events.ScheduleEvent(EVENT_SHADOW_BOLT, 1 * IN_MILLISECONDS);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealth() <= damage)
                {
                    events.Reset();
                    me->CastSpell(me, SPELL_SUMMON_CHEST, false);
                }
            }

            void SpellHit(Unit* caster, const SpellInfo* spell) override
            {
                if (spell->Id == SPELL_SOULSTONE)
                {
                    me->CastSpell(me, SPELL_ON_DEATH, false);

                    if (Player* player = caster->ToPlayer())
                    {
                        if (player->GetQuestStatus(QUEST_THROW_IT_ON_THE_GROUND) == QUEST_STATUS_INCOMPLETE)
                        {
                            player->KilledMonsterCredit(NPC_KILL_CREDIT);
                            me->CastSpell((Unit*)NULL, SPELL_DUMMY_ASSISTANT, false);
                        }
                    }
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_SHADOW_BOLT)
                {
                    me->CastSpell((Unit*)NULL, SPELL_SHADOW_BOLT, false);
                    events.ScheduleEvent(EVENT_SHADOW_BOLT, 3 * IN_MILLISECONDS);
                }
            }
        };
};

class npc_lost_isles_mine_cart_qwmcr : public CreatureScript
{
    public:
        npc_lost_isles_mine_cart_qwmcr() : CreatureScript("npc_lost_isles_mine_cart_qwmcr") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum eSpells
        {
            SPELL_EJECT_PASSENGERS  = 68576,
            SPELL_EXIT              = 73755,
		    SPELL_CART_VISUAL       = 88223,

            EVENT_JUMP              = 1,
            EVENT_AFTER_JUMP        = 2,
            EVENT_DONE              = 3,
            EVENT_START_RIDE        = 4,

            NPC_ASSISTANT           = 39199,
            NPC_ACE                 = 39198,
            NPC_IZZY                = 39200,
            NPC_GOBBER              = 39201
        };

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* c) : VehicleAI(c) {}

            EventMap events;

            void IsSummonedBy(Unit* summoner) override
            {
                if (Player* player = summoner->ToPlayer())
                {
                    if (Creature* assistant = player->SelectSummonedCreature(NPC_ASSISTANT))
                        assistant->EnterVehicle(me, 1);

                    if (Creature* ace = player->SelectSummonedCreature(NPC_ACE))
                        ace->EnterVehicle(me, 2);

                    if (Creature* izzy = player->SelectSummonedCreature(NPC_IZZY))
                        izzy->EnterVehicle(me, 3);

                    if (Creature* gobber = player->SelectSummonedCreature(NPC_GOBBER))
                        gobber->EnterVehicle(me, 3);
                }

                me->CastSpell(me, SPELL_CART_VISUAL, false);
                events.ScheduleEvent(EVENT_START_RIDE, 1 * IN_MILLISECONDS);
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_JUMP:
                            me->GetMotionMaster()->MoveJump(2209.028f, 1887.567f, 74.346f, 20.0f, 18.0f);
                            events.ScheduleEvent(EVENT_AFTER_JUMP, me->GetSplineDuration());
                            break;
                        case EVENT_DONE:
                            me->CastSpell((Unit*)NULL, SPELL_EXIT, false);
                            me->CastSpell(me, SPELL_EJECT_PASSENGERS, TRIGGERED_FULL_MASK);
                            break;
                        case EVENT_AFTER_JUMP:
                            me->GetMotionMaster()->MoveSplinePath(2, false, true, 15.0f);
                            events.ScheduleEvent(EVENT_DONE, me->GetSplineDuration());
                            break;
                        case EVENT_START_RIDE:
                            me->GetMotionMaster()->MoveSplinePath(1, false, true, 21.0f);
                            events.ScheduleEvent(EVENT_JUMP, me->GetSplineDuration());
                            break;
                    }
                }
            }
        };
};

class npc_lost_isles_mine_cart_questgiver_qwmcr : public CreatureScript
{
    public:
        npc_lost_isles_mine_cart_questgiver_qwmcr() : CreatureScript("npc_lost_isles_mine_cart_questgiver_qwmcr") {}

        enum
        {
            SPELL_QWMCR_ACCEPT = 73759
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if(quest->GetQuestId() == QUEST_WILD_MINE_CART_RIDE)
                player->CastSpell(player, SPELL_QWMCR_ACCEPT, false);

            return true;
        }
};

class spell_lost_isles_on_exit_qwmcr : public SpellScriptLoader
{
    public:
        spell_lost_isles_on_exit_qwmcr() : SpellScriptLoader("spell_lost_isles_on_exit_qwmcr") { }

        enum
        {
            SPELL_ACE_CONTROLLER        = 73633,
            SPELL_IZZY_CONTROLLER       = 73635,
            SPELL_GOBBER_CONTROLLER     = 73637,
            SPELL_ASSISTANT_CONTROLLER  = 73616,

            NPC_ASSISTANT               = 39199,
            NPC_ACE                     = 39198,
            NPC_IZZY                    = 39200,
            NPC_GOBBER                  = 39201
        };

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Player* player = GetHitPlayer())
                {
                    player->DespawnAllSummonsWithEntry(NPC_ASSISTANT);
                    player->DespawnAllSummonsWithEntry(NPC_ACE);
                    player->DespawnAllSummonsWithEntry(NPC_IZZY);
                    player->DespawnAllSummonsWithEntry(NPC_GOBBER);

                    player->RemoveAura(SPELL_PHASE_08);
                    player->CastSpell(player, SPELL_PHASE_09, false);
                    player->RemoveAura(SPELL_ACE_CONTROLLER);
                    player->RemoveAura(SPELL_IZZY_CONTROLLER);
                    player->RemoveAura(SPELL_GOBBER_CONTROLLER);
                    player->RemoveAura(SPELL_ASSISTANT_CONTROLLER);
                    player->SaveToDB();
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleEffect, EFFECT_2, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_lost_isles_abandon_quest_check_qwmcr : public SpellScriptLoader
{
    public:
        spell_lost_isles_abandon_quest_check_qwmcr() : SpellScriptLoader("spell_lost_isles_abandon_quest_check_qwmcr") { }

        enum
        {
            SPELL_SUMMON_ASSISTANT      = 73603,
            SPELL_ASSISTANT_CONTROLLER  = 73616,

            NPC_ACE                     = 39198,
            NPC_IZZY                    = 39200,
            NPC_GOBBER                  = 39201
        };

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandlePeriodic(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* caster = GetCaster())
                {
                    if (Player* player = caster->ToPlayer())
                    {
                        if (player->GetQuestStatus(QUEST_WILD_MINE_CART_RIDE) == QUEST_STATUS_NONE)
                        {
                            player->DespawnAllSummonsWithEntry(NPC_ACE);
                            player->DespawnAllSummonsWithEntry(NPC_IZZY);
                            player->DespawnAllSummonsWithEntry(NPC_GOBBER);
                            player->RemoveAura(SPELL_PHASE_09);
                            player->CastSpell(player, SPELL_PHASE_08, false);
                            player->CastSpell(player, SPELL_SUMMON_ASSISTANT, false);
                            player->SaveToDB();
                        }
                    }
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class npc_lost_isles_steamwheedle_shark_qss : public CreatureScript
{
    public:
        npc_lost_isles_steamwheedle_shark_qss() : CreatureScript("npc_lost_isles_steamwheedle_shark_qss") {}

        enum
        {
            EVENT_COSMETIC_EMOTE = 1,
            EVENT_SHRED_ARMOR    = 2,
            EVENT_SAW_BLADE      = 3,

            SPELL_SHRED_ARMOR = 75962,
            SPELL_SAW_BLADE   = 32735,
            SPELL_ON_DEATH    = 73852
        };

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            EventMap comsmeticEvents;
            EventMap events;

            void Reset() override
            {
                events.Reset();
                comsmeticEvents.ScheduleEvent(EVENT_COSMETIC_EMOTE, 2 * IN_MILLISECONDS);
            }

            void JustDied(Unit* killer) override
            {
                events.Reset();
                comsmeticEvents.Reset();
                me->CastSpell((Unit*)NULL, SPELL_ON_DEATH, false);
            }

            void EnterCombat(Unit* who) override
            {
                comsmeticEvents.Reset();
                events.ScheduleEvent(EVENT_SHRED_ARMOR, urand(6, 8) * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_SAW_BLADE, urand(6, 8) * IN_MILLISECONDS);
            }

            void UpdateAI(uint32 diff) override
            {
                if(!UpdateVictim())
                {
                    comsmeticEvents.Update(diff);

                    if(comsmeticEvents.ExecuteEvent() == EVENT_COSMETIC_EMOTE)
                    {
                        me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED);
                        comsmeticEvents.ScheduleEvent(EVENT_COSMETIC_EMOTE, urand(7, 15) * IN_MILLISECONDS);
                    }

                    return;
                }

                events.Update(diff);

                if(uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHRED_ARMOR:
                            me->CastSpell((Unit*)NULL, SPELL_SHRED_ARMOR, false);
                            events.ScheduleEvent(EVENT_SHRED_ARMOR, urand(8, 12) * IN_MILLISECONDS);
                            break;
                        case EVENT_SAW_BLADE:
                            me->CastSpell((Unit*)NULL, SPELL_SAW_BLADE, false);
                            events.ScheduleEvent(EVENT_SAW_BLADE, urand(6, 8) * IN_MILLISECONDS);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_lost_isles_good_bye_sweet_oil_invis_controller : public CreatureScript
{
    public:
        npc_lost_isles_good_bye_sweet_oil_invis_controller() : CreatureScript("npc_lost_isles_good_bye_sweet_oil_invis_controller") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            GO_FIRE = 202614,
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            void InitializeAI() override
            {
                me->setActive(true);
                std::list<GameObject*> gameobjectList;
                GetGameObjectListWithEntryInGrid(gameobjectList, me, GO_FIRE, 120.0f);

                for (auto go : gameobjectList)
                {
                    go->m_invisibility.AddFlag(INVISIBILITY_UNK4);
                    go->m_invisibility.SetValue(INVISIBILITY_UNK4, 4);
                    go->m_invisibilityDetect.AddFlag(INVISIBILITY_UNK4);
                    go->m_invisibilityDetect.SetValue(INVISIBILITY_UNK4, 4);
                    go->UpdateObjectVisibility();
                }
            }
        };
};

class go_lost_isles_big_red_button_qgbso : public GameObjectScript
{
    public:
        go_lost_isles_big_red_button_qgbso() : GameObjectScript("go_lost_isles_big_red_button_qgbso") {}

        enum eSpells
        {
            SPELL_SUMMON_EXPLOSION_BUNNY = 73888,
        };

        bool OnGossipHello(Player* player, GameObject* pGO) override
        {
            if (player->GetQuestStatus(QUEST_GOOD_BYE_SWEET_OIL) == QUEST_STATUS_INCOMPLETE)
                player->CastSpell(player, SPELL_SUMMON_EXPLOSION_BUNNY, false);

            return false;
        }
};

class npc_lost_isles_explosion_bunny_qgbso : public CreatureScript
{
    public:
        npc_lost_isles_explosion_bunny_qgbso() : CreatureScript("npc_lost_isles_explosion_bunny_qgbso") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            SPELL_EXPLOSION_1 = 73904,
            SPELL_EXPLOSION_2 = 73890,
            SPELL_EXPLOSION_3 = 73891,

            EVENT_EXPLOSION_2 = 1,
            EVENT_EXPLOSION_3 = 2
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            EventMap events;

            void IsSummonedBy(Unit* summoner) override
            {
                me->SetCustomVisibility(CUSTOM_VISIBILITY_SEER | CUSTOM_VISIBILITY_CREATURE, summoner->GetGUID());
                me->SetReactState(REACT_PASSIVE);
                me->CastSpell((Unit*)NULL, SPELL_EXPLOSION_1, false);
                events.ScheduleEvent(EVENT_EXPLOSION_2, 1 * IN_MILLISECONDS);
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_EXPLOSION_2:
                            me->CastSpell((Unit*)NULL, SPELL_EXPLOSION_2, false);
                            events.ScheduleEvent(EVENT_EXPLOSION_3, 1 * IN_MILLISECONDS);
                            break;
                        case EVENT_EXPLOSION_3:
                            me->CastSpell((Unit*)NULL, SPELL_EXPLOSION_3, false);
                            break;
                    }
                }
            }
        };
};

class npc_lost_isles_footbomb_uniform_qtsp : public CreatureScript
{
    public:
        npc_lost_isles_footbomb_uniform_qtsp() : CreatureScript("npc_lost_isles_footbomb_uniform_qtsp") {}

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        enum eEvents
        {
            ACTION_DONE            = 1,
            SPELL_EJECT_PASSENGERS = 68576
        };

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) {}

            EventMap events;

            void IsSummonedBy(Unit* summoner) override
            {
                me->GetMotionMaster()->MoveSplinePath(1, false, true, 17.0f);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DONE), me->m_Events.CalculateTime(me->GetSplineDuration()));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_DONE)
                    me->CastSpell(me, SPELL_EJECT_PASSENGERS, TRIGGERED_FULL_MASK);
            }
    };
};

class npc_lost_isles_goblin_captured_qev : public CreatureScript
{
    public:
        npc_lost_isles_goblin_captured_qev() : CreatureScript("npc_lost_isles_goblin_captured_qev") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            SPELL_CAGE      = 73926,
            SPELL_ROCKETS   = 73948,

            TALK_ROCKETS    = 0,

            ACTION_FLY      = 1
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            EventMap events;

            void InitializeAI() override
            {
                me->setActive(true);
                me->CastSpell(me, SPELL_CAGE, false);
            }

            void OnSpellClick(Unit* clicker, bool& result) override
            {
                if (result)
                {
                    if (Player* player = clicker->ToPlayer())
                    {
                        if (player->GetQuestStatus(QUEST_ESCAPE_VELOCITY) == QUEST_STATUS_INCOMPLETE)
                        {
                            Talk(TALK_ROCKETS, player->GetGUID(), true);
                            player->KilledMonsterCredit(me->GetEntry(), me->GetGUID());
                            me->CastSpell(me, SPELL_ROCKETS, false);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FLY), me->m_Events.CalculateTime(2000));
                        }
                    }
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_FLY)
                {
                    me->GetMotionMaster()->MoveJump(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 200.0f, 40.0f, 40.0f);
                    me->DespawnOrUnsummon(me->GetSplineDuration());
                }
            }
        };
};

class npc_lost_isles_candy_cane_qwkinca : public CreatureScript
{
    public:
        npc_lost_isles_candy_cane_qwkinca() : CreatureScript("npc_lost_isles_candy_cane_qwkinca") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum eSpells
        {
            SPELL_COSMETIC_HEARTBROKEN  = 62013,
            SPELL_HEARTBREAKER          = 75924,

            TALK_AGGRO                  = 0,
            TALK_HEARTBREAKER           = 1
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            bool heartBreaker;

            void Reset()
            {
                heartBreaker = false;
            };

            void EnterCombat(Unit* who) override
            {
                Talk(TALK_AGGRO, who->GetGUID());
                me->CastSpell(me, SPELL_COSMETIC_HEARTBROKEN, false);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!heartBreaker && me->HealthBelowPctDamaged(20, damage))
                {
                    heartBreaker = true;
                    Talk(TALK_HEARTBREAKER, attacker->GetGUID());
                    me->CastSpell((Unit*)NULL, SPELL_HEARTBREAKER, false);
                }
            }
        };
};

class npc_lost_isles_gallywix_docks_fighter_generic_ai : public CreatureScript
{
    public:
        npc_lost_isles_gallywix_docks_fighter_generic_ai() : CreatureScript("npc_lost_isles_gallywix_docks_fighter_generic_ai") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new npc_lost_isles_gallywix_docks_fighter_generic_aiAI(creature);
        }

        struct npc_lost_isles_gallywix_docks_fighter_generic_aiAI : public ScriptedAI
        {
            npc_lost_isles_gallywix_docks_fighter_generic_aiAI(Creature* c) : ScriptedAI(c) {}

            void InitializeAI()
            {
                me->setActive(true);
                Reset();
            }

            void Reset()
            {
                me->m_Events.AddEvent(new AggroEvent(me), me->m_Events.CalculateTime(0));
            };

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
                {
                    if (me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
                    {
                        damage = 0;
                        me->getThreatManager().addThreat(attacker, 0.f);
                    }
                }
                else
                {
                    if (Unit* victim = me->GetVictim())
                    {
                        if (victim->GetTypeId() == TYPEID_UNIT)
                        {
                            me->getThreatManager().resetAllAggro();
                            me->getThreatManager().addThreat(attacker, std::numeric_limits<float>::max());
                            AttackStart(attacker);
                        }
                    }
                }
            }
        };
};

class npc_lost_isles_trade_prince_gallywix_qtfc : public CreatureScript
{
    public:
        npc_lost_isles_trade_prince_gallywix_qtfc() : CreatureScript("npc_lost_isles_trade_prince_gallywix_qtfc") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            SPELL_CALL_A_METTING        = 81000,
            SPELL_REVENUE_STREAM        = 74005,
            SPELL_UNLOAD_TOXIC_ASSETS   = 74000,
            SPELL_REVENUE_STREAM_VISUAL = 74006,
            SPELL_YOURE_FIRED           = 74004,
            SPELL_DOWNIZING             = 74003,

            EVENT_CALL_A_METTING       = 1,
            EVENT_REVENUE_STREAM       = 2,
            EVENT_UNLOAD_TOXIC_ASSETS  = 3,
            EVENT_YOURE_FIRED          = 4,
            EVENT_DOWNIZING            = 5,
            EVENT_OUTRO_2              = 6,
            EVENT_OUTRO_3              = 7,
            EVENT_OUTRO_4              = 8,
            EVENT_DUMMY_TO_THRALL      = 9,
            EVENT_RESPAWN              = 10,
            EVENT_START_COMBAT         = 11,

            NPC_THRALL = 39594,

            TALK_AGGRO           = 0,
            TALK_REVENUE_STREAM  = 1,
            TALK_DOWNIZING       = 2,
            TALK_TOXIC           = 3,
            TALK_OUTRO_1         = 4,
            TALK_OUTRO_2         = 5,
            TALK_OUTRO_3         = 6,
            TALK_OUTRO_4         = 7,
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            EventMap comsmeticEvents;
            EventMap events;

            bool fightStarted;
            bool done;

            void Reset()
            {
                events.Reset();
                fightStarted = false;
                done = false;

                if (Unit* target = me->SelectNearestTarget(10.0f))
                    AttackStart(target);
            };

            void DoAction(int32 actionId) override
            {
                if (actionId == 1)
                {
                    Talk(TALK_OUTRO_4);
                    comsmeticEvents.ScheduleEvent(EVENT_RESPAWN, 5 * IN_MILLISECONDS);
                }
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealth() <= damage)
                {
                    damage = 0;
                    if (!done)
                    {
                        done = true;
                        Talk(TALK_OUTRO_1);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->SetReactState(REACT_PASSIVE);
                        me->getThreatManager().resetAllAggro();
                        me->CombatStop(true);
                        events.Reset();
                        me->GetMotionMaster()->MoveTargetedHome();

                        std::list<Player*> playerList;
                        GetPlayerListInGrid(playerList, me, 20.0f);
                        for (auto player : playerList)
                        {
                            if (player->GetQuestStatus(QUEST_FINAL_CONFRONTATION) == QUEST_STATUS_INCOMPLETE)
                                player->KilledMonsterCredit(me->GetEntry(), me->GetGUID());
                        }

                        comsmeticEvents.ScheduleEvent(EVENT_OUTRO_2, 4.4 * IN_MILLISECONDS);
                    }
                }

                if (attacker->GetTypeId() == TYPEID_UNIT && attacker->GetEntry() == NPC_THRALL)
                {
                    if (me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
                        damage = 0;
                }
                else
                {
                    if (Unit* victim = me->GetVictim())
                    {
                        if (victim->GetTypeId() == TYPEID_UNIT)
                        {
                            me->getThreatManager().resetAllAggro();
                            AttackStart(attacker);

                            if (!fightStarted)
                            {
                                fightStarted = true;
                                Talk(TALK_AGGRO, attacker->GetGUID());
                                events.ScheduleEvent(EVENT_START_COMBAT, 3 * IN_MILLISECONDS);
                            }
                        }
                    }
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (uint32 eventId = comsmeticEvents.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_OUTRO_2:
                            Talk(TALK_OUTRO_2);
                            comsmeticEvents.ScheduleEvent(EVENT_OUTRO_3, 9 * IN_MILLISECONDS);
                            break;
                        case EVENT_OUTRO_3:
                            Talk(TALK_OUTRO_3);
                            comsmeticEvents.ScheduleEvent(EVENT_DUMMY_TO_THRALL, 3 * IN_MILLISECONDS);
                            break;
                        case EVENT_DUMMY_TO_THRALL:
                            {
                                if (Creature* thrall = me->FindNearestCreature(NPC_THRALL, 20.0f))
                                    if (thrall->IsAIEnabled())
                                        thrall->AI()->DoAction(1);
                            }
                            break;
                        case EVENT_RESPAWN:
                            {
                                if (Creature* thrall = me->FindNearestCreature(NPC_THRALL, 20.0f))
                                    thrall->DespawnOrUnsummon();

                                me->DespawnOrUnsummon();
                            }
                            break;

                    }
                }

                comsmeticEvents.Update(diff);

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_START_COMBAT:
                            me->CastSpell((Unit*)NULL, SPELL_CALL_A_METTING, false);
                            events.ScheduleEvent(EVENT_DOWNIZING, 7 * IN_MILLISECONDS);
                            events.ScheduleEvent(EVENT_REVENUE_STREAM, 17 * IN_MILLISECONDS);
                            events.ScheduleEvent(EVENT_UNLOAD_TOXIC_ASSETS, 13 * IN_MILLISECONDS);
                            events.ScheduleEvent(EVENT_YOURE_FIRED, 3 * IN_MILLISECONDS);
                            break;
                        case EVENT_DOWNIZING:
                            {
                                Talk(TALK_DOWNIZING);
                                if (Creature* thrall = me->FindNearestCreature(NPC_THRALL, 20 * IN_MILLISECONDS))
                                    me->CastSpell(thrall, SPELL_DOWNIZING, false);
                                events.ScheduleEvent(EVENT_DOWNIZING, urand(25, 30) * IN_MILLISECONDS);
                            }
                            break;
                        case EVENT_REVENUE_STREAM:
                            Talk(TALK_REVENUE_STREAM);
                            me->CastSpell((Unit*)NULL, SPELL_REVENUE_STREAM, false);
                            me->CastSpell((Unit*)NULL, SPELL_REVENUE_STREAM_VISUAL, false);
                            events.ScheduleEvent(EVENT_REVENUE_STREAM, urand(17, 23) * IN_MILLISECONDS);
                            break;
                        case EVENT_UNLOAD_TOXIC_ASSETS:
                            Talk(TALK_TOXIC);
                            me->CastSpell((Unit*)NULL, SPELL_UNLOAD_TOXIC_ASSETS, false);
                            events.ScheduleEvent(EVENT_UNLOAD_TOXIC_ASSETS, urand(21, 25) * IN_MILLISECONDS);
                            break;
                        case EVENT_YOURE_FIRED:
                            me->CastSpell((Unit*)NULL, SPELL_YOURE_FIRED, false);
                            events.ScheduleEvent(EVENT_REVENUE_STREAM, urand(14, 17) * IN_MILLISECONDS);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_lost_isles_thrall_qtfc : public CreatureScript
{
    public:
        npc_lost_isles_thrall_qtfc() : CreatureScript("npc_lost_isles_thrall_qtfc") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum eSpells
        {
            SPELL_CALL_A_METTING  = 81000,
            SPELL_FORCE_OF_NATURE = 74023,
            SPELL_THUNDER         = 74021,
            SPELL_LAVA_BURST      = 74020,
            SPELL_CHAIN_LIGHTNING = 74019,

            EVENT_FORCE_OF_NATURE = 1,
            EVENT_THUNDER         = 2,
            EVENT_LAVA_BUTST      = 3,
            EVENT_CHAIN_LIGHTNING = 4,
            EVENT_TALK_OUTRO_2    = 5,
            EVENT_TALK_OUTRO_3    = 6,
            EVENT_TALK_OUTRO_4    = 7,
            EVENT_DUMMY_TO_PRINCE = 8,

            TALK_OUTRO_1 = 0,
            TALK_OUTRO_2 = 1,
            TALK_OUTRO_3 = 2,
            TALK_OUTRO_4 = 3,

            NPC_TRADE_PRINCE_GALLYWIX = 39582
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            EventMap comsmeticEvents;
            EventMap events;

            void Reset()
            {
                events.Reset();

                if (Unit* target = me->SelectNearestTarget(10.0f))
                    AttackStart(target);
            };

            void DoAction(int32 actionId) override
            {
                if (actionId == 1)
                {
                    Talk(TALK_OUTRO_1);
                    comsmeticEvents.ScheduleEvent(EVENT_TALK_OUTRO_2, 3 * IN_MILLISECONDS);
                }
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
                {
                    if (me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
                    {
                        damage = 0;
                        me->getThreatManager().addThreat(attacker, 0.f);
                    }
                }
                else
                {
                    if (Unit* victim = me->GetVictim())
                    {
                        if (victim->GetTypeId() == TYPEID_UNIT)
                        {
                            me->getThreatManager().resetAllAggro();
                            me->getThreatManager().addThreat(attacker, std::numeric_limits<float>::max());
                            AttackStart(attacker);
                        }
                    }
                }
            }

            void SpellHit(Unit* caster, const SpellInfo* spell) override
            {
                if (spell->Id == SPELL_CALL_A_METTING)
                {
                    events.ScheduleEvent(EVENT_FORCE_OF_NATURE, urand(20, 25) * IN_MILLISECONDS);
                    events.ScheduleEvent(EVENT_THUNDER, urand(10, 15) * IN_MILLISECONDS);
                    events.ScheduleEvent(EVENT_LAVA_BUTST, urand(2, 3) * IN_MILLISECONDS);
                    events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(2, 3) * IN_MILLISECONDS);
                }
            }

            void UpdateAI(uint32 diff) override
            {

                if (uint32 eventId = comsmeticEvents.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_TALK_OUTRO_2:
                            Talk(TALK_OUTRO_2);
                            comsmeticEvents.ScheduleEvent(EVENT_TALK_OUTRO_3, 5 * IN_MILLISECONDS);
                            break;
                        case EVENT_TALK_OUTRO_3:
                            Talk(TALK_OUTRO_3);
                            comsmeticEvents.ScheduleEvent(EVENT_TALK_OUTRO_4, 8 * IN_MILLISECONDS);
                            break;
                        case EVENT_TALK_OUTRO_4:
                            Talk(TALK_OUTRO_4);
                            comsmeticEvents.ScheduleEvent(EVENT_DUMMY_TO_PRINCE, 8 * IN_MILLISECONDS);
                            break;
                        case EVENT_DUMMY_TO_PRINCE:
                            {
                                if (Creature* prince = me->FindNearestCreature(NPC_TRADE_PRINCE_GALLYWIX, 20.0f))
                                    if (prince->IsAIEnabled())
                                        prince->AI()->DoAction(1);
                            }
                            break;
                    }
                }

                comsmeticEvents.Update(diff);
                events.Update(diff);

                if (!UpdateVictim())
                    return;

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FORCE_OF_NATURE:
                            me->CastSpell((Unit*)NULL, SPELL_FORCE_OF_NATURE, false);
                            events.ScheduleEvent(EVENT_FORCE_OF_NATURE, urand(20, 25) * IN_MILLISECONDS);
                            break;
                        case EVENT_THUNDER:
                            me->CastSpell((Unit*)NULL, SPELL_THUNDER, false);
                            events.ScheduleEvent(EVENT_THUNDER, urand(10, 15) * IN_MILLISECONDS);
                            break;
                        case EVENT_LAVA_BUTST:
                            me->CastSpell((Unit*)NULL, SPELL_LAVA_BURST, false);
                            events.ScheduleEvent(EVENT_LAVA_BUTST, urand(2, 3) * IN_MILLISECONDS);
                            break;
                        case EVENT_CHAIN_LIGHTNING:
                            me->CastSpell((Unit*)NULL, SPELL_CHAIN_LIGHTNING, false);
                            events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(2, 3) * IN_MILLISECONDS);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_lost_isles_wirldwind_qfc : public CreatureScript
{
    public:
        npc_lost_isles_wirldwind_qfc() : CreatureScript("npc_lost_isles_wirldwind_qfc") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum eEvents
        {
            EVENT_RANDOM_MOVEMENT = 1
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            EventMap events;

            void InitializeAI() override
            {
                events.ScheduleEvent(EVENT_RANDOM_MOVEMENT, 1 * IN_MILLISECONDS);
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_RANDOM_MOVEMENT)
                {
                    me->GetMotionMaster()->MoveRandom(12.0f);
                    events.ScheduleEvent(EVENT_RANDOM_MOVEMENT, urand(4, 6) * IN_MILLISECONDS);
                }
            }
        };
};

class npc_lost_isles_ultimate_footbomb_uniform_qfc : public CreatureScript
{
    public:
        npc_lost_isles_ultimate_footbomb_uniform_qfc() : CreatureScript("npc_lost_isles_ultimate_footbomb_uniform_qfc") {}

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        enum eSpells
        {
            SPELL_EJECT_PASSENGERS = 68576,
            SPEL_EXIT              = 74017
        };

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) {}

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealth() <= damage)
                {
                    damage = 0;
                    me->CastSpell(me, SPELL_EJECT_PASSENGERS, TRIGGERED_FULL_MASK);

                    if (me->ToTempSummon())
                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            summoner->CastSpell(summoner, SPEL_EXIT, false);

                    attacker->Kill(me);
                }
            }
        };
};

class npc_lost_isles_brute_overseer_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_brute_overseer_lost_isles() : CreatureScript("npc_lost_isles_brute_overseer_lost_isles") {}

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        enum eTalks
        {
            TALK_AGGRO = 0
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            void EnterCombat(Unit* who) override
            {
                Talk(TALK_AGGRO);
            }
        };
};

const float VehicleProtectionPositions[7][4] =
{
    { 1171.520f, 1095.987f, 119.364f, 3.896f },
    { 868.186f, 2744.018f, 122.165f, 5.787f }
};

class spell_lost_isles_vehicle_protection_lost_isles : public SpellScriptLoader
{
    public:
        spell_lost_isles_vehicle_protection_lost_isles() : SpellScriptLoader("spell_lost_isles_vehicle_protection_lost_isles") { }

        enum eSpells
        {
            SPELL_SASSYS_FLYING_MACHINE = 73137,
            SPELL_SLING_ROCKET          = 68805
        };

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void CalcPeriodic(AuraEffect const* /*aurEff*/, bool& isPeriodic, int32& amplitude)
            {
                isPeriodic = true;
                amplitude = 2.5 * IN_MILLISECONDS;
            }

            void HandleDummyTick(AuraEffect const* aurEff)
            {
                Player* owner = GetOwner()->ToPlayer();

                if (!owner)
                    return;

                if (!owner->GetVehicle())
                {
                    switch (aurEff->GetSpellInfo()->Id)
                    {
                        case SPELL_SASSYS_FLYING_MACHINE:
                            owner->NearTeleportTo(VehicleProtectionPositions[0][0], VehicleProtectionPositions[0][1], VehicleProtectionPositions[0][2], VehicleProtectionPositions[0][3]);
                            break;
                        case SPELL_SLING_ROCKET:
                            owner->NearTeleportTo(VehicleProtectionPositions[1][0], VehicleProtectionPositions[1][1], VehicleProtectionPositions[1][2], VehicleProtectionPositions[1][3]);
                            break;
                    }

                    owner->RemoveAura(aurEff->GetSpellInfo()->Id);
                }
            }

            void Register() override
            {
                DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(aura_script_impl::CalcPeriodic, EFFECT_1, SPELL_AURA_DUMMY);
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleDummyTick, EFFECT_1, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class npc_lost_isles_korkron_loyalist_lost_isles : public CreatureScript
{
    public:
        npc_lost_isles_korkron_loyalist_lost_isles() : CreatureScript("npc_lost_isles_korkron_loyalist_lost_isles") {}

        enum eSpells
        {
            SPELL_MESSAGE_FOR_GARROSH_ACCEPT = 74032,
        };

        bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
        {
            if (quest->GetQuestId() == QUEST_MESSAGE_FOR_GARROSH)
                player->CastSpell(player, SPELL_MESSAGE_FOR_GARROSH_ACCEPT, false);

            return true;
        }
};

class npc_lost_isles_battleworg_qmtg : public CreatureScript
{
    public:
        npc_lost_isles_battleworg_qmtg() : CreatureScript("npc_lost_isles_battleworg_qmtg") {}

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            ACTION_DONE             = 1,
            SPELL_EJECT_PASSENGERS  = 68576
        };

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) {}

            EventMap events;

            void IsSummonedBy(Unit* summoner) override
            {
                me->GetMotionMaster()->MoveSplinePath(1, false, true, 13.0f);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DONE), me->m_Events.CalculateTime(me->GetSplineDuration()));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_DONE)
                    me->CastSpell(me, SPELL_EJECT_PASSENGERS, TRIGGERED_FULL_MASK);
            }
        };
};

class npc_lost_isles_chip_endale_qtfwthh : public CreatureScript
{
    public:
        npc_lost_isles_chip_endale_qtfwthh() : CreatureScript("npc_lost_isles_chip_endale_qtfwthh") {}

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum eSpells
        {
            SPELL_FULL_MONTE   = 75968,
            SPELL_HEART_BROKEN = 62013,

            TALK_AGGRO          = 0
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            bool fullMonte;

            void Reset()
            {
                fullMonte = false;
            };

            void EnterCombat(Unit* who) override
            {
                Talk(TALK_AGGRO, who->GetGUID());
                me->CastSpell(me, SPELL_HEART_BROKEN, false);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!fullMonte && me->HealthBelowPctDamaged(20, damage))
                {
                    fullMonte = true;
                    me->CastSpell((Unit*)NULL, SPELL_FULL_MONTE, false);
                }
            }
        };
};

class npc_lost_isles_train_a_tron_deluxe : public CreatureScript
{
    public:
        npc_lost_isles_train_a_tron_deluxe() : CreatureScript("npc_lost_isles_train_a_tron_deluxe") {}

        enum eMisc
        {
            MENU_TRAIN_A_TRON = 12002    
        };

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
        {
            player->PlayerTalkClass->ClearMenus();

            switch (action)
            {
                case GOSSIP_ACTION_TRADE:
                    player->GetSession()->SendListInventory(creature->GetGUID());
                    break;
                case GOSSIP_ACTION_INFO_DEF + 1:
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TRAINER, "Alchemy", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 3);
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TRAINER, "Blacksmithing", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 4);
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TRAINER, "Enchanting", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 5);
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TRAINER, "Engineering", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 6);
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TRAINER, "Herbalism", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 7);
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TRAINER, "Inscription", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 8);
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TRAINER, "Jewelcrafting", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 9);
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TRAINER, "Leatherworking", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 10);
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TRAINER, "Mining", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 11);
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TRAINER, "Skinning", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 12);
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TRAINER, "Tailoring", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 13);
                    player->SEND_GOSSIP_MENU(MENU_TRAIN_A_TRON, creature->GetGUID());
                    break;
                case GOSSIP_ACTION_INFO_DEF + 2:
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TRAINER, "Cooking", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 14);
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TRAINER, "First Aid", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 15);
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TRAINER, "Fishing", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 16);
                    player->SEND_GOSSIP_MENU(MENU_TRAIN_A_TRON, creature->GetGUID());
                    break;
                case GOSSIP_ACTION_INFO_DEF + 3:
                    SendTrainerList(player, creature, SKILL_ALCHEMY, 2275);
                    break;
                case GOSSIP_ACTION_INFO_DEF + 4:
                    SendTrainerList(player, creature, SKILL_BLACKSMITHING, 2020);
                    break;
                case GOSSIP_ACTION_INFO_DEF + 5:
                    SendTrainerList(player, creature, SKILL_ENCHANTING, 7414);
                    break;
                case GOSSIP_ACTION_INFO_DEF + 6:
                    SendTrainerList(player, creature, SKILL_ENGINEERING, 4039);
                    break;
                case GOSSIP_ACTION_INFO_DEF + 7:
                    SendTrainerList(player, creature, SKILL_HERBALISM, 2372);
                    break;
                case GOSSIP_ACTION_INFO_DEF + 8:
                    SendTrainerList(player, creature, SKILL_INSCRIPTION, 45375);
                    break;
                case GOSSIP_ACTION_INFO_DEF + 9:
                    SendTrainerList(player, creature, SKILL_JEWELCRAFTING, 25245);
                    break;
                case GOSSIP_ACTION_INFO_DEF + 10:
                    SendTrainerList(player, creature, SKILL_LEATHERWORKING, 2155);
                    break;
                case GOSSIP_ACTION_INFO_DEF + 11:
                    SendTrainerList(player, creature, SKILL_MINING, 2581);
                    break;
                case GOSSIP_ACTION_INFO_DEF + 12:
                    SendTrainerList(player, creature, SKILL_SKINNING, 8615);
                    break;
                case GOSSIP_ACTION_INFO_DEF + 13:
                    SendTrainerList(player, creature, SKILL_TAILORING, 3911);
                    break;
                case GOSSIP_ACTION_INFO_DEF + 14:
                    SendTrainerList(player, creature, SKILL_COOKING, 2551);
                    break;
                case GOSSIP_ACTION_INFO_DEF + 15:
                    SendTrainerList(player, creature, SKILL_FIRST_AID, 3279);
                    break;
                case GOSSIP_ACTION_INFO_DEF + 16:
                    SendTrainerList(player, creature, SKILL_FISHING, 7733);
                    break;
            }

            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_VENDOR, "Access profession vending machine", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_TRADE);
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'd like to purchase primary profession training.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'd like to purchase secondary profession training.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
            player->SEND_GOSSIP_MENU(MENU_TRAIN_A_TRON, creature->GetGUID());

            return true;
        }

        void SendTrainerList(Player* player, Creature* creature, uint32 reqSkill, uint32 initialLearnSpellEntry)
        {
            std::string strTitle = player->GetSession()->GetTrinityString(LANG_NPCINFO_TRAINER);

            TrainerSpellData const* trainer_spells = creature->GetTrainerSpells();

            if (!trainer_spells)
                return;

            if (!player->GetFreePrimaryProfessionPoints())
                initialLearnSpellEntry = 0;

            WorldPacket data(SMSG_TRAINER_LIST, 8 + 4 + 4 + 4 + trainer_spells->spellList.size() * 38 + strTitle.size() + 1);
            data << creature->GetGUID();
            data << uint32(trainer_spells->trainerType);
            data << uint32(1);

            size_t count_pos = data.wpos();
            data << uint32(trainer_spells->spellList.size());

            uint32 count = 0;

            for (TrainerSpellMap::const_iterator itr = trainer_spells->spellList.begin(); itr != trainer_spells->spellList.end(); ++itr)
            {
                TrainerSpell const* tSpell = &itr->second;

                TrainerSpellState state = player->GetTrainerSpellState(tSpell);

                if (tSpell->spell != initialLearnSpellEntry && tSpell->reqSkill != reqSkill)
                    continue;

                data << uint32(tSpell->spell);
                data << uint8(state);
                data << uint32(tSpell->spellCost);

                data << uint8(tSpell->reqLevel);
                data << uint32(tSpell->reqSkill);
                data << uint32(tSpell->reqSkillValue);

                data << uint32(0);
                data << uint32(0);
                data << uint32(0);

                data << uint32(0);

                ++count;
            }

            data << strTitle;

            data.put<uint32>(count_pos, count);
            player->GetSession()->SendPacket(&data);
            return;
        }

        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* c) : ScriptedAI(c) {}

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (attacker->GetTypeId() == TYPEID_UNIT && !attacker->ToCreature()->IsPet())
                {
                    if (me->GetHealth() < me->GetMaxHealth() || me->GetHealth() <= damage)
                    {
                        damage = 0;
                        me->getThreatManager().addThreat(attacker, 0.f);
                    }
                }
            }
        };
};

class spell_lost_isles_ultimate_footbomb_uniform_ability : public SpellScriptLoader
{
    public:
        spell_lost_isles_ultimate_footbomb_uniform_ability() : SpellScriptLoader("spell_lost_isles_ultimate_footbomb_uniform_ability") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            SpellCastResult CheckCast()
            {
                if (Unit* target = GetExplTargetUnit())
                    if (target->GetEntry() == 39582)
                        return SPELL_CAST_OK;

                return SPELL_FAILED_BAD_TARGETS;
            }

            void Register()
            {
                OnCheckCast += SpellCheckCastFn(spell_script_impl::CheckCast);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_lost_isles()
{
    // Creatures fist island
    new npc_lost_isles_pterrordax_scavenger();
    new npc_lost_isles_bomb_throwing_monkey();
    new npc_lost_isles_evol_fingers_beach();
    new npc_lost_isles_bamm_megabomb_beach();
    new npc_lost_isles_prince_gallywix_beach();
    new npc_lost_isles_maxx_avalanche_beach();
    new npc_lost_isles_coach_crosschek_beach();
    new npc_lost_isles_trade_prince_gallywix_qgep();
    new npc_lost_isles_captured_goblin();
    new npc_lost_isles_geargrinder_gizmo_qgep();
    new npc_lost_isles_sassy_hardwrench_qgosb();
    new npc_lost_isles_frightened_miner_qmt();
    new npc_lost_isles_foreman_dampwick_qmt();
    new npc_lost_isles_pygmy_witchdoctor_qmt();
    new npc_lost_isles_kilag_gorefang_qww();
    new npc_lost_isles_orc_scout_qww();
    new npc_lost_isles_poison_spitter_qww();
    new npc_lost_isles_ww_channel_bunny();
    new npc_lost_isles_stangle_vine_qww();
    new npc_lost_isles_aggra_qbta();
    new npc_lost_isles_kilag_gorefang_qii();
    new npc_lost_isles_orc_scout_qii();
    new npc_lost_isles_si_assasin_qii();
    new npc_lost_isles_bastia_qttc();
    new npc_lost_isles_generic_qgttg();
    new npc_lost_isles_gyrochoppa_questgiver_qpc();
    new npc_lost_isles_gyrochoppa_vehicle_qpc();
    new npc_lost_isles_arcane_wizard_qpc();
    new npc_lost_isles_thrall_qmmut();
    new npc_lost_isles_thrall_qwr();
    new npc_lost_isles_cyclone_of_elements_qwr();
    new npc_lost_isles_inisible_stalker_qwr();
    new npc_lost_isles_sassy_hardwrench_quua();
    new npc_lost_isles_trade_prince_gallywix_quua();
    new npc_lost_isles_sling_rocket_quua();
    new npc_lost_isles_foreman_dampwick_qitib();
    new npc_lost_isles_maxx_avalanche_wild_overlook();
    new npc_lost_isles_evol_fingers_wild_overlook();
    new npc_lost_isles_gyrochoppa_pilot_qgttg();
    new npc_lost_isles_terraptor_matriarch_lost_isles();

    // Creatures second island
    new npc_lost_isles_evol_fingers_town_in_one_box();
    new npc_lost_isles_maxx_avalanche_town_in_one_box();
    new npc_lost_isles_foreman_dampwick_qhny();
    new npc_lost_isles_hobart_grapplehammer_qcc();
    new npc_lost_isles_wild_clucker_qcc();
    new npc_lost_isles_bamm_megabomb_qtu();
    new npc_lost_isles_wild_clucker_egg_qtu();
    new npc_lost_isles_spiny_raptor_qtu();
    new npc_lost_isles_ravenous_lurker_lost_isles();
    new npc_lost_isles_the_hammer_lost_isles();
    new npc_lost_isles_megachicken_qbee();
    new npc_lost_isles_mechashark_xteam_qgisc();
    new npc_lost_isles_assistant_greely_qgisc();
    new npc_lost_isles_megs_dreadshredder_lost_isles();
    new npc_lost_isles_brett_mcquid_lost_isles();
    new npc_lost_isles_naga_hatchling_qiip();
    new npc_lost_isles_naga_hatching_summon_qiip();
    new npc_lost_isles_ace_qsoe();
    new npc_lost_isles_faceless_of_darkness_qsoe();
    new npc_lost_isles_vashjelan_siren_lost_isles();
    new npc_lost_isles_izzy_lost_isles();
    new npc_lost_isles_oomlot_warrior_lost_isles();
    new npc_lost_isles_sassy_hardwrench_lost_isles();
    new npc_lost_isles_town_in_one_box_generic_ai_lost_isles();
    new npc_lost_isles_warrior_matic_nx_lost_isles();
    new npc_lost_isles_oomlot_shaman_lost_isles();
    new npc_lost_isles_goblin_captive_lost_isles();
    new npc_lost_isles_goblin_zombie_qzvsbb();
    new npc_lost_isles_gaahl_qzvsbb();
    new npc_lost_isles_malmo_qzvsbb();
    new npc_lost_isles_teloch_qzvsbb();
    new npc_lost_isles_volcanoth_champion();
    new npc_lost_isles_volcanoth_lost_isles();
    new npc_lost_isles_volcanoth_dead_explosion_bunny_lost_isles();
    new npc_lost_isles_sassy_hardwrench_qvolcanoth_lost_isles();
    new npc_lost_isles_flying_bomber_qof();
    new npc_lost_isles_gnomeregan_stealth_flighter_lost_isles();
    new npc_lost_isles_alliance_paratrooper_lost_isles();
    new npc_lost_isles_aggra_lost_isles_wl();
    new npc_lost_isles_pride_of_kezan_qtpok();
    new npc_lost_isles_kilag_gorefang_qlr();
    new npc_lost_isles_bastia_qlr();
	new npc_lost_isles_slinky_sharpshiv_lost_isles();
    new npc_lost_isles_assistant_greely_summoned_lost_isles();
    new npc_lost_isles_quest_morale_boost_generic_ai_lost_isles();
    new npc_lost_isles_free_their_minds_follower("npc_lost_isles_free_their_minds_follower_ace", 0);
    new npc_lost_isles_free_their_minds_follower("npc_lost_isles_free_their_minds_follower_izzy", 1);
    new npc_lost_isles_free_their_minds_follower("npc_lost_isles_free_their_minds_follower_goober", 2);
    new npc_lost_isles_blastshadow_the_brutemaster_lost_isles();
    new npc_lost_isles_mine_cart_qwmcr();
    new npc_lost_isles_mine_cart_questgiver_qwmcr();
    new npc_lost_isles_steamwheedle_shark_qss();
    new npc_lost_isles_good_bye_sweet_oil_invis_controller();
    new npc_lost_isles_explosion_bunny_qgbso();
    new npc_lost_isles_footbomb_uniform_qtsp();
    new npc_lost_isles_goblin_captured_qev();
    new npc_lost_isles_candy_cane_qwkinca();
    new npc_lost_isles_gallywix_docks_fighter_generic_ai();
    new npc_lost_isles_trade_prince_gallywix_qtfc();
    new npc_lost_isles_wirldwind_qfc();
    new npc_lost_isles_thrall_qtfc();
    new npc_lost_isles_ultimate_footbomb_uniform_qfc();
    new npc_lost_isles_brute_overseer_lost_isles();
    new npc_lost_isles_battleworg_qmtg();
    new npc_lost_isles_korkron_loyalist_lost_isles();
    new npc_lost_isles_chip_endale_qtfwthh();
	new npc_lost_isles_train_a_tron_deluxe();
	new npc_lost_isles_b_c_eliminator_lost_isles();

    // Gameobjects fist island
    new go_lost_isles_rocket_sling_quua();

    // Gameobject second island
    new go_lost_isles_mechashark_xsteam_controller_qgisc();
    new go_lost_isles_naga_banner_qbcr();
    new go_lost_isles_big_red_button_qgbso();

    // Spells fist island
    new spell_lost_isles_goblin_escape_pods_summons_controller();
    new spell_lost_isles_summon_dead_goblin_survivor();
    new spell_lost_isles_thermohydratic_flippers_periodic();
    new spell_lost_isles_exploding_bananas_qmb();
    new spell_lost_isles_ktc_snapflash_qctu();
    new spell_lost_isles_ktc_snapflash_effect_qctu();
    new spell_lost_isles_weed_whacker_qww();
    new spell_lost_isles_cyclone_of_elements_qwr_periodic();
    new spell_lost_isles_town_in_a_box_plunger();
    new spell_lost_isles_despawn_orc_scout_qii();
	new spell_lost_isles_despawn_bunny_qww();

    // Spells second island
    new spell_lost_isles_mechashark_water_controller_qgisc();
    new spell_lost_isles_despawn_nagas_qipp();
    new spell_lost_isles_super_booster_rocket_boots_qzvsbrb();
    new spell_lost_isles_volcanoth_kill_credit_qvolcanoth();
    new spell_lost_isles_bootzooka_qvolcanoth();
    new spell_lost_isles_fire_jet_periodic_qvolcanoth();
    new spell_lost_isles_quest_old_friends_accept();
    new spell_lost_isles_despawn_flying_bomber_qof();
    new spell_lost_isles_leaving_area_warring_qtpok();
    new spell_lost_isles_on_exit_qwmcr();
    new spell_lost_isles_abandon_quest_check_qwmcr();
    new spell_lost_isles_vehicle_protection_lost_isles();
    new spell_lost_isles_ultimate_footbomb_uniform_ability();
}

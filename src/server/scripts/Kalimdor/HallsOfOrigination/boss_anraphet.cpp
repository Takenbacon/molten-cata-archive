#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "ScriptedSmoothEscortAI.h"
#include "ScriptedGossip.h"
#include "halls_of_origination.h"

class boss_anraphet : public CreatureScript
{
    public:
        boss_anraphet() : CreatureScript("boss_anraphet") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_ANRAPHET) { }

            enum
            {
                EVENT_OMEGA_STANCE                  = 1,
                EVENT_OMEGA_STANCE_AFTER_CAST       = 2,
                EVENT_ALPHA_BEAMS                   = 3,
                EVENT_CRUMBLING_RUIN                = 4,
                EVENT_NEMESIS_STRIKE                = 5,
                EVENT_INTRO_SAY                     = 6,
                EVENT_INTRO_SLAY_TROGG              = 7,
                EVENT_INTRO_ACTIVATED               = 8,
                EVENT_START_WALK                    = 9,
                EVENT_DONE_WALK                     = 10,

                SPELL_ALPHA_BEAMS                   = 76912,
                SPELL_ALPHA_BEAMS_PERIODIC          = 76184,
                SPELL_DESTRUCTION_PROTOCOL          = 77437,
                SPELL_OMEGA_STANCE                  = 77106,
                SPELL_OMEGA_STANCE_PERIODIC         = 75622,
                SPELL_OMEGA_STANCE_SPIDER_EFFECT    = 77127,
                SPELL_CRUMBLING_RUIN                = 75609,
                SPELL_CRUMBLING_RUIN_H              = 91206,
                SPELL_NEMESIS_STRIKE                = 75604,

                NPC_ALPHA_BEAM                      = 41144,
                NPC_OMEGA_STANCE                    = 41194,

                ANRAPHET_YELL_DIED                  = 0,
                ANRAPHET_YELL_INTRO                 = 1,
                ANRAPHET_YELL_KILL_PLAYER           = 2,
                ANRAPHET_YELL_ALFA                  = 3,
                ANRAPHET_YELL_OMEGA                 = 4,
                ANRAPHET_YELL_START                 = 5,
            };

            EventMap intro_event;
            ObjectGuid omegaGUID;

            void InitializeAI()
            {
                me->setActive(true);
                Reset();
            }

            void Reset()
            {
                if (Creature* omega = Unit::GetCreature(*me, omegaGUID))
                    omega->DespawnOrUnsummon();

                _Reset();
                omegaGUID.Clear();
                intro_event.Reset();
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == DATA_START_EVENT && data == IN_PROGRESS)
                    intro_event.ScheduleEvent(EVENT_START_WALK, 12000);
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_ALPHA_BEAMS, 5000);
                events.ScheduleEvent(EVENT_NEMESIS_STRIKE, urand(2000, 10000));
            }

            void KilledUnit(Unit* who)
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    Talk(ANRAPHET_YELL_KILL_PLAYER);
            }

            void JustSummoned(Creature* summoned)
            {
                summons.Summon(summoned);

                switch (summoned->GetEntry())
                {
                    case NPC_OMEGA_STANCE:
                        summoned->SetCanFly(true);
                        omegaGUID = summoned->GetGUID();
                        break;
                    case NPC_ALPHA_BEAM:
                        {
                            summoned->SetControlled(true, UNIT_STATE_STUNNED);
                            me->InterruptNonMeleeSpells(false);
                            me->CastSpell(summoned, SPELL_ALPHA_BEAMS, false);

                            if (IsHeroic())
                                summoned->AddAura(91205, summoned);
                        }
                        break;
                }
            }

            void JustDied(Unit* /*who*/)
            {
                _JustDied();
                intro_event.Reset();
                Talk(ANRAPHET_YELL_DIED);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_CRUMBLING_RUIN);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_CRUMBLING_RUIN_H);

                if (Creature* omega = Unit::GetCreature(*me, omegaGUID))
                    omega->DespawnOrUnsummon();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                {
                    intro_event.Update(diff);

                    if (uint32 eventId = intro_event.ExecuteEvent())
                    {
                        switch (eventId)
                        {
                            case EVENT_START_WALK:
                                me->GetMotionMaster()->MoveSplinePath(0);
                                intro_event.ScheduleEvent(EVENT_DONE_WALK, me->GetSplineDuration());
                                break;
                            case EVENT_DONE_WALK:
                            {
                                 Position pos;
                                 me->GetPosition(&pos);
                                 me->SetHomePosition(pos);
                                 intro_event.ScheduleEvent(EVENT_INTRO_SAY, 2000);
                            }
                                break;
                            case EVENT_INTRO_SAY:
                                Talk(ANRAPHET_YELL_INTRO);
                                intro_event.ScheduleEvent(EVENT_INTRO_SLAY_TROGG, 11000);
                                break;
                            case EVENT_INTRO_SLAY_TROGG:
                                me->CastSpell(me, SPELL_DESTRUCTION_PROTOCOL, false);
                                intro_event.ScheduleEvent(EVENT_INTRO_ACTIVATED, 3000);
                                break;
                            case EVENT_INTRO_ACTIVATED:
                                me->SetReactState(REACT_AGGRESSIVE);
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                me->setActive(false);
                                break;
                        }
                    }

                    return;
                }

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_OMEGA_STANCE:
                            Talk(ANRAPHET_YELL_OMEGA);
                            me->SetReactState(REACT_PASSIVE);
                            AttackStop();
                            me->CastSpell(me, SPELL_OMEGA_STANCE, false);
                            me->CastSpell(me, SPELL_OMEGA_STANCE_PERIODIC, false);
                            events.ScheduleEvent(EVENT_OMEGA_STANCE_AFTER_CAST, 8000);
                            break;
                        case EVENT_OMEGA_STANCE_AFTER_CAST:
                            {
                                if (Creature* omega = Unit::GetCreature(*me, omegaGUID))
                                    omega->RemoveAllAuras();

                                omegaGUID.Clear();
                                me->SetReactState(REACT_AGGRESSIVE);
                                events.ScheduleEvent(EVENT_CRUMBLING_RUIN, urand(1000, 5000));
                                events.ScheduleEvent(EVENT_ALPHA_BEAMS, urand(10000, 15000));
                            }
                            break;
                        case EVENT_ALPHA_BEAMS:
                            Talk(ANRAPHET_YELL_ALFA);
                            me->CastSpell(me, SPELL_ALPHA_BEAMS_PERIODIC, false);
                            events.ScheduleEvent(EVENT_OMEGA_STANCE, urand(25000, 35000));
                            events.ScheduleEvent(EVENT_CRUMBLING_RUIN, urand(14000, 17000));
                            break;
                        case EVENT_CRUMBLING_RUIN:
                            me->CastSpell(me, SPELL_CRUMBLING_RUIN, false);
                            break;
                        case EVENT_NEMESIS_STRIKE:
                            me->CastSpell(me->GetVictim(), SPELL_NEMESIS_STRIKE, false);
                            events.ScheduleEvent(EVENT_NEMESIS_STRIKE, urand(10000, 20000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_anraphet_summon_omega_stance : public SpellScriptLoader
{
        public:
            spell_anraphet_summon_omega_stance() : SpellScriptLoader("spell_anraphet_summon_omega_stance") { }

        private:
            class spell_script_impl : public SpellScript
            {
                PrepareSpellScript(spell_script_impl);

                void ModDestHeight(SpellEffIndex /*effIndex*/)
                {
                    static Position const offset = {0.0f, 0.0f, 30.0f, 0.0f};
                    const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
                    GetHitDest()->RelocateOffset(offset);
                }

                void Register()
                {
                    OnEffectHit += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
                }
            };

            SpellScript* GetSpellScript() const
            {
                return new spell_script_impl();
            }
};

enum
{
    ACTION_DESPAWN_BUBBLE_BOUND = 2,
    SPELL_BUBBLE_BOUND_DESPAWN  = 77339,
};

class boss_water_warden : public CreatureScript
{
    public:
        boss_water_warden() : CreatureScript("boss_water_warden") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_WATER_WARDEN) { }

            enum
            {
                EVENT_BUBBLE_BOUND  = 1,

                SPELL_BUBBLE_BOUND  = 77335,
                SPELL_AQUA_BOMB     = 77349,

                NPC_WATER_BUBBLE    = 41257,
            };

            GuidList bubbleGUID;

            void InitializeAI()
            {
                me->setActive(true);
                Reset();
            }

            void Reset()
            {
                _Reset();
                DespawnBubble();
            }

            void DespawnBubble()
            {
                for (GuidList::const_iterator itr = bubbleGUID.begin(); itr != bubbleGUID.end(); ++itr)
                    if (Creature* bubble = Unit::GetCreature(*me, *itr))
                        bubble->CastSpell(bubble, SPELL_BUBBLE_BOUND_DESPAWN, false);

                bubbleGUID.clear();
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                me->CastSpell(me, SPELL_AQUA_BOMB, false);
                events.ScheduleEvent(EVENT_BUBBLE_BOUND, 1000);
            }

            void JustSummoned(Creature* summoned)
            {
                if (summoned->GetEntry() == NPC_WATER_BUBBLE)
                    bubbleGUID.push_back(summoned->GetGUID());
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_DESPAWN_BUBBLE_BOUND)
                    events.ScheduleEvent(EVENT_BUBBLE_BOUND, urand(5000, 10000));
            }

            void JustDied(Unit* /*who*/)
            {
                _JustDied();
                DespawnBubble();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_BUBBLE_BOUND)
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 40.0f, true))
                        me->CastSpell(target, SPELL_BUBBLE_BOUND, false);

                DoMeleeAttackIfReady();
            }
        };
};

class npc_anraphet_bubble_bound : public CreatureScript
{
    public:
        npc_anraphet_bubble_bound() : CreatureScript("npc_anraphet_bubble_bound") { }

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
                EVENT_CHECK_SUMMONER_STATE  = 2,
                SPELL_BUBBLE_BOUND_AURA     = 77336,
            };

            bool died;
            EventMap events;

            void InitializeAI()
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* warden = Unit::GetCreature(*me, instance->GetGuidData(DATA_WATER_WARDEN)))
                        if (warden->IsAIEnabled())
                            warden->AI()->JustSummoned(me);

                me->SetInCombatWithZone();
                me->SetCanFly(true);
                died = false;
                events.ScheduleEvent(EVENT_CHECK_SUMMONER_STATE, 5000);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    damage = 0;

                    if (!died)
                    {
                        died = true;
                        me->CastSpell(me, SPELL_BUBBLE_BOUND_DESPAWN, false);
                    }
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_CHECK_SUMMONER_STATE)
                {
                    if (me->IsSummon())
                    {
                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        {
                            if (summoner->HasAura(SPELL_BUBBLE_BOUND_AURA))
                            {
                                events.ScheduleEvent(EVENT_CHECK_SUMMONER_STATE, 5000);
                                return;
                            }
                        }
                    }

                    me->DespawnOrUnsummon();
                }
            }
        };
};

class spell_anraphet_bubble_bound_spawn_effect : public SpellScriptLoader
{
    public:
        spell_anraphet_bubble_bound_spawn_effect() : SpellScriptLoader("spell_anraphet_bubble_bound_spawn_effect") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                static Position const offset = {0.0f, 0.0f, 1.8f, 0.0f};
                const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
                GetHitDest()->RelocateOffset(offset);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_anraphet_bubble_bound_despawn_effect : public SpellScriptLoader
{
    public:
        spell_anraphet_bubble_bound_despawn_effect() : SpellScriptLoader("spell_anraphet_bubble_bound_despawn_effect") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ReleaseSummoner(SpellEffIndex /*effIndex*/)
            {
                enum
                {
                    SPELL_BUBBLE_BOUND_AURA = 77336,
                };

                Unit* caster = GetCaster();
                Creature* bubble = caster ? caster->ToCreature() : NULL;

                if (!bubble)
                    return;

                if (bubble->IsSummon())
                    if (Unit* summoner = bubble->ToTempSummon()->GetSummoner())
                        summoner->RemoveAura(SPELL_BUBBLE_BOUND_AURA);

                if (InstanceScript* instance = bubble->GetInstanceScript())
                    if (Creature* warden = Unit::GetCreature(*bubble, instance->GetGuidData(DATA_WATER_WARDEN)))
                        if (warden->IsAIEnabled())
                            warden->AI()->DoAction(ACTION_DESPAWN_BUBBLE_BOUND);

                bubble->GetMotionMaster()->MoveFall();
                bubble->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ReleaseSummoner, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class boss_flame_warden : public CreatureScript
{
    public:
        boss_flame_warden() : CreatureScript("boss_flame_warden") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_FLAME_WARDEN) { }

            enum
            {
                EVENT_RAGING_INFERNO    = 1,
                EVENT_LAVA_ERUPTION     = 2,

                SPELL_RAGING_INFERNO    = 77241,
                SPELL_LAVA_ERUPTION     = 77273,
            };

            void InitializeAI()
            {
                me->setActive(true);
                Reset();
            }

            void Reset()
            {
                _Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_RAGING_INFERNO, urand(2000, 10000));
                events.ScheduleEvent(EVENT_LAVA_ERUPTION, urand(2000, 5000));
            }

            void JustDied(Unit* /*who*/)
            {
                _JustDied();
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
                        case EVENT_RAGING_INFERNO:
                            me->CastSpell(me, SPELL_RAGING_INFERNO, false);
                            events.ScheduleEvent(EVENT_RAGING_INFERNO, urand(2000, 20000));
                            break;
                        case EVENT_LAVA_ERUPTION:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 45.0f, true))
                                    me->CastSpell(target, SPELL_LAVA_ERUPTION, false);

                                events.ScheduleEvent(EVENT_LAVA_ERUPTION, urand(2000, 10000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_earth_warden : public CreatureScript
{
    public:
        boss_earth_warden() : CreatureScript("boss_earth_warden") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_EARTH_WARDEN) { }

            enum
            {
                EVENT_ROCKWAVE  = 1,
                EVENT_IMPALE    = 2,

                SPELL_ROCKWAVE  = 77234,
                SPELL_IMPALE    = 77235,
            };

            void InitializeAI()
            {
                me->setActive(true);
                Reset();
            }

            void Reset()
            {
                _Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_ROCKWAVE, urand(2000, 10000));
                events.ScheduleEvent(EVENT_IMPALE, urand(2000, 5000));
            }

            void JustDied(Unit* /*who*/)
            {
                _JustDied();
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
                        case EVENT_ROCKWAVE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_FARTHEST, 1, 40.0f, true))
                                    me->CastSpell(target, SPELL_ROCKWAVE, false);

                                events.ScheduleEvent(EVENT_ROCKWAVE, urand(2000, 20000));
                            }
                            break;
                        case EVENT_IMPALE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 40.0f, true))
                                    me->CastSpell(target, SPELL_IMPALE, false);

                                events.ScheduleEvent(EVENT_IMPALE, urand(2000, 10000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_air_warden : public CreatureScript
{
    public:
        boss_air_warden() : CreatureScript("boss_air_warden") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_AIR_WARDEN) { }

            enum
            {
                EVENT_WHIRLING_WINDS    = 1,
                EVENT_WIND_SHEAR        = 2,

                SPELL_WHIRLING_WINDS    = 77316,
                SPELL_WIND_SHEAR        = 77334,
            };

            void InitializeAI()
            {
                me->setActive(true);
                Reset();
            }

            void Reset()
            {
                _Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_WHIRLING_WINDS, 2000);
                events.ScheduleEvent(EVENT_WIND_SHEAR, urand(3000, 10000));
            }

            void JustDied(Unit* /*who*/)
            {
                _JustDied();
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
                        case EVENT_WHIRLING_WINDS:
                            me->CastSpell(me, SPELL_WHIRLING_WINDS, false);
                            events.ScheduleEvent(EVENT_WHIRLING_WINDS, 12000);
                            break;
                        case EVENT_WIND_SHEAR:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                    me->CastSpell(target, SPELL_WIND_SHEAR, false);

                                events.ScheduleEvent(EVENT_WIND_SHEAR, urand(3000, 15000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_anraphet_whirling_winds : public CreatureScript
{
    public:
        npc_anraphet_whirling_winds() : CreatureScript("npc_anraphet_whirling_winds") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            ObjectGuid targetGUID;

            void InitializeAI()
            {
                me->SetReactState(REACT_PASSIVE);
                me->SetInCombatWithZone();
                Reset();
            }

            void Reset()
            {
                Unit* target = SelectTarget(SELECT_TARGET_NEAREST, 0, 40.0f, true);
                targetGUID = target ? target->GetGUID() : ObjectGuid::Empty;
            }

            void SpellHitTarget(Unit* /*target*/, const SpellInfo* spell)
            {
                if (spell->Id == 77333)
                {
                    Unit* target = SelectTarget(SELECT_TARGET_NEAREST, 0, 40.0f, true);
                    targetGUID = target ? target->GetGUID() : ObjectGuid::Empty;
                }
            }

            void UpdateAI(uint32 /*diff*/)
            {
                if (Unit* target = Unit::GetUnit(*me, targetGUID))
                {
                    float x, y, z;
                    target->GetPosition(x, y, z);
                    me->GetMotionMaster()->MovePoint(0, x, y, z);
                }
            }
        };
};

#define WE_ARE_READY_BRANN    "We're ready! Go, Brann!"

const float BrannWP[7][3]=
{
    {-443.41f, 366.96f, 89.784f},
    {-416.46f, 366.87f, 89.788f},
    {-410.07f, 366.78f, 89.763f},
    {-363.76f, 366.95f, 75.840f},
    {-190.24f, 366.78f, 75.841f},
    {-136.95f, 366.97f, 89.785f},
    {-33.240f, 366.25f, 89.779f},
};

class npc_anraphet_brann_bronzebeard : public CreatureScript
{
    public:
        npc_anraphet_brann_bronzebeard() : CreatureScript("npc_anraphet_brann_bronzebeard") { }

    private:
        bool OnGossipHello(Player* player, Creature* creature)
        {
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, WE_ARE_READY_BRANN, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
            player->SEND_GOSSIP_MENU(15794, creature->GetGUID());
            return true;
        }

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*Sender*/, uint32 Action)
        {
            player->PlayerTalkClass->ClearMenus();

            if (Action == GOSSIP_ACTION_INFO_DEF + 1)
            {
                player->CLOSE_GOSSIP_MENU();
                creature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

                if (creature->IsAIEnabled())
                    creature->AI()->SetData(DATA_START_EVENT, DONE);
            }

            return true;
        }

        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public SmoothEscortAI
        {
            creature_script_impl(Creature* creature)
                : SmoothEscortAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                EVENT_START         = 1,
                EVENT_INTRO_SAY_1   = 2,
                EVENT_INTRO_SAY_2   = 3,
                EVENT_INTRO_SAY_3   = 4,
                EVENT_INTRO_SAY_4   = 5,
                EVENT_INTRO_SAY_5   = 6,
                EVENT_INTRO_SAY_6   = 7,
                EVENT_START_ESCROT  = 8,
                EVENT_DONE          = 9,

                TALK_INTRO_0        = 0,
                TALK_INTRO_1        = 1,
                TALK_INTRO_2        = 2,
                TALK_INTRO_3        = 3,
                TALK_INTRO_4        = 4,
                TALK_INTRO_5        = 5,
                TALK_INTRO_6        = 6,
                TALK__BOSS_DEAD     = 7,   //  7 to 10
                TALK__EVENT_DONE_1  = 11,
                TALK__EVENT_DONE_2  = 12,
            };

            InstanceScript* instance;
            EventMap events;
            uint8 deadBossCount;

            void InitializeAI()
            {
                ASSERT(instance);
                me->setActive(true);
                deadBossCount = 0;

                for (int i = DATA_FLAME_WARDEN; i <= DATA_ANRAPHET; ++i)
                    if (instance->GetBossState(i) == DONE)
                        ++deadBossCount;

                if (deadBossCount)
                {
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

                    if (deadBossCount <= 4)
                    {
                        me->SetHomePosition(BrannWP[1][0], BrannWP[1][1], BrannWP[1][2], me->GetOrientation());
                        me->Relocate(BrannWP[1][0], BrannWP[1][1], BrannWP[1][2], me->GetOrientation());
                    }
                    else
                    {
                        me->SetHomePosition(BrannWP[6][0], BrannWP[6][1], BrannWP[6][2], me->GetOrientation());
                        me->Relocate(BrannWP[6][0], BrannWP[6][1], BrannWP[6][2], me->GetOrientation());
                    }
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                if (data == DONE)
                { 
                    switch (type)
                    {
                        case DATA_START_EVENT:
                            events.ScheduleEvent(EVENT_START, 1000);
                            break;
                        case DATA_FLAME_WARDEN:
                        case DATA_WATER_WARDEN:
                        case DATA_AIR_WARDEN:
                        case DATA_EARTH_WARDEN:
                            {
                                if (deadBossCount < 4)
                                    Talk(TALK__BOSS_DEAD + deadBossCount);

                                ++deadBossCount;
                            }
                            break;
                        case DATA_ANRAPHET:
                            Talk(TALK__EVENT_DONE_1);
                            ++deadBossCount;
                            SetEscortPaused(false);
                            break;
                    }
                }
            }

            void WaypointReached(uint32 point)
            {
                switch (point)
                {
                    case 1:
                        SetEscortPaused(true);
                        break;
                    case 6:
                        events.ScheduleEvent(EVENT_DONE, 3000);
                        break;
                }
            }

            void UpdateAI(uint32 diff)
            {
                SmoothEscortAI::UpdateAI(diff);
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_START:
                            Talk(TALK_INTRO_0);
                            events.ScheduleEvent(EVENT_INTRO_SAY_1, 7000);
                            break;
                        case EVENT_INTRO_SAY_1:
                            Talk(TALK_INTRO_1);
                            events.ScheduleEvent(EVENT_START_ESCROT, 7000);
                            instance->HandleGameObject(instance->GetGuidData(DATA_GO_ANRAPHET_DOOR_1), true);
                            break;
                        case EVENT_START_ESCROT:
                            {
                                for (int i = 0; i < 7; ++i)
                                    AddWaypoint(i, BrannWP[i][0], BrannWP[i][1], BrannWP[i][2]);

                                Start(true);
                                events.ScheduleEvent(EVENT_INTRO_SAY_2, 5000);
                            }
                            break;
                        case EVENT_INTRO_SAY_2:
                            Talk(TALK_INTRO_2);
                            events.ScheduleEvent(EVENT_INTRO_SAY_3, 14000);
                            break;
                        case EVENT_INTRO_SAY_3:
                            Talk(TALK_INTRO_3);
                            events.ScheduleEvent(EVENT_INTRO_SAY_4, 6000);
                            break;
                        case EVENT_INTRO_SAY_4:
                            Talk(TALK_INTRO_4);
                            events.ScheduleEvent(EVENT_INTRO_SAY_5, 4000);
                            break;
                        case EVENT_INTRO_SAY_5:
                            Talk(TALK_INTRO_5);
                            events.ScheduleEvent(EVENT_INTRO_SAY_6, 4000);
                            break;
                        case EVENT_INTRO_SAY_6:
                            Talk(TALK_INTRO_6);
                            break;
                        case EVENT_DONE:
                            Talk(TALK__EVENT_DONE_2);
                            break;
                    }
                }
            }
        };
};

class spell_anraphet_omega_stance : public SpellScriptLoader
{
    public:
        spell_anraphet_omega_stance() : SpellScriptLoader("spell_anraphet_omega_stance") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                Position offset = {0.0f, 0.0f, 30.0f, 0.0f};
                const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
                GetHitDest()->RelocateOffset(offset);
            }

            void Register()
            {
                OnEffectLaunch += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_anraphet()
{
    new boss_anraphet();
    new boss_water_warden();
    new boss_flame_warden();
    new boss_earth_warden();
    new boss_air_warden();
    new npc_anraphet_bubble_bound();
    new npc_anraphet_whirling_winds();
    new npc_anraphet_brann_bronzebeard();

    new spell_anraphet_bubble_bound_spawn_effect();
    new spell_anraphet_bubble_bound_despawn_effect();
    new spell_anraphet_summon_omega_stance();
    new spell_anraphet_omega_stance();
}

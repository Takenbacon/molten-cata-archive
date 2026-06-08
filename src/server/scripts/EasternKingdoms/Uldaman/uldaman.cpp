#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "uldaman.h"

class boss_ironaya : public CreatureScript
{
    public:
        boss_ironaya() : CreatureScript("boss_ironaya") { }

    private:
        CreatureAI* GetAI(Creature* creature) const 
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_IRONAYA) { }

            enum
            {
                EVENT_ARCING        = 1,

                SAY_AGGRO           = 0,

                SPELL_ARCINGSMASH   = 8374,
                SPELL_KNOCKAWAY     = 10101,
                SPELL_WSTOMP        = 11876,
            };

            uint8 eventHealthPct;

            void InitializeAI()
            {
                if (instance->GetData(TYPE_IRONAYA_DOOR) != DONE)
                {
                    me->SetReactState(REACT_PASSIVE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                }

                Reset();
            }

            void Reset() 
            {
                _Reset();
                eventHealthPct = 50;
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ACTIVATE_EVENT)
                {
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                }
            }

            void EnterCombat(Unit* /*who*/) 
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_ARCING, 3000);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                if (eventHealthPct && me->HealthBelowPct(eventHealthPct))
                {
                    switch (eventHealthPct)
                    {
                        case 50:
                            eventHealthPct = 25;
                            me->CastSpell(me->GetVictim(), SPELL_KNOCKAWAY, false);
                            return;
                        case 25:
                            eventHealthPct = 0;
                            me->CastSpell((Unit*)NULL, SPELL_WSTOMP, false);
                            return;
                    }
                }

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_ARCING)
                {
                    me->CastSpell((Unit*)NULL, SPELL_ARCINGSMASH, false);
                    events.ScheduleEvent(EVENT_ARCING, 13000);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_ancient_stone_keeper : public CreatureScript
{
    public:
        boss_ancient_stone_keeper() : CreatureScript("boss_ancient_stone_keeper") { }

    private:
        CreatureAI* GetAI(Creature* creature) const 
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_ANCIENT_STONE_KEEPER) { }

            enum
            {
                EVENT_SAND_STORMS_1 = 1,
                EVENT_SAND_STORMS_2 = 2,
            };

            void Reset() 
            {
                _Reset();
            }

            void EnterCombat(Unit* /*who*/) 
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_SAND_STORMS_1, urand(3500, 7000));
                events.ScheduleEvent(EVENT_SAND_STORMS_2, urand(7000, 14000));
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SAND_STORMS_1:
                            me->CastSpell((Unit*)NULL, 10094, false);
                            events.ScheduleEvent(EVENT_SAND_STORMS_1, urand(3500, 7000));
                            break;
                        case EVENT_SAND_STORMS_2:
                            me->CastSpell((Unit*)NULL, 10132, false);
                            events.ScheduleEvent(EVENT_SAND_STORMS_2, urand(3500, 7000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_baelog : public CreatureScript
{
    public:
        boss_baelog() : CreatureScript("boss_baelog") { }

    private:
        CreatureAI* GetAI(Creature* creature) const 
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_BAELOG) { }

            enum
            {
                EVENT_STRIKE = 1,
            };

            void Reset() 
            {
                _Reset();
            }

            void EnterCombat(Unit* /*who*/) 
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_STRIKE, urand(2500, 5000));
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_STRIKE)
                {
                    me->CastSpell(me->GetVictim(), 14516, false);
                    events.ScheduleEvent(EVENT_STRIKE, urand(2500, 5000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_eric_the_swift : public CreatureScript
{
    public:
        boss_eric_the_swift() : CreatureScript("boss_eric_the_swift") { }

    private:
        CreatureAI* GetAI(Creature* creature) const 
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_ERIC) { }

            enum
            {
                EVENT_RUSHING_CHARGE = 1,
            };

            void Reset() 
            {
                _Reset();
            }

            void EnterCombat(Unit* /*who*/) 
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_RUSHING_CHARGE, urand(2500, 5000));
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_RUSHING_CHARGE)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.f, true))
                    {
                        me->getThreatManager().resetAllAggro();
                        me->AddThreat(target, std::numeric_limits<float>::max());
                        AttackStart(target);
                        me->CastSpell(target, 14516, false);
                    }

                    events.ScheduleEvent(EVENT_RUSHING_CHARGE, urand(7500, 15000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_olaf : public CreatureScript
{
    public:
        boss_olaf() : CreatureScript("boss_olaf") { }

    private:
        CreatureAI* GetAI(Creature* creature) const 
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_OLAF) { }

            enum
            {
                EVENT_SHIELD_SLAM = 1,
            };

            void Reset() 
            {
                _Reset();
            }

            void EnterCombat(Unit* /*who*/) 
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_SHIELD_SLAM, urand(3500, 7000));
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_SHIELD_SLAM)
                {
                    me->CastSpell(me->GetVictim(), 8242, false);
                    events.ScheduleEvent(EVENT_SHIELD_SLAM, urand(5000, 10000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_revelosh : public CreatureScript
{
    public:
        boss_revelosh() : CreatureScript("boss_revelosh") { }

    private:
        CreatureAI* GetAI(Creature* creature) const 
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_REVELOSH) { }

            enum
            {
                EVENT_LIGHTNING_BOLT    = 1,
                EVENT_CHAIN_LIGHTNING   = 2,
            };

            void Reset() 
            {
                _Reset();
            }

            void EnterCombat(Unit* /*who*/) 
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_LIGHTNING_BOLT, urand(3500, 7000));
                events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(7000, 14000));
            }

            void JustDied(Unit* /*killer*/)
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
                        case EVENT_LIGHTNING_BOLT:
                            me->CastSpell(me->GetVictim(), 15801, false);
                            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, urand(3500, 7000));
                            break;
                        case EVENT_CHAIN_LIGHTNING:
                            me->CastSpell(me->GetVictim(), 16006, false);
                            events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(5000, 10000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_obsidian_sentinel : public CreatureScript
{
    public:
        boss_obsidian_sentinel() : CreatureScript("boss_obsidian_sentinel") { }

    private:
        CreatureAI* GetAI(Creature* creature) const 
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_OBSIDIAN_SENTINEL) { }

            uint8 eventHealthPct;

            void Reset() 
            {
                _Reset();
                eventHealthPct = 80;
            }

            void EnterCombat(Unit* /*who*/) 
            {
                _EnterCombat();
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (eventHealthPct && me->HealthBelowPct(eventHealthPct))
                {
                    eventHealthPct -= 20;
                    me->CastSpell(me, 10061, false);
                    me->CastSpell(me, 10072, false);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_galgann_firehammer : public CreatureScript
{
    public:
        boss_galgann_firehammer() : CreatureScript("boss_galgann_firehammer") { }

    private:
        CreatureAI* GetAI(Creature* creature) const 
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_GALGANN_FIREHAMMER) { }

            enum
            {
                EVENT_FIRE_NOVA         = 1,
                EVENT_FLAME_LASH        = 2,
                EVENT_AMPLIFY_FLAMES    = 3,

                SAY_AGGRO               = 0,
            };

            void Reset() 
            {
                _Reset();
            }

            void EnterCombat(Unit* /*who*/) 
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_AMPLIFY_FLAMES, urand(2000, 4000));
                events.ScheduleEvent(EVENT_FLAME_LASH, urand(3000, 6000));
                events.ScheduleEvent(EVENT_FIRE_NOVA, urand(5000, 10000));
            }

            void JustDied(Unit* /*killer*/)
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
                        case EVENT_AMPLIFY_FLAMES:
                            me->CastSpell(me->GetVictim(), 9482, false);
                            events.ScheduleEvent(EVENT_AMPLIFY_FLAMES, urand(3500, 7000));
                            break;
                        case EVENT_FLAME_LASH:
                            me->CastSpell(me->GetVictim(), 3356, false);
                            events.ScheduleEvent(EVENT_FLAME_LASH, urand(3500, 7000));
                            break;
                        case EVENT_FIRE_NOVA:
                            me->CastSpell(me->GetVictim(), 11969, false);
                            events.ScheduleEvent(EVENT_FIRE_NOVA, urand(5000, 10000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_grimlok : public CreatureScript
{
    public:
        boss_grimlok() : CreatureScript("boss_grimlok") { }

    private:
        CreatureAI* GetAI(Creature* creature) const 
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_GRIMLOK) { }

            enum
            {
                EVENT_LIGHTNING_BOLT    = 1,
                EVENT_CHAIN_BOLT        = 2,

                SAY_AGGRO               = 0,
                SAY_KILL                = 1,
            };

            uint8 eventHealthPct;

            void Reset() 
            {
                _Reset();
                eventHealthPct = 60;
            }

            void EnterCombat(Unit* /*who*/) 
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                me->CastSpell(me, 8143, false);
                events.ScheduleEvent(EVENT_LIGHTNING_BOLT, urand(3500, 7000));
                events.ScheduleEvent(EVENT_CHAIN_BOLT, urand(7000, 14000));
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_KILL);
            }

            void JustDied(Unit* /*killer*/)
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

                if (eventHealthPct && me->HealthBelowPct(eventHealthPct))
                {
                    switch (eventHealthPct)
                    {
                        case 60:
                            eventHealthPct = 30;
                            me->CastSpell((Unit*)NULL, 11892, false);
                            return;
                        case 30:
                            eventHealthPct = 0;
                            me->CastSpell(me, 6742, false);
                            return;
                    }
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_LIGHTNING_BOLT:
                            me->CastSpell(me->GetVictim(), 9482, false);
                            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, urand(3500, 4000));
                            break;
                        case EVENT_CHAIN_BOLT:
                            me->CastSpell(me->GetVictim(), 8292, false);
                            events.ScheduleEvent(EVENT_CHAIN_BOLT, urand(5000, 7000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class go_uldaman_keystone_chamber : public GameObjectScript
{
    public:
        go_uldaman_keystone_chamber() : GameObjectScript("go_uldaman_keystone_chamber") { }

    private:
        bool OnGossipHello(Player* /*player*/, GameObject* go) 
        {
            if (InstanceScript* instance = go->GetInstanceScript())
                instance->SetData(TYPE_IRONAYA_SEAL, IN_PROGRESS);

            return false;
        }
};

class at_uldaman_map_chamber : public AreaTriggerScript
{
    public:
        at_uldaman_map_chamber() : AreaTriggerScript("at_uldaman_map_chamber") { }

        enum
        {
            QUEST_HIDDEN_CHAMBER    = 2240,
        };

        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) 
        {
            if (player->GetQuestStatus(QUEST_HIDDEN_CHAMBER) == QUEST_STATUS_INCOMPLETE)
                player->AreaExploredOrEventHappens(QUEST_HIDDEN_CHAMBER);

            return true;
        }
};

class npc_uldaman_vault_warder : public CreatureScript
{
    public:
        npc_uldaman_vault_warder() : CreatureScript("npc_uldaman_vault_warder") { }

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
                EVENT_WHIRLWIND = 1,

                SPELL_WHIRLWIND = 17207,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(SPELL_WHIRLWIND, urand(2500, 10000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
                    return;

                if (events.ExecuteEvent() == SPELL_WHIRLWIND)
                {
                    me->CastSpell(me, SPELL_WHIRLWIND, true);
                    events.ScheduleEvent(SPELL_WHIRLWIND, urand(3500, 7000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

void AddSC_uldaman()
{
    new boss_ironaya();
    new boss_ancient_stone_keeper();
    new boss_baelog();
    new boss_eric_the_swift();
    new boss_olaf();
    new boss_revelosh();
    new boss_obsidian_sentinel();
    new boss_galgann_firehammer();
    new boss_grimlok();
    new npc_uldaman_vault_warder();

    new go_uldaman_keystone_chamber();

    new at_uldaman_map_chamber();
}

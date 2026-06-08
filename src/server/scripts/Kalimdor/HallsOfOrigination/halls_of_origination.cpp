#include "halls_of_origination.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "ScriptMgr.h"
#include "SpellScript.h"

class go_hor_teleporter_elevator : public GameObjectScript
{
    public:
        go_hor_teleporter_elevator() : GameObjectScript("go_hor_teleporter_elevator") { }

    private:
        bool OnGossipHello(Player* player, GameObject* /*go*/)
        {
            return player->IsInCombat();
        }
};

class go_hor_teleporter : public GameObjectScript
{
    public:
        go_hor_teleporter() : GameObjectScript("go_hor_teleporter") { }

    private:
        bool OnGossipHello(Player* player, GameObject* go)
        {
            InstanceScript* instance = go->GetInstanceScript();

            if (instance && instance->GetBossState(DATA_ANHUUR) == DONE && !player->IsInCombat())
                return false;

            return true;
        }
};

class spell_flame_ring_visual : public SpellScriptLoader
{
    public:
        spell_flame_ring_visual() : SpellScriptLoader("spell_flame_ring_visual") { }

        class spell_flame_ring_visual_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_flame_ring_visual_SpellScript)

            void CastSpell(SpellEffIndex effIndex)
            {
                GetCaster()->CastSpell(GetHitUnit(), GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_flame_ring_visual_SpellScript::CastSpell, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_flame_ring_visual_SpellScript();
        }
};

enum
{
    EVENT_ARCANE_BURST          = 1,
};

class npc_spatial_anomaly : public CreatureScript
{
    public:
        npc_spatial_anomaly() : CreatureScript("npc_spatial_anomaly") { }

        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_spatial_anomalyAI (creature);
        }

        struct npc_spatial_anomalyAI : public ScriptedAI
        {
            npc_spatial_anomalyAI(Creature* creature) : ScriptedAI(creature)
            {
                if (me->IsAlive())
                {
                    float x, y, z =  me->GetPositionZ();
                    me->GetNearPoint2D(x, y, 5.0f, frand(-M_PI, M_PI));

                    if (Creature* flux = me->SummonCreature(39612, x, y, z))
                        fluxGUID = flux->GetGUID();
                }
            }

            EventMap events;
            ObjectGuid fluxGUID;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_ARCANE_BURST, 1000);
            }

            void JustDied(Unit* /*killer*/)
            {
                if (Creature* flux = ObjectAccessor::GetCreature(*me, fluxGUID))
                    flux->DespawnOrUnsummon();

                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_ARCANE_BURST)
                {
                    me->CastSpell(me, 74888, false);
                    events.ScheduleEvent(EVENT_ARCANE_BURST, urand(5000, 10000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

enum
{
    EVENT_SPORE_BLAST       = 1,

    ACTION_VINE             = 1,
};

class LivingVineEvent : public BasicEvent
{
    public:
        LivingVineEvent(Creature* owner) : me(owner) { }

        bool Execute(uint64 /*time*/, uint32 /*diff*/)
        {
            if (me->IsAIEnabled())
                me->AI()->DoAction(ACTION_VINE);

            return true;
        }

    private:
        Creature* me;
};

class npc_living_vine : public CreatureScript
{
    public:
        npc_living_vine() : CreatureScript("npc_living_vine") { }

        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_living_vineAI (creature);
        }

        struct npc_living_vineAI : public ScriptedAI
        {
            npc_living_vineAI(Creature* creature) : ScriptedAI(creature)
            {
                if (me->IsAlive())
                    if (Creature* spore = me->SummonCreature(40669, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ()))
                    {
                        sporeGUID = spore->GetGUID();
                        me->m_Events.AddEvent(new LivingVineEvent(me), me->m_Events.CalculateTime(500));
                    }
            }

            EventMap events;
            ObjectGuid sporeGUID;

            void Reset()
            {
                events.Reset();
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_VINE)
                    if (Creature* spore = ObjectAccessor::GetCreature(*me, sporeGUID))
                        spore->CastSpell((Unit*)NULL, 75867, false);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_ARCANE_BURST, 1000);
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

                if (events.ExecuteEvent() == EVENT_SPORE_BLAST)
                {
                    me->CastSpell(me->GetVictim(), 89864, false);
                    events.ScheduleEvent(EVENT_SPORE_BLAST, urand(2000, 3000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

enum
{
    EVENT_SHOOT                 = 1,
    EVENT_TRANQUILITY           = 2,
    EVENT_ENTANGLING_SHOT       = 3,
};

class npc_lifewarden_nymph : public CreatureScript
{
    public:
        npc_lifewarden_nymph() : CreatureScript("npc_lifewarden_nymph") { }

        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_lifewarden_nymphAI (creature);
        }

        struct npc_lifewarden_nymphAI : public ScriptedAI
        {
            npc_lifewarden_nymphAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_SHOOT, 1000);
                events.ScheduleEvent(EVENT_ENTANGLING_SHOT, urand(2000, 5000));
                events.ScheduleEvent(EVENT_TRANQUILITY, urand(7000, 14000));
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

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHOOT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                    me->CastSpell(target, 75958, false);

                                events.ScheduleEvent(EVENT_SHOOT, 1500);
                            }
                            break;
                        case EVENT_ENTANGLING_SHOT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true, -89865))
                                    me->CastSpell(target, 89865, false);

                                events.ScheduleEvent(EVENT_ENTANGLING_SHOT, 2500);
                            }
                            break;
                        case EVENT_TRANQUILITY:
                            me->CastSpell(me, 75940, false);
                            events.ScheduleEvent(EVENT_TRANQUILITY, urand(7000, 14000));
                            break;
                    }
                }
            }
        };
};

enum
{
    EVENT_ANTI_MAGIC_PRISON         = 1,
    EVENT_SHADOW_BOLT_VOLLEY        = 2,
    EVENT_VOID_BURST                = 3,

    ACTION_START_COMBAT             = 1,
};

const Position SeekerSP[2]=
{
    {-516.887f, 16.8698f, 344.03f, 5.84685f},
    {-493.542f, 15.7587f, 344.03f, 3.68265f},
};

class npc_void_seeker : public CreatureScript
{
    public:
        npc_void_seeker() : CreatureScript("npc_void_seeker") { }

        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_void_seekerAI (creature);
        }

        struct npc_void_seekerAI : public ScriptedAI
        {
            npc_void_seekerAI(Creature* creature) : ScriptedAI(creature)
            {
                JustReachedHome();
            }

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void JustReachedHome()
            {
                me->CastSpell((Unit*)NULL, 77461, false);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_ANTI_MAGIC_PRISON, urand(2000, 5000));
                events.ScheduleEvent(EVENT_SHADOW_BOLT_VOLLEY, urand(3000, 7000));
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

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ANTI_MAGIC_PRISON:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true, -76903))
                                    me->CastSpell(target, 76903, false);

                                events.ScheduleEvent(EVENT_ANTI_MAGIC_PRISON, 30000);
                            }
                            break;
                        case EVENT_SHADOW_BOLT_VOLLEY:
                            me->CastSpell((Unit*)NULL, 76146, true);
                            events.ScheduleEvent(EVENT_SHADOW_BOLT_VOLLEY, urand(3000, 7000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_void_lord : public CreatureScript
{
    public:
        npc_void_lord() : CreatureScript("npc_void_lord") { }

        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_void_lordAI (creature);
        }

        struct npc_void_lordAI : public ScriptedAI
        {
            npc_void_lordAI(Creature* creature) : ScriptedAI(creature)
            {
                for (int i = 0; i < 2; ++i)
                    if (Creature* seeker = me->SummonCreature(41371, SeekerSP[i]))
                        seekerGUID[i] = seeker->GetGUID();

                JustReachedHome();
            }

            EventMap events;
            ObjectGuid seekerGUID[2];

            void Reset()
            {
                for (int i = 0; i < 2; ++i)
                    if (Creature* seeker = ObjectAccessor::GetCreature(*me, seekerGUID[i]))
                        if (!seeker->IsAlive())
                        {
                            seeker->Respawn();
                            seeker->SetHomePosition(SeekerSP[i]);
                            seeker->GetMotionMaster()->MoveTargetedHome();
                        }

                events.Reset();
            }

            void JustReachedHome()
            {
                me->CastSpell(me, 77458, false);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_START_COMBAT && !me->IsInCombat())
                {
                    me->SetInCombatWithZone();
                    me->CastSpell(me, 77470, false);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_SHADOW_BOLT_VOLLEY, urand(33000, 37000));
                events.ScheduleEvent(EVENT_VOID_BURST, urand(33000, 37000));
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

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHADOW_BOLT_VOLLEY:
                            me->CastSpell((Unit*)NULL, 76146, true);
                            events.ScheduleEvent(EVENT_SHADOW_BOLT_VOLLEY, urand(3000, 7000));
                            break;
                        case EVENT_VOID_BURST:
                            me->CastSpell((Unit*)NULL, 77475, true);
                            events.ScheduleEvent(EVENT_VOID_BURST, urand(3000, 7000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_void_infusion : public SpellScriptLoader
{
    public:
        spell_void_infusion() : SpellScriptLoader("spell_void_infusion") { }

        class spell_void_infusionAuraScript : public AuraScript
        {
            PrepareAuraScript(spell_void_infusionAuraScript)

            void EffectRemove(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_START_COMBAT);
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(spell_void_infusionAuraScript::EffectRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new spell_void_infusionAuraScript();
        }
};

enum
{
    SPELL_SUBMERGE_VISUAL               = 26234,
    SPELL_EMERGE                        = 65982,
    SPELL_BIRTH                         = 26586,
    SPELL_SMASH                         = 75453,

    EVENT_BORN                          = 1,
    EVENT_SMASH                         = 2,
    EVENT_CURSE_OF_EXHAUSTION           = 3,
    EVENT_SHADOW_BOLT                   = 4,
    EVENT_SURGE                         = 5,
};

class npc_hoo_scarab : public CreatureScript
{
    public:
        npc_hoo_scarab() : CreatureScript("npc_hoo_scarab") { }

        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_hoo_scarabAI (creature);
        }

        struct npc_hoo_scarabAI : public ScriptedAI
        {
            npc_hoo_scarabAI(Creature* creature) : ScriptedAI(creature)
            {
                JustReachedHome();
            }

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void JustReachedHome()
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->AddAura(SPELL_SUBMERGE_VISUAL, me);
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CastSpell(me, SPELL_EMERGE, false);
                events.ScheduleEvent(EVENT_BORN, 1000);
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

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BORN:
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            me->RemoveAura(SPELL_SUBMERGE_VISUAL);
                            events.ScheduleEvent(EVENT_SURGE, urand(2000, 5000));
                            break;
                        case EVENT_SURGE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                    me->CastSpell(target, 83233, false);

                                events.ScheduleEvent(EVENT_SURGE, urand(5000, 15000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_dustbone_horror_inst_trash : public CreatureScript
{
    public:
        npc_dustbone_horror_inst_trash() : CreatureScript("npc_dustbone_horror_inst_trash") { }

        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_dustbone_horror_inst_trashAI (creature);
        }

        struct npc_dustbone_horror_inst_trashAI : public ScriptedAI
        {
            npc_dustbone_horror_inst_trashAI(Creature* creature) : ScriptedAI(creature)
            {
                JustReachedHome();
            }

            EventMap events;

            void Reset()
            {
                events.Reset();
                me->SetControlled(false, UNIT_STATE_STUNNED);
            }

            void JustReachedHome()
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->AddAura(SPELL_SUBMERGE_VISUAL, me);
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->RemoveAura(SPELL_SUBMERGE_VISUAL);
                me->CastSpell(me, SPELL_BIRTH, false);
                me->SetControlled(true, UNIT_STATE_STUNNED);
                events.ScheduleEvent(EVENT_BORN, 5500);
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

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BORN:
                            me->SetControlled(false, UNIT_STATE_STUNNED);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            events.ScheduleEvent(EVENT_SMASH, urand(3000, 7000));
                            break;
                        case EVENT_SMASH:
                            me->CastSpell(me->GetVictim(), SPELL_SMASH, false);
                            events.ScheduleEvent(EVENT_SMASH, urand(3000, 7000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_dustbone_tormentor_inst_trash : public CreatureScript
{
    public:
        npc_dustbone_tormentor_inst_trash() : CreatureScript("npc_dustbone_tormentor_inst_trash") { }

        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_dustbone_tormentor_inst_trashAI (creature);
        }

        struct npc_dustbone_tormentor_inst_trashAI : public ScriptedAI
        {
            npc_dustbone_tormentor_inst_trashAI(Creature* creature) : ScriptedAI(creature)
            {
                JustReachedHome();
            }

            EventMap events;

            void Reset()
            {
                events.Reset();
                me->SetControlled(false, UNIT_STATE_STUNNED);
            }

            void JustReachedHome()
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->AddAura(SPELL_SUBMERGE_VISUAL, me);
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->RemoveAura(SPELL_SUBMERGE_VISUAL);
                me->CastSpell(me, SPELL_BIRTH, false);
                me->SetControlled(true, UNIT_STATE_STUNNED);
                events.ScheduleEvent(EVENT_BORN, 5500);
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

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BORN:
                            me->SetControlled(false, UNIT_STATE_STUNNED);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            events.ScheduleEvent(EVENT_CURSE_OF_EXHAUSTION, urand(2000, 5000));
                            events.ScheduleEvent(EVENT_SHADOW_BOLT, urand(1000, 3000));
                            break;
                        case EVENT_CURSE_OF_EXHAUSTION:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true, -77357))
                                    me->CastSpell(target, 77357, false);

                                events.ScheduleEvent(EVENT_CURSE_OF_EXHAUSTION, urand(2000, 5000));
                            }
                            break;
                        case EVENT_SHADOW_BOLT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                    me->CastSpell(target, 77570, false);

                                events.ScheduleEvent(EVENT_SHADOW_BOLT, urand(2500, 5000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

enum
{
    EVENT_CHARGED_SHOT          = 2,
};

class npc_temple_swiftstalker : public CreatureScript
{
    public:
        npc_temple_swiftstalker() : CreatureScript("npc_temple_swiftstalker") { }

        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_temple_swiftstalkerAI (creature);
        }

        struct npc_temple_swiftstalkerAI : public ScriptedAI
        {
            npc_temple_swiftstalkerAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_SHOOT, 1500);
                events.ScheduleEvent(EVENT_CHARGED_SHOT, urand(3000, 7000));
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

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHOOT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                    me->CastSpell(target, 83877, false);

                                events.ScheduleEvent(EVENT_SHOOT, 1500);
                            }
                            break;
                        case EVENT_CHARGED_SHOT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                {
                                    me->AddAura(89574, target);
                                    me->CastSpell(target, 94971, false);
                                }

                                events.ScheduleEvent(EVENT_CHARGED_SHOT, urand(7000, 14000));
                            }
                            break;
                    }
                }
            }
        };
};

class go_hor_elevator_controller : public GameObjectScript
{
    public:
        go_hor_elevator_controller() : GameObjectScript("go_hor_elevator_controller") { }

    private:
        enum
        {
            MENU_ID_CONTROLLER  = 12646,

            OPTION_FLOOR_1      = 0,
            OPTION_FLOOR_2      = 1,
            OPTION_FLOOR_3      = 2,
        };

        bool OnGossipSelect(Player* player, GameObject* /*gameObject*/, uint32 /*sender*/, uint32 action)
        {
            player->CLOSE_GOSSIP_MENU();

            if (InstanceScript* instance = player->GetInstanceScript())
                instance->SetData(TYPE_CONTROLLER_OPTION, action);

            return true;
        }

        bool OnGossipHello(Player* player, GameObject* gameObject)
        {
            if (player->IsInCombat())
                return true;

            if (InstanceScript* instance = gameObject->GetInstanceScript())
            {
                if (instance->GetBossState(DATA_ANRAPHET) == DONE && instance->GetBossState(DATA_PTAH) == DONE)
                {
                    player->ADD_GOSSIP_ITEM_DB(MENU_ID_CONTROLLER, OPTION_FLOOR_1, GOSSIP_SENDER_MAIN, OPTION_FLOOR_1);
                    player->ADD_GOSSIP_ITEM_DB(MENU_ID_CONTROLLER, OPTION_FLOOR_2, GOSSIP_SENDER_MAIN, OPTION_FLOOR_2);

                    bool thirdFloor = true;

                    for (uint8 i = DATA_ISISET; i <= DATA_RAJH; ++i)
                    {
                        if (instance->GetBossState(i) != DONE)
                        {
                            thirdFloor = false;
                            break;
                        }
                    }

                    if (thirdFloor)
                        player->ADD_GOSSIP_ITEM_DB(MENU_ID_CONTROLLER, OPTION_FLOOR_3, GOSSIP_SENDER_MAIN, OPTION_FLOOR_3);
                }
            }

            player->SEND_GOSSIP_MENU(player->GetGossipTextId(gameObject), gameObject->GetGUID());
            return true;
        }
};

void AddSC_halls_of_origination()
{
    new npc_spatial_anomaly();
    new npc_living_vine();
    new npc_lifewarden_nymph();
    new npc_void_seeker();
    new npc_void_lord();
    new npc_hoo_scarab();
    new npc_dustbone_horror_inst_trash();
    new npc_dustbone_tormentor_inst_trash();
    new npc_temple_swiftstalker();

    new go_hor_teleporter_elevator();
    new go_hor_teleporter();
    new go_hor_elevator_controller();

    new spell_flame_ring_visual();
    new spell_void_infusion();
}

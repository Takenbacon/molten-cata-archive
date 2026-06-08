#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellScript.h"
#include "Vehicle.h"
#include "CreatureTextMgr.h"
#include "end_time.h"

class npc_end_time_trash_time_twisted_geist : public CreatureScript
{
    public:
        npc_end_time_trash_time_twisted_geist() : CreatureScript("npc_end_time_trash_time_twisted_geist") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , trashId(0)
            { }

            enum
            {
                EVENT_TOSS                = 1,
                EVENT_BOOM                = 2,
                EVENT_FLESH_RIP           = 3,
                EVENT_CADAVER_TOSS        = 4,
            };

            EventMap events;
            uint8 trashId;
            bool canBoom;

            void Reset()
            {
                events.Reset();
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_AGGRESSIVE);
                canBoom = true;
            }

            void OnControlVehicle(Unit* base, int8 /*seatId*/, bool apply)
            {
                if (apply && base && base->GetEntry() == 54521)
                    events.ScheduleEvent(EVENT_BOOM, 500);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (canBoom && me->HealthBelowPctDamaged(25, damage))
                {
                    canBoom = false;
                    events.ScheduleEvent(EVENT_TOSS, 500);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_FLESH_RIP, urand(3500, 7000));
                events.ScheduleEvent(EVENT_CADAVER_TOSS, urand(10000, 20000));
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
                        case EVENT_TOSS:
                            me->CastSpell((Unit*)NULL, 101905, false);
                            break;
                        case EVENT_BOOM:
                            {
                                if (Unit* vehicle = me->GetVehicleBase())
                                    vehicle->CastSpell(me, 101908, false);

                                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                me->SetReactState(REACT_PASSIVE);
                                me->SetDisplayId(11686);
                                me->CombatStop();
                                me->DeleteThreatList();
                                me->DespawnOrUnsummon(5000);
                            }
                            break;
                        case EVENT_FLESH_RIP:
                            me->CastSpell(me->GetVictim(), 102066, false);
                            events.ScheduleEvent(EVENT_FLESH_RIP, urand(3500, 7000));
                            break;
                        case EVENT_CADAVER_TOSS:
                            me->CastSpell((Unit*)NULL, 109952, false);
                            events.ScheduleEvent(EVENT_CADAVER_TOSS, urand(7000, 14000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_end_time_trash_time_twisted_scourge_beast : public CreatureScript
{
    public:
        npc_end_time_trash_time_twisted_scourge_beast() : CreatureScript("npc_end_time_trash_time_twisted_scourge_beast") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_GEIST_TOSS          = 1,
                EVENT_FACE_KICK           = 2,
                EVENT_WAIL_OF_THE_DEAD    = 3,
                EVENT_PUTRID_SPIT         = 4,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void JustSummoned(Creature* summoned)
            {
                if (summoned->GetEntry() == 54521)
                {
                    if (Vehicle* vehicle = me->GetVehicleKit())
                    {
                        if (Unit* pass = vehicle->GetPassenger(0))
                        {
                            pass->ExitVehicle();
                            pass->CastSpell(summoned, 101906, false);
                        }
                    }
                }
            }

            void PassengerBoarded(Unit* /*who*/, int8 /*seatId*/, bool apply)
            {
                if (apply)
                    events.ScheduleEvent(EVENT_GEIST_TOSS, 1000);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_WAIL_OF_THE_DEAD, 3000);
                events.ScheduleEvent(EVENT_PUTRID_SPIT, urand(3000, 7000));
                events.ScheduleEvent(EVENT_FACE_KICK, urand(7000, 14000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                std::list<Creature*> geists;
                me->GetCreatureListWithEntryInGrid(geists, 54511, 10.f);

                for (auto itr = geists.begin(); itr != geists.end(); ++itr)
                    if ((*itr)->IsAlive())
                        (*itr)->CastSpell((Unit*)NULL, 109945, false);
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
                        case EVENT_GEIST_TOSS:
                            me->CastSpell(me->GetVictim(), 101919, false);
                            break;
                        case EVENT_FACE_KICK:
                            me->CastSpell((Unit*)NULL, 101888, false);
                            events.ScheduleEvent(EVENT_FACE_KICK, urand(10000, 20000));
                            break;
                        case EVENT_WAIL_OF_THE_DEAD:
                            me->CastSpell(me, 101891, false);
                            events.ScheduleEvent(EVENT_WAIL_OF_THE_DEAD, 33000);
                            break;
                        case EVENT_PUTRID_SPIT:
                            me->CastSpell(me->GetVictim(), 102063, false);
                            events.ScheduleEvent(EVENT_PUTRID_SPIT, urand(3000, 7000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_end_time_trash_time_dummy_trigger_eff_index_0 : public SpellScriptLoader
{
    public:
        spell_end_time_trash_time_dummy_trigger_eff_index_0() : SpellScriptLoader("spell_end_time_trash_time_dummy_trigger_eff_index_0") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class npc_end_time_trash_call_flames : public CreatureScript
{
    public:
        npc_end_time_trash_call_flames() : CreatureScript("npc_end_time_trash_call_flames") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void IsSummonedBy(Unit* /*summoner*/)
            {
                std::list<Creature*> geists;
                me->GetCreatureListWithEntryInGrid(geists, 54550, 20.f);

                for (auto itr = geists.begin(); itr != geists.end(); ++itr)
                    if ((*itr)->IsAlive())
                        (*itr)->GetMotionMaster()->MoveCharge(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
            }

            void UpdateAI(uint32 /*diff*/) { }
        };
};

class npc_end_time_trash_time_twisted_rifleman : public CreatureScript
{
    public:
        npc_end_time_trash_time_twisted_rifleman() : CreatureScript("npc_end_time_trash_time_twisted_rifleman") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_CHASE_VICTIM     = 1,
                EVENT_MULTI_SHOT       = 2,
                EVENT_SHOOT            = 3,
            };

            EventMap events;

            void Reset()
            {
                SetCombatMovement(false);
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->StopMoving();
                events.ScheduleEvent(EVENT_CHASE_VICTIM, 250);
                events.ScheduleEvent(EVENT_SHOOT, 250);
                events.ScheduleEvent(EVENT_MULTI_SHOT, urand(3500, 7000));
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
                        case EVENT_CHASE_VICTIM:
                            {
                                if (Unit* target = me->GetVictim())
                                {
                                    if (me->GetDistance2d(target) >= 35.f)
                                    {
                                        float x, y, z;
                                        target->GetNearPoint(target, x, y, z, target->GetObjectSize(), 15.f, target->GetAngle(me));
                                        me->GetMotionMaster()->MovePointSmooth(x, y, z);
                                    }
                                }

                                events.ScheduleEvent(EVENT_CHASE_VICTIM, 1000);
                            }
                            break;
                        case EVENT_SHOOT:
                            me->CastSpell(me->GetVictim(), 102410, false);
                            events.ScheduleEvent(EVENT_SHOOT, 2000);
                            break;
                        case EVENT_MULTI_SHOT:
                            me->CastSpell(me->GetVictim(), 102411, false);
                            events.ScheduleEvent(EVENT_MULTI_SHOT, urand(3500, 7000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_end_time_trash_time_twisted_sorceress : public CreatureScript
{
    public:
        npc_end_time_trash_time_twisted_sorceress() : CreatureScript("npc_end_time_trash_time_twisted_sorceress") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_CHASE_VICTIM        = 1,
                EVENT_ARCANE_BLAST        = 2,
                EVENT_BLINK               = 3,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_CHASE_VICTIM, 250);
                events.ScheduleEvent(EVENT_ARCANE_BLAST, 250);
                events.ScheduleEvent(EVENT_BLINK, urand(7000, 14000));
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
                        case EVENT_CHASE_VICTIM:
                            {
                                if (Unit* target = me->GetVictim())
                                {
                                    if (me->GetDistance2d(target) >= 40.f)
                                    {
                                        float x, y, z;
                                        target->GetNearPoint(target, x, y, z, target->GetObjectSize(), 30.f, target->GetAngle(me));
                                        me->GetMotionMaster()->MovePointSmooth(x, y, z);
                                    }
                                }

                                events.ScheduleEvent(EVENT_CHASE_VICTIM, 1000);
                            }
                            break;
                        case EVENT_ARCANE_BLAST:
                            me->CastSpell(me->GetVictim(), 101816, false);
                            events.ScheduleEvent(EVENT_ARCANE_BLAST, 2500);
                            break;
                        case EVENT_BLINK:
                            me->CastSpell((Unit*)NULL, 101812, false);
                            events.ScheduleEvent(EVENT_BLINK, urand(15000, 30000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_end_time_nozdormu : public CreatureScript
{
    public:
        npc_end_time_nozdormu() : CreatureScript("npc_end_time_nozdormu") { }

    private:
        bool OnGossipHello(Player* player, Creature* creature)
        {
            enum
            {
                TEXT_ID_MUROZOND        = 18959,
                MENU_ID_MUROZOND        = 13360,
                OPTION_TELEPORT_TO_WOE  = 1,
            };

            uint32 menuId = player->GetGossipTextId(creature);

            if (menuId == TEXT_ID_MUROZOND)
                if (InstanceScript* instance = creature->GetInstanceScript())
                    if (instance->GetBossState(TYPE_MUROZOND) == DONE)
                        player->ADD_GOSSIP_ITEM_DB(MENU_ID_MUROZOND, OPTION_TELEPORT_TO_WOE, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

            player->PrepareQuestMenu(creature->GetGUID());
            player->SEND_GOSSIP_MENU(menuId, creature->GetGUID());
            return true;
        }

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
        {
            player->CLOSE_GOSSIP_MENU();

            if (action == GOSSIP_ACTION_INFO_DEF + 1)
                creature->CastSpell(player, 110088, false);

            return true;
        }

        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        class PersonalTalkEvent : public BasicEvent
        {
            public:
                PersonalTalkEvent(Creature* source, ObjectGuid playerGUID, uint8 textId)
                    : m_source(source)
                    , m_playerGUID(playerGUID)
                    , m_textId(textId)
                { }

            private:
                bool Execute(uint64 /*time*/, uint32 /*diff*/)
                {
                    if (m_source->IsAIEnabled())
                        m_source->AI()->Talk(m_textId, m_playerGUID, true);

                    return true;
                }

                Creature* m_source;
                ObjectGuid m_playerGUID;
                uint8 m_textId;
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , nozdormuId(0)
            { }

            enum
            {
                EVENT_TALK                  = 1,
                EVENT_TALK_MUROZON_AGGRO    = 2,
                EVENT_MUROZON_DEFEATED_1    = 3,
                EVENT_MUROZON_DEFEATED_2    = 4,
                EVENT_MUROZON_DEFEATED_3    = 5,
                EVENT_MUROZON_DEFEATED_4    = 6,
                EVENT_MUROZON_DEFEATED_5    = 7,
                EVENT_MUROZON_DEFEATED_6    = 8,
                EVENT_BAIN_TALK             = 9,
                EVENT_JAINA_INTRO_DONE      = 10,
            };

            InstanceScript* instance;
            EventMap events;
            uint8 nozdormuId;

            void InitializeAI()
            {
                ASSERT(instance);
                me->setActive(true);
                me->m_Events.AddEvent(new DelayEventCastSpell(me, 102602, me->GetGUID()), me->m_Events.CalculateTime(250));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_MUROZOND_ENCOUNTER_IN_PROGRESS:
                        events.ScheduleEvent(EVENT_TALK_MUROZON_AGGRO, 3000);
                        break;
                    case ACTION_MUROZOND_ENCOUNTER_DONE:
                        events.ScheduleEvent(EVENT_MUROZON_DEFEATED_1, 1000);
                        break;
                    case ACTION_JAINA_DONE_INTRO_EVENT:
                        events.ScheduleEvent(EVENT_JAINA_INTRO_DONE, 1000);
                        break;
                }
            }

            void SetGUID(ObjectGuid guid, int32 type)
            {
                if (type == TYPE_END_TIME_PLAYER_GUID && instance->GetBossState(nozdormuId) == NOT_STARTED)
                {
                    me->m_Events.AddEvent(new PersonalTalkEvent(me, guid, nozdormuId), me->m_Events.CalculateTime(5000));

                    if (nozdormuId == NOZDORMU_AT_BAINE)
                        if (Creature* baine = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ECHO_OF_BAINE)))
                            baine->m_Events.AddEvent(new PersonalTalkEvent(baine, guid, 0), baine->m_Events.CalculateTime(17000));
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_END_TIME_NOZDORMU_ID)
                    nozdormuId = data;
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_TALK_MUROZON_AGGRO:
                            sCreatureTextMgr->SendChat(me, 6, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            break;
                        case EVENT_MUROZON_DEFEATED_1:
                            me->RemoveAura(102602);
                            me->m_Events.AddEvent(new DelayEventCastSpell(me, 102602, me->GetGUID()), me->m_Events.CalculateTime(250));
                            me->NearTeleportTo(4138.48f, -429.436f, 122.259f, 5.811946f);
                            events.ScheduleEvent(EVENT_MUROZON_DEFEATED_2, 1000);
                            break;
                        case EVENT_MUROZON_DEFEATED_2:
                            sCreatureTextMgr->SendChat(me, 6, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            events.ScheduleEvent(EVENT_MUROZON_DEFEATED_3, 17000);
                            break;
                        case EVENT_MUROZON_DEFEATED_3:
                            sCreatureTextMgr->SendChat(me, 7, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            events.ScheduleEvent(EVENT_MUROZON_DEFEATED_4, 18000);
                            break;
                        case EVENT_MUROZON_DEFEATED_4:
                            sCreatureTextMgr->SendChat(me, 8, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            events.ScheduleEvent(EVENT_MUROZON_DEFEATED_5, 15000);
                            break;
                        case EVENT_MUROZON_DEFEATED_5:
                            me->SetFacingTo(3.14f);
                            sCreatureTextMgr->SendChat(me, 9, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            events.ScheduleEvent(EVENT_MUROZON_DEFEATED_6, 5000);
                            break;
                        case EVENT_MUROZON_DEFEATED_6:
                            sCreatureTextMgr->SendChat(me, 10, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            break;
                        case EVENT_JAINA_INTRO_DONE:
                            me->RemoveAura(102602);
                            me->m_Events.AddEvent(new DelayEventCastSpell(me, 102602, me->GetGUID()), me->m_Events.CalculateTime(250));
                            me->NearTeleportTo(2995.853f, 568.179f, 25.568f, 5.567f);
                            break;
                    }
                }
            }
        };
};

class go_end_time_time_transit_device : public GameObjectScript
{
    public:
        go_end_time_time_transit_device() : GameObjectScript("go_end_time_time_transit_device") { }

        bool OnGossipHello(Player* player, GameObject* go)
        {
            InstanceScript* instance = go->GetInstanceScript();

            if (!instance)
                return true;

            uint8 exceptId = 255;

            switch (go->GetEntry())
            {
                case 209439:
                    exceptId = TYPE_ECHO_OF_BAINE_LOCK;
                    player->ADD_GOSSIP_ITEM_DB(13321, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + NOZDORMU_AT_START);
                    break;
                case 209442:
                    exceptId = TYPE_ECHO_OF_JAINA_LOCK;
                    player->ADD_GOSSIP_ITEM_DB(13321, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + NOZDORMU_AT_START);
                    break;
                case 209443:
                case 209437:
                    exceptId = TYPE_ECHO_OF_SYLVANAS_LOCK;
                    player->ADD_GOSSIP_ITEM_DB(13321, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + NOZDORMU_AT_START);
                    break;
                case 209438:
                    exceptId = TYPE_ECHO_OF_TYRANDE_LOCK;
                    player->ADD_GOSSIP_ITEM_DB(13321, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + NOZDORMU_AT_START);
                    break;
                case 209440:
                    exceptId = TYPE_MUROZOND_LOCK;
                    player->ADD_GOSSIP_ITEM_DB(13321, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + NOZDORMU_AT_START);
                    break;
            }

            for (uint8 lockId = TYPE_ECHO_OF_BAINE_LOCK; lockId <= TYPE_MUROZOND_LOCK; ++lockId)
                if (lockId != exceptId && instance->GetData(lockId) == DATA_UNLOCKED)
                    player->ADD_GOSSIP_ITEM_DB(13321, lockId, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + lockId);

            player->SEND_GOSSIP_MENU(18848, go->GetGUID());
            return true;
        }

        bool OnGossipSelect(Player* player, GameObject* /*go*/, uint32 /*sender*/, uint32 action)
        {
            player->CLOSE_GOSSIP_MENU();

            switch (action)
            {
                case GOSSIP_ACTION_INFO_DEF + NOZDORMU_AT_START:
                    player->CastSpell(player, 102564, false);
                    break;
                case GOSSIP_ACTION_INFO_DEF + TYPE_ECHO_OF_BAINE_LOCK:
                    player->CastSpell(player, 103868, false);
                    break;
                case GOSSIP_ACTION_INFO_DEF + TYPE_ECHO_OF_JAINA_LOCK:
                    player->CastSpell(player, 102126, false);
                    break;
                case GOSSIP_ACTION_INFO_DEF + TYPE_ECHO_OF_SYLVANAS_LOCK:
                    player->CastSpell(player, 102579, false);
                    break;
                case GOSSIP_ACTION_INFO_DEF + TYPE_ECHO_OF_TYRANDE_LOCK:
                    player->CastSpell(player, 104761, false);
                    break;
                case GOSSIP_ACTION_INFO_DEF + TYPE_MUROZOND_LOCK:
                    player->CastSpell(player, 104764, false);
                    break;
            }

            return true;
        }
};

class spell_end_time_teleport_to_blue_dragonshrine : public SpellScriptLoader
{
    public:
        spell_end_time_teleport_to_blue_dragonshrine() : SpellScriptLoader("spell_end_time_teleport_to_blue_dragonshrine") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void CheckPosition(SpellEffIndex /*effIndex*/)
            {
                if (Unit* caster = GetCaster())
                {
                    if (InstanceScript* instance = caster->GetInstanceScript())
                    {
                        if (instance->GetData(TYPE_STAFF_USED) >= 16)
                        {
                            const_cast<WorldLocation*>(GetExplTargetDest())->Relocate(3003.492f, 555.067f, 24.881f);
                            GetHitDest()->Relocate(3003.492f, 555.067f, 24.881f);
                        }
                    }
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CheckPosition, EFFECT_0, SPELL_EFFECT_TELEPORT_UNITS);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class npc_end_time_alurmi : public CreatureScript
{
    public:
        npc_end_time_alurmi() : CreatureScript("npc_end_time_alurmi") { }

    private:
        bool OnQuestReward(Player* player, Creature* creature, Quest const* quest, uint32 /*opt*/)
        {
            switch (quest->GetQuestId())
            {
                case QUEST_ARCHIVAL_PURPOSES:
                    player->RemoveAura(109279);
                    player->RemoveAura(109285);
                    player->RemoveAura(109289);
                    player->RemoveAura(109293);
                    player->SaveToDB();
                    break;
                case QUEST_DOCUMENTING_THE_TIMEWAYS:
                    player->RemoveAura(109266);
                    player->RemoveAura(109271);
                    player->RemoveAura(109274);
                    player->SaveToDB();
                    break;
            }

            return false;
        }

        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void InitializeAI()
            {
                me->setActive(true);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_TRIGGER_ALURMI:
                        me->SetDisableGravity(true);
                        me->SetCanFly(true);
                        me->GetMotionMaster()->MoveSplinePath(1, true);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TRIGGER_ALURMI_EXTRA), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000));
                        break;
                    case ACTION_TRIGGER_ALURMI_EXTRA:
                        me->SetDisableGravity(false);
                        me->SetCanFly(false);
                        me->SetFacingTo(4.71f);
                        me->SetHomePosition(*me);
                        me->CastSpell(me, 109297, false);
                        break;
                }
            }
        };
};

class at_end_time_entrance : public AreaTriggerScript
{
    public:
        at_end_time_entrance() : AreaTriggerScript("at_end_time_entrance") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/)
        {
            if (InstanceScript* instance = player->GetInstanceScript())
                instance->SetData(TYPE_END_TIME_TRIGGER, 1);

            return false;
        }
};

class spell_end_time_archival_trigger : public SpellScriptLoader
{
    public:
        spell_end_time_archival_trigger() : SpellScriptLoader("spell_end_time_archival_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                target->CastSpell(caster, GetSpellInfo()->Effects[effIndex].BasePoints, false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_end_time_archival_preventer : public SpellScriptLoader
{
    public:
        spell_end_time_archival_preventer() : SpellScriptLoader("spell_end_time_archival_preventer") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void AfterApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (Player* player = target->ToPlayer())
                        player->SaveToDB();
            }

            void Register()
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::AfterApply, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

void AddSC_end_time()
{
    new npc_end_time_trash_time_twisted_geist();
    new npc_end_time_trash_time_twisted_scourge_beast();
    new npc_end_time_trash_call_flames();
    new npc_end_time_trash_time_twisted_rifleman();
    new npc_end_time_trash_time_twisted_sorceress();
    new npc_end_time_nozdormu();
    new npc_end_time_alurmi();

    new go_end_time_time_transit_device();

    new at_end_time_entrance();

    new spell_end_time_trash_time_dummy_trigger_eff_index_0();
    new spell_end_time_teleport_to_blue_dragonshrine();
    new spell_end_time_archival_trigger();
    new spell_end_time_archival_preventer();
}

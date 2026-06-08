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
#include "karazhan.h"

class boss_dorothee : public CreatureScript
{
    public:
        boss_dorothee() : CreatureScript("boss_dorothee") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetKarazhanAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                EVENT_WATERBOLT         = 1,
                EVENT_FEAR              = 2,
                EVENT_SUMMON_TITO       = 3,

                SPELL_WATER_BOLT        = 31012,
                SPELL_SCREAM            = 31013,
                SPELL_SUMMON_TITO       = 31014,

                NPC_TITO                = 17548,

                SAY_DOROTHEE_DEATH      = 0,
                SAY_DOROTHEE_SUMMON     = 1,
                SAY_DOROTHEE_TITO_DEATH = 2,
                SAY_DOROTHEE_AGGRO      = 3,

                ACTION_INTRO_SPEACH     = 1,
                ACTION_INTRO_DONE       = 2,
                ACTION_ANTISTUCK_EVADE  = 3,
            };

            InstanceScript* instance;
            EventMap events;
            bool titoDied;

            void InitializeAI()
            {
                ASSERT(instance);
                titoDied = false;
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_HASTE_SPELLS, true);
                me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_LANGUAGE, true);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_SPEACH), me->m_Events.CalculateTime(3000));
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ANTISTUCK_EVADE), me->m_Events.CalculateTime(30000), true, DEFAULT_BASIC_EVENT_ID);
            }

            void EnterEvadeMode() override
            {
                instance->SetBossState(BOSS_OPERA, FAIL);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_INTRO_SPEACH:
                        Talk(SAY_DOROTHEE_AGGRO);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_DONE), me->m_Events.CalculateTime(10000));
                        break;
                    case ACTION_INTRO_DONE:
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->SetInCombatWithZone();
                        break;
                    case ACTION_ANTISTUCK_EVADE:
                        instance->SetBossState(BOSS_OPERA, FAIL);
                        break;
                }
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*who*/) override
            {
                if (summoned->GetEntry() == NPC_TITO)
                {
                    titoDied = true;
                    Talk(SAY_DOROTHEE_TITO_DEATH);
                    DoCast(31540);
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                events.ScheduleEvent(EVENT_WATERBOLT, 5000);
                events.ScheduleEvent(EVENT_FEAR, 15000);
                events.ScheduleEvent(EVENT_SUMMON_TITO, 45000);
            }

            void JustDied(Unit* /*killer*/) override
            {
                Talk(SAY_DOROTHEE_DEATH);
                instance->DoAction(ACTION_OPERA_OZ_CREATURE_DIED);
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
                        case EVENT_WATERBOLT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true))
                                    DoCast(target, SPELL_WATER_BOLT);

                                events.ScheduleEvent(EVENT_WATERBOLT, titoDied ? 1500 : 5000);
                            }
                            break;
                        case EVENT_FEAR:
                            DoCastVictim(SPELL_SCREAM);
                            events.ScheduleEvent(EVENT_FEAR, 30000);
                            break;
                        case EVENT_SUMMON_TITO:
                            Talk(SAY_DOROTHEE_SUMMON);
                            DoCast(SPELL_SUMMON_TITO);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_tito : public CreatureScript
{
    public:
        npc_tito() : CreatureScript("npc_tito") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetKarazhanAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_YIP       = 1,

                SPELL_YIPPING   = 31015,
            };

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_YIP, 5000);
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

                if (events.ExecuteEvent() == EVENT_YIP)
                {
                    DoCastVictim(SPELL_YIPPING);
                    events.ScheduleEvent(EVENT_YIP, 10000);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_roar : public CreatureScript
{
    public:
        boss_roar() : CreatureScript("boss_roar") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetKarazhanAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , slayAntiSpam(false)
            { }

            enum
            {
                EVENT_MANGLE            = 1,
                EVENT_SHRED             = 2,
                EVENT_FRIGHTENED_SCREAM = 3,
                EVENT_RESET_ANTISPAM    = 4,

                SPELL_MANGLE            = 31041,
                SPELL_SHRED             = 31042,
                SPELL_FRIGHTENED_SCREAM = 31013,

                SAY_ROAR_AGGRO          = 0,
                SAY_ROAR_DEATH          = 1,
                SAY_ROAR_SLAY           = 2,

                ACTION_ENGAGE           = 1,
            };

            InstanceScript* instance;
            EventMap events;
            bool slayAntiSpam;

            void InitializeAI()
            {
                ASSERT(instance);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENGAGE), me->m_Events.CalculateTime(15000));
            }

            void EnterEvadeMode() override
            {
                instance->SetBossState(BOSS_OPERA, FAIL);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ENGAGE)
                {
                    Talk(SAY_ROAR_AGGRO);
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetInCombatWithZone();
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_MANGLE, 5000);
                events.ScheduleEvent(EVENT_SHRED, 10000);
                events.ScheduleEvent(EVENT_FRIGHTENED_SCREAM, 15000);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_ROAR_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                Talk(SAY_ROAR_DEATH);
                instance->DoAction(ACTION_OPERA_OZ_CREATURE_DIED);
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
                        case EVENT_MANGLE:
                            DoCastVictim(SPELL_MANGLE);
                            events.ScheduleEvent(EVENT_MANGLE, urand(5000, 8000));
                            break;
                        case EVENT_SHRED:
                            DoCastVictim(SPELL_MANGLE);
                            events.ScheduleEvent(SPELL_SHRED, urand(10000, 15000));
                            break;
                        case EVENT_FRIGHTENED_SCREAM:
                            DoCastVictim(SPELL_FRIGHTENED_SCREAM);
                            events.ScheduleEvent(EVENT_FRIGHTENED_SCREAM, urand(20000, 30000));
                            break;
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_strawman : public CreatureScript
{
    public:
        boss_strawman() : CreatureScript("boss_strawman") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetKarazhanAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , slayAntiSpam(false)
            { }

            enum
            {
                EVENT_BRAIN_BASH        = 1,
                EVENT_BRAIN_WIPE        = 2,
                EVENT_RESET_ANTISPAM    = 3,

                SPELL_BRAIN_BASH        = 31046,
                SPELL_BRAIN_WIPE        = 31069,

                SAY_STRAWMAN_AGGRO      = 0,
                SAY_STRAWMAN_DEATH      = 1,
                SAY_STRAWMAN_SLAY       = 2,

                ACTION_ENGAGE           = 1,
            };

            InstanceScript* instance;
            EventMap events;
            bool slayAntiSpam;

            void InitializeAI()
            {
                ASSERT(instance);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENGAGE), me->m_Events.CalculateTime(25000));
            }

            void EnterEvadeMode() override
            {
                instance->SetBossState(BOSS_OPERA, FAIL);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ENGAGE)
                {
                    Talk(SAY_STRAWMAN_AGGRO);
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetInCombatWithZone();
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_BRAIN_BASH, 5000);
                events.ScheduleEvent(EVENT_BRAIN_WIPE, 7000);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_STRAWMAN_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                Talk(SAY_STRAWMAN_DEATH);
                instance->DoAction(ACTION_OPERA_OZ_CREATURE_DIED);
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
                        case EVENT_BRAIN_BASH:
                            DoCastVictim(SPELL_BRAIN_BASH);
                            events.ScheduleEvent(EVENT_BRAIN_BASH, 15000);
                            break;
                        case EVENT_BRAIN_WIPE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true))
                                    DoCast(target, SPELL_BRAIN_WIPE);

                                events.ScheduleEvent(EVENT_BRAIN_WIPE, 20000);
                            }
                            break;
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_tinhead : public CreatureScript
{
    public:
        boss_tinhead() : CreatureScript("boss_tinhead") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetKarazhanAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , slayAntiSpam(false)
            { }

            enum
            {
                EVENT_CLEAVE            = 1,
                EVENT_RUST              = 2,
                EVENT_RESET_ANTISPAM    = 3,

                SPELL_CLEAVE            = 31043,
                SPELL_RUST              = 31086,

                SAY_TINHEAD_AGGRO       = 0,
                SAY_TINHEAD_DEATH       = 1,
                SAY_TINHEAD_SLAY        = 2,
                EMOTE_RUST              = 3,

                ACTION_ENGAGE           = 1,
            };

            InstanceScript* instance;
            EventMap events;
            bool slayAntiSpam;

            void InitializeAI()
            {
                ASSERT(instance);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENGAGE), me->m_Events.CalculateTime(35000));
            }

            void EnterEvadeMode() override
            {
                instance->SetBossState(BOSS_OPERA, FAIL);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ENGAGE)
                {
                    Talk(SAY_TINHEAD_AGGRO);
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetInCombatWithZone();
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_CLEAVE, 5000);
                events.ScheduleEvent(EVENT_RUST, 30000);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_TINHEAD_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                Talk(SAY_TINHEAD_DEATH);
                instance->DoAction(ACTION_OPERA_OZ_CREATURE_DIED);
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
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_CLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, 5000);
                            break;
                        case EVENT_RUST:
                            {
                                Aura* aura = me->GetAura(SPELL_RUST);

                                if (!aura || aura->GetStackAmount() < 7)
                                {
                                    Talk(EMOTE_RUST);
                                    DoCast(me, SPELL_RUST);
                                }

                                events.ScheduleEvent(EVENT_RUST, 6000);
                            }
                            break;
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

const Position CycloneSP[3] =
{
    { -10897.1f, -1777.87f, 90.4772f, 0.f },
    { -10888.9f, -1770.39f, 90.4773f, 0.f },
    { -10903.1f, -1759.44f, 90.4774f, 0.f },
};

class boss_crone : public CreatureScript
{
    public:
        boss_crone() : CreatureScript("boss_crone") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetKarazhanAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , slayAntiSpam(false)
            { }

            enum
            {
                EVENT_CHAIN_LIGHTNING   = 1,
                EVENT_RESET_ANTISPAM    = 2,

                SPELL_CHAIN_LIGHTNING   = 32337,

                NPC_CYCLONE             = 18412,

                SAY_CRONE_AGGRO         = 0,
                SAY_CRONE_DEATH         = 1,
                SAY_CRONE_SLAY          = 2,

                ACTION_INTRO_SPEACH     = 1,
                ACTION_INTRO_DONE       = 2,
            };

            InstanceScript* instance;
            EventMap events;
            GuidList cyclones;
            bool slayAntiSpam;

            void InitializeAI()
            {
                ASSERT(instance);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_SPEACH), me->m_Events.CalculateTime(500));

                for (uint8 i = 0; i < 3; ++i)
                {
                    if (Creature* cyclone = me->SummonCreature(NPC_CYCLONE, CycloneSP[i]))
                    {
                        cyclones.push_back(cyclone->GetGUID());
                        cyclone->GetMotionMaster()->MoveSplinePath(i, false, true, 2.5f, true, true, true);
                    }
                }
            }

            void EnterEvadeMode() override
            {
                instance->SetBossState(BOSS_OPERA, FAIL);
            }

            void OnDespawn() override
            {
                DespawnCreatureContainer(cyclones);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_INTRO_SPEACH:
                        Talk(SAY_CRONE_AGGRO);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_DONE), me->m_Events.CalculateTime(2500));
                        break;
                    case ACTION_INTRO_DONE:
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->SetInCombatWithZone();
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 10000);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_CRONE_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                Talk(SAY_CRONE_DEATH);
                events.Reset();
                DespawnCreatureContainer(cyclones);
                instance->SetBossState(BOSS_OPERA, DONE);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CHAIN_LIGHTNING:
                            DoCastVictim(SPELL_CHAIN_LIGHTNING);
                            events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 15000);
                            break;
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_opera_conflagrate_self_proc : public SpellScriptLoader
{
    public:
        spell_opera_conflagrate_self_proc() : SpellScriptLoader("spell_opera_conflagrate_self_proc") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                if (eventInfo.GetDamageInfo() && eventInfo.GetDamageInfo()->GetSchoolMask() & SPELL_SCHOOL_MASK_FIRE)
                    return true;

                return false;
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(aura_script_impl::CheckProc);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class npc_grandmother : public CreatureScript
{
    public:
        npc_grandmother() : CreatureScript("npc_grandmother") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetKarazhanAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                GOSSIP_ID               = 7441,

                NPC_BIG_BAD_WOLF        = 17521,

                ACTION_ANTISTUCK_EVADE  = 1,
            };

            void InitializeAI()
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ANTISTUCK_EVADE), me->m_Events.CalculateTime(30000), true, DEFAULT_BASIC_EVENT_ID);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ANTISTUCK_EVADE)
                    if (InstanceScript* instance = me->GetInstanceScript())
                        instance->SetBossState(BOSS_OPERA, FAIL);
            }

            void sGossipSelect(Player* player, uint32 sender, uint32 action) override
            {
                if (sender == GOSSIP_ID && action == 1)
                {
                    player->CLOSE_GOSSIP_MENU();

                    if (Creature* wolf = me->SummonCreature(NPC_BIG_BAD_WOLF, *me, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 600000))
                    {
                        wolf->CombatStart(player);
                        wolf->AddThreat(player, 0.f);
                    }

                    me->DespawnOrUnsummon();
                }
            }
        };
};

class boss_bigbadwolf : public CreatureScript
{
    public:
        boss_bigbadwolf() : CreatureScript("boss_bigbadwolf") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetKarazhanAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , slayAntiSpam(false)
            { }

            enum
            {
                EVENT_PICK_RED_RIDING_HOOD  = 1,
                EVENT_TERRIFYING_HOWL       = 2,
                EVENT_WIDE_SWIPE            = 3,
                EVENT_RESET_ANTISPAM        = 4,

                SAY_WOLF_AGGRO              = 0,
                SAY_WOLF_SLAY               = 1,
                SAY_WOLF_HOOD               = 2,
                SOUND_WOLF_DEATH            = 9275,

                SPELL_PICK_RED_RIDING_HOOD  = 30769,
                SPELL_TERRIFYING_HOWL       = 30752,
                SPELL_WIDE_SWIPE            = 30761,
            };

            InstanceScript* instance;
            EventMap events;
            bool slayAntiSpam;

            void Reset() override
            {
                events.Reset();
            }

            void EnterEvadeMode() override
            {
                instance->SetBossState(BOSS_OPERA, FAIL);
                me->DespawnOrUnsummon();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                Talk(SAY_WOLF_AGGRO);
                events.ScheduleEvent(EVENT_WIDE_SWIPE, 5000);
                events.ScheduleEvent(EVENT_PICK_RED_RIDING_HOOD, 30000);
                events.ScheduleEvent(EVENT_TERRIFYING_HOWL, urand(25000, 35000));
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_WOLF_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
                DoPlaySoundToSet(me, SOUND_WOLF_DEATH);
                instance->SetBossState(BOSS_OPERA, DONE);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_WIDE_SWIPE:
                            DoCastVictim(SPELL_WIDE_SWIPE);
                            events.ScheduleEvent(EVENT_WIDE_SWIPE, urand(25000, 35000));
                            break;
                        case EVENT_PICK_RED_RIDING_HOOD:
                            Talk(SAY_WOLF_HOOD);
                            DoCastAOE(SPELL_PICK_RED_RIDING_HOOD);
                            events.DelayEvents(20000);
                            events.ScheduleEvent(EVENT_PICK_RED_RIDING_HOOD, 60000);
                            break;
                        case EVENT_TERRIFYING_HOWL:
                            DoCastVictim(SPELL_TERRIFYING_HOWL);
                            events.ScheduleEvent(EVENT_TERRIFYING_HOWL, urand(25000, 35000));
                            break;
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_opera_pick_red_riding_hood : public SpellScriptLoader
{
    public:
        spell_opera_pick_red_riding_hood() : SpellScriptLoader("spell_opera_pick_red_riding_hood") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, 30768, true);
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

class spell_opera_little_red_riding_hood : public SpellScriptLoader
{
    public:
        spell_opera_little_red_riding_hood() : SpellScriptLoader("spell_opera_little_red_riding_hood") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    target->CastSpell(caster, 30755, true);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_opera_picnic_basket_smell : public SpellScriptLoader
{
    public:
        spell_opera_picnic_basket_smell() : SpellScriptLoader("spell_opera_picnic_basket_smell") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandleEffectApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                {
                    target->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
                    target->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
                }
            }

            void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                {
                    target->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, false);
                    target->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, false);
                }
            }

            void Register() override
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::HandleEffectApply, EFFECT_0, SPELL_AURA_MOD_TAUNT, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::HandleEffectRemove, EFFECT_0, SPELL_AURA_MOD_TAUNT, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

enum
{
    SPELL_FEIGN_DEATH       = 29266,
    SPELL_UNDYING_LOVE      = 30951,
    SPELL_RES_VISUAL        = 24171,

    ACTION_BELOVED_DIED     = -1,
    ACTION_BELOVED_REVIVED  = -2,
    ACTION_REVIVED          = -3,
    ACTION_POISONED         = -4,
    ACTION_POISON_ELAPSED   = -5,
    ACTION_ENCOUNTER_DONE   = -6,
};

const Position RomuloSP = { -10883.5f, -1749.79f, 90.4776f, 6.176474f };

class boss_julianne : public CreatureScript
{
    public:
        boss_julianne() : CreatureScript("boss_julianne") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetKarazhanAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , slayAntiSpam(false)
            { }

            enum
            {
                EVENT_BLINDING_PASSION      = 1,
                EVENT_DEVOTION              = 2,
                EVENT_ETERNAL_AFFECTION     = 3,
                EVENT_POWERFUL_ATTRACTION   = 4,
                EVENT_REVIVE_LOVER          = 5,
                EVENT_RESET_ANTISPAM        = 6,

                SPELL_BLINDING_PASSION      = 30890,
                SPELL_DEVOTION              = 30887,
                SPELL_ETERNAL_AFFECTION     = 30878,
                SPELL_POWERFUL_ATTRACTION   = 30889,
                SPELL_DRINK_POISON          = 30907,

                NPC_ROMULO                  = 17533,

                SAY_JULIANNE_AGGRO          = 0,
                SAY_JULIANNE_ENTER          = 1,
                SAY_JULIANNE_DEATH01        = 2,
                SAY_JULIANNE_DEATH02        = 3,
                SAY_JULIANNE_RESURRECT      = 4,
                SAY_JULIANNE_SLAY           = 5,

                ACTION_INTRO_SPEACH         = 1,
                ACTION_INTRO_DONE           = 2,
                ACTION_SUMMON_ROMULO        = 3,
                ACTION_ANTISTUCK_EVADE      = 4,

                ENCOUNTER_STATE_NONE        = 0x00,
                ENCOUNTER_STATE_ALONE       = 0x01,
                ENCOUNTER_STATE_WITH_LOVER  = 0x04,
                ENCOUNTER_STATE_DIED        = 0x08,
                ENCOUNTER_STATE_LOVER_DIED  = 0x10,
                ENCOUNTER_STATE_DONE        = 0x20,
            };

            InstanceScript* instance;
            EventMap events;
            ObjectGuid romuloGUID;
            uint8 encounterState;
            bool slayAntiSpam;

            void InitializeAI()
            {
                ASSERT(instance);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_SPEACH), me->m_Events.CalculateTime(3000));
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ANTISTUCK_EVADE), me->m_Events.CalculateTime(30000), true, DEFAULT_BASIC_EVENT_ID);
                encounterState = ENCOUNTER_STATE_ALONE;
            }

            void EnterEvadeMode() override
            {
                instance->SetBossState(BOSS_OPERA, FAIL);
            }

            void OnDespawn() override
            {
                DespawnCreature(romuloGUID);
            }

            void AddEncounterState(uint32 state)
            {
                encounterState |= state;
            }

            bool HasEncounterState(const uint32 state) const
            {
                return (encounterState & state);
            }

            void ClearEncounterState(uint32 state)
            {
                encounterState &= ~state;
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_INTRO_SPEACH:
                        Talk(SAY_JULIANNE_ENTER);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_DONE), me->m_Events.CalculateTime(5000));
                        break;
                    case ACTION_INTRO_DONE:
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->SetInCombatWithZone();
                        break;
                    case ACTION_BELOVED_DIED:
                        AddEncounterState(ENCOUNTER_STATE_LOVER_DIED);
                        events.ScheduleEvent(EVENT_REVIVE_LOVER, 10000);
                        break;
                    case ACTION_BELOVED_REVIVED:
                        ClearEncounterState(ENCOUNTER_STATE_DIED);
                        break;
                    case ACTION_REVIVED:
                        ClearEncounterState(ENCOUNTER_STATE_DIED);
                        break;
                    case ACTION_ENCOUNTER_DONE:
                        AddEncounterState(ENCOUNTER_STATE_DONE);
                        me->Kill(me);
                        break;
                    case ACTION_POISONED:
                        DoCast(34098);
                        DoCast(SPELL_FEIGN_DEATH);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_ROMULO), me->m_Events.CalculateTime(3000));
                        break;
                    case ACTION_SUMMON_ROMULO:
                        {
                            if (Creature* romulo = me->SummonCreature(NPC_ROMULO, RomuloSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 600000))
                                romuloGUID = romulo->GetGUID();
                        }
                        break;
                    case ACTION_POISON_ELAPSED:
                        ClearEncounterState(ENCOUNTER_STATE_DIED);
                        me->RemoveAura(SPELL_FEIGN_DEATH);
                        me->SetSheath(SHEATH_STATE_MELEE);
                        DoCast(43979);
                        ReviveRomulo();
                        break;
                    case ACTION_ANTISTUCK_EVADE:
                        instance->SetBossState(BOSS_OPERA, FAIL);
                        break;
                }
            }

            void ReviveRomulo()
            {
                Talk(SAY_JULIANNE_RESURRECT);

                if (Creature* romulo = ObjectAccessor::GetCreature(*me, romuloGUID))
                    DoCast(romulo, SPELL_UNDYING_LOVE);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                Talk(SAY_JULIANNE_AGGRO);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                events.ScheduleEvent(EVENT_POWERFUL_ATTRACTION, 5000);
                events.ScheduleEvent(EVENT_DEVOTION, 15000);
                events.ScheduleEvent(EVENT_ETERNAL_AFFECTION, 25000);
                events.ScheduleEvent(EVENT_BLINDING_PASSION, 30000);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth() && !HasEncounterState(ENCOUNTER_STATE_DONE))
                {
                    if (HasEncounterState(ENCOUNTER_STATE_LOVER_DIED))
                    {
                        AddEncounterState(ENCOUNTER_STATE_DONE);
                        Talk(SAY_JULIANNE_DEATH02);

                        if (Creature* romulo = ObjectAccessor::GetCreature(*me, romuloGUID))
                            if (romulo->IsAIEnabled())
                                romulo->AI()->DoAction(ACTION_ENCOUNTER_DONE);

                        instance->SetBossState(BOSS_OPERA, DONE);
                        return;
                    }
                    else if (HasEncounterState(ENCOUNTER_STATE_ALONE))
                    {
                        ClearEncounterState(ENCOUNTER_STATE_ALONE);
                        AddEncounterState(ENCOUNTER_STATE_DIED | ENCOUNTER_STATE_WITH_LOVER);
                        AttackStop();
                        me->SetReactState(REACT_PASSIVE);
                        me->SetSheath(SHEATH_STATE_UNARMED);
                        DoCast(SPELL_DRINK_POISON);
                        Talk(SAY_JULIANNE_DEATH01);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_POISONED), me->m_Events.CalculateTime(3500));
                    }
                    else if (HasEncounterState(ENCOUNTER_STATE_WITH_LOVER) && !HasEncounterState(ENCOUNTER_STATE_DIED))
                    {
                        AddEncounterState(ENCOUNTER_STATE_DIED);
                        DoCast(SPELL_FEIGN_DEATH);
                        DoCast(34098);

                        if (Creature* romulo = ObjectAccessor::GetCreature(*me, romuloGUID))
                            if (romulo->IsAIEnabled())
                                romulo->AI()->DoAction(ACTION_BELOVED_DIED);
                    }

                    damage = 0;
                }
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_JULIANNE_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim() || HasEncounterState(ENCOUNTER_STATE_DIED))
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_REVIVE_LOVER:
                            ReviveRomulo();
                            break;
                        case EVENT_POWERFUL_ATTRACTION:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                    DoCast(target, SPELL_POWERFUL_ATTRACTION);

                                events.ScheduleEvent(EVENT_POWERFUL_ATTRACTION, 5000);
                            }
                            break;
                        case EVENT_DEVOTION:
                            DoCast(me, SPELL_DEVOTION);
                            events.ScheduleEvent(EVENT_DEVOTION, urand(15000, 45000));
                            break;
                        case EVENT_ETERNAL_AFFECTION:
                            {
                                if (HasEncounterState(ENCOUNTER_STATE_WITH_LOVER) && !HasEncounterState(ENCOUNTER_STATE_LOVER_DIED))
                                {
                                    if (Creature* romulo = ObjectAccessor::GetCreature(*me, romuloGUID))
                                        DoCast(romulo, SPELL_ETERNAL_AFFECTION);
                                }
                                else
                                    DoCast(me, SPELL_ETERNAL_AFFECTION);

                                events.ScheduleEvent(EVENT_ETERNAL_AFFECTION, 25000);
                            }
                            break;
                        case EVENT_BLINDING_PASSION:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true))
                                    DoCast(target, SPELL_BLINDING_PASSION);

                                events.ScheduleEvent(EVENT_BLINDING_PASSION, urand(30000, 45000));
                            }
                            break;
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_romulo : public CreatureScript
{
    public:
        boss_romulo() : CreatureScript("boss_romulo") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetKarazhanAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , slayAntiSpam(false)
            { }

            enum
            {
                EVENT_BACKWARD_LUNGE        = 1,
                EVENT_DARING                = 2,
                EVENT_DEADLY_SWATHE         = 3,
                EVENT_POISON_THRUST         = 4,
                EVENT_REVIVE_LOVER          = 5,
                EVENT_RESET_ANTISPAM        = 6,

                SPELL_BACKWARD_LUNGE        = 30815,
                SPELL_DARING                = 30841,
                SPELL_DEADLY_SWATHE         = 30817,
                SPELL_POISON_THRUST         = 30822,

                SAY_ROMULO_AGGRO            = 0,
                SAY_ROMULO_DEATH            = 1,
                SAY_ROMULO_ENTER            = 2,
                SAY_ROMULO_RESURRECT        = 3,
                SAY_ROMULO_SLAY             = 4,

                ACTION_INTRO_SPEACH         = 1,
                ACTION_INTRO_DONE           = 2,

                ENCOUNTER_STATE_NONE        = 0x00,
                ENCOUNTER_STATE_ALONE       = 0x01,
                ENCOUNTER_STATE_WITH_LOVER  = 0x04,
                ENCOUNTER_STATE_DIED        = 0x08,
                ENCOUNTER_STATE_LOVER_DIED  = 0x10,
                ENCOUNTER_STATE_DONE        = 0x20,
            };

            InstanceScript* instance;
            EventMap events;
            uint8 encounterState;
            bool slayAntiSpam;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->SetSheath(SHEATH_STATE_UNARMED);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->GetMotionMaster()->MoveSplinePath(1, false, false, 0.f, false, false, false, false, 4.591f);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_SPEACH), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000));
                encounterState = ENCOUNTER_STATE_ALONE;
            }

            void EnterEvadeMode() override
            {
                instance->SetBossState(BOSS_OPERA, FAIL);
            }

            void AddEncounterState(uint32 state)
            {
                encounterState |= state;
            }

            bool HasEncounterState(const uint32 state) const
            {
                return (encounterState & state);
            }

            void ClearEncounterState(uint32 state)
            {
                encounterState &= ~state;
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_INTRO_SPEACH:
                        Talk(SAY_ROMULO_ENTER);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_DONE), me->m_Events.CalculateTime(10000));
                        break;
                    case ACTION_INTRO_DONE:
                        me->SetSheath(SHEATH_STATE_MELEE);
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->SetInCombatWithZone();
                        break;
                    case ACTION_BELOVED_DIED:
                        AddEncounterState(ENCOUNTER_STATE_LOVER_DIED);
                        events.ScheduleEvent(EVENT_REVIVE_LOVER, 10000);
                        break;
                    case ACTION_BELOVED_REVIVED:
                        ClearEncounterState(ENCOUNTER_STATE_LOVER_DIED);
                        break;
                    case ACTION_REVIVED:
                        ClearEncounterState(ENCOUNTER_STATE_DIED);
                        break;
                    case ACTION_ENCOUNTER_DONE:
                        AddEncounterState(ENCOUNTER_STATE_DONE);
                        me->Kill(me);
                        break;
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth() && !HasEncounterState(ENCOUNTER_STATE_DONE))
                {
                    if (HasEncounterState(ENCOUNTER_STATE_LOVER_DIED))
                    {
                        AddEncounterState(ENCOUNTER_STATE_DONE);
                        Talk(SAY_ROMULO_DEATH);

                        if (Unit* julianne = me->ToTempSummon()->GetSummoner())
                            if (julianne->IsAIEnabled())
                                julianne->GetAI()->DoAction(ACTION_ENCOUNTER_DONE);

                        instance->SetBossState(BOSS_OPERA, DONE);
                        return;
                    }
                    else if (HasEncounterState(ENCOUNTER_STATE_ALONE))
                    {
                        ClearEncounterState(ENCOUNTER_STATE_ALONE);
                        AddEncounterState(ENCOUNTER_STATE_DIED | ENCOUNTER_STATE_WITH_LOVER);
                        AttackStop();
                        Talk(SAY_ROMULO_DEATH);
                        DoCast(SPELL_FEIGN_DEATH);
                        DoCast(34098);

                        if (Unit* julianne = me->ToTempSummon()->GetSummoner())
                            julianne->m_Events.AddEvent(new DelayEventDoAction(julianne, ACTION_POISON_ELAPSED), julianne->m_Events.CalculateTime(10000));
                    }
                    else if (HasEncounterState(ENCOUNTER_STATE_WITH_LOVER) && !HasEncounterState(ENCOUNTER_STATE_DIED))
                    {
                        AddEncounterState(ENCOUNTER_STATE_DIED);
                        DoCast(SPELL_FEIGN_DEATH);
                        DoCast(34098);

                        if (Unit* julianne = me->ToTempSummon()->GetSummoner())
                            if (julianne->IsAIEnabled())
                                julianne->GetAI()->DoAction(ACTION_BELOVED_DIED);
                    }

                    damage = 0;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                Talk(SAY_ROMULO_AGGRO);
                events.ScheduleEvent(EVENT_POISON_THRUST, 10000);
                events.ScheduleEvent(EVENT_BACKWARD_LUNGE, 15000);
                events.ScheduleEvent(EVENT_DARING, 20000);
                events.ScheduleEvent(EVENT_DEADLY_SWATHE, 25000);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_ROMULO_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim() || HasEncounterState(ENCOUNTER_STATE_DIED))
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_REVIVE_LOVER:
                            {
                                Talk(SAY_ROMULO_RESURRECT);

                                if (Unit* julianne = me->ToTempSummon()->GetSummoner())
                                    DoCast(julianne, SPELL_UNDYING_LOVE);
                            }
                            break;
                        case EVENT_POISON_THRUST:
                            DoCastVictim(SPELL_POISON_THRUST);
                            events.ScheduleEvent(EVENT_POISON_THRUST, urand(10000, 20000));
                            break;
                        case EVENT_BACKWARD_LUNGE:
                            {
                                DoublePredicateSelector<BehindTargetSelector, DefaultTargetSelector> checker(BehindTargetSelector(me), DefaultTargetSelector(me, 5.f, 0.f, true));

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, checker))
                                {
                                    DoCast(target, SPELL_BACKWARD_LUNGE);
                                    events.ScheduleEvent(EVENT_BACKWARD_LUNGE, urand(15000, 30000));
                                }
                                else
                                    events.ScheduleEvent(EVENT_BACKWARD_LUNGE, 1000);
                            }
                            break;
                        case EVENT_DARING:
                            DoCast(me, SPELL_DARING);
                            events.ScheduleEvent(EVENT_DARING, urand(20000, 40000));
                            break;
                        case EVENT_DEADLY_SWATHE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true))
                                    DoCast(target, SPELL_DEADLY_SWATHE);

                                events.ScheduleEvent(EVENT_DEADLY_SWATHE, urand(15000, 25000));
                            }
                            break;
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_opera_undying_love : public SpellScriptLoader
{
    public:
        spell_opera_undying_love() : SpellScriptLoader("spell_opera_undying_love") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ExtraEffect()
            {
                if (Unit* target = GetHitUnit())
                {
                    target->RemoveAura(SPELL_FEIGN_DEATH);
                    target->CastSpell(target, SPELL_RES_VISUAL, false);

                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_REVIVED);
                }

                if (Unit* caster = GetCaster())
                    if (caster->IsAIEnabled())
                        caster->GetAI()->DoAction(ACTION_BELOVED_REVIVED);
            }

            void Register() override
            {
                AfterHit += SpellHitFn(spell_script_impl::ExtraEffect);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

struct Dialogue
{
    int32 textId;
    uint32 timer;
};

static Dialogue OperaSpeach[3][4] =
{
    // Wizard of Oz
    {
        { 0, 6000   },
        { 1, 18000  },
        { 2, 9000   },
        { 3, 15000  },
    },
    // Red Riding Hood
    {
        { 4, 6000   },
        { 5, 10000  },
        { 6, 14000  },
        { 7, 15000  },
    },
    // Romulo and Julianne
    {
        { 8, 5000   },
        { 9, 7000   },
        { 10, 14000 },
        { 11, 14000 }
    },
};

class npc_barnes : public CreatureScript
{
    public:
        npc_barnes() : CreatureScript("npc_barnes") { }

    private:
        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
        {
            player->PlayerTalkClass->ClearMenus();

            if (InstanceScript* instance = creature->GetInstanceScript())
            {
                if (instance->GetBossState(BOSS_MOROES) == DONE && instance->GetBossState(BOSS_OPERA) == NOT_STARTED)
                {
                    switch (action)
                    {
                        case GOSSIP_ACTION_INFO_DEF + 1:
                            player->ADD_GOSSIP_ITEM_DB(7421, 2, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
                            player->SEND_GOSSIP_MENU(8971, creature->GetGUID());
                            break;
                        case GOSSIP_ACTION_INFO_DEF + 2:
                            {
                                player->CLOSE_GOSSIP_MENU();

                                if (creature->IsAIEnabled())
                                    creature->AI()->DoAction(ACTION_START_ENCOUNTER);
                            }
                            break;
                    }
                }
            }

            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            if (InstanceScript* instance = creature->GetInstanceScript())
            {
                if (instance->GetBossState(BOSS_MOROES) == DONE && instance->GetBossState(BOSS_OPERA) == NOT_STARTED)
                {
                    player->ADD_GOSSIP_ITEM_DB(7421, 1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
                    player->SEND_GOSSIP_MENU(instance->GetData(TYPE_OPERA_EVENT) == FAIL ? 8975 : 8970, creature->GetGUID());
                    return true;
                }
            }

            player->SEND_GOSSIP_MENU(8978, creature->GetGUID());
            return true;
        }

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetKarazhanAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                ACTION_START_MOVEMENT       = 1,
                ACTION_ON_THE_SCENE         = 2,
                ACTION_OPERA_SPEACH_0       = 3,
                ACTION_OPERA_SPEACH_1       = 4,
                ACTION_OPERA_SPEACH_2       = 5,
                ACTION_OPERA_SPEACH_3       = 6,
                ACTION_SPEACH_DONE          = 7,
                ACTION_CLOSE_DOOR           = 8,
                ACTION_START_OPERA_EVENT    = 9,

                SPELL_SPOTLIGHT             = 25824,
                SPELL_TUXEDO                = 32616,
                NPC_SPOTLIGHT               = 19525,

                SAY_SPLENDID                = 12,
            };

            InstanceScript* instance;
            ObjectGuid spotlightGUID;
            uint8 eventId;

            void InitializeAI() override
            {
                ASSERT(instance);
                eventId = instance->GetData(TYPE_OPERA_PERFORMANCE);
            }

            void Reset() override
            {
                spotlightGUID.Clear();
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        instance->SetBossState(BOSS_OPERA, SPECIAL);
                        Talk(SAY_SPLENDID);
                        DoCast(me, SPELL_TUXEDO, false);
                        me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_MOVEMENT), me->m_Events.CalculateTime(1000));
                        break;
                    case ACTION_START_MOVEMENT:
                        me->GetMotionMaster()->MoveSplinePath(1, false, true, 0.f, false, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ON_THE_SCENE), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                        break;
                    case ACTION_ON_THE_SCENE:
                        {
                            if (Creature* spotlight = me->SummonCreature(NPC_SPOTLIGHT, *me))
                            {
                                spotlightGUID = spotlight->GetGUID();
                                spotlight->CastSpell(spotlight, SPELL_SPOTLIGHT, false);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OPERA_SPEACH_0), me->m_Events.CalculateTime(2000));
                        }
                        break;
                    case ACTION_OPERA_SPEACH_0:
                        Talk(OperaSpeach[eventId][0].textId);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OPERA_SPEACH_1), me->m_Events.CalculateTime(OperaSpeach[eventId][0].timer));
                        break;
                    case ACTION_OPERA_SPEACH_1:
                        Talk(OperaSpeach[eventId][1].textId);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OPERA_SPEACH_2), me->m_Events.CalculateTime(OperaSpeach[eventId][1].timer));
                        break;
                    case ACTION_OPERA_SPEACH_2:
                        Talk(OperaSpeach[eventId][2].textId);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OPERA_SPEACH_3), me->m_Events.CalculateTime(OperaSpeach[eventId][2].timer));
                        break;
                    case ACTION_OPERA_SPEACH_3:
                        Talk(OperaSpeach[eventId][3].textId);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SPEACH_DONE), me->m_Events.CalculateTime(OperaSpeach[eventId][3].timer));
                        break;
                    case ACTION_SPEACH_DONE:
                        {
                            if (Creature* spotlight = ObjectAccessor::GetCreature(*me, spotlightGUID))
                            {
                                spotlight->RemoveAllAurasOnEvade();
                                spotlight->DespawnOrUnsummon(500);
                                spotlightGUID.Clear();
                            }

                            me->GetMotionMaster()->MoveSplinePath(2, false, true, 0.f, false, false);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CLOSE_DOOR), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        }
                        break;
                    case ACTION_CLOSE_DOOR:
                        instance->HandleGameObject(instance->GetGuidData(DATA_GO_STAGEDOORLEFT), false);
                        me->GetMotionMaster()->MoveSplinePath(3, false, true, 0.f, false, false, false, false, 1.413f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_OPERA_EVENT), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                    case ACTION_START_OPERA_EVENT:
                        me->RemoveAllAurasOnEvade();
                        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        instance->SetBossState(BOSS_OPERA, IN_PROGRESS);
                        break;
                }
            }
        };
};

void AddSC_boss_opera_event()
{
    new boss_dorothee();
    new boss_strawman();
    new boss_tinhead();
    new boss_roar();
    new boss_crone();
    new npc_tito();
    new boss_bigbadwolf();
    new npc_grandmother();
    new boss_julianne();
    new boss_romulo();
    new npc_barnes();

    new spell_opera_undying_love();
    new spell_opera_conflagrate_self_proc();
    new spell_opera_pick_red_riding_hood();
    new spell_opera_little_red_riding_hood();
    new spell_opera_picnic_basket_smell();
}

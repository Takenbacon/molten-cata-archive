#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "halls_of_origination.h"

enum
{
    ACTION_SCARAB_DIED           = 1,
    ACTION_HORROR_DIED           = 2,
};

Position const StalkerPos[11]=
{
    {-524.28f, -395.55f, 155.44f, 0.0f},{-531.94f, -443.17f, 158.13f, 0.0f},{-512.91f, -378.66f, 156.11f, 0.0f},
    {-481.64f, -437.45f, 158.58f, 0.0f},{-540.01f, -424.79f, 157.50f, 0.0f},{-542.57f, -401.09f, 158.42f, 0.0f},
    {-476.62f, -411.78f, 157.94f, 0.0f},{-543.83f, -382.18f, 158.99f, 0.0f},{-505.87f, -442.95f, 156.36f, 0.0f},
    {-478.30f, -378.87f, 156.79f, 0.0f},{-491.78f, -392.70f, 156.65f, 0.0f},
};

class boss_ptah : public CreatureScript
{
    public:
        boss_ptah() : CreatureScript("boss_ptah") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_PTAH) { }

            enum
            {
                SPELL_EARTH_SPIKE           = 94974,
                SPELL_SANDSTORM             = 75491,
                SPELL_FLAME_BOLT            = 77370,
                SPELL_PTAH_EXPLOSION        = 75519,
                SPELL_BEETLE_BURROW         = 75463,
                SPELL_SUMMON_HORROR         = 75521,
                SPELL_SUMMON_SCARAB         = 75462,
                SPELL_QUICKSAND             = 75548,

                NPC_QUICKSAND               = 40503,
                NPC_BEETLE_STALKER          = 40459,
                NPC_SAND_VORTEX             = 44291,

                PTAH_YELL_DIED              = 0,
                PTAH_YELL_START             = 1,
                PTAH_YELL_KILL_PLAYER       = 2,

                EVENT_PTAH_EXPLOSION        = 1,
                EVENT_SUMMON_SCARAB         = 2,
                EVENT_SUMMON_QUICKSAND      = 3,
                EVENT_EARTH_SPIKE           = 4,
                EVENT_FLAME_BOLT            = 5,
                EVENT_SUMMON_SAND_VORTEX    = 6,
                EVENT_RAGING_SMASH          = 7,
            };

            GuidList stalkersGUID;
            uint8 scarabsCount;
            uint8 horrorsCount;
            bool ptahExplosion;

            void Reset()
            {
                _Reset();
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_AGGRESSIVE);
                DespwanStalkers();
                scarabsCount = 0;
                horrorsCount = 0;
                ptahExplosion = false;
                stalkersGUID.begin();
            }

            void DespwanStalkers()
            {
                if (stalkersGUID.empty())
                    return;

                for (GuidList::const_iterator itr = stalkersGUID.begin(); itr != stalkersGUID.end(); ++itr)
                {
                    if (Creature* stalker = Unit::GetCreature(*me, (*itr)))
                    {
                        stalker->RemoveAllAuras();
                        stalker->DespawnOrUnsummon(2000);
                    }
                }

                stalkersGUID.clear();
            }

            void EnterCombat(Unit* /*who*/)
            {
                for (int i = 0; i < 11; ++i)
                    if (Creature* stalker = me->SummonCreature(NPC_BEETLE_STALKER, StalkerPos[i]))
                        stalkersGUID.push_back(stalker->GetGUID());

                _EnterCombat();
                Talk(PTAH_YELL_START);
                events.ScheduleEvent(EVENT_EARTH_SPIKE, 5000);
                events.ScheduleEvent(EVENT_FLAME_BOLT, urand(3000, 12000));
                events.ScheduleEvent(EVENT_RAGING_SMASH, urand(3000, 7000));
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(PTAH_YELL_DIED);
                DespwanStalkers();
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(PTAH_YELL_KILL_PLAYER);
            }

            void JustSummoned(Creature* summoned)
            {
                if (summoned->GetEntry() == NPC_BEETLE_STALKER)
                    return;

                summons.Summon(summoned);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_SCARAB_DIED:
                        ++scarabsCount;
                        CheckscarabsCount();
                        break;
                    case ACTION_HORROR_DIED:
                        ++horrorsCount;
                        CheckscarabsCount();
                        break;
                }
            }

            void CheckscarabsCount()
            {
                if (scarabsCount == 9 && horrorsCount == 2)
                {
                    if (IsHeroic())
                        summons.DespawnEntry(NPC_SAND_VORTEX);

                    me->RemoveAura(SPELL_PTAH_EXPLOSION);
                    events.Reset();
                    events.ScheduleEvent(EVENT_EARTH_SPIKE, 5000);
                    events.ScheduleEvent(EVENT_FLAME_BOLT, urand(3000, 12000));
                    events.ScheduleEvent(EVENT_RAGING_SMASH, urand(3000, 7000));
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetReactState(REACT_AGGRESSIVE);
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!ptahExplosion && me->GetHealthPct() <= 50)
                {
                    ptahExplosion = true;
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();
                    me->CastStop();
                    me->CastSpell(me, SPELL_SANDSTORM, false);
                    events.Reset();
                    events.ScheduleEvent(EVENT_SUMMON_SCARAB, 5000);
                    events.ScheduleEvent(EVENT_PTAH_EXPLOSION, 6000);

                    if (IsHeroic())
                        events.ScheduleEvent(EVENT_SUMMON_SAND_VORTEX, 8500);

                    if (!stalkersGUID.empty())
                    {
                        GuidList::iterator itr = stalkersGUID.begin();
                        uint8 Count = 0;

                        while (!stalkersGUID.empty() && Count < 11)
                        {
                            ++Count;

                            if (itr == stalkersGUID.end())
                                itr = stalkersGUID.begin();

                            if (Creature* stalker = Unit::GetCreature(*me, (*itr)))
                            {
                                if (Count < 10)
                                {
                                    ++itr;
                                    stalker->CastSpell(stalker, SPELL_BEETLE_BURROW, false);
                                }
                                else
                                {
                                    stalker->CastSpell(stalker, SPELL_SUMMON_HORROR, false, NULL, NULL, me->GetGUID());
                                    stalker->DespawnOrUnsummon(1000);
                                    itr = stalkersGUID.erase(itr);
                                }
                            }
                        }
                    }
                }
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
                        case EVENT_EARTH_SPIKE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                    me->CastSpell(target, SPELL_EARTH_SPIKE, false);

                                events.ScheduleEvent(EVENT_EARTH_SPIKE, urand(6000, 18000));
                            }
                            break;
                        case EVENT_FLAME_BOLT:
                            me->CastSpell(me, SPELL_FLAME_BOLT, false);
                            events.ScheduleEvent(EVENT_FLAME_BOLT, urand(12000, 36000));
                            break;
                        case EVENT_RAGING_SMASH:
                            me->CastSpell(me->GetVictim(), 83650, false);
                            events.ScheduleEvent(EVENT_RAGING_SMASH, urand(5000, 15000));
                            break;
                        case EVENT_SUMMON_SCARAB:
                            {
                                if (!stalkersGUID.empty())
                                {
                                    GuidList::const_iterator itr = stalkersGUID.begin();

                                    for (uint8 Count = 0; Count < 9; ++Count)
                                    {
                                        if (itr == stalkersGUID.end())
                                            itr = stalkersGUID.begin();

                                        if (Creature* stalker = Unit::GetCreature(*me, (*itr)))
                                        {
                                            stalker->CastSpell(stalker, SPELL_SUMMON_SCARAB, false, NULL, NULL, me->GetGUID());
                                            stalker->DespawnOrUnsummon(1000);
                                        }

                                        ++itr;
                                    }

                                    stalkersGUID.clear();
                                }
                            }
                            break;
                        case EVENT_PTAH_EXPLOSION:
                            me->CastSpell(me, SPELL_PTAH_EXPLOSION, false);
                            events.ScheduleEvent(EVENT_SUMMON_QUICKSAND, 1000);
                            break;
                        case EVENT_SUMMON_SAND_VORTEX:
                            {
                                if (IsHeroic())
                                {
                                    float x, y, z;
                                    me->GetPosition(x, y, z);

                                    if (Creature* vortex = me->SummonCreature(NPC_SAND_VORTEX, x, y, z))
                                    {
                                        vortex->GetMotionMaster()->Clear();
                                        vortex->GetMotionMaster()->MoveRandom(50.0f);
                                    }
                                }
                            }
                            break;
                        case EVENT_SUMMON_QUICKSAND:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                                {
                                    Position pos;
                                    target->GetRandomNearPosition(pos, frand(15.0f, 25.0f));

                                    if (Creature* quicksand = me->SummonCreature(NPC_QUICKSAND, pos, TEMPSUMMON_TIMED_DESPAWN, 8000))
                                        quicksand->CastSpell(quicksand, SPELL_QUICKSAND, true);
                                }

                                events.ScheduleEvent(EVENT_SUMMON_QUICKSAND, 8000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_ptah_jeweled_scarab : public CreatureScript
{
    public:
        npc_ptah_jeweled_scarab() : CreatureScript("npc_ptah_jeweled_scarab") { }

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
                EVENT_BORN_1            = 1,
                EVENT_BORN_2            = 2,
                EVENT_SMASH             = 3,

                SPELL_SUBMERGE_VISUAL   = 26234,
                SPELL_EMERGE            = 65982,
            };

            EventMap events;

            void InitializeAI()
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_PASSIVE);
                me->SetInCombatWithZone();
                me->AddAura(SPELL_SUBMERGE_VISUAL, me);
                events.ScheduleEvent(EVENT_BORN_1, 100);
            }

            void JustDied(Unit* /*killer*/)
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* ptah = Unit::GetCreature(*me, instance->GetGuidData(DATA_PTAH)))
                        if (ptah->IsAIEnabled())
                            ptah->AI()->DoAction(ACTION_SCARAB_DIED);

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
                        case EVENT_BORN_1:
                            me->CastSpell(me, SPELL_EMERGE, false);
                            events.ScheduleEvent(EVENT_BORN_2, 1000);
                            break;
                        case EVENT_BORN_2:
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            me->SetReactState(REACT_AGGRESSIVE);
                            me->RemoveAura(SPELL_SUBMERGE_VISUAL);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_ptah_dustbone_horror : public CreatureScript
{
    public:
        npc_ptah_dustbone_horror() : CreatureScript("npc_ptah_dustbone_horror") { }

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
                EVENT_BORN_1            = 1,
                EVENT_BORN_2            = 2,
                EVENT_SMASH             = 3,

                SPELL_SUBMERGE_VISUAL   = 26234,
                SPELL_EMERGE            = 65982,
                SPELL_BIRTH             = 26586,
                SPELL_SMASH             = 75453,
            };

            EventMap events;

            void InitializeAI()
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_PASSIVE);
                me->SetInCombatWithZone();
                me->AddAura(SPELL_SUBMERGE_VISUAL, me);
                events.ScheduleEvent(EVENT_BORN_1, 500);
            }

            void JustDied(Unit* /*killer*/)
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* ptah = Unit::GetCreature(*me, instance->GetGuidData(DATA_PTAH)))
                        if (ptah->IsAIEnabled())
                            ptah->AI()->DoAction(ACTION_HORROR_DIED);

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
                        case EVENT_BORN_1:
                            me->RemoveAura(SPELL_SUBMERGE_VISUAL);
                            me->CastSpell(me, SPELL_BIRTH, false);
                            events.ScheduleEvent(EVENT_BORN_2, 5700);
                            break;
                        case EVENT_BORN_2:
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            me->SetReactState(REACT_AGGRESSIVE);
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

class npc_ptah_camel : public CreatureScript
{
    public:
        npc_ptah_camel() : CreatureScript("npc_ptah_camel") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) { }

            enum
            {
                EVENT_CHECK_AREA    = 1,
                AREA_TOMB           = 5610,
            };

            EventMap events;

            void PassengerBoarded(Unit* /*who*/, int8 /*seatId*/, bool apply)
            {
                if (!apply)
                {
                    events.Reset();
                    me->SetHomePosition(*me);
                    InstanceScript* instance = me->GetInstanceScript();

                    if (instance && instance->GetBossState(DATA_PTAH) == IN_PROGRESS)
                        me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                }
                else
                    events.ScheduleEvent(EVENT_CHECK_AREA, 5000);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_CHECK_AREA)
                {
                    if (me->GetAreaId() != AREA_TOMB)
                        me->DespawnOrUnsummon();

                    events.ScheduleEvent(EVENT_CHECK_AREA, 5000);
                }
            }
        };
};

class spell_ptah_explosion : public SpellScriptLoader
{
    public:
        spell_ptah_explosion() : SpellScriptLoader("spell_ptah_explosion") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void EffectDeath(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                GetTarget()->SetFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_FEIGN_DEATH);
                GetTarget()->SetFlag(UNIT_DYNAMIC_FLAGS, UNIT_DYNFLAG_DEAD);
                GetTarget()->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            }

            void EffectRevive(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                GetTarget()->RemoveFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_FEIGN_DEATH);
                GetTarget()->RemoveFlag(UNIT_DYNAMIC_FLAGS, UNIT_DYNFLAG_DEAD);
                GetTarget()->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::EffectDeath, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::EffectRevive, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_earthrager_ptah()
{
    new boss_ptah();
    new npc_ptah_jeweled_scarab();
    new npc_ptah_dustbone_horror();
    new npc_ptah_camel();

    new spell_ptah_explosion();
}

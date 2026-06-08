#include "dragon_soul.h"
#include "ArraySize.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "CreatureTextMgr.h"
#include "MoveSpline.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "ScriptMgr.h"
#include "SpellScript.h"
#include "Vehicle.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "ObjectVisitors.hpp"
#include "World.h"

#include <array>

class CreatureEntryWithAIDataCheck
{
    public:
        CreatureEntryWithAIDataCheck(Unit const* newsearcher, float newRange, uint32 newEntry, uint32 newType, uint32 newData)
            : searcher(newsearcher)
            , range(newRange)
            , entry(newEntry)
            , type(newType)
            , data(newData)
        { }

        bool operator()(Unit* unit)
        {
            if (searcher != unit
                && unit->IsAlive()
                && unit->GetEntry() == entry
                && unit->IsAIEnabled()
                && unit->GetAI()->GetData(type) == data
                && searcher->GetExactDist(unit) <= range)
            {
                range = searcher->GetExactDist(unit);
                return true;
            }

            return false;
        }

        float GetLastRange() const { return range; }

    private:
        Unit const* searcher;
        float range;
        uint32 entry;
        uint32 type;
        uint32 data;

        // prevent clone this object
        CreatureEntryWithAIDataCheck(CreatureEntryWithAIDataCheck const&);
};

class DSPortalCast : public BasicEvent
{
    public:
        DSPortalCast(Unit* owner)
            : m_owner(owner)
        { }

        bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
        {
            if (Creature* portal = m_owner->FindNearestCreature(57231, 20.f))
                m_owner->CastSpell(portal, 108096, false);

            return true;
        }

    private:
        Unit* m_owner;
};

class npc_dragon_soul_twilight_siege_captain : public CreatureScript
{
    public:
        npc_dragon_soul_twilight_siege_captain() : CreatureScript("npc_dragon_soul_twilight_siege_captain") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void Reset()
            {
                me->m_Events.AddEvent(new DSPortalCast(me), me->m_Events.CalculateTime(1000));
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CastStop();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_dragon_soul_earthen_destroyer : public CreatureScript
{
    public:
        npc_dragon_soul_earthen_destroyer() : CreatureScript("npc_dragon_soul_earthen_destroyer") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_BOULDER_SMASH     = 1,
                EVENT_DUST_STORM        = 2,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
                me->m_Events.AddEvent(new DSPortalCast(me), me->m_Events.CalculateTime(1000));
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CastStop();
                events.ScheduleEvent(EVENT_BOULDER_SMASH, urand(3000, 7000));
                events.ScheduleEvent(EVENT_DUST_STORM, urand(8000, 14000));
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
                        case EVENT_BOULDER_SMASH:
                            me->CastSpell((Unit*)NULL, 107596, false);
                            events.ScheduleEvent(EVENT_BOULDER_SMASH, urand(7000, 14000));
                            break;
                        case EVENT_DUST_STORM:
                            me->CastSpell(me, 107682, false);
                            events.ScheduleEvent(EVENT_DUST_STORM, urand(7000, 14000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_dragon_soul_boulder_smash_selector : public SpellScriptLoader
{
    public:
        spell_dragon_soul_boulder_smash_selector() : SpellScriptLoader("spell_dragon_soul_boulder_smash_selector") { }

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

                caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, true);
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

class npc_dragon_soul_ancient_water_lord : public CreatureScript
{
    public:
        npc_dragon_soul_ancient_water_lord() : CreatureScript("npc_dragon_soul_ancient_water_lord") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_FLOOD         = 1,
                EVENT_DRENCHED      = 2,
            };

            EventMap events;
            bool died;

            void Reset()
            {
                died = false;
                events.Reset();
                me->SetReactState(REACT_AGGRESSIVE);
                me->m_Events.AddEvent(new DSPortalCast(me), me->m_Events.CalculateTime(1000));
            }

            void JustSummoned(Creature* summoned)
            {
                if (summoned->GetEntry() == 57206)
                    summoned->CastSpell(summoned, 107751, false);
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CastStop();
                events.ScheduleEvent(EVENT_FLOOD, urand(3000, 7000));
                events.ScheduleEvent(EVENT_DRENCHED, urand(5000, 10000));
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth() && !died)
                {
                    died = true;

                    if (InstanceScript* instance = me->GetInstanceScript())
                        if (instance->IsEncounterInProgress())
                            return;

                    me->CastSpell(me, 107780, false);
                }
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
                        case EVENT_FLOOD:
                            me->CastSpell((Unit*)NULL, 107796, true);
                            events.ScheduleEvent(EVENT_FLOOD, urand(10000, 15000));
                            break;
                        case EVENT_DRENCHED:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true, -107801))
                                    me->CastSpell(target, 107801, false);

                                events.ScheduleEvent(EVENT_DRENCHED, urand(5000, 10000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_dragon_soul_flood : public SpellScriptLoader
{
    public:
        spell_dragon_soul_flood() : SpellScriptLoader("spell_dragon_soul_flood") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void HandleTick(AuraEffect const* /*aurEff*/)
            {
                // TODO: this is hack, need to remove after trigger to victim will be implemented
                PreventDefaultAction();
                Unit* caster = GetCaster();
                Unit* target = GetTarget();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, false);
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

class spell_dragon_soul_flood_damage : public SpellScriptLoader
{
    public:
        spell_dragon_soul_flood_damage() : SpellScriptLoader("spell_dragon_soul_flood_damage") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void HandleTick(AuraEffect const* /*aurEff*/)
            {
                // TODO: this is hack, need to remove after trigger to victim will be implemented
                PreventDefaultAction();
                Unit* caster = GetCaster();
                Unit* target = GetTarget();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, true);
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

class spell_dragon_soul_flood_selector : public SpellScriptLoader
{
    public:
        spell_dragon_soul_flood_selector() : SpellScriptLoader("spell_dragon_soul_flood_selector") { }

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

const Position StalkerSP[20]=
{
    {-1866.564f, -2445.378f, 52.311f, 4.013f},
    {-1844.328f, -2452.847f, 51.862f, 3.350f},
    {-1849.240f, -2446.267f, 52.057f, 3.610f},
    {-1838.005f, -2458.363f, 51.863f, 2.670f},
    {-1853.890f, -2440.832f, 52.201f, 1.178f},
    {-1831.054f, -2464.222f, 51.867f, 2.670f},
    {-1823.319f, -2467.661f, 51.857f, 2.670f},
    {-1806.710f, -2486.097f, 52.284f, 2.670f},
    {-1815.585f, -2472.729f, 51.922f, 2.670f},
    {-1807.714f, -2474.998f, 52.200f, 2.670f},
    {-1823.299f, -2309.767f, 52.247f, 2.907f},
    {-1839.226f, -2329.535f, 51.860f, 2.847f},
    {-1844.627f, -2334.896f, 51.854f, 2.535f},
    {-1828.944f, -2321.918f, 51.969f, 3.505f},
    {-1833.590f, -2325.228f, 51.854f, 3.463f},
    {-1858.274f, -2351.559f, 51.988f, 1.716f},
    {-1862.063f, -2358.637f, 52.240f, 1.583f},
    {-1850.009f, -2340.253f, 51.865f, 2.184f},
    {-1868.976f, -2360.278f, 52.311f, 2.536f},
    {-1854.030f, -2345.915f, 51.861f, 1.918f},
};

class npc_dragon_soul_twilight_portal : public CreatureScript
{
    class DSStalkerBoom : public BasicEvent
    {
        public:
            DSStalkerBoom(Creature* caster, Creature* target)
                : mm_caster(caster)
                , m_target(target)
            { }

            bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
            {
                mm_caster->CastSpell(m_target, 108062, false);
                mm_caster->SetDisplayId(11686);
                return true;
            }

        private:
            Creature* mm_caster;
            Creature* m_target;
    };

    public:
        npc_dragon_soul_twilight_portal() : CreatureScript("npc_dragon_soul_twilight_portal") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , active(false)
            { }

            InstanceScript* instance;
            ObjectGuid stalkerGUID[5];
            bool active;

            void InitializeAI()
            {
                ASSERT(instance);
                Reset();
            }

            void Reset()
            {
                me->SetReactState(REACT_PASSIVE);

                if (active)
                    me->CastSpell(me, 108012, false);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_PORTAL_ID)
                {
                    active = true;
                    me->CastSpell(me, 108012, false);
                    uint8 stalkerId = data * 5;

                    for (int i = 0; i < 5; ++i)
                        if (Creature* creature = me->SummonCreature(57261, StalkerSP[stalkerId + i]))
                            stalkerGUID[i] = creature->GetGUID();
                }
            }

            void JustSummoned(Creature* summoned)
            {
                if (summoned->GetEntry() == 57259)
                {
                    summoned->SetReactState(REACT_PASSIVE);
                    summoned->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    summoned->setActive(true);
                    summoned->CastSpell(summoned, 107996, false);

                    if (Creature* stalker = ObjectAccessor::GetCreature(*me, stalkerGUID[urand(0, 4)]))
                    {
                        summoned->GetMotionMaster()->MovePointSmooth(*stalker, false, false);
                        summoned->m_Events.AddEvent(new DSStalkerBoom(summoned, stalker), summoned->m_Events.CalculateTime(summoned->GetSplineDuration() - 250));
                    }
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                me->SetDisplayId(27823);
                me->DespawnOrUnsummon(5000);
            }

            void UpdateAI(uint32 diff) { }
        };
};

class npc_dragon_soul_eye_of_gorath : public CreatureScript
{
    public:
        npc_dragon_soul_eye_of_gorath() : CreatureScript("npc_dragon_soul_eye_of_gorath") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_EYE_OF_GORATH_SHADOW_GAZE   = 1,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
                SetCombatMovement(false);
                me->CastSpell(me, 103932, false);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_EYE_OF_GORATH_SHADOW_GAZE, urand(5000, 10000));

                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* zonozz = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_WARLORD_ZONOZZ)))
                        if (zonozz->IsAIEnabled())
                            zonozz->GetAI()->DoAction(100);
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

                if (events.ExecuteEvent() == EVENT_EYE_OF_GORATH_SHADOW_GAZE)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.f, true))
                        me->CastSpell(target, 109391, false);

                    events.ScheduleEvent(EVENT_EYE_OF_GORATH_SHADOW_GAZE, urand(5000, 10000));
                }
            }
        };
};

class npc_dragon_soul_flail_of_gorath final : public CreatureScript
{
    class SludgeSpewEvent final : public BasicEvent
    {
        public:
            SludgeSpewEvent(Unit *caster, Unit const *target, uint32 spellEntry)
                : m_caster(caster)
                , m_targetGuid(target->GetGUID())
                , m_spellEntry(spellEntry)
            { }

            bool Execute(uint64 /*execTime*/, uint32 /*diff*/) final
            {
                if (auto const target = ObjectAccessor::GetUnit(*m_caster, m_targetGuid))
                    m_caster->CastSpell(target, m_spellEntry, true);
                return true;
            }

        private:
            Unit *m_caster;
            ObjectGuid m_targetGuid;
            uint32 m_spellEntry;
    };

    public:
        npc_dragon_soul_flail_of_gorath() : CreatureScript("npc_dragon_soul_flail_of_gorath") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_FLAIL_OF_GORATH_DUMMY_NUKE    = 1,
                EVENT_FLAIL_OF_GORATH_WILD_FLAIL    = 2,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
                SetCombatMovement(false);
                me->CastSpell(me, 109352, false);
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* zonozz = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_WARLORD_ZONOZZ)))
                        if (zonozz->IsAIEnabled())
                            zonozz->GetAI()->DoAction(100);

                events.ScheduleEvent(EVENT_FLAIL_OF_GORATH_DUMMY_NUKE, urand(3000, 7000));
                events.ScheduleEvent(EVENT_FLAIL_OF_GORATH_WILD_FLAIL, urand(3000, 7000));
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
                        case EVENT_FLAIL_OF_GORATH_DUMMY_NUKE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.f, true))
                                {
                                    me->CastSpell(target, 105898, false);
                                    me->m_Events.AddEvent(new SludgeSpewEvent(me, target, 110102), me->m_Events.CalculateTime(1000));
                                }

                                events.ScheduleEvent(EVENT_FLAIL_OF_GORATH_DUMMY_NUKE, urand(4000, 8000));
                            }
                            break;
                        case EVENT_FLAIL_OF_GORATH_WILD_FLAIL:
                            me->CastSpell((Unit*)NULL, 109199, false);
                            events.ScheduleEvent(EVENT_FLAIL_OF_GORATH_WILD_FLAIL, urand(7000, 14000));
                            break;
                    }
                }
            }
        };
};

class npc_dragon_soul_claw_of_gorath : public CreatureScript
{
    public:
        npc_dragon_soul_claw_of_gorath() : CreatureScript("npc_dragon_soul_claw_of_gorath") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_CLAW_OF_GORATH_OOZE_SPIT              = 1,
                EVENT_CLAW_OF_GORATH_TENTACLE_TOSS          = 2,
                EVENT_CLAW_OF_GORATH_TENTACLE_TOSS_THROW    = 3,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
                SetCombatMovement(false);
                me->CastSpell(me, 109365, false);
            }

            void PassengerBoarded(Unit* /*who*/, int8 /*seatId*/, bool apply)
            {
                if (apply)
                    events.ScheduleEvent(EVENT_CLAW_OF_GORATH_TENTACLE_TOSS_THROW, 2000);
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* zonozz = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_WARLORD_ZONOZZ)))
                        if (zonozz->IsAIEnabled())
                            zonozz->GetAI()->DoAction(100);

                events.ScheduleEvent(EVENT_CLAW_OF_GORATH_OOZE_SPIT, 1000);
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
                        case EVENT_CLAW_OF_GORATH_OOZE_SPIT:
                            {
                                if (!me->IsWithinMeleeRange(me->GetVictim()))
                                {
                                    ThreatContainer::StorageType const& threatlist = me->getThreatManager().getThreatList();

                                    for (auto i = threatlist.begin(); i != threatlist.end(); ++i)
                                    {
                                        if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                                        {
                                            if (me->IsWithinMeleeRange(target))
                                            {
                                                me->getThreatManager().addThreat(target, me->getThreatManager().getThreat(me->GetVictim()));
                                                me->getThreatManager().modifyThreatPercent(me->GetVictim(), -100);
                                                AttackStart(target);
                                                events.ScheduleEvent(EVENT_CLAW_OF_GORATH_OOZE_SPIT, 2000);
                                                return;
                                            }
                                        }
                                    }

                                    me->CastSpell(me->GetVictim(), 109396, false);
                                }

                                events.ScheduleEvent(EVENT_CLAW_OF_GORATH_OOZE_SPIT, 2000);
                            }
                            break;
                        case EVENT_CLAW_OF_GORATH_TENTACLE_TOSS:
                            me->CastSpell((Unit*)NULL, 109197, false);
                            events.ScheduleEvent(EVENT_CLAW_OF_GORATH_TENTACLE_TOSS, urand(20000, 40000));
                            break;
                        case EVENT_CLAW_OF_GORATH_TENTACLE_TOSS_THROW:
                            me->CastSpell((Unit*)NULL, 109237, false);
                            me->CastSpell(me, 109243, false);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_dragon_soul_tentacle_toss_selector_initial : public SpellScriptLoader
{
    public:
        spell_dragon_soul_tentacle_toss_selector_initial() : SpellScriptLoader("spell_dragon_soul_tentacle_toss_selector_initial") { }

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

                caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, true);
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

class spell_dragon_soul_tentacle_toss_script_effect_ride : public SpellScriptLoader
{
    public:
        spell_dragon_soul_tentacle_toss_script_effect_ride() : SpellScriptLoader("spell_dragon_soul_tentacle_toss_script_effect_ride") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->CastSpell((Unit*)NULL, GetSpellInfo()->Effects[EFFECT_0].BasePoints, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_dragon_soul_tentacle_toss_selector_jump : public SpellScriptLoader
{
    public:
        spell_dragon_soul_tentacle_toss_selector_jump() : SpellScriptLoader("spell_dragon_soul_tentacle_toss_selector_jump") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& unitList)
            {
                if (unitList.empty())
                    return;

                if (Unit* caster = GetCaster())
                {
                    unitList.sort(Trinity::ObjectDistanceOrderPred(caster, false));
                    unitList.resize(1);
                }
            }

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_dragon_soul_tentacle_toss_script_effect_jump : public SpellScriptLoader
{
    public:
        spell_dragon_soul_tentacle_toss_script_effect_jump() : SpellScriptLoader("spell_dragon_soul_tentacle_toss_script_effect_jump") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                {
                    if (Vehicle* vehicle = caster->GetVehicleKit())
                    {
                        if (Unit* passenger = vehicle->GetPassenger(0))
                        {
                            passenger->ExitVehicle();
                            caster->CastSpell(passenger, 109241, true);
                        }
                    }
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_dragon_soul_tentacle_toss_jump : public SpellScriptLoader
{
    public:
        spell_dragon_soul_tentacle_toss_jump() : SpellScriptLoader("spell_dragon_soul_tentacle_toss_jump") { }

    private:
        class spell_dragon_soul_tentacle_toss_jump_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_dragon_soul_tentacle_toss_jump_SpellScript)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                if (Unit* caster = GetCaster())
                    caster->CastSpell((Unit*)NULL, GetSpellInfo()->Effects[effIndex].TriggerSpell, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_dragon_soul_tentacle_toss_jump_SpellScript::ExtraEffect, EFFECT_0, SPELL_EFFECT_JUMP);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_dragon_soul_tentacle_toss_jump_SpellScript();
        }
};

class npc_dragon_soul_acidic_globule : public CreatureScript
{
    public:
        npc_dragon_soul_acidic_globule() : CreatureScript("npc_dragon_soul_acidic_globule") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_DIGESTIVE_ACID        = 1,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* yorsahj = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_YORSAHJ_THE_UNSLEEPING)))
                        if (yorsahj->IsAIEnabled())
                            yorsahj->GetAI()->DoAction(100);

                events.ScheduleEvent(EVENT_DIGESTIVE_ACID, urand(3000, 7000));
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

                if (events.ExecuteEvent() == EVENT_DIGESTIVE_ACID)
                {
                    me->CastSpell((Unit*)NULL, 108419, false);
                    events.ScheduleEvent(EVENT_DIGESTIVE_ACID, urand(3000, 7000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_dragon_soul_glowing_globule : public CreatureScript
{
    public:
        npc_dragon_soul_glowing_globule() : CreatureScript("npc_dragon_soul_glowing_globule") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void EnterCombat(Unit* /*who*/)
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* yorsahj = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_YORSAHJ_THE_UNSLEEPING)))
                        if (yorsahj->IsAIEnabled())
                            yorsahj->GetAI()->DoAction(100);

                me->CastSpell(me, 108221, false);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_dragon_soul_crimson_globule : public CreatureScript
{
    public:
        npc_dragon_soul_crimson_globule() : CreatureScript("npc_dragon_soul_crimson_globule") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_SEARING_BLOOD     = 1,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* yorsahj = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_YORSAHJ_THE_UNSLEEPING)))
                        if (yorsahj->IsAIEnabled())
                            yorsahj->GetAI()->DoAction(100);

                events.ScheduleEvent(EVENT_SEARING_BLOOD, urand(3000, 7000));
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

                if (events.ExecuteEvent() == EVENT_SEARING_BLOOD)
                {
                    me->CastSpell((Unit*)NULL, 108218, false);
                    events.ScheduleEvent(EVENT_SEARING_BLOOD, urand(3000, 7000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_dragon_soul_cobalt_globule : public CreatureScript
{
    public:
        npc_dragon_soul_cobalt_globule() : CreatureScript("npc_dragon_soul_cobalt_globule") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void EnterCombat(Unit* /*who*/)
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* yorsahj = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_YORSAHJ_THE_UNSLEEPING)))
                        if (yorsahj->IsAIEnabled())
                            yorsahj->GetAI()->DoAction(100);

                me->CastSpell(me, 108223, false);
            }

            void JustDied(Unit* /*killer*/)
            {
                me->CastSpell((Unit*)NULL, 108228, false);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_dragon_soul_black_globule : public CreatureScript
{
    public:
        npc_dragon_soul_black_globule() : CreatureScript("npc_dragon_soul_black_globule") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_PSYCHIC_SLICE = 1,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* yorsahj = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_YORSAHJ_THE_UNSLEEPING)))
                        if (yorsahj->IsAIEnabled())
                            yorsahj->GetAI()->DoAction(100);

                events.ScheduleEvent(EVENT_PSYCHIC_SLICE, urand(3000, 7000));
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

                if (events.ExecuteEvent() == EVENT_PSYCHIC_SLICE)
                {
                    me->CastSpell(me->GetVictim(), 108922, false);
                    events.ScheduleEvent(EVENT_PSYCHIC_SLICE, urand(3000, 7000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_dragon_soul_shadowed_globule : public CreatureScript
{
    public:
        npc_dragon_soul_shadowed_globule() : CreatureScript("npc_dragon_soul_shadowed_globule") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_DEEP_CORRUPTION   = 1,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* yorsahj = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_YORSAHJ_THE_UNSLEEPING)))
                        if (yorsahj->IsAIEnabled())
                            yorsahj->GetAI()->DoAction(100);

                events.ScheduleEvent(EVENT_DEEP_CORRUPTION, urand(3000, 7000));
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

                if (events.ExecuteEvent() == EVENT_DEEP_CORRUPTION)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true, -108220))
                        me->CastSpell(target, 108220, false);

                    events.ScheduleEvent(EVENT_DEEP_CORRUPTION, urand(5000, 10000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_dragon_soul_deep_corruption_proc : public SpellScriptLoader
{
    public:
        spell_dragon_soul_deep_corruption_proc() : SpellScriptLoader("spell_dragon_soul_deep_corruption_proc") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            bool CheckProc(ProcEventInfo &eventInfo)
            {
                if (eventInfo.GetSpellInfo()->SpellFamilyName == SPELLFAMILY_GENERIC)
                    return false;

                switch (eventInfo.GetSpellInfo()->Id)
                {
                    case 34299: // Leader of the Pack
                    case 53652: // Beacon of Light
                    case 86273: // Illuminated Healing (Rank 1)
                    case 633:   // Lay on Hands
                    case 85673: // Word of Glory
                    case 19236: // Desperate Prayer
                    case 48153: // Guardian Spirit
                    case 33110: // Prayer of Mending
                    case 2944:  // Devouring Plague
                    case 379:   // Earth Shield
                    case 51945: // Earthliving
                    case 45470: // Death Strike
                    case 48743: // Death Pact
                    case 48982: // Rune Tap
                    case 47633: // Death Coil
                    case 53353: // Chimera Shot
                    case 73651: // Recuperate
                    case 6262:  // Healthstone
                    case 34428: // Victory Rush
                    case 87736: // Healing Stream Totem
                        return false;
                }

                return true;
            }

            void Register()
            {
                DoCheckProc += AuraCheckProcFn(aura_script_impl::CheckProc);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_dragon_soul_deep_corruption : public SpellScriptLoader
{
    public:
        spell_dragon_soul_deep_corruption() : SpellScriptLoader("spell_dragon_soul_deep_corruption") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnPeriodic(AuraEffect const* /*aurEff*/)
            {
                if (GetStackAmount() >= 5)
                {
                    if (Unit* target = GetTarget())
                        target->CastSpell((Unit*)NULL, 109390, true);

                    Remove(AURA_REMOVE_BY_DEFAULT);
                }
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

class npc_dragon_soul_faceless_corruptor : public CreatureScript
{
    public:
        npc_dragon_soul_faceless_corruptor() : CreatureScript("npc_dragon_soul_faceless_corruptor") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_SHADOW_BOLT   = 1,
                EVENT_SHADOW_NOVA   = 2,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_SHADOW_BOLT, urand(3000, 7000));
                events.ScheduleEvent(EVENT_SHADOW_NOVA, urand(3000, 7000));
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
                        case EVENT_SHADOW_BOLT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                    me->CastSpell(target, 96516, false);

                                events.ScheduleEvent(EVENT_SHADOW_BOLT, urand(3000, 7000));
                            }
                            break;
                        case EVENT_SHADOW_NOVA:
                            me->CastSpell((Unit*)NULL, 99715, false);
                            events.ScheduleEvent(EVENT_SHADOW_NOVA, urand(5000, 10000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_dragon_soul_ruin_tentacle : public CreatureScript
{
    public:
        npc_dragon_soul_ruin_tentacle() : CreatureScript("npc_dragon_soul_ruin_tentacle") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void Reset()
            {
                SetCombatMovement(false);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_dragon_soul_drake_attack_maw : public CreatureScript
{
    public:
        npc_dragon_soul_drake_attack_maw(const char* scriptName, uint32 summonHaloSpellEntry)
            : CreatureScript(scriptName)
            , m_summonHaloSpellEntry(summonHaloSpellEntry)
        { }

    private:
        uint32 m_summonHaloSpellEntry;

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl>(creature, m_summonHaloSpellEntry);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature, uint32 summonHaloSpellEntry)
                : ScriptedAI(creature)
                , m_summonHaloSpellEntry(summonHaloSpellEntry)
            { }

            enum
            {
                EVENT_BOARD_SUMMONER    = 1,
                EVENT_START_FLY         = 2,
                EVENT_FINISH_FLY        = 3,
            };

            EventMap events;
            uint32 m_summonHaloSpellEntry;

            void InitializeAI()
            {
                Reset();
                events.ScheduleEvent(EVENT_BOARD_SUMMONER, 500);
            }

            void Reset()
            {
                events.Reset();
            }

            void PassengerBoarded(Unit* who, int8 /*seatId*/, bool apply)
            {
                if (!apply)
                {
                    who->SetVehicle(NULL);
                    who->CastSpell((Unit*)NULL, m_summonHaloSpellEntry, false);
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BOARD_SUMMONER:
                            me->CastSpell((Unit*)NULL, 108583, false);
                            events.ScheduleEvent(EVENT_START_FLY, 2000);
                            break;
                        case EVENT_START_FLY:
                            me->GetMotionMaster()->MoveSplinePath(1, true, false, 25.f);
                            events.ScheduleEvent(EVENT_FINISH_FLY, me->GetSplineDuration() + 500);
                            break;
                        case EVENT_FINISH_FLY:
                            me->CastSpell(me, 50630, false);
                            me->GetMotionMaster()->MoveSplinePath(2, true, false, 25.f);
                            me->DespawnOrUnsummon(me->GetSplineDuration());
                            break;
                    }
                }
            }
        };
};

class spell_dragon_soul_force_summoner_to_ride_vehicle : public SpellScriptLoader
{
    public:
        spell_dragon_soul_force_summoner_to_ride_vehicle() : SpellScriptLoader("spell_dragon_soul_force_summoner_to_ride_vehicle") { }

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

                target->CastSpell(caster, GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

const Position MawJP[2]=
{
    // Gorath
    { -1745.561f, -1846.071f, -221.3837f, 1.26f },
    // Shuma
    { -1852.208f, -3071.264f, -178.3427f, 0.45f },
};

enum
{
    GORATH_JP_ID    = 0,
    SHUMA_JP_ID     = 1,
};

class DSHaloJump : public BasicEvent
{
    public:
        DSHaloJump(Unit* owner, const Position& pos)
            : m_owner(owner)
            , m_pos(&pos)
        { }

        bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
        {
            m_owner->GetMotionMaster()->MoveJump(*m_pos, 35.f, 20.f);
            return true;
        }

    private:
        Unit* m_owner;
        const Position* m_pos;
};

class npc_dragon_soul_halo_jump_parachute : public CreatureScript
{
    public:
        npc_dragon_soul_halo_jump_parachute(const char* scriptName, uint8 jumpPosId)
            : CreatureScript(scriptName)
            , m_jumpPosId(jumpPosId)
        { }

    private:
        uint8 m_jumpPosId;

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl>(creature, m_jumpPosId);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature, uint8 jumpPosId)
                : ScriptedAI(creature)
                , m_jumpPosId(jumpPosId)
            { }

            enum
            {
                EVENT_BOARD_SUMMONER    = 1,
                EVENT_FINISH_FLY        = 2,
                EVENT_BOSS_SAY          = 3
            };

            EventMap events;
            uint8 m_jumpPosId;

            void InitializeAI()
            {
                Reset();
                me->GetMotionMaster()->MoveSplinePath(1, true, false, 45.f);
                events.ScheduleEvent(EVENT_BOARD_SUMMONER, 1000);
                events.ScheduleEvent(EVENT_BOSS_SAY, 6000);
            }

            void Reset()
            {
                events.Reset();
            }

            void PassengerBoarded(Unit* who, int8 /*seatId*/, bool apply)
            {
                if (!apply)
                    who->m_Events.AddEvent(new DSHaloJump(who, MawJP[m_jumpPosId]), who->m_Events.CalculateTime(0));
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BOARD_SUMMONER:
                            me->CastSpell((Unit*)NULL, 108583, false);
                            events.ScheduleEvent(EVENT_FINISH_FLY, me->GetSplineDuration() - 500);
                            break;
                        case EVENT_FINISH_FLY:
                            me->CastSpell(me, 50630, false);
                            me->DespawnOrUnsummon(1000);
                            break;
                        case EVENT_BOSS_SAY:
                        {
                            if (InstanceScript* instance = me->GetInstanceScript())
                            {
                                if (!instance->GetData(m_jumpPosId ? TYPE_WARDEN_SHUMA : TYPE_WARDEN_GORATH))
                                {
                                    if (Creature* boss = ObjectAccessor::GetCreature(*me, instance->GetGuidData(m_jumpPosId ? TYPE_YORSAHJ_THE_UNSLEEPING : TYPE_WARLORD_ZONOZZ)))
                                    {
                                        if (boss->IsAlive() && boss->IsAIEnabled())
                                        {
                                                boss->AI()->Talk((m_jumpPosId ? 13 : 1));
                                                boss->AI()->Talk((m_jumpPosId ? 14 : 2), ObjectGuid::Empty, false, sWorld->getFloatConfig(CONFIG_LISTEN_RANGE_YELL));
                                        }
                                    }
                                    instance->SetData(m_jumpPosId ? TYPE_WARDEN_SHUMA : TYPE_WARDEN_GORATH, 1);
                                }
                            }
                        }
                        break;
                    }
                }
            }
        };
};

const Position DragonStalkerSP[3]=
{
    { -1783.894f, -2419.321f, 45.754f, 0.000f },
    { -1785.644f, -2369.229f, 45.750f, 0.000f },
    { -1761.410f, -2391.253f, 45.754f, 0.000f },
};

enum
{
    EIENDORMI_ID        = 0,
    VALEERA_ID          = 1,
    NETHESTRASZ_ID      = 2,
};

class npc_dragon_soul_drake_summoner : public CreatureScript
{
    public:
        npc_dragon_soul_drake_summoner(const char* scriptName, uint32 clickSpell,
            uint32 clickSpellVisual, uint8 maxBossTypeCheck, uint8 stalkerPosId)
            : CreatureScript(scriptName)
            , m_clickSpell(clickSpell)
            , m_clickSpellVisual(clickSpellVisual)
            , m_maxBossTypeCheck(maxBossTypeCheck)
            , m_stalkerPosId(stalkerPosId)
        { }

    private:
        uint32 m_clickSpell;
        uint32 m_clickSpellVisual;
        uint8 m_maxBossTypeCheck;
        uint8 m_stalkerPosId;

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl>(creature, m_clickSpell, m_clickSpellVisual, m_maxBossTypeCheck, m_stalkerPosId);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature, uint32 clickSpell, uint32 clickSpellVisual,
            uint8 maxBossTypeCheck, uint8 stalkerPosId)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , m_clickSpell(clickSpell)
                , m_clickSpellVisual(clickSpellVisual)
                , m_maxBossTypeCheck(maxBossTypeCheck)
                , m_stalkerPosId(stalkerPosId)
            { }

            enum
            {
                EVENT_RESET_CLICK           = 1,
                EVENT_CLICK_SPELL_VISUAL    = 2,
            };

            InstanceScript* instance;
            EventMap events;
            ObjectGuid stalkerGUID;
            uint32 m_clickSpell;
            uint32 m_clickSpellVisual;
            uint8 m_maxBossTypeCheck;
            uint8 m_stalkerPosId;

            void InitializeAI()
            {
                ASSERT(instance);
                Reset();

                if (Creature* stalker = me->SummonCreature(45979, DragonStalkerSP[m_stalkerPosId]))
                    stalkerGUID = stalker->GetGUID();
            }

            void Reset()
            {
                events.Reset();

                for (int i = TYPE_MORCHOK; i <= m_maxBossTypeCheck; ++i)
                {
                    if (instance->GetBossState(i) != DONE)
                    {
                        me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                        return;
                    }
                }

                events.ScheduleEvent(EVENT_CLICK_SPELL_VISUAL, 1000);
                me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
            }

            void OnSpellClick(Unit* player, bool& /*result*/)
            {
                player->CastSpell((Unit*)NULL, m_clickSpell, false);
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                events.ScheduleEvent(EVENT_RESET_CLICK, 2000);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_RESET_CLICK:
                            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                            break;
                        case EVENT_CLICK_SPELL_VISUAL:
                            {
                                if (Creature* stalker = ObjectAccessor::GetCreature(*me, stalkerGUID))
                                    stalker->CastSpell(me, m_clickSpellVisual, false);

                                events.ScheduleEvent(EVENT_CLICK_SPELL_VISUAL, 6000);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_dragon_soul_life_warden : public CreatureScript
{
    public:
        npc_dragon_soul_life_warden() : CreatureScript("npc_dragon_soul_life_warden") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_BOARD_SUMMONER = 1,
                EVENT_START_FLY = 2,
                EVENT_FINISH_FLY = 3,
            };

            EventMap events;

            void InitializeAI()
            {
                Reset();
                events.ScheduleEvent(EVENT_BOARD_SUMMONER, 500);
            }

            void Reset()
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BOARD_SUMMONER:
                            me->CastSpell((Unit*)NULL, 108583, false);
                            events.ScheduleEvent(EVENT_START_FLY, 2000);
                            break;
                        case EVENT_START_FLY:
                            me->GetMotionMaster()->MoveSplinePath(1, true, false, 25.f);
                            events.ScheduleEvent(EVENT_FINISH_FLY, me->GetSplineDuration() + 500);
                            break;
                        case EVENT_FINISH_FLY:
                            me->CastSpell(me, 50630, false);
                            me->DespawnOrUnsummon(1000);
                            break;
                    }
                }
            }
        };
};

class npc_dragon_soul_earthen_soldier : public CreatureScript
{
    public:
        npc_dragon_soul_earthen_soldier() : CreatureScript("npc_dragon_soul_earthen_soldier") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_SHADOW_BOLT           = 1,
                EVENT_TWILIGHT_CORRUPTION   = 2,
                EVENT_TWILIGHT_RAGE         = 3,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_SHADOW_BOLT, urand(3000, 7000));
                events.ScheduleEvent(EVENT_TWILIGHT_RAGE, urand(7000, 14000));
                events.ScheduleEvent(EVENT_TWILIGHT_CORRUPTION, urand(7000, 14000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHADOW_BOLT:
                            me->CastSpell(me, 95440, false);
                            events.ScheduleEvent(EVENT_SHADOW_BOLT, urand(3000, 7000));
                            break;
                        case EVENT_TWILIGHT_RAGE:
                            me->CastSpell((Unit*)NULL, 107852, false);
                            events.ScheduleEvent(EVENT_TWILIGHT_RAGE, urand(7000, 14000));
                            break;
                        case EVENT_TWILIGHT_CORRUPTION:
                            me->CastSpell((Unit*)NULL, 107872, false);
                            events.ScheduleEvent(EVENT_TWILIGHT_CORRUPTION, urand(7000, 14000));
                            break;
                    }
                }
            }
        };
};

class spell_dragon_soul_play_movie : public SpellScriptLoader
{
    public:
        spell_dragon_soul_play_movie() : SpellScriptLoader("spell_dragon_soul_play_movie") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Player* player = GetHitPlayer())
                    player->SendMovieStart(GetSpellInfo()->Effects[effIndex].BasePoints);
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

#define    OPTION_POA_1 "I humbly request that the Dragon Aspects provide no aid to myself and my fellow adventurers. They should worry about their own problems, and we will worry about ours."
#define    OPTION_POA_2 "We will become legend."

class npc_dragon_soul_lord_afrasastrasz : public CreatureScript
{
    public:
        npc_dragon_soul_lord_afrasastrasz() : CreatureScript("npc_dragon_soul_lord_afrasastrasz") { }

    private:
        enum
        {
            ACTION_POWER_OF_THE_ASPECTS_1   = 1001,
            ACTION_POWER_OF_THE_ASPECTS_2   = 1002,
            MENU_POA_1                      = 19058,
            MENU_POA_2                      = 18953,
            MENU_POA_3                      = 18954,
        };

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
        {
            player->PlayerTalkClass->ClearMenus();

            switch (action)
            {
                case ACTION_POWER_OF_THE_ASPECTS_1:
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, OPTION_POA_2, GOSSIP_SENDER_MAIN, ACTION_POWER_OF_THE_ASPECTS_2);
                    player->SEND_GOSSIP_MENU(MENU_POA_2, creature->GetGUID());
                    break;
                case ACTION_POWER_OF_THE_ASPECTS_2:
                    {
                        player->SEND_GOSSIP_MENU(MENU_POA_3, creature->GetGUID());

                        if (InstanceScript* instance = creature->GetInstanceScript())
                            if (instance->GetData(TYPE_POWER_OF_THE_ASPECTS) == IN_PROGRESS)
                                instance->SetData(TYPE_POWER_OF_THE_ASPECTS, DONE);
                    }
                    break;
            }

            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature)
        {
            if (player->IsInCombat())
                return false;

            if (InstanceScript* instance = creature->GetInstanceScript())
                if (instance->GetData(TYPE_POWER_OF_THE_ASPECTS) == IN_PROGRESS)
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, OPTION_POA_1, GOSSIP_SENDER_MAIN, ACTION_POWER_OF_THE_ASPECTS_1);

            player->PrepareQuestMenu(creature->GetGUID());
            player->SEND_GOSSIP_MENU(MENU_POA_1, creature->GetGUID());
            return true;
        }
};

/************************************************************************************************************************************
                                                ULTRAXION INTRO EVENT
*************************************************************************************************************************************/
class npc_dragon_soul_wyrmrest_tower_thrall : public CreatureScript
{
    public:
        npc_dragon_soul_wyrmrest_tower_thrall() : CreatureScript("npc_dragon_soul_wyrmrest_tower_thrall") { }

    private:
        enum
        {
            ACTION_ULTRAXION_FIGHT  = 1001,
        };

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
        {
            player->CLOSE_GOSSIP_MENU();

            if (action == ACTION_ULTRAXION_FIGHT)
            {
                if (InstanceScript* instance = creature->GetInstanceScript())
                {
                    if (instance->GetData(TYPE_ULTRAXION_INTRO_EVENT) == NOT_STARTED)
                    {
                        instance->SetData(TYPE_ULTRAXION_INTRO_EVENT, IN_PROGRESS);
                        creature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    }
                    else if (instance->GetData(TYPE_ULTRAXION) == NOT_STARTED && instance->GetData(TYPE_ULTRAXION_INTRO_EVENT) == DONE)
                    {
                        instance->SetData(TYPE_ULTRAXION, IN_PROGRESS);
                        creature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    }
                }
            }

            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature)
        {
            if (player->IsInCombat())
                return false;

            if (InstanceScript* instance = creature->GetInstanceScript())
            {
                if (instance->GetData(TYPE_HAGARA_OUTRO_EVENT) == DONE)
                {
                    if (instance->GetData(TYPE_ULTRAXION_INTRO_EVENT) == NOT_STARTED)
                        player->ADD_GOSSIP_ITEM_EXTENDED(GOSSIP_ICON_CHAT, "We are ready to face Deathwing's brood!", GOSSIP_SENDER_MAIN, ACTION_ULTRAXION_FIGHT, "Do you want to start the encounter?", 0, false);
                    else if (instance->GetData(TYPE_ULTRAXION_INTRO_EVENT) == DONE && instance->GetData(TYPE_ULTRAXION) == NOT_STARTED)
                        player->ADD_GOSSIP_ITEM_EXTENDED(GOSSIP_ICON_CHAT, "You may continue your ritual, we will defend you.", GOSSIP_SENDER_MAIN, ACTION_ULTRAXION_FIGHT, "Do you want to start the encounter?", 0, false);
                }
            }

            player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
            return true;
        }
};

static const Position TFLineA[5]=
{
    // 109682
    {-1740.285034f, -2370.055908f, 341.437988f, 0.f},
    {-1739.545044f, -2379.794922f, 341.437988f, 0.f},
    {-1738.339966f, -2389.857910f, 341.437988f, 0.f},
    {-1738.131958f, -2399.479004f, 341.437988f, 0.f},
    {-1737.472046f, -2408.895996f, 341.437988f, 0.f},
};

static const Position TFLineB[5]=
{
    // 105613
    {-1750.208008f, -2371.219971f, 341.437988f, 0.f},
    {-1749.468994f, -2380.958008f, 341.437988f, 0.f},
    {-1748.264038f, -2391.022949f, 341.437988f, 0.f},
    {-1748.056030f, -2400.642090f, 341.437988f, 0.f},
    {-1747.395996f, -2410.059082f, 341.437988f, 0.f},
};

static const Position TFLineC[5]=
{
    // 105612
    {-1761.459961f, -2370.648926f, 341.437988f, 0.f},
    {-1760.719971f, -2382.009033f, 341.437988f, 0.f},
    {-1759.515991f, -2392.517090f, 341.437988f, 0.f},
    {-1758.649048f, -2402.474121f, 341.437988f, 0.f},
    {-1757.942993f, -2410.957031f, 341.437988f, 0.f},
};

static const Position TFLineD[9]=
{
    // 105663
    {-1817.255005f, -2411.721924f, 340.878998f, 0.f},
    {-1805.285034f, -2411.623047f, 340.878998f, 0.f},
    {-1793.300049f, -2410.672119f, 341.437988f, 0.f},
    {-1782.879028f, -2409.885010f, 341.437988f, 0.f},
    {-1771.045044f, -2408.750000f, 341.683990f, 0.f},
    {-1760.151001f, -2408.068115f, 340.884003f, 0.f},
    {-1751.618042f, -2407.467041f, 340.917999f, 0.f},
    {-1743.063965f, -2406.851074f, 340.933990f, 0.f},
    {-1735.837036f, -2405.965088f, 340.942993f, 0.f},
};

static const Position TFLineE[9]=
{
    // 105657
    {-1736.068970f, -2388.589111f, 340.932007f, 0.f},
    {-1744.062988f, -2388.824951f, 340.920013f, 0.f},
    {-1752.615967f, -2389.440918f, 340.899994f, 0.f},
    {-1761.677002f, -2390.096924f, 341.678986f, 0.f},
    {-1772.042969f, -2390.724121f, 341.437988f, 0.f},
    {-1783.876953f, -2391.858887f, 341.437988f, 0.f},
    {-1794.298950f, -2392.645996f, 341.437988f, 0.f},
    {-1806.730957f, -2393.696045f, 341.437988f, 0.f},
    {-1817.682007f, -2394.715088f, 341.437988f, 0.f},
};

static const Position TFLineF[9]=
{
    // 105661
    {-1817.484009f, -2404.242920f, 340.878998f, 0.f},
    {-1806.208008f, -2403.290039f, 341.682007f, 0.f},
    {-1793.776001f, -2402.239990f, 341.437988f, 0.f},
    {-1783.354004f, -2401.452881f, 341.437988f, 0.f},
    {-1771.520996f, -2400.318115f, 341.437988f, 0.f},
    {-1761.155029f, -2399.690918f, 341.278015f, 0.f},
    {-1752.093994f, -2399.034912f, 340.907990f, 0.f},
    {-1743.540039f, -2398.417969f, 340.927002f, 0.f},
    {-1735.546997f, -2398.181885f, 340.937012f, 0.f},
};

static const Position TFLineG[9]=
{
    // 105659
    {-1818.996948f, -2384.745117f, 341.681000f, 0.f},
    {-1807.277954f, -2384.745117f, 341.681000f, 0.f},
    {-1795.302002f, -2383.695068f, 341.437988f, 0.f},
    {-1784.880005f, -2382.907959f, 341.437988f, 0.f},
    {-1773.046997f, -2381.772949f, 341.437988f, 0.f},
    {-1762.681030f, -2381.145996f, 341.278015f, 0.f},
    {-1753.619995f, -2380.489990f, 340.911011f, 0.f},
    {-1745.066040f, -2379.873047f, 340.927002f, 0.f},
    {-1737.072998f, -2379.636963f, 340.936005f, 0.f},
};

static const Position TFLineH[9]=
{
    // 105662
    {-1819.222046f, -2373.784912f, 340.878998f, 0.f},
    {-1808.084961f, -2373.784912f, 340.878998f, 0.f},
    {-1796.557007f, -2373.534912f, 341.682007f, 0.f},
    {-1785.657959f, -2372.748047f, 341.437988f, 0.f},
    {-1774.173950f, -2370.648926f, 341.437988f, 0.f},
    {-1764.020996f, -2371.117920f, 340.890015f, 0.f},
    {-1756.248047f, -2370.320068f, 340.917999f, 0.f},
    {-1747.984009f, -2369.891113f, 340.938995f, 0.f},
    {-1739.677002f, -2369.707031f, 340.944000f, 0.f},
};

static const Position TFLineI[7]=
{
    // 105615
    {-1771.417969f, -2422.083008f, 340.878998f, 0.f},
    {-1771.795044f, -2412.979004f, 341.437988f, 0.f},
    {-1772.229004f, -2403.200928f, 341.437988f, 0.f},
    {-1772.229004f, -2392.517090f, 341.437988f, 0.f},
    {-1773.433960f, -2382.009033f, 341.437988f, 0.f},
    {-1774.302002f, -2371.613037f, 341.476013f, 0.f},
    {-1774.963989f, -2361.824951f, 340.881989f, 0.f},
};

static const Position TFLineJ[7]=
{
    // 105580
    {-1787.673950f, -2362.232910f, 341.437988f, 0.f},
    {-1787.229004f, -2370.534912f, 341.437988f, 0.f},
    {-1786.489990f, -2381.894043f, 341.437988f, 0.f},
    {-1785.614990f, -2392.724121f, 341.437988f, 0.f},
    {-1785.225952f, -2403.754883f, 341.437988f, 0.f},
    {-1784.850952f, -2414.252930f, 341.437988f, 0.f},
    {-1783.933960f, -2422.502930f, 341.437988f, 0.f},
};

static const Position TFLineK[7]=
{
    // 105611
    {-1797.639038f, -2423.166992f, 340.878998f, 0.f},
    {-1797.806030f, -2414.397949f, 341.437988f, 0.f},
    {-1798.238037f, -2404.620117f, 341.437988f, 0.f},
    {-1798.238037f, -2393.936035f, 341.437988f, 0.f},
    {-1799.443970f, -2383.427002f, 341.437988f, 0.f},
    {-1800.183960f, -2372.068115f, 341.437988f, 0.f},
    {-1800.704956f, -2363.115967f, 340.878998f, 0.f},
};

static const Position TFLineL[7]=
{
    // 109681
    {-1808.912964f, -2423.882080f, 340.878998f, 0.f},
    {-1809.079956f, -2415.113037f, 341.437988f, 0.f},
    {-1809.510010f, -2405.334961f, 341.437988f, 0.f},
    {-1809.510010f, -2394.650879f, 341.437988f, 0.f},
    {-1810.718994f, -2384.142090f, 341.437988f, 0.f},
    {-1811.458008f, -2372.782959f, 341.437988f, 0.f},
    {-1811.979004f, -2363.832031f, 340.878998f, 0.f},
};

const Position DragonsSP[37]=
{
    // 56249
    {-1784.568f, -2298.917f, 349.1924f, 4.677482f},
    {-1704.002f, -2342.484f, 362.6108f, 3.351032f},
    {-1663.405f, -2380.936f, 356.7402f, 3.246312f},
    {-1769.181f, -2298.728f, 361.3657f, 4.555309f},
    {-1876.403f, -2382.273f, 384.1147f, 6.178465f},
    {-1753.882f, -2494.729f, 363.5942f, 1.500983f},
    // 56250
    {-1771.738f, -2483.953f, 352.8337f, 1.710423f},
    {-1657.483f, -2391.934f, 353.1453f, 3.141593f},
    {-1781.604f, -2475.783f, 345.5302f, 1.605703f},
    {-1890.451f, -2377.163f, 343.4819f, 6.143559f},
    {-1777.361f, -2291.009f, 348.2425f, 4.625123f},
    {-1887.085f, -2384.481f, 344.0667f, 6.195919f},
    // 56252
    {-1895.826f, -2391.333f, 348.8436f, 6.248279f},
    {-1804.415f, -2475.323f, 345.2865f, 1.343904f},
    {-1782.882f, -2302.342f, 353.2018f, 4.660029f},
    {-1797.370f, -2297.696f, 365.1905f, 4.817109f},
    {-1673.224f, -2395.351f, 353.2018f, 3.124139f},
    {-1891.726f, -2372.434f, 360.1964f, 6.073746f},
    // 56251
    {-1682.115f, -2383.554f, 349.1379f, 3.228859f},
    {-1734.523f, -2302.342f, 358.5193f, 4.188790f},
    {-1807.910f, -2470.686f, 371.6643f, 1.274090f},
    {-1868.929f, -2395.351f, 377.3523f, 0.052359f},
    {-1836.106f, -2308.285f, 358.7600f, 5.235988f},
    {-1811.601f, -2307.161f, 385.3918f, 4.974188f},
    // 57795
    {-1860.526f, -2448.995f, 360.422f, 1.856f},
    {-1725.408f, -2463.670f, 370.657f, 3.496f},
    {-1750.648f, -2300.867f, 341.438f, 5.556f},
    {-1725.154f, -2317.777f, 371.234f, 2.826f},
    {-1878.840f, -2404.128f, 341.438f, 1.293f},
    {-1692.804f, -2394.281f, 341.458f, 4.392f},
    {-1772.088f, -2484.248f, 341.438f, 2.929f},
    {-1769.509f, -2482.666f, 358.690f, 0.495f},
    {-1820.973f, -2477.595f, 369.436f, 2.437f},
    {-1800.543f, -2296.098f, 341.438f, 3.633f},
    {-1754.234f, -2300.085f, 357.952f, 3.113f},
    {-1844.327f, -2315.861f, 359.452f, 0.326f},
    {-1874.885f, -2355.933f, 372.639f, 4.662f},
};

struct TFLine
{
    uint32 spellEntryFlame;
    uint32 spellEntryTrigger;
    Position const* pos;
    std::size_t pointsCount;
};

struct TFLineEntryPoint
{
    Position pointA;
    Position pointB;
};

const TFLineEntryPoint EntryPoints[12]=
{
    {{-1736.679f, -2417.983f, 353.023f, 0.f}, {-1741.102f, -2359.931f, 353.023f, 0.f}},
    {{-1746.965f, -2418.285f, 353.023f, 0.f}, {-1751.387f, -2360.233f, 353.023f, 0.f}},
    {{-1757.661f, -2421.125f, 353.023f, 0.f}, {-1762.083f, -2360.698f, 353.023f, 0.f}},
    {{-1819.609f, -2412.210f, 353.023f, 0.f}, {-1729.094f, -2405.542f, 353.023f, 0.f}},
    {{-1822.290f, -2390.997f, 353.023f, 0.f}, {-1729.101f, -2388.642f, 353.023f, 0.f}},
    {{-1823.347f, -2404.668f, 353.023f, 0.f}, {-1729.094f, -2398.000f, 353.023f, 0.f}},
    {{-1822.469f, -2383.031f, 352.051f, 0.f}, {-1728.066f, -2379.358f, 353.023f, 0.f}},
    {{-1824.258f, -2368.831f, 353.023f, 0.f}, {-1732.771f, -2368.677f, 353.023f, 0.f}},
    {{-1771.601f, -2429.939f, 353.023f, 0.f}, {-1774.797f, -2355.670f, 353.023f, 0.f}},
    {{-1783.586f, -2427.265f, 359.629f, 0.f}, {-1788.214f, -2358.226f, 360.614f, 0.f}},
    {{-1796.861f, -2431.103f, 353.023f, 0.f}, {-1800.057f, -2356.833f, 353.023f, 0.f}},
    {{-1811.764f, -2356.833f, 353.023f, 0.f}, {-1808.569f, -2431.103f, 353.023f, 0.f}},
};

static const TFLine Lines[12]=
{
    {109682, 109704, TFLineA, TC_ARRAY_SIZE(TFLineA)},
    {105613, 105610, TFLineB, TC_ARRAY_SIZE(TFLineB)},
    {105612, 105607, TFLineC, TC_ARRAY_SIZE(TFLineC)},
    {105663, 105656, TFLineD, TC_ARRAY_SIZE(TFLineD)},
    {105657, 105652, TFLineE, TC_ARRAY_SIZE(TFLineE)},
    {105661, 105654, TFLineF, TC_ARRAY_SIZE(TFLineF)},
    {105659, 105653, TFLineG, TC_ARRAY_SIZE(TFLineG)},
    {105662, 105655, TFLineH, TC_ARRAY_SIZE(TFLineH)},
    {105615, 105614, TFLineI, TC_ARRAY_SIZE(TFLineI)},
    {105580, 105572, TFLineJ, TC_ARRAY_SIZE(TFLineJ)},
    {105611, 105605, TFLineK, TC_ARRAY_SIZE(TFLineK)},
    {109681, 109703, TFLineL, TC_ARRAY_SIZE(TFLineL)},
};

const Position TwilightFireballTargetA[11]=
{
    {-1756.333f, -2421.826f, 339.562f, 0.f},
    {-1775.010f, -2357.885f, 340.106f, 0.f},
    {-1802.799f, -2363.217f, 340.879f, 0.f},
    {-1775.943f, -2428.870f, 340.334f, 0.f},
    {-1732.832f, -2395.219f, 340.939f, 0.f},
    {-1748.877f, -2369.955f, 340.939f, 0.f},
    {-1795.571f, -2426.399f, 340.888f, 0.f},
    {-1739.194f, -2382.615f, 340.931f, 0.f},
    {-1744.967f, -2409.042f, 340.932f, 0.f},
    {-1822.361f, -2407.622f, 339.893f, 0.f},
    {-1824.901f, -2383.478f, 339.580f, 0.f},
};

const Position TwilightFireballTargetB[7]=
{
    {-1817.104f, -2396.594f, 357.997f, 0.f},
    {-1809.840f, -2371.799f, 366.784f, 0.f},
    {-1807.319f, -2416.830f, 363.980f, 0.f},
    {-1767.722f, -2369.387f, 341.869f, 0.f},
    {-1784.504f, -2424.241f, 349.936f, 0.f},
    {-1762.686f, -2413.878f, 344.405f, 0.f},
    {-1788.694f, -2362.120f, 349.420f, 0.f},
};

const Position UltraxionSP = {-1564.f, -2369.f, 250.0833f, 3.281219f};

enum
{
    ACTION_START_ULTRAXION_EVENT            = -1,
    ACTION_ENTER_EVADE                      = -2,
    ACTION_ULTRAXION_GAUNTLET_INITIALIZE    = -3,
    ACTION_CALL_DRAKE                       = -4,
    ACTION_FINISH_ULTRAXION_EVENT           = -5,
    ACTION_DEATHWING_CALL_DRAKE             = -6,
    ACTION_DEATHWING_CALL_ULTRAXION         = -7,
    ACTION_TWILIGHT_ESCAPE                  = -8,
    ACTION_ULTRAXION_EVENT_FAIL             = -9,
    ACTION_ASPECT_CHARGE_DRAGON_SOUL        = -10,
    ACTION_ULTRAXION_EVENT_DONE             = -11,

    TYPE_TWILIGHT_ASSAULTER_ID              = 1,
    TYPE_AI_SPELL_ENTRY                     = 2,
    TYPE_PAIR_GUID                          = 3,
    TYPE_ENTRY_POINT                        = 4,
    TYPE_TFLINE_ID                          = 5,
    TYPE_SUMMON_ASSAULTER_ID                = 6,

    DATA_ENABLED                            = 1,
    DATA_DISABLED                           = 2,
};

class npc_dragon_soul_ultraxion_gauntlet : public CreatureScript
{
    public:
        npc_dragon_soul_ultraxion_gauntlet() : CreatureScript("npc_dragon_soul_ultraxion_gauntlet") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , summons(creature)
                , drakes(creature)
                , instance(creature->GetInstanceScript())
                , chargeReset(false)
            { }

            enum
            {
                EVENT_PING                      = 1,
                EVENT_CALL_DRAKE                = 2,
                EVENT_SUMMON_DRAKES             = 3,
                EVENT_INFORM_DEATHWING          = 4,
                EVENT_EVENT_DONE                = 5,
                EVENT_YSERA_TALK_U_BALANCE      = 6,
                EVENT_SUMMON_ULTRAXION          = 7,
                EVENT_CHARGE_DS_1               = 8,
                EVENT_CHARGE_DS_2               = 9,
                EVENT_DESTROY_ALL_LIFE_1        = 10,
                EVENT_DESTROY_ALL_LIFE_2        = 11,
                EVENT_DESTROY_ALL_LIFE_3        = 12,
                EVENT_ULTRAXION_DEFEATED_1      = 13,
                EVENT_ULTRAXION_DEFEATED_2      = 14,
                EVENT_ULTRAXION_DEFEATED_3      = 15,
                EVENT_ULTRAXION_DEFEATED_4      = 16,
                EVENT_ULTRAXION_DEFEATED_5      = 17,
                EVENT_HAGARA_INTRO_EVENT_1      = 18,
                EVENT_HAGARA_INTRO_EVENT_2      = 19,
                EVENT_HAGARA_INTRO_EVENT_3      = 20,
                EVENT_HAGARA_INTRO_EVENT_4      = 21,
                EVENT_HAGARA_INTRO_EVENT_5      = 22,
                EVENT_HAGARA_INTRO_EVENT_6      = 23,
                EVENT_HAGARA_INTRO_EVENT_7      = 24,
                EVENT_HAGARA_INTRO_EVENT_8      = 25,
                EVENT_HAGARA_INTRO_EVENT_9      = 26,
                EVENT_HAGARA_INTRO_EVENT_10     = 41,
                EVENT_HAGARA_OUTRO_EVENT_1      = 27,
                EVENT_HAGARA_OUTRO_EVENT_2      = 28,
                EVENT_HAGARA_OUTRO_EVENT_3      = 29,
                EVENT_HAGARA_OUTRO_EVENT_4      = 30,
                EVENT_HAGARA_OUTRO_EVENT_5      = 31,
                EVENT_HAGARA_OUTRO_EVENT_6      = 32,
                EVENT_HAGARA_OUTRO_EVENT_7      = 33,
                EVENT_HAGARA_OUTRO_EVENT_8      = 34,
                EVENT_THRALL_UO_MOVE_DONE       = 35,
                EVENT_ALEXSTRASZA_UO_MOVE_DONE  = 36,
                EVENT_KALECGOS_UO_MOVE_DONE     = 37,
                EVENT_YSERA_UO_MOVE_DONE        = 38,
                EVENT_NOZDORMU_UO_MOVE_DONE     = 39,
                EVENT_ASPECTS_SHIELD            = 40,

                // Ultraxion
                TALK_FAIL                       = 1,
                YSERA_TALK_U_BALANCE            = 2,
                YSERA_TALK_U_FAIL               = 5,
                ALEXSTRASZA_TALK_U_FAIL         = 6,
                ALEXSTRASZA_TALK_U_VICTORY      = 5,
                THRALL_TALK_U_VICTORY           = 6,
                // Hagara Intro
                THRALL_TALK_HI_POWER_OF_DS      = 7,
                THRALL_TALK_HI_TURN_POWER       = 8,
                THRALL_TALK_HI_NO_CHOICE        = 9,
                ALEXSTRASZA_TALK_HI_LOST        = 7,
                KALECGOS_TALK_HI_BELIEVE        = 4,
                KALECGOS_TALK_HI_IRIS           = 5,
                KALECGOS_TALK_HI_PORTAL         = 6,
                YSERA_TALK_HI_SENSE             = 6,
                // Hagara Outro
                YSERA_TALK_HO_RETURNED          = 1,
                NOZDORMU_TALK_HO_UNEXPECTED     = 1,
                KALECGOS_TALK_HO_EXCELLENT      = 1,
                ALEXSTRASZA_TALK_HO_RITUAL      = 1,
                THRALL_TALK_HO_BURDEN           = 1,
                THRALL_TALK_HO_PROTECT          = 2,
                THRALL_TALK_HO_SPEAK            = 3,

                ACTION_RESET                    = 1,

                GAUNTLET_EVENT_ID               = 1056305,
            };

            InstanceScript* instance;
            SummonList summons;
            SummonList drakes;
            EventMap events;
            uint8 drakeQueue;
            uint8 drakesToSummonCount;
            uint8 killedDrakes;
            std::vector<uint8> indexes;
            bool chargeReset;

            void InitializeAI()
            {
                ASSERT(instance);
                Reset();
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void Reset()
            {
                drakeQueue = 0;
                drakesToSummonCount = urand(15, 25);
                killedDrakes = drakesToSummonCount;
                events.Reset();
                drakes.DespawnAll();
                summons.DespawnAll();
            }

            void AspectMoveTo(Creature* aspect, float x, float y, float z)
            {
                aspect->SetDisableGravity(true);
                aspect->SendMovementSetSplineAnim(Movement::FlyToGround);
                aspect->SendSetPlayHoverAnim(true);
                Movement::MoveSplineInit init(aspect);
                init.MoveTo(x, y, z, false);
                init.SetWalk(false);
                init.SetFly();
                init.SetVelocity(0.25f);
                init.Launch();
            }

            void AspectFailCharge(Creature* aspect)
            {
                if (aspect->isMoving())
                    aspect->StopMoving();

                aspect->CastStop();
                DragonSoul::RemoveAllAurasFromCreature(aspect);
                aspect->SetDisableGravity(false);
                aspect->SendSetPlayHoverAnim(false);
                aspect->SendMovementSetSplineAnim(Movement::ToGround);
                aspect->SetVisible(false);
                float x, y, z, o;
                aspect->GetHomePosition(x, y, z, o);
                aspect->NearTeleportTo(x, y, z, o, false);
            }

            void AspectDoneCharge(Creature* aspect)
            {
                if (aspect->isMoving())
                    aspect->StopMoving();

                aspect->CastStop();
                DragonSoul::RemoveAllAurasFromCreature(aspect);
                aspect->SendMovementSetSplineAnim(Movement::ToGround);
                aspect->SetDisableGravity(false);
                aspect->SendSetPlayHoverAnim(false);
                float x, y, z, o;
                aspect->GetHomePosition(x, y, z, o);
                aspect->Relocate(x, y, z, o);
            }

            void AspectFall(Creature* aspect)
            {
                aspect->CastStop();
                DragonSoul::RemoveAllAurasFromCreature(aspect);
                aspect->SetDisableGravity(false);
                aspect->SendSetPlayHoverAnim(false);
                aspect->SendMovementSetSplineAnim(Movement::ToGround);
                aspect->GetMotionMaster()->MoveFall();
                aspect->CastSpell(aspect, 94653, false);
            }

            void ResetAspectChargeH(Creature* aspect, bool visible, uint32 spellEntry, float x, float y, float z)
            {
                DragonSoul::RemoveAllAurasFromCreature(aspect);
                aspect->SetDisableGravity(true);
                aspect->SendMovementSetSplineAnim(Movement::FlyToGround);
                aspect->SendSetPlayHoverAnim(true);
                aspect->NearTeleportTo(x, y, z, aspect->GetOrientation(), false);
                aspect->CastSpell(aspect, spellEntry, false);

                if (visible)
                    aspect->SetVisible(true);
            }

            void SetAspectsChargeLow(bool udateVisible = false)
            {
                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_THRALL)))
                {
                    thrall->CastSpell(thrall, 108492, true);

                    if (udateVisible)
                        thrall->SetVisible(true);
                }

                if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_ALEXSTRASZA)))
                {
                    alexstrasza->CastSpell(alexstrasza, 108490, true);

                    if (udateVisible)
                        alexstrasza->SetVisible(true);
                }

                if (Creature* ysera = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_YSERA)))
                {
                    ysera->CastSpell(ysera, 108494, true);

                    if (udateVisible)
                        ysera->SetVisible(true);
                }

                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                {
                    kalecgos->CastSpell(kalecgos, 108491, true);

                    if (udateVisible)
                        kalecgos->SetVisible(true);
                }

                if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_NOZDORMU)))
                {
                    nozdormu->CastSpell(nozdormu, 108493, true);

                    if (udateVisible)
                        nozdormu->SetVisible(true);
                }
            }

            void SetAspectsChargeHigh(bool udateVisible = false)
            {
                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_THRALL)))
                    ResetAspectChargeH(thrall, udateVisible, 108161, -1793.4f, -2388.16f, 344.345f);

                if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_ALEXSTRASZA)))
                    ResetAspectChargeH(alexstrasza, udateVisible, 108163, -1782.8f, -2400.44f, 344.345f);

                if (Creature* ysera = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_YSERA)))
                    ResetAspectChargeH(ysera, udateVisible, 108164, -1779.76f, -2392.55f, 344.345f);

                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                    ResetAspectChargeH(kalecgos, udateVisible, 108162, -1792.26f, -2399.74f, 344.345f);

                if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_NOZDORMU)))
                    ResetAspectChargeH(nozdormu, udateVisible, 108160, -1784.82f, -2384.92f, 344.345f);
            }

            void EnterEvadeMode()
            {
                if (instance->GetData(TYPE_HAGARA_OUTRO_EVENT) == DONE)
                {
                    if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_THRALL)))
                        thrall->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

                    if (instance->GetData(TYPE_ULTRAXION_INTRO_EVENT) != DONE)
                    {
                        instance->SetData(TYPE_ULTRAXION_INTRO_EVENT, NOT_STARTED);

                        if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_THRALL)))
                            AspectFailCharge(thrall);

                        if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_ALEXSTRASZA)))
                            AspectFailCharge(alexstrasza);

                        if (Creature* ysera = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_YSERA)))
                            AspectFailCharge(ysera);

                        if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                            AspectFailCharge(kalecgos);

                        if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_NOZDORMU)))
                            AspectFailCharge(nozdormu);

                        if (Creature* soul = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_DRAGON_SOUL)))
                        {
                            soul->SetVisible(false);
                            float x, y, z, o;
                            soul->GetHomePosition(x, y, z, o);
                            soul->NearTeleportTo(x, y, z, o, false);
                        }

                        if (Creature* deathwing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_WYRMREST_DEATHWING_ID)))
                            if (deathwing->IsAIEnabled())
                                deathwing->GetAI()->DoAction(ACTION_ULTRAXION_EVENT_FAIL);
                    }
                    else if (instance->GetData(TYPE_ULTRAXION) != DONE)
                    {
                        instance->SetData(TYPE_ULTRAXION, NOT_STARTED);

                        if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_THRALL)))
                            thrall->SetVisible(false);

                        if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_ALEXSTRASZA)))
                            alexstrasza->SetVisible(false);

                        if (Creature* ysera = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_YSERA)))
                            ysera->SetVisible(false);

                        if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                            kalecgos->SetVisible(false);

                        if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_NOZDORMU)))
                            nozdormu->SetVisible(false);

                        if (Creature* soul = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_DRAGON_SOUL)))
                            soul->SetVisible(false);
                    }

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESET), me->m_Events.CalculateTime(5000), true, GAUNTLET_EVENT_ID);
                }

                ScriptedAI::EnterEvadeMode();
            }

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case TYPE_HAGARA_INTRO_EVENT:
                        {
                            if (data == IN_PROGRESS)
                                events.ScheduleEvent(EVENT_HAGARA_INTRO_EVENT_1, 12500);
                        }
                        break;
                    case TYPE_ULTRAXION_INTRO_EVENT:
                        {
                            switch (data)
                            {
                                case IN_PROGRESS:
                                    {
                                        for (uint8 index = 0; index < 37; ++index)
                                            indexes.push_back(index);

                                        std::random_shuffle(indexes.begin(), indexes.end());

                                        drakeQueue = 0;
                                        me->SetInCombatWithZone();
                                        me->CastSpell(me, 105795, false);
                                        events.ScheduleEvent(EVENT_PING, 1000);
                                        events.ScheduleEvent(EVENT_SUMMON_DRAKES, 1000);
                                    }
                                    break;
                                case SPECIAL:
                                    {
                                        SetAspectsChargeHigh();

                                        if (Creature* soul = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_DRAGON_SOUL)))
                                            soul->NearTeleportTo(-1786.71f, -2393.264f, 350.0229f, soul->GetOrientation(), false);
                                    }
                                    break;
                            }
                        }
                        break;
                    case TYPE_HAGARA_OUTRO_EVENT:
                        {
                            switch (data)
                            {
                                case IN_PROGRESS:
                                    events.ScheduleEvent(EVENT_HAGARA_OUTRO_EVENT_1, 12500);
                                    break;
                                case SPECIAL:
                                    SetAspectsChargeLow();
                                    break;
                            }
                        }
                        break;
                    case TYPE_ULTRAXION:
                        {
                            switch (data)
                            {
                                case IN_PROGRESS:
                                    {
                                        if (Creature* deathwing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_WYRMREST_DEATHWING_ID)))
                                            if (deathwing->IsAIEnabled())
                                                deathwing->GetAI()->DoAction(ACTION_ULTRAXION_EVENT_DONE);

                                        CallUltraxion();
                                    }
                                    break;
                                case SPECIAL:
                                    chargeReset = true;
                                    events.ScheduleEvent(EVENT_DESTROY_ALL_LIFE_1, 0);
                                    break;
                                case FAIL:
                                    EnterEvadeMode();
                                    break;
                                case DONE:
                                    events.ScheduleEvent(EVENT_ULTRAXION_DEFEATED_1, 1000);
                                    break;
                            }
                        }
                        break;
                    case TYPE_SUMMON_ASSAULTER_ID:
                        SummonAssaulter(data);
                        break;
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ENTER_EVADE:
                        EnterEvadeMode();
                        break;
                    case ACTION_ULTRAXION_GAUNTLET_INITIALIZE:
                        {
                            for (uint8 i = 0; i < 12; ++i)
                            {
                                for (uint8 j = 0; j < Lines[i].pointsCount; ++j)
                                    if (Creature* assaulter = me->SummonCreature(57281, Lines[i].pos[j]))
                                        if (assaulter->IsAIEnabled())
                                            assaulter->GetAI()->SetData(TYPE_TFLINE_ID, i);

                                Creature* triggerA = me->SummonCreature(56126, EntryPoints[i].pointA);
                                Creature* triggerB = me->SummonCreature(56126, EntryPoints[i].pointB);

                                if (triggerA && triggerB && triggerA->IsAIEnabled() && triggerB->IsAIEnabled())
                                {
                                    triggerA->GetAI()->SetData(TYPE_TFLINE_ID, i);
                                    triggerB->GetAI()->SetData(TYPE_TFLINE_ID, i);

                                    triggerA->GetAI()->SetData(TYPE_ENTRY_POINT, DATA_ENABLED);
                                    triggerB->GetAI()->SetData(TYPE_ENTRY_POINT, DATA_ENABLED);

                                    triggerA->GetAI()->SetGUID(triggerB->GetGUID(), TYPE_PAIR_GUID);
                                    triggerB->GetAI()->SetGUID(triggerA->GetGUID(), TYPE_PAIR_GUID);
                                }
                            }

                            for (uint8 i = 0; i < 11; ++i)
                                if (Creature* trigger = me->SummonCreature(56126, TwilightFireballTargetA[i]))
                                    if (trigger->IsAIEnabled())
                                        trigger->GetAI()->SetData(TYPE_AI_SPELL_ENTRY, 105555);

                            for (uint8 i = 0; i < 7; ++i)
                                if (Creature* trigger = me->SummonCreature(56126, TwilightFireballTargetB[i]))
                                    if (trigger->IsAIEnabled())
                                        trigger->GetAI()->SetData(TYPE_AI_SPELL_ENTRY, 105556);
                        }
                        break;
                    case ACTION_DEATHWING_CALL_DRAKE:
                        events.ScheduleEvent(EVENT_CALL_DRAKE, 1000);
                        break;
                    case ACTION_DEATHWING_CALL_ULTRAXION:
                        CallUltraxion();
                        break;
                    case ACTION_ASPECT_CHARGE_DRAGON_SOUL:
                        events.ScheduleEvent(EVENT_CHARGE_DS_1, 0);
                        break;
                    case ACTION_RESET:
                        {
                            if (Creature* soul = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_DRAGON_SOUL)))
                            {
                                if (chargeReset)
                                {
                                    soul->Respawn();
                                    soul->CastSpell(soul, 108544, false);
                                    soul->SetDisableGravity(true);
                                    soul->NearTeleportTo(-1786.71f, -2393.264f, 350.0229f, soul->GetOrientation(), false);
                                }

                                soul->SetVisible(true);
                            }

                            if (chargeReset)
                            {
                                SetAspectsChargeHigh(true);
                                chargeReset = false;
                            }
                            else
                                SetAspectsChargeLow(true);
                        }
                        break;
                    case ACTION_CALL_DRAKE:
                        {
                            if (drakesToSummonCount)
                                --drakesToSummonCount;
                        }
                        break;
                }
            }

            void CallUltraxion()
            {
                events.Reset();
                drakes.DespawnAll();
                summons.DespawnAll();
                events.ScheduleEvent(EVENT_YSERA_TALK_U_BALANCE, 0);
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/)
            {
                switch (summoned->GetEntry())
                {
                    case 56249:
                    case 56250:
                    case 56251:
                    case 56252:
                        {
                            if (killedDrakes)
                            {
                                --killedDrakes;

                                if (!killedDrakes)
                                {
                                    me->DeleteThreatList();
                                    me->CombatStop();
                                    events.Reset();
                                    summons.DespawnAll();
                                    instance->SetData(TYPE_ULTRAXION_INTRO_EVENT, DONE);
                                    DummyEntryCheckPredicate pred;
                                    drakes.DoAction(ACTION_TWILIGHT_ESCAPE, pred);
                                    events.ScheduleEvent(EVENT_EVENT_DONE, 15000);
                                    me->m_Events.DeleteEventId(GAUNTLET_EVENT_ID);
                                    return;
                                }
                                else if (summoned->IsAIEnabled())
                                {
                                    uint8 index = summoned->GetAI()->GetData(TYPE_TWILIGHT_ASSAULTER_ID);
                                    me->m_Events.AddEvent(new DelayEventSetData(me, TYPE_SUMMON_ASSAULTER_ID, index), me->m_Events.CalculateTime(urand(1000, 5000)), true, GAUNTLET_EVENT_ID);
                                }
                            }

                            drakes.Despawn(summoned);
                        }
                        return;
                    case 55294:
                        return;
                }

                summons.Despawn(summoned);
            }

            void SummonedCreatureDespawn(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 56249:
                    case 56250:
                    case 56251:
                    case 56252:
                        drakes.Despawn(summoned);
                        return;
                    case 55294:
                        return;
                }

                summons.Despawn(summoned);
            }

            void SummonAssaulter(uint8 index)
            {
                uint32 dragonEntry = 56249;

                if (index > 23)
                    dragonEntry = 57795;
                else  if (index > 17)
                    dragonEntry = 56251;
                else if (index > 11)
                    dragonEntry = 56252;
                else if (index > 5)
                    dragonEntry = 56250;

                if (Creature* assaulter = me->SummonCreature(dragonEntry, DragonsSP[index], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60000))
                    if (assaulter->IsAIEnabled())
                        assaulter->GetAI()->SetData(TYPE_TWILIGHT_ASSAULTER_ID, index);
            }

            void JustSummoned(Creature* summoned)
            {
                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                switch (summoned->GetEntry())
                {
                    case 56249:
                    case 56250:
                    case 56251:
                    case 56252:
                        drakes.Summon(summoned);
                        return;
                    case 55294:
                        return;
                }

                summons.Summon(summoned);
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                drakes.DespawnAll();
                summons.DespawnAll();
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_PING:
                            me->CastSpell((Unit*)NULL, 110166, false);
                            events.ScheduleEvent(EVENT_PING, 3000);
                            break;
                        case EVENT_CALL_DRAKE:
                            {
                                ++drakeQueue;

                                if (drakeQueue == 3 && drakesToSummonCount)
                                {
                                    drakeQueue = 0;
                                    me->CastSpell((Unit*)NULL, 105916, false);
                                }

                                if (drakesToSummonCount)
                                    me->CastSpell((Unit*)NULL, RAND(105748,105749,105750), false);

                                if (drakesToSummonCount)
                                    events.ScheduleEvent(EVENT_CALL_DRAKE, 8500);
                            }
                            break;
                        case EVENT_SUMMON_DRAKES:
                            {
                                ++drakeQueue;
                                uint8 drakesCount = drakeQueue < 3 ? urand(8, 16) : indexes.size();

                                while (drakesCount > 0 && !indexes.empty())
                                {
                                    --drakesCount;
                                    uint8 index = indexes.back();
                                    SummonAssaulter(index);
                                    indexes.pop_back();
                                }

                                if (drakeQueue == 3)
                                {
                                    drakeQueue = 0;
                                    events.ScheduleEvent(EVENT_INFORM_DEATHWING, 5000);
                                }
                                else
                                    events.ScheduleEvent(EVENT_SUMMON_DRAKES, 5500);
                            }
                            break;
                        case EVENT_INFORM_DEATHWING:
                            {
                                if (Creature* deathwing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_WYRMREST_DEATHWING_ID)))
                                    if (deathwing->IsAIEnabled())
                                        deathwing->GetAI()->DoAction(ACTION_START_ULTRAXION_EVENT);
                            }
                            break;
                        case EVENT_EVENT_DONE:
                            {
                                if (Creature* deathwing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_WYRMREST_DEATHWING_ID)))
                                    if (deathwing->IsAIEnabled())
                                        deathwing->GetAI()->DoAction(ACTION_FINISH_ULTRAXION_EVENT);
                            }
                            break;
                        case EVENT_YSERA_TALK_U_BALANCE:
                            {
                                if (Creature* ysera = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_YSERA)))
                                    sCreatureTextMgr->SendChat(ysera, YSERA_TALK_U_BALANCE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL);

                                events.ScheduleEvent(EVENT_SUMMON_ULTRAXION, 6000);
                            }
                            break;
                        case EVENT_SUMMON_ULTRAXION:
                            me->SummonCreature(55294, UltraxionSP);
                            break;
                        case EVENT_CHARGE_DS_1:
                            {
                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_THRALL)))
                                    thrall->CastSpell(thrall, 108161, false);

                                if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_ALEXSTRASZA)))
                                    alexstrasza->CastSpell(alexstrasza, 108163, false);

                                if (Creature* ysera = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_YSERA)))
                                    ysera->CastSpell(ysera, 108164, false);

                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                                    kalecgos->CastSpell(kalecgos, 108162, false);

                                if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_NOZDORMU)))
                                    nozdormu->CastSpell(nozdormu, 108160, false);

                                events.ScheduleEvent(EVENT_CHARGE_DS_2, 1500);
                            }
                            break;
                        case EVENT_CHARGE_DS_2:
                            {
                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_THRALL)))
                                    AspectMoveTo(thrall, -1793.4f, -2388.16f, 344.345f);

                                if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_ALEXSTRASZA)))
                                    AspectMoveTo(alexstrasza, -1782.8f, -2400.44f, 344.345f);

                                if (Creature* ysera = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_YSERA)))
                                    AspectMoveTo(ysera, -1779.76f, -2392.55f, 344.345f);

                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                                    AspectMoveTo(kalecgos, -1792.26f, -2399.74f, 344.345f);

                                if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_NOZDORMU)))
                                    AspectMoveTo(nozdormu, -1784.82f, -2384.92f, 344.345f);

                                if (Creature* soul = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_DRAGON_SOUL)))
                                {
                                    Movement::MoveSplineInit init(soul);
                                    init.MoveTo(-1786.71f, -2393.264f, 350.0229f, false);
                                    init.SetWalk(false);
                                    init.SetFly();
                                    init.SetVelocity(0.5f);
                                    init.Launch();
                                }
                            }
                            break;
                        case EVENT_DESTROY_ALL_LIFE_1:
                            {
                                sCreatureTextMgr->SendChat(me, TALK_FAIL, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_THRALL)))
                                    DragonSoul::RemoveAllAurasFromCreature(thrall);

                                if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_ALEXSTRASZA)))
                                {
                                    DragonSoul::RemoveAllAurasFromCreature(alexstrasza);
                                    sCreatureTextMgr->SendChat(alexstrasza, ALEXSTRASZA_TALK_U_FAIL, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL);
                                }

                                if (Creature* ysera = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_YSERA)))
                                {
                                    DragonSoul::RemoveAllAurasFromCreature(ysera);
                                    sCreatureTextMgr->SendChat(ysera, YSERA_TALK_U_FAIL, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL);
                                }

                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                                    DragonSoul::RemoveAllAurasFromCreature(kalecgos);

                                if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_NOZDORMU)))
                                    DragonSoul::RemoveAllAurasFromCreature(nozdormu);

                                events.ScheduleEvent(EVENT_DESTROY_ALL_LIFE_2, 2500);
                            }
                            break;

                        case EVENT_DESTROY_ALL_LIFE_2:
                            {
                                if (Creature* soul = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_DRAGON_SOUL)))
                                    soul->CastSpell(soul, 107973, false);

                                events.ScheduleEvent(EVENT_DESTROY_ALL_LIFE_3, 750);
                            }
                            break;
                        case EVENT_DESTROY_ALL_LIFE_3:
                            {
                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_THRALL)))
                                    AspectFall(thrall);

                                if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_ALEXSTRASZA)))
                                    AspectFall(alexstrasza);

                                if (Creature* ysera = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_YSERA)))
                                    AspectFall(ysera);

                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                                    AspectFall(kalecgos);

                                if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_NOZDORMU)))
                                    AspectFall(nozdormu);
                            }
                            break;
                        case EVENT_ULTRAXION_DEFEATED_1:
                            {
                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_THRALL)))
                                {
                                    AspectDoneCharge(thrall);
                                    thrall->HandleEmoteCommand(EMOTE_ONESHOT_KNEEL);
                                }

                                if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_ALEXSTRASZA)))
                                {
                                    AspectDoneCharge(alexstrasza);
                                    alexstrasza->HandleEmoteCommand(EMOTE_ONESHOT_JUMPEND);
                                    sCreatureTextMgr->SendChat(alexstrasza, ALEXSTRASZA_TALK_U_VICTORY, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL);
                                }

                                if (Creature* ysera = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_YSERA)))
                                {
                                    AspectDoneCharge(ysera);
                                    ysera->HandleEmoteCommand(EMOTE_ONESHOT_JUMPEND);
                                }

                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                                {
                                    AspectDoneCharge(kalecgos);
                                    kalecgos->HandleEmoteCommand(EMOTE_ONESHOT_JUMPEND);
                                }

                                if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_NOZDORMU)))
                                {
                                    AspectDoneCharge(nozdormu);
                                    nozdormu->HandleEmoteCommand(EMOTE_ONESHOT_JUMPEND);
                                }

                                if (Creature* soul = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_DRAGON_SOUL)))
                                {
                                    DragonSoul::RemoveAllAurasFromCreature(soul);
                                    soul->CastSpell(soul, 110489, true);

                                    Movement::MoveSplineInit init(soul);
                                    init.MoveTo(-1786.72f, -2393.23f, 343.334f, false);
                                    init.SetWalk(true);
                                    init.SetFly();
                                    init.SetVelocity(0.5f);
                                    init.Launch();
                                }

                                events.ScheduleEvent(EVENT_ULTRAXION_DEFEATED_2, 8500);
                            }
                            break;
                        case EVENT_ULTRAXION_DEFEATED_2:
                            {
                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_THRALL)))
                                {
                                    sCreatureTextMgr->SendChat(thrall, THRALL_TALK_U_VICTORY, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL);
                                    thrall->GetMotionMaster()->MoveSplinePath(1, false, true, 0.f, false, false);
                                }

                                events.ScheduleEvent(EVENT_ULTRAXION_DEFEATED_3, 2500);
                            }
                            break;
                        case EVENT_ULTRAXION_DEFEATED_3:
                            {
                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_THRALL)))
                                    thrall->HandleEmoteCommand(EMOTE_ONESHOT_TALK_NO_SHEATHE);

                                events.ScheduleEvent(EVENT_ULTRAXION_DEFEATED_4, 12500);
                            }
                            break;
                        case EVENT_ULTRAXION_DEFEATED_4:
                            {
                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_THRALL)))
                                    thrall->CastSpell((Unit*)NULL, 106087, false);

                                instance->SetData(TYPE_ULTRAXION_OUTRO_EVENT, IN_PROGRESS);
                                events.ScheduleEvent(EVENT_ULTRAXION_DEFEATED_5, 5000);
                            }
                            break;
                        case EVENT_ULTRAXION_DEFEATED_5:
                            {
                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_THRALL)))
                                {
                                    thrall->GetMotionMaster()->MoveSplinePath(1, false, true, 2.5f, false, false);
                                    events.ScheduleEvent(EVENT_THRALL_UO_MOVE_DONE, thrall->GetSplineDuration());
                                }

                                if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_ALEXSTRASZA)))
                                {
                                    alexstrasza->GetMotionMaster()->MoveSplinePath(1, false, true, 2.7f, false, false);
                                    events.ScheduleEvent(EVENT_ALEXSTRASZA_UO_MOVE_DONE, alexstrasza->GetSplineDuration());
                                }

                                if (Creature* ysera = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_YSERA)))
                                {
                                    ysera->GetMotionMaster()->MoveSplinePath(1, false, true, 2.7f, false, false);
                                    events.ScheduleEvent(EVENT_YSERA_UO_MOVE_DONE, ysera->GetSplineDuration());
                                }

                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                                {
                                    kalecgos->GetMotionMaster()->MoveSplinePath(1, false, true, 2.5f, false, false);
                                    events.ScheduleEvent(EVENT_KALECGOS_UO_MOVE_DONE, kalecgos->GetSplineDuration());
                                }

                                if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_NOZDORMU)))
                                {
                                    nozdormu->GetMotionMaster()->MoveSplinePath(1, false, true, 2.5f, false, false);
                                    events.ScheduleEvent(EVENT_NOZDORMU_UO_MOVE_DONE, nozdormu->GetSplineDuration());
                                }
                            }
                            break;
                        case EVENT_THRALL_UO_MOVE_DONE:
                            {
                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_THRALL)))
                                {
                                    thrall->SetFacingTo(4.782f);
                                    thrall->SetStandState(UNIT_STAND_STATE_KNEEL);
                                }

                                events.ScheduleEvent(EVENT_ASPECTS_SHIELD, 3500);
                            }
                            break;
                        case EVENT_ALEXSTRASZA_UO_MOVE_DONE:
                            {
                                if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_ALEXSTRASZA)))
                                    alexstrasza->SetFacingTo(3.936f);
                            }
                            break;
                        case EVENT_YSERA_UO_MOVE_DONE:
                            {
                                if (Creature* ysera = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_YSERA)))
                                    ysera->SetFacingTo(2.247f);
                            }
                            break;
                        case EVENT_KALECGOS_UO_MOVE_DONE:
                            {
                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                                    kalecgos->SetFacingTo(5.589f);
                            }
                            break;
                        case EVENT_NOZDORMU_UO_MOVE_DONE:
                            {
                                if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_NOZDORMU)))
                                    nozdormu->SetFacingTo(0.951f);
                            }
                            break;
                        case EVENT_ASPECTS_SHIELD:
                            {
                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_THRALL)))
                                    thrall->CastSpell(thrall, 108035, false);

                                if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_ALEXSTRASZA)))
                                    alexstrasza->CastSpell((Unit*)NULL, 108837, false);

                                if (Creature* ysera = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_YSERA)))
                                    ysera->CastSpell((Unit*)NULL, 108833, false);

                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                                    kalecgos->CastSpell((Unit*)NULL, 108836, false);

                                if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_NOZDORMU)))
                                    nozdormu->CastSpell((Unit*)NULL, 108838, false);
                            }
                            break;
                        case EVENT_HAGARA_INTRO_EVENT_1:
                            {
                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_THRALL)))
                                    sCreatureTextMgr->SendChat(thrall, THRALL_TALK_HI_POWER_OF_DS, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL);

                                events.ScheduleEvent(EVENT_HAGARA_INTRO_EVENT_2, 14000);
                            }
                            break;
                        case EVENT_HAGARA_INTRO_EVENT_2:
                            {
                                if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_ALEXSTRASZA)))
                                    sCreatureTextMgr->SendChat(alexstrasza, ALEXSTRASZA_TALK_HI_LOST, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL);

                                events.ScheduleEvent(EVENT_HAGARA_INTRO_EVENT_3, 5000);
                            }
                            break;
                        case EVENT_HAGARA_INTRO_EVENT_3:
                            {
                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                                    sCreatureTextMgr->SendChat(kalecgos, KALECGOS_TALK_HI_BELIEVE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL);

                                events.ScheduleEvent(EVENT_HAGARA_INTRO_EVENT_4, 9500);
                            }
                            break;
                        case EVENT_HAGARA_INTRO_EVENT_4:
                            {
                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                                    sCreatureTextMgr->SendChat(kalecgos, KALECGOS_TALK_HI_IRIS, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL);

                                events.ScheduleEvent(EVENT_HAGARA_INTRO_EVENT_5, 11000);
                            }
                            break;
                        case EVENT_HAGARA_INTRO_EVENT_5:
                            {
                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_THRALL)))
                                    sCreatureTextMgr->SendChat(thrall, THRALL_TALK_HI_TURN_POWER, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL);

                                events.ScheduleEvent(EVENT_HAGARA_INTRO_EVENT_6, 10000);
                            }
                            break;
                        case EVENT_HAGARA_INTRO_EVENT_6:
                            {
                                if (Creature* ysera = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_YSERA)))
                                    sCreatureTextMgr->SendChat(ysera, YSERA_TALK_HI_SENSE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL);

                                events.ScheduleEvent(EVENT_HAGARA_INTRO_EVENT_7, 7000);
                            }
                            break;
                        case EVENT_HAGARA_INTRO_EVENT_7:
                            events.ScheduleEvent(EVENT_HAGARA_INTRO_EVENT_8, 4000);
                            break;
                        case EVENT_HAGARA_INTRO_EVENT_8:
                            {
                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_THRALL)))
                                    sCreatureTextMgr->SendChat(thrall, THRALL_TALK_HI_NO_CHOICE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL);

                                events.ScheduleEvent(EVENT_HAGARA_INTRO_EVENT_9, 6000);
                            }
                            break;
                        case EVENT_HAGARA_INTRO_EVENT_9:
                            {
                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                                    sCreatureTextMgr->SendChat(kalecgos, KALECGOS_TALK_HI_PORTAL, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL);

                                events.ScheduleEvent(EVENT_HAGARA_INTRO_EVENT_10, 4000);
                            }
                            break;
                        case EVENT_HAGARA_INTRO_EVENT_10:
                            {
                                instance->SetData(TYPE_HAGARA_INTRO_EVENT, DONE);
                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                                    kalecgos->CastSpell(kalecgos, 109527);
                            }
                            break;
                        case EVENT_HAGARA_OUTRO_EVENT_1:
                            {
                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                                    kalecgos->CastCustomSpell(109644, SPELLVALUE_BASE_POINT0, YSERA_TALK_HO_RETURNED, (Unit*)NULL, false);

                                events.ScheduleEvent(EVENT_HAGARA_OUTRO_EVENT_2, 5000);
                            }
                            break;
                        case EVENT_HAGARA_OUTRO_EVENT_2:
                            {
                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                                {
                                    kalecgos->CastSpell((Unit*)NULL, 109661, false);
                                    kalecgos->CastCustomSpell(109645, SPELLVALUE_BASE_POINT0, NOZDORMU_TALK_HO_UNEXPECTED, (Unit*)NULL, false);
                                }

                                events.ScheduleEvent(EVENT_HAGARA_OUTRO_EVENT_3, 3000);
                            }
                            break;
                        case EVENT_HAGARA_OUTRO_EVENT_3:
                            {
                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                                {
                                    kalecgos->CastSpell((Unit*)NULL, 109660, false);
                                    kalecgos->CastCustomSpell(109646, SPELLVALUE_BASE_POINT0, KALECGOS_TALK_HO_EXCELLENT, kalecgos, false);
                                }

                                events.ScheduleEvent(EVENT_HAGARA_OUTRO_EVENT_4, 7000);
                            }
                            break;
                        case EVENT_HAGARA_OUTRO_EVENT_4:
                            {
                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                                {
                                    kalecgos->CastSpell(kalecgos, 108491, false);
                                    kalecgos->CastCustomSpell(109647, SPELLVALUE_BASE_POINT0, ALEXSTRASZA_TALK_HO_RITUAL, (Unit*)NULL, false);
                                }

                                events.ScheduleEvent(EVENT_HAGARA_OUTRO_EVENT_5, 10000);
                            }
                            break;
                        case EVENT_HAGARA_OUTRO_EVENT_5:
                            {
                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                                {
                                    kalecgos->CastSpell((Unit*)NULL, 109663, false);
                                    kalecgos->CastCustomSpell(109648, SPELLVALUE_BASE_POINT0, THRALL_TALK_HO_BURDEN, kalecgos, false);
                                }

                                events.ScheduleEvent(EVENT_HAGARA_OUTRO_EVENT_6, 6000);
                            }
                            break;
                        case EVENT_HAGARA_OUTRO_EVENT_6:
                            {
                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                                    kalecgos->CastCustomSpell(109652, SPELLVALUE_BASE_POINT0, THRALL_TALK_HO_PROTECT, (Unit*)NULL, false);

                                events.ScheduleEvent(EVENT_HAGARA_OUTRO_EVENT_7, 10000);
                            }
                            break;
                        case EVENT_HAGARA_OUTRO_EVENT_7:
                            {
                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                                    kalecgos->CastCustomSpell(109653, SPELLVALUE_BASE_POINT0, THRALL_TALK_HO_SPEAK, (Unit*)NULL, false);

                                events.ScheduleEvent(EVENT_HAGARA_OUTRO_EVENT_8, 6000);
                            }
                            break;
                        case EVENT_HAGARA_OUTRO_EVENT_8:
                            {
                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_KALECGOS)))
                                    kalecgos->CastSpell((Unit*)NULL, 109662, false);

                                instance->SetData(TYPE_HAGARA_OUTRO_EVENT, DONE);
                            }
                            break;
                    }
                }

                UpdatePlayerVictim();
            }
        };
};

class npc_dragon_soul_twilight_assaulter : public CreatureScript
{
    public:
        npc_dragon_soul_twilight_assaulter() : CreatureScript("npc_dragon_soul_twilight_assaulter") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , called(false)
                , temperament(true)
            { }

            enum
            {
                EVENT_MOVE_TO_FIGHT         = 1,
                EVENT_CHASE_VICTIM          = 2,
                EVENT_TWILIGHT_BREATH       = 3,

                ACTION_TWILIGHT_ESCAPE_DONE = 1,

                SPELL_TEMPERAMENT           = 98958,
            };

            EventMap events;
            ObjectGuid entryPointGUID;
            uint8 assaulterId;
            bool temperament;
            bool called;

            void InitializeAI()
            {
                Reset();
                SetCombatMovement(false);
                me->EnableRelocationNotifier(false);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                me->CastSpell(me, SPELL_TEMPERAMENT, false);
            }

            void Reset()
            {
                events.Reset();
            }

            void IsSummonedBy(Unit* summoner)
            {
                me->CastSpell(me, 109684, false);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_TWILIGHT_ASSAULTER_ID)
                    assaulterId = data;
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_TWILIGHT_ASSAULTER_ID)
                    return assaulterId;

                return 0;
            }

            void SpellHit(Unit* caster, const SpellInfo* spell)
            {
                if (temperament)
                {
                    if (spell->HasEffect(SPELL_EFFECT_ATTACK_ME) || spell->HasAura(SPELL_AURA_MOD_TAUNT))
                    {
                        StartFight();
                        me->Attack(caster, true);
                        me->getThreatManager().addThreat(caster, 100.f);
                    }
                }
            }

            void StartFight()
            {
                temperament = false;
                me->EnableRelocationNotifier(true);
                me->SetReactState(REACT_AGGRESSIVE);
                me->RemoveAura(SPELL_TEMPERAMENT);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                events.Reset();
                events.ScheduleEvent(EVENT_CHASE_VICTIM, 250);
                events.ScheduleEvent(EVENT_TWILIGHT_BREATH, urand(5000, 10000));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_CALL_DRAKE:
                        {
                            if (!called)
                            {
                                called = true;
                                me->RemoveAura(109684);

                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                {
                                    if (summoner->IsAIEnabled())
                                        summoner->GetAI()->DoAction(ACTION_CALL_DRAKE);

                                    me->GetMotionMaster()->MovePoint(0, *summoner);
                                    events.ScheduleEvent(EVENT_MOVE_TO_FIGHT, me->GetSplineDuration());
                                }
                            }
                        }
                        break;
                    case ACTION_TWILIGHT_ESCAPE:
                        {
                            if (!called)
                            {
                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                {
                                    me->DeleteThreatList();
                                    me->CombatStop();
                                    float x, y, z = me->GetPositionZ();
                                    float dist = me->GetExactDist(summoner);
                                    summoner->GetNearPoint2D(x, y, dist + frand(20.f, 40.f), summoner->GetAngle(me));
                                    me->GetMotionMaster()->MovePoint(0, x, y, z);
                                    me->DespawnOrUnsummon(me->GetSplineDuration());
                                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TWILIGHT_ESCAPE_DONE), me->m_Events.CalculateTime(me->GetSplineDuration() - 500));
                                    return;
                                }
                            }

                            me->CastSpell(me, 109904, false);
                            me->DespawnOrUnsummon(500);
                        }
                        break;
                    case ACTION_TWILIGHT_ESCAPE_DONE:
                        me->CastSpell(me, 109904, false);
                        me->DespawnOrUnsummon(500);
                        break;
                }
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
                        case EVENT_CHASE_VICTIM:
                            {
                                if (Unit* target = me->GetVictim())
                                {
                                    if (!me->IsWithinMeleeRange(target))
                                    {
                                        float x, y, z;
                                        target->GetPosition(x, y, z);
                                        Movement::MoveSplineInit init(me);
                                        init.MoveTo(x, y, z + 5.f, false);
                                        init.Launch();
                                    }
                                    else if (me->isMoving())
                                        me->StopMoving();
                                }

                                events.ScheduleEvent(EVENT_CHASE_VICTIM, 250);
                            }
                            break;
                        case EVENT_MOVE_TO_FIGHT:
                            StartFight();
                            break;
                        case EVENT_TWILIGHT_BREATH:
                            me->CastSpell(me->GetVictim(), 105858, false);
                            events.ScheduleEvent(EVENT_TWILIGHT_BREATH, urand(7000, 14000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};


class npc_dragon_soul_twilight_assaulter_with_flames : public CreatureScript
{
    public:
        npc_dragon_soul_twilight_assaulter_with_flames() : CreatureScript("npc_dragon_soul_twilight_assaulter_with_flames") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , entryPointGUID()
                , lineId(0)
                , called(false)
                , temperament(true)
            { }

            enum
            {
                EVENT_TWLIGHT_FLAMES        = 1,
                EVENT_CHASE_VICTIM          = 2,
                EVENT_TWILIGHT_BREATH       = 3,
                EVENT_MOVE_TO_FIGHT         = 4,

                ACTION_TWILIGHT_ESCAPE_DONE = 1,

                SPELL_TEMPERAMENT           = 98958,
            };

            EventMap events;
            ObjectGuid entryPointGUID;
            uint8 assaulterId;
            uint8 lineId;
            bool temperament;
            bool called;

            void InitializeAI()
            {
                Reset();
                SetCombatMovement(false);
                me->EnableRelocationNotifier(false);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                me->CastSpell(me, SPELL_TEMPERAMENT, false);
            }

            void Reset()
            {
                events.Reset();
            }

            void IsSummonedBy(Unit* summoner)
            {
                me->CastSpell(me, 109684, false);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_TWILIGHT_ASSAULTER_ID)
                    assaulterId = data;
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_TWILIGHT_ASSAULTER_ID)
                    return assaulterId;

                return 0;
            }

            void SpellHit(Unit* caster, const SpellInfo* spell)
            {
                if (temperament)
                {
                    if (spell->HasEffect(SPELL_EFFECT_ATTACK_ME) || spell->HasAura(SPELL_AURA_MOD_TAUNT))
                    {
                        StartFight();
                        me->Attack(caster, true);
                        me->getThreatManager().addThreat(caster, 100.f);

                        if (Creature* target = ObjectAccessor::GetCreature(*me, entryPointGUID))
                        {
                            if (target->IsAIEnabled())
                            {
                                target->GetAI()->SetData(TYPE_ENTRY_POINT, DATA_ENABLED);

                                if (Creature* pair = ObjectAccessor::GetCreature(*me, target->GetAI()->GetGUID(TYPE_PAIR_GUID)))
                                    if (pair->IsAIEnabled())
                                        pair->GetAI()->SetData(TYPE_ENTRY_POINT, DATA_ENABLED);
                            }
                        }
                    }
                }
            }

            void StartFight()
            {
                temperament = false;
                me->EnableRelocationNotifier(true);
                me->SetReactState(REACT_AGGRESSIVE);
                me->CastStop();
                me->RemoveAura(Lines[lineId].spellEntryTrigger);
                me->RemoveAura(97207);
                me->RemoveAura(SPELL_TEMPERAMENT);
                events.Reset();
                events.ScheduleEvent(EVENT_CHASE_VICTIM, 250);
                events.ScheduleEvent(EVENT_TWILIGHT_BREATH, urand(5000, 10000));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_CALL_DRAKE:
                        {
                            if (!called)
                            {
                                called = true;
                                me->RemoveAura(109684);

                                Unit* summoner = me->ToTempSummon()->GetSummoner();

                                if (summoner && summoner->IsAIEnabled())
                                    summoner->GetAI()->DoAction(ACTION_CALL_DRAKE);

                                Creature* target = NULL;
                                CreatureEntryWithAIDataCheck checker(me, 250.f, 56126, TYPE_ENTRY_POINT, DATA_ENABLED);
                                Trinity::CreatureLastSearcher<CreatureEntryWithAIDataCheck> searcher(me, target, checker);
                                Trinity::VisitAllNearbyObjects(me, 300.f, searcher);

                                if (target)
                                {
                                    entryPointGUID = target->GetGUID();
                                    me->GetMotionMaster()->MovePoint(0, *target);
                                    events.ScheduleEvent(EVENT_TWLIGHT_FLAMES, me->GetSplineDuration());

                                    if (target->IsAIEnabled())
                                    {
                                        target->GetAI()->SetData(TYPE_ENTRY_POINT, DATA_DISABLED);

                                        if (Creature* pair = ObjectAccessor::GetCreature(*me, target->GetAI()->GetGUID(TYPE_PAIR_GUID)))
                                            if (pair->IsAIEnabled())
                                                pair->GetAI()->SetData(TYPE_ENTRY_POINT, DATA_DISABLED);
                                    }
                                }
                                else if (summoner)
                                {
                                    me->GetMotionMaster()->MovePoint(0, *summoner);
                                    events.ScheduleEvent(EVENT_MOVE_TO_FIGHT, me->GetSplineDuration());
                                }
                            }
                        }
                        break;
                    case ACTION_TWILIGHT_ESCAPE:
                        {
                            if (!called)
                            {
                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                {
                                    me->DeleteThreatList();
                                    me->CombatStop();
                                    float x, y, z = me->GetPositionZ();
                                    float dist = me->GetExactDist(summoner);
                                    summoner->GetNearPoint2D(x, y, dist + frand(20.f, 40.f), summoner->GetAngle(me));
                                    me->GetMotionMaster()->MovePoint(0, x, y, z);
                                    me->DespawnOrUnsummon(me->GetSplineDuration());
                                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TWILIGHT_ESCAPE_DONE), me->m_Events.CalculateTime(me->GetSplineDuration() - 500));
                                    return;
                                }
                            }

                            me->CastSpell(me, 109904, false);
                            me->DespawnOrUnsummon(500);
                        }
                        break;
                    case ACTION_TWILIGHT_ESCAPE_DONE:
                        me->CastSpell(me, 109904, false);
                        me->DespawnOrUnsummon(500);
                        break;
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();

                if (temperament)
                {
                    if (Creature* target = ObjectAccessor::GetCreature(*me, entryPointGUID))
                    {
                        if (target->IsAIEnabled())
                        {
                            target->GetAI()->SetData(TYPE_ENTRY_POINT, DATA_ENABLED);

                            if (Creature* pair = ObjectAccessor::GetCreature(*me, target->GetAI()->GetGUID(TYPE_PAIR_GUID)))
                                if (pair->IsAIEnabled())
                                    pair->GetAI()->SetData(TYPE_ENTRY_POINT, DATA_ENABLED);
                        }
                    }
                }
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
                        case EVENT_TWLIGHT_FLAMES:
                            {
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                                if (Creature* target = ObjectAccessor::GetCreature(*me, entryPointGUID))
                                {
                                    if (target->IsAIEnabled())
                                    {
                                        lineId = target->GetAI()->GetData(TYPE_TFLINE_ID);
                                        Creature* flame = NULL;
                                        CreatureEntryWithAIDataCheck checker(me, 30.f, 57281, TYPE_AI_SPELL_ENTRY, Lines[lineId].spellEntryFlame);
                                        Trinity::CreatureLastSearcher<CreatureEntryWithAIDataCheck> searcher(me, flame, checker);
                                        Trinity::VisitAllNearbyObjects(me, 250.f, searcher);

                                        if (flame)
                                        {
                                            me->SetFacingToObject(flame);
                                            me->CastSpell(me, Lines[lineId].spellEntryTrigger, false);
                                            me->CastSpell(me, 97207, true);
                                        }
                                    }
                                }
                            }
                            break;
                        case EVENT_CHASE_VICTIM:
                            {
                                if (!(me->HasUnitState(UNIT_STATE_STUNNED) || me->HasUnitState(UNIT_STATE_ROOT)))
                                {
                                    if (Unit* target = me->GetVictim())
                                    {
                                        if (!me->IsWithinMeleeRange(target))
                                        {
                                            float x, y, z;
                                            target->GetPosition(x, y, z);
                                            Movement::MoveSplineInit init(me);
                                            init.MoveTo(x, y, z + 5.f, false);
                                            init.Launch();
                                        }
                                        else if (me->isMoving())
                                            me->StopMoving();
                                    }
                                }

                                events.ScheduleEvent(EVENT_CHASE_VICTIM, 250);
                            }
                            break;
                        case EVENT_TWILIGHT_BREATH:
                            me->CastSpell(me->GetVictim(), 105858, false);
                            events.ScheduleEvent(EVENT_TWILIGHT_BREATH, urand(7000, 14000));
                            break;
                        case EVENT_MOVE_TO_FIGHT:
                            StartFight();
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_dragon_soul_twilight_assaulter_with_fireball : public CreatureScript
{
    public:
        npc_dragon_soul_twilight_assaulter_with_fireball() : CreatureScript("npc_dragon_soul_twilight_assaulter_with_fireball") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_TWILIGHT_FIREBALL     = 1,
                EVENT_FLY_AROUND            = 2,

                ACTION_TWILIGHT_ESCAPE_DONE = 1,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
                me->EnableRelocationNotifier(false);
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void Reset()
            {
                events.Reset();
            }

            void InitPath()
            {
                Unit* summoner = me->ToTempSummon()->GetSummoner();

                if (!summoner)
                    return;

                float x, y, z = me->GetPositionZ();
                float angle = M_PI + me->GetAngle(summoner);
                float agleAdd = RAND(-M_PI / 4, M_PI / 4);
                float dist = me->GetExactDist(summoner);
                static const float RoomCenter[2] = {-1771.324f, -2391.467f};

                Movement::MoveSplineInit init(me);
                G3D::Vector3 vertice(0.f, 0.f, 0.f);
                init.Path().push_back(vertice);

                for (int j = 0; j < 7; ++j)
                {
                    angle += agleAdd;

                    if (angle < -M_PI * 2)
                        angle += M_PI * 2;
                    else if (angle > M_PI * 2)
                        angle -= M_PI * 2;

                    float add;

                    if (dist < 75.f)
                        add = frand(0, 10.f);
                    else if (dist > 150.f)
                        add = frand(-10.f, 0.f);
                    else
                        add = frand(-10.f, 10.f);

                    dist += add;

                    x = RoomCenter[0] + dist * std::cos(angle);
                    y = RoomCenter[1] + dist * std::sin(angle);
                    vertice.x = x;
                    vertice.y = y;
                    vertice.z = z;
                    init.Path().push_back(vertice);
                }

                init.SetSmooth();
                init.SetUncompressed();
                init.SetVelocity(frand(10.0f, 20.f));
                init.Launch();
            }

            void IsSummonedBy(Unit* summoner)
            {
                me->CastSpell(me, 109684, false);
                events.ScheduleEvent(RAND(EVENT_TWILIGHT_FIREBALL, EVENT_FLY_AROUND), 0);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_TWILIGHT_ESCAPE:
                        {
                            if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            {
                                me->DeleteThreatList();
                                me->CombatStop();
                                float x, y, z = me->GetPositionZ();
                                float dist = me->GetExactDist(summoner);
                                summoner->GetNearPoint2D(x, y, dist + frand(20.f, 40.f), summoner->GetAngle(me));
                                me->GetMotionMaster()->MovePoint(0, x, y, z);
                                me->DespawnOrUnsummon(me->GetSplineDuration());
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TWILIGHT_ESCAPE_DONE), me->m_Events.CalculateTime(me->GetSplineDuration() - 500));
                                return;
                            }

                            me->CastSpell(me, 109904, false);
                            me->DespawnOrUnsummon(500);
                        }
                        break;
                    case ACTION_TWILIGHT_ESCAPE_DONE:
                        me->CastSpell(me, 109904, false);
                        me->DespawnOrUnsummon(500);
                        break;
                }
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
                        case EVENT_TWILIGHT_FIREBALL:
                            {
                                if (me->isMoving())
                                    me->StopMoving();

                                uint32 SpellEntry[2]=
                                {
                                    105555,
                                    105556,
                                };

                                uint8 spellId = urand(0, 1);
                                Creature* target = NULL;

                                CreatureEntryWithAIDataCheck checker(me, 250.f, 56126, TYPE_AI_SPELL_ENTRY, SpellEntry[spellId]);
                                Trinity::CreatureLastSearcher<CreatureEntryWithAIDataCheck> searcher(me, target, checker);
                                Trinity::VisitAllNearbyObjects(me, 250.f, searcher);

                                if (target)
                                {
                                    me->SetFacingToObject(target);
                                    me->CastSpell(target, SpellEntry[spellId], false);
                                    events.ScheduleEvent(EVENT_FLY_AROUND, 5000);
                                }
                                else
                                    events.ScheduleEvent(EVENT_FLY_AROUND, 0);
                            }
                            break;
                        case EVENT_FLY_AROUND:
                            InitPath();
                            events.ScheduleEvent(EVENT_TWILIGHT_FIREBALL, urand(15000, me->GetSplineDuration()));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_dragon_soul_twilight_assaulter_trigger : public CreatureScript
{
    public:
        npc_dragon_soul_twilight_assaulter_trigger() : CreatureScript("npc_dragon_soul_twilight_assaulter_trigger") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , lineId(0)
            { }

            uint8 lineId;

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_TFLINE_ID)
                    lineId = data;
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_AI_SPELL_ENTRY)
                    return Lines[lineId].spellEntryFlame;

                return 0;
            }
        };
};

class npc_dragon_soul_target_dummy : public CreatureScript
{
    public:
        npc_dragon_soul_target_dummy() : CreatureScript("npc_dragon_soul_target_dummy") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , pairGUID()
                , aiSpellEntry(0)
                , entryPointState(DATA_DISABLED)
                , lineId(0)
            { }

            ObjectGuid pairGUID;
            uint32 aiSpellEntry;
            uint8 entryPointState;
            uint8 lineId;

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case TYPE_AI_SPELL_ENTRY:
                        aiSpellEntry = data;
                        break;
                    case TYPE_ENTRY_POINT:
                        entryPointState = data;
                        break;
                    case TYPE_TFLINE_ID:
                        lineId = data;
                        break;
                }
            }

            uint32 GetData(uint32 type) const
            {
                switch (type)
                {
                    case TYPE_AI_SPELL_ENTRY: return aiSpellEntry;
                    case TYPE_ENTRY_POINT: return entryPointState;
                    case TYPE_TFLINE_ID: return lineId;
                }

                return 0;
            }

            void SetGUID(ObjectGuid guid, int32 type)
            {
                if (type == TYPE_PAIR_GUID)
                    pairGUID = guid;
            }

            ObjectGuid GetGUID(int32 type) const
            {
                if (type == TYPE_PAIR_GUID)
                    return pairGUID;

                return ObjectGuid::Empty;
            }
        };
};

const float DeathwingWPH[10][3]=
{
    {-1518.951f, -2424.766f, 403.3568f},
    {-1553.127f, -2263.911f, 340.8534f},
    {-1584.630f, -2190.144f, 372.9678f},
    {-1865.858f, -2156.434f, 384.1045f},
    {-1928.601f, -2136.028f, 384.1045f},
    {-1786.280f, -2144.830f, 362.2618f},
    {-1587.354f, -2174.120f, 384.1045f},
    {-1538.405f, -2197.208f, 384.1045f},
    {-1518.977f, -2261.333f, 384.1045f},
    {-1504.377f, -2416.955f, 384.1045f},
};

const Position MMTriggerShipSP[2]=
{
    {-1518.65f, -2503.26f, 368.236f, 0.f},
    {-2020.02f, -2198.43f, 344.643f, 0.f},
};

const Position MMTriggerTowerSP[8]=
{
    {-1795.658f, -2309.014f, 175.088f, 0.f},
    {-1874.595f, -2366.163f, 127.198f, 0.f},
    {-1861.806f, -2406.896f, 142.922f, 0.f},
    {-1868.342f, -2428.837f, 140.506f, 0.f},
    {-1783.604f, -2477.932f, 175.114f, 0.f},
    {-1711.722f, -2385.538f, 144.114f, 0.f},
    {-1714.934f, -2413.399f, 141.493f, 0.f},
    {-1729.799f, -2331.609f, 140.597f, 0.f},
};

class npc_dragon_soul_deathwing : public CreatureScript
{
    public:
        npc_dragon_soul_deathwing() : CreatureScript("npc_dragon_soul_deathwing") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , deathwingId(0)
                , currSplineWPId(0)
                , currArrayWPId(0)
                , meteorOnShipGUID()
                , meteorOnTowerGUID()
            { }

            enum
            {
                EVENT_MOVE_PATH                     = 1,
                EVENT_UPDATE_PATH                   = 2,
                EVENT_ATTACK_HORDE                  = 3,
                EVENT_ATTACK_ALIANCE                = 4,
                EVENT_ATTACK_TOWER                  = 5,
                EVENT_MOVE_TOWER                    = 6,
                EVENT_TALK_HI_ALEXSTRASZA           = 7,
                EVENT_TALK_TWISTING_WHELPS          = 8,
                EVENT_ALEXSTRASZA_TALK_CLUTCH       = 9,
                EVENT_ASPECTS_CHARGE_DRAGON_SOUL    = 10,
                EVENT_CALL_DRAKE                    = 11,
                EVENT_MOVE_TOWER_2                  = 12,
                EVENT_TALK_EXPERIMENTS              = 13,
                EVENT_TALK_ULTIMATE_CREATION        = 14,
                EVENT_TALK_HOUR_OF_TWILIGHT         = 15,
                EVENT_FLY_AWAY                      = 16,

                TALK_HI_ALEXSTRASZA                 = 1,
                TALK_TWISTING_WHELPS                = 2,
                TALK_EXPERIMENTS                    = 3,
                TALK_ULTIMATE_CREATION              = 4,
                TALK_HOUR_OF_TWILIGHT               = 5,

                ALEXSTRASZA_TALK_CLUTCH             = 2,

                SHIP_ALLIANCE                       = 0,
                SHIP_HORDE                          = 1,

                STATE_NULL                          = 0x0,
                STATE_ATTACK_SHIP                   = 0x1,
                STATE_ULTRAXION_INTRO               = 0x2,
                STATE_FLY_AWAY                      = 0x4,
            };

            InstanceScript* instance;
            EventMap events;
            std::array<ObjectGuid, 2> meteorOnShipGUID;
            std::array<ObjectGuid, 8> meteorOnTowerGUID;
            uint8 deathwingId;
            uint8 currSplineWPId;
            uint8 currArrayWPId;
            uint8 deathwingState;

            bool ultraxionEvent;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                Reset();
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void Reset()
            {
                events.Reset();
                deathwingState = STATE_NULL;
            }

            template <size_t N>
            void DespawnEventCreatures(std::array<ObjectGuid, N> &creatureGuids)
            {
                for (auto &guid : creatureGuids)
                {
                    if (Creature* creature = ObjectAccessor::GetCreature(*me, guid))
                        creature->DespawnOrUnsummon();

                    guid.Clear();
                }
            }

            void AddDeathwingState(uint32 state)
            {
                deathwingState |= state;
            }

            bool HasDeathwingState(const uint32 state) const
            {
                return (deathwingState & state);
            }

            void RemoveDeathwingState(uint32 state)
            {
                deathwingState &= ~state;
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_ULTRAXION_EVENT:
                        AddDeathwingState(STATE_ULTRAXION_INTRO);
                        events.Reset();
                        events.ScheduleEvent(EVENT_MOVE_TOWER, 0);
                        break;
                    case ACTION_FINISH_ULTRAXION_EVENT:
                        AddDeathwingState(STATE_ULTRAXION_INTRO);
                        events.Reset();
                        events.ScheduleEvent(EVENT_MOVE_TOWER_2, 0);
                        break;
                    case ACTION_ULTRAXION_EVENT_FAIL:
                        {
                            if (HasDeathwingState(STATE_ULTRAXION_INTRO))
                            {
                                RemoveDeathwingState(STATE_ULTRAXION_INTRO);
                                currArrayWPId = 1;
                                events.Reset();
                                events.ScheduleEvent(EVENT_MOVE_PATH, 0);
                            }
                        }
                        break;
                    case ACTION_ULTRAXION_EVENT_DONE:
                        {
                            if (!HasDeathwingState(STATE_FLY_AWAY))
                            {
                                AddDeathwingState(STATE_FLY_AWAY);
                                events.Reset();
                                me->CastStop();

                                Movement::MoveSplineInit init(me);
                                init.MoveTo(-1640.195f, -1749.403f, 378.391f, false);
                                init.SetWalk(false);
                                init.SetFly();
                                init.SetVelocity(40.f);
                                init.SetUncompressed();
                                init.SetSmooth();
                                init.Launch();

                                me->DespawnOrUnsummon(me->GetSplineDuration() - 250);
                            }
                        }
                        break;
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_WYRMREST_DEATHWING_ID)
                {
                    deathwingId = data;
                    events.ScheduleEvent(EVENT_MOVE_PATH, 250);

                    if (deathwingId == 1)
                    {
                        for (uint8 i = 0; i < 2; ++i)
                            if (Creature* trigger = me->SummonCreature(56126, MMTriggerShipSP[i]))
                                meteorOnShipGUID[i] = trigger->GetGUID();
                    }

                    for (uint8 i = 0; i < 8; ++i)
                        if (Creature* trigger = me->SummonCreature(56126, MMTriggerTowerSP[i]))
                            meteorOnTowerGUID[i] = trigger->GetGUID();
                }
            }

            void AttackShip(uint8 shipId)
            {
                RemoveDeathwingState(STATE_ATTACK_SHIP);
                me->StopMoving();

                if (Creature* trigger = ObjectAccessor::GetCreature(*me, meteorOnShipGUID[shipId]))
                {
                    me->SetFacingToObject(trigger);
                    me->SetControlled(true, UNIT_STATE_ROOT);
                    me->SendSetPlayHoverAnim(false);
                    me->CastSpell(trigger, 108832, false);
                    me->SetControlled(false, UNIT_STATE_ROOT);
                    me->SendSetPlayHoverAnim(true);
                }

                events.Reset();
                events.ScheduleEvent(EVENT_MOVE_PATH, 5000);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MOVE_PATH:
                            {
                                if (deathwingId == 1)
                                {
                                    Movement::MoveSplineInit init(me);
                                    G3D::Vector3 vertice(0.f, 0.f, 0.f);
                                    init.Path().push_back(vertice);

                                    uint8 index = currArrayWPId;

                                    for (uint8 i = 0; i < 10; ++i)
                                    {
                                        vertice.x = DeathwingWPH[index][0];
                                        vertice.y = DeathwingWPH[index][1];
                                        vertice.z = DeathwingWPH[index][2];
                                        init.Path().push_back(vertice);

                                        ++index;

                                        if (index >= 10)
                                            index = 0;
                                    }

                                    init.SetSmooth();
                                    init.SetUncompressed();
                                    init.SetVelocity(35.f);
                                    init.Launch();

                                    currSplineWPId = 0;
                                }

                                events.ScheduleEvent(EVENT_UPDATE_PATH, 250);
                                events.ScheduleEvent(EVENT_ATTACK_TOWER, urand(5000, 15000));
                            }
                            break;
                        case EVENT_UPDATE_PATH:
                            {
                                events.ScheduleEvent(EVENT_UPDATE_PATH, 250);

                                if (!me->movespline || me->movespline->Finalized())
                                    return;

                                if (currSplineWPId != me->movespline->currentPathIdx())
                                {
                                    currSplineWPId = me->movespline->currentPathIdx();
                                    ++currArrayWPId;

                                    if (currArrayWPId >= 10)
                                        currArrayWPId = 0;

                                    else if (currArrayWPId == 4 && !HasDeathwingState(STATE_ATTACK_SHIP))
                                    {
                                        AddDeathwingState(STATE_ATTACK_SHIP);
                                        events.ScheduleEvent(EVENT_ATTACK_HORDE, urand(0, 1000));
                                    }
                                    else if (currArrayWPId == 9 && !HasDeathwingState(STATE_ATTACK_SHIP))
                                    {
                                        AddDeathwingState(STATE_ATTACK_SHIP);
                                        events.ScheduleEvent(EVENT_ATTACK_ALIANCE, urand(1500, 2500));
                                    }
                                }
                            }
                            break;
                        case EVENT_ATTACK_HORDE:
                            AttackShip(SHIP_HORDE);
                            break;
                        case EVENT_ATTACK_ALIANCE:
                            AttackShip(SHIP_ALLIANCE);
                            break;
                        case EVENT_ATTACK_TOWER:
                            {
                                me->StopMoving();
                                Creature* target = NULL;
                                float dist = std::numeric_limits<float>::max();

                                for (uint8 i = 0; i < 8; ++i)
                                {
                                    if (Creature* trigger = ObjectAccessor::GetCreature(*me, meteorOnTowerGUID[i]))
                                    {
                                        float currDist = me->GetExactDistSq(trigger);

                                        if (currDist < dist)
                                        {
                                            dist = currDist;
                                            target = trigger;
                                        }
                                    }
                                }

                                if (target)
                                {
                                    me->SetFacingToObject(target);
                                    me->SetControlled(true, UNIT_STATE_ROOT);
                                    me->SendSetPlayHoverAnim(false);
                                    me->CastSpell(target, 105022, false);
                                    me->SetControlled(false, UNIT_STATE_ROOT);
                                    me->SendSetPlayHoverAnim(true);
                                }

                                events.ScheduleEvent(EVENT_MOVE_PATH, 5000);
                            }
                            break;
                        case EVENT_MOVE_TOWER:
                            me->StopMoving();
                            me->GetMotionMaster()->MoveSplinePath(1, true, false, 35.f);
                            events.ScheduleEvent(EVENT_TALK_HI_ALEXSTRASZA, me->GetSplineDuration());
                            break;
                        case EVENT_TALK_HI_ALEXSTRASZA:
                            {
                                if (Creature* soul = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_DRAGON_SOUL)))
                                    me->SetFacingToObject(soul);

                                Talk(TALK_HI_ALEXSTRASZA);
                                events.ScheduleEvent(EVENT_TALK_TWISTING_WHELPS, 11000);
                            }
                            break;
                        case EVENT_TALK_TWISTING_WHELPS:
                            Talk(TALK_TWISTING_WHELPS);
                            events.ScheduleEvent(EVENT_ALEXSTRASZA_TALK_CLUTCH, 16000);
                            break;
                        case EVENT_ALEXSTRASZA_TALK_CLUTCH:
                            {
                                if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_ALEXSTRASZA)))
                                    if (alexstrasza->IsAIEnabled())
                                        alexstrasza->AI()->Talk(ALEXSTRASZA_TALK_CLUTCH);

                                events.ScheduleEvent(EVENT_ASPECTS_CHARGE_DRAGON_SOUL, 7000);
                            }
                            break;
                        case EVENT_ASPECTS_CHARGE_DRAGON_SOUL:
                            {
                                if (Creature* gauntlet = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_GAUNTLET)))
                                    if (gauntlet->IsAIEnabled())
                                        gauntlet->GetAI()->DoAction(ACTION_ASPECT_CHARGE_DRAGON_SOUL);

                                events.ScheduleEvent(EVENT_CALL_DRAKE, 3500);
                            }
                            break;
                        case EVENT_CALL_DRAKE:
                            {
                                if (Creature* gauntlet = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_GAUNTLET)))
                                    if (gauntlet->IsAIEnabled())
                                        gauntlet->GetAI()->DoAction(ACTION_DEATHWING_CALL_DRAKE);

                                Movement::MoveSplineInit init(me);
                                init.MoveTo(-1614.33f, -2360.839f, 354.1671f, false);
                                init.SetWalk(false);
                                init.SetFly();
                                init.SetVelocity(15.f);
                                init.SetUncompressed();
                                init.SetSmooth();
                                init.SetOrientationInversed();
                                init.Launch();

                                currArrayWPId = 1;
                                RemoveDeathwingState(STATE_ULTRAXION_INTRO);
                                events.ScheduleEvent(EVENT_MOVE_PATH, me->GetSplineDuration());
                            }
                            break;
                        case EVENT_MOVE_TOWER_2:
                            me->StopMoving();
                            me->GetMotionMaster()->MoveSplinePath(2, true, false, 35.f);
                            events.ScheduleEvent(EVENT_TALK_EXPERIMENTS, me->GetSplineDuration());
                            break;
                        case EVENT_TALK_EXPERIMENTS:
                            {
                                if (Creature* soul = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_DRAGON_SOUL)))
                                    me->SetFacingToObject(soul);

                                Talk(TALK_EXPERIMENTS);
                                events.ScheduleEvent(EVENT_TALK_ULTIMATE_CREATION, 14000);
                            }
                            break;
                        case EVENT_TALK_ULTIMATE_CREATION:
                            Talk(TALK_ULTIMATE_CREATION);
                            events.ScheduleEvent(EVENT_TALK_HOUR_OF_TWILIGHT, 13000);
                            break;
                        case EVENT_TALK_HOUR_OF_TWILIGHT:
                            Talk(TALK_HOUR_OF_TWILIGHT);
                            events.ScheduleEvent(EVENT_FLY_AWAY, 12000);
                            break;
                        case EVENT_FLY_AWAY:
                            {
                                if (Creature* gauntlet = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ULTRAXION_GAUNTLET)))
                                    if (gauntlet->IsAIEnabled())
                                        gauntlet->GetAI()->DoAction(ACTION_DEATHWING_CALL_ULTRAXION);

                                Movement::MoveSplineInit init(me);
                                init.MoveTo(-1640.195f, -1749.403f, 378.391f, false);
                                init.SetWalk(false);
                                init.SetFly();
                                init.SetVelocity(40.f);
                                init.SetUncompressed();
                                init.SetSmooth();
                                init.Launch();
                                RemoveDeathwingState(STATE_ULTRAXION_INTRO);
                                AddDeathwingState(STATE_FLY_AWAY);
                                me->DespawnOrUnsummon(me->GetSplineDuration());
                            }
                            break;
                    }
                }
            }
        };
};

class spell_dragon_soul_action_call_drake : public SpellScriptLoader
{
    public:
        spell_dragon_soul_action_call_drake() : SpellScriptLoader("spell_dragon_soul_action_call_drake") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_CALL_DRAKE);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_dragon_soul_twilight_flames_selector : public SpellScriptLoader
{
    public:
        spell_dragon_soul_twilight_flames_selector() : SpellScriptLoader("spell_dragon_soul_twilight_flames_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            class FlamesFilter
            {
                public:
                    FlamesFilter(uint32 entry)
                        : spellEntry(entry)
                        , newFlameFound(false)
                    { }

                    bool operator()(WorldObject* target)
                    {
                        if (Creature* creature = target->ToCreature())
                        {
                            if (creature->IsAIEnabled())
                            {
                                if (creature->GetAI()->GetData(TYPE_AI_SPELL_ENTRY) == spellEntry)
                                {
                                    if (!creature->HasAura(spellEntry))
                                    {
                                        if (!newFlameFound)
                                        {
                                            newFlameFound = true;
                                            return false;
                                        }

                                        return true;
                                    }

                                    return false;
                                }
                            }
                        }

                        return true;
                    }

                private:
                    uint32 spellEntry;
                    bool newFlameFound;
            };

            WorldObjectList shareTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                Unit* caster = GetCaster();

                if (!caster || targets.empty())
                    return;

                targets.sort(Trinity::ObjectDistanceOrderPred(caster));
                targets.remove_if(FlamesFilter(GetSpellInfo()->Id));
                shareTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets.swap(shareTargets);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_dragon_soul_ping : public SpellScriptLoader
{
    public:
        spell_dragon_soul_ping() : SpellScriptLoader("spell_dragon_soul_ping") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    if (Unit* caster = GetCaster())
                        if (caster->IsAIEnabled())
                            caster->GetAI()->DoAction(ACTION_ENTER_EVADE);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_dragon_soul_ultraxion_gauntlet_initialize : public SpellScriptLoader
{
    public:
        spell_dragon_soul_ultraxion_gauntlet_initialize() : SpellScriptLoader("spell_dragon_soul_ultraxion_gauntlet_initialize") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_ULTRAXION_GAUNTLET_INITIALIZE);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class at_dragon_soul_aspects_tower : public AreaTriggerScript
{
    public:
        at_dragon_soul_aspects_tower() : AreaTriggerScript("at_dragon_soul_aspects_tower") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* trigger)
        {
            if (InstanceScript* instance = player->GetInstanceScript())
            {
                if (instance->GetData(TYPE_HAGARA_INTRO_EVENT) == NOT_STARTED)
                {
                    for (uint8 i = TYPE_MORCHOK; i <= TYPE_YORSAHJ_THE_UNSLEEPING; ++i)
                        if (instance->GetBossState(i) != DONE)
                            return false;

                    instance->SetData(TYPE_HAGARA_INTRO_EVENT, IN_PROGRESS);
                }
                else if (instance->GetBossState(TYPE_HAGARA_THE_STORMBINDER) == DONE && instance->GetData(TYPE_HAGARA_OUTRO_EVENT) == NOT_STARTED)
                    instance->SetData(TYPE_HAGARA_OUTRO_EVENT, IN_PROGRESS);
            }

            return false;
        }
};

class spell_dragon_soul_dialogue : public SpellScriptLoader
{
    public:
        spell_dragon_soul_dialogue() : SpellScriptLoader("spell_dragon_soul_dialogue") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Creature* target = GetHitCreature())
                    sCreatureTextMgr->SendChat(target, GetEffectValue(), ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class npc_dragon_soul_tyrygosa : public CreatureScript
{
    public:
        npc_dragon_soul_tyrygosa() : CreatureScript("npc_dragon_soul_tyrygosa") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

            bool needToSay = false;
    
            void DoAction(int32 action)
            {
                if (action == 1) // One of generals killed
                    needToSay = true;
            }

            void MoveInLineOfSight(Unit* who)
            {
                if (needToSay && who->GetTypeId() == TYPEID_PLAYER && me->GetDistance2d(who) < 10.f)
                {
                    if (InstanceScript* instance = me->GetInstanceScript())
                    {
                        uint8 killedGenerals = 0;
                        if (instance->GetBossState(TYPE_WARLORD_ZONOZZ) == DONE)
                            ++killedGenerals;
                        if (instance->GetBossState(TYPE_YORSAHJ_THE_UNSLEEPING) == DONE)
                            ++killedGenerals;

                        Talk(100 + killedGenerals);
                        needToSay = false;
                    }
                }
            }
        };
};

void AddSC_dragon_soul()
{
    new npc_dragon_soul_twilight_siege_captain();
    new npc_dragon_soul_earthen_destroyer();
    new npc_dragon_soul_ancient_water_lord();
    new npc_dragon_soul_twilight_portal();
    new npc_dragon_soul_eye_of_gorath();
    new npc_dragon_soul_flail_of_gorath();
    new npc_dragon_soul_claw_of_gorath();
    new npc_dragon_soul_acidic_globule();
    new npc_dragon_soul_glowing_globule();
    new npc_dragon_soul_crimson_globule();
    new npc_dragon_soul_cobalt_globule();
    new npc_dragon_soul_black_globule();
    new npc_dragon_soul_shadowed_globule();
    new npc_dragon_soul_faceless_corruptor();
    new npc_dragon_soul_ruin_tentacle();
    new npc_dragon_soul_drake_attack_maw("npc_dragon_soul_dream_warden", 108774);
    new npc_dragon_soul_drake_attack_maw("npc_dragon_soul_time_warden", 108764);
    new npc_dragon_soul_halo_jump_parachute("npc_dragon_soul_halo_jump_parachute_gorath", GORATH_JP_ID);
    new npc_dragon_soul_halo_jump_parachute("npc_dragon_soul_halo_jump_parachute_shuma", SHUMA_JP_ID);
    new npc_dragon_soul_drake_summoner("npc_dragon_soul_eiendormi", 108650, 95514, TYPE_MORCHOK, EIENDORMI_ID);
    new npc_dragon_soul_drake_summoner("npc_dragon_soul_valeera", 108651, 110469, TYPE_MORCHOK, VALEERA_ID);
    new npc_dragon_soul_drake_summoner("npc_dragon_soul_nethestrasz", 108584, 110468, TYPE_YORSAHJ_THE_UNSLEEPING, NETHESTRASZ_ID);
    new npc_dragon_soul_life_warden();
    new npc_dragon_soul_earthen_soldier();
    new npc_dragon_soul_lord_afrasastrasz();
    new npc_dragon_soul_wyrmrest_tower_thrall();
    new npc_dragon_soul_ultraxion_gauntlet();
    new npc_dragon_soul_twilight_assaulter();
    new npc_dragon_soul_twilight_assaulter_with_flames();
    new npc_dragon_soul_twilight_assaulter_with_fireball();
    new npc_dragon_soul_twilight_assaulter_trigger();
    new npc_dragon_soul_target_dummy();
    new npc_dragon_soul_deathwing();
    new npc_dragon_soul_tyrygosa();

    new at_dragon_soul_aspects_tower();

    new spell_dragon_soul_boulder_smash_selector();
    new spell_dragon_soul_flood();
    new spell_dragon_soul_flood_selector();
    new spell_dragon_soul_flood_damage();
    new spell_dragon_soul_deep_corruption_proc();
    new spell_dragon_soul_deep_corruption();
    new spell_dragon_soul_tentacle_toss_selector_initial();
    new spell_dragon_soul_tentacle_toss_script_effect_ride();
    new spell_dragon_soul_tentacle_toss_selector_jump();
    new spell_dragon_soul_tentacle_toss_script_effect_jump();
    new spell_dragon_soul_tentacle_toss_jump();
    new spell_dragon_soul_force_summoner_to_ride_vehicle();
    new spell_dragon_soul_play_movie();
    new spell_dragon_soul_action_call_drake();
    new spell_dragon_soul_twilight_flames_selector();
    new spell_dragon_soul_ping();
    new spell_dragon_soul_ultraxion_gauntlet_initialize();
    new spell_dragon_soul_dialogue();
}

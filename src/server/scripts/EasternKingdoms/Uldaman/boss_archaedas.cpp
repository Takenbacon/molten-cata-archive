#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "uldaman.h"

enum
{
    ACTION_AWAKEN   = -1,
    ACTION_ENGAGE   = -2,
    ACTION_DESTROY  = -3,
};

const Position CustodianSP[32] =
{
    { 78.5480f, 289.994f, -52.121f, 5.707f },
    { 75.9660f, 285.748f, -52.121f, 5.655f },
    { 132.846f, 259.723f, -52.121f, 2.601f },
    { 129.047f, 253.491f, -52.121f, 2.531f },
    { 110.552f, 303.294f, -52.121f, 4.573f },
    { 79.8270f, 292.044f, -52.121f, 5.847f },
    { 119.714f, 299.935f, -52.121f, 4.189f },
    { 73.6490f, 276.098f, -52.121f, 6.091f },
    { 77.1680f, 287.766f, -52.121f, 5.812f },
    { 96.1880f, 242.548f, -52.121f, 1.361f },
    { 85.3940f, 247.961f, -52.121f, 0.960f },
    { 87.3030f, 246.851f, -52.121f, 1.065f },
    { 107.897f, 303.660f, -52.121f, 4.573f },
    { 74.2950f, 280.898f, -52.121f, 6.091f },
    { 73.9200f, 278.483f, -52.121f, 6.126f },
    { 73.2960f, 273.634f, -52.121f, 6.004f },
    { 117.584f, 301.153f, -52.121f, 4.241f },
    { 121.925f, 298.689f, -52.121f, 4.154f },
    { 135.927f, 272.091f, -52.121f, 3.019f },
    { 135.559f, 269.673f, -52.121f, 2.985f },
    { 135.212f, 267.042f, -52.121f, 2.985f },
    { 112.992f, 302.948f, -52.121f, 4.503f },
    { 101.175f, 241.734f, -52.121f, 1.414f },
    { 98.6400f, 242.097f, -52.121f, 1.361f },
    { 105.498f, 304.000f, -52.121f, 4.590f },
    { 89.4680f, 245.446f, -52.121f, 1.065f },
    { 134.815f, 264.562f, -52.121f, 2.915f },
    { 131.642f, 257.691f, -52.121f, 2.618f },
    { 130.370f, 255.511f, -52.121f, 2.583f },
    { 91.5690f, 244.263f, -52.121f, 1.047f },
    { 103.572f, 241.414f, -52.121f, 1.361f },
    { 123.935f, 297.480f, -52.121f, 4.154f },
};

const Position GuardianSP[6] =
{
    { 102.634f, 255.188f, -51.700f, 1.484f },
    { 119.465f, 263.298f, -51.700f, 2.566f },
    { 89.7310f, 282.814f, -51.700f, 5.672f },
    { 120.997f, 280.152f, -51.700f, 3.613f },
    { 106.737f, 290.618f, -51.700f, 4.590f },
    { 88.0910f, 265.328f, -51.700f, 0.436f },
};

const Position WarderSP[2] =
{
    { 117.541f, 244.480f, -52.121f, 2.094f },
    { 90.9650f, 301.704f, -52.121f, 5.288f },
};

const Position RoomCenter = { 104.338f, 272.310f, -51.696f, 3.648f };

class boss_archaedas : public CreatureScript
{
    public:
        boss_archaedas() : CreatureScript("boss_archaedas") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_ARCHAEDAS) { }

            enum
            {
                EVENT_TREMOR                        = 1,
                EVENT_ACTIVATE_EARTHEN_CUSTODIAN    = 2,

                SPELL_GROUND_TREMOR                 = 6524,
                SPELL_ARCHAEDAS_AWAKEN              = 10347,
                SPELL_AWAKEN_VAULT_WALKER           = 10258,
                SPELL_AWAKEN_EARTHEN_GUARDIAN       = 10252,

                SAY_AGGRO                           = 0,
                SAY_SUMMON_GUARDIANS                = 1,
                SAY_SUMMON_VAULT_WALKERS            = 2,
                SAY_KILL                            = 3
            };

            uint8 eventHealthPct;

            void InitializeAI()
            {
                Reset();
                JustReachedHome();
            }

            void Reset()
            {
                _Reset();
                eventHealthPct = 66;
                me->CastSpell(me, 16245, false);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                instance->SetData(TYPE_ARCHAEDAS, NOT_STARTED);
            }

            void JustReachedHome()
            {
                for (uint8 i = 0; i < 32; ++i)
                    me->SummonCreature(7309, CustodianSP[i]);

                for (uint8 i = 0; i < 6; ++i)
                    me->SummonCreature(7076, GuardianSP[i]);

                for (uint8 i = 0; i < 2; ++i)
                    me->SummonCreature(10120, WarderSP[i]);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ACTIVATE_EVENT:
                        me->CastSpell(me, SPELL_ARCHAEDAS_AWAKEN, false);
                        break;
                    case ACTION_AWAKEN:
                        me->RemoveAura(16245);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENGAGE), me->m_Events.CalculateTime(3500));
                        break;
                    case ACTION_ENGAGE:
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->SetInCombatWithZone();
                        break;
                }
            }

            void JustSummoned(Creature* summoned)
            {
                summons.Summon(summoned);
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_ACTIVATE_EARTHEN_CUSTODIAN, 10000);
                events.ScheduleEvent(EVENT_TREMOR, 60000);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_KILL);
            }

            void BeforeDied(Unit* /*killer*/)
            {
                summons.Clear();
                me->CastSpell((Unit*)NULL, 10604, false);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                instance->SetData(TYPE_ARCHAEDAS, DONE);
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
                        case 66:
                            Talk(SAY_SUMMON_GUARDIANS);
                            eventHealthPct = 33;
                            me->CastSpell((Unit*)NULL, SPELL_AWAKEN_EARTHEN_GUARDIAN, false);
                            break;
                        case 33:
                            Talk(SAY_SUMMON_VAULT_WALKERS);
                            eventHealthPct = 0;
                            me->CastSpell((Unit*)NULL, SPELL_AWAKEN_VAULT_WALKER, false);
                            break;
                    }
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ACTIVATE_EARTHEN_CUSTODIAN:
                            events.ScheduleEvent(EVENT_ACTIVATE_EARTHEN_CUSTODIAN, 10000);
                            break;
                        case EVENT_TREMOR:
                            me->CastSpell((Unit*)NULL, SPELL_GROUND_TREMOR, false);
                            events.ScheduleEvent(EVENT_TREMOR, 45000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

struct archaedas_minion_ai : public ScriptedAI
{
    archaedas_minion_ai(Creature* creature) : ScriptedAI(creature) { }

    void Reset()
    {
        me->CastSpell(me, 10255, false);
        me->SetReactState(REACT_PASSIVE);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
    }

    void DoAction(int32 action)
    {
        switch (action)
        {
            case ACTION_ACTIVATE_EVENT:
                me->CastSpell(me, 10254, false);
                break;
            case ACTION_AWAKEN:
                me->RemoveAura(10255);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENGAGE), me->m_Events.CalculateTime(3000));
                break;
            case ACTION_ENGAGE:
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_AGGRESSIVE);
                me->SetInCombatWithZone();
                break;
            case ACTION_DESTROY:
                me->CastSpell(me, 10666, false);
                me->SetDisplayId(11686);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_PASSIVE);
                me->DeleteThreatList();
                me->CombatStop(true);
                me->DespawnOrUnsummon(2000);
                break;
        }
    }
};

class npc_archaedas_minion_earthen_guardian : public CreatureScript
{
    public:
        npc_archaedas_minion_earthen_guardian() : CreatureScript("npc_archaedas_minion_earthen_guardian") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public archaedas_minion_ai
        {
            creature_script_impl(Creature* creature) : archaedas_minion_ai(creature) { }

            enum
            {
                EVENT_TRAMPLE = 1,

                SPELL_TRAMPLE = 5568,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_TRAMPLE, urand(2500, 5000));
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

                if (events.ExecuteEvent() == EVENT_TRAMPLE)
                {
                    me->CastSpell(me->GetVictim(), SPELL_TRAMPLE, false);
                    events.ScheduleEvent(EVENT_TRAMPLE, urand(2500, 5000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_archaedas_minion_vault_warder : public CreatureScript
{
    public:
        npc_archaedas_minion_vault_warder() : CreatureScript("npc_archaedas_minion_vault_warder") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public archaedas_minion_ai
        {
            creature_script_impl(Creature* creature) : archaedas_minion_ai(creature) { }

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

class npc_archaedas_minion : public CreatureScript
{
    public:
        npc_archaedas_minion() : CreatureScript("npc_archaedas_minion") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new archaedas_minion_ai(creature);
        }
};

class npc_archaedas_stonekeeper : public CreatureScript
{
    public:
        npc_archaedas_stonekeeper() : CreatureScript("npc_archaedas_stonekeeper") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                EVENT_TRAMPLE       = 1,

                SPELL_TRAMPLE       = 5568,
                SPELL_SELF_DESTRUCT = 9874,
            };

            InstanceScript* instance;
            EventMap events;

            void InitializeAI()
            {
                ASSERT(instance);
                Reset();
            }

            void Reset()
            {
                me->CastSpell(me, 10255, false);
                me->CastSpell(me, 18950, false);
                me->setFaction(416);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
            }

            void EnterEvadeMode()
            {
                instance->SetData(TYPE_STONE_KEEPERS, FAIL);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ACTIVATE_EVENT)
                {
                    me->RemoveAura(10255);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->setFaction(470);
                    me->SetInCombatWithZone();

                    if (!me->IsInCombat())
                        instance->SetData(TYPE_STONE_KEEPERS, FAIL);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_TRAMPLE, urand(2500, 5000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_SELF_DESTRUCT), me->m_Events.CalculateTime(50));
                instance->SetData(TYPE_STONE_KEEPERS, IN_PROGRESS);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_TRAMPLE)
                {
                    me->CastSpell(me->GetVictim(), SPELL_TRAMPLE, false);
                    events.ScheduleEvent(EVENT_TRAMPLE, urand(2500, 5000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_archaedas_inform_ai : public SpellScriptLoader
{
    public:
        spell_archaedas_inform_ai(const char* scriptName, int8 actionId)
            : SpellScriptLoader(scriptName)
            , m_actionId(actionId)
        { }

        int8 m_actionId;

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl(int8 actionId)
                : m_actionId(actionId)
            { }

        private:
            const int8 m_actionId;

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(m_actionId);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl(m_actionId);
        }
};
 
class spell_archaedas_awaken_earthen_guardians : public SpellScriptLoader
{
    public:
        spell_archaedas_awaken_earthen_guardians() : SpellScriptLoader("spell_archaedas_awaken_earthen_guardians") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            class OrientationOrderPred
            {
                public:
                    OrientationOrderPred() { }

                    bool operator()(WorldObject const* a, WorldObject const* b) const
                    {
                        return RoomCenter.GetRelativeAngle(a) < RoomCenter.GetRelativeAngle(b);
                    }
            };

            void FilterTargets(WorldObjectList& targets)
            {
                targets.sort(OrientationOrderPred());

                if (!targets.empty())
                    if (Unit* caster = GetCaster())
                        caster->SetFacingTo(caster->GetAngle(targets.front()));
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void OnRemove(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_ACTIVATE_EVENT);
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_archaedas()
{
    new boss_archaedas();
    new npc_archaedas_minion_earthen_guardian();
    new npc_archaedas_minion_vault_warder();
    new npc_archaedas_minion();
    new npc_archaedas_stonekeeper();

    new spell_archaedas_inform_ai("spell_archaedas_awaken", ACTION_AWAKEN);
    new spell_archaedas_inform_ai("spell_archaedas_destroy_earthen_guards", ACTION_DESTROY);
    new spell_archaedas_inform_ai("spell_archaedas_awaken_vault_warder", ACTION_ACTIVATE_EVENT);
    new spell_archaedas_awaken_earthen_guardians();
}

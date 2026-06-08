#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "CreatureTextMgr.h"
#include "end_time.h"

enum
{
    ACTION_FLARECORE_TRIGGER    = -1,
    ACTION_FROST_BLADE_DONE     = -2,
};

const Position ArcaneCircleSP = {3044.61f, 515.748f, 21.5433f, 3.22886f};

class boss_echo_of_jaina : public CreatureScript
{
    public:
        boss_echo_of_jaina() : CreatureScript("boss_echo_of_jaina") { }

        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_ECHO_OF_JAINA) { }

            enum
            {
                EVENT_FROST_BLADES              = 1,
                EVENT_FLARECORE                 = 2,
                EVENT_BLINK                     = 3,
                EVENT_FACE_TARGET               = 4,
                EVENT_FROSTBOLT_VOLLEY          = 5,
                EVENT_PYROBLAST                 = 6,
                EVENT_RETURN_TO_FIGHT           = 7,

                ACTION_START_INTRO              = 1,
                ACTION_START_INTRO_INVIS        = 2,
                ACTION_DONE_INTRO_APPEAR_IMAGE  = 3,
                ACTION_DONE_INTRO               = 4,

                JAINA_SAY_INTRO                 = 0,
                JAINA_SAY_AGGRO                 = 1,
                JAINA_SAY_DIED                  = 2,
                JAINA_SAY_KILL_PLAYER           = 3,
                JAINA_SAY_FROST_BLADES          = 4,
            };

            ObjectGuid arcaneCircleGUID;
            int8 bladeId;
            bool intro;

            void InitializeAI()
            {
                if (Creature* circle = me->SummonCreature(54639, ArcaneCircleSP))
                    arcaneCircleGUID = circle->GetGUID();

                switch (instance->GetData(TYPE_ECHO_OF_JAINA_INTRO))
                {
                    case DONE:
                        intro = false;
                        break;
                    case IN_PROGRESS:
                        intro = true;
                        me->SetVisible(false);
                        break;
                    default:
                        intro = true;
                        break;
                }

                Reset();
                me->setActive(true);
            }

            void Reset()
            {
                _Reset();
                bladeId = -1;

                if (intro)
                {
                    me->SetReactState(REACT_PASSIVE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                }
                else
                {
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                }

                if (Creature* circle = ObjectAccessor::GetCreature(*me, arcaneCircleGUID))
                    circle->CastSpell((Unit*)NULL, 102206, false);
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 54494:
                        {
                            float x, y, z;
                            me->GetNearPoint(me, x, y, z, me->GetObjectSize(), 50.0f, me->GetOrientation() + M_PI / 3 * bladeId);
                            summoned->GetMotionMaster()->MovePointSmooth(x, y, z);
                            summoned->m_Events.AddEvent(new DelayEventDoAction(summoned, ACTION_FROST_BLADE_DONE), summoned->m_Events.CalculateTime(summoned->GetSplineDuration()));
                            ++bladeId;
                        }
                        break;
                    case 54639:
                        return;
                }

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_JAINA_START_INTRO_EVENT:
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_INTRO), me->m_Events.CalculateTime(25000));
                        break;
                    case ACTION_JAINA_DONE_INTRO_EVENT:
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DONE_INTRO_APPEAR_IMAGE), me->m_Events.CalculateTime(10000));
                        break;
                    case ACTION_START_INTRO:
                        sCreatureTextMgr->SendChat(me, JAINA_SAY_INTRO, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_INTRO_INVIS), me->m_Events.CalculateTime(10000));
                        break;
                    case ACTION_START_INTRO_INVIS:
                        {
                            me->SetVisible(false);

                            if (Creature* circle = ObjectAccessor::GetCreature(*me, arcaneCircleGUID))
                                circle->CastSpell((Unit*)NULL, 102200, false);
                        }
                        break;
                    case ACTION_DONE_INTRO_APPEAR_IMAGE:
                        {
                            if (Creature* circle = ObjectAccessor::GetCreature(*me, arcaneCircleGUID))
                                circle->CastSpell((Unit*)NULL, 102200, false);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DONE_INTRO), me->m_Events.CalculateTime(3900));
                        }
                        break;
                    case ACTION_DONE_INTRO:
                        instance->SetData(TYPE_ECHO_OF_JAINA_INTRO, DONE);
                        me->SetVisible(true);
                        intro = false;
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(JAINA_SAY_AGGRO);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                events.ScheduleEvent(EVENT_BLINK, urand(10000, 20000));
                events.ScheduleEvent(EVENT_FLARECORE, urand(10000, 20000));
                events.ScheduleEvent(EVENT_FROSTBOLT_VOLLEY, urand(7000, 14000));
                events.ScheduleEvent(EVENT_PYROBLAST, urand(7000, 14000));

                if (Creature* circle = ObjectAccessor::GetCreature(*me, arcaneCircleGUID))
                    circle->RemoveAllAuras();
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(JAINA_SAY_KILL_PLAYER);
            }

            void BeforeDied(Unit* /*who*/)
            {
                ThreatContainer::StorageType const& threatList = me->getThreatManager().getThreatList();

                for (auto i = threatList.begin(); i != threatList.end(); ++i)
                    if (Player* player = ObjectAccessor::GetPlayer((*me), (*i)->getUnitGuid()))
                        if (player->GetQuestStatus(QUEST_ARCHIVAL_PURPOSES) == QUEST_STATUS_INCOMPLETE)
                            player->m_Events.AddEvent(new DelayEventCastSpell(player, 109283, me->GetGUID()), me->m_Events.CalculateTime(1000));
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(JAINA_SAY_DIED);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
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
                        case EVENT_BLINK:
                            me->SetReactState(REACT_PASSIVE);
                            AttackStop();
                            me->CastSpell((Unit*)NULL, 101812, false);
                            events.DelayEvents(5000);
                            events.ScheduleEvent(EVENT_FACE_TARGET, 500);
                            break;
                        case EVENT_FACE_TARGET:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_TOPAGGRO, 0))
                                    me->CastSpell(target, 107897, false);

                                events.ScheduleEvent(EVENT_FROST_BLADES, 500);
                            }
                            break;
                        case EVENT_FROST_BLADES:
                            {
                                Talk(JAINA_SAY_FROST_BLADES);
                                bladeId = -1;

                                for (int i = 0; i < 3; ++i)
                                    me->CastSpell(me, 101339, false);

                                events.ScheduleEvent(EVENT_RETURN_TO_FIGHT, 1000);
                            }
                            break;
                        case EVENT_RETURN_TO_FIGHT:
                            me->SetReactState(REACT_AGGRESSIVE);
                            events.ScheduleEvent(EVENT_BLINK, urand(10000, 30000));
                            break;
                        case EVENT_FLARECORE:
                            me->CastSpell((Unit*)NULL, 101944, false);
                            events.ScheduleEvent(EVENT_FLARECORE, urand(10000, 20000));
                            break;
                        case EVENT_FROSTBOLT_VOLLEY:
                            me->CastSpell((Unit*)NULL, 101810, false);
                            events.ScheduleEvent(EVENT_FROSTBOLT_VOLLEY, urand(7000, 14000));
                            break;
                        case EVENT_PYROBLAST:
                            me->CastSpell(me->GetVictim(), 101809, false);
                            events.ScheduleEvent(EVENT_PYROBLAST, urand(7000, 14000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_jaina_frost_blade : public CreatureScript
{
    public:
        npc_jaina_frost_blade() : CreatureScript("npc_jaina_frost_blade") { }

        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_FROST_BLADE_DONE)
                    me->RemoveAllAuras();
            }
        };
};

class npc_jaina_flarecore_ember : public CreatureScript
{
    public:
        npc_jaina_flarecore_ember() : CreatureScript("npc_jaina_flarecore_ember") { }

        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_FLARE_UP  = 1,
                EVENT_FLARE     = 2,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->CastSpell(me, 101588, false);
                me->CastSpell(me, 101616, false);
                events.ScheduleEvent(EVENT_FLARE_UP, 1000);
                events.ScheduleEvent(EVENT_FLARE, 10500);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_FLARECORE_TRIGGER)
                {
                    events.Reset();
                    me->RemoveAllAuras();
                    me->CastSpell((Unit*)NULL, 101980, false);
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FLARE_UP:
                            me->CastSpell(me, 101589, false);
                            events.ScheduleEvent(EVENT_FLARE_UP, 1000);
                            break;
                        case EVENT_FLARE:
                            events.Reset();
                            me->RemoveAllAuras();
                            me->CastSpell((Unit*)NULL, 101587, false);
                            break;
                    }
                }
            }
        };
};

class go_jaina_fragment_of_jainas_staff : public GameObjectScript
{
    public:
        go_jaina_fragment_of_jainas_staff() : GameObjectScript("go_jaina_fragment_of_jainas_staff") { }

    private:
        bool OnGossipHello(Player* /*player*/, GameObject* go)
        {
            if (InstanceScript* instance = go->GetInstanceScript())
                instance->SetGuidData(TYPE_STAFF_USED, go->GetGUID());

            go->Delete();
            return false;
        }
};

class spell_jaina_flarecore_trigger : public SpellScriptLoader
{
    public:
        spell_jaina_flarecore_trigger() : SpellScriptLoader("spell_jaina_flarecore_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    if (caster->IsAIEnabled())
                        caster->GetAI()->DoAction(ACTION_FLARECORE_TRIGGER);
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

class spell_jaina_flarecore_selector : public SpellScriptLoader
{
    public:
        spell_jaina_flarecore_selector() : SpellScriptLoader("spell_jaina_flarecore_selector") { }

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    caster->CastSpell(caster, GetSpellInfo()->Effects[effIndex].BasePoints, false);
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

class spell_jaina_blink : public SpellScriptLoader
{
    class DistFilter
    {
        public:
            DistFilter(Unit* caster)
                : m_caster(caster)
            { }

            bool operator()(WorldObject* target)
            {
                return m_caster->GetExactDist2dSq(target) < 400.f;
            }

        private:
            Unit* m_caster;
    };

    public:
        spell_jaina_blink() : SpellScriptLoader("spell_jaina_blink") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            WorldObjectList sharedTargets;

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    targets.remove_if(DistFilter(caster));

                if (targets.size() > 1)
                    Trinity::Containers::RandomResizeList(targets, 1);
            }

            void Leap(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* target = GetHitUnit();
                Unit* caster = GetCaster();

                if (!(caster && target))
                    return;

                float x, y, z, o;
                target->GetPosition(x, y, z, o);
                caster->NearTeleportTo(x, y, z, o, true);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::Leap, EFFECT_0, SPELL_EFFECT_LEAP);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_jaina_face_highest_threat_target : public SpellScriptLoader
{
    public:
        spell_jaina_face_highest_threat_target() : SpellScriptLoader("spell_jaina_face_highest_threat_target") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* target = GetHitUnit();
                Unit* caster = GetCaster();

                if (caster && target)
                    caster->SetFacingToObject(target);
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

void AddSC_boss_echo_of_jaina()
{
    new boss_echo_of_jaina();
    new npc_jaina_frost_blade();
    new npc_jaina_flarecore_ember();

    new go_jaina_fragment_of_jainas_staff();

    new spell_jaina_flarecore_selector();
    new spell_jaina_flarecore_trigger();
    new spell_jaina_blink();
    new spell_jaina_face_highest_threat_target();
}

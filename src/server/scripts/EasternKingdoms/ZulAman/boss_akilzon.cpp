#include "ScriptMgr.h"
#include "Weather.h"
#include "MoveSpline.h"
#include "zulaman.h"

const float RoomCenter[3] = { 376.3534f, 1407.341f, 75.53125f };

class boss_akilzon : public CreatureScript
{
    public:
        boss_akilzon() : CreatureScript("boss_akilzon") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_AKILZON_EVENT) { }

            enum
            {
                // Akil'Zon
                SPELL_ELECTRICAL_OVERLOAD_PRIMER    = 44735,
                SPELL_GUST_OF_WIND                  = 97319,
                SPELL_STATIC_DISRUPTION             = 43622,
                SPELL_CALL_LIGHTNING                = 97299,
                // Amani Kidnapper
                SPELL_PLUCKED                       = 97318,

                NPC_SOARING_EAGLE                   = 24858,

                // Akil'Zon
                EVENT_ELECTRICAL_STORM              = 1,
                EVENT_SET_FINE_WEATHER              = 2,
                EVENT_SUMMON_EAGLE                  = 3,
                EVENT_GUST_OF_WIND                  = 4,
                EVENT_STATIC_DISRUPTION             = 5,
                EVENT_CALL_LIGHTNING                = 6,
                EVENT_CHECK_VALID_AREA              = 7,

                AKILZON_YELL_START                  = 0,
                AKILZON_YELL_EAGLE_SWOOP            = 1,
                AKILZON_EMOTE_STORM                 = 2,
                AKILZON_YELL_DIED                   = 3,
                AKILZON_YELL_KILL_PLAYER            = 4,
            };

            void Reset()
            {
                _Reset();
                SetWeather(WEATHER_STATE_FINE, 0.0f);
            }

            void SetWeather(uint32 weather, float grade)
            {
                Map* map = me->GetMap();
                WorldPacket data(SMSG_WEATHER, (4+4+4));
                data << uint32(weather) << float(grade) << uint8(0);
                map->SendToPlayers(&data);
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(AKILZON_YELL_START);
                events.ScheduleEvent(RAND(EVENT_ELECTRICAL_STORM, EVENT_GUST_OF_WIND), urand(15000, 30000));
                events.ScheduleEvent(EVENT_STATIC_DISRUPTION, urand(3000, 7000));
                events.ScheduleEvent(EVENT_CALL_LIGHTNING, urand(7000, 14000));
                events.ScheduleEvent(EVENT_SUMMON_EAGLE, 10000);
                events.ScheduleEvent(EVENT_CHECK_VALID_AREA, 500);
            }

            void JustSummoned(Creature* summoned)
            {
                summoned->SetInCombatWithZone();
                summons.Summon(summoned);
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/)
            {
                summons.Despawn(summoned);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(AKILZON_YELL_KILL_PLAYER);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(AKILZON_YELL_DIED);
                SetWeather(WEATHER_STATE_FINE, 0.0f);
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
                        case EVENT_ELECTRICAL_STORM:
                            Talk(AKILZON_EMOTE_STORM);
                            SetWeather(WEATHER_STATE_HEAVY_RAIN, 0.9999f);
                            me->CastSpell((Unit*)NULL, SPELL_ELECTRICAL_OVERLOAD_PRIMER, true);
                            events.ScheduleEvent(EVENT_SET_FINE_WEATHER, 8000);
                            break;
                        case EVENT_SET_FINE_WEATHER:
                            SetWeather(WEATHER_STATE_FINE, 0.0f);
                            events.ScheduleEvent(EVENT_GUST_OF_WIND, urand(15000, 30000));
                            break;
                        case EVENT_SUMMON_EAGLE:
                            {
                                Talk(AKILZON_YELL_EAGLE_SWOOP);
                                float x, y, z;

                                for (int i = 0; i < 8; ++i)
                                {
                                    me->GetNearPoint2D(x, y, frand(20.0f, 50.0f), frand(-M_PI, M_PI));
                                    z = me->GetPositionZ() + frand(10.0f, 20.0f);
                                    me->SummonCreature(NPC_SOARING_EAGLE, x, y, z, 0.0f, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
                                }

                                events.ScheduleEvent(EVENT_SUMMON_EAGLE, urand(40000, 120000));
                            }
                            break;
                        case EVENT_GUST_OF_WIND:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 50.0f, true, -SPELL_PLUCKED))
                                    me->CastSpell(target, SPELL_GUST_OF_WIND, false, NULL, NULL, target->GetGUID());

                                events.ScheduleEvent(EVENT_ELECTRICAL_STORM, urand(15000, 30000));
                            }
                            break;
                        case EVENT_STATIC_DISRUPTION:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true, -SPELL_PLUCKED))
                                    me->CastSpell(target, SPELL_STATIC_DISRUPTION, false);

                                events.ScheduleEvent(EVENT_STATIC_DISRUPTION, urand(8000, 16000));
                            }
                            break;
                        case EVENT_CALL_LIGHTNING:
                            me->CastSpell(me->GetVictim(), SPELL_CALL_LIGHTNING, false);
                            events.ScheduleEvent(EVENT_CALL_LIGHTNING, urand(5000, 15000));
                            break;
                        case EVENT_CHECK_VALID_AREA:
                            {
                                if (me->GetExactDist2dSq(RoomCenter[0], RoomCenter[1]) > 1600.0f)
                                {
                                    EnterEvadeMode();
                                    return;
                                }

                                events.ScheduleEvent(EVENT_CHECK_VALID_AREA, 500);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_soaring_eagle : public CreatureScript
{
    public:
        npc_soaring_eagle() : CreatureScript("npc_soaring_eagle") { }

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
                EVENT_EAGLE_SWOOP       = 1,
                EVENT_RETURN_TO_SOARING = 2,

                SPELL_EAGLE_SWOOP       = 97301,
                SPELL_PLUCKED           = 97318,
            };

            EventMap events;
            G3D::Vector3 Path[30];

            void InitializeAI()
            {
                SelectPath();
                Reset();
            }

            void Reset()
            {
                SetPath();
                events.Reset();
                me->SetReactState(REACT_PASSIVE);
            }

            void SelectPath()
            {
                float x, y, z, mult, dist;
                me->GetPosition(x, y, z);
                mult = frand(-M_PI, M_PI);

                for (int j = 0; j < 30; ++j)
                {
                    G3D::Vector3 vertice(x, y, z);
                    Path[j] = vertice;

                    if (mult < 0)
                        mult += frand(-M_PI, -M_PI / 4);
                    else
                        mult += frand(M_PI / 4, M_PI);

                    dist = frand(20.0f, 45.0f);
                    x = RoomCenter[0] + dist * std::cos(mult);
                    y = RoomCenter[1] + dist * std::sin(mult);
                }
            }

            void SetPath()
            {
                Movement::MoveSplineInit init(me);

                for (int j = 0; j < 30; ++j)
                    init.Path().push_back(Path[j]);

                init.SetFly();
                init.SetSmooth();
                init.SetUncompressed();
                init.SetCyclic();
                init.SetEnterCycle();
                init.SetVelocity(10.0f);
                init.Launch();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_EAGLE_SWOOP, urand(3000, 12000));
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
                        case EVENT_EAGLE_SWOOP:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_NEAREST, 0, 50.0f, true, -SPELL_PLUCKED))
                                    me->CastSpell(target, SPELL_EAGLE_SWOOP, false);

                                events.ScheduleEvent(EVENT_RETURN_TO_SOARING, me->GetSplineDuration() + 250);
                            }
                            break;
                        case EVENT_RETURN_TO_SOARING:
                            SetPath();
                            events.ScheduleEvent(EVENT_EAGLE_SWOOP, urand(5000, 15000));
                            break;
                    }
                }
            }
        };
};

class npc_amani_kidnapper : public CreatureScript
{
    public:
        npc_amani_kidnapper() : CreatureScript("npc_amani_kidnapper") { }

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
                ACTION_GRAB_PASSENGER   = 1,
                ACTION_START_SOARING    = 2,

                SPELL_GRAB_PASSENGER    = 98869,
                SPELL_PLUCKED           = 97318,
            };

            void InitializeAI()
            {
                ASSERT(me->IsSummon());

                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* akilzon = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_AKILZON)))
                        if (akilzon->IsAIEnabled())
                            akilzon->AI()->JustSummoned(me);

                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                {
                    float x, y, z;
                    summoner->GetPosition(x, y, z);
                    me->GetMotionMaster()->MoveCharge(x, y, z + 1.0f);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_SOARING), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                }

                me->SetReactState(REACT_PASSIVE);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_GRAB_PASSENGER:
                        {
                            if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            {
                                me->CastSpell(summoner, SPELL_GRAB_PASSENGER, false);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_SOARING), me->m_Events.CalculateTime(500));
                            }
                        }
                        break;
                    case ACTION_START_SOARING:
                        {
                            float x, y, z, mult, dist;
                            z = RoomCenter[2] + frand(3.5f, 7.0f);
                            mult = frand(-M_PI, M_PI);
                            Movement::MoveSplineInit init(me);

                            for (int j = 0; j < 30; ++j)
                            {
                                if (mult < 0)
                                    mult += frand(-M_PI, -M_PI / 4);
                                else
                                    mult += frand(M_PI / 4, M_PI);

                                dist = frand(20.0f, 45.0f);
                                x = RoomCenter[0] + dist * std::cos(mult);
                                y = RoomCenter[1] + dist * std::sin(mult);
                                G3D::Vector3 vertice(x, y, z);
                                init.Path().push_back(vertice);
                            }

                            init.SetFly();
                            init.SetSmooth();
                            init.SetUncompressed();
                            init.SetCyclic();
                            init.SetVelocity(10.0f);
                            init.Launch();
                        }
                        break;
                }
            }

            void UpdateAI(uint32 /*diff*/) { }
        };
};

class spell_electrical_overload_primer : public SpellScriptLoader
{
    public:
        spell_electrical_overload_primer() : SpellScriptLoader("spell_electrical_overload_primer") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void CastSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CastSpell, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_teleport_self : public SpellScriptLoader
{
    public:
        spell_teleport_self() : SpellScriptLoader("spell_teleport_self") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                Position offset = {0.0f, 0.0f, 10.0f, 0.0f};
                const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
                GetHitDest()->RelocateOffset(offset);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_0, SPELL_EFFECT_TELEPORT_UNITS);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_electrical_storm : public SpellScriptLoader
{
    public:
        spell_electrical_storm() : SpellScriptLoader("spell_electrical_storm") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            class TeleportPlayerToTheStorm : public BasicEvent
            {
                public:
                    TeleportPlayerToTheStorm(Unit* owner) : m_owner(owner) { }

                    enum
                    {
                        SPELL_ELECTRICAL_STORM_PROTECT_AURA = 44007,
                        SPELL_TELEPORT_SELF                 = 44006,
                    };

                    bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
                    {
                        m_owner->SetControlled(true, UNIT_STATE_STUNNED);
                        m_owner->CastSpell((Unit*)NULL, SPELL_ELECTRICAL_STORM_PROTECT_AURA, true);
                        m_owner->CastSpell(m_owner, SPELL_TELEPORT_SELF, true);
                        return false;
                    }

                private:
                    Unit* m_owner;
            };

            void ApplyEffect(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Player* player = GetTarget()->ToPlayer())
                    player->m_Events.AddEvent(new TeleportPlayerToTheStorm(player), player->m_Events.CalculateTime(500));
            }

            void RemoveEffect(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Player* player = GetTarget()->ToPlayer())
                    player->SetControlled(false, UNIT_STATE_STUNNED);
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::ApplyEffect, EFFECT_0, SPELL_AURA_BLOCK_SPELL_FAMILY, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::RemoveEffect, EFFECT_0, SPELL_AURA_BLOCK_SPELL_FAMILY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_electrical_overload_graphic_pulse : public SpellScriptLoader
{
    public:
        spell_electrical_overload_graphic_pulse() : SpellScriptLoader("spell_electrical_overload_graphic_pulse") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            enum
            {
                SPELL_ELECTRICAL_ARC_1 = 43653,
                SPELL_ELECTRICAL_ARC_2 = 43654,
                SPELL_ELECTRICAL_ARC_3 = 43655,
                SPELL_ELECTRICAL_ARC_4 = 43656,
                SPELL_ELECTRICAL_ARC_5 = 43659,
            };

            void CastSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                const uint32 ElectricalArcSpells[5]=
                {
                    SPELL_ELECTRICAL_ARC_1,
                    SPELL_ELECTRICAL_ARC_2,
                    SPELL_ELECTRICAL_ARC_3,
                    SPELL_ELECTRICAL_ARC_4,
                    SPELL_ELECTRICAL_ARC_5,
                };

                if (Unit* caster = GetCaster())
                    for (int i = 0; i < 5; ++i)
                        caster->CastSpell((Unit*)NULL, ElectricalArcSpells[i], true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CastSpell, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_summon_amani_kidnapper : public SpellScriptLoader
{
    public:
        spell_summon_amani_kidnapper() : SpellScriptLoader("spell_summon_amani_kidnapper") { }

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
                OnEffectLaunch += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_grab_passenger : public SpellScriptLoader
{
    public:
        spell_grab_passenger() : SpellScriptLoader("spell_grab_passenger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    target->CastSpell(caster, GetSpellInfo()->Effects[0].BasePoints, false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_akilzon()
{
    new boss_akilzon();
    new npc_soaring_eagle();
    new npc_amani_kidnapper();

    new spell_electrical_overload_primer();
    new spell_teleport_self();
    new spell_electrical_storm();
    new spell_electrical_overload_graphic_pulse();
    new spell_summon_amani_kidnapper();
    new spell_grab_passenger();
}

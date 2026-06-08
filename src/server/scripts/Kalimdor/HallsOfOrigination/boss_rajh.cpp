#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "halls_of_origination.h"

enum
{
    TYPE_ACHIEVEMENT_DATA = 1,
};

class boss_rajh : public CreatureScript
{
    public:
        boss_rajh() : CreatureScript("boss_rajh") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_RAJH) { }

            enum
            {
                EVENT_SUN_STRIKE                = 1,
                EVENT_MOVE_TO_CENTER            = 2,
                EVENT_BLESSING_OF_THE_SUN       = 3,
                EVENT_RELOAD                    = 4,
                EVENT_INFERNO_LEAP              = 5,
                EVENT_ORB_OF_THE_SUN            = 6,
                EVENT_SOLAR_WINDS               = 7,
                EVENT_LEAP                      = 8,

                SPELL_SOLAR_WINDS_SUM_TAR       = 74104,
                SPELL_SOLAR_WINDS               = 74106,
                SPELL_INFERNO_LEAP              = 87653,
                SPELL_INFERNO_LEAP_SUMMON       = 87650,
                SPELL_INFERNO_LEAP_DAMAGE       = 87647,
                SPELL_SUN_STRIKE                = 73872,
                SPELL_BLESSING_OF_THE_SUN       = 76352,
                SPELL_SUMMON_SUN_ORB            = 80352,
                SPELL_CONTROL_VEHICLE           = 43671,

                NPC_INFERNO_LEAP                = 47040,
                NPC_SOLAR_WINDS_MOVE_TARGET     = 39634,
                NPC_SOLAR_WINDS                 = 39635,

                RAJH_YELL_START                 = 0,
                RAJH_YELL_DIED                  = 1,
                RAJH_YELL_KILL_PLAYER           = 2,
                RAJH_YELL_BLESSING_OF_THE_SUN   = 3,
            };


            EventMap events;
            bool charging;
            bool achievement;

            void Reset()
            {
                _Reset();
                charging = false;
                achievement = true;
                me->SetReactState(REACT_AGGRESSIVE);
                me->CastSpell(me, 87239, true);
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_ACHIEVEMENT_DATA)
                    return uint8(achievement);

                return 0;
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                me->SetPower(POWER_ENERGY, 100);
                Talk(RAJH_YELL_START);
                LoadBaseEvents();
            }

            void JustSummoned(Creature* summoned)
            {
                summons.Summon(summoned);

                switch(summoned->GetEntry())
                {
                    case NPC_INFERNO_LEAP:
                        {
                            float dist = me->GetExactDist(summoned);
                            uint32 time = uint32(dist * 10.0f);
                            events.ScheduleEvent(EVENT_LEAP, time + 1500);
                            summoned->CastSpell(summoned, 87645, false);
                            me->CastSpell(summoned, SPELL_INFERNO_LEAP, false);
                        }
                        break;
                    case NPC_SOLAR_WINDS_MOVE_TARGET:
                        me->CastSpell(summoned, SPELL_SOLAR_WINDS, false);
                        break;
                    case NPC_SOLAR_WINDS:
                        {
                            if (Creature* target = me->FindNearestCreature(NPC_SOLAR_WINDS_MOVE_TARGET, 50.0f))
                                summoned->GetMotionMaster()->MoveChase(target);

                            summoned->CastSpell(summoned, 74109, false, NULL, NULL, me->GetGUID());
                            summoned->CastSpell(summoned, 74107, false, NULL, NULL, me->GetGUID());
                            summoned->GetMotionMaster()->MoveRandom(50.0f);
                        }
                        break;
                }
            }

            void JustDied(Unit* /*who*/)
            {
                _JustDied();
                Talk(RAJH_YELL_DIED);
            }

            void LoadBaseEvents()
            {
                events.ScheduleEvent(EVENT_SOLAR_WINDS, urand(5000, 25000));
                events.ScheduleEvent(EVENT_SUN_STRIKE, urand(5000, 25000));
                events.ScheduleEvent(EVENT_INFERNO_LEAP, urand(10000, 35000));
                events.ScheduleEvent(EVENT_ORB_OF_THE_SUN, urand(10000, 35000));
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(RAJH_YELL_KILL_PLAYER);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (me->GetPower(POWER_ENERGY) <= 10 && !charging)
                {
                    charging = true;
                    events.Reset();
                    events.ScheduleEvent(EVENT_MOVE_TO_CENTER, 3000);
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SUN_STRIKE:
                            me->CastSpell(me->GetVictim(), SPELL_SUN_STRIKE, false);
                            events.ScheduleEvent(EVENT_SUN_STRIKE, urand(15000, 30000));
                            break;
                        case EVENT_LEAP:
                            {
                                if (Unit* leap = me->GetVehicleBase())
                                    leap->CastSpell(leap, SPELL_INFERNO_LEAP_DAMAGE, false);
                            }
                            break;
                        case EVENT_MOVE_TO_CENTER:
                            me->SetReactState(REACT_PASSIVE);
                            AttackStop();
                            me->CastStop();
                            me->GetMotionMaster()->MoveSplinePoint(-320.366f, 192.9113f, 343.9285f, 0.f, true, false, (Unit*)NULL, 3.124f);
                            events.ScheduleEvent(EVENT_BLESSING_OF_THE_SUN, me->GetSplineDuration());
                            break;
                        case EVENT_BLESSING_OF_THE_SUN:
                            Talk(RAJH_YELL_BLESSING_OF_THE_SUN);
                            me->CastSpell(me, SPELL_BLESSING_OF_THE_SUN, false);
                            events.ScheduleEvent(EVENT_RELOAD, 20000);
                            break;
                        case EVENT_RELOAD:
                            charging = false;
                            achievement = false;
                            events.Reset();
                            LoadBaseEvents();
                            me->SetReactState(REACT_AGGRESSIVE);
                            break;
                        case EVENT_INFERNO_LEAP:
                            {
                                if (me->GetPower(POWER_ENERGY) >= 20)
                                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 80.0f, true))
                                        me->CastSpell(target, SPELL_INFERNO_LEAP_SUMMON, false);

                                events.ScheduleEvent(EVENT_INFERNO_LEAP, urand(15000, 30000));
                            }
                            break;
                        case EVENT_ORB_OF_THE_SUN:
                            me->CastSpell(me, SPELL_SUMMON_SUN_ORB, false);
                            events.ScheduleEvent(EVENT_ORB_OF_THE_SUN, urand(15000, 30000));
                            break;
                        case EVENT_SOLAR_WINDS:
                            {
                                events.ScheduleEvent(EVENT_SOLAR_WINDS, urand(5000, 35000));

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 80.0f, true))
                                    me->CastSpell(target, SPELL_SOLAR_WINDS_SUM_TAR, false);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_rajh_orb_of_the_sun : public CreatureScript
{
    public:
        npc_rajh_orb_of_the_sun() : CreatureScript("npc_rajh_orb_of_the_sun") { }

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
                EVENT_ACTIVATE_ORB      = 1,
                EVENT_BOOOM             = 2,

                NPC_BLAZING_INFERNO     = 40927,
                SPELL_BLAZING_INFERNO   = 76195,
            };

            EventMap events;
            ObjectGuid landGUID;

            void InitializeAI()
            {
                me->SetInCombatWithZone();
                landGUID.Clear();

                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true))
                {
                    if (Creature* land = me->SummonCreature(NPC_BLAZING_INFERNO, *target, TEMPSUMMON_TIMED_DESPAWN, 10000))
                    {
                        landGUID = land->GetGUID();
                        events.ScheduleEvent(EVENT_ACTIVATE_ORB, 4000);
                    }
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ACTIVATE_ORB:
                            {
                                if (Unit* land = Unit::GetUnit(*me, landGUID))
                                {
                                    float dist = me->GetExactDist(land);
                                    uint32 time = uint32(dist * 10.0f);
                                    events.ScheduleEvent(EVENT_BOOOM, time);
                                    me->EnterVehicle(land);
                                }
                            }
                            break;
                        case EVENT_BOOOM:
                            {
                                if (Unit* land = Unit::GetUnit(*me, landGUID))
                                    land->CastSpell(me, SPELL_BLAZING_INFERNO, false);
                            }
                            break;
                    }
                }
            }
        };
};

class spell_rajh_summon_orb_of_the_sun : public SpellScriptLoader
{
    public:
        spell_rajh_summon_orb_of_the_sun() : SpellScriptLoader("spell_rajh_summon_orb_of_the_sun") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                static Position const offset = {0.0f, 0.0f, 15.0f, 0.0f};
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

class achievement_rajh_sun_of_a : public AchievementCriteriaScript
{
    public:
        achievement_rajh_sun_of_a() : AchievementCriteriaScript("achievement_rajh_sun_of_a") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target)
        {
            if (target && target->IsAIEnabled())
                return bool(target->GetAI()->GetData(TYPE_ACHIEVEMENT_DATA));

            return false;
        }
};

void AddSC_boss_rajh()
{
    new boss_rajh();
    new npc_rajh_orb_of_the_sun();

    new achievement_rajh_sun_of_a();

    new spell_rajh_summon_orb_of_the_sun();
}

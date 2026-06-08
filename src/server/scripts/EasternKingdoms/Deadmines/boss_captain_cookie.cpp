#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "Vehicle.h"
#include "CreatureTextMgr.h"
#include "deadmines.h"

enum
{
    SPELL_TFT_G_CORN    = 89268,
    SPELL_TFT_R_CORN    = 89740,
    SPELL_TFT_G_STEAK   = 90562,
    SPELL_TFT_R_STEAK   = 90583,
    SPELL_TFT_G_LOAF    = 90564,
    SPELL_TFT_R_LOAF    = 90585,
    SPELL_TFT_G_MELON   = 90561,
    SPELL_TFT_R_MELON   = 90582,
    SPELL_TFT_G_MM      = 90563,
    SPELL_TFT_R_MM      = 90584,
    SPELL_TFT_G_BUN     = 90565,
    SPELL_TFT_R_BUN     = 90586,
    SPELL_TFT_MURLOC    = 90681,
};

struct CCFood
{
    uint32 GoodFood;
    uint32 RottenFood;
};

const CCFood Food[6]=
{
    {SPELL_TFT_G_CORN,  SPELL_TFT_R_CORN },
    {SPELL_TFT_G_STEAK, SPELL_TFT_R_STEAK},
    {SPELL_TFT_G_LOAF,  SPELL_TFT_R_LOAF },
    {SPELL_TFT_G_MELON, SPELL_TFT_R_MELON},
    {SPELL_TFT_G_MM,    SPELL_TFT_R_MM   },
    {SPELL_TFT_G_BUN,   SPELL_TFT_R_BUN  },
};

const Position CauldronMovePos = {-67.2908f, -820.12f, 40.8532f, 0.0f};

const Position SpeakerSP = { -64.25521f, -820.2448f, 41.23743f, 0.f };

class boss_captain_cookie : public CreatureScript
{
    public:
        boss_captain_cookie() : CreatureScript("boss_captain_cookie") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_CAPTAIN_COOKIE) { }

            enum
            {
                EVENT_SUMMON_CAULDRON               = 1,
                EVENT_GOOD_FOOD                     = 2,
                EVENT_ROTTEN_FOOD                   = 3,
                EVENT_MURLOC                        = 4,
                EVENT_ENTER_CAULDRON                = 5,
                EVENT_CAULDRON_FIRE                 = 6,

                ACTION_CLEAR_INVIS                  = 8,

                SPELL_WHOS_THAT                     = 89339,
                SPELL_COOKIES_CAULDRON_SPAWN_VISUAL = 89251,
                SPELL_COOKIES_CAULDRON              = 89250,
                SPELL_RIDE_VEHICLE_HARDCODED        = 46598,
                SPELL_CAULDRON_FIRE                 = 89252,

                NPC_COOKIES_CAULDRON                = 47754,

                SPEAKER_INFORM_SHADOWY_FIGURE       = 4,
            };

            uint8 currentFoodId;
            bool readyToFight;

            void InitializeAI()
            {
                SetCombatMovement(false);
                Reset();

                if (instance->GetBossState(TYPE_ADMIRA_RIPSNARL) != DONE)
                    me->SetVisible(false);
            }

            void Reset()
            {
                _Reset();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                me->SetReactState(REACT_AGGRESSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                currentFoodId = 0;
                me->CastSpell(me, SPELL_WHOS_THAT, false);
                readyToFight = true;
            }

            void EnterEvadeMode()
            {
                me->ExitVehicle();
                BossAI::EnterEvadeMode();
            }

            void MoveInLineOfSight(Unit* who)
            {
                if (readyToFight && who->GetTypeId() == TYPEID_PLAYER && !who->HasUnitState(UNIT_STATE_DIED) && me->canCreatureAttack(who) && me->GetExactDist2d(who) <= 5.0f)
                {
                    readyToFight = false;
                    me->SetReactState(REACT_PASSIVE);
                    me->SetInCombatWithZone();
                    me->RemoveAura(SPELL_WHOS_THAT);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                    me->GetMotionMaster()->MoveSplinePoint(CauldronMovePos, 0.f, false);
                    events.ScheduleEvent(EVENT_SUMMON_CAULDRON, me->GetSplineDuration());
                }
            }

            void SetData(uint32 data, uint32 value)
            {
                if (data == TYPE_ADMIRA_RIPSNARL && value == DONE)
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CLEAR_INVIS), me->m_Events.CalculateTime(10000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_CLEAR_INVIS)
                {
                    readyToFight = true;
                    me->SetVisible(true);

                    if (Creature* speaker = me->SummonCreature(45979, SpeakerSP, TEMPSUMMON_TIMED_DESPAWN, 2000))
                        sCreatureTextMgr->SendChat(speaker, SPEAKER_INFORM_SHADOWY_FIGURE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                }
            }

            void JustSummoned(Creature* summoned)
            {
                if (me->IsInCombat())
                {
                    if (summoned->GetEntry() == NPC_COOKIES_CAULDRON)
                        summoned->CastSpell(summoned, SPELL_COOKIES_CAULDRON_SPAWN_VISUAL, false);

                    summons.Summon(summoned);
                    summoned->SetInCombatWithZone();
                }
                else
                    summoned->DespawnOrUnsummon();
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            bool UpdateVictim()
            {
                if (!me->IsInCombat())
                    return false;

                std::list<HostileReference*> const& tList = me->getThreatManager().getThreatList();

                for (std::list<HostileReference*>::const_iterator itr = tList.begin(); itr != tList.end(); ++itr)
                    if (Unit* target = Unit::GetUnit((*me), (*itr)->getUnitGuid()))
                        if (target->GetTypeId() == TYPEID_PLAYER && me->IsWithinDistInMap(target, 30.0f) && me->IsWithinLOSInMap(target))
                            return true;

                EnterEvadeMode();
                return false;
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
                        case EVENT_SUMMON_CAULDRON:
                            me->CastSpell(me, SPELL_COOKIES_CAULDRON, false);
                            events.ScheduleEvent(EVENT_ENTER_CAULDRON, 1000);
                            break;
                        case EVENT_ENTER_CAULDRON:
                            {
                                if (Creature* cauldron = me->FindNearestCreature(NPC_COOKIES_CAULDRON, 15.0f))
                                {
                                    me->CastSpell(cauldron, SPELL_RIDE_VEHICLE_HARDCODED, false);
                                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                }

                                me->CastSpell(me, 95650, true);
                                me->SetReactState(REACT_AGGRESSIVE);
                                events.ScheduleEvent(EVENT_CAULDRON_FIRE, 3000);
                                events.ScheduleEvent(EVENT_GOOD_FOOD, 2000);
                            }
                            break;
                        case EVENT_CAULDRON_FIRE:
                            me->AddAura(SPELL_CAULDRON_FIRE, me);
                            break;
                        case EVENT_GOOD_FOOD:
                            me->CastSpell((Unit*)NULL, Food[currentFoodId].GoodFood, false);
                            events.ScheduleEvent(EVENT_ROTTEN_FOOD, 1000);
                            break;
                        case EVENT_ROTTEN_FOOD:
                            {
                                me->CastSpell((Unit*)NULL, Food[currentFoodId].RottenFood, false);

                                if (currentFoodId < 5)
                                {
                                    ++currentFoodId;
                                    events.ScheduleEvent(EVENT_GOOD_FOOD, 1000);
                                }
                                else
                                {
                                    currentFoodId = 0;
                                    events.ScheduleEvent(EVENT_MURLOC, 1000);
                                }
                            }
                            break;
                        case EVENT_MURLOC:
                            me->CastSpell((Unit*)NULL, SPELL_TFT_MURLOC, false);
                            events.ScheduleEvent(EVENT_GOOD_FOOD, 3000);
                            break;
                    }
                }
            }
        };
};

class npc_captain_cookie_baby_murloc : public CreatureScript
{
    public:
        npc_captain_cookie_baby_murloc() : CreatureScript("npc_captain_cookie_baby_murloc") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SPELL_BABY_MURLOC_DANCE = 24984,
            };

            void IsSummonedBy(Unit* /*summoner*/)
            {
                me->CastSpell(me, SPELL_BABY_MURLOC_DANCE, false);
                me->DespawnOrUnsummon(10000);
            }
        };
};

class npc_captain_cookie_food : public CreatureScript
{
    public:
        npc_captain_cookie_food() : CreatureScript("npc_captain_cookie_food") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void InitializeAI()
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_PASSIVE);
            }

            void OnSpellClick(Unit* /*player*/, bool& /*result*/)
            {
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                me->RemoveAllAuras();
                me->DespawnOrUnsummon(250);
            }
        };
};

class spell_captain_cookie_throw_food_targeting : public SpellScriptLoader
{
    public:
        spell_captain_cookie_throw_food_targeting() : SpellScriptLoader("spell_captain_cookie_throw_food_targeting") { }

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

class spell_captain_cookie_satiated : public SpellScriptLoader
{
    public:
        spell_captain_cookie_satiated() : SpellScriptLoader("spell_captain_cookie_satiated") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->RemoveAuraFromStack(GetSpellInfo()->Effects[effIndex].BasePoints);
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

class spell_captain_cookie_nauseated : public SpellScriptLoader
{
    public:
        spell_captain_cookie_nauseated() : SpellScriptLoader("spell_captain_cookie_nauseated") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void CheckStackAmount(SpellEffIndex /*effIndex*/)
            {
                if (Unit* target = GetHitUnit())
                    if (Aura* aura = target->GetAura(GetSpellInfo()->Id))
                        if (aura->GetStackAmount() > 1)
                            target->RemoveAura(95650);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CheckStackAmount, EFFECT_0, SPELL_EFFECT_APPLY_AURA);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_captain_cookie()
{
    new boss_captain_cookie();
    new npc_captain_cookie_baby_murloc();
    new npc_captain_cookie_food();

    new spell_captain_cookie_throw_food_targeting();
    new spell_captain_cookie_satiated();
    new spell_captain_cookie_nauseated();
}

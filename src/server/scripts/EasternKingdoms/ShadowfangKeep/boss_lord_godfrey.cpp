#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "shadowfang_keep.h"

enum eSpells
{
    SPELL_SUBMERGE_VISUAL                    = 26234,
    SPELL_BIRTH                              = 26586,
    SPELL_PISTOLS_VISUAL_PASSIVE             = 93597,
    SPELL_PISTOL_BARRAGE_MAIN_TRIGGER        = 93520,
    SPELL_PISTOL_BARRAGE_FORCE_CAST          = 96344,
    SPELL_SUMMON_BLOODTHIRSTY_GHOULS_TRIGGER = 93707,
    SPELL_CURSED_BULLETS                     = 93629,
    SPELL_MORTAL_WOUND                       = 93675,
    SPELL_PISTOL_BARRAGE_SUMMON              = 96343,
    SPELL_PISTOL_BARRAGE_TRIGGER_DAMAGE      = 93566,

    SPELL_SUMMON_BLOODTHIRSTY_GHOULS_1       = 93709,
    SPELL_SUMMON_BLOODTHIRSTY_GHOULS_2       = 93714,
};

enum eCreatures
{
    NPC_PISTOL_BARRAGE                       = 52065,
};

enum eScriptTexts
{
    GODFREY_YELL_START_ALLIANCE              = 0,
    GODFREY_YELL_START_HORDE                 = 1,
    GODFREY_YELL_DIED                        = 2,
    GODFREY_YELL_KILL_PLAYER                 = 3,
    GODFREY_EMOTE_PISTOL_BARRAGE             = 4,
};

enum eEvents
{
    EVENT_PISTOL_BARRAGE                     = 1,
    EVENT_CURSED_BULLETS                     = 2,
    EVENT_MORTAL_WOUND                       = 3,
    EVENT_SUMMON_BLOODTHIRSTY_GHOULS         = 4,
};

class boss_lord_godfrey : public CreatureScript
{
    public:
        boss_lord_godfrey() : CreatureScript("boss_lord_godfrey") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetShadowfangAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_LORD_GODFREY) { }

            void Reset()
            {
                _Reset();
                me->CastSpell(me, SPELL_PISTOLS_VISUAL_PASSIVE, false);
                me->CancelMissile(SPELL_SUMMON_BLOODTHIRSTY_GHOULS_1);
                me->CancelMissile(SPELL_SUMMON_BLOODTHIRSTY_GHOULS_2);
            }

            void JustSummoned(Creature* summoned)
            {
                if (summoned->GetEntry() == NPC_PISTOL_BARRAGE)
                {
                    me->SetTarget(summoned->GetGUID());
                    me->SetFacingToObject(summoned);
                    me->CastSpell(me, SPELL_PISTOL_BARRAGE_MAIN_TRIGGER, false);
                    return;
                }

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(instance->GetOwnerTeam() == ALLIANCE ? GODFREY_YELL_START_ALLIANCE : GODFREY_YELL_START_HORDE);
                events.ScheduleEvent(EVENT_MORTAL_WOUND, urand(2500, 5000));
                events.ScheduleEvent(EVENT_CURSED_BULLETS, urand(3500, 7000));
                events.ScheduleEvent(EVENT_SUMMON_BLOODTHIRSTY_GHOULS, urand(10000, 20000));
                events.ScheduleEvent(EVENT_PISTOL_BARRAGE, urand(12000, 24000));
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(GODFREY_YELL_KILL_PLAYER);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(GODFREY_YELL_DIED);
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
                        case EVENT_PISTOL_BARRAGE:
                            Talk(GODFREY_EMOTE_PISTOL_BARRAGE);
                            me->CastSpell((Unit*)NULL, SPELL_PISTOL_BARRAGE_FORCE_CAST, false);
                            events.ScheduleEvent(EVENT_SUMMON_BLOODTHIRSTY_GHOULS, urand(20000, 60000));
                            break;
                        case EVENT_SUMMON_BLOODTHIRSTY_GHOULS:
                            me->CastSpell(me->GetVictim(), SPELL_SUMMON_BLOODTHIRSTY_GHOULS_TRIGGER, false);
                            events.ScheduleEvent(EVENT_PISTOL_BARRAGE, 12000);
                            break;
                        case EVENT_CURSED_BULLETS:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 30.0f, true))
                                    me->CastSpell(target, SPELL_CURSED_BULLETS, false);

                                events.ScheduleEvent(EVENT_CURSED_BULLETS, urand(10000, 30000));
                            }
                            break;
                        case EVENT_MORTAL_WOUND:
                            me->CastSpell(me->GetVictim(), SPELL_MORTAL_WOUND, false);
                            events.ScheduleEvent(EVENT_MORTAL_WOUND, urand(3000, 7000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_godfrey_bloodthirsty_ghoul : public CreatureScript
{
    public:
        npc_godfrey_bloodthirsty_ghoul() : CreatureScript("npc_godfrey_bloodthirsty_ghoul") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetShadowfangAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_BORN_1   = 1,
                ACTION_BORN_2   = 2,
            };

            void InitializeAI()
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_PASSIVE);
                me->AddAura(SPELL_SUBMERGE_VISUAL, me);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BORN_1), me->m_Events.CalculateTime(250));
            }

            void IsSummonedBy(Unit* /*summoner*/)
            {
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->AddAura(SPELL_SUBMERGE_VISUAL, me);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_BORN_1:
                        me->RemoveAura(SPELL_SUBMERGE_VISUAL);
                        me->CastSpell(me, SPELL_BIRTH, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BORN_2), me->m_Events.CalculateTime(4000));
                        break;
                    case ACTION_BORN_2:
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->SetReactState(REACT_AGGRESSIVE);
                        break;
                }
            }

            void JustDied(Unit* killer)
            {
                if (killer->GetEntry() == 46964)
                    me->CastSpell((Unit*)NULL, 95929, false);
            }
        };
};

class spell_godfrey_pistol_barrage_visual : public SpellScriptLoader
{
    public:
        spell_godfrey_pistol_barrage_visual() : SpellScriptLoader("spell_godfrey_pistol_barrage_visual") { }

    private:
        enum
        {
            SPELL_PISTOL_BARRAGE_VISUAL_L = 93557,
            SPELL_PISTOL_BARRAGE_VISUAL_R = 93558,
        };

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void HandleAfterHit()
            {
                if (Unit* caster = GetCaster())
                    caster->CastSpell(caster, SPELL_PISTOL_BARRAGE_TRIGGER_DAMAGE, true);
            }

            void Register()
            {
                AfterHit += SpellHitFn(spell_script_impl::HandleAfterHit);
            }
        };

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void PistolFire(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* caster = GetCaster())
                {
                    float x, y, z = caster->GetPositionZ() + 1.0, angle = 0.025f;

                    for (int i = 0; i < 7; ++i)
                    {
                        caster->GetNearPoint2D(x, y, 60.0f, caster->GetOrientation() + angle);
                        caster->CastSpell(x, y, z, SPELL_PISTOL_BARRAGE_VISUAL_L, true);

                        caster->GetNearPoint2D(x, y, 60.0f, caster->GetOrientation() - angle);
                        caster->CastSpell(x, y, z, SPELL_PISTOL_BARRAGE_VISUAL_R, true);

                        angle += 0.1f;
                    }
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::PistolFire, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_godfrey_summon_bloodthirsty_ghouls : public SpellScriptLoader
{
    public:
        spell_godfrey_summon_bloodthirsty_ghouls() : SpellScriptLoader("spell_godfrey_summon_bloodthirsty_ghouls") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void Summon(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                {
                    target->CastSpell((Unit*)NULL, SPELL_SUMMON_BLOODTHIRSTY_GHOULS_1, true);
                    target->CastSpell((Unit*)NULL, SPELL_SUMMON_BLOODTHIRSTY_GHOULS_2, true);
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::Summon, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_lord_godfrey()
{
    new boss_lord_godfrey();
    new npc_godfrey_bloodthirsty_ghoul();

    new spell_godfrey_pistol_barrage_visual();
    new spell_godfrey_summon_bloodthirsty_ghouls();
}

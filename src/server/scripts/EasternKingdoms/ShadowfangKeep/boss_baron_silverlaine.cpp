#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "shadowfang_keep.h"

enum
{
    ACTION_SUMMON_WORGEN = -1,
};

class boss_baron_silverlaine : public CreatureScript
{
    public:
        boss_baron_silverlaine() : CreatureScript("boss_baron_silverlaine") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetShadowfangAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_BARON_SILVERLAINE) { }

            enum
            {
                EVENT_VEIL_OF_SHADOW                            = 1,
                EVENT_CURSED_VEIL                               = 2,

                SPELL_SUMMON_SPAWNER_OF_RETHILGORE              = 93925,
                SPELL_SUMMON_SPAWNER_OF_RAZORCLAW_THE_BUTCHER   = 93921,
                SPELL_SUMMON_SPAWNER_OF_WOLF_MASTER_NANDOS      = 93896,
                SPELL_SUMMON_SPAWNER_OF_ODO_THE_BLINDWATCHER    = 93859,
                SPELL_SUMMON_SPIRIT_OF_RETHILGORE               = 93927,
                SPELL_SUMMON_SPIRIT_OF_RAZORCLAW_THE_BUTCHER    = 93924,
                SPELL_SUMMON_SPIRIT_OF_WOLF_MASTER_NANDOS       = 93899,
                SPELL_SUMMON_SPIRIT_OF_ODO_THE_BLINDWATCHER     = 93864,
                SPELL_SUMMON_WORGEN_SPIRIT                      = 93857,
                SPELL_VEIL_OF_SHADOW                            = 53803,
                SPELL_CURSED_VEIL                               = 93956,

                NPC_WORGEN_SPIRIT_RETHILGORE                    = 51085,
                NPC_WORGEN_SPIRIT_RAZORCLAW_THE_BUTCHER         = 51080,
                NPC_WORGEN_SPIRIT_WOLF_MASTER_NANDOS            = 51047,
                NPC_WORGEN_SPIRIT_ODO_THE_BLINDWATCHER          = 50934,

                YELL_KILL_PLAYER                                = 0,
                YELL_START                                      = 1,
                YELL_DIED                                       = 2,
                EMOTE_SUMMON_WORGEN                             = 3,
            };

            uint8 eventHealthPct;
            std::vector<uint32> summonWorgenSpells;

            void Reset()
            {
                eventHealthPct = IsHeroic() ? 90 : 70;
                summonWorgenSpells.clear();
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_SUMMON_WORGEN)
                {
                    if (!summonWorgenSpells.empty())
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true))
                            me->CastSpell(target, summonWorgenSpells.back(), true);

                    summonWorgenSpells.pop_back();
                }
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case NPC_WORGEN_SPIRIT_RETHILGORE:
                        summoned->CastSpell(summoned, SPELL_SUMMON_SPIRIT_OF_RETHILGORE, false, NULL, NULL, me->GetGUID());
                        return;
                    case NPC_WORGEN_SPIRIT_RAZORCLAW_THE_BUTCHER:
                        summoned->CastSpell(summoned, SPELL_SUMMON_SPIRIT_OF_RAZORCLAW_THE_BUTCHER, false, NULL, NULL, me->GetGUID());
                        return;
                    case NPC_WORGEN_SPIRIT_WOLF_MASTER_NANDOS:
                        summoned->CastSpell(summoned, SPELL_SUMMON_SPIRIT_OF_WOLF_MASTER_NANDOS, false, NULL, NULL, me->GetGUID());
                        return;
                    case NPC_WORGEN_SPIRIT_ODO_THE_BLINDWATCHER:
                        summoned->CastSpell(summoned, SPELL_SUMMON_SPIRIT_OF_ODO_THE_BLINDWATCHER, false, NULL, NULL, me->GetGUID());
                        return;
                }

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(YELL_START);
                events.ScheduleEvent(EVENT_VEIL_OF_SHADOW, 3000);

                if (IsHeroic())
                    events.ScheduleEvent(EVENT_CURSED_VEIL, 2000);

                static const uint32 SummonSpells[4] =
                {
                    SPELL_SUMMON_SPAWNER_OF_RETHILGORE,
                    SPELL_SUMMON_SPAWNER_OF_RAZORCLAW_THE_BUTCHER,
                    SPELL_SUMMON_SPAWNER_OF_WOLF_MASTER_NANDOS,
                    SPELL_SUMMON_SPAWNER_OF_ODO_THE_BLINDWATCHER,
                };

                for (int i = 0; i < 4; ++i)
                    summonWorgenSpells.push_back(SummonSpells[i]);

                std::random_shuffle(summonWorgenSpells.begin(), summonWorgenSpells.end());
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(YELL_KILL_PLAYER);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(YELL_DIED);
                summonWorgenSpells.clear();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (me->GetHealthPct() <= eventHealthPct)
                {
                    Talk(EMOTE_SUMMON_WORGEN);
                    me->CastSpell(me, 93857, false);

                    switch (eventHealthPct)
                    {
                        // Heroic
                        case 90: eventHealthPct = 60; break;
                        case 60: eventHealthPct = 30; break;
                        case 30: eventHealthPct = 0;  break;
                        // Normal
                        case 70: eventHealthPct = 35; break;
                        case 35: eventHealthPct = 0;  break;
                    }
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_VEIL_OF_SHADOW:
                            me->CastSpell(me->GetVictim(), SPELL_VEIL_OF_SHADOW, false);
                            events.ScheduleEvent(EVENT_VEIL_OF_SHADOW, urand(6000, 18000));
                            break;
                        case EVENT_CURSED_VEIL:
                            me->CastSpell((Unit*)NULL, SPELL_CURSED_VEIL, false);
                            events.ScheduleEvent(EVENT_CURSED_VEIL, urand(10000, 20000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_silverlaine_odo_the_blindwatcher : public CreatureScript
{
    public:
        npc_silverlaine_odo_the_blindwatcher() : CreatureScript("npc_silverlaine_odo_the_blindwatcher") { }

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
                EVENT_HOWLING_RAGE      = 1,
                EVENT_BLINDING_SHADOWS  = 2,

                SPELL_HOWLING_RAGE      = 93931,
                SPELL_BLINDING_SHADOWS  = 93952,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_HOWLING_RAGE, 2000);
                events.ScheduleEvent(EVENT_BLINDING_SHADOWS, 3000);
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
                        case EVENT_HOWLING_RAGE:
                            me->CastSpell(me, SPELL_HOWLING_RAGE, false);
                            events.ScheduleEvent(EVENT_HOWLING_RAGE, 10000);
                            break;
                        case EVENT_BLINDING_SHADOWS:
                            me->CastSpell(me->GetVictim(), SPELL_BLINDING_SHADOWS, false);
                            events.ScheduleEvent(EVENT_BLINDING_SHADOWS, urand(6000, 12000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_silverlaine_razorclaw_the_butcher : public CreatureScript
{
    public:
        npc_silverlaine_razorclaw_the_butcher() : CreatureScript("npc_silverlaine_razorclaw_the_butcher") { }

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
                EVENT_SPECTRAL_RUSH = 1,

                SPELL_BUTCHER_DRAIN = 7486,
                SPELL_SPECTRAL_RUSH = 93914,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CastSpell(me, SPELL_BUTCHER_DRAIN, false);
                events.ScheduleEvent(EVENT_SPECTRAL_RUSH, 2000);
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

                if (events.ExecuteEvent() == EVENT_SPECTRAL_RUSH)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_FARTHEST, 1, 45.0f, true))
                    {
                        me->getThreatManager().resetAllAggro();
                        me->AddThreat(target, std::numeric_limits<float>::max());
                        me->CastSpell(target, SPELL_SPECTRAL_RUSH, false);
                    }

                    events.ScheduleEvent(EVENT_SPECTRAL_RUSH, urand(10000, 30000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_silverlaine_rethilgore : public CreatureScript
{
    public:
        npc_silverlaine_rethilgore() : CreatureScript("npc_silverlaine_rethilgore") { }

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
                EVENT_SOUL_DRAIN = 1,

                SPELL_SOUL_DRAIN = 93863,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_SOUL_DRAIN, 2000);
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

                if (events.ExecuteEvent() == EVENT_SOUL_DRAIN)
                {
                    me->CastSpell(me->GetVictim(), SPELL_SOUL_DRAIN, false);
                    events.ScheduleEvent(EVENT_SOUL_DRAIN, urand(5000, 25000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_silverlaine_wolf_master_nandos : public CreatureScript
{
    public:
        npc_silverlaine_wolf_master_nandos() : CreatureScript("npc_silverlaine_wolf_master_nandos") { }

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
                EVENT_CLAW                  = 1,

                SPELL_SUMMON_LUPINE_SPIRIT  = 94199,
                SPELL_CLAW                  = 93861,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CastSpell(me, SPELL_SUMMON_LUPINE_SPIRIT, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                events.ScheduleEvent(EVENT_CLAW, 2000);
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

                if (events.ExecuteEvent() == EVENT_CLAW)
                {
                    me->CastSpell(me->GetVictim(), SPELL_CLAW, false);
                    events.ScheduleEvent(EVENT_CLAW, urand(2000, 6000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_silverlaine_summon_worgen_spirit : public SpellScriptLoader
{
    public:
        spell_silverlaine_summon_worgen_spirit() : SpellScriptLoader("spell_silverlaine_summon_worgen_spirit") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void SummonWorgen(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    if (caster->IsAIEnabled())
                        caster->GetAI()->DoAction(ACTION_SUMMON_WORGEN);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::SummonWorgen, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_baron_silverlaine()
{
    new boss_baron_silverlaine();
    new npc_silverlaine_odo_the_blindwatcher();
    new npc_silverlaine_razorclaw_the_butcher();
    new npc_silverlaine_rethilgore();
    new npc_silverlaine_wolf_master_nandos();

    new spell_silverlaine_summon_worgen_spirit();
}

/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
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
#include "naxxramas.h"

enum
{
    TYPE_FRENZY_DISPELS     = 1,

    ACTION_START_FIGHT      = -1,
    ACTION_WIDOWS_EMBRACE   = -2,
    ACTION_INTRUDERS        = -3,
    ACTION_DIE              = -4,
};

const Position GuardSP[6]=
{
    { 3344.30f, -3618.31f, 261.079f, 4.69494f },
    { 3356.70f, -3620.05f, 261.079f, 4.57276f },
    { 3350.26f, -3619.11f, 261.079f, 4.67748f },
    { 3362.65f, -3620.96f, 261.079f, 4.57276f },
    { 3347.28f, -3618.95f, 260.997f, 4.58594f },
    { 3359.63f, -3620.61f, 260.997f, 4.52703f },
};

class boss_faerlina : public CreatureScript
{
    public:
        boss_faerlina() : CreatureScript("boss_faerlina") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_FAERLINA) { }

            enum
            {
                EVENT_POISON                = 1,
                EVENT_FIRE                  = 2,
                EVENT_FRENZY                = 3,
                EVENT_RESET_ANTISPAM        = 4,

                SPELL_POISON_BOLT_VOLLEY    = 28796,
                SPELL_RAIN_OF_FIRE          = 28794,
                SPELL_FRENZY                = 28798,
                SPELL_WIDOWS_EMBRACE        = 28732,
                SPELL_WIDOWS_EMBRACE_H      = 54097,

                SAY_GREET                   = 0,
                SAY_AGGRO                   = 1,
                SAY_SLAY                    = 2,
                SAY_DEATH                   = 3,
                WARNING_WIDOWS_EMBRACE      = 4,
                WARNING_FRENZY              = 5,

                NPC_NAXXRAMAS_WORSHIPPER    = 16506,

                EVENT_GROUP_NATURE          = 1,
            };

            GuidList minionsGUID;
            uint32 frenzyDispels;
            bool slayAntiSpam;
            bool greet;

            void InitializeAI()
            {
                Reset();
                JustReachedHome();
                greet = false;
            }

            void Reset() override
            {
                _Reset();
                frenzyDispels = 0;
                slayAntiSpam = false;
                DespawnCreatureContainer(minionsGUID);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void JustReachedHome() override
            {
                if (me->IsAlive())
                    for (uint8 i = 0; i < RAID_MODE(4, 6); ++i)
                        if (Creature* minion = me->SummonCreature(NPC_NAXXRAMAS_WORSHIPPER, GuardSP[i]))
                            minionsGUID.push_back(minion->GetGUID());
            }

            void JustSummoned(Creature* /*summoned*/) override { }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_START_FIGHT:
                        {
                            if (!me->IsInCombat())
                                me->SetInCombatWithZone();
                        }
                        break;
                    case ACTION_INTRUDERS:
                        {
                            if (!greet && me->IsAlive())
                            {
                                greet = true;
                                Talk(SAY_GREET);
                            }
                        }
                        break;
                }
            }

            void SpellHit(Unit* caster, SpellInfo const* spell) override
            {
                if (spell->Id == RAID_MODE(SPELL_WIDOWS_EMBRACE, SPELL_WIDOWS_EMBRACE_H))
                {
                    if (me->HasAura(SPELL_FRENZY))
                    {
                        ++frenzyDispels;
                        me->RemoveAura(SPELL_FRENZY);
                    }

                    Talk(WARNING_WIDOWS_EMBRACE);
                    events.DelayEvents(EVENT_GROUP_NATURE, 30000);
                }
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == TYPE_FRENZY_DISPELS)
                    return frenzyDispels;

                return 0;
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_POISON, urand(10000, 15000));
                events.ScheduleEvent(EVENT_FIRE, urand(6000, 12000));
                events.ScheduleEvent(EVENT_FRENZY, urand(60000, 80000));

                for (auto guid : minionsGUID)
                    if (Creature* minion = ObjectAccessor::GetCreature(*me, guid))
                        if (!minion->IsInCombat())
                            minion->SetInCombatWithZone();

                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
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
                        case EVENT_POISON:
                            DoCastAOE(SPELL_POISON_BOLT_VOLLEY);
                            events.ScheduleEvent(EVENT_POISON, urand(8000, 15000), EVENT_GROUP_NATURE);
                            break;
                        case EVENT_FIRE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                    DoCast(target, SPELL_RAIN_OF_FIRE);

                                events.ScheduleEvent(EVENT_FIRE, urand(6000, 12000));
                            }
                            break;
                        case EVENT_FRENZY:
                            Talk(WARNING_FRENZY);
                            DoCast(SPELL_FRENZY);
                            events.ScheduleEvent(EVENT_FRENZY, urand(60000, 80000), EVENT_GROUP_NATURE);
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

class npc_faerlina_naxxramas_worshipper : public CreatureScript
{
    public:
        npc_faerlina_naxxramas_worshipper() : CreatureScript("npc_faerlina_naxxramas_worshipper") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_FIREBALL          = 1,

                SPELL_FIREBALL          = 54095,
                SPELL_WIDOWS_EMBRACE    = 28732,
            };

            EventMap events;

            void Reset() override
            {
                events.Reset();

                if (GetDifficulty() == RAID_DIFFICULTY_10MAN_NORMAL)
                {
                    me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_BIND, true);
                    me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_CHARM, true);
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_DIE)
                    me->Kill(me);
            }

            void EnterCombat(Unit* who) override
            {
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->DoAction(ACTION_START_FIGHT);

                events.ScheduleEvent(EVENT_FIREBALL, urand(0, 2500));
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();

                if (GetDifficulty() == RAID_DIFFICULTY_10MAN_NORMAL)
                    me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_WIDOWS_EMBRACE, me->GetGUID()), me->m_Events.CalculateTime(250));
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_FIREBALL)
                {
                    DoCastVictim(SPELL_FIREBALL);
                    events.ScheduleEvent(EVENT_FIREBALL, 2500);
                }
            }
        };
};

class achievement_momma_said_knock_you_out : public AchievementCriteriaScript
{
    public:
        achievement_momma_said_knock_you_out() : AchievementCriteriaScript("achievement_momma_said_knock_you_out") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            return target && !target->GetAI()->GetData(TYPE_FRENZY_DISPELS);
        }
};

class at_faerlina_entrance : public AreaTriggerScript
{
    public:
        at_faerlina_entrance() : AreaTriggerScript("at_faerlina_entrance") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
        {
            if (InstanceScript* instance = player->GetInstanceScript())
                if (Creature* faerlina = ObjectAccessor::GetCreature(*player, instance->GetGuidData(DATA_FAERLINA)))
                    if (faerlina->IsAIEnabled())
                        faerlina->AI()->DoAction(ACTION_INTRUDERS);

            return false;
        }
};

class spell_faerlina_widows_embrace : public SpellScriptLoader
{
    public:
        spell_faerlina_widows_embrace() : SpellScriptLoader("spell_faerlina_widows_embrace") {  }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                if (Unit* target = GetHitUnit())
                {
                    target->RemoveAllAuras();
                    target->m_Events.AddEvent(new DelayEventDoAction(target, ACTION_DIE), target->m_Events.CalculateTime(250));
                }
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

void AddSC_boss_faerlina()
{
    new boss_faerlina();
    new npc_faerlina_naxxramas_worshipper();

    new achievement_momma_said_knock_you_out();

    new at_faerlina_entrance();

    new spell_faerlina_widows_embrace();
}

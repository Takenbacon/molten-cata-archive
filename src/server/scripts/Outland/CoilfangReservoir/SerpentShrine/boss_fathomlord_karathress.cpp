/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2006-2009 ScriptDev2 <https://scriptdev2.svn.sourceforge.net/>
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
#include "serpent_shrine.h"

enum
{
    TYPE_ATTACKER   = 100,
};

const Position GuardSP[3] =
{
    { 462.6763f, -546.9567f, -7.463418f, 2.251475f },
    { 462.5193f, -533.3907f, -7.464602f, 3.909538f },
    { 465.7379f, -540.0357f, -7.464383f, 3.106686f },
};

class boss_fathomlord_karathress : public CreatureScript
{
    public:
        boss_fathomlord_karathress() : CreatureScript("boss_fathomlord_karathress") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct CataclysmicBoltSelector: public std::unary_function<Unit*, bool>
        {
            public:
                CataclysmicBoltSelector(Unit* caster) : m_caster(caster) { }

                bool operator()(Unit const* target) const
                {
                    return target->getPowerType() == POWER_MANA && m_caster->GetDistance(m_caster) < 80.f;
                }

            private:
                Unit* m_caster;
        };

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_FATHOM_LORD_KARATHRESS) { }

            enum
            {
                EVENT_CATACLYSMIC_BOLT      = 1,
                EVENT_ENRAGE                = 2,
                EVENT_SEAR_NOVA             = 3,

                SPELL_CATACLYSMIC_BOLT      = 38441,
                SPELL_ENRAGE                = 27680,
                SPELL_SEAR_NOVA             = 38445,
                SPELL_POWER_OF_SHARKKIS     = 38455,
                SPELL_POWER_OF_TIDALVESS    = 38452,
                SPELL_POWER_OF_CARIBDIS     = 38451,
                SPELL_BLESSING_OF_THE_TIDES = 38449,

                SAY_AGGRO                   = 0,
                SAY_GAIN_BLESSING           = 1,
                SAY_GAIN_ABILITY1           = 2,
                SAY_GAIN_ABILITY2           = 3,
                SAY_GAIN_ABILITY3           = 4,
                SAY_SLAY                    = 5,
                SAY_DEATH                   = 6,

                NPC_FATHOM_GUARD_CARIBDIS   = 21964,
                NPC_FATHOM_GUARD_TIDALVESS  = 21965,
                NPC_FATHOM_GUARD_SHARKKIS   = 21966,
            };

            GuidVector guardGUID;
            bool blessingOfTides;

            void InitializeAI()
            {
                Reset();
                JustReachedHome();
            }

            void Reset() override
            {
                _Reset();
                blessingOfTides = false;
                DespawnCreatureContainer(guardGUID);
            }

            void JustReachedHome() override
            {
                static const uint32 guardEntry[3]=
                {
                    NPC_FATHOM_GUARD_CARIBDIS,
                    NPC_FATHOM_GUARD_TIDALVESS,
                    NPC_FATHOM_GUARD_SHARKKIS,
                };

                guardGUID.resize(3);

                for (uint8 i = 0; i < 3; ++i)
                    if (Creature* guard = me->SummonCreature(guardEntry[i], GuardSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 20000))
                        guardGUID[i] = guard->GetGUID();
            }

            void JustSummoned(Creature* summoned) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_FATHOM_GUARD_CARIBDIS:
                    case NPC_FATHOM_GUARD_TIDALVESS:
                    case NPC_FATHOM_GUARD_SHARKKIS:
                        return;
                }

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*who*/) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_FATHOM_GUARD_CARIBDIS:
                        Talk(SAY_GAIN_ABILITY3);
                        DoCast(me, SPELL_POWER_OF_CARIBDIS);
                        break;
                    case NPC_FATHOM_GUARD_TIDALVESS:
                        Talk(SAY_GAIN_ABILITY2);
                        DoCast(me, SPELL_POWER_OF_TIDALVESS);
                        break;
                    case NPC_FATHOM_GUARD_SHARKKIS:
                        Talk(SAY_GAIN_ABILITY1);
                        DoCast(me, SPELL_POWER_OF_SHARKKIS);
                        break;
                }
            }

            void SetGUID(ObjectGuid guid, int32 type)
            {
                if (type == TYPE_ATTACKER)
                {
                    if (me->IsInCombat())
                        return;

                    me->SetInCombatWithZone();

                    if (Unit* target = ObjectAccessor::GetUnit(*me, guid))
                    {
                        for (auto guid : summons)
                        {
                            if (Creature* minion = ObjectAccessor::GetCreature(*me, guid))
                            {
                                minion->CombatStart(target);
                                minion->AddThreat(target, 0.f);
                            }
                        }
                    }
                }
            }

            void EnterCombat(Unit* who) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_CATACLYSMIC_BOLT, 10000);
                events.ScheduleEvent(EVENT_SEAR_NOVA, urand(20000, 40000));
                events.ScheduleEvent(EVENT_ENRAGE, 600000);
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_SLAY);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                DespawnCreatureContainer(guardGUID);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (!blessingOfTides && HealthBelowPct(75))
                {
                    blessingOfTides = true;
                    bool guardAlive = false;

                    for (uint8 i = 0; i < 3; ++i)
                    {
                        if (Creature* guard = ObjectAccessor::GetCreature(*me, guardGUID[i]))
                        {
                            if (guard->IsAlive())
                            {
                                guardAlive = true;
                                guard->CastSpell(me, SPELL_BLESSING_OF_THE_TIDES, false);
                            }
                        }
                    }

                    if (guardAlive)
                        Talk(SAY_GAIN_BLESSING);
                }

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CATACLYSMIC_BOLT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, CataclysmicBoltSelector(me)))
                                    DoCast(target, SPELL_CATACLYSMIC_BOLT);

                                events.ScheduleEvent(EVENT_CATACLYSMIC_BOLT, 10000);
                            }
                            break;
                        case EVENT_SEAR_NOVA:
                            DoCastVictim(SPELL_SEAR_NOVA);
                            events.ScheduleEvent(EVENT_SEAR_NOVA, urand(20000, 40000));
                            break;
                        case EVENT_ENRAGE:
                            DoCast(me, SPELL_ENRAGE);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
    };
};

class boss_fathomguard_sharkkis : public CreatureScript
{
    public:
        boss_fathomguard_sharkkis() : CreatureScript("boss_fathomguard_sharkkis") { }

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
                EVENT_SUMMON_PET                = 1,
                EVENT_HURL_TRIDENT              = 2,
                EVENT_THE_BEAST_WITHIN          = 3,
                EVENT_MULTISHOT                 = 4,

                SPELL_HURL_TRIDENT              = 38374,
                SPELL_MULTISHOT                 = 38366,
                SPELL_SUMMON_FATHOM_LURKER      = 38433,
                SPELL_SUMMON_FATHOM_SPOREBAT    = 38431,
                SPELL_THE_BEAST_WITHIN          = 38373,

                NPC_FATHOM_SPOREBAT             = 22120,
                NPC_FATHOM_LURKER               = 22119,
            };

            EventMap events;
            ObjectGuid petGUID;

            void Reset() override
            {
                events.Reset();
                DespawnCreature(petGUID);
            }

            void EnterCombat(Unit* who) override
            {
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->SetGUID(who->GetGUID(), TYPE_ATTACKER);

                events.ScheduleEvent(EVENT_SUMMON_PET, 10000);
                events.ScheduleEvent(EVENT_MULTISHOT, 15000);
                events.ScheduleEvent(EVENT_HURL_TRIDENT, 20000);
                events.ScheduleEvent(EVENT_THE_BEAST_WITHIN, 30000);
            }

            void JustSummoned(Creature* summoned) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_FATHOM_LURKER:
                    case NPC_FATHOM_SPOREBAT:
                        petGUID = summoned->GetGUID();
                        break;
                }

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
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
                        case EVENT_SUMMON_PET:
                            DoCast(RAND(SPELL_SUMMON_FATHOM_LURKER, SPELL_SUMMON_FATHOM_SPOREBAT));
                            break;
                        case EVENT_HURL_TRIDENT:
                            DoCastVictim(SPELL_HURL_TRIDENT);
                            events.ScheduleEvent(EVENT_HURL_TRIDENT, 20000);
                            break;
                        case EVENT_THE_BEAST_WITHIN:
                            DoCast(SPELL_THE_BEAST_WITHIN);
                            events.ScheduleEvent(EVENT_THE_BEAST_WITHIN, 30000);
                            break;
                        case EVENT_MULTISHOT:
                            DoCastVictim(SPELL_MULTISHOT);
                            events.ScheduleEvent(EVENT_MULTISHOT, 15000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_fathomguard_tidalvess : public CreatureScript
{
    public:
        boss_fathomguard_tidalvess() : CreatureScript("boss_fathomguard_tidalvess") { }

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
                EVENT_FROST_SHOCK               = 1,
                EVENT_SPITFIRE_TOTEM            = 2,
                EVENT_POISON_CLEANSING_TOTEM    = 3,
                EVENT_EARTHBIND_TOTEM           = 4,

                SPELL_FROST_SHOCK               = 38234,
                SPELL_SPITFIRE_TOTEM            = 38236,
                SPELL_POISON_CLEANSING_TOTEM    = 38306,
                SPELL_EARTHBIND_TOTEM           = 38304,
                SPELL_WINDFURY_WEAPON           = 38184,
            };

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* who) override
            {
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->SetGUID(who->GetGUID(), TYPE_ATTACKER);

                DoCast(me, SPELL_WINDFURY_WEAPON);
                events.ScheduleEvent(EVENT_FROST_SHOCK, 5000);
                events.ScheduleEvent(EVENT_POISON_CLEANSING_TOTEM, 30000);
                events.ScheduleEvent(EVENT_EARTHBIND_TOTEM, 45000);
                events.ScheduleEvent(EVENT_SPITFIRE_TOTEM, 60000);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FROST_SHOCK:
                            DoCastVictim(SPELL_FROST_SHOCK);
                            events.ScheduleEvent(EVENT_FROST_SHOCK, urand(7000, 14000));
                            break;
                        case EVENT_POISON_CLEANSING_TOTEM:
                            DoCast(me, SPELL_POISON_CLEANSING_TOTEM);
                            events.ScheduleEvent(EVENT_POISON_CLEANSING_TOTEM, 30000);
                            break;
                        case EVENT_EARTHBIND_TOTEM:
                            DoCast(me, SPELL_EARTHBIND_TOTEM);
                            events.ScheduleEvent(EVENT_EARTHBIND_TOTEM, 45000);
                            break;
                        case EVENT_SPITFIRE_TOTEM:
                            DoCast(me, SPELL_SPITFIRE_TOTEM);
                            events.ScheduleEvent(EVENT_SPITFIRE_TOTEM, 60000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_fathomguard_caribdis : public CreatureScript
{
    public:
        boss_fathomguard_caribdis() : CreatureScript("boss_fathomguard_caribdis") { }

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
                EVENT_WATER_BOLT_VOLLEY = 1,
                EVENT_TIDAL_SURGE       = 2,
                EVENT_HEAL              = 3,
                EVENT_CYCLONE           = 4,

                SPELL_WATER_BOLT_VOLLEY = 38335,
                SPELL_TIDAL_SURGE       = 38358,
                SPELL_HEAL              = 38330,
                SPELL_SUMMON_CYCLONE    = 38337,

                NPC_CYCLONE             = 22104,
            };

            EventMap events;
            ObjectGuid cycloneGUID;

            void Reset() override
            {
                events.Reset();
                DespawnCreature(cycloneGUID);
            }

            void JustSummoned(Creature* summoned) override
            {
                if (summoned->GetEntry() == NPC_CYCLONE)
                {
                    summoned->CastSpell(summoned, 38497, false);
                    summoned->CastSpell(summoned, 38464, false);
                    summoned->CastSpell(summoned, 38516, false);
                    summoned->GetMotionMaster()->MoveRandom(20.f);
                }
            }

            void EnterCombat(Unit* who) override
            {
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->SetGUID(who->GetGUID(), TYPE_ATTACKER);

                events.ScheduleEvent(EVENT_TIDAL_SURGE, urand(15000, 20000));
                events.ScheduleEvent(EVENT_CYCLONE, urand(30000, 40000));
                events.ScheduleEvent(EVENT_WATER_BOLT_VOLLEY, 35000);
                events.ScheduleEvent(EVENT_HEAL, 55000);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
                DespawnCreature(cycloneGUID);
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
                        case EVENT_TIDAL_SURGE:
                            DoCast(SPELL_TIDAL_SURGE);
                            events.ScheduleEvent(EVENT_TIDAL_SURGE, urand(15000, 20000));
                            break;
                        case EVENT_CYCLONE:
                            DoCast(SPELL_SUMMON_CYCLONE);
                            events.ScheduleEvent(EVENT_CYCLONE, urand(30000, 40000));
                            break;
                        case EVENT_WATER_BOLT_VOLLEY:
                            DoCast(SPELL_WATER_BOLT_VOLLEY);
                            events.ScheduleEvent(EVENT_WATER_BOLT_VOLLEY, 30000);
                            break;
                        case EVENT_HEAL:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f))
                                    DoCast(target, SPELL_HEAL);

                                events.ScheduleEvent(EVENT_HEAL, 55000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_karathress_tidal_surge : public SpellScriptLoader
{
    public:
        spell_karathress_tidal_surge() : SpellScriptLoader("spell_karathress_tidal_surge") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_TIDAL_SURGE = 38353,
            };

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, SPELL_TIDAL_SURGE, false);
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

void AddSC_boss_fathomlord_karathress()
{
    new boss_fathomlord_karathress();
    new boss_fathomguard_sharkkis();
    new boss_fathomguard_tidalvess();
    new boss_fathomguard_caribdis();

    new spell_karathress_tidal_surge();
}

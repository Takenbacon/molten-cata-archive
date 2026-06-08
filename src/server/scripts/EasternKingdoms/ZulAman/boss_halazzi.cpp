/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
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
#include "zulaman.h"

enum
{
    // Halazzi <Lynx Avatar>
    EVENT_WATER_TOTEM               = 1,
    EVENT_ENRAGE                    = 2,
    EVENT_HALAZZI_TRANSFORM         = 3,
    EVENT_EARTH_SHOCK               = 4,
    EVENT_FLAME_SHOCK               = 5,
    EVENT_LIGHTNING_TOTEM           = 6,
    EVENT_ENRAGE_LAST               = 7,
    EVENT_CHECK_ROOM_POSITION       = 8,
    // Spirit of the Lynx
    EVENT_SPIRIT_VISUAL             = 1,
    EVENT_LYNX_FLURRY               = 2,
    EVENT_SHRED_ARMOR               = 3,
    EVENT_FIXATE_TARGETING          = 4,
    // Lightning Totem
    EVENT_LIGHTNING                 = 1,

    HALAZZI_YELL_START              = 0,
    HALAZZI_YELL_BERS               = 1,
    HALAZZI_YELL_TO_LYNX            = 2,
    HALAZZI_YELL_TO_TROLL           = 3,
    HALAZZI_YELL_DIED               = 4,
    HALAZZI_YELL_KILL_PLAYER        = 5,

    ACTION_LYNX_SLAIN               = 1,
};

const float RoomCenter[2] = { 370.619f, 1117.75f };

class boss_halazzi : public CreatureScript
{
    public:
        boss_halazzi() : CreatureScript("boss_halazzi") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_HALAZZI_EVENT) { }

            ObjectGuid LynxGUID;
            uint32 CurrHealth;
            uint8 NextHpPct;
            uint8 eventHealthPct;

            void InitializeAI()
            {
                LynxGUID.Clear();
                Reset();
            }

            void Reset()
            {
                _Reset();
                eventHealthPct = 60;
                me->UpdateEntry(me->GetOriginalEntry());

                if (instance->GetData(DATA_CAN_FIGHT) != DONE)
                {
                    me->SetReactState(REACT_PASSIVE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                }

                if (Creature* lynx = ObjectAccessor::GetCreature(*me, LynxGUID))
                {
                    LynxGUID.Clear();
                    lynx->DespawnOrUnsummon();
                }
            }

            void LynxPhase()
            {
                Talk(HALAZZI_YELL_TO_LYNX);
                eventHealthPct = 20;
                CurrHealth = me->GetHealth();
                me->CastSpell(me, 97484, false);
                events.Reset();
                events.ScheduleEvent(EVENT_CHECK_ROOM_POSITION, 1000);
                events.ScheduleEvent(EVENT_HALAZZI_TRANSFORM, 2000);
            }

            void TrollPhase()
            {
                Talk(HALAZZI_YELL_TO_TROLL);
                eventHealthPct = NextHpPct;
                me->CastSpell(me, 43145, false);
                me->UpdateEntry(me->GetOriginalEntry());
                me->SetInCombatWithZone();
                me->SetHealth(CurrHealth);
                events.Reset();
                events.ScheduleEvent(EVENT_CHECK_ROOM_POSITION, 1000);
                events.ScheduleEvent(EVENT_WATER_TOTEM, urand(4000, 12000));
                events.ScheduleEvent(EVENT_ENRAGE, urand(5000, 15000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_LYNX_SLAIN)
                    TrollPhase();
            }

            void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealthPct() < eventHealthPct)
                {
                    switch(eventHealthPct)
                    {
                        case 20:
                            {
                                if (Creature* lynx = ObjectAccessor::GetCreature(*me, LynxGUID))
                                {
                                    LynxGUID.Clear();
                                    lynx->DespawnOrUnsummon();
                                }

                                TrollPhase();
                            }
                            return;
                        case 25:
                            eventHealthPct = 0;
                            me->LowerPlayerDamageReq(me->GetMaxHealth() * 0.4f);
                            me->CastSpell(me, 43271, false);
                            events.CancelEvent(EVENT_ENRAGE);
                            events.ScheduleEvent(EVENT_LIGHTNING_TOTEM, urand(4000, 12000));
                            events.ScheduleEvent(EVENT_ENRAGE_LAST, 1000);
                            return;
                        case 30:
                            NextHpPct = 25;
                            LynxPhase();
                            return;
                        case 60:
                            NextHpPct = 30;
                            LynxPhase();
                            return;
                    }
                }
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 52755:
                        summoned->SetReactState(REACT_PASSIVE);
                        summoned->CastSpell(summoned, 97502, false);
                        break;
                    case 24143:
                        LynxGUID = summoned->GetGUID();
                        break;
                }

                summoned->SetInCombatWithZone();
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(HALAZZI_YELL_START);
                events.ScheduleEvent(EVENT_WATER_TOTEM, urand(4000, 12000));
                events.ScheduleEvent(EVENT_ENRAGE, urand(5000, 15000));
                events.ScheduleEvent(EVENT_CHECK_ROOM_POSITION, 1000);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(HALAZZI_YELL_KILL_PLAYER);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(HALAZZI_YELL_DIED);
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
                        case EVENT_HALAZZI_TRANSFORM:
                            me->CastSpell((Unit*)NULL, 43143, false);
                            float currHealthPct;
                            currHealthPct = me->GetHealthPct() * 0.01f;
                            me->UpdateEntry(24144);
                            me->SetInCombatWithZone();
                            me->SetHealth(me->GetMaxHealth() * currHealthPct);
                            events.ScheduleEvent(EVENT_LIGHTNING_TOTEM, urand(4000, 12000));
                            events.ScheduleEvent(EVENT_EARTH_SHOCK, urand(3000, 7000));
                            events.ScheduleEvent(EVENT_FLAME_SHOCK, urand(3000, 7000));
                            break;
                        case EVENT_LIGHTNING_TOTEM:
                            me->CastSpell(me, 97492, false);
                            events.ScheduleEvent(EVENT_LIGHTNING_TOTEM, urand(10000, 20000));
                            break;
                        case EVENT_EARTH_SHOCK:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f, true))
                                    me->CastSpell(target, 97491, false);

                                events.ScheduleEvent(EVENT_EARTH_SHOCK, urand(3000, 7000));
                            }
                            break;
                        case EVENT_FLAME_SHOCK:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f, true))
                                    me->CastSpell(target, 97490, false);

                                events.ScheduleEvent(EVENT_FLAME_SHOCK, urand(3000, 7000));
                            }
                            break;
                        case EVENT_WATER_TOTEM:
                            me->CastSpell(me, 97500, false);
                            events.ScheduleEvent(EVENT_WATER_TOTEM, urand(10000, 20000));
                            break;
                        case EVENT_ENRAGE:
                            Talk(HALAZZI_YELL_BERS);
                            me->CastSpell(me, 43139, false);
                            events.ScheduleEvent(EVENT_ENRAGE, urand(10000, 20000));
                            break;
                        case EVENT_ENRAGE_LAST:
                            me->CastSpell(me, 43139, false);
                            events.ScheduleEvent(EVENT_ENRAGE_LAST, 5000);
                            break;
                        case EVENT_CHECK_ROOM_POSITION:
                            {
                                if (me->GetExactDist2dSq(RoomCenter[0], RoomCenter[1]) > 2500.0f)
                                {
                                    ScriptedAI::EnterEvadeMode();
                                    return;
                                }

                                events.ScheduleEvent(EVENT_CHECK_ROOM_POSITION, 1000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_halazzi_lynx : public CreatureScript
{
    public:
        boss_halazzi_lynx() : CreatureScript("boss_halazzi_lynx") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealthPct() < 20)
                {
                    if (me->IsSummon())
                    {
                        if (Creature* summoner = me->ToTempSummon()->GetSummonerCreature())
                        {
                            if (summoner->IsAIEnabled())
                                summoner->AI()->DoAction(ACTION_LYNX_SLAIN);

                            me->DespawnOrUnsummon();
                        }
                    }
                }
            }

            void SpellHitTarget(Unit* target, const SpellInfo* spell)
            {
                if (spell->Id == 97486)
                {
                    AttackStop();
                    AttackStart(target);
                    me->getThreatManager().resetAllAggro();
                    me->getThreatManager().addThreat(target, 100.f);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CastSpell((Unit*)NULL, 43615, false);
                events.ScheduleEvent(EVENT_SPIRIT_VISUAL, 1000);
                events.ScheduleEvent(EVENT_FIXATE_TARGETING, 2000);
                events.ScheduleEvent(EVENT_SHRED_ARMOR, urand(3000, 7000));
                events.ScheduleEvent(EVENT_LYNX_FLURRY, urand(5000, 10000));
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
                        case EVENT_SPIRIT_VISUAL:
                            me->CastSpell(me, 42466, false);
                            break;
                        case EVENT_FIXATE_TARGETING:
                            me->CastSpell((Unit*)NULL, 97487, false);
                            events.ScheduleEvent(EVENT_FIXATE_TARGETING, 6000);
                            break;
                        case EVENT_SHRED_ARMOR:
                            me->CastSpell(me->GetVictim(), 43243, false);
                            events.ScheduleEvent(EVENT_SHRED_ARMOR, urand(3000, 7000));
                            break;
                        case EVENT_LYNX_FLURRY:
                            me->CastSpell(me, 97922, false);
                            me->CastSpell(me, 43290, false);
                            events.ScheduleEvent(EVENT_LYNX_FLURRY, urand(10000, 20000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_halazzi_lightning_totem : public CreatureScript
{
    public:
        npc_halazzi_lightning_totem() : CreatureScript("npc_halazzi_lightning_totem") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void InitializeAI()
            {
                events.ScheduleEvent(EVENT_LIGHTNING, 1000);
                me->SetReactState(REACT_PASSIVE);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_LIGHTNING)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f, true))
                        me->CastSpell(target, 97494, false);

                    events.ScheduleEvent(EVENT_LIGHTNING, urand(3000, 5000));
                }
            }
        };
};

class spell_lynx_fixate_targeting : public SpellScriptLoader
{
    public:
        spell_lynx_fixate_targeting() : SpellScriptLoader("spell_lynx_fixate_targeting") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void Fixate(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::Fixate, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_halazzi()
{
    new boss_halazzi();
    new boss_halazzi_lynx();
    new npc_halazzi_lightning_totem();

    new spell_lynx_fixate_targeting();
}

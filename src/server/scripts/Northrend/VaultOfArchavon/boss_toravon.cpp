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

#include "ScriptedCreature.h"
#include "vault_of_archavon.h"

enum Spells
{
    // Toravon
    SPELL_FREEZING_GROUND   = 72090,    // don't know cd... using 20 secs.
    SPELL_FROZEN_ORB        = 72091,
    SPELL_WHITEOUT          = 72034,    // Every 38 sec. cast. (after SPELL_FROZEN_ORB)
    SPELL_FROZEN_MALLET     = 71993,

    // Frost Warder
    SPELL_FROST_BLAST       = 72123,    // don't know cd... using 20 secs.
    SPELL_FROZEN_MALLET_2   = 72122,

    // Frozen Orb
    SPELL_FROZEN_ORB_DMG    = 72081,    // priodic dmg aura
    SPELL_FROZEN_ORB_AURA   = 72067,    // make visible

    // Frozen Orb Stalker
    SPELL_FROZEN_ORB_SUMMON = 72094,    // summon orb
};

enum Events
{
    EVENT_FREEZING_GROUND   = 1,
    EVENT_FROZEN_ORB        = 2,
    EVENT_WHITEOUT          = 3,

    EVENT_FROST_BLAST       = 4,
};

enum Creatures
{
    NPC_FROZEN_ORB          = 38456 // 1 in 10 mode and 3 in 25 mode
};

class boss_toravon : public CreatureScript
{
    public:
        boss_toravon() : CreatureScript("boss_toravon") { }

        struct boss_toravonAI : public BossAI
        {
            boss_toravonAI(Creature* creature) : BossAI(creature, DATA_TORAVON) { }

            void EnterCombat(Unit* /*who*/) override
            {
                DoCast(me, SPELL_FROZEN_MALLET);

                events.ScheduleEvent(EVENT_FROZEN_ORB, 11000);
                events.ScheduleEvent(EVENT_WHITEOUT, 13000);
                events.ScheduleEvent(EVENT_FREEZING_GROUND, 15000);

                _EnterCombat();
            }

            void ExecuteEvent(uint32 eventId) override
            {
                switch (eventId)
                {
                    case EVENT_FROZEN_ORB:
                        me->CastCustomSpell(SPELL_FROZEN_ORB, SPELLVALUE_MAX_TARGETS, Is25ManRaid() ? 3 : 1, me);
                        events.ScheduleEvent(EVENT_FROZEN_ORB, 38000);
                        break;
                    case EVENT_WHITEOUT:
                        DoCast(me, SPELL_WHITEOUT);
                        events.ScheduleEvent(EVENT_WHITEOUT, 38000);
                        break;
                    case EVENT_FREEZING_GROUND:
                        DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true), SPELL_FREEZING_GROUND);
                        events.ScheduleEvent(EVENT_FREEZING_GROUND, 20000);
                        break;
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_toravonAI(creature);
        }
};

/*######
##  Mob Frost Warder
######*/
class npc_frost_warder : public CreatureScript
{
    public:
        npc_frost_warder() : CreatureScript("npc_frost_warder") { }

        struct npc_frost_warderAI : public ScriptedAI
        {
            npc_frost_warderAI(Creature* creature) : ScriptedAI(creature) { }

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                DoZoneInCombat();
                DoCast(me, SPELL_FROZEN_MALLET_2);
                events.ScheduleEvent(EVENT_FROST_BLAST, 5000);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (events.ExecuteEvent() == EVENT_FROST_BLAST)
                {
                    DoCastVictim(SPELL_FROST_BLAST);
                    events.ScheduleEvent(EVENT_FROST_BLAST, 20000);
                }

                DoMeleeAttackIfReady();
            }

        private:
            EventMap events;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_frost_warderAI(creature);
        }
};

/*######
##  Mob Frozen Orb
######*/
class npc_frozen_orb : public CreatureScript
{
public:
    npc_frozen_orb() : CreatureScript("npc_frozen_orb") { }

    struct npc_frozen_orbAI : public ScriptedAI
    {
        npc_frozen_orbAI(Creature* creature) : ScriptedAI(creature) 
        {
            me->SetReactState(REACT_PASSIVE);
        }

        void InitializeAI() override
        {
            DoCast(me, SPELL_FROZEN_ORB_AURA, true);
            DoCast(me, SPELL_FROZEN_ORB_DMG, true);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_frozen_orbAI(creature);
    }
};

/*######
##  Mob Frozen Orb Stalker
######*/
class npc_frozen_orb_stalker : public CreatureScript
{
    public:
        npc_frozen_orb_stalker() : CreatureScript("npc_frozen_orb_stalker") { }

        struct npc_frozen_orb_stalkerAI : public ScriptedAI
        {
            npc_frozen_orb_stalkerAI(Creature* creature) : ScriptedAI(creature) { }

            void InitializeAI() override
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                {
                    if (Creature* toravon = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_TORAVON)))
                        toravon->AI()->JustSummoned(me);
                }

                DoCast(SPELL_FROZEN_ORB_SUMMON);
            }

            void JustSummoned(Creature* summoned) override
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                {
                    if (Creature* toravon = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_TORAVON)))
                        toravon->AI()->JustSummoned(summoned);
                }

                if (me->IsSummon())
                {
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        summoned->GetMotionMaster()->MoveFollow(summoner, 0.0f, 0.0f, MOTION_SLOT_ACTIVE, 0, false, 3.0f);
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<npc_frozen_orb_stalkerAI>(creature);
        }
};

class spell_toravon_frozen_orb : public SpellScriptLoader
{
public:
    spell_toravon_frozen_orb() : SpellScriptLoader("spell_toravon_frozen_orb") { }

private:
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void OverrideEffect(SpellEffIndex effIndex)
        {
            PreventHitDefaultEffect(effIndex);
            GetHitUnit()->CastSpell(GetHitUnit(), 72092, true);
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::OverrideEffect, EFFECT_0, SPELL_EFFECT_FORCE_CAST);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

void AddSC_boss_toravon()
{
    new boss_toravon();
    new npc_frost_warder();
    new npc_frozen_orb();
    new npc_frozen_orb_stalker();
    new spell_toravon_frozen_orb();
}

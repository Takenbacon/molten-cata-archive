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
#include "black_temple.h"

enum Texts
{
    EMOTE_NEW_TARGET          = 0,
    EMOTE_PUNCH_GROUND        = 1,
    EMOTE_GROUND_CRACK        = 2
};

enum Spells : uint32
{
    SPELL_MOLTEN_PUNCH        = 40126,
    SPELL_HATEFUL_STRIKE      = 41926,
    SPELL_MOLTEN_FLAME        = 40980,
    SPELL_VOLCANIC_ERUPTION   = 40117,
    SPELL_VOLCANIC_SUMMON     = 40276,
    SPELL_BERSERK             = 45078,
    SPELL_CHARGE              = 41581
};

enum Events
{
    EVENT_BERSERK             = 1,
    EVENT_SWITCH_PHASE,
    EVENT_FLAME,
    EVENT_VOLCANO,
    EVENT_SWITCH_TARGET,
    EVENT_HATEFUL_STRIKE
};

enum Phases
{
    PHASE_STRIKE              = 1,
    PHASE_CHASE
};

enum EventGroups
{
    GCD_CAST                  = 1
};

class MoltenFlameEvent : public BasicEvent
{
public:
    MoltenFlameEvent(Position _pos, Creature* _me) : BasicEvent(), pos(_pos), me(_me) { }

    bool Execute(uint64, uint32) override
    {
        me->CastSpell(pos, SPELL_MOLTEN_PUNCH, true);
        return true;
    }

private:
    Position pos;
    Creature* me;
};

class boss_supremus : public CreatureScript
{
public:
    boss_supremus() : CreatureScript("boss_supremus") { }

    struct boss_supremusAI : public BossAI
    {
        boss_supremusAI(Creature* creature) : BossAI(creature, DATA_SUPREMUS)
        {
            phase = 0;
        }

        void Reset() override
        {
            _Reset();
            phase = 0;
        }

        void EnterCombat(Unit* /*who*/) override
        {
            _EnterCombat();
            ChangePhase();
            events.ScheduleEvent(EVENT_BERSERK, 900000, GCD_CAST);
            events.ScheduleEvent(EVENT_FLAME, 20000, GCD_CAST);
        }

        void DoMoltenPunch()
        {
            if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 0, 65.f, true))
            {
                float m_dist = pTarget->GetExactDist(me);
                float f_angle = pTarget->GetAngle(me);
                Position targetPos = pTarget->GetPosition();
                float x, y;

                uint32 m_time = 100;

                while (m_dist > 0)
                {
                    x = targetPos.GetPositionX() + m_dist * cos(f_angle);
                    y = targetPos.GetPositionY() + m_dist * sin(f_angle);

                    Position pos(x, y, pTarget->GetMap()->GetHeight(x, y, pTarget->GetPositionZ()));
                    Position offset = { frand(-6.f, 6.f), frand(-6.f, 6.f), 0.0f };
                    pos.RelocateOffset(offset);

                    me->m_Events.AddEvent(new MoltenFlameEvent(pos, me), me->m_Events.CalculateTime(m_time), m_time * 752);
                    m_time += 280;
                    m_dist -= 5;
                }
            }
        }

        void ChangePhase()
        {
            if (!phase || phase == PHASE_CHASE)
            {
                phase = PHASE_STRIKE;
                summons.DespawnEntry(23085); // Volcano
                events.ScheduleEvent(EVENT_HATEFUL_STRIKE, 5000, GCD_CAST, PHASE_STRIKE);
                me->SetSpeed(MOVE_RUN, 1.2f);
                me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, false);
                me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, false);
            }
            else
            {
                phase = PHASE_CHASE;
                events.ScheduleEvent(EVENT_VOLCANO, 5000, GCD_CAST, PHASE_CHASE);
                events.ScheduleEvent(EVENT_SWITCH_TARGET, 10000, 0, PHASE_CHASE);
                me->SetSpeed(MOVE_RUN, 0.9f);
                me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
                me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
            }

            DoResetThreat();
            events.SetPhase(phase);
            events.ScheduleEvent(EVENT_SWITCH_PHASE, 60000, GCD_CAST);
        }

        Unit* CalculateHatefulStrikeTarget()
        {
            uint32 health = 0;
            Unit* target = NULL;

            ThreatContainer::StorageType const &threatlist = me->getThreatManager().getThreatList();
            ThreatContainer::StorageType::const_iterator i = threatlist.begin();
            for (i = threatlist.begin(); i != threatlist.end(); ++i)
            {
                Unit* unit = ObjectAccessor::GetUnit(*me, (*i)->getUnitGuid());
                if (unit && me->IsWithinMeleeRange(unit))
                {
                    if (unit->GetHealth() > health)
                    {
                        health = unit->GetHealth();
                        target = unit;
                    }
                }
            }

            return target;
        }

        void JustSummoned(Creature* summoned) override
        {
            summons.Summon(summoned);

            if (summoned->GetEntry() != 23095)  // Molten Flame Dummy
                return;

            summoned->setFaction(me->getFaction());
            summoned->SetReactState(REACT_PASSIVE);
            summoned->SetVisible(false);
            summoned->CastSpell(summoned, SPELL_MOLTEN_FLAME, true);
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_BERSERK:
                    DoCast(me, SPELL_BERSERK, true);
                    break;
                case EVENT_FLAME:
                    DoMoltenPunch();
                    events.DelayEvents(1500, GCD_CAST);
                    events.ScheduleEvent(EVENT_FLAME, 20000, GCD_CAST);
                    break;
                case EVENT_HATEFUL_STRIKE:
                    if (Unit* target = CalculateHatefulStrikeTarget())
                        DoCast(target, SPELL_HATEFUL_STRIKE);
                    events.DelayEvents(1000, GCD_CAST);
                    events.ScheduleEvent(EVENT_HATEFUL_STRIKE, 5000, GCD_CAST, PHASE_STRIKE);
                    break;
                case EVENT_SWITCH_TARGET:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 100.f, true))
                    {
                        DoResetThreat();
                        me->AddThreat(target, 5000000.0f);
                        if (urand(0, 1) && me->IsWithinDist(target, 40.0f))
                            DoCast(target, SPELL_CHARGE);
                        Talk(EMOTE_NEW_TARGET);
                    }
                    events.ScheduleEvent(EVENT_SWITCH_TARGET, 10000, 0, PHASE_CHASE);
                    break;
                case EVENT_VOLCANO:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 300.0f, true))
                    {
                        DoCast(target, SPELL_VOLCANIC_SUMMON);
                        Talk(EMOTE_GROUND_CRACK);
                        events.DelayEvents(1500, GCD_CAST);
                    }
                    events.ScheduleEvent(EVENT_VOLCANO, 10000, GCD_CAST, PHASE_CHASE);
                    return;
                case EVENT_SWITCH_PHASE:
                    ChangePhase();
                    break;
                default:
                    break;
            }
        }

    private:
        uint32 phase;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetBlackTempleAI<boss_supremusAI>(creature);
    }
};

class npc_volcano : public CreatureScript
{
public:
    npc_volcano() : CreatureScript("npc_volcano") { }

    struct npc_volcanoAI : public ScriptedAI
    {
        npc_volcanoAI(Creature* creature) : ScriptedAI(creature)
        {
            wait = 3000;
        }

        void Reset() override
        {
            me->setFaction(14);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            me->AddUnitState(UNIT_STATE_ROOT);
            me->SetReactState(REACT_PASSIVE);
            wait = 3000;
        }

        uint32 wait;

        void MoveInLineOfSight(Unit* /*who*/) override { }

        void UpdateAI(uint32 diff) override
        {
            if (!wait)
                return;

            if (wait <= diff)   //wait 3 secs before casting
            {
                DoCast(me, SPELL_VOLCANIC_ERUPTION);
                wait = 0;
            }
            else
                wait -= diff;
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_volcanoAI(creature);
    }
};

void AddSC_boss_supremus()
{
    new boss_supremus();
    new npc_volcano();
}

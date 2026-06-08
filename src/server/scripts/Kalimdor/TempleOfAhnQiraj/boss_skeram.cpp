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
#include "temple_of_ahnqiraj.h"

enum
{
    SAY_AGGRO                   = 0,
    SAY_SLAY                    = 1,
    SAY_SPLIT                   = 2,
    SAY_DEATH                   = 3,

    SPELL_ARCANE_EXPLOSION      = 26192,
    SPELL_EARTH_SHOCK           = 26194,
    SPELL_TRUE_FULFILLMENT      = 785,
    SPELL_INITIALIZE_IMAGE      = 3730,
    SPELL_SUMMON_IMAGES         = 747,

    EVENT_ARCANE_EXPLOSION      = 1,
    EVENT_FULLFILMENT           = 2,
    EVENT_BLINK                 = 3,
    EVENT_EARTH_SHOCK           = 4,

    ACTION_BLINK                = -1,
};

struct SkeramAI : public ScriptedAI
{
    SkeramAI(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;

    void _Reset()
    {
        events.Reset();
    }

    void Reset() override
    {
        _Reset();
    }

    void DoAction(int32 action)
    {
        if (action == ACTION_BLINK)
        {
            AttackStop();
            me->SetReactState(REACT_PASSIVE);
            events.ScheduleEvent(EVENT_BLINK, 500);
        }
    }

    void _EnterCombat()
    {
        events.ScheduleEvent(EVENT_ARCANE_EXPLOSION, urand(6000, 12000));
        events.ScheduleEvent(EVENT_FULLFILMENT, 15000);
        events.ScheduleEvent(EVENT_EARTH_SHOCK, 2000);
    }

    void EnterCombat(Unit* /*who*/) override
    {
        _EnterCombat();
    }

    void KilledUnit(Unit* /*victim*/) override
    {
        Talk(SAY_SLAY);
    }

    void _JustDied()
    {
        events.Reset();
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        me->DespawnOrUnsummon();
    }

    bool UpdateSkeramAI(uint32 diff)
    {
        if (!UpdateVictim())
            return false;

        events.Update(diff);

        if (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ARCANE_EXPLOSION:
                    DoCastAOE(SPELL_ARCANE_EXPLOSION, true);
                    events.ScheduleEvent(EVENT_ARCANE_EXPLOSION, urand(8000, 18000));
                    break;
                case EVENT_FULLFILMENT:
                    {
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                            DoCast(target, SPELL_TRUE_FULFILLMENT, true);

                        events.ScheduleEvent(EVENT_FULLFILMENT, urand(20000, 30000));
                    }
                    break;
                case EVENT_EARTH_SHOCK:
                    DoCastVictim(SPELL_EARTH_SHOCK);
                    events.ScheduleEvent(EVENT_EARTH_SHOCK, 2000);
                    break;
                case EVENT_BLINK:
                    me->SetReactState(REACT_AGGRESSIVE);
                    break;
            }
        }

        if (me->IsWithinMeleeRange(me->GetVictim()))
        {
            events.RescheduleEvent(EVENT_EARTH_SHOCK, 2000);
            DoMeleeAttackIfReady();
        }

        return true;
    }

    void UpdateAI(uint32 diff) override
    {
        UpdateSkeramAI(diff);
    }
};

class boss_skeram_basic : public CreatureScript
{
    public:
        boss_skeram_basic() : CreatureScript("boss_skeram_basic") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new SkeramAI(creature);
        }
};

class boss_skeram_main : public CreatureScript
{
    public:
        boss_skeram_main() : CreatureScript("boss_skeram_main") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public SkeramAI
        {
            creature_script_impl(Creature* creature)
                : SkeramAI(creature)
                , instance(creature->GetInstanceScript())
                , summons(creature)
            { }

            InstanceScript* instance;
            SummonList summons;
            float splitHealthPct;

            void InitializeAI()
            {
                ASSERT(instance);
                Reset();
            }

            void Reset() override
            {
                _Reset();
                summons.DespawnAll();
                splitHealthPct = 75.0f;
                instance->SetBossState(DATA_SKERAM, NOT_STARTED);
            }

            void JustSummoned(Creature* summoned) override
            {
                if (summoned->GetEntry() == 15263)
                {
                    summoned->SetHealth(me->GetHealth());
                    summons.Summon(summoned);
                    summoned->SetInCombatWithZone();
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                instance->SetBossState(DATA_SKERAM, IN_PROGRESS);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                summons.DespawnAll();
                instance->SetBossState(DATA_SKERAM, DONE);
            }

            void UpdateAI(uint32 diff) override
            {
                if (UpdateSkeramAI(diff))
                {
                    if (me->GetHealthPct() < splitHealthPct)
                    {
                        Talk(SAY_SPLIT);
                        summons.DespawnAll();
                        splitHealthPct -= 25.0f;
                        DoCast(me, SPELL_SUMMON_IMAGES);

                        auto const & players = me->GetMap()->GetPlayers();

                        for (auto itr = players.begin(); itr != players.end(); ++itr)
                        {
                            if (Player* player = itr->GetSource())
                            {
                                player->AttackStop();
                                player->SetSelection(ObjectGuid::Empty);
                            }
                        }

                        me->getThreatManager().resetAllAggro();
                        me->DestroyForNearbyPlayers();
                        me->UpdateObjectVisibility();
                        me->ClearRaidTargetIcons();
                        DoAction(ACTION_BLINK);

                        uint8 index = 0;
                        uint32 BlinkSpellEntry[3] = { 4801, 8195, 20449 };

                        std::random_shuffle(BlinkSpellEntry, BlinkSpellEntry + 3);
                        DoCast(BlinkSpellEntry[index]);

                        for (auto guid : summons)
                        {
                            if (Creature* summoned = ObjectAccessor::GetCreature(*me, guid))
                            {
                                if (summoned->IsAIEnabled())
                                    summoned->AI()->DoAction(ACTION_BLINK);

                                ++index;
                                summoned->CastSpell(summoned, BlinkSpellEntry[index], false);
                            }
                        }
                    }
                }
            }
        };
};

void AddSC_boss_skeram()
{
    new boss_skeram_basic();
    new boss_skeram_main();
}

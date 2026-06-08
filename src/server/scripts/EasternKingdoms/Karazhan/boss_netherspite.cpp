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
#include "karazhan.h"

const Position PortalSP[3] =
{
    { -11139.78f, -1681.278f, 278.3217f, 1.396263f }, // Left side
    { -11195.14f, -1616.375f, 278.3217f, 6.230825f }, // Right side
    { -11108.13f, -1602.839f, 280.0323f, 3.717551f }, // Back side
};

const uint32 PortalEntry[3] =
{
    17369,
    17367,
    17368,
};

const uint32 PortalBeamVisual[3] = 
{
    30465,
    30464,
    30463,
};

const uint32 PortalBuffPlayer[3] = 
{
    30421,
    30422,
    30423,
};

const uint32 PortalBuffBoss[3] =
{
    30466,
    30467,
    30468,
};

const uint32 PortalDebuffPlayer[3] =
{
    38637,
    38638,
    38639,
};

class boss_netherspite : public CreatureScript
{
    public:
        boss_netherspite() : CreatureScript("boss_netherspite") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_NETHERSPITE) { }

            enum
            {
                EVENT_NORMAL_PHASE      = 1,
                EVENT_BANISH_PHASE      = 2,
                EVENT_VOID_ZONE         = 3,
                EVENT_NETHER_BREATH     = 4,
                EVENT_EMPOWERMENT       = 5,
                EVENT_UPDATE_PORTALS    = 6,

                SPELL_NETHERBURN_AURA   = 30522,
                SPELL_VOIDZONE          = 37063,
                SPELL_NETHER_INFUSION   = 38688,
                SPELL_NETHERBREATH      = 38523,
                SPELL_BANISH_VISUAL     = 39833,
                SPELL_BANISH_ROOT       = 42716,
                SPELL_EMPOWERMENT       = 38549,
                SPELL_NETHERSPITE_ROAR  = 38684,

                ACTION_NETHER_INFUSION  = 1,

                EMOTE_PHASE_PORTAL      = 0,
                EMOTE_PHASE_BANISH      = 1,

                RED_PORTAL              = 0, // Perseverence
                GREEN_PORTAL            = 1, // Serenity
                BLUE_PORTAL             = 2 // Dominance
            };

            ObjectGuid portalGUID[3];
            ObjectGuid portalTargetGUID[3];

            void Reset() override
            {
                _Reset();
                DestroyPortals();
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            }

            void JustSummoned(Creature* summoned) override
            {
                switch (summoned->GetEntry())
                {
                    case 17369:
                    case 17367:
                    case 17368:
                        return;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_NETHER_INFUSION)
                {
                    DoCast(me, SPELL_NETHER_INFUSION);
                    DoCast(me, SPELL_NETHERSPITE_ROAR);
                }
            }

            void SummonPortals()
            {
                uint8 index[] = { 0, 1, 2 };
                std::random_shuffle(index, index + 3);

                for (int i = 0; i < 3; ++i)
                    if (Creature* portal = me->SummonCreature(PortalEntry[i], PortalSP[index[i]], TEMPSUMMON_TIMED_DESPAWN, 60000))
                        portalGUID[i] = portal->GetGUID();
            }

            void DestroyPortals()
            {
                for (int i = 0; i < 3; ++i)
                {
                    if (Creature* portal = ObjectAccessor::GetCreature(*me, portalGUID[i]))
                        DespawnCreature(portalGUID[i]);

                    portalTargetGUID[i].Clear();
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                SummonPortals();
                events.ScheduleEvent(EVENT_UPDATE_PORTALS, 10000);
                events.ScheduleEvent(EVENT_EMPOWERMENT, 10000);
                events.ScheduleEvent(EVENT_VOID_ZONE, 15000);
                events.ScheduleEvent(EVENT_BANISH_PHASE, 60000);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_NETHER_INFUSION), me->m_Events.CalculateTime(540000), true, DEFAULT_BASIC_EVENT_ID);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                DestroyPortals();
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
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
                        case EVENT_NORMAL_PHASE:
                            SummonPortals();
                            Talk(EMOTE_PHASE_PORTAL);
                            me->RemoveAurasDueToSpell(SPELL_BANISH_ROOT);
                            me->RemoveAurasDueToSpell(SPELL_BANISH_VISUAL);
                            events.Reset();
                            events.ScheduleEvent(EVENT_UPDATE_PORTALS, 10000);
                            events.ScheduleEvent(EVENT_EMPOWERMENT, 10000);
                            events.ScheduleEvent(EVENT_VOID_ZONE, 15000);
                            events.ScheduleEvent(EVENT_BANISH_PHASE, 60000);
                            break;
                        case EVENT_BANISH_PHASE:
                            {
                                DestroyPortals();
                                Talk(EMOTE_PHASE_BANISH);
                                me->RemoveAurasDueToSpell(SPELL_EMPOWERMENT);
                                me->RemoveAurasDueToSpell(SPELL_NETHERBURN_AURA);
                                DoCast(me, SPELL_BANISH_VISUAL, true);
                                DoCast(me, SPELL_BANISH_ROOT, true);
                                events.Reset();
                                events.ScheduleEvent(EVENT_NETHER_BREATH, 3000);
                                events.ScheduleEvent(EVENT_NORMAL_PHASE, 60000);

                                for (uint8 i = 0; i < 3; ++i)
                                    me->RemoveAurasDueToSpell(PortalBuffBoss[i]);
                            }
                            break;
                        case EVENT_VOID_ZONE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 45, true))
                                    DoCast(target, SPELL_VOIDZONE, true);

                                events.ScheduleEvent(EVENT_VOID_ZONE, 15000);
                            }
                            break;
                        case EVENT_EMPOWERMENT:
                            DoCast(me, SPELL_EMPOWERMENT);
                            DoCast(me, SPELL_NETHERBURN_AURA);
                            break;
                        case EVENT_UPDATE_PORTALS:
                            {
                                for (int j = 0; j < 3; ++j) // j = color
                                {
                                    if (Creature* portal = ObjectAccessor::GetCreature(*me, portalGUID[j]))
                                    {
                                        // the one who's been cast upon before
                                        Unit* current = ObjectAccessor::GetUnit(*portal, portalTargetGUID[j]);
                                        // temporary store for the best suitable beam reciever
                                        Unit* target = me;

                                        if (Map* map = me->GetMap())
                                        {
                                            auto const& players = map->GetPlayers();

                                            // get the best suitable target
                                            for (auto itr = players.begin(); itr != players.end(); ++itr)
                                            {
                                                Player* player = itr->GetSource();

                                                if (player && player->IsAlive() // alive
                                                    && (!target || target->GetDistance2d(portal)>player->GetDistance2d(portal)) // closer than current best
                                                    && !player->HasAura(PortalDebuffPlayer[j]) // not exhausted
                                                    && !player->HasAura(PortalBuffPlayer[(j + 1) % 3]) // not on another beam
                                                    && !player->HasAura(PortalBuffPlayer[(j + 2) % 3])
                                                    && player->IsInBetween(me, portal, 2.f)) // on the beam
                                                    target = player;
                                            }
                                        }

                                        // buff the target
                                        if (target->GetTypeId() == TYPEID_PLAYER)
                                            target->CastSpell(target, PortalBuffPlayer[j], true);
                                        else
                                            target->CastSpell(target, PortalBuffBoss[j], true);

                                        // cast visual beam on the chosen target if switched
                                        if (!current || target != current)
                                        {
                                            if (current)
                                                current->RemoveAura(PortalBeamVisual[j]);

                                            portalTargetGUID[j] = target->GetGUID();
                                            portal->CastSpell(target, PortalBeamVisual[j], false);
                                        }

                                        // aggro target if Red Beam
                                        if (j == RED_PORTAL && me->GetVictim() != target && target->GetTypeId() == TYPEID_PLAYER)
                                        {
                                            me->AddThreat(target, 100000.0f + DoGetThreat(me->GetVictim()));
                                            AttackStart(target);
                                        }
                                    }
                                }

                                events.ScheduleEvent(EVENT_UPDATE_PORTALS, 1000);
                            }
                            break;
                        case EVENT_NETHER_BREATH:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40, true))
                                    DoCast(target, SPELL_NETHERBREATH);

                                events.ScheduleEvent(EVENT_UPDATE_PORTALS, urand(5000, 7000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

void AddSC_boss_netherspite()
{
    new boss_netherspite();
}

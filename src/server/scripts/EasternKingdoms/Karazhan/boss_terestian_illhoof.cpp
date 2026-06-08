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

class boss_terestian_illhoof : public CreatureScript
{
    public:
        boss_terestian_illhoof() : CreatureScript("boss_terestian_illhoof") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_TERESTIAN) { }

            enum
            {
                EVENT_SUMMON_PORTAL_1       = 1,
                EVENT_SUMMON_PORTAL_2       = 2,
                EVENT_SUMMON_FIENDISH_IMP   = 3,
                EVENT_SACRIFICE             = 4,
                EVENT_SHADOWBOLT            = 5,
                EVENT_BERSERK               = 6,
                EVENT_RESPAWN_KILREK        = 7,
                EVENT_RESET_ANTISPAM        = 8,

                SAY_SLAY                    = 0,
                SAY_DEATH                   = 1,
                SAY_AGGRO                   = 2,
                SAY_SACRIFICE               = 3,
                SAY_SUMMON                  = 4,

                SPELL_SUMMON_DEMONCHAINS    = 30120,    // Summons demonic chains that maintain the ritual of sacrifice.
                SPELL_DEMON_CHAINS          = 30206,    // Instant - Visual Effect
                SPELL_ENRAGE                = 23537,    // Increases the caster's attack speed by 50% and the Physical damage it deals by 219 to 281 for 10 min.
                SPELL_SHADOW_BOLT           = 30055,    // Hurls a bolt of dark magic at an enemy, inflicting Shadow damage.
                SPELL_SACRIFICE             = 30115,    // Teleports and adds the debuff
                SPELL_BERSERK               = 32965,    // Increases attack speed by 75%. Periodically casts Shadow Bolt Volley.
                SPELL_SUMMON_FIENDISIMP     = 30184,    // Summons a Fiendish Imp.
                SPELL_SUMMON_IMP            = 30066,    // Summons Kil'rek
                SPELL_FIENDISH_PORTAL       = 30171,    // Opens portal and summons Fiendish Portal, 2 sec cast
                SPELL_FIENDISH_PORTAL_1     = 30179,    // Opens portal and summons Fiendish Portal, instant cast
                SPELL_BROKEN_PACT           = 30065,    // All damage taken increased by 25%.

                NPC_DEMONCHAINS             = 17248,
                NPC_FIENDISHIMP             = 17267,
                NPC_PORTAL                  = 17265,
                NPC_KILREK                  = 17229,
            };

            GuidVector portals;
            ObjectGuid sacrificeTargetGUID;
            bool slayAntiSpam;

            void InitializeAI()
            {
                Reset();
                JustReachedHome();
            }

            void Reset() override
            {
                _Reset();
                slayAntiSpam = false;
                sacrificeTargetGUID.Clear();
                DespawnCreatureContainer(portals);
            }

            void JustReachedHome() override
            {
                DoCast(SPELL_SUMMON_IMP);
            }

            void JustSummoned(Creature* summoned) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_PORTAL:
                        portals.push_back(summoned->GetGUID());
                        return;
                    case NPC_FIENDISHIMP:
                        summoned->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_FIRE, true);
                        break;
                    case NPC_DEMONCHAINS:
                        summoned->SetReactState(REACT_PASSIVE);
                        break;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_DEMONCHAINS:
                        {
                            if (Unit* target = ObjectAccessor::GetUnit(*me, sacrificeTargetGUID))
                                target->RemoveAurasDueToSpell(SPELL_SACRIFICE);

                            sacrificeTargetGUID.Clear();
                        }
                        break;
                    case NPC_KILREK:
                        summoned->CastSpell(me, SPELL_BROKEN_PACT, true);
                        summoned->DespawnOrUnsummon(30000);
                        events.ScheduleEvent(EVENT_RESPAWN_KILREK, 45000);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_SHADOWBOLT, 5000);
                events.ScheduleEvent(EVENT_SUMMON_PORTAL_1, 10000);
                events.ScheduleEvent(EVENT_SACRIFICE, 30000);
                events.ScheduleEvent(EVENT_BERSERK, 600000);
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
                DespawnCreatureContainer(portals);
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
                        case EVENT_SUMMON_PORTAL_1:
                            DoCast(SPELL_FIENDISH_PORTAL);
                            events.ScheduleEvent(EVENT_SUMMON_PORTAL_2, 2000);
                            break;
                        case EVENT_SUMMON_PORTAL_2:
                            Talk(SAY_SUMMON);
                            DoCast(SPELL_FIENDISH_PORTAL_1);
                            events.ScheduleEvent(EVENT_SUMMON_FIENDISH_IMP, 5000);
                            break;
                        case EVENT_SUMMON_FIENDISH_IMP:
                            {
                                if (!portals.empty())
                                    if (Creature* portal = ObjectAccessor::GetCreature(*me, portals[urand(0, portals.size() - 1)]))
                                        portal->CastSpell((Unit*)NULL, SPELL_SUMMON_FIENDISIMP, false, NULL, NULL, me->GetGUID());

                                events.ScheduleEvent(EVENT_SUMMON_FIENDISH_IMP, 5000);
                            }
                            break;
                        case EVENT_SACRIFICE:
                            {
                                DoCast(SPELL_SUMMON_DEMONCHAINS);

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 100, true))
                                {
                                    Talk(SAY_SACRIFICE);
                                    sacrificeTargetGUID = target->GetGUID();
                                    me->CastSpell(target, SPELL_SACRIFICE, false);
                                }

                                events.ScheduleEvent(EVENT_SUMMON_FIENDISH_IMP, 30000);
                            }
                            break;
                        case EVENT_SHADOWBOLT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_TOPAGGRO))
                                    DoCast(target, SPELL_SHADOW_BOLT);

                                events.ScheduleEvent(EVENT_SHADOWBOLT, 10000);
                            }
                            break;
                        case EVENT_BERSERK:
                            DoCast(me, SPELL_BERSERK);
                            break;
                        case EVENT_RESPAWN_KILREK:
                            DoCast(SPELL_SUMMON_IMP);
                            me->RemoveAurasDueToSpell(SPELL_BROKEN_PACT);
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

void AddSC_boss_terestian_illhoof()
{
    new boss_terestian_illhoof();
}

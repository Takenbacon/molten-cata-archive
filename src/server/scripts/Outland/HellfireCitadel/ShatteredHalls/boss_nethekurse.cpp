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

#include "ScriptedCreature.h"
#include "shattered_halls.h"

enum Says
{
    SAY_INTRO          = 0,
    SAY_PEON_ATTACKED  = 1,
    SAY_PEON_DIES      = 2,
    SAY_TAUNT          = 3,
    SAY_AGGRO          = 4,
    SAY_SLAY           = 5,
    SAY_DIE            = 6
};

enum Spells
{
    SPELL_DEATH_COIL           = 30500,
    SPELL_DARK_SPIN            = 30502,
    SPELL_SHADOW_FISSURE       = 30496, // Summon Shadow Fissure NPC
    SPELL_SHADOW_CLEAVE        = 30495,
    H_SPELL_SHADOW_SLAM        = 35953,
    SPELL_HEMORRHAGE           = 30478,
    SPELL_CONSUMPTION          = 30497,

    EVENT_DEATH_COIL           = 0,
    EVENT_SHADOW_FISSURE       = 1,
    EVENT_CLEAVE               = 2,

    SPELL_SHADOW_SEAR          = 30735 // Cast on Fel Orc Converts (17083) which then makes sound 1343
};

enum SetData
{
    SETDATA_DATA               = 1,
    SETDATA_PEON_AGGRO         = 1,
    SETDATA_PEON_DEATH         = 2
};

enum Events
{
    // Fel Orc Convert
    EVENT_HEMORRHAGE           = 1
};

// ########################################################
// Grand Warlock Nethekurse
// ########################################################

class boss_grand_warlock_nethekurse : public CreatureScript
{
    public:
        boss_grand_warlock_nethekurse() : CreatureScript("boss_grand_warlock_nethekurse") { }

        struct boss_grand_warlock_nethekurseAI : public BossAI
        {
            boss_grand_warlock_nethekurseAI(Creature* creature) : BossAI(creature, DATA_NETHEKURSE)
            {
                bIntro = false;
                bPhase = false;
                peonEngagedCount = 0;
                peonKilledCount = 0;
                killPeonsTimer = 0;
            }

            void Reset() override
            {
                bPhase = false;
                peonEngagedCount = 0;
                peonKilledCount = 0;
                killPeonsTimer = 0;

                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);

                std::list<Creature*> felOrcConverts;
                me->GetCreatureListWithEntryInGrid(felOrcConverts, 17083, 100.0f);
                if (!felOrcConverts.empty())
                    for (auto& orc : felOrcConverts)
                        orc->Respawn();

                _Reset();
            }

            void JustDied(Unit* /*killer*/) override
            {
                Talk(SAY_DIE);
                _JustDied();
            }

            void SetData(uint32 data, uint32 value) override
            {
                if (data != SETDATA_DATA)
                    return;

                switch (value)
                {
                    case SETDATA_PEON_AGGRO:
                        Talk(SAY_PEON_ATTACKED);
                        ++peonEngagedCount;
                        if (peonEngagedCount == 1)
                            killPeonsTimer = 90000; // How long before he gets bored and kills his minions?
                        break;
                    case SETDATA_PEON_DEATH:
                        Talk(SAY_PEON_DIES);
                        ++peonKilledCount;
                        if (peonKilledCount == 4)
                        {
                            me->SetReactState(REACT_AGGRESSIVE);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
                        }
                        break;
                }
            }

            void DoTauntPeons()
            {
                Talk(SAY_TAUNT);
                killPeonsTimer = 0;
                DoCast(SPELL_SHADOW_SEAR);
                me->SetReactState(REACT_AGGRESSIVE);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
            }

            void AttackStart(Unit* who) override
            {
                if (me->Attack(who, true))
                {
                    if (bPhase)
                        DoStartNoMovement(who);
                    else
                        DoStartMovement(who);
                }
            }

            void MoveInLineOfSight(Unit* who) override
            {
                if (!bIntro && me->IsWithinDistInMap(who, 40.0f))
                {
                    if (who->GetTypeId() != TYPEID_PLAYER)
                        return;

                    Talk(SAY_INTRO);
                    bIntro = true;

                    instance->SetBossState(DATA_NETHEKURSE, IN_PROGRESS);
                }

                BossAI::MoveInLineOfSight(who);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_DEATH_COIL, 20000);
                events.ScheduleEvent(EVENT_SHADOW_FISSURE, 8000);
                events.ScheduleEvent(EVENT_CLEAVE, 5000);

                Talk(SAY_AGGRO);

                _EnterCombat();
            }

            void JustSummoned(Creature* summoned) override
            {
                summoned->setFaction(16);
                summoned->CastSpell(summoned, SPELL_CONSUMPTION);
                summoned->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_PACIFIED);
            }

            void KilledUnit(Unit* /*victim*/) override
            {
                Talk(SAY_SLAY);
            }

            void ExecuteEvent(uint32 eventId) override
            {
                switch (eventId)
                {
                    case EVENT_DEATH_COIL:
                        DoCast(SelectTarget(SELECT_TARGET_RANDOM), SPELL_DEATH_COIL);
                        events.ScheduleEvent(EVENT_DEATH_COIL, urand(15000, 20000));
                        break;
                    case EVENT_SHADOW_FISSURE:
                        DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true), SPELL_SHADOW_FISSURE);
                        events.ScheduleEvent(EVENT_SHADOW_FISSURE, urand(7500, 15000));
                        break;
                    case EVENT_CLEAVE:
                        DoCastVictim(SPELL_SHADOW_CLEAVE);
                        events.ScheduleEvent(EVENT_CLEAVE, 8000);
                        break;
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (killPeonsTimer)
                {
                    if (killPeonsTimer <= diff)
                        DoTauntPeons();
                    else
                        killPeonsTimer -= diff;
                }

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (!bPhase && HealthBelowPct(20))
                {
                    bPhase = true;
                    DoCastVictim(SPELL_DARK_SPIN);
                    return;
                }

                if (uint32 eventId = events.ExecuteEvent())
                    ExecuteEvent(eventId);

                DoMeleeAttackIfReady();
            }

            private:
                uint32 peonEngagedCount;
                uint32 peonKilledCount;
                uint32 killPeonsTimer;
                bool bIntro;
                bool bPhase;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<boss_grand_warlock_nethekurseAI>(creature);
        }
};

// ########################################################
// Fel Orc Convert
// ########################################################

class npc_fel_orc_convert : public CreatureScript
{
    public:
        npc_fel_orc_convert() : CreatureScript("npc_fel_orc_convert") { }

        struct npc_fel_orc_convertAI : public ScriptedAI
        {
            npc_fel_orc_convertAI(Creature* creature) : ScriptedAI(creature)
            {
                instance = creature->GetInstanceScript();
                me->SetReactState(REACT_DEFENSIVE);
                me->SetNoCallAssistance(true);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_HEMORRHAGE, 3000);

                if (!instance || !instance->GetGuidData(NPC_GRAND_WARLOCK_NETHEKURSE))
                    return;

                if (Creature* Kurse = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_GRAND_WARLOCK_NETHEKURSE)))
                    Kurse->AI()->SetData(SETDATA_DATA, SETDATA_PEON_AGGRO);
            }

            void JustDied(Unit* /*killer*/) override
            {
                if (!instance || !instance->GetGuidData(NPC_GRAND_WARLOCK_NETHEKURSE))
                    return;

                if (instance->GetBossState(DATA_NETHEKURSE) != IN_PROGRESS)
                    return;

                if (Creature* Kurse = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_GRAND_WARLOCK_NETHEKURSE)))
                    Kurse->AI()->SetData(SETDATA_DATA, SETDATA_PEON_DEATH);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_HEMORRHAGE)
                {
                    DoCastVictim(SPELL_HEMORRHAGE);
                    events.ScheduleEvent(EVENT_HEMORRHAGE, 15000);
                }

                DoMeleeAttackIfReady();
            }

            private:
                InstanceScript* instance;
                EventMap events;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<npc_fel_orc_convertAI>(creature);
        }
};

// ########################################################
// Lesser Shadow Fissure
// ########################################################

class npc_lesser_shadow_fissure : public CreatureScript
{
    public:
        npc_lesser_shadow_fissure() : CreatureScript("npc_lesser_shadow_fissure") { }

        struct npc_lesser_shadow_fissureAI : public ScriptedAI
        {
            npc_lesser_shadow_fissureAI(Creature* creature) : ScriptedAI(creature) { }

            void Reset() override { }
            void MoveInLineOfSight(Unit* /*who*/) override { }
            void AttackStart(Unit* /*who*/) override { }
            void EnterCombat(Unit* /*who*/) override { }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_lesser_shadow_fissureAI(creature);
        }
};

void AddSC_boss_grand_warlock_nethekurse()
{
    new boss_grand_warlock_nethekurse();
    new npc_fel_orc_convert();
    new npc_lesser_shadow_fissure();
}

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
#include "the_underbog.h"

class boss_swamplord_muselek : public CreatureScript
{
public:
    boss_swamplord_muselek() : CreatureScript("boss_swamplord_muselek") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_script_impl(creature);
    }
    
    struct boss_script_impl : public BossAI
    {
        boss_script_impl(Creature* creature) : BossAI(creature, DATA_SWAMPLORD_MUSELEK) 
        {
            bDetterence = false;
        }

        enum Muselek
        {
            EVENT_SHOOT                 = 0,
            EVENT_KNOCK_AWAY            = 1,
            EVENT_HUNTERS_MARK          = 2,
            EVENT_FREEZING_TRAP         = 3,
            EVENT_AIMED_SHOT            = 4,
            EVENT_MULTI_SHOT            = 5,
            EVENT_RAPTOR_STRIKE         = 6,

            SPELL_SHOOT                 = 22907,
            SPELL_KNOCK_AWAY            = 18813,
            SPELL_HUNTERS_MARK          = 31615,
            SPELL_FREEZING_TRAP         = 31946,
            SPELL_AIMED_SHOT            = 31623,
            SPELL_MULTI_SHOT            = 34974,
            SPELL_DETERRENCE            = 31567,
            SPELL_RAPTOR_STRIKE         = 31566,

            SAY_CLAW_DIED               = 0,
            SAY_AGGRO                   = 1,
            SAY_KILLED_UNIT             = 2,
            SAY_DIED                    = 3
        };

        void Reset() override
        {
            // Respawn Claw
            if (instance && instance->GetGuidData(DATA_CLAW))
                if (Creature* claw = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_CLAW)))
                {
                    if (claw->IsAlive())
                        claw->setDeathState(JUST_DIED);
                    else if (claw->getDeathState() != CORPSE)
                        claw->setDeathState(CORPSE);

                    claw->RemoveCorpse(false);
                    claw->SetRespawnTime(5);
                }

            bDetterence = false;

            _Reset();
        }

        bool bDetterence;

        void EnterEvadeMode() override
        {
            if (instance && instance->GetGuidData(DATA_CLAW))
                if (Creature* claw = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_CLAW)))
                    claw->AI()->EnterEvadeMode();

            BossAI::EnterEvadeMode();
        }

        void JustDied(Unit* /*who*/) override
        {
            Talk(SAY_DIED);
            _JustDied();
        }

        void KilledUnit(Unit* who) override
        {
            if (who->GetTypeId() == TYPEID_PLAYER)
                Talk(SAY_KILLED_UNIT);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (!bDetterence && me->HealthBelowPctDamaged(20, damage))
            {
                bDetterence = true;
                DoCast(me, SPELL_DETERRENCE, true);
            }
        }

        void EnterCombat(Unit* who) override
        {
            Talk(SAY_AGGRO);

            events.ScheduleEvent(EVENT_SHOOT, urand(500, 1000));
            events.ScheduleEvent(EVENT_KNOCK_AWAY, 35000);
            events.ScheduleEvent(EVENT_HUNTERS_MARK, urand(4000, 8000));
            events.ScheduleEvent(EVENT_FREEZING_TRAP, urand(4000, 8000));
            events.ScheduleEvent(EVENT_AIMED_SHOT, urand(10000, 20000));
            events.ScheduleEvent(EVENT_MULTI_SHOT, urand(7000, 10000));
            events.ScheduleEvent(EVENT_RAPTOR_STRIKE, 1000);

            _EnterCombat();
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_SHOOT:
                    DoCastVictim(SPELL_SHOOT);
                    events.ScheduleEvent(EVENT_SHOOT, urand(2300, 3900));
                    break;
                case EVENT_KNOCK_AWAY:
                    DoCastVictim(SPELL_KNOCK_AWAY);
                    events.ScheduleEvent(EVENT_KNOCK_AWAY, urand(30000, 40000));
                    break;
                case EVENT_HUNTERS_MARK:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1))
                        DoCast(target, SPELL_HUNTERS_MARK);
                    events.ScheduleEvent(EVENT_HUNTERS_MARK, urand(12000, 16000));
                    break;
                case EVENT_FREEZING_TRAP:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM))
                        DoCast(target, SPELL_FREEZING_TRAP);
                    events.ScheduleEvent(EVENT_FREEZING_TRAP, urand(12000, 16000));
                    break;
                case EVENT_AIMED_SHOT:
                    DoCastVictim(SPELL_AIMED_SHOT);
                    events.ScheduleEvent(EVENT_AIMED_SHOT, urand(20000, 30000));
                    break;
                case EVENT_MULTI_SHOT:
                    DoCastVictim(SPELL_MULTI_SHOT);
                    events.ScheduleEvent(EVENT_MULTI_SHOT, urand(10000, 15000));
                    break;
                case EVENT_RAPTOR_STRIKE:
                    if (me->GetVictim() && me->IsWithinMeleeRange(me->GetVictim()))
                        DoCastVictim(SPELL_RAPTOR_STRIKE);
                    events.RescheduleEvent(EVENT_RAPTOR_STRIKE, urand(4000, 8000));
                    break;
            }
        }
    };

};

Position const pos[2] =
{
    { 289.255f, -129.7f, 29.821f, 2.49582f },
    { 290.532f, -125.3f, 29.697f, 1.82491f }
};

class npc_claw : public CreatureScript
{
public:
    npc_claw() : CreatureScript("npc_claw") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) 
        {
            bTurned = false;
        }

        enum Claw
        {
            SPELL_FERAL_CHARGE          = 39435,
            SPELL_ECHOING_ROAR          = 31429,
            SPELL_FRENZY                = 34971,
            SPELL_MAUL                  = 34298,

            EVENT_FERAL_CHARGE          = 0,
            EVENT_ECHOING_ROAR          = 1,
            EVENT_FRENZY                = 2,
            EVENT_MAUL                  = 4,

            NPC_WINDCALLER_CLAW         = 17894,

            ACTION_REACHED_DEST1        = 10,
            ACTION_REACHED_DEST2        = 11
        };

        void Reset() override
        {
            bTurned = false;
        }

        void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
        {
            player->RewardPlayerAndGroupAtEvent(NPC_WINDCALLER_CLAW, me); // Lost in Action Kill Credit
        }
        
        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (!bTurned && me->HealthBelowPctDamaged(20, damage))
            {
                bTurned = true;
                DoAction(ACTION_CLAW_TURN);
            }
        }

        void DoAction(int32 action) override
        {
            if (action == ACTION_CLAW_TURN)
            {
                me->RemoveAllAurasOnEvade();
                me->UpdateEntry(NPC_WINDCALLER_CLAW);
                me->setFaction(1660);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
                me->GetMotionMaster()->MoveSplinePoint(pos[0], 0.0f, false, false, (Unit*)0, 0.0f, false, true);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REACHED_DEST1), me->m_Events.CalculateTime(me->GetSplineDuration() + 100));
            }
            else if (action == ACTION_REACHED_DEST1)
            {
                me->GetMotionMaster()->MoveSplinePoint(pos[1], 0.0f, false, false, (Unit*)0, 0.0f, false, true);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REACHED_DEST2), me->m_Events.CalculateTime(me->GetSplineDuration() + 100));
            }
            else if (action == ACTION_REACHED_DEST2)
            {
                me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                me->SetFacingTo(pos[0].GetOrientation());
                me->SetStandState(UNIT_STAND_STATE_SIT);
            }
        }

        void JustDied(Unit* /*who*/) override
        {
            if (Creature* muselek = me->FindNearestCreature(BOSS_MUSELEK, 50.0f))
                muselek->AI()->DoAction(ACTION_CLAW_DIED);
        }

        void EnterCombat(Unit* who) override
        {
            events.ScheduleEvent(EVENT_FERAL_CHARGE, 7000);
            events.ScheduleEvent(EVENT_ECHOING_ROAR, 3000);
            events.ScheduleEvent(EVENT_FRENZY, 5000);
            events.ScheduleEvent(EVENT_MAUL, 6000);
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
                    case EVENT_FERAL_CHARGE:
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM))
                            DoCast(target, SPELL_FERAL_CHARGE);
                        events.ScheduleEvent(EVENT_FERAL_CHARGE, 20000);
                        break;
                    case EVENT_ECHOING_ROAR:
                        DoCast(SPELL_ECHOING_ROAR);
                        events.ScheduleEvent(EVENT_ECHOING_ROAR, urand(10000, 20000));
                        break;
                    case EVENT_FRENZY:
                        DoCast(SPELL_FRENZY);
                        events.ScheduleEvent(EVENT_FRENZY, 30000);
                        break;
                    case EVENT_MAUL:
                        DoCastVictim(SPELL_MAUL);
                        events.ScheduleEvent(EVENT_MAUL, urand(10000, 20000));
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

        EventMap events;
        bool bTurned;
    };

};

void AddSC_boss_swamplord_muselek()
{
    new boss_swamplord_muselek();
    new npc_claw();
}

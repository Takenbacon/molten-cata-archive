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
#include "the_black_morass.h"

class boss_temporus : public CreatureScript
{
public:
    boss_temporus() : CreatureScript("boss_temporus") { }

    struct boss_temporusAI : public BossAI
    {
        boss_temporusAI(Creature* creature) : BossAI(creature, BOSS_TEMPORUS) { }

        enum Enums
        {
            SAY_ENTER               = 0,
            SAY_AGGRO               = 1,
            SAY_BANISH              = 2,
            SAY_SLAY                = 3,
            SAY_DEATH               = 4,

            SPELL_HASTE             = 31458,
            SPELL_MORTAL_WOUND      = 31464,
            SPELL_WING_BUFFET       = 31475,
            H_SPELL_WING_BUFFET     = 38593,
            SPELL_REFLECT           = 38592,

            EVENT_HASTE             = 1,
            EVENT_MORTAL_WOUND      = 2,
            EVENT_WING_BUFFET       = 3,
            EVENT_SPELL_REFLECTION  = 4
        };

        void InitializeAI() override
        {
            Talk(SAY_ENTER);
            SetTauntImmune(true);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_HASTE, urand(15000, 23000));
            events.ScheduleEvent(EVENT_MORTAL_WOUND, 8000);
            events.ScheduleEvent(EVENT_WING_BUFFET, urand(25000, 35000));
            if (IsHeroic())
                events.ScheduleEvent(EVENT_SPELL_REFLECTION, 30000);

            Talk(SAY_AGGRO);
            _EnterCombat();
        }

        void KilledUnit(Unit* who) override
        {
            if (who->GetTypeId() == TYPEID_PLAYER)
                Talk(SAY_SLAY);
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(SAY_DEATH);
            _JustDied();
        }

        void MoveInLineOfSight(Unit* who) override

        {
            //Despawn Time Keeper
            if (who->GetTypeId() == TYPEID_UNIT && who->GetEntry() == NPC_TIME_KEEPER && me->IsWithinDistInMap(who, 20.0f))
            {
                Talk(SAY_BANISH);
                me->Kill(who);
                return;
            }

            BossAI::MoveInLineOfSight(who);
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
                    case EVENT_HASTE:
                        DoCast(me, SPELL_HASTE);
                        events.ScheduleEvent(EVENT_HASTE, urand(20000, 25000));
                        break;
                    case EVENT_MORTAL_WOUND:
                        DoCastVictim(SPELL_MORTAL_WOUND);
                        events.ScheduleEvent(EVENT_MORTAL_WOUND, urand(10000, 20000));
                        break;
                    case EVENT_WING_BUFFET:
                        DoCastVictim(IsHeroic() ? H_SPELL_WING_BUFFET : SPELL_WING_BUFFET);
                        events.ScheduleEvent(EVENT_WING_BUFFET, urand(20000, 30000));
                        break;
                    case EVENT_SPELL_REFLECTION: // Heroic
                        DoCast(me, SPELL_REFLECT);
                        events.ScheduleEvent(EVENT_SPELL_REFLECTION, urand(25000, 35000));
                        break;
                    default:
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

        void EnterEvadeMode() override
        {
            if (!me->IsAlive())
                return;

            me->RemoveAllAurasExcept(SPELL_RIFT_CHANNEL);

            me->DeleteThreatList();
            me->CombatStop(true);
            me->LoadCreaturesAddon();
            me->SetLootRecipient(NULL);
            me->ResetPlayerDamageReq();
            me->SetLastHitLocation(me->GetHomePosition());

            if (me->IsInEvadeMode() && !me->GetEvadeTimer())
                return;

            me->StopMoving();
            me->GetMotionMaster()->MoveIdle();
            me->GetMotionMaster()->Clear();
            me->InterruptNonMeleeSpells(true);
            float x, y, z, o;
            me->GetHomePosition(x, y, z, o);
            me->NearTeleportTo(x, y, z, o);
            me->SetHealth(me->GetMaxHealth());
            JustReachedHome();
            Reset();
        }

        void JustReachedHome() override
        {
            if (Creature* rift = me->FindNearestCreature(NPC_TIME_RIFT, 30.0f))
                DoCast(rift, SPELL_RIFT_CHANNEL, true);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_temporusAI>(creature);
    }
};

void AddSC_boss_temporus()
{
    new boss_temporus();
}

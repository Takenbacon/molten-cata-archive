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

/* ScriptData
SDName: boss_wrath_scryer_soccothrates
SD%Complete: 95%
SDComment: charge left to script
SDCategory: Tempest Keep, The Arcatraz
EndScriptData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "arcatraz.h"

enum Say
{
    // Wrath-Scryer Soccothrates
    SAY_AGGRO                       = 1,
    SAY_SLAY                        = 2,
    SAY_KNOCK_AWAY                  = 3,
    SAY_DEATH                       = 4,
    SAY_DALLIAH_DEATH               = 6,
    SAY_SOCCOTHRATES_CONVO_1        = 7,
    SAY_SOCCOTHRATES_CONVO_2        = 8,
    SAY_SOCCOTHRATES_CONVO_3        = 9,
    SAY_SOCCOTHRATES_CONVO_4        = 10,

    // Dalliah the Doomsayer
    SAY_AGGRO_SOCCOTHRATES_FIRST    = 0,
    SAY_SOCCOTHRATES_25_PERCENT     = 6,
    SAY_DALLIAH_CONVO_1             = 8,
    SAY_DALLIAH_CONVO_2             = 9,
    SAY_DALLIAH_CONVO_3             = 10
};

enum Spells
{
    SPELL_FEL_IMMOLATION            = 36051,
    SPELL_FELFIRE_SHOCK             = 35759,
    SPELL_KNOCK_AWAY                = 36512,
    SPELL_FELFIRE_LINE_UP           = 35770,
    SPELL_CHARGE_TARGETING          = 36038,
    SPELL_CHARGE                    = 35754
};

enum Events
{
    EVENT_FELFIRE_SHOCK             = 1,
    EVENT_KNOCK_AWAY                = 2,

    EVENT_PREFIGHT_1                = 3,
    EVENT_PREFIGHT_2                = 4,
    EVENT_PREFIGHT_3                = 5,
    EVENT_PREFIGHT_4                = 6,
    EVENT_PREFIGHT_5                = 7,
    EVENT_PREFIGHT_6                = 8,
    EVENT_PREFIGHT_7                = 9,
    EVENT_PREFIGHT_8                = 10,
    EVENT_PREFIGHT_9                = 11,
    EVENT_ME_FIRST                  = 12,
    EVENT_DALLIAH_DEATH             = 13,

    EVENT_FELFIRE_CHARGE,
    EVENT_SET_TARGET,
    EVENT_REFOLLOW,
};

class boss_wrath_scryer_soccothrates : public CreatureScript
{
    public:
        boss_wrath_scryer_soccothrates() : CreatureScript("boss_wrath_scryer_soccothrates") { }

        struct boss_wrath_scryer_soccothratesAI : public BossAI
        {
            boss_wrath_scryer_soccothratesAI(Creature* creature) : BossAI(creature, DATA_SOCCOTHRATES), preFight(false), dalliahDeath(false), dalliahTaunt(false), m_bCharging(false)
            {
            }

            void Reset() override
            {
                _Reset();
                preFight = false;
                dalliahTaunt = false;
                dalliahDeath = false;
                m_bCharging = false;
                DoCast(me, SPELL_FEL_IMMOLATION);

                m_mEvents.Reset();

                fX = 0.0f;
                fY = 0.0f;
                fZ = 0.0f;
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);

                if (Creature* dalliah = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_DALLIAH)))
                    if (dalliah->IsAlive() && !dalliah->IsInCombat())
                        dalliah->AI()->SetData(1, 1);
            }

            void MovementInform(uint32 uiType, uint32 uiPointId) override
            {
                if (uiPointId == 14)
                {
                    m_mEvents.ScheduleEvent(EVENT_REFOLLOW, 1000);
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_FELFIRE_SHOCK, urand(12000, 14000));
                events.ScheduleEvent(EVENT_KNOCK_AWAY, urand(11000, 12000));
                events.ScheduleEvent(EVENT_ME_FIRST, 6000);
                Talk(SAY_AGGRO);
                preFight = false;
                me->AddAura(39007, me);
            }

            void KilledUnit(Unit* /*victim*/) override
            {
                Talk(SAY_SLAY);
            }

            void MoveInLineOfSight(Unit* who) override
            {
                if (instance->GetData(DATA_CONVERSATION) == NOT_STARTED && who->GetTypeId() == TYPEID_PLAYER && me->IsWithinDistInMap(who, 70.0f))
                {
                    Talk(SAY_SOCCOTHRATES_CONVO_1);
                    instance->SetData(DATA_CONVERSATION, DONE);

                    preFight = true;
                    events.ScheduleEvent(EVENT_PREFIGHT_1, 2000);
                }
            }

            void SetData(uint32 /*type*/, uint32 data) override
            {
                switch (data)
                {
                    case 1:
                        events.ScheduleEvent(EVENT_DALLIAH_DEATH, 6000);
                        dalliahDeath = true;
                        break;
                    default:
                        break;
                }
            }

            void DoCharge(Position position)
            {
                float m_dist = me->GetExactDist2d(&position);
                float m_ang = me->GetAngle(&position);
                float x, y, z;

                while (m_dist > 0)
                {
                    x = me->GetPositionX() + m_dist * cos(m_ang);
                    y = me->GetPositionY() + m_dist * sin(m_ang);
                    z = me->GetPositionZ();

                    me->CastSpell(x, y, z, 35769, true);
                    m_dist -= 5;
                }

                me->GetMotionMaster()->MoveCharge(position.GetPositionX(), position.GetPositionY(), position.GetPositionZ());
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                {
                    if (preFight)
                    {
                        events.Update(diff);

                        if (uint32 eventId = events.ExecuteEvent())
                        {
                            switch (eventId)
                            {
                                case EVENT_PREFIGHT_1:
                                    if (Creature* dalliah = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_DALLIAH)))
                                        dalliah->AI()->Talk(SAY_DALLIAH_CONVO_1);
                                    events.ScheduleEvent(EVENT_PREFIGHT_2, 3000);
                                    break;
                                case EVENT_PREFIGHT_2:
                                    Talk(SAY_SOCCOTHRATES_CONVO_2);
                                    events.ScheduleEvent(EVENT_PREFIGHT_3, 3000);
                                    break;
                                case EVENT_PREFIGHT_3:
                                    if (Creature* dalliah = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_DALLIAH)))
                                        dalliah->AI()->Talk(SAY_DALLIAH_CONVO_2);
                                    events.ScheduleEvent(EVENT_PREFIGHT_4, 6000);
                                    break;
                                case EVENT_PREFIGHT_4:
                                    Talk(SAY_SOCCOTHRATES_CONVO_3);
                                    events.ScheduleEvent(EVENT_PREFIGHT_5, 2000);
                                    break;
                                case EVENT_PREFIGHT_5:
                                    if (Creature* dalliah = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_DALLIAH)))
                                        dalliah->AI()->Talk(SAY_DALLIAH_CONVO_3);
                                    events.ScheduleEvent(EVENT_PREFIGHT_6, 3000);
                                    break;
                                case EVENT_PREFIGHT_6:
                                    Talk(SAY_SOCCOTHRATES_CONVO_4);
                                    events.ScheduleEvent(EVENT_PREFIGHT_7, 2000);
                                    break;
                                case EVENT_PREFIGHT_7:
                                    if (Creature* dalliah = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_DALLIAH)))
                                        dalliah->GetMotionMaster()->MovePoint(0, 118.6048f, 96.84852f, 22.44115f);
                                    events.ScheduleEvent(EVENT_PREFIGHT_8, 4000);
                                    break;
                                case EVENT_PREFIGHT_8:
                                    me->GetMotionMaster()->MovePoint(0, 122.1035f, 192.7203f, 22.44115f);
                                    events.ScheduleEvent(EVENT_PREFIGHT_9, 4000);
                                    break;
                                case EVENT_PREFIGHT_9:
                                    if (Creature* dalliah = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_DALLIAH)))
                                    {
                                        dalliah->SetFacingToObject(me);
                                        me->SetFacingToObject(dalliah);
                                        dalliah->SetHomePosition(dalliah->GetPositionX(), dalliah->GetPositionY(), dalliah->GetPositionZ(), 1.51737f);
                                        me->SetHomePosition(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), 4.725722f);
                                        preFight = false;
                                    }
                                    break;
                                default:
                                    break;
                            }
                        }
                    }

                    if (dalliahDeath)
                    {
                        events.Update(diff);

                        if (uint32 eventId = events.ExecuteEvent())
                        {
                            switch (eventId)
                            {
                                case EVENT_DALLIAH_DEATH:
                                    Talk(SAY_DALLIAH_DEATH);
                                    break;
                                default:
                                    break;
                            }
                        }
                    }

                    return;
                }

                if (!m_bCharging)
                    events.Update(diff);

                m_mEvents.Update(diff);

                while (uint32 evId = m_mEvents.ExecuteEvent())
                {
                    switch (evId)
                    {
                    case EVENT_SET_TARGET:
                    {
                        if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.f, true))
                        {
                            fX = pTarget->GetPositionX();
                            fY = pTarget->GetPositionY();
                            fZ = pTarget->GetPositionZ();
                            me->SetTarget(pTarget->GetGUID());
                            m_mEvents.ScheduleEvent(EVENT_CHARGE, 2500);
                            me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
                        }
                    }
                    break;
                    case EVENT_CHARGE:
                        DoCharge(Position(fX, fY, fZ));
                        m_bCharging = false;
                        break;
                    case EVENT_REFOLLOW:
                        if (me->GetVictim())
                            me->GetMotionMaster()->MoveChase(me->GetVictim());
                        break;
                    }
                }

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FELFIRE_SHOCK:
                            DoCastVictim(SPELL_FELFIRE_SHOCK, true);
                            events.ScheduleEvent(EVENT_FELFIRE_SHOCK, urand(12000, 14000));
                            break;
                        case EVENT_KNOCK_AWAY:
                            DoCast(me, SPELL_KNOCK_AWAY);
                            Talk(SAY_KNOCK_AWAY);
                            m_mEvents.ScheduleEvent(EVENT_SET_TARGET, 2500);
                            m_bCharging = true;
                            me->GetMotionMaster()->MoveIdle();
                            me->SetTarget(ObjectGuid::Empty);
                            events.ScheduleEvent(EVENT_KNOCK_AWAY, 20000 + rand() % 7000);
                            break;
                        case EVENT_ME_FIRST:
                            if (Creature* dalliah = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_DALLIAH)))
                                if (dalliah->IsAlive() && !dalliah->IsInCombat())
                                    dalliah->AI()->Talk(SAY_AGGRO_SOCCOTHRATES_FIRST);
                            break;
                        default:
                            break;
                    }
                }

                if (HealthBelowPct(25) && !dalliahTaunt)
                {
                    if (Creature* dalliah = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_DALLIAH)))
                        dalliah->AI()->Talk(SAY_SOCCOTHRATES_25_PERCENT);
                    dalliahTaunt = true;
                }

                DoMeleeAttackIfReady();
            }

        private:
            bool preFight;
            bool dalliahTaunt;
            bool dalliahDeath;
            bool m_bCharging;

            EventMap m_mEvents;
            float fX, fY, fZ;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetArcatrazAI<boss_wrath_scryer_soccothratesAI>(creature);
        }
};

void AddSC_boss_wrath_scryer_soccothrates()
{
    new boss_wrath_scryer_soccothrates();
}

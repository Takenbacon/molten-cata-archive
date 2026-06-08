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

/* ScriptData
SDName: Boss General Bjarngrim
SD%Complete: 70%
SDComment: Waypoint needed, we expect boss to always have 2x Stormforged Lieutenant following
SDCategory: Halls of Lightning
EndScriptData */

#include "halls_of_lightning.h"

enum Yells
{
    SAY_AGGRO                               = 0,
    SAY_DEFENSIVE_STANCE                    = 1,
    SAY_BATTLE_STANCE                       = 2,
    SAY_BERSEKER_STANCE                     = 3,
    SAY_SLAY                                = 4,
    SAY_DEATH                               = 5,
    EMOTE_DEFENSIVE_STANCE                  = 6,
    EMOTE_BATTLE_STANCE                     = 7,
    EMOTE_BERSEKER_STANCE                   = 8
};

enum Spells
{
    SPELL_DEFENSIVE_STANCE                  = 53790,
    SPELL_DEFENSIVE_AURA                    = 41105,
    SPELL_SPELL_REFLECTION                  = 36096,
    SPELL_PUMMEL                            = 12555,
    SPELL_KNOCK_AWAY                        = 52029,
    SPELL_IRONFORM                          = 52022,

    SPELL_BERSEKER_STANCE                   = 53791,
    SPELL_BERSEKER_AURA                     = 41107,
    SPELL_INTERCEPT                         = 58769,
    SPELL_WHIRLWIND                         = 52027,
    SPELL_CLEAVE                            = 15284,

    SPELL_BATTLE_STANCE                     = 53792,
    SPELL_BATTLE_AURA                       = 41106,
    SPELL_MORTAL_STRIKE                     = 16856,
    SPELL_SLAM                              = 52026,

    //OTHER SPELLS
    //SPELL_CHARGE_UP                         = 52098,      // only used when starting walk from one platform to the other
    SPELL_TEMPORARY_ELECTRICAL_CHARGE       = 52092,      // triggered part of above

    SPELL_ARC_WELD                          = 59085,
    SPELL_RENEW_STEEL_N                     = 52774,
    SPELL_RENEW_STEEL_H                     = 59160
};

enum Creatures
{
    NPC_STORMFORGED_LIEUTENANT              = 29240
};

enum Equips
{
    EQUIP_SWORD                             = 37871,
    EQUIP_SHIELD                            = 35642,
    EQUIP_MACE                              = 43623
};

enum Stanges
{
    STANCE_DEFENSIVE                        = 0,
    STANCE_BERSERKER                        = 1,
    STANCE_BATTLE                           = 2
};

/*######
## boss_bjarngrim
######*/

class boss_bjarngrim : public CreatureScript
{
public:
    boss_bjarngrim() : CreatureScript("boss_bjarngrim") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_bjarngrimAI>(creature);
    }

    enum eEvents : uint32
    {
        EVENT_CHANGE_STANCE = 1,
        EVENT_IRONFORM,
        EVENT_KNOCK_AWAY,
        EVENT_SPELL_REFLECTION,
        EVENT_WHIRLWIND,
        EVENT_CLEAVE,
        EVENT_INTERCEPT,
        EVENT_MORTAL_STRIKE,
        EVENT_SLAM,
        EVENT_PUMMEL,
    };

    class boss_bjarngrimAI : public BossAI
    {
    public:
        boss_bjarngrimAI(Creature* creature) : BossAI(creature, DATA_BJARNGRIM), m_uiStance(STANCE_DEFENSIVE), canBuff(true) {}

        void ScheduleTasks() override
        {
            events.ScheduleEvent(EVENT_KNOCK_AWAY, 15000);
            events.ScheduleEvent(EVENT_SPELL_REFLECTION, 2000 + rand32() % 4000);
            events.ScheduleEvent(EVENT_IRONFORM, 6500 + rand32() % 10000);
            events.ScheduleEvent(EVENT_CHANGE_STANCE, 20000 + rand32() % 10000);

            Talk(SAY_AGGRO);

            //must get both lieutenants here and make sure they are with him
            me->CallForHelp(30.0f);

            if (!me->HasAura(SPELL_DEFENSIVE_STANCE))
            {
                DoCast(me, SPELL_DEFENSIVE_STANCE);
                DoCast(me, SPELL_DEFENSIVE_AURA);
            }
        }

        void Reset() override
        {
            if (canBuff)
                if (!me->HasAura(SPELL_TEMPORARY_ELECTRICAL_CHARGE))
                    me->AddAura(SPELL_TEMPORARY_ELECTRICAL_CHARGE, me);

            DoCast(me, SPELL_DEFENSIVE_STANCE);
            DoCast(me, SPELL_DEFENSIVE_AURA);
            SetEquipmentSlots(false, EQUIP_SWORD, EQUIP_SHIELD, EQUIP_NO_CHANGE);

            _Reset();
        }

        void EnterEvadeMode() override
        {
            if (me->HasAura(SPELL_TEMPORARY_ELECTRICAL_CHARGE))
                canBuff = true;
            else
                canBuff = false;

            ScriptedAI::EnterEvadeMode();
        }

        void KilledUnit(Unit* /*victim*/) override
        {
            Talk(SAY_SLAY);
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(SAY_DEATH);

            _JustDied();
        }

        void ExecuteEvent(uint32 id) override
        {
            switch (id)
            {
            case EVENT_CHANGE_STANCE:
                ChangeStance();
                break;
            case EVENT_IRONFORM:
                DoCast(me, SPELL_IRONFORM);
                break;
            case EVENT_SPELL_REFLECTION:
                DoCast(SPELL_SPELL_REFLECTION);
                events.ScheduleEvent(EVENT_SPELL_REFLECTION, 4000 + rand32() % 4000);
                break;
            case EVENT_INTERCEPT:
                if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 1, -10.f, true))
                    DoCast(pTarget, SPELL_INTERCEPT, true);
                else if (Unit* pUnit = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                    DoCast(pTarget, SPELL_INTERCEPT, true);
                events.ScheduleEvent(EVENT_WHIRLWIND, 500);
                break;
            case EVENT_WHIRLWIND:
                DoCast(SPELL_WHIRLWIND);
                break;
            case EVENT_CLEAVE:
                DoCastVictim(SPELL_CLEAVE);
                events.ScheduleEvent(EVENT_CLEAVE, 4000);
                break;
            case EVENT_MORTAL_STRIKE:
                DoCastVictim(SPELL_MORTAL_STRIKE);
                events.ScheduleEvent(EVENT_MORTAL_STRIKE, 10000);
                break;
            case EVENT_SLAM:
                DoCastVictim(SPELL_SLAM);
                events.ScheduleEvent(EVENT_SLAM, 10000);
                break;
            case EVENT_PUMMEL:
                CheckPummel();
                break;
            }
        }

        private:
            void DoRemoveStanceAura(uint8 uiStance)
            {
                switch (uiStance)
                {
                case STANCE_DEFENSIVE:
                    me->RemoveAurasDueToSpell(SPELL_DEFENSIVE_STANCE);
                    me->RemoveAurasDueToSpell(SPELL_DEFENSIVE_AURA);
                    break;
                case STANCE_BERSERKER:
                    me->RemoveAurasDueToSpell(SPELL_BERSEKER_STANCE);
                    me->RemoveAurasDueToSpell(SPELL_BATTLE_AURA);
                    me->RemoveAurasDueToSpell(42459);
                    break;
                case STANCE_BATTLE:
                    me->RemoveAurasDueToSpell(SPELL_BATTLE_STANCE);
                    me->RemoveAurasDueToSpell(SPELL_BATTLE_AURA);
                    break;
                }
            }

            void CheckPummel()
            {
                events.ScheduleEvent(EVENT_PUMMEL, 2000);

                ThreatContainer::StorageType const& tList = me->getThreatManager().getThreatList();

                for (auto pRef : tList)
                {
                    if (Unit* pTarget = ObjectAccessor::GetUnit(*me, pRef->getUnitGuid()))
                    {
                        if (me->IsWithinMeleeRange(pTarget) && pTarget->HasUnitState(UNIT_STATE_CASTING))
                        {
                            DoCast(pTarget, SPELL_PUMMEL, true);
                            events.RescheduleEvent(EVENT_PUMMEL, 8000);
                            return;
                        }
                    }
                }
            }

            void ChangeStance(uint8 m_stance)
            {
                events.Reset();

                switch (m_uiStance)
                {
                case STANCE_DEFENSIVE:
                    Talk(SAY_DEFENSIVE_STANCE);
                    Talk(EMOTE_DEFENSIVE_STANCE);
                    DoCast(me, SPELL_DEFENSIVE_STANCE);
                    DoCast(me, SPELL_DEFENSIVE_AURA);
                    events.ScheduleEvent(EVENT_KNOCK_AWAY, 15000);
                    events.ScheduleEvent(EVENT_SPELL_REFLECTION, 2000 + rand32() % 4000);
                    events.ScheduleEvent(EVENT_IRONFORM, 6500 + rand32() % 10000);
                    SetEquipmentSlots(false, EQUIP_SWORD, EQUIP_SHIELD, EQUIP_NO_CHANGE);
                    break;
                case STANCE_BERSERKER:
                    Talk(SAY_BERSEKER_STANCE);
                    Talk(EMOTE_BERSEKER_STANCE);
                    DoCast(me, SPELL_BERSEKER_STANCE);
                    DoCast(me, SPELL_BERSEKER_AURA);
                    events.ScheduleEvent(EVENT_INTERCEPT, 5000 + rand32() % 10000);
                    events.ScheduleEvent(EVENT_CLEAVE, 2000);
                    SetEquipmentSlots(false, EQUIP_SWORD, EQUIP_SWORD, EQUIP_NO_CHANGE);
                    DoCast(me, 42459);
                    break;
                case STANCE_BATTLE:
                    Talk(SAY_BATTLE_STANCE);
                    Talk(EMOTE_BATTLE_STANCE);
                    DoCast(me, SPELL_BATTLE_STANCE);
                    DoCast(me, SPELL_BATTLE_AURA);
                    events.ScheduleEvent(EVENT_MORTAL_STRIKE, 5000);
                    events.ScheduleEvent(EVENT_SLAM, 2000 + rand32() % 10000);
                    events.ScheduleEvent(EVENT_PUMMEL, 1000);
                    SetEquipmentSlots(false, EQUIP_MACE, EQUIP_UNEQUIP, EQUIP_NO_CHANGE);
                    break;
                }
            }

            void ChangeStance()
            {
                DoRemoveStanceAura(m_uiStance);

                uint8 uiTempStance = m_uiStance;

                do uiTempStance = urand(0, 2);
                while (uiTempStance == m_uiStance);

                m_uiStance = uiTempStance;
                ChangeStance(m_uiStance);

                events.ScheduleEvent(EVENT_CHANGE_STANCE, 20000 + rand32() % 8000);
            }

            bool canBuff;
            uint8 m_uiStance;
    };

};

/*######
## npc_stormforged_lieutenant
######*/

class npc_stormforged_lieutenant : public CreatureScript
{
public:
    npc_stormforged_lieutenant() : CreatureScript("npc_stormforged_lieutenant") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<npc_stormforged_lieutenantAI>(creature);
    }

    struct npc_stormforged_lieutenantAI : public ScriptedAI
    {
        npc_stormforged_lieutenantAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
            instance = creature->GetInstanceScript();
        }

        void Initialize()
        {
            m_uiArcWeld_Timer = urand(20000, 21000);
            m_uiRenewSteel_Timer = urand(10000, 11000);
        }

        InstanceScript* instance;

        uint32 m_uiArcWeld_Timer;
        uint32 m_uiRenewSteel_Timer;

        void Reset() override
        {
            Initialize();
        }

        void EnterCombat(Unit* who) override
        {
            if (Creature* pBjarngrim = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BJARNGRIM)))
            {
                if (pBjarngrim->IsAlive() && !pBjarngrim->GetVictim())
                    pBjarngrim->AI()->AttackStart(who);
            }
        }

        void UpdateAI(uint32 uiDiff) override
        {
            //Return since we have no target
            if (!UpdateVictim())
                return;

            if (m_uiArcWeld_Timer <= uiDiff)
            {
                DoCastVictim(SPELL_ARC_WELD);
                m_uiArcWeld_Timer = urand(20000, 21000);
            }
            else
                m_uiArcWeld_Timer -= uiDiff;

            if (m_uiRenewSteel_Timer <= uiDiff)
            {
                if (Creature* pBjarngrim = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BJARNGRIM)))
                {
                    if (pBjarngrim->IsAlive())
                        DoCast(pBjarngrim, SPELL_RENEW_STEEL_N);
                }
                m_uiRenewSteel_Timer = urand(10000, 14000);
            }
            else
                m_uiRenewSteel_Timer -= uiDiff;

            DoMeleeAttackIfReady();
        }
    };

};

void AddSC_boss_bjarngrim()
{
    new boss_bjarngrim();
    new npc_stormforged_lieutenant();
}

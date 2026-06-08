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
#include "ScriptedCreature.h"
#include "blackwing_lair.h"
#include "ScriptedGossip.h"
#include "Player.h"

enum
{
    ACTION_RP_START                 = -1,
};

Position const Positions[8]
{
    // Nefarian
    { -7466.3061f, -1040.9708f, 411.9690f, 2.1650f },
    // Blackwing Technicians
    { -7491.1699f, -1035.5999f, 408.5613f, 0.6099f },
    { -7497.4423f, -1028.2348f, 408.5555f, 0.6099f },
    { -7462.5498f, -1015.2700f, 408.5670f, 3.7083f },
    { -7470.7021f, -1001.1617f, 408.5646f, 3.7279f },
    // Exit door position
    { -7520.2700f, -972.04998f, 423.4289f, 5.3259f }
};

class boss_vaelastrasz : public CreatureScript
{
    public:
        boss_vaelastrasz() : CreatureScript("boss_vaelastrasz") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_VAELASTRAZ) { }

            enum
            {
                EVENT_ESSENCEOFTHERED           = 5,
                EVENT_FLAMEBREATH               = 6,
                EVENT_FIRENOVA                  = 7,
                EVENT_TAILSWIPE                 = 8,
                EVENT_CLEAVE                    = 9,
                EVENT_BURNINGADRENALINE_CASTER  = 10,
                EVENT_BURNINGADRENALINE_TANK    = 11,

                // Nefarius
                SPELL_CORRUPTION                = 23642,
                SPELL_RED_LIGHTNING             = 19484,
                // Vael
                SPELL_ESSENCEOFTHERED           = 23513,
                SPELL_FLAMEBREATH               = 23461,
                SPELL_FIRENOVA                  = 23462,
                SPELL_TAILSWIPE                 = 15847,
                SPELL_BURNINGADRENALINE         = 23620,
                SPELL_CLEAVE                    = 20684,  //Chain cleave is most likely named something different and contains a dummy effect

                SAY_LINE1                       = 0,
                SAY_LINE2                       = 1,
                SAY_LINE3                       = 2,
                SAY_HALFLIFE                    = 3,
                SAY_KILLTARGET                  = 4,

                ACTION_RP_STEP_2                = 1,
                ACTION_RP_END                   = 2,
                ACTION_SPEECH_1                 = 3,
                ACTION_SPEECH_2                 = 4,
                ACTION_SPEECH_3                 = 5,
                ACTION_SPEECH_4                 = 6,

                GOSSIP_ID                       = 21334,
            };

            ObjectGuid playerGUID;
            ObjectGuid nefariusGUID;
            GuidVector technicians;
            bool hasYelled;
            bool startedRP;

            void InitializeAI()
            {
                Reset();
                me->setFaction(35);
                me->SetStandState(UNIT_STAND_STATE_DEAD);
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

                if (Creature* nefarius = me->SummonCreature(NPC_VICTOR_NEFARIUS, Positions[0]))
                {
                    nefariusGUID = nefarius->GetGUID();
                    nefarius->setFaction(103);
                    nefarius->SetReactState(REACT_PASSIVE);
                    nefarius->SetUInt32Value(UNIT_NPC_FLAGS, 0);
                    nefarius->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                }

                for (uint8 i = 1; i < 5; i++)
                    if (Creature* Technician = me->SummonCreature(13996, Positions[i]))
                        technicians.push_back(Technician->GetGUID());
            }

            void Reset() override
            {
                _Reset();

                playerGUID.Clear();
                hasYelled = false;
                startedRP = false;
            }

            void sGossipSelect(Player* player, uint32 sender, uint32 action) override
            {
                if (sender == GOSSIP_ID && action == 0)
                {
                    player->CLOSE_GOSSIP_MENU();
                    playerGUID = player->GetGUID();
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SPEECH_1), me->m_Events.CalculateTime(1000));
                }
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_RP_START:
                        {
                            if (!startedRP)
                            {
                                startedRP = true;

                                if (Creature* technician = ObjectAccessor::GetCreature(*me, technicians[0]))
                                    if (technician->IsAIEnabled())
                                        technician->AI()->Talk(0);

                                for (auto guid : technicians)
                                {
                                    if (Creature* technician = ObjectAccessor::GetCreature(*me, guid))
                                    {
                                        technician->GetMotionMaster()->Clear();
                                        technician->GetMotionMaster()->MoveIdle();
                                        technician->GetMotionMaster()->MoveSplinePoint(Positions[5], 0.0f, false, false, (Unit*) 0, 0.0f, false, true);
                                    }
                                }

                                if (Creature* nefarius = ObjectAccessor::GetCreature(*me, nefariusGUID))
                                {
                                    nefarius->AI()->Talk(14);
                                    nefarius->CastSpell(me, SPELL_CORRUPTION);
                                }

                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RP_STEP_2), me->m_Events.CalculateTime(14000));
                            }
                        }
                        break;
                    case ACTION_RP_STEP_2:
                        {
                            if (Creature* nefarius = ObjectAccessor::GetCreature(*me, nefariusGUID))
                            {
                                nefarius->AI()->Talk(16);
                                nefarius->InterruptNonMeleeSpells(true);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RP_END), me->m_Events.CalculateTime(5000));
                        }
                        break;
                    case ACTION_RP_END:
                        {
                            if (Creature* nefarius = ObjectAccessor::GetCreature(*me, nefariusGUID))
                            {
                                nefarius->CastSpell(nefarius, SPELL_RED_LIGHTNING);
                                nefarius->DespawnOrUnsummon(2000);
                            }

                            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                            DespawnCreatureContainer(technicians);
                        }
                        break;
                    case ACTION_SPEECH_1:
                        Talk(SAY_LINE1);
                        me->SetStandState(UNIT_STAND_STATE_STAND);
                        me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SPEECH_2), me->m_Events.CalculateTime(12000));
                        break;
                    case ACTION_SPEECH_2:
                        Talk(SAY_LINE2);
                        me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SPEECH_3), me->m_Events.CalculateTime(12000));
                        break;
                    case ACTION_SPEECH_3:
                        Talk(SAY_LINE3);
                        me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SPEECH_4), me->m_Events.CalculateTime(16000));
                        break;
                    case ACTION_SPEECH_4:
                        {
                            me->setFaction(103);

                            if (playerGUID && ObjectAccessor::GetUnit(*me, playerGUID))
                                AttackStart(ObjectAccessor::GetUnit(*me, playerGUID));
                        }
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();

                DoCast(me, SPELL_ESSENCEOFTHERED);
                me->SetHealth(me->CountPctFromMaxHealth(30));
                // now drop damage requirement to be able to take loot
                me->ResetPlayerDamageReq();

                events.ScheduleEvent(EVENT_CLEAVE, 10000);
                events.ScheduleEvent(EVENT_FLAMEBREATH, 15000);
                events.ScheduleEvent(EVENT_FIRENOVA, 20000);
                events.ScheduleEvent(EVENT_TAILSWIPE, 11000);
                events.ScheduleEvent(EVENT_BURNINGADRENALINE_CASTER, 15000);
                events.ScheduleEvent(EVENT_BURNINGADRENALINE_TANK, 45000);
            }

            void KilledUnit(Unit* victim) override
            {
                if (rand32() % 5)
                    return;

                Talk(SAY_KILLTARGET, victim);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                // Yell if hp lower than 15%
                if (HealthBelowPct(15) && !hasYelled)
                {
                    Talk(SAY_HALFLIFE);
                    hasYelled = true;
                }

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CLEAVE:
                            events.ScheduleEvent(EVENT_CLEAVE, 15000);
                            DoCastVictim(SPELL_CLEAVE);
                            break;
                        case EVENT_FLAMEBREATH:
                            DoCastVictim(SPELL_FLAMEBREATH);
                            events.ScheduleEvent(EVENT_FLAMEBREATH, urand(8000, 14000));
                            break;
                        case EVENT_FIRENOVA:
                            DoCastVictim(SPELL_FIRENOVA);
                            events.ScheduleEvent(EVENT_FIRENOVA, 15000);
                            break;
                        case EVENT_TAILSWIPE:
                            {
                                DoublePredicateSelector<BehindTargetSelector, DefaultTargetSelector> checker(BehindTargetSelector(me), DefaultTargetSelector(me, 30.f, 0.f, true));

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, checker))
                                    DoCast(target, SPELL_TAILSWIPE);

                                events.ScheduleEvent(EVENT_TAILSWIPE, 15000);
                            }
                            break;
                        case EVENT_BURNINGADRENALINE_CASTER:
                            {
                                std::list<Unit*> targets;
                                auto const& threatlist = me->getThreatManager().getThreatList();

                                for (auto itr : threatlist)
                                    if (itr->getTarget()->GetTypeId() == TYPEID_PLAYER && itr->getTarget()->getPowerType() == POWER_MANA)
                                        targets.push_back(itr->getTarget());

                                if (!targets.empty())
                                    if (Unit* target = Trinity::Containers::SelectRandomContainerElement(targets))
                                        DoCast(target, SPELL_BURNINGADRENALINE);

                                events.ScheduleEvent(EVENT_BURNINGADRENALINE_CASTER, 15000);
                            }
                            break;
                        case EVENT_BURNINGADRENALINE_TANK:
                            DoCastVictim(SPELL_BURNINGADRENALINE);
                            events.ScheduleEvent(EVENT_BURNINGADRENALINE_TANK, 45000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class at_shadow_wing_lair_entrance : public AreaTriggerScript
{
    public:
        at_shadow_wing_lair_entrance() : AreaTriggerScript("at_shadow_wing_lair_entrance") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/) override
        {
            if (InstanceScript* instance = player->GetInstanceScript())
                if (Creature* Vael = ObjectAccessor::GetCreature(*player, instance->GetGuidData(DATA_VAELASTRAZ_THE_CORRUPT)))
                    Vael->AI()->DoAction(ACTION_RP_START);

            return true;
        }
};

void AddSC_boss_vaelastrasz()
{
    new boss_vaelastrasz();

    new at_shadow_wing_lair_entrance();
}

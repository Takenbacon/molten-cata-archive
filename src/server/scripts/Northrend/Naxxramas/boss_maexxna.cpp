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

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "PassiveAI.h"
#include "naxxramas.h"

enum
{
    TYPE_TRAPPED_PLAYER     = 100,
    TYPE_WRAP_ID            = 101,
    TYPE_WRAP_ID_CLEARED    = 102,
};

const Position WrapSP[25] =
{
    { 3514.72f, -3833.72f, 303.770f },
    { 3526.06f, -3837.62f, 302.137f },
    { 3534.56f, -3841.96f, 300.805f },
    { 3545.28f, -3850.43f, 299.039f },
    { 3552.94f, -3860.44f, 297.833f },
    { 3557.83f, -3870.54f, 297.409f },
    { 3561.34f, -3884.03f, 297.786f },
    { 3561.93f, -3895.71f, 298.950f },
    { 3560.40f, -3907.21f, 300.856f },
    { 3554.30f, -3922.63f, 304.892f },
    { 3544.78f, -3934.92f, 308.296f },
    { 3526.94f, -3946.92f, 310.388f },
    { 3512.50f, -3951.47f, 310.442f },
    { 3496.51f, -3952.09f, 309.423f },
    { 3478.95f, -3947.58f, 307.820f },
    { 3455.78f, -3930.20f, 306.640f },
    { 3447.42f, -3916.29f, 306.924f },
    { 3443.59f, -3904.47f, 307.363f },
    { 3442.25f, -3890.78f, 307.948f },
    { 3468.36f, -3843.07f, 308.258f },
    { 3485.73f, -3834.57f, 306.902f },
    { 3500.32f, -3832.35f, 305.381f },
    { 3443.61f, -3878.70f, 308.029f },
    { 3460.90f, -3848.78f, 308.385f },
    { 3470.01f, -3943.14f, 307.039f },
};

class boss_maexxna : public CreatureScript
{
    public:
        boss_maexxna() : CreatureScript("boss_maexxna") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        class SummonWepWrapEvent : public BasicEvent
        {
            public:
                SummonWepWrapEvent(Unit* caster, ObjectGuid targetGuid, uint8 wrapId)
                    : m_caster(caster)
                    , m_targetGuid(targetGuid)
                    , m_wrapId(wrapId)
                { }

                bool Execute(uint64 execTime, uint32 /*diff*/)
                {
                    if (Player* target = ObjectAccessor::GetPlayer(*m_caster, m_targetGuid))
                    {
                        if (Creature* wrap = m_caster->SummonCreature(NPC_WEB_WRAP, *target, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000))
                        {
                            if (wrap->IsAIEnabled())
                            {
                                wrap->AI()->SetGUID(target->GetGUID(), TYPE_TRAPPED_PLAYER);
                                wrap->AI()->SetData(TYPE_WRAP_ID, m_wrapId);
                            }
                        }
                    }

                    return true;
                }

            private:
                Unit* m_caster;
                ObjectGuid m_targetGuid;
                uint8 m_wrapId;
        };

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_MAEXXNA) { }

            enum
            {
                EVENT_SPRAY             = 1,
                EVENT_SHOCK             = 2,
                EVENT_POISON            = 3,
                EVENT_WRAP              = 4,
                EVENT_SUMMON            = 5,

                SPELL_WEB_WRAP          = 28622,
                SPELL_WEB_WRAP_VISUAL   = 28673,
                SPELL_WEB_SPRAY         = 29484,
                SPELL_POISON_SHOCK      = 28741,
                SPELL_NECROTIC_POISON   = 28776,
                SPELL_FRENZY            = 54123,

                WARNING_WEB_WRAP        = 1,
                WARNING_SPIDERLINGS     = 2,
                WARNING_SPRAY           = 3,
                WARNING_FRENZY          = 4,
            };

            bool enraged;
            std::set<uint8> occupiedWraps;

            void Reset()
            {
                _Reset();
                enraged = false;
                occupiedWraps.clear();
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_WEB_WRAP);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_WRAP_ID_CLEARED)
                {
                    auto itr = occupiedWraps.find(data);

                    if (itr != occupiedWraps.end())
                        occupiedWraps.erase(itr);
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_SHOCK, urand(5000, 10000));
                events.ScheduleEvent(EVENT_POISON, urand(10000, 15000));
                events.ScheduleEvent(EVENT_WRAP, 20000);
                events.ScheduleEvent(EVENT_SUMMON, 30000);
                events.ScheduleEvent(EVENT_SPRAY, 40000);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                occupiedWraps.clear();
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_WEB_WRAP);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim() || !CheckInRoom())
                    return;

                if (!enraged && HealthBelowPct(30))
                {
                    enraged = true;
                    Talk(WARNING_FRENZY);
                    DoCast(SPELL_FRENZY);
                    return;
                }

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_WRAP:
                            {
                                std::list<Unit*> targets;

                                DoublePredicateSelector<NonTankTargetSelector, DefaultTargetSelector> checker(NonTankTargetSelector(me), DefaultTargetSelector(me, 0.f, 0.f, true, -SPELL_WEB_WRAP));
                                SelectTargetList(targets, checker, RAID_MODE(1, 2), SELECT_TARGET_RANDOM);

                                if (!targets.empty())
                                {
                                    Talk(WARNING_WEB_WRAP);
                                    DoCast(SPELL_WEB_WRAP_VISUAL);

                                    for (auto target : targets)
                                    {
                                        std::list<uint8> angleIndexs;

                                        float angle = me->GetRelativeAngle(target);
                                        uint8 wrapId = 0;

                                        for (uint8 i = 0; i < 25; ++i)
                                        {
                                            if (occupiedWraps.find(i) == occupiedWraps.end())
                                            {
                                                float currAngle = me->GetRelativeAngle(&WrapSP[i]);

                                                if (abs(currAngle - angle) < float(M_PI / 4))
                                                    angleIndexs.push_back(i);
                                            }
                                        }

                                        if (!angleIndexs.empty())
                                            wrapId = Trinity::Containers::SelectRandomContainerElement(angleIndexs);

                                        occupiedWraps.insert(wrapId);
                                        target->CastSpell(target, SPELL_WEB_WRAP, true);
                                        target->GetMotionMaster()->MoveJump(WrapSP[wrapId], 30.f, 10.f);
                                        me->m_Events.AddEvent(new SummonWepWrapEvent(me, target->GetGUID(), wrapId), me->m_Events.CalculateTime(target->GetSplineDuration() + 250));
                                    }
                                }

                                events.ScheduleEvent(EVENT_WRAP, 40000);
                            }
                            break;
                        case EVENT_SPRAY:
                            Talk(WARNING_SPRAY);
                            DoCastAOE(SPELL_WEB_SPRAY);
                            events.ScheduleEvent(EVENT_SPRAY, 40000);
                            break;
                        case EVENT_SHOCK:
                            DoCastAOE(SPELL_POISON_SHOCK);
                            events.ScheduleEvent(EVENT_SHOCK, urand(10000, 20000));
                            break;
                        case EVENT_POISON:
                            DoCastVictim(SPELL_NECROTIC_POISON);
                            events.ScheduleEvent(EVENT_POISON, urand(10000, 20000));
                            break;
                        case EVENT_SUMMON:
                            {
                                Talk(WARNING_SPIDERLINGS);
                                uint8 amount = urand(8, 10);

                                for (uint8 i = 0; i < amount; ++i)
                                    DoSummon(NPC_SPIDERLING, me, 0, TEMPSUMMON_CORPSE_DESPAWN);

                                events.ScheduleEvent(EVENT_SUMMON, 40000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_maexxna_webwrap : public CreatureScript
{
    public:
        npc_maexxna_webwrap() : CreatureScript("npc_maexxna_webwrap") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public NullCreatureAI
        {
            creature_script_impl(Creature* creature)
                : NullCreatureAI(creature)
                , wrapId(0)
            { }

            enum
            {
                SPELL_WEB_WRAP              = 28622,

                ACTION_CHECK_VICTIM_ALIVE   = -1,
            };

            ObjectGuid victimGUID;
            uint8 wrapId;

            void InitializeAI()
            {
                me->SetReactState(REACT_PASSIVE);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_CHECK_VICTIM_ALIVE)
                {
                    if (Unit* victim = ObjectAccessor::GetUnit(*me, victimGUID))
                    {
                        if (!victim->IsAlive())
                        {
                            victimGUID.Clear();
                            me->Kill(me);
                            return;
                        }
                    }

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CHECK_VICTIM_ALIVE), me->m_Events.CalculateTime(1000));
                }
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_WRAP_ID)
                    wrapId = data;
            }

            void SetGUID(ObjectGuid guid, int32 type) override
            {
                if (type == TYPE_TRAPPED_PLAYER)
                {
                    victimGUID = guid;
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CHECK_VICTIM_ALIVE), me->m_Events.CalculateTime(1000));
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                if (Unit* victim = ObjectAccessor::GetUnit(*me, victimGUID))
                    victim->RemoveAurasDueToSpell(SPELL_WEB_WRAP);

                if (me->IsSummon())
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->SetData(TYPE_WRAP_ID_CLEARED, wrapId);
            }
        };
};

void AddSC_boss_maexxna()
{
    new boss_maexxna();
    new npc_maexxna_webwrap();
}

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
#include "halls_of_stone.h"

enum Spells
{
    SPELL_LIGHTING_RING                               = 51849, // Periodic Trigger (interval 2s) spell = 50841
    SPELL_LIGHTING_RING_1                             = 50840, // Periodic Trigger (interval 2s) spell = 50841
    SPELL_STATIC_CHARGE                               = 50834, // Periodic Trigger 2s interval, spell =50835
    SPELL_CHAIN_LIGHTING                              = 50830,
    SPELL_LIGHTING_SHIELD                             = 50831,
    SPELL_FRENZY                                      = 28747
};

enum Yells
{
    SAY_AGGRO                                         = 0,
    SAY_SLAY                                          = 1,
    SAY_DEATH                                         = 2,

    SAY_BRANN                                         = 5,
    SAY_TROGG,
    SAY_OOZE,
    SAY_HELP,
    SAY_OUTRO_1                                       = 30,
    SAY_OUTRO_2
};

enum SjonnirCreatures
{
    NPC_FORGED_IRON_TROGG                             = 27979,
    NPC_MALFORMED_OOZE                                = 27981,
    NPC_FORGED_IRON_DWARF                             = 27982,
    NPC_IRON_SLUDGE                                   = 28165,
    NPC_EARTHEN_DWARF                                 = 27980
};

enum Misc
{
    ACTION_OOZE_DEAD                                  = 1,
    DATA_ABUSE_THE_OOZE                               = 2
};

enum Events
{
    EVENT_CHAIN_LIGHTNING                             = 1,
    EVENT_LIGHTNING_SHIELD,
    EVENT_STATIC_CHARGE,
    EVENT_LIGHTNING_RING,
    EVENT_SUMMON,
    EVENT_JOIN_BRANN,
    EVENT_FRENZY,
};

class AggroEvent : public BasicEvent
{
public:
    AggroEvent(Creature* owner) : BasicEvent(), m_owner(owner) { }

    bool Execute(uint64, uint32) override
    {
        m_owner->SetReactState(REACT_AGGRESSIVE);
        if (m_owner->IsAIEnabled())
            m_owner->AI()->DoZoneInCombat(m_owner);

        return true;
    }

private:
    Creature* m_owner;
};

Position const PipeLocations[] =
{
    { 1295.44f, 734.07f, 200.3f, 0.0f }, // left
    { 1297.7f,  595.6f,  199.9f, 0.0f }  // right
};

Position const CenterPoint = { 1295.21f, 667.157f, 189.691f, 0.0f };

class boss_sjonnir : public CreatureScript
{
    public:
        boss_sjonnir() : CreatureScript("boss_sjonnir") { }

        struct boss_sjonnirAI : public BossAI
        {
            boss_sjonnirAI(Creature* creature) : BossAI(creature, DATA_SJONNIR), m_phase(1) { }

            void Reset() override
            {
                _Reset();

                m_phase = 1;
                abuseTheOoze = 0;

                if (instance->GetData(DATA_SJONNIR_INTRO) == DONE)
                {
                    if (Creature* newBrann = me->SummonCreature(28070, aBrannWp[1]))
                    {
                        newBrann->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        newBrann->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        newBrann->SetReactState(REACT_PASSIVE);
                        newBrann->HandleEmoteCommand(EMOTE_STATE_READY_UNARMED);
                    }

                    instance->HandleGameObject(instance->GetGuidData(GO_SJONNIR_DOOR), true);
                }
            }

            void EnterEvadeMode() override
            {
                if (instance->GetData(DATA_SJONNIR_INTRO) == DONE)
                {
                    if (Creature* Brann = GetBrann())
                        Brann->DespawnOrUnsummon();
                }

                BossAI::EnterEvadeMode();
            }

            void EnterCombat(Unit* who) override
            {
                if (!instance->CheckRequiredBosses(DATA_SJONNIR, who->ToPlayer()))
                {
                    EnterEvadeMode();
                    return;
                }

                _EnterCombat();
                Talk(SAY_AGGRO);

                events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(3000, 8000));
                events.ScheduleEvent(EVENT_LIGHTNING_SHIELD, urand(20000, 25000));
                events.ScheduleEvent(EVENT_STATIC_CHARGE, urand(20000, 25000));
                events.ScheduleEvent(EVENT_LIGHTNING_RING, urand(30000, 35000));
                events.ScheduleEvent(EVENT_SUMMON, 5000);
                events.ScheduleEvent(EVENT_JOIN_BRANN, 2000);

                instance->HandleGameObject(instance->GetGuidData(GO_SJONNIR_DOOR), false);
            }

            void DoBrannAction(uint8 phase)
            {
                if (Creature* pBrann = GetBrann())
                {
                    if (pBrann->IsAIEnabled())
                    {
                        switch (phase)
                        {
                        case 1:
                            pBrann->AI()->Talk(SAY_TROGG);
                            ++m_phase;
                            break;
                        case 2:
                            pBrann->AI()->Talk(SAY_OOZE);
                            ++m_phase;
                            break;
                        case 3:
                            pBrann->AI()->Talk(SAY_HELP);
                            ++m_phase;
                            break;
                        case 4:
                            ++m_phase;
                            break;
                        }
                    }
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                switch (m_phase)
                {
                case 1:
                    if (me->HealthBelowPctDamaged(75, damage))
                        DoBrannAction(m_phase);
                    break;
                case 2:
                    if (me->HealthBelowPctDamaged(50, damage))
                        DoBrannAction(m_phase);
                    break;
                case 3:
                    if (me->HealthBelowPctDamaged(25, damage))
                        DoBrannAction(m_phase);
                    break;
                case 4:
                    if (me->HealthBelowPctDamaged(10, damage))
                        DoBrannAction(m_phase);
                    break;
                }

                if (me->HasAura(SPELL_FRENZY))
                    return;

                if (me->HealthBelowPctDamaged(20, damage))
                    DoCast(me, SPELL_FRENZY, true);
            }

            void JustSummoned(Creature* summon) override
            {
                summon->GetMotionMaster()->MoveSplinePoint(CenterPoint, 12.f, false, false, NULL, 0.0f, false, true);
                summon->m_Events.AddEvent(new AggroEvent(summon), summon->m_Events.CalculateTime(summon->GetSplineDuration() + 1000));
                summons.Summon(summon);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);

                if (Creature* brann = GetBrann())
                {
                    brann->m_Events.AddEvent(new DelayEventTalkTo(brann, SAY_OUTRO_1, ObjectGuid::Empty, false), brann->m_Events.CalculateTime(10000), true, DEFAULT_BASIC_EVENT_ID);
                    brann->m_Events.AddEvent(new DelayEventTalkTo(brann, SAY_OUTRO_2, ObjectGuid::Empty, false), brann->m_Events.CalculateTime(27000), true, DEFAULT_BASIC_EVENT_ID + 732);
                }

                instance->HandleGameObject(instance->GetGuidData(GO_SJONNIR_DOOR), true);
            }

            void KilledUnit(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_SLAY);
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_OOZE_DEAD)
                    ++abuseTheOoze;
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == DATA_ABUSE_THE_OOZE)
                    return abuseTheOoze;

                return 0;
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
                    case EVENT_JOIN_BRANN:
                        if (Creature* brann = GetBrann())
                            brann->GetMotionMaster()->MoveSplinePoint(aBrannWp[2], 12.f, false);
                        break;
                    case EVENT_CHAIN_LIGHTNING:
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.f, true))
                            DoCast(target, SPELL_CHAIN_LIGHTING);
                        events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(10000, 15000));
                        break;
                    case EVENT_LIGHTNING_SHIELD:
                        DoCast(me, SPELL_LIGHTING_SHIELD);
                        break;
                    case EVENT_STATIC_CHARGE:
                        DoCastVictim(SPELL_STATIC_CHARGE);
                        events.ScheduleEvent(EVENT_STATIC_CHARGE, urand(20000, 25000));
                        break;
                    case EVENT_LIGHTNING_RING:
                        DoCast(me, SPELL_LIGHTING_RING);
                        events.ScheduleEvent(EVENT_LIGHTNING_RING, urand(30000, 35000));
                        break;
                    case EVENT_SUMMON:
                    {
                        uint8 summonPipe = urand(0, 1);
                        if (HealthAbovePct(75))
                            me->SummonCreature(NPC_FORGED_IRON_DWARF, PipeLocations[summonPipe], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000);
                        else if (HealthAbovePct(50))
                            me->SummonCreature(NPC_FORGED_IRON_TROGG, PipeLocations[summonPipe], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000);
                        else if (HealthAbovePct(25))
                            me->SummonCreature(NPC_MALFORMED_OOZE, PipeLocations[summonPipe], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000);
                        else
                            me->SummonCreature(NPC_EARTHEN_DWARF, PipeLocations[summonPipe], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000);

                        if (GameObject* pGo = GetPipeBySide(summonPipe))
                            pGo->SendCustomAnim(0);

                        events.ScheduleEvent(EVENT_SUMMON, 5000);
                        break;
                    }
                    case EVENT_FRENZY:
                        /// @todo: add emote
                        DoCast(me, SPELL_FRENZY, true);
                        break;
                    default:
                        break;
                    }
                }

                DoMeleeAttackIfReady();
            }

            private:
                uint8 abuseTheOoze;
                uint8 m_phase;

                GameObject* GetPipeBySide(uint8 side) const
                {
                    return ObjectAccessor::GetGameObject(*me, instance->GetGuidData(!side ? DATA_GO_LEFT_PIPE : DATA_GO_RIGHT_PIPE));
                }

                GameObject* GetConsole() const
                {
                    return ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_GO_SJONNIR_CONSOLE));
                }

                Creature* GetBrann() const
                {
                    return ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BRANN));
                }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetHallsOfStoneAI<boss_sjonnirAI>(creature);
        }
};

class npc_malformed_ooze : public CreatureScript
{
    public:
        npc_malformed_ooze() : CreatureScript("npc_malformed_ooze") { }

        struct npc_malformed_oozeAI : public ScriptedAI
        {
            npc_malformed_oozeAI(Creature* creature) : ScriptedAI(creature)
            {
                Initialize();
            }

            void Initialize()
            {
                _mergeTimer = 10000;
            }

            void Reset() override
            {
                Initialize();
            }

            void UpdateAI(uint32 diff) override
            {
                if (_mergeTimer <= diff)
                {
                    if (Creature* temp = me->FindNearestCreature(NPC_MALFORMED_OOZE, 3.0f, true))
                    {
                        DoSpawnCreature(NPC_IRON_SLUDGE, 0, 0, 0, 0, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 20000);
                        temp->DisappearAndDie();
                        me->DisappearAndDie();
                    }
                    _mergeTimer = 3000;
                }
                else
                    _mergeTimer -= diff;

                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }

        private:
            uint32 _mergeTimer;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetHallsOfStoneAI<npc_malformed_oozeAI>(creature);
        }
};

class npc_iron_sludge : public CreatureScript
{
    public:
        npc_iron_sludge() : CreatureScript("npc_iron_sludge") { }

        struct npc_iron_sludgeAI : public ScriptedAI
        {
            npc_iron_sludgeAI(Creature* creature) : ScriptedAI(creature)
            {
                instance = creature->GetInstanceScript();
            }

            InstanceScript* instance;
            uint32 m_volleyTimer;

            void Reset() override
            {
                DoZoneInCombat(me);

                m_volleyTimer = 4000 + rand32() % 4000;
            }

            void JustDied(Unit* /*killer*/) override
            {
                if (Creature* sjonnir = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_SJONNIR)))
                    sjonnir->AI()->DoAction(ACTION_OOZE_DEAD);
            }

            void UpdateAI(uint32 uiDiff) override
            {
                if (!UpdateVictim())
                    return;

                if (m_volleyTimer <= uiDiff)
                {
                    DoCast(!IsHeroic() ? 50838 : 59853);
                    m_volleyTimer = 6000 + rand32() % 4000;
                }
                else
                    m_volleyTimer -= uiDiff;
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetHallsOfStoneAI<npc_iron_sludgeAI>(creature);
        }
};

class achievement_abuse_the_ooze : public AchievementCriteriaScript
{
    public:
        achievement_abuse_the_ooze() : AchievementCriteriaScript("achievement_abuse_the_ooze")
        {
        }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
        {
            if (!target)
                return false;

            if (Creature* Sjonnir = target->ToCreature())
                if (Sjonnir->AI()->GetData(DATA_ABUSE_THE_OOZE) >= 5)
                    return true;

            return false;
        }
};

void AddSC_boss_sjonnir()
{
    new boss_sjonnir();
    new npc_malformed_ooze();
    new npc_iron_sludge();
    new achievement_abuse_the_ooze();
}

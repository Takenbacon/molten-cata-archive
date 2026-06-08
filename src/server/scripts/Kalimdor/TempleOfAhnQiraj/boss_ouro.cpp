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
SDName: Boss_Ouro
SD%Complete: 85
SDComment: No model for submerging. Currently just invisible.
SDCategory: Temple of Ahn'Qiraj
EndScriptData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "temple_of_ahnqiraj.h"

enum Spells
{
    SPELL_SWEEP                 = 26103,
    SPELL_SANDBLAST             = 26102,
    SPELL_QUAKE                 = 26093,
    SPELL_GROUND_RUPTURE        = 26100,
    SPELL_BIRTH                 = 26262, // The Birth Animation
    SPELL_SUBMERGE              = 33928,
    SPELL_DIRTMOUND_PASSIVE     = 26092,
    SPELL_SUMMON_BASE           = 26287,
    SPELL_SUMMON_MOUNDS         = 26058,
    SPELL_SUMMON_SCARABS        = 26060,
    SPELL_BERSERK               = 26615,
    SPELL_BOULDER               = 26616,

    NPC_DIRT_MOUND              = 15712,
    NPC_OURO_SCARAB             = 15718,
    NPC_OURO                    = 15517,

    GO_ROCKY_BASE               = 180795,
};

enum eEvents : uint32
{
    EVENT_SWEEP     = 1,
    EVENT_SAND_BLAST,
    EVENT_SUBMERGE,
    EVENT_EMERGE,
    EVENT_GROUND_RUPTURE,
    EVENT_UNSUMMON_BASE,
    EVENT_END_SUBMERGE_PHASE,
    EVENT_SUMMON_MOUNDS,
    EVENT_SUMMON_SCARABS,
};

enum eActions : int32
{
    ACTION_MOVE_TO_OURO = 4
};

static const Position possibleEmergePoints[4] =
{
    { -9150.0f, 2025.0f, -61.25f, 1.79f },
    { -9238.8f, 2072.1f, -64.06f, 0.46f },
    { -9188.4f, 2091.5f, -64.35f, 6.01f },
    { -9134.3f, 2101.6f, -64.29f, 3.82f }
};

class boss_ouro : public CreatureScript
{
public:
    boss_ouro() : CreatureScript("boss_ouro") { }

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return new boss_ouroAI(pCreature);
    }

    class boss_ouroAI : public BossAI
    {
    public:
        boss_ouroAI(Creature* pCreature) : BossAI(pCreature, DATA_OURO), m_uiSubmergeTimer(0), first(true)
        {
            SetCombatMovement(false);
        }

        EventMap m_mEvents;
        uint32 m_uiSubmergeTimer;
        GuidList m_dirtMounds;
        bool first;

        void Reset() override
        {
            _Reset();
            m_mEvents.Reset();

            me->AddAura(SPELL_SUBMERGE, me);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            m_uiSubmergeTimer = 0;
            
            m_dirtMounds.clear();
            UnsummonRockyBase();

            first = true;
        }

        void MoveInLineOfSight(Unit* pWho) override
        {
            if (me->IsHostileTo(pWho) && me->IsValidAttackTarget(pWho) && pWho->GetExactDist2d(me) < 60.f)
                DoZoneInCombat(me);
        }

        void JustSummoned(Creature* pSummoned) override
        {
            summons.Summon(pSummoned);

            if (pSummoned->GetEntry() == NPC_DIRT_MOUND)
                m_dirtMounds.push_back(ObjectGuid(pSummoned->GetGUID()));
        }

        void SummonedCreatureDespawn(Creature* pSummoned)
        {
            summons.Despawn(pSummoned);
        }

        void UnsummonRockyBase()
        {
            if (GameObject* pGo = GetClosestGameObjectWithEntry(me, GO_ROCKY_BASE, 200.f))
                pGo->Delete();
        }

        void EnterCombat(Unit* /*pWho*/) override
        {
            Emerge();

            _EnterCombat();
        }

        void JustDied(Unit* /*pKiller*/) override
        {
            summons.DespawnAll();

            _JustDied();
        }

        void Submerge()
        {
            if (me->HealthBelowPct(21) || me->HasAura(SPELL_BERSERK))
            {
                return;
            }

            me->RemoveAllAurasOnEvade();
            events.Reset();
            m_mEvents.Reset();

            DoCast(SPELL_SUBMERGE);

            m_mEvents.ScheduleEvent(EVENT_END_SUBMERGE_PHASE, 51500);
            m_mEvents.ScheduleEvent(EVENT_UNSUMMON_BASE, 2400);

            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        }

        void Emerge()
        {
            for (ObjectGuid uiGuid : m_dirtMounds)
            {
                if (Creature* pMound = ObjectAccessor::GetCreature(*me, uiGuid))
                    pMound->DespawnOrUnsummon();
            }

            m_dirtMounds.clear();

            me->RemoveAurasDueToSpell(SPELL_SUBMERGE);
            me->CastSpell(me, SPELL_BIRTH);

            events.Reset();
            m_mEvents.Reset();

            events.ScheduleEvent(EVENT_SWEEP, 10000 + rand() % 5000);
            events.ScheduleEvent(EVENT_SAND_BLAST, 6000);
            events.ScheduleEvent(EVENT_SUBMERGE, 60000);
            
            m_mEvents.ScheduleEvent(EVENT_GROUND_RUPTURE, 400);

            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

            m_uiSubmergeTimer = 10000;
        }

        void HandleEndSubmerge()
        {
            uint8 m_pos = 0 + rand() % 3;

            me->NearTeleportTo(possibleEmergePoints[m_pos].GetPositionX(), possibleEmergePoints[m_pos].GetPositionY(),
                possibleEmergePoints[m_pos].GetPositionZ(), possibleEmergePoints[m_pos].GetOrientation());

            for (ObjectGuid uiGuid : m_dirtMounds)
            {
                if (Creature* pMound = ObjectAccessor::GetCreature(*me, uiGuid))
                {
                    if (pMound->IsAIEnabled())
                        pMound->AI()->DoAction(ACTION_MOVE_TO_OURO);

                    pMound->SetSpeed(MOVE_RUN, 4.f);
                    pMound->SetSpeed(MOVE_WALK, 4.f);

                    pMound->GetMotionMaster()->MovePoint(0, possibleEmergePoints[m_pos]);
                }
            }

            m_mEvents.ScheduleEvent(EVENT_EMERGE, 5000);
        }

        void HandleAfterEmerge()
        {
            DoCast(me, SPELL_SUMMON_BASE, true);
            DoCast(me, SPELL_GROUND_RUPTURE, true);

            if (!first)
                SummonScarabs();

            first = false;
        }

        void SummonScarabs()
        {
            for (int i = 0; i < 12; ++i)
            {
                float x = me->GetPositionX() + frand(-5.f, 5.f);
                float y = me->GetPositionY() + frand(-5.f, 5.f);
                float z = me->GetMap()->GetHeight(x, y, me->GetPositionZ());
                if (Creature* pCreature = me->SummonCreature(NPC_OURO_SCARAB, x, y, z, me->GetOrientation(), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3000))
                {
                    DoZoneInCombat(pCreature, 200.f);
                    if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 0))
                    {
                        pCreature->AddThreat(pTarget, 500000.f);
                    }
                }
            }
        }

        void SpellHitTarget(Unit* pVictim, const SpellInfo* pSpell) override
        {
            if (pVictim && pSpell->Id == SPELL_SANDBLAST)
            {
                if (me->getThreatManager().getThreat(pVictim))
                    me->getThreatManager().modifyThreatPercent(pVictim, -90);
            }
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (me->HasAura(SPELL_SUBMERGE))
                damage = 0;
        }

        void DoMeleeAttack()
        {
            if (me->GetVictim() && me->isAttackReady() && !me->HasUnitState(UNIT_STATE_CASTING) && me->IsWithinMeleeRange(me->GetVictim()))
            {
                me->resetAttackTimer();
                me->AttackerStateUpdate(me->GetVictim());
                m_uiSubmergeTimer = 6000;
            }
        }

        void UpdateAI(uint32 uiDiff) override
        {
            if (!UpdateVictim())
                return;

            if (m_uiSubmergeTimer <= uiDiff)
            {
                m_uiSubmergeTimer = 3000;

                if (!me->HasAura(SPELL_BERSERK))
                    Submerge();          
                else
                {
                    if (!me->HasUnitState(UNIT_STATE_CASTING))
                    {
                        if (Unit* pUnit = SelectTarget(SELECT_TARGET_RANDOM, 0))
                            DoCast(pUnit, SPELL_BOULDER);
                    }
                }
                
                return;
            }
            else if (!me->HasAura(SPELL_SUBMERGE))
                m_uiSubmergeTimer -= uiDiff;

            events.Update(uiDiff);
            m_mEvents.Update(uiDiff);

            if (uint32 eventId = m_mEvents.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_GROUND_RUPTURE:
                    HandleAfterEmerge();
                    break;
                case EVENT_END_SUBMERGE_PHASE:
                    HandleEndSubmerge();
                    break;
                case EVENT_EMERGE:
                    Emerge();
                    break;
                case EVENT_UNSUMMON_BASE:
                    UnsummonRockyBase();
                    // for (int i = 0; i < 5; ++i)
                    me->CastSpell(me, SPELL_SUMMON_MOUNDS, true);
                    break;
                case EVENT_SUMMON_MOUNDS:
                    for (int i = 0; i < 5; ++i)
                        me->SummonCreature(NPC_DIRT_MOUND, *me);
                    m_mEvents.ScheduleEvent(EVENT_SUMMON_MOUNDS, 45000);
                    m_mEvents.ScheduleEvent(EVENT_SUMMON_SCARABS, 10000);
                    break;
                case EVENT_SUMMON_SCARABS:
                    SummonScarabs();
                    break;
                }
            }

            if (!me->HasAura(SPELL_BERSERK) && HealthBelowPct(21))
            {
                DoCast(me, SPELL_BERSERK, true);
                events.CancelEvent(EVENT_SUBMERGE);
                m_mEvents.ScheduleEvent(EVENT_SUMMON_MOUNDS, 10000);

                m_uiSubmergeTimer = 10000;
                
                UnsummonRockyBase();
                me->SummonGameObject(180795, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation(), 0, 0, 0, 0);

                return;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 evId = events.ExecuteEvent())
            {
                switch (evId)
                {
                case EVENT_SAND_BLAST:
                    DoCastVictim(SPELL_SANDBLAST);
                    events.ScheduleEvent(EVENT_SAND_BLAST, 18000 + rand() % 6000);
                    break;
                case EVENT_SWEEP:
                    DoCast(SPELL_SWEEP);
                    events.ScheduleEvent(EVENT_SWEEP, 12000 + rand() % 6000);
                    m_uiSubmergeTimer = 7000;
                    break;
                case EVENT_SUBMERGE:
                    Submerge();
                    break;
                }
            }

            if (!me->HasAura(SPELL_SUBMERGE))
                DoMeleeAttack();
        }
    };

};

class npc_ouro_dirt_mound : public CreatureScript
{
public:
    npc_ouro_dirt_mound() : CreatureScript("npc_ouro_dirt_mound") {}

    class ai_impl : public ScriptedAI
    {
    public:
        ai_impl(Creature* pCreature) : ScriptedAI(pCreature)
        {
        }

        EventMap events;

        void Reset() override
        {
            events.ScheduleEvent(EVENT_EMERGE, 4000);
            me->AddAura(SPELL_DIRTMOUND_PASSIVE, me);
        }

        void DoAction(int32 iAction) override
        {
            if (iAction == ACTION_MOVE_TO_OURO)
            {
                events.CancelEvent(EVENT_EMERGE);
                me->GetMotionMaster()->Clear();
            }
        }

        void Move()
        {
            if (Creature* pOuro = GetClosestCreatureWithEntry(me, NPC_OURO, 200.f))
            {
                if (Unit* pTarget = pOuro->AI()->SelectTarget(SELECT_TARGET_RANDOM, 0))
                {
                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MovePoint(0, *pTarget);
                }
            }

            events.ScheduleEvent(EVENT_EMERGE, 5000 + rand() % 2000);
        }

        void UpdateAI(uint32 uiDiff) override
        {
            events.Update(uiDiff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_EMERGE:
                    Move();
                    break;
                }
            }
        }
    };

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return new ai_impl(pCreature);
    }
};

void AddSC_boss_ouro()
{
    new boss_ouro();

    new npc_ouro_dirt_mound();
}

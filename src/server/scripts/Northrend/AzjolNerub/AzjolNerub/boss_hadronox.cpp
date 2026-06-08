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

/*
* Comment: No Waves atm and the doors spells are crazy...
*
* When your group enters the main room (the one after the bridge), you will notice a group of 3 Nerubians.
* When you engage them, 2 more groups like this one spawn behind the first one - it is important to pull the first group back,
* so you don't aggro all 3. Hadronox will be under you, fighting Nerubians.
*
* This is the timed gauntlet - waves of non-elite spiders
* will spawn from the 3 doors located a little above the main room, and will then head down to fight Hadronox. After clearing the
* main room, it is recommended to just stay in it, kill the occasional non-elites that will attack you instead of the boss, and wait for
* Hadronox to make his way to you. When Hadronox enters the main room, she will web the doors, and no more non-elites will spawn.
*/

// low bot adds
/*(MovementMonsterSpline) (MovementSpline) [0] WayPoints: X: 609.1215 Y: 516.6875 Z: 696.4243
(MovementMonsterSpline) (MovementSpline) [1] WayPoints: X: 606.8715 Y: 514.1875 Z: 696.4243
(MovementMonsterSpline) (MovementSpline) [2] WayPoints: X: 605.6215 Y: 512.9375 Z: 695.4243
(MovementMonsterSpline) (MovementSpline) [3] WayPoints: X: 588.3715 Y: 511.4375 Z: 695.4243
(MovementMonsterSpline) (MovementSpline) [4] WayPoints: X: 585.1215 Y: 511.1875 Z: 697.1743*/

// before - from top of hadronox web until bottom
// Position: X: 563.4759 Y: 513.8127 Z: 697.2397
/* (MovementMonsterSpline) (MovementSpline) [0] WayPoints: X: 555.3229 Y: 518.8769 Z: 691.6501
(MovementMonsterSpline) (MovementSpline) [1] WayPoints: X: 553.8229 Y: 519.8769 Z: 690.4001
(MovementMonsterSpline) (MovementSpline) [2] WayPoints: X: 552.0729 Y: 520.6269 Z: 690.1501
(MovementMonsterSpline) (MovementSpline) [3] WayPoints: X: 540.5729 Y: 527.3769 Z: 688.1501
(MovementMonsterSpline) (MovementSpline) [4] WayPoints: X: 533.5729 Y: 531.3769 Z: 683.1501
(MovementMonsterSpline) (MovementSpline) [5] WayPoints: X: 530.3229 Y: 533.3769 Z: 680.6501
(MovementMonsterSpline) (MovementSpline) [6] WayPoints: X: 527.0729 Y: 535.1269 Z: 678.6501
(MovementMonsterSpline) (MovementSpline) [7] WayPoints: X: 526.3229 Y: 535.6269 Z: 678.4001
(MovementMonsterSpline) (MovementSpline) [8] WayPoints: X: 517.5729 Y: 540.6269 Z: 676.1501*/

#include "azjol_nerub.h"
#include "MoveSplineInit.h"

enum Spells
{
    SPELL_ACID_CLOUD                = 53400,
    H_SPELL_ACID_CLOUD              = 59419,
    SPELL_LEECH_POISON              = 53030,
    H_SPELL_LEECH_POISON            = 59417,
    SPELL_LEECH_POISON_HEAL         = 53800,
    SPELL_PIERCE_ARMOR              = 53418,
    SPELL_WEB_GRAB                  = 57731,
    H_SPELL_WEB_GRAB                = 59421,

    SPELL_TAUNT                     = 53798,

    EVENT_ACID_CLOUD                = 1,
    EVENT_LEECH_POISON,
    EVENT_PIERCE_ARMOR,
    EVENT_WEB_GRAB,
    EVENT_CHECK_DISTANCE,
};

class WebDoorEvent : public BasicEvent
{
public:
    WebDoorEvent(Creature* _me) : me(_me), BasicEvent() { }

    bool Execute(uint64, uint32) override
    {
        if (me->GetReactState() == REACT_AGGRESSIVE)
            return true;

        me->SetReactState(REACT_AGGRESSIVE);
        me->GetInstanceScript()->SetData(TYPE_HADRONOX_DENIED, 1);
        me->CastSpell(me, SPELL_WEB_FRONT_DOORS, true);
        if (me->IsAIEnabled())
            me->AI()->Talk(1, ObjectGuid::Empty, false, 300.f);
        return true;
    }
private:
    Creature* me;
};

class boss_hadronox : public CreatureScript
{
public:
    boss_hadronox() : CreatureScript("boss_hadronox") { }

    struct boss_hadronoxAI : public BossAI
    {
        boss_hadronoxAI(Creature* creature) : BossAI(creature, DATA_HADRONOX), bFirstTime(true), bPulledBeforeWebs(false) { }

        bool bFirstTime;
        bool bPulledBeforeWebs;
        bool inCombatWithPlayer;

        void DoAction(int32 iAction) override
        {
            switch (iAction)
            {
            case 1:
                MoveTopTunnel();
                break;
            case 2:
                MoveTopAndWeb();
                break;
            }
        }

        void Reset() override
        {
            me->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, 9.0f);
            me->SetFloatValue(UNIT_FIELD_COMBATREACH, 9.0f);

            _Reset();

            bFirstTime = false;
            bPulledBeforeWebs = false;
            inCombatWithPlayer = false;

            me->SetReactState(REACT_AGGRESSIVE);
            m_CombatTimer = 1000;

            if (GetData(TYPE_HADRONOX_DENIED) > 0)
            {
                // home pos
            }
        }

        void DamageTaken(Unit* attacker, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/)  override
        {
            if (attacker->IsCharmedOwnedByPlayerOrPlayer())
            {
                if (!inCombatWithPlayer)
                {
                    if (!bPulledBeforeWebs && instance->GetData(TYPE_HADRONOX_DENIED) == 0)
                    {
                        bPulledBeforeWebs = true;

                        me->SetReactState(REACT_AGGRESSIVE);
                    }
                    inCombatWithPlayer = true;
                    _EnterCombat();
                }
            }
        }

        void EnterEvadeMode() override
        {
            if (bPulledBeforeWebs)
            {
                me->CastSpell(me, SPELL_WEB_FRONT_DOORS, true);
                instance->SetData(TYPE_HADRONOX_DENIED, 1);
            }

            BossAI::EnterEvadeMode();
        }

        void EnterCombat(Unit* who) override
        {
            if (who->IsCharmedOwnedByPlayerOrPlayer())
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_ACID_CLOUD, urand(10000, 14000));
                events.ScheduleEvent(EVENT_LEECH_POISON, 3000 + rand32() % 3000);
                events.ScheduleEvent(EVENT_PIERCE_ARMOR, urand(1000, 3000));
                events.ScheduleEvent(EVENT_WEB_GRAB, urand(15000, 19000));
            }
            else
                events.ScheduleEvent(EVENT_LEECH_POISON, 3000);
        }

        void SpellHitTarget(Unit* pTarget, const SpellInfo* pSpellInfo) override
        {
            if (pSpellInfo->Id == SPELL_WEB_FRONT_DOORS)
            {
                pTarget->RemoveAura(53035);
                pTarget->RemoveAura(53036);
            }
        }

        void JustDied(Unit*) override
        {
            std::list<Creature*> m_lList;
            GetCreatureListWithEntryInGrid(m_lList, me, 23472, 300.f);

            for (Creature* creature : m_lList)
            {
                creature->AddAura(SPELL_WEB_FRONT_DOORS, creature);
                creature->RemoveAura(53035);
                creature->RemoveAura(53036);
            }

            _JustDied();
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_ACID_CLOUD:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 100.f, true), IsHeroic() ? H_SPELL_ACID_CLOUD : SPELL_ACID_CLOUD);
                    events.ScheduleEvent(EVENT_ACID_CLOUD, 20000 + rand32()%10000);
                    break;
                case EVENT_LEECH_POISON:
                    DoCast(IsHeroic() ? H_SPELL_LEECH_POISON : SPELL_LEECH_POISON);
                    events.ScheduleEvent(EVENT_LEECH_POISON, 11000 + rand32() % 5000);
                    break;
                case EVENT_PIERCE_ARMOR:
                    DoCastVictim(SPELL_PIERCE_ARMOR);
                    events.ScheduleEvent(EVENT_PIERCE_ARMOR, 8000);
                    break;
                case EVENT_WEB_GRAB:
                    DoCast(IsHeroic() ? H_SPELL_WEB_GRAB : SPELL_WEB_GRAB);
                    events.ScheduleEvent(EVENT_WEB_GRAB, 15000 + rand32() % 15000);
                    break;
            }
        }

        void CheckPlayersInThreatList()
        {
            m_CombatTimer = 1000;

            ThreatContainer::StorageType const& tList = me->getThreatManager().getThreatList();

            for (auto pRef : tList)
            {
                if (Unit* pTarget = ObjectAccessor::GetUnit(*me, pRef->getUnitGuid()))
                    if (pTarget->GetTypeId() == TYPEID_PLAYER)
                        return;
            }

            EnterEvadeMode();
        }

        void UpdateAI(uint32 uiDiff) override
        {
            if (!UpdateVictim())
                return;

            if (inCombatWithPlayer)
            {
                if (m_CombatTimer <= uiDiff)
                    CheckPlayersInThreatList();
                else
                    m_CombatTimer -= uiDiff;
            }

            events.Update(uiDiff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent(eventId);

            DoMeleeAttackIfReady();
        }

    private:
        uint32 m_CombatTimer;
        void MoveTopTunnel()
        {
            Movement::MoveSplineInit init(me);

            init.SetWalk(false);
            init.SetSmooth();
            
            for (int i = 0; i < 8; ++i)
            {
                G3D::Vector3 vc(aHadronoxEarlyWps[i].GetPositionX(), aHadronoxEarlyWps[i].GetPositionY(), aHadronoxEarlyWps[i].GetPositionZ());
                init.Path().push_back(vc);
            }
            init.Launch();
            Talk(0, ObjectGuid::Empty, false, 300.f);
        }

        void MoveTopAndWeb()
        {
            me->AttackStop();
            me->SetReactState(REACT_PASSIVE);
            me->GetMotionMaster()->MoveIdle();

            Movement::MoveSplineInit init(me);

            init.SetWalk(false);
            init.SetSmooth();
            
            for (int f = 0; f < 4; ++f)
            {
                G3D::Vector3 vc(aTopStairsWps[f].GetPositionX(), aTopStairsWps[f].GetPositionY(), aTopStairsWps[f].GetPositionZ());
                init.Path().insert(std::begin(init.Path()), vc);
            }

            for (int i = 0; i < 14; ++i)
            {
                G3D::Vector3 vc(aRegularWps[i].GetPositionX(), aRegularWps[i].GetPositionY(), aRegularWps[i].GetPositionZ());
                init.Path().insert(std::begin(init.Path()), vc);
            }

            init.Launch();
            me->m_Events.AddEvent(new WebDoorEvent(me), me->m_Events.CalculateTime(me->GetSplineDuration() + 1500), true, DEFAULT_BASIC_EVENT_ID + 883);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_hadronoxAI>(creature);
    }
};

class npc_anubar_nerubian : public ScriptedAI
{
public:
    npc_anubar_nerubian(Creature* pCreature) : ScriptedAI(pCreature), m_bBottomMob(false), instance(me->GetInstanceScript()), summons(me) {}

    void InitializeAI() override
    {
        m_bBottomMob = me->GetPositionZ() < 745.1f;
        m_bRightSideMob = me->GetPositionX() < 500.0f;

        Movement::MoveSplineInit mSpline(me);
        mSpline.SetWalk(false);
        if (Creature* pHadronox = GetHadronox())
            mSpline.SetFacing(pHadronox);
        mSpline.SetSmooth();

        if (m_bBottomMob)
        {
            for (int i = 0; i < 31; ++i)
            {
                G3D::Vector3 vc(aBotsideWpsFull[i].GetPositionX(), aBotsideWpsFull[i].GetPositionY(), aBotsideWpsFull[i].GetPositionZ());
                mSpline.Path().push_back(vc);
            }
        }
        else
        {
            for (int i = 0; i < 34; ++i)
            {
                G3D::Vector3 vc;
                if (m_bRightSideMob)
                    vc = G3D::Vector3(aRightSideWpsFull[i].GetPositionX(), aRightSideWpsFull[i].GetPositionY(), aRightSideWpsFull[i].GetPositionZ());
                else
                    vc = G3D::Vector3(aLeftSideWpsFull[i].GetPositionX(), aLeftSideWpsFull[i].GetPositionY(), aLeftSideWpsFull[i].GetPositionZ());
                mSpline.Path().push_back(vc);
            }
        }
        mSpline.Launch();    
        Reset();
    }

    void Reset()
    {
        summons.DespawnAll();
        events.Reset();
    }

    void JustSummoned(Creature* pSummoned) override
    {
        summons.Summon(pSummoned);
    }

    void SummonedCreatureDespawn(Creature* pSummoned) override
    {
        summons.Despawn(pSummoned);
    }

    void EnterEvadeMode() override
    {
        AttackStop();
        me->CombatStop();
        me->RemoveAllAurasOnEvade();
        me->DeleteThreatList();

        uint8 closest = 0;
        float m_dist = 100.f;
        if (m_bBottomMob)
        {
            for (int i = 0; i < 31; ++i)
            {
                float m_newDist = me->GetExactDist(&aBotsideWpsFull[i]);
                if (m_newDist < m_dist)
                {
                    m_dist = m_newDist;
                    closest = (uint8)i;
                }
            }

            if (closest >= 29)
                me->DespawnOrUnsummon(5000);
            else
            {
                Movement::MoveSplineInit mSpline(me);
                mSpline.SetWalk(false);
                if (Creature* pHadronox = GetHadronox())
                    mSpline.SetFacing(pHadronox);
                mSpline.SetSmooth();

                for (uint8 c = closest; c < 31; ++c)
                {
                    G3D::Vector3 vc(aBotsideWpsFull[c].GetPositionX(), aBotsideWpsFull[c].GetPositionY(), aBotsideWpsFull[c].GetPositionZ());
                    mSpline.Path().push_back(vc);
                }

                mSpline.Launch();
            }
        }
        else
        {
            for (int i = 0; i < 34; ++i)
            {
                float m_newDist = me->GetExactDist(m_bRightSideMob ? &aRightSideWpsFull[i] : &aLeftSideWpsFull[i]);
                if (m_newDist < m_dist)
                {
                    m_dist = m_newDist;
                    closest = (uint8)i;
                }
            }

            if (closest >= 32)
                me->DespawnOrUnsummon(5000);
            else
            {
                Movement::MoveSplineInit mSpline(me);
                mSpline.SetWalk(false);
                if (Creature* pHadronox = GetHadronox())
                    mSpline.SetFacing(pHadronox);
                mSpline.SetSmooth();

                for (uint8 c = closest; c < 34; ++c)
                {
                    G3D::Vector3 vc;
                    if (m_bRightSideMob)
                        vc = G3D::Vector3(aRightSideWpsFull[c].GetPositionX(), aRightSideWpsFull[c].GetPositionY(), aRightSideWpsFull[c].GetPositionZ());
                    else
                        vc = G3D::Vector3(aLeftSideWpsFull[c].GetPositionX(), aLeftSideWpsFull[c].GetPositionY(), aLeftSideWpsFull[c].GetPositionZ());
                    mSpline.Path().push_back(vc);
                }

                mSpline.Launch();
            }
        }
    }

protected:
    bool m_bBottomMob;
    bool m_bRightSideMob;
    InstanceScript* instance;
    EventMap events;
    SummonList summons;
    Creature* GetHadronox() const
    {
        return ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HADRONOX));
    }

    enum eSpells : uint32
    {
        SPELL_CRUSHING_WEBS         = 53322,
        SPELL_CRUSHING_WEBS_H       = 59347,
        SPELL_INFECTED_WOUND        = 53330,
        SPELL_INFECTED_WOUND_H      = 59348,
        SPELL_ANIMATE_BONES         = 53334,
        SPELL_SHADOW_BOLT           = 53333,
        SPELL_FIXATE                = 52537,
        SPELL_PUMMEL                = 53394,
        SPELL_PUMMEL_H              = 59344,
        SPELL_REND                  = 53317,
        SPELL_REND_H                = 59343
    };

    enum eEvents : uint32
    {
        EVENT_WEBS = 1,
        EVENT_WOUND,
        EVENT_BONES,
        EVENT_BOLT,
        EVENT_PUMMEL,
        EVENT_REND
    };
};

class npc_anubar_champion : public CreatureScript
{
public:
    npc_anubar_champion() : CreatureScript("npc_anubar_champion") {}

    class ai_impl : public npc_anubar_nerubian
    {
    public:
        ai_impl(Creature* pCreature) : npc_anubar_nerubian(pCreature) {}

        void EnterCombat(Unit*) override
        {
            events.ScheduleEvent(EVENT_REND, 5000 + rand32() % 5000);
            events.ScheduleEvent(EVENT_PUMMEL, 5000 + rand32() % 5000);
        }

        void UpdateAI(uint32 uiDiff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(uiDiff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_REND:
                    DoCastVictim(IsHeroic() ? SPELL_REND_H : SPELL_REND);
                    events.Repeat(10000 + rand32() % 11000);
                    break;
                case EVENT_PUMMEL:
                    DoCastVictim(IsHeroic() ? SPELL_PUMMEL_H : SPELL_PUMMEL);
                    events.Repeat(10000 + rand32() % 5000);
                    break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return GetInstanceAI<ai_impl>(pCreature);
    }
};

class npc_anubar_cryptfiend : public CreatureScript
{
public:
    npc_anubar_cryptfiend() : CreatureScript("npc_anubar_cryptfiend") {}

    class ai_impl : public npc_anubar_nerubian
    {
    public:
        ai_impl(Creature* pCreature) : npc_anubar_nerubian(pCreature) {}

        void EnterCombat(Unit*) override
        {
            events.ScheduleEvent(EVENT_WEBS, 5000 + rand32() % 5000);
            events.ScheduleEvent(EVENT_WOUND, 5000 + rand32() % 5000);
        }

        void UpdateAI(uint32 uiDiff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(uiDiff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_WEBS:
                    DoCastVictim(IsHeroic() ? SPELL_CRUSHING_WEBS_H : SPELL_CRUSHING_WEBS);
                    events.Repeat(10000 + rand32() % 16000);
                    break;
                case EVENT_WOUND:
                    DoCastVictim(IsHeroic() ? SPELL_INFECTED_WOUND_H : SPELL_INFECTED_WOUND);
                    events.Repeat(10000 + rand32() % 10000);
                    break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return GetInstanceAI<ai_impl>(pCreature);
    }
};

class npc_anubar_necromancer : public CreatureScript
{
public:
    npc_anubar_necromancer() : CreatureScript("npc_anubar_necromancer") {}

    class ai_impl : public npc_anubar_nerubian
    {
    public:
        ai_impl(Creature* pCreature) : npc_anubar_nerubian(pCreature) {}

        void EnterCombat(Unit*) override
        {
            events.ScheduleEvent(EVENT_BOLT, 200);
            events.ScheduleEvent(EVENT_BONES, 10000 + rand32() % 5000);
        }

        bool CanBolt(Unit* pVictim) const
        {
            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_SHADOW_BOLT);
            int32 mana = me->GetPower(POWER_MANA);

            if (me->GetDistance(*pVictim) > spellInfo->GetMaxRange(true) ||
                me->GetDistance(*pVictim) < spellInfo->GetMinRange(true) ||
                !me->IsWithinLOSInMap(pVictim) ||
                mana < spellInfo->CalcPowerCost(me, spellInfo->GetSchoolMask()))
                return false;

            return true;
        }

        void HandleLightningBolt(Unit* pVictim)
        {
            if (!CanBolt(pVictim))
            {
                if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE))
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
                    me->GetMotionMaster()->MoveChase(pVictim);
                }

                events.ScheduleEvent(EVENT_BOLT, 500);
            }
            else
            {
                me->StopMoving();
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
                DoCast(pVictim, SPELL_SHADOW_BOLT);
                events.ScheduleEvent(EVENT_BOLT, 2200);
            }
        }

        void UpdateAI(uint32 uiDiff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(uiDiff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_BOLT:
                    if (me->GetVictim())
                        HandleLightningBolt(me->GetVictim());
                    break;
                case EVENT_BONES:
                    DoCastVictim(SPELL_ANIMATE_BONES);
                    events.Repeat(18000 + rand32() % 10000);
                    break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return GetInstanceAI<ai_impl>(pCreature);
    }
};

class spell_hadronox_leech_poison : public SpellScriptLoader
{
public:
    spell_hadronox_leech_poison() : SpellScriptLoader("spell_hadronox_leech_poison") { }

    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl);

        void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_DEATH)
                if (GetCaster() && GetCaster()->IsAlive())
                    GetCaster()->CastSpell(GetCaster(), SPELL_LEECH_POISON_HEAL, true);
        }

        void Register() override
        {
            AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_LEECH, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_script_impl();
    }
};

class spell_hadronox_summon_periodic : public SpellScriptLoader
{
public:
    spell_hadronox_summon_periodic() : SpellScriptLoader("spell_hadronox_summon_periodic") {}

    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl);

        void HandleEffectCalcPeriodic(AuraEffect const * /*aurEff*/, bool& isPeriodic, int32& amplitude)
        {
            isPeriodic = true;
            amplitude = 5 * IN_MILLISECONDS;
        }

        void HandleEffectPeriodic(AuraEffect const*)
        {
            if (Unit* pCaster = GetUnitOwner())
            {
                if (GetSpellInfo()->Id == 53036)
                {
                    if (Creature* pCreature = pCaster->SummonCreature(NPC_EVENT_NECROMANCER, *pCaster, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 45000))
                        pCreature->setActive(true);
                }
                else
                {
                    if (Creature* pCreature = pCaster->SummonCreature(urand(0,1) ? NPC_EVENT_CHAMPION : NPC_EVENT_CRYPTFIEND, *pCaster, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 45000))
                        pCreature->setActive(true);
                }
            }
        }

        void Register() override
        {
            DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(aura_impl::HandleEffectCalcPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_impl::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_impl();
    }
};

class achievement_hadronox_denied : public AchievementCriteriaScript
{
public:
    achievement_hadronox_denied() : AchievementCriteriaScript("achievement_hadronox_denied") { }

private:
    bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
    {
        if (target && target->GetInstanceScript())
            return !target->GetInstanceScript()->GetData(TYPE_HADRONOX_DENIED);

        return false;
    }
};

void AddSC_boss_hadronox()
{
    new boss_hadronox();

    new npc_anubar_champion();
    new npc_anubar_cryptfiend();
    new npc_anubar_necromancer();

    new spell_hadronox_leech_poison();
    new spell_hadronox_summon_periodic();

    new achievement_hadronox_denied();
}

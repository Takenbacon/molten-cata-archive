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
SDName: boss_alar
SD%Complete: 95
SDComment:
SDCategory: Tempest Keep, The Eye
EndScriptData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "the_eye.h"
#include "SpellInfo.h"
#include "MoveSplineInit.h"

enum Spells
{
    SPELL_FLAME_BUFFET           = 34121, // Flame Buffet - every 1, 5 secs in phase 1 if there is no victim in melee range and after Dive Bomb in phase 2 with same conditions
    SPELL_FLAME_QUILLS           = 34229, // Randomly after changing position in phase after watching tons of movies, set probability 20%
    SPELL_REBIRTH                = 34342, // Rebirth - beginning of second phase(after losing all health in phase 1)
    SPELL_REBIRTH_2              = 35369, // Rebirth(another, without healing to full HP) - after Dive Bomb in phase 2
    SPELL_EMBER_BLAST_ALAR       = 34341,
    SPELL_MELT_ARMOR             = 35410, // Melt Armor - every 60 sec in phase 2
    SPELL_CHARGE                 = 35412, // Charge - 30 sec cooldown
    SPELL_DIVE_BOMB_VISUAL       = 35367, // Bosskillers says 30 sec cooldown, wowwiki says 30 sec colldown, DBM and BigWigs addons says ~47 sec
    SPELL_DIVE_BOMB              = 35181, // after watching tonns of movies, set cooldown to 40+rand()%5.
    SPELL_BERSERK                = 45078, // 10 minutes after phase 2 starts(id is wrong, but proper id is unknown)

    CREATURE_EMBER_OF_ALAR       = 19551, // Al'ar summons one Ember of Al'ar every position change in phase 1 and two after Dive Bomb. Also in phase 2 when Ember of Al'ar dies, boss loses 3% health.
    SPELL_EMBER_BLAST            = 34133, // When Ember of Al'ar dies, it casts Ember Blast

    CREATURE_FLAME_PATCH_ALAR    = 20602, // Flame Patch - every 30 sec in phase 2
    SPELL_FLAME_PATCH            = 35380, //
};

enum eEvents : uint32
{
    EVENT_NEXT_PLATFORM     = 1,
    EVENT_FLAME_QUILLS,
    EVENT_MIDDLE,
    EVENT_TRANSITION,
    EVENT_VISIBLE,
    EVENT_CHARGESOMEONE,
    EVENT_FLAME_PATCH,
    EVENT_DIVE_BOMB,
    EVENT_MELT_ARMOR,
    EVENT_DIVE_BOMB_CAST,
    EVENT_DIVE_BOMB_LAUNCH,
    EVENT_DIVE_BOMB_END,
    EVENT_DIVE_BOMB_MODEL,
    EVENT_BERSERK,
};

enum Phases : uint8
{
    PHASE_1,
    PHASE_TRANSITION,
    PHASE_2
};

static const Position aCenterCoords = { 330.34f, -1.1f, 42.86f };
static const Position aPhase2Coords = { 333.589f, -0.768249f, -2.38949f, 2.32376f };
static const Position aPlatforms[4] = 
{ 
    { 335.63f, 59.48f, 17.93f, 1.83f }, // left
    { 388.75f, 31.73f, 20.26f, 4.62f }, // top left
    { 388.79f, -33.10f, 20.26f, 4.85f },// top right
    { 332.72f, -61.15f, 17.97f, 3.6f }, // right
};
static const Position aP2Forbidden[18] = 
{
    { 422.083f, 23.279f, 20.1795f },
    { 412.892f, 45.4676f, 20.1799f },
    { 398.272f, 64.5214f, 20.1794f },
    { 379.218f, 79.1419f, 19.8359f },
    { 357.029f, 88.3328f, 20.0122f },
    { 333.218f, 91.4676f, 20.3589f },
    { 309.407f, 88.3328f, 20.1796f },
    { 287.218f, 79.1419f, 20.1796f },
    { 268.164f, 64.5214f, 20.1797f },
    { 253.544f, 45.4676f, 20.1798f },
    { 244.353f, 23.279f, 21.2296f },
    { 241.218f, -0.5324f, 27.1245f },
    { 244.353f, -24.3438f, 20.8583f },
    { 253.544f, -46.5324f, 20.1799f },
    { 268.164f, -65.5862f, 20.1798f },
    { 412.892f, -46.5324f, 20.1797f },
    { 422.083f, -24.3438f, 20.1794f },
    { 425.218f, -0.5324f, 20.1794f }
};

class boss_alar : public CreatureScript
{
    public:
        boss_alar() : CreatureScript("boss_alar") { }

        struct boss_alarAI : public BossAI
        {
            boss_alarAI(Creature* creature) : BossAI(creature, DATA_ALAR), m_phase(PHASE_1), m_bReversePlatforms(false), m_bDiveBomb(false), m_currentPlatform(0)
            {
            }

            bool m_bReversePlatforms;
            bool m_bIsMoving;
            bool m_bDiveBomb;

            uint8 m_currentPlatform;
            uint8 m_phase;

            EventMap m_mEvents;

            void Reset() override
            {
                _Reset();

                me->SetFloatValue(UNIT_FIELD_COMBATREACH, 15.f);
                me->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, 20.f);
                me->SetVisible(true);
                me->SetDisplayId(me->GetNativeDisplayId());
                me->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_FIRE, true);
                me->SetDisableGravity(true);
                me->SetCanFly(true);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                me->setActive(false);
                me->SetSpeed(MOVE_FLIGHT, 2.5f);
                me->SetSpeed(MOVE_RUN, 2.5f);

                m_phase = PHASE_1;
                m_bReversePlatforms = false;
                m_bDiveBomb = false;
                m_currentPlatform = 0;

                CreatePath();

                summons.DespawnAll();
                m_mEvents.Reset();
            }

            void JustReachedHome() override
            {
                CreatePath();
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (m_phase == PHASE_1)
                {
                    if (damage >= me->GetHealth())
                    {
                        me->SetHealth(1);
                        damage = 0;

                        if (m_bIsMoving)
                            return;

                        m_phase = PHASE_TRANSITION;

                        events.Reset();

                        me->RemoveAllAurasOnEvade();
                        me->GetMotionMaster()->MoveIdle();
                        me->SetTarget(ObjectGuid::Empty);
                        DoCast(me, SPELL_EMBER_BLAST_ALAR, true);
                        me->SetStandState(UNIT_STAND_STATE_DEAD);

                        me->SetVisible(false);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                        me->NearTeleportTo(aPhase2Coords.GetPositionX(), aPhase2Coords.GetPositionY(), aPhase2Coords.GetPositionZ(), aPhase2Coords.GetOrientation());
                        me->SetFullHealth();
                        events.ScheduleEvent(EVENT_VISIBLE, 9000);
                        events.ScheduleEvent(EVENT_TRANSITION, 10000);
                    }
                }
                else if (m_phase == PHASE_TRANSITION)
                {
                    damage = 0;
                }
                else
                {
                    if (m_bDiveBomb)
                    {
                        if (damage >= me->GetHealth())
                        {
                            me->SetHealth(1);
                            damage = 0;
                        }
                    }
                }
            }

            void MoveToPlatform(bool middle = false)
            {
                m_bIsMoving = true;
                me->SetTarget(ObjectGuid::Empty);

                if (me->GetPositionZ() < 30.f)
                {
                    if (Creature* pEmber = me->SummonCreature(CREATURE_EMBER_OF_ALAR, *me, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 12000))
                    {
                        pEmber->SetCanFly(true);
                        pEmber->SetDisableGravity(true);
                        DoZoneInCombat(pEmber);
                    }
                }

                if (middle)
                {
                    events.CancelEvent(EVENT_NEXT_PLATFORM);
                    me->GetMotionMaster()->MovePoint(4, aCenterCoords, false);
                    return;
                }

                me->GetMotionMaster()->MovePoint(m_currentPlatform, aPlatforms[m_currentPlatform], false);
            }

            void MovementInform(uint32 uiType, uint32 uiPointId) override
            {
                if (uiType != POINT_MOTION_TYPE)
                    return;

                if (uiPointId <= 3)
                {
                    if (me->GetVictim())
                        me->SetTarget(me->GetVictim()->GetGUID());
                    m_bIsMoving = false;
                    events.ScheduleEvent(EVENT_NEXT_PLATFORM, 24000 + rand32() % 8000);

                    m_bReversePlatforms ? --m_currentPlatform : ++m_currentPlatform;
                }
                else if (uiPointId == 4)
                {
                    m_bReversePlatforms = urand(0, 1);
                    m_currentPlatform = m_bReversePlatforms ? 3 : 0;

                    events.ScheduleEvent(EVENT_FLAME_QUILLS, 1000);
                    events.ScheduleEvent(EVENT_NEXT_PLATFORM, 11100);
                    events.ScheduleEvent(EVENT_MIDDLE, 131100 + rand32() % 14000);
                }
                else if (uiPointId == 5)
                {
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);

                    m_mEvents.ScheduleEvent(EVENT_DIVE_BOMB_CAST, 1000);
                    m_mEvents.ScheduleEvent(EVENT_DIVE_BOMB_MODEL, 3000);
                    m_mEvents.ScheduleEvent(EVENT_DIVE_BOMB_LAUNCH, 6000);
                    m_mEvents.ScheduleEvent(EVENT_DIVE_BOMB_END, 10000);
                }
            }

            void ScheduleTasks() override
            {
                events.ScheduleEvent(EVENT_MIDDLE, 120000 + rand32() % 14000);
                MoveToPlatform();
            }

            void JustSummoned(Creature* summon) override
            {
                summons.Summon(summon);
            }

            void SummonedCreatureDespawn(Creature* summon) override
            {
                summons.Despawn(summon);
            }

            void MoveInLineOfSight(Unit* /*who*/) override { }

            void AttackStart(Unit* who) override
            {
                if (m_phase == PHASE_1)
                    AttackStartNoMove(who);
                else if (m_phase == PHASE_TRANSITION)
                    return;
                else
                    ScriptedAI::AttackStart(who);
            }

            void DoAction(int32 iAction)
            {
                if (iAction == 3)
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                    m_phase = PHASE_2;

                    if (me->GetVictim())
                        me->GetMotionMaster()->MoveChase(me->GetVictim());

                    events.ScheduleEvent(EVENT_DIVE_BOMB, 20000 + rand32() % 20000);
                    events.ScheduleEvent(EVENT_FLAME_PATCH, 5000);
                    events.ScheduleEvent(EVENT_MELT_ARMOR, 15000);
                    events.ScheduleEvent(EVENT_CHARGESOMEONE, 18000 + rand32() % 8000);
                    m_mEvents.ScheduleEvent(EVENT_BERSERK, 10 * MINUTE*IN_MILLISECONDS);

                    for (int i = 0; i < 18; ++i)
                        me->SummonCreature(CREATURE_FLAME_PATCH_ALAR, aP2Forbidden[i]);
                }
                else if (iAction == 4)
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                    m_bDiveBomb = false;

                    if (me->GetVictim())
                        me->GetMotionMaster()->MoveChase(me->GetVictim());
                }
            }

            void SpellHit(Unit*, const SpellInfo* spell) override
            {
                if (spell->Id == SPELL_DIVE_BOMB_VISUAL)
                {
                    me->SetDisplayId(11686);
                }
            }

            void UpdateAI(uint32 uiDiff) override
            {
                if (!me->IsInCombat())
                    return;
                else if (me->getThreatManager().isThreatListEmpty())
                {
                    EnterEvadeMode();
                    return;
                }

                if (!m_bDiveBomb)
                    events.Update(uiDiff);

                m_mEvents.Update(uiDiff);

                switch (m_mEvents.ExecuteEvent())
                {
                case EVENT_DIVE_BOMB_CAST:
                    DoCast(SPELL_DIVE_BOMB_VISUAL);
                    break;
                case EVENT_DIVE_BOMB_LAUNCH:
                    me->RemoveAurasDueToSpell(SPELL_DIVE_BOMB_VISUAL);
                    if (Unit* pUnit = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.f, true))
                    {
                        DoCast(pUnit, SPELL_DIVE_BOMB);
                        me->MonsterMoveWithSpeed(pUnit->GetPositionX(), pUnit->GetPositionY(), pUnit->GetPositionZ(), 25.f);
                    }
                    else
                        EnterEvadeMode();
                    break;
                case EVENT_DIVE_BOMB_END:
                    me->SetDisplayId(me->GetNativeDisplayId());
                    DoCast(SPELL_REBIRTH_2);
                    events.ScheduleEvent(EVENT_DIVE_BOMB, 30000 + rand32() % 10000);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, 4), me->m_Events.CalculateTime(2200));
                    break;
                case EVENT_DIVE_BOMB_MODEL:
                    me->SetDisplayId(11686);
                    break;
                case EVENT_BERSERK:
                    DoCast(me, 26662, true);
                    break;
                }

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                    case EVENT_MIDDLE:
                        MoveToPlatform(true);
                        break;
                    case EVENT_NEXT_PLATFORM:
                        MoveToPlatform();
                        break;
                    case EVENT_FLAME_QUILLS:
                        DoCast(SPELL_FLAME_QUILLS);
                        break;
                    case EVENT_VISIBLE:
                        me->SetVisible(true);
                        break;
                    case EVENT_TRANSITION:
                        me->RemoveAurasDueToSpell(SPELL_EMBER_BLAST_ALAR);
                        me->SetStandState(UNIT_STAND_STATE_STAND);
                        DoCast(SPELL_REBIRTH);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, 3), me->m_Events.CalculateTime(2200));
                        break;
                    case EVENT_DIVE_BOMB:
                        m_bDiveBomb = true;
                        me->GetMotionMaster()->Clear();
                        me->GetMotionMaster()->MovePoint(5, aCenterCoords);
                        break;
                    case EVENT_MELT_ARMOR:
                        DoCastVictim(SPELL_MELT_ARMOR);
                        events.ScheduleEvent(EVENT_MELT_ARMOR, 50000 + rand32() % 10000);
                        break;
                    case EVENT_FLAME_PATCH:
                        if (Unit* pUnit = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                            me->SummonCreature(CREATURE_FLAME_PATCH_ALAR, *pUnit);
                        events.ScheduleEvent(EVENT_FLAME_PATCH, 7000 + rand32() % 4000);
                        break;
                    case EVENT_CHARGESOMEONE:
                        if (Unit* pUnit = SelectTarget(SELECT_TARGET_RANDOM, 0, -13.f, true))
                            DoCast(pUnit, SPELL_CHARGE);
                        events.ScheduleEvent(EVENT_CHARGESOMEONE, 25000 + rand32() % 10000);
                        break;
                    }
                }

                switch (m_phase)
                {
                case PHASE_1:
                    if (!m_bIsMoving)
                        DoMeleeAttackIfReady();
                    break;
                case PHASE_TRANSITION:
                    break;
                case PHASE_2:
                    if (!m_bDiveBomb)
                        DoMeleeAttackIfReady();
                    break;
                }
            }

            void DoMeleeAttackIfReady()
            {
                if (me->isAttackReady() && !me->IsNonMeleeSpellCasted(false))
                {
                    if (me->IsWithinMeleeRange(me->GetVictim()))
                    {
                        me->AttackerStateUpdate(me->GetVictim());
                        me->setAttackTimer(BASE_ATTACK, 2000);
                        me->resetAttackTimer();
                    }
                    else if (m_phase == PHASE_1)
                    {
                        DoCast(me, SPELL_FLAME_BUFFET, true);
                        me->setAttackTimer(BASE_ATTACK, 1500);
                    }
                }
            }

            void CreatePath()
            {
                bool m_bClockwise = urand(0, 1);

                Movement::MoveSplineInit m_splineInit(me);

                for (int i = 0; i < 16; ++i)
                {
                    Position pos;

                    pos.Relocate(aCenterCoords.m_positionX + 75 * cos(i * M_PI / 8), aCenterCoords.m_positionY + 75 * sin(i * M_PI / 8), aCenterCoords.m_positionZ);

                    G3D::Vector3 vertice(pos.m_positionX, pos.m_positionY, pos.m_positionZ);
                    m_bClockwise ? m_splineInit.Path().insert(std::end(m_splineInit.Path()), vertice) : m_splineInit.Path().insert(std::begin(m_splineInit.Path()), vertice);
                }

                m_splineInit.SetVelocity(18.f);
                m_splineInit.SetSmooth();
                m_splineInit.SetCyclic();
                m_splineInit.SetEnterCycle();
                m_splineInit.SetFly();
                m_splineInit.Launch();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<boss_alarAI>(creature);
        }
};

class npc_ember_of_alar : public CreatureScript
{
    public:
        npc_ember_of_alar() : CreatureScript("npc_ember_of_alar") { }

        struct npc_ember_of_alarAI : public ScriptedAI
        {
            npc_ember_of_alarAI(Creature* creature) : ScriptedAI(creature)
            {
                Initialize();
                instance = creature->GetInstanceScript();
                creature->SetDisableGravity(true);
                creature->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_FIRE, true);
            }

            void Initialize()
            {
                toDie = false;
            }

            InstanceScript* instance;
            bool toDie;

            void Reset() override
            {
                Initialize();
                DoCast(37745);
            }

            void EnterEvadeMode() override
            {
                me->setDeathState(JUST_DIED);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth() && attacker != me && !toDie)
                {
                    damage = 0;
                    DoCast(me, SPELL_EMBER_BLAST, true);
                    me->SetDisplayId(11686);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                    if (instance->GetBossState(DATA_ALAR) == IN_PROGRESS)
                    {
                        if (Unit* Alar = ObjectAccessor::GetUnit(*me, instance->GetGuidData(DATA_ALAR)))
                        {
                            int32 AlarHealth = int32(Alar->GetHealth()) - int32(Alar->CountPctFromMaxHealth(2));
                            if (AlarHealth > 0)
                                Alar->SetHealth(AlarHealth);
                            else
                                Alar->SetHealth(1);
                        }
                    }
                    toDie = true;
                }
            }

            void UpdateAI(uint32 /*diff*/) override
            {
                if (!UpdateVictim())
                    return;

                if (toDie)
                {
                    me->DealDamage(me, me->GetHealth(), NULL, DIRECT_DAMAGE, SPELL_SCHOOL_MASK_NORMAL, NULL, false);
                    //me->SetVisibility(VISIBILITY_OFF);
                }

                DoMeleeAttackIfReady();
            }

        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<npc_ember_of_alarAI>(creature);
        }
};

class npc_flame_patch_alar : public CreatureScript
{
    public:
        npc_flame_patch_alar() : CreatureScript("npc_flame_patch_alar") { }

        struct npc_flame_patch_alarAI : public ScriptedAI
        {
            npc_flame_patch_alarAI(Creature* creature) : ScriptedAI(creature) { }
            void Reset() override { }
            void EnterCombat(Unit* /*who*/) override { }
            void AttackStart(Unit* /*who*/) override { }
            void MoveInLineOfSight(Unit* /*who*/) override { }

            void UpdateAI(uint32 /*diff*/) override { }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_flame_patch_alarAI(creature);
        }
};

class spell_alar_dive_bomb : public SpellScriptLoader
{
public:
    spell_alar_dive_bomb() : SpellScriptLoader("spell_alar_dive_bomb") {}

    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl);

        void HandleEffectApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if (Creature* pOwner = GetOwner()->ToCreature())
                pOwner->SetDisplayId(11686);
        }

        void Register() override
        {
            OnEffectApply += AuraEffectApplyFn(aura_impl::HandleEffectApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_impl();
    }
};

class spell_alar_dive_bomb_damage : public SpellScriptLoader
{
public:
    spell_alar_dive_bomb_damage() : SpellScriptLoader("spell_alar_dive_bomb_damage") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void HandleEffectHit(SpellEffIndex /*effIdx*/)
        {
            if (Unit* pCaster = GetCaster())
            {
                WorldLocation* loc = GetHitDest();
                for (int i = 0; i < 2; ++i)
                {
                    Position pos = pCaster->GetRandomPoint(loc->GetPosition(), frand(2.f, 6.f));
                    pCaster->SummonCreature(CREATURE_EMBER_OF_ALAR, pos);
                }
            }
        }

        void Register()
        {
            OnEffectHit += SpellEffectFn(spell_impl::HandleEffectHit, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

void AddSC_boss_alar()
{
    new boss_alar();
    new npc_ember_of_alar();
    new npc_flame_patch_alar();

    new spell_alar_dive_bomb(); // 35367
    new spell_alar_dive_bomb_damage(); // 35181
}

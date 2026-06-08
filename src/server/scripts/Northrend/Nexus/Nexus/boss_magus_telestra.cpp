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

#include "GameEventMgr.h"
#include "ScriptedCreature.h"
#include "nexus.h"

enum Spells
{
    SPELL_ICE_NOVA                                  = 47772,
    H_SPELL_ICE_NOVA                                = 56935,
    SPELL_FIREBOMB                                  = 47773,
    H_SPELL_FIREBOMB                                = 56934,
    SPELL_GRAVITY_WELL                              = 47756,
    SPELL_TELESTRA_BACK                             = 47714,

    SPELL_FIRE_MAGUS_VISUAL                         = 47705,
    SPELL_FROST_MAGUS_VISUAL                        = 47706,
    SPELL_ARCANE_MAGUS_VISUAL                       = 47704,

    SPELL_SUMMON_TELESTRA_CLONES                    = 47710,
    SPELL_SUMMON_CLONE_START                        = 47707,
    SPELL_SUMMON_CLONE_END                          = SPELL_SUMMON_TELESTRA_CLONES,

    SPELL_CLONE_DIES_FIRE                           = 47711,
    SPELL_CLONE_DIES_FROST                          = 47712,
    SPELL_CLONE_DIES_ARCANE                         = 47713
};

enum Creatures
{
    NPC_FIRE_MAGUS                                = 26928,
    NPC_FROST_MAGUS                               = 26930,
    NPC_ARCANE_MAGUS                              = 26929
};

enum Yells
{
    SAY_AGGRO                                     = 0,
    SAY_KILL                                      = 1,
    SAY_DEATH                                     = 2,
    SAY_MERGE                                     = 3,
    SAY_SPLIT                                     = 4
};

enum Misc
{
    ACTION_MAGUS_DEAD                             = 1,
    DATA_SPLIT_PERSONALITY                        = 2,

    SPELL_WEAR_CHRISTMAS_HAT                      = 61400,
    GAME_EVENT_WINTER_VEIL                        = 2,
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

Position const CenterOfRoom = { 504.80f, 89.07f, -16.12f, 6.27f };

class boss_magus_telestra : public CreatureScript
{
public:
    boss_magus_telestra() : CreatureScript("boss_magus_telestra") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_magus_telestraAI>(creature);
    }

    struct boss_magus_telestraAI : public BossAI
    {
        boss_magus_telestraAI(Creature* creature) : BossAI(creature, DATA_MAGUS_TELESTRA)
        {
            Initialize();
        }

        enum Events
        {
            EVENT_ICE_NOVA = 1,
            EVENT_FIRE_BOMB,
            EVENT_GRAVITY_WELL,
            EVENT_APPEAR,
            EVENT_SPLIT_PERSONALITY_ACH_TIMER,
        };

        bool splitPersonalityTimer;
        bool isSplit;

        uint8 phase;
        uint8 splitCount;

        void Initialize()
        {
            phase = 0;
            splitCount = 0;
            splitPersonalityTimer = true;
            isSplit = false;
        }

        void Reset() override
        {
            _Reset();
            Initialize();

            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            me->SetVisible(true);
            SetCombatMovement(true);
            SetEquipmentSlots(true);

            if (IsHeroic() && sGameEventMgr->IsActiveEvent(GAME_EVENT_WINTER_VEIL) && !me->HasAura(SPELL_WEAR_CHRISTMAS_HAT))
                me->AddAura(SPELL_WEAR_CHRISTMAS_HAT, me);
        }

        void AttackStart(Unit* pWho) override
        {
            if (CanBolt(pWho))
                AttackStartNoMove(pWho);
            else
                ScriptedAI::AttackStart(pWho);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            Talk(SAY_AGGRO);
            _EnterCombat();
        }

        void EnterEvadeMode() override
        {
            me->SetFullHealth();
            BossAI::EnterEvadeMode();
        }

        void ScheduleTasks() override
        {
            events.ScheduleEvent(EVENT_ICE_NOVA, 7000);
            events.ScheduleEvent(EVENT_FIRE_BOMB, 0);
            events.ScheduleEvent(EVENT_GRAVITY_WELL, 15000);
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
            case EVENT_ICE_NOVA:
                DoCast(SelectTarget(SELECT_TARGET_RANDOM), DUNGEON_MODE(SPELL_ICE_NOVA, H_SPELL_ICE_NOVA));
                events.ScheduleEvent(EVENT_ICE_NOVA, 18000);
                break;
            case EVENT_FIRE_BOMB:
                HandleFireBomb(SelectTarget(SELECT_TARGET_TOPAGGRO));
                break;
            case EVENT_GRAVITY_WELL:
                DoCast(SPELL_GRAVITY_WELL);
                events.ScheduleEvent(EVENT_GRAVITY_WELL, 25000);
                break;
            case EVENT_APPEAR:
                DoCast(me, SPELL_TELESTRA_BACK);
                break;
            case EVENT_SPLIT_PERSONALITY_ACH_TIMER:
                splitPersonalityTimer = false;
                break;
            }
        }

        bool CanBolt(Unit* pVictim) const
        {
            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_FIREBOMB);
            int32 mana = me->GetPower(POWER_MANA);

            if (me->GetDistance(*pVictim) > spellInfo->GetMaxRange(true) ||
                me->GetDistance(*pVictim) < spellInfo->GetMinRange(true) ||
                !me->IsWithinLOSInMap(pVictim) ||
                mana < spellInfo->CalcPowerCost(me, spellInfo->GetSchoolMask()))
                return false;

            return true;
        }

        void HandleFireBomb(Unit* pVictim)
        {
            if (!CanBolt(pVictim))
            {
                if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE))
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
                    me->GetMotionMaster()->MoveChase(pVictim);
                }

                events.ScheduleEvent(EVENT_FIRE_BOMB, 500);
            }
            else
            {
                me->GetMotionMaster()->Clear();
                me->StopMoving();
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
                DoCast(pVictim, DUNGEON_MODE(SPELL_FIREBOMB, H_SPELL_FIREBOMB));
                events.ScheduleEvent(EVENT_FIRE_BOMB, 2200);
            }
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(SAY_DEATH);
            _JustDied();
        }

        void KilledUnit(Unit* who) override
        {
            if (who->GetTypeId() == TYPEID_PLAYER)
                Talk(SAY_KILL);
        }

        uint32 GetData(uint32 type) const override
        {
            return splitPersonalityTimer;
        }

        void JustSummoned(Creature* pSummoned) override
        {
            summons.Summon(pSummoned);

            switch (pSummoned->GetEntry())
            {
            case NPC_FIRE_MAGUS:
                pSummoned->AddAura(SPELL_FIRE_MAGUS_VISUAL, pSummoned);
                break;
            case NPC_ARCANE_MAGUS:
                pSummoned->AddAura(SPELL_ARCANE_MAGUS_VISUAL, pSummoned);
                break;
            case NPC_FROST_MAGUS:
                pSummoned->AddAura(SPELL_FROST_MAGUS_VISUAL, pSummoned);
                break;
            default:
                break;
            }
        }

        void SummonedCreatureDies(Creature* pSummoned, Unit* /*killer*/) override
        {
            --splitCount;

            if (splitCount == 2 && splitPersonalityTimer)
                events.ScheduleEvent(EVENT_SPLIT_PERSONALITY_ACH_TIMER, 5000);


            if (!splitCount)
            {
                events.CancelEvent(EVENT_SPLIT_PERSONALITY_ACH_TIMER);
                events.ScheduleEvent(EVENT_APPEAR, 8000);
                ++phase;
            }
        }

        void Split()
        {
            isSplit = true;
            for (uint32 m_spell = SPELL_SUMMON_CLONE_START; m_spell < SPELL_SUMMON_CLONE_END; ++m_spell)
                DoCast(me, m_spell, true);
        }

        void SpellHit(Unit*, const SpellInfo* pSpellInfo) override
        {
            switch (pSpellInfo->Id)
            {
            case SPELL_SUMMON_TELESTRA_CLONES:
                SetEquipmentSlots(false, EQUIP_UNEQUIP, EQUIP_UNEQUIP, EQUIP_NO_CHANGE);
                me->AttackStop();
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MoveIdle();
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                me->RemoveAllAurasExceptType(SPELL_AURA_TRANSFORM, SPELL_AURA_DUMMY);
                Talk(SAY_SPLIT);
                Split();
                me->NearTeleportTo(CenterOfRoom);
                break;
            case SPELL_TELESTRA_BACK:
                SetEquipmentSlots(true);
                isSplit = false;
                Talk(SAY_MERGE);
                me->RemoveAllAurasExcept(SPELL_WEAR_CHRISTMAS_HAT);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                ScheduleTasks();
                break;
            }
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (damage >= me->GetHealth())
            {
                if (me->HasUnitState(UNIT_STATE_CASTING) || isSplit)
                {
                    damage = 0;
                    me->SetHealth(1);
                }
            }

            if ((phase == 0 && me->HealthBelowPctDamaged(50, damage)) || (IsHeroic() && phase == 2 && me->HealthBelowPctDamaged(10, damage)))
            {
                me->InterruptNonMeleeSpells(true);
                ++phase;
                splitCount = 3;
                events.Reset();
                DoCast(SPELL_SUMMON_TELESTRA_CLONES);
            }
        }

        void DoMeleeAttackIfReady() override
        {
            if (!isSplit)
                ScriptedAI::DoMeleeAttackIfReady();
        }
    };
};

class spell_telestra_gravity_well : public SpellScriptLoader
{
public:
    spell_telestra_gravity_well() : SpellScriptLoader("spell_telestra_gravity_well") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleEffect(SpellEffIndex effIndex)
        {
            Unit* pUnit = GetHitUnit();
            Unit* pCaster = GetCaster();

            if (pCaster && pUnit)
            {
                PreventHitDefaultEffect(effIndex);

                Position pos = pCaster->GetPosition();

                // some offset should be used between pulls
                if (pCaster->GetPositionZ() + 8.0f < pUnit->GetPositionZ())
                    return;

                Position offset(frand(-20.f, 20.f), frand(-20.f, 20.f), frand(2.f, 17.f));
                pos.RelocateOffset(offset);

                uint8 loopProt = 0;

                while (!pCaster->IsWithinLOS(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ()))
                {
                    Position offset(frand(-20.f, 20.f), frand(-20.f, 20.f), frand(2.f, 17.f));
                    pos.RelocateOffset(offset);
                    ++loopProt;

                    if (loopProt > 15)
                        return;
                }

                float speedXY = float(GetSpellInfo()->Effects[effIndex].MiscValue) * 0.1f;
                float speedZ = pUnit->GetDistance(pos) / speedXY * 0.5f * Movement::gravity;

                pUnit->GetMotionMaster()->MoveJump(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), speedXY, speedZ);
            }
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleEffect, EFFECT_0, SPELL_EFFECT_PULL_TOWARDS_DEST);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

class npc_telestra_clone : public CreatureScript
{
public:
    npc_telestra_clone() : CreatureScript("npc_telestra_clone") {}

    enum : uint32
    {
        EVENT_MAINSPELL = 1,
        EVENT_BIGSPELL
    };

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return GetInstanceAI<ai_impl>(pCreature);
    }

    class ai_impl : public ScriptedAI
    {
    public:
        ai_impl(Creature* pCreature) : ScriptedAI(pCreature), mainSpell(0), bigSpell(0), deathSpell(0) {}

        void InitializeAI() override
        {
            switch (me->GetEntry())
            {
            case NPC_FIRE_MAGUS:
                mainSpell = DUNGEON_MODE(47723, 56938);
                bigSpell = DUNGEON_MODE(47721, 56939);
                deathSpell = SPELL_CLONE_DIES_FIRE;
                break;
            case NPC_ARCANE_MAGUS:
                mainSpell = 47731;
                bigSpell = 47736;
                deathSpell = SPELL_CLONE_DIES_ARCANE;
                break;
            case NPC_FROST_MAGUS:
                mainSpell = DUNGEON_MODE(47729, 56937);
                bigSpell = DUNGEON_MODE(47727, 56936);
                deathSpell = SPELL_CLONE_DIES_FROST;
                break;
            default:
                break;
            }

            Reset();

            me->SetReactState(REACT_PASSIVE);
            me->m_Events.AddEvent(new AggroEvent(me), me->m_Events.CalculateTime(2000));

        }

        void EnterCombat(Unit* pWho) override
        {
            events.ScheduleEvent(EVENT_MAINSPELL, 200);
            events.ScheduleEvent(EVENT_BIGSPELL, 5000 + rand32() % 5000);
        }

        void AttackStart(Unit* pWho) override
        {
            if (CanBolt(pWho))
                AttackStartNoMove(pWho);
            else
                ScriptedAI::AttackStart(pWho);
        }

        bool CanBolt(Unit* pVictim) const
        {
            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(mainSpell);

            if (me->GetDistance(*pVictim) > spellInfo->GetMaxRange(true) ||
                me->GetDistance(*pVictim) < spellInfo->GetMinRange(true) ||
                !me->IsWithinLOSInMap(pVictim))
                return false;

            return true;
        }

        bool CanBolt(Unit* pVictim, uint32& casttime) const
        {
            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(mainSpell);

            if (me->GetDistance(*pVictim) > spellInfo->GetMaxRange(true) ||
                me->GetDistance(*pVictim) < spellInfo->GetMinRange(true) ||
                !me->IsWithinLOSInMap(pVictim))
                return false;

            casttime = spellInfo->CastTimeEntry->CastTime + 200;

            if (spellInfo->Id == DUNGEON_MODE(47729, 56937))
                casttime = 1250;

            return true;
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (damage >= me->GetHealth())
                DoCast(me, deathSpell, true);
        }

        void JustDied(Unit*) override
        {
            me->DespawnOrUnsummon(3500);
        }

        void HandleMainSpell(Unit* pVictim)
        {
            uint32 cast_time = 0;

            if (!CanBolt(pVictim, cast_time))
            {
                if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE))
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
                    me->GetMotionMaster()->MoveChase(pVictim);
                }

                events.ScheduleEvent(EVENT_MAINSPELL, 500);
            }
            else
            {
                me->GetMotionMaster()->Clear();
                me->StopMoving();
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
                DoCast(pVictim, mainSpell);
                events.ScheduleEvent(EVENT_MAINSPELL, cast_time);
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
                case EVENT_MAINSPELL:
                    if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 0, 0, true))
                        HandleMainSpell(pTarget);
                    else
                        events.ScheduleEvent(EVENT_MAINSPELL, 200);
                    break;
                case EVENT_BIGSPELL:
                    if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 0, 0, true))
                        DoCast(pTarget, bigSpell);
                    events.ScheduleEvent(EVENT_BIGSPELL, 15000 + rand32() % 5000);
                    break;
                }
            }

            DoMeleeAttackIfReady();
        }

    private:
        uint32 mainSpell;
        uint32 deathSpell;
        uint32 bigSpell;
        EventMap events;
    };
};

class achievement_split_personality : public AchievementCriteriaScript
{
public:
    achievement_split_personality() : AchievementCriteriaScript("achievement_split_personality") { }

    bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
    {
        return target && target->IsAIEnabled() && target->GetAI()->GetData(DATA_SPLIT_PERSONALITY);
    }
};

void AddSC_boss_magus_telestra()
{
    new boss_magus_telestra();
    new spell_telestra_gravity_well();
    new achievement_split_personality();

    new npc_telestra_clone();
}

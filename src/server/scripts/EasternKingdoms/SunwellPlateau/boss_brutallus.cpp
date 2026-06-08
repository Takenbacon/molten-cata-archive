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

#include "sunwell_plateau.h"

enum Quotes
{
    YELL_INTRO                          = 0,
    YELL_INTRO_BREAK_ICE                = 1,
    YELL_INTRO_CHARGE                   = 2,
    YELL_INTRO_KILL_MADRIGOSA           = 3,
    YELL_INTRO_TAUNT                    = 4,

    YELL_AGGRO                          = 5,
    YELL_KILL                           = 6,
    YELL_LOVE                           = 7,
    YELL_BERSERK                        = 8,
    YELL_DEATH                          = 9,

    YELL_MADR_ICE_BARRIER               = 0,
    YELL_MADR_INTRO                     = 1,
    YELL_MADR_ICE_BLOCK                 = 2,
    YELL_MADR_TRAP                      = 3,
    YELL_MADR_DEATH                     = 4,

    SPELL_METEOR_SLASH                  = 45150,
    SPELL_BURN_CAST                     = 45141,
    SPELL_BURN                          = 46394,
    SPELL_STOMP                         = 45185,
    SPELL_BERSERK                       = 26662,
    SPELL_DUAL_WIELD                    = 29651,
    SPELL_SUMMON_DEATH_CLOUD            = 45884,
    SPELL_DEATH_CLOUD                   = 45212,

    SPELL_INTRO_FREEZE                  = 46609,
    SPELL_INTRO_FREEZE_TRIGGER          = 46610,
    SPELL_INTRO_BREAK_ICE               = 46637,
    SPELL_INTRO_BREAK_ICE_TRIGGER       = 46638,
    SPELL_INTRO_BREAK_ICE_KNOCKBACK     = 47030,
    SPELL_INTRO_FROST_BLAST             = 44872,
    SPELL_INTRO_FROSTBOLT               = 44843,
    SPELL_INTRO_ENCAPSULATE             = 44883,
    SPELL_INTRO_FLAME_RING              = 44874,
    SPELL_INTRO_FEL_FIREBALL            = 44844,
    SPELL_INTRO_CHARGE                  = 44884,

    SPELL_INTRO_FELBLAZE_VISUAL         = 46350,
    SPELL_INTRO_FELBLAZE_AURA           = 44885,
    SPELL_INTRO_SUMMON_FELMYST          = 45069,

    ACTION_MADRIGOSA_INTRO,
    ACTION_FELMYST_INTRO,
    ACTION_MOVE_MADRIGOSA
};

static const GOPosition aPos = { 1641.445f, 988.0801f, 40.58109f, 1.553341f, 0, 0, 0.7009087f, 0.7132511f };
static const Position aMadrigosaSpawn = { 1468.38f, 730.26f, 60.0833f, 5.078f };
static const Position aMadrigosaFly = { 1460.1182f, 657.0735f, 19.3155f, 4.781f };
static const Position aMadrigosaFlyBack = { 1458.74f, 640.07f, 35.57f };
static const Position aBrutallusHomePos = { 1493.6456f, 619.704f, 25.168f, 0.031f };
static const Position aBrutallusFlyPos = { 1459.509644f, 575.8429f, 47.24f };

class boss_brutallus : public CreatureScript
{
    public:
        boss_brutallus() : CreatureScript("boss_brutallus") { }

        enum eEvents : uint32
        {
            EVENT_NONE,
            EVENT_METEOR_SLASH,
            EVENT_STOMP,
            EVENT_BURN,
            EVENT_ENRAGE
        };

        class boss_brutallusAI : public BossAI
        {
        public:
            boss_brutallusAI(Creature* creature) : BossAI(creature, DATA_BRUTALLUS), m_bInit(true)
            {
                me->SetFloatValue(UNIT_FIELD_COMBATREACH, 17.f);
                me->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, 17.f);
            }

            void Reset() override
            {
                _Reset();

                if (instance->GetData(DATA_BRUTALLUS_INTRO) == DONE)
                {
                    m_bInit = false;
                    me->SetHomePosition(aBrutallusHomePos);
                    me->GetMotionMaster()->MoveSplinePoint(aBrutallusHomePos);
                }
                else
                {
                    me->SetReactState(REACT_DEFENSIVE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                }

                DoCast(SPELL_DUAL_WIELD);
            }

            void EnterCombat(Unit* pWho) override
            {
                if (pWho->IsCharmedOwnedByPlayerOrPlayer())
                {
                    me->SetFullHealth();

                    events.ScheduleEvent(EVENT_METEOR_SLASH, 10000);
                    events.ScheduleEvent(EVENT_STOMP, 15000 + rand32() % 10000);
                    events.ScheduleEvent(EVENT_BURN, 15000);
                    events.ScheduleEvent(EVENT_ENRAGE, 6 * MINUTE * IN_MILLISECONDS);
                    me->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, 8.f);
                    me->SetFloatValue(UNIT_FIELD_COMBATREACH, 12.f);
                    Talk(YELL_AGGRO);

                    _EnterCombat();
                }
                else
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
      
            }

            void JustDied(Unit*) override
            {
                _JustDied();
                Talk(YELL_DEATH);

                if (Creature* pCreature = me->SummonCreature(25703, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 2.f))
                    pCreature->SetDisableGravity(true);

                if (Creature* pMadrigosa = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_MADRIGOSA)))
                {
                    if (pMadrigosa->IsAIEnabled())
                        pMadrigosa->AI()->DoAction(ACTION_MOVE_MADRIGOSA);

                    uint32 m_eventTime = (uint32)(me->GetExactDist2d(pMadrigosa) * 1000);
                    pMadrigosa->m_Events.AddEvent(new DelayEventDoAction(pMadrigosa, ACTION_FELMYST_INTRO), me->m_Events.CalculateTime(m_eventTime > 45000 ? 45000 : m_eventTime));
                }
            }

            void KilledUnit(Unit*)
            {
                if (roll_chance_i(45))
                    Talk(YELL_KILL);
            }

            void EnterEvadeMode()
            {
                if (m_bInit)
                {
                    me->AttackStop();
                    me->RemoveAllAttackers();
                    me->CombatStop();
                    me->RemoveAllAurasOnEvade();
                    me->DeleteThreatList();
                    me->SetWalk(true);
                    me->GetMotionMaster()->MovePoint(0, aBrutallusHomePos);
                    me->SetFullHealth();

                    Talk(YELL_INTRO_KILL_MADRIGOSA);
                    me->m_Events.AddEvent(new DelayEventTalkTo(me, YELL_INTRO_TAUNT, ObjectGuid::Empty, false), me->m_Events.CalculateTime(9000));
                    me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_INTRO_BREAK_ICE, me->GetGUID()), me->m_Events.CalculateTime(9000));
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                    me->SetReactState(REACT_AGGRESSIVE);
                    m_bInit = false;
                }
                else
                    BossAI::EnterEvadeMode();
            }

            void AttackStart(Unit* pWho) override
            {
                me->SetWalk(false);

                if (pWho->GetGUID() == instance->GetGuidData(NPC_MADRIGOSA))
                    AttackStartNoMove(pWho);
                else
                    BossAI::AttackStart(pWho);
            }

            void ExecuteEvent(uint32 id) override
            {
                switch (id)
                {
                case EVENT_METEOR_SLASH:
                    DoCastVictim(SPELL_METEOR_SLASH);
                    events.ScheduleEvent(EVENT_METEOR_SLASH, 9000 + rand32() % 2000);
                    break;
                case EVENT_STOMP:
                    DoCastVictim(SPELL_STOMP);
                    events.ScheduleEvent(EVENT_STOMP, 25000 + rand32() % 5000);
                    Talk(YELL_LOVE);
                    break;
                case EVENT_BURN:
                    if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 1, 0, true))
                        DoCast(pTarget, SPELL_BURN_CAST);
                    events.ScheduleEvent(EVENT_BURN, 12000 + rand32() % 6000);
                    break;
                case EVENT_ENRAGE:
                    Talk(YELL_BERSERK);
                    DoCast(SPELL_BERSERK);
                    break;
                }
            }

        private:
            bool m_bInit;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetSunwellPlateauAI<boss_brutallusAI>(creature);
        }
};

class npc_madrigosa : public CreatureScript
{
        enum eEvents : uint32
        {
            EVENT_NONE,
            EVENT_INTRO_SEQUENCE,
            EVENT_FROST_BLAST,
            EVENT_FELMYST_INTRO
        };
    public:
        npc_madrigosa() : CreatureScript("npc_madrigosa") {}

        class ai_impl : public ScriptedAI
        {
        public:
            ai_impl(Creature* pCreature) : ScriptedAI(pCreature), instance(me->GetInstanceScript()), eventCount(0) {}

            void InitializeAI() override
            {
                me->SetDisableGravity(true);
                me->SetHover(true);
                me->SetFloatValue(UNIT_FIELD_COMBATREACH, 17.f);
                me->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, 17.f);
            }

            void DoAction(int32 iAction) override
            {
                if (iAction == ACTION_MADRIGOSA_INTRO)
                {
                    me->SetVisible(true);
                    me->SetReactState(REACT_DEFENSIVE);

                    if (Creature* pBrutallus = GetBrutallus())
                    {
                        me->GetMotionMaster()->MoveSplinePoint(aMadrigosaFly, 19.8f, false, true, pBrutallus);
                    }

                    Talk(YELL_MADR_ICE_BARRIER);
                    events.ScheduleEvent(EVENT_INTRO_SEQUENCE, me->GetSplineDuration() + 1000);
                }
                else if (iAction == ACTION_MOVE_MADRIGOSA)
                {
                    me->SetReactState(REACT_PASSIVE);
                    me->AddAura(31261, me);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->NearTeleportTo(aMadrigosaFly);
                    me->SetVisible(true);
                }
                else if (iAction == ACTION_FELMYST_INTRO)
                {
                    eventCount = 0;
                    events.ScheduleEvent(EVENT_FELMYST_INTRO, 2000);
                }
                else if (iAction == ACTION_MOVE_MADRIGOSA_STARTINTRO)
                {
                    DoAction(ACTION_MOVE_MADRIGOSA);
                    DoAction(ACTION_FELMYST_INTRO);
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                damage *= 0.15f;

                if (damage >= me->GetHealth())
                    damage = 0;
            }

            void EnterEvadeMode() override
            {

            }

            void SpellHit(Unit*, const SpellInfo* spellInfo) override
            {
                if (spellInfo->Id == SPELL_INTRO_FEL_FIREBALL)
                {
                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MoveFall(2);

                    events.ScheduleEvent(EVENT_INTRO_SEQUENCE, 2900);
                    events.CancelEvent(EVENT_FROST_BLAST);
                    me->InterruptNonMeleeSpells(true);
                }
            }

            void UpdateAI(uint32 uiDiff) override
            {
                events.Update(uiDiff);

                if (uint32 eventId = events.ExecuteEvent())
                    ExecuteEvent(eventId);

                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }

        private:
            InstanceScript* instance;
            EventMap events;
            uint8 eventCount;

            Creature* GetBrutallus() const { return ObjectAccessor::GetCreature(*me, GetBrutallusGuid()); }
            ObjectGuid GetBrutallusGuid() const { return instance->GetGuidData(NPC_BRUTALLUS); }

            void ExecuteEvent(uint32 id)
            {
                if (id == EVENT_INTRO_SEQUENCE)
                {
                    switch (eventCount)
                    {
                    case 0:
                        DoCast(me, SPELL_INTRO_FREEZE);
                        events.ScheduleEvent(EVENT_INTRO_SEQUENCE, 1500);
                        me->HandleEmoteCommand(EMOTE_ONESHOT_LAND);
                        break;
                    case 1:
                        me->SetDisableGravity(false);
                        me->SetHover(false);
                        events.ScheduleEvent(EVENT_INTRO_SEQUENCE, 4000);
                        break;
                    case 2:
                        if (Creature* pBrutallus = GetBrutallus())
                        {
                            me->SetTarget(GetBrutallusGuid());
                            pBrutallus->SetTarget(me->GetGUID());
                        }
                        Talk(YELL_MADR_INTRO);
                        events.ScheduleEvent(EVENT_INTRO_SEQUENCE, 7000);
                        break;
                    case 3:
                        if (Creature* pBrutallus = GetBrutallus())
                            pBrutallus->AI()->Talk(YELL_INTRO);
                        events.ScheduleEvent(EVENT_INTRO_SEQUENCE, 4500);
                        break;
                    case 4:
                        if (Creature* pBrutallus = GetBrutallus())
                        {
                            float x, y, z;

                            x = pBrutallus->GetPositionX() - 20.f * cos(me->GetAngle(pBrutallus));
                            y = pBrutallus->GetPositionY() - 20.f * sin(me->GetAngle(pBrutallus));
                            z = me->GetMap()->GetHeight(x, y, pBrutallus->GetPositionZ());
                            me->GetMotionMaster()->MovePoint(0, x, y, z);
                        }
                        events.ScheduleEvent(EVENT_INTRO_SEQUENCE, 1800);
                        break;
                    case 5:
                        if (Creature* pBrutallus = GetBrutallus())
                        {
                            AttackStart(pBrutallus);
                            pBrutallus->AI()->AttackStart(me);
                            pBrutallus->GetMotionMaster()->MoveChase(me);
                            pBrutallus->AddThreat(me, 100);
                            me->AddThreat(pBrutallus, 100);
                        }
                        events.ScheduleEvent(EVENT_INTRO_SEQUENCE, 8000);
                        break;
                    case 6:
                        if (Creature* pBrutallus = GetBrutallus())
                        {
                            pBrutallus->GetMotionMaster()->Clear();
                            pBrutallus->GetMotionMaster()->MoveIdle();
                        }
                        me->GetMotionMaster()->Clear();
                        me->GetMotionMaster()->MoveIdle();
                        me->SetTarget(ObjectGuid::Empty);
                        me->HandleEmoteCommand(EMOTE_ONESHOT_LIFTOFF);
                        events.ScheduleEvent(id, 1500);
                        break;
                    case 7:
                        me->SetDisableGravity(true);
                        me->SetHover(true);
                        me->GetMotionMaster()->MoveSplinePoint(aMadrigosaFlyBack, 12.f, false, true);
                        events.ScheduleEvent(EVENT_INTRO_SEQUENCE, me->GetSplineDuration() + 1500);
                        break;
                    case 8:
                        if (Creature* pBrutallus = GetBrutallus())
                        {
                            me->SetOrientation(me->GetAngle(pBrutallus));
                            me->SetFacingToObject(pBrutallus);
                            Talk(YELL_MADR_ICE_BLOCK);
                        }
                        events.ScheduleEvent(EVENT_INTRO_SEQUENCE, 1000);
                        break;
                    case 9:
                        if (Creature* pBrutallus = GetBrutallus())
                        {
                            me->CastSpell(pBrutallus, SPELL_INTRO_FROST_BLAST, true);
                            me->SetTarget(GetBrutallusGuid());
                        }

                        events.ScheduleEvent(EVENT_FROST_BLAST, 1200);
                        events.ScheduleEvent(EVENT_INTRO_SEQUENCE, 10000);
                        break;
                    case 10:
                        if (Creature* pBrutallus = GetBrutallus())
                        {
                            pBrutallus->RemoveAura(SPELL_INTRO_FROST_BLAST);
                            pBrutallus->CastSpell(pBrutallus, SPELL_INTRO_FLAME_RING, true);
                            pBrutallus->AI()->Talk(YELL_INTRO_BREAK_ICE);

                            events.ScheduleEvent(EVENT_INTRO_SEQUENCE, 1000);
                        }
                        break;
                    case 11:
                        if (Creature* pBrutallus = GetBrutallus())
                            pBrutallus->CastSpell(me, SPELL_INTRO_FEL_FIREBALL);
                        break;
                    case 12:
                        me->SetDisableGravity(false);
                        me->SetHover(false);
                        Talk(YELL_MADR_TRAP);

                        if (Creature* pBrutallus = GetBrutallus())
                        {
                            me->CastSpell(pBrutallus, SPELL_INTRO_ENCAPSULATE, true);
                            pBrutallus->AttackStop();
                            pBrutallus->SetTarget(ObjectGuid::Empty);
                        }
                        events.ScheduleEvent(EVENT_INTRO_SEQUENCE, 5000);
                        break;
                    case 13:
                        if (Creature* pBrutallus = GetBrutallus())
                        {
                            pBrutallus->GetMotionMaster()->Clear();
                            pBrutallus->GetMotionMaster()->MoveSplinePoint(aBrutallusFlyPos, 20.5f, false, true);

                            events.ScheduleEvent(EVENT_INTRO_SEQUENCE, pBrutallus->GetSplineDuration() + 5000);
                        }
                        break;
                    case 14:
                        if (Creature* pBrutallus = GetBrutallus())
                        {
                            me->InterruptNonMeleeSpells(true);
                            pBrutallus->AI()->Talk(YELL_INTRO_CHARGE);
                            pBrutallus->GetMotionMaster()->MoveFall(2);
                            events.ScheduleEvent(EVENT_INTRO_SEQUENCE, 2800);

                            me->AttackStop();
                            me->GetMotionMaster()->MoveIdle();
                        }
                        break;
                    case 15:
                        if (Creature* pBrutallus = GetBrutallus())
                        {
                            pBrutallus->CastSpell(me, SPELL_INTRO_CHARGE, true);
                            events.ScheduleEvent(EVENT_INTRO_SEQUENCE, 1500);
                        }
                        break;
                    case 16:
                        Talk(YELL_MADR_DEATH);
                        me->SetReactState(REACT_PASSIVE);
                        DoCast(me, 31261, true);
                        events.ScheduleEvent(EVENT_INTRO_SEQUENCE, 5000);
                        break;
                    case 17:
                        if (Creature* pBrutallus = GetBrutallus())
                        {
                            pBrutallus->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                            pBrutallus->AI()->EnterEvadeMode();
                        }
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        break;
                    }
                    ++eventCount;
                }
                else if (id == EVENT_FELMYST_INTRO)
                {
                    switch (eventCount)
                    {
                    case 0:
                        me->AddAura(44885, me);
                        events.ScheduleEvent(EVENT_FELMYST_INTRO, 13000);
                        break;
                    case 1:
                        DoCast(me, SPELL_INTRO_SUMMON_FELMYST, true);
                        me->SetVisible(false);
                        me->RemoveAura(44885);
                        break;
                    }
                    ++eventCount;
                }

                if (id == EVENT_FROST_BLAST)
                {
                    if (Creature* pBrutallus = GetBrutallus())
                        DoCast(pBrutallus, SPELL_INTRO_FROSTBOLT);

                    events.ScheduleEvent(EVENT_FROST_BLAST, 1200);
                }
            }
        };

        CreatureAI* GetAI(Creature* pCreature) const override
        {
            return new ai_impl(pCreature);
        }
};

class spell_freeze_madrigosa : public SpellScriptLoader
{
    public:
        spell_freeze_madrigosa() : SpellScriptLoader("spell_freeze_madrigosa") {}

        class spell_impl : public SpellScript
        {
            PrepareSpellScript(spell_impl);

            void HandleEffectHitTarget(SpellEffIndex)
            {
                if (Unit* pUnit = GetHitUnit())
                    pUnit->CastSpell(pUnit, SPELL_INTRO_FREEZE_TRIGGER, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_impl::HandleEffectHitTarget, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_impl();
        }
};

class spell_encapsulate_madrigosa : public SpellScriptLoader
{
    public:
        spell_encapsulate_madrigosa() : SpellScriptLoader("spell_encapsulate_madrigosa") {}

        class aura_impl : public AuraScript
        {
            PrepareAuraScript(aura_impl);

            void HandleOnApply(AuraEffect const*, AuraEffectHandleModes)
            {
                if (Unit* pTarget = GetTarget())
                {
                    pTarget->SetDisableGravity(true);
                    pTarget->SetHover(true);
                    pTarget->SetCanFly(true);
                    pTarget->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_UNK_15);
                }
            }

            void HandleOnRemove(AuraEffect const*, AuraEffectHandleModes)
            {        
                if (Unit* pTarget = GetTarget())
                {
                    pTarget->SetDisableGravity(false);
                    pTarget->SetHover(false);
                    pTarget->SetCanFly(false);
                    pTarget->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_UNK_15);
                }
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(aura_impl::HandleOnApply, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectApplyFn(aura_impl::HandleOnRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_impl();
        }
};

class spell_break_ice : public SpellScriptLoader
{
    public:
        spell_break_ice() : SpellScriptLoader("spell_break_ice") {}

        class spell_impl : public SpellScript
        {
            PrepareSpellScript(spell_impl);

            void HandleEffectHitTarget(SpellEffIndex)
            {
                if (Unit* pUnit = GetHitUnit())
                {
                    pUnit->CastSpell(pUnit, SPELL_INTRO_BREAK_ICE_TRIGGER, true);
                    pUnit->CastSpell(pUnit, SPELL_INTRO_BREAK_ICE_KNOCKBACK, true);

                    if (InstanceScript* instance = pUnit->GetInstanceScript())
                        instance->HandleGameObject(instance->GetGuidData(GO_ICE_DOOR), true);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_impl::HandleEffectHitTarget, EFFECT_0, SPELL_EFFECT_APPLY_AURA);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_impl();
        }
};

class spell_burn_cast : public SpellScriptLoader
{
public:
    spell_burn_cast() : SpellScriptLoader("spell_burn_cast") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void HandleEffectHitTarget(SpellEffIndex)
        {
            Unit* pCaster = GetCaster();
            Unit* pTarget = GetHitUnit();

            if (pCaster && pTarget)
                pTarget->CastSpell(pTarget, SPELL_BURN, true, NULL, NULL, pCaster->GetGUID());
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleEffectHitTarget, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

class spell_burn_brutallus : public SpellScriptLoader
{
    public:
        spell_burn_brutallus() : SpellScriptLoader("spell_burn_brutallus") {}

        class aura_impl : public AuraScript
        {
            PrepareAuraScript(aura_impl);

            void HandleOnPeriodic(AuraEffect const* aurEff)
            {
                switch (aurEff->GetAmount())
                {
                case 100:
                    if (aurEff->GetTickNumber() >= 10)
                        const_cast<AuraEffect*>(aurEff)->ChangeAmount(200);
                    break;
                case 200:
                    if (aurEff->GetTickNumber() >= 21)
                        const_cast<AuraEffect*>(aurEff)->ChangeAmount(400);
                case 400:
                    if (aurEff->GetTickNumber() >= 32)
                        const_cast<AuraEffect*>(aurEff)->ChangeAmount(800);
                case 800:
                    if (aurEff->GetTickNumber() >= 43)
                        const_cast<AuraEffect*>(aurEff)->ChangeAmount(1600);
                case 1600:
                    if (aurEff->GetTickNumber() >= 54)
                        const_cast<AuraEffect*>(aurEff)->ChangeAmount(3200);
                default:
                    break;
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_impl::HandleOnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_impl();
        }
};

class spell_burn_spread : public SpellScriptLoader
{
    public:
        spell_burn_spread() : SpellScriptLoader("spell_burn_spread") {}

        class spell_impl : public SpellScript
        {
            PrepareSpellScript(spell_impl);

            void HandleEffectHitTarget(SpellEffIndex effIdx)
            {
                Unit* pCaster = GetCaster();
                Unit* pUnit = GetHitUnit();

                if (pCaster && pUnit)
                {
                    if (Aura* oldAura = pCaster->GetAura(SPELL_BURN))
                    {
                        if (Unit* pBoss = oldAura->GetCaster())
                            if (!pUnit->HasAura(SPELL_BURN))
                                pBoss->AddAura(SPELL_BURN, pUnit);
                    
                    }
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_impl::HandleEffectHitTarget, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_impl();
        }
};

class at_brutallus_intro : public AreaTriggerScript
{
    public:
        at_brutallus_intro() : AreaTriggerScript("at_brutallus_intro") {}

        bool OnTrigger(Player* pPlayer, AreaTriggerEntry const*)
        {
            if (pPlayer->IsGameMaster())
                return false;

            if (InstanceScript* instance = pPlayer->GetInstanceScript())
            {
                if (instance->GetData(DATA_BRUTALLUS_INTRO) == DONE)
                    return true;

                if (Creature* pCreature = ObjectAccessor::GetCreature(*pPlayer, instance->GetGuidData(NPC_MADRIGOSA)))
                    if (pCreature->IsAIEnabled())
                    {
                        pCreature->AI()->DoAction(ACTION_MADRIGOSA_INTRO);
                        instance->SetData(DATA_BRUTALLUS_INTRO, DONE);
                    }
            }
            return true;
        }
};

class spell_stomp_brutallus : public SpellScriptLoader
{
    public:
        spell_stomp_brutallus() : SpellScriptLoader("spell_stomp_brutallus") {}

        class spell_impl : public SpellScript
        {
            PrepareSpellScript(spell_impl);

            void HandleEffectHitTarget(SpellEffIndex)
            {
                if (Unit* pUnit = GetHitUnit())
                    pUnit->RemoveAurasDueToSpell(SPELL_BURN);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_impl::HandleEffectHitTarget, EFFECT_2, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_impl();
        }
};

void AddSC_boss_brutallus()
{
    new boss_brutallus();
    new npc_madrigosa();

    new spell_freeze_madrigosa();
    new spell_encapsulate_madrigosa();
    new spell_break_ice();
    new spell_burn_cast();
    new spell_burn_brutallus();
    new spell_burn_spread();
    new spell_stomp_brutallus();

    new at_brutallus_intro();
}

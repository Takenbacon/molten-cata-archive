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
SDName: Boss_Teron_Gorefiend
SD%Complete: 60
SDComment: Requires Mind Control support for Ghosts.
SDCategory: Black Temple
EndScriptData */

#include "black_temple.h"

enum DoomBlossom
{
    //Speech'n'sound
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    SAY_SLAY                        = 2,
    SAY_SPELL                       = 3,
    SAY_SPECIAL                     = 4,
    SAY_ENRAGE                      = 5,
    SAY_DEATH                       = 6,

    //Spells
    SPELL_INCINERATE                = 40239,
    SPELL_CRUSHING_SHADOWS          = 40243,
    SPELL_SHADOWBOLT                = 40185,
    SPELL_PASSIVE_SHADOWFORM        = 40326,
    SPELL_SHADOW_OF_DEATH           = 40251,
    SPELL_SHADOW_OF_DEATH_REMOVE    = 41999,
    SPELL_BERSERK                   = 45078,
    SPELL_ATROPHY                   = 40327,               // Shadowy Constructs use this when they get within melee range of a player
    SPELL_SHADOW_STRIKES            = 40334,
    SPELL_SUMMON_DOOM_BLOSSOM       = 40188,
    SPELL_POSSESS_SPIRIT_IMMUNE     = 40282,
    SPELL_SUMMON_SPIRIT             = 40266,
    SPELL_SPIRITUAL_VENGEANCE       = 40268,
    SPELL_SUMMON_SKELETON_START     = 41948,
    SPELL_SUMMON_SKELETON_END       = SPELL_SUMMON_SKELETON_START + 3,
    SPELL_SUMMON_BULLIED_SKELETON   = 40270,

    // Spirit spells
    SPELL_SPIRIT_LANCE              = 40157,
    SPELL_SPIRIT_VOLLEY             = 40314,
    SPELL_SPIRIT_CHAINS             = 40175,

    CREATURE_DOOM_BLOSSOM           = 23123,
    CREATURE_SHADOWY_CONSTRUCT      = 23111
};

enum eEvents : uint32
{
    EVENT_DOOM_BLOSSOM              = 1,
    EVENT_CRUSHING_SHADOWS,
    EVENT_INCINERATE,
    EVENT_SHADOW_OF_DEATH,
    EVENT_ENRAGE,
    EVENT_SHADOW_BOLT,
    EVENT_AGGRO,
    EVENT_CHECK_SHADOW_TARGETS
};

class npc_doom_blossom : public CreatureScript
{
public:
    npc_doom_blossom() : CreatureScript("npc_doom_blossom") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_doom_blossomAI(creature);
    }

    class npc_doom_blossomAI : public ScriptedAI
    {
    public:
        npc_doom_blossomAI(Creature* creature) : ScriptedAI(creature)
        {
        }

        void Reset() override
        {
            SetCombatMovement(false);

            me->SetCanFly(true);
            me->SetDisableGravity(true);

            me->SetSpeed(MOVE_WALK, 0.44f, true);
            me->SetSpeed(MOVE_RUN, 0.44f, true);
            me->SetSpeed(MOVE_FLIGHT, 0.44f, true);

            events.ScheduleEvent(2, 200);
            events.ScheduleEvent(EVENT_SHADOW_BOLT, 12000);
        }

        void MovementInform(uint32 uiType, uint32 uiPointId) override
        {
            if (uiType != POINT_MOTION_TYPE)
                return;

            if (uiPointId == 0)
                events.RescheduleEvent(EVENT_SHADOW_BOLT, 200);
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
                case 2:
                    me->GetMotionMaster()->MovePoint(0, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + (frand(15.5f, 19.5f)));
                    break;
                case EVENT_SHADOW_BOLT:
                    if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.f, true, -SPELL_SPIRITUAL_VENGEANCE))
                        DoCast(pTarget, SPELL_SHADOWBOLT);

                    events.ScheduleEvent(EVENT_SHADOW_BOLT, 2500);
                    break;
                }
            }
        }

    private:
        EventMap events;
    };
};

class npc_shadowy_construct : public CreatureScript
{
public:
    npc_shadowy_construct() : CreatureScript("npc_shadowy_construct") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_shadowy_constructAI(creature);
    }

    class npc_shadowy_constructAI : public ScriptedAI
    {
    public:
        npc_shadowy_constructAI(Creature* creature) : ScriptedAI(creature), instance(me->GetInstanceScript())
        {
            if (instance)
            {
                if (Creature* pCreature = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_TERON_GOREFIEND)))
                    if (pCreature->IsAIEnabled())
                        pCreature->AI()->JustSummoned(me);
            }
        }

        void Reset()
        {
            me->AddAura(SPELL_PASSIVE_SHADOWFORM, me);
            me->AddAura(SPELL_SHADOW_STRIKES, me);

            me->SetReactState(REACT_PASSIVE);

            events.ScheduleEvent(EVENT_AGGRO, 2000);
        }

        void DoMeleeAttack()
        {
            if (Unit* pVictim = me->GetVictim())
            {
                if (me->isAttackReady() && me->IsWithinMeleeRange(pVictim))
                {
                    me->AttackerStateUpdate(pVictim);
                    me->resetAttackTimer();

                    DoCast(pVictim, SPELL_ATROPHY, true);
                }
            }
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (!attacker->ToCreature())
            {
                damage = 0;
                return;
            }

            if (attacker->ToCreature()->GetEntry() != NPC_VENGEFUL_SPIRIT)
            {
                damage = 0;
                return;
            }
        }

        void GetAggroTargetFromTeron()
        {
            if (Creature* pCreature = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_TERON_GOREFIEND)))
            {
                ThreatContainer::StorageType const& tList = pCreature->getThreatManager().getThreatList();

                if (!tList.empty())
                {
                    std::list<Unit*> m_targets;

                    for (HostileReference* pRef : tList)
                    {
                        if (Unit* pUnit = ObjectAccessor::GetUnit(*me, pRef->getUnitGuid()))
                        {
                            if (pUnit->GetTypeId() == TYPEID_PLAYER)
                                m_targets.push_back(pUnit);
                        }
                    }

                    if (Unit* pTarget = Trinity::Containers::SelectRandomContainerElement(m_targets))
                        SetGazeOn(pTarget);
                }
                else
                    me->DespawnOrUnsummon();
            }
        }

        void UpdateAI(uint32 uiDiff) override
        {
            events.Update(uiDiff);

            switch (events.ExecuteEvent())
            {
            case EVENT_AGGRO:
                me->SetReactState(REACT_AGGRESSIVE);
                GetAggroTargetFromTeron();
                break;
            }

            if (!UpdateVictim())
                return;

            DoMeleeAttack();
        }

    private:
        InstanceScript* instance;
        EventMap events;
    };
};

class boss_teron_gorefiend : public CreatureScript
{
public:
    boss_teron_gorefiend() : CreatureScript("boss_teron_gorefiend") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_teron_gorefiendAI>(creature);
    }

    class boss_teron_gorefiendAI : public BossAI
    {
    public:
        boss_teron_gorefiendAI(Creature* creature) : BossAI(creature, DATA_TERON_GOREFIEND)
        {
        }

        void Reset() override
        {
            _Reset();

            m_shadowTargets.clear();
            DoCast(SPELL_SHADOW_OF_DEATH_REMOVE);
            
            SetTauntImmune(true);
        }

        void EnterCombat(Unit*)
        {
            _EnterCombat();

            events.ScheduleEvent(EVENT_SHADOW_OF_DEATH, 30000);
            events.ScheduleEvent(EVENT_CRUSHING_SHADOWS, 15000);
            events.ScheduleEvent(EVENT_DOOM_BLOSSOM, 10000);
            events.ScheduleEvent(EVENT_ENRAGE, 360000);
            events.ScheduleEvent(EVENT_INCINERATE, 12000);
            events.ScheduleEvent(EVENT_CHECK_SHADOW_TARGETS, 30500);

            Talk(SAY_AGGRO);
        }

        void JustSummoned(Creature* pSummoned) override
        {
            summons.Summon(pSummoned);

            if (pSummoned->GetEntry() != CREATURE_SHADOWY_CONSTRUCT)
                DoZoneInCombat(pSummoned);
        }

        void SummonedCreatureDespawn(Creature* pSummoned) override
        {
            summons.Despawn(pSummoned);
        }

        void KilledUnit(Unit* /*victim*/) override
        {
            Talk(SAY_SLAY);
        }

        void DoAction(int32 iAction)
        {
            if (iAction == 0)
            {
                me->SetFacingTo(Position::NormalizeOrientation(me->GetOrientation() + M_PI_4));
                Talk(SAY_INTRO, ObjectGuid::Empty, false, 300.f);
                instance->SetData(DATA_TERON_INTRO, DONE);
            }
        }

        void SpellHitTarget(Unit* pTarget, SpellInfo const* spellInfo)
        {
            if (pTarget && spellInfo->Id == SPELL_SHADOW_OF_DEATH)
            {
                m_shadowTargets.push_back(pTarget->GetGUID());
            }
        }

        void RemoveShadowTarget(ObjectGuid guid)
        {
            for (GuidVector::iterator itr = m_shadowTargets.begin(); itr != m_shadowTargets.end();)
            {
                if (*itr == guid)
                    itr = m_shadowTargets.erase(itr);
                else
                    ++itr;
            }
        }

        void CheckShadowTargets()
        {
            for (GuidVector::const_iterator itr = m_shadowTargets.cbegin(); itr != m_shadowTargets.cend(); ++itr)
            {
                if (Unit* pTarget = ObjectAccessor::GetUnit(*me, *itr))
                {
                    // we cool here
                }
                else
                    SummonExploitConstructs();
            }
        }

        void SummonExploitConstructs()
        {
            // if a player leaves the map or disconnects in general, we need to prevent skipping the construct mechanic completely
            if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 0))
            {
                for (uint32 m_spell = SPELL_SUMMON_SKELETON_START; m_spell < SPELL_SUMMON_SKELETON_END; ++m_spell)
                    pTarget->CastSpell(pTarget, m_spell, true);

                pTarget->CastSpell(pTarget, SPELL_SUMMON_BULLIED_SKELETON, true);
            }
        }

        void JustDied(Unit* /*killer*/) override
        {
            DoCast(SPELL_SHADOW_OF_DEATH_REMOVE);
            _JustDied();

            Talk(SAY_DEATH);
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
            case EVENT_DOOM_BLOSSOM:
                events.ScheduleEvent(EVENT_DOOM_BLOSSOM, 20000 + rand32() % 6000);
                DoCast(SPELL_SUMMON_DOOM_BLOSSOM);
                Talk(SAY_SPELL);
                break;
            case EVENT_CRUSHING_SHADOWS:
                events.ScheduleEvent(EVENT_CRUSHING_SHADOWS, 15000 + rand32() % 3000);
                DoCast(SPELL_CRUSHING_SHADOWS);
                Talk(SAY_SPECIAL);
                break;
            case EVENT_SHADOW_OF_DEATH:
                events.ScheduleEvent(EVENT_SHADOW_OF_DEATH, 30000);
                if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.f, true, -SPELL_SHADOW_OF_DEATH))
                    DoCast(pTarget, SPELL_SHADOW_OF_DEATH);
                Talk(SAY_SPECIAL);
                break;
            case EVENT_CHECK_SHADOW_TARGETS:
                events.ScheduleEvent(EVENT_CHECK_SHADOW_TARGETS, 500);
                CheckShadowTargets();
                break;
            case EVENT_INCINERATE:
                events.ScheduleEvent(EVENT_INCINERATE, 12000 + rand32() % 6000);
                if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.f, true, -SPELL_INCINERATE))
                    DoCast(pTarget, SPELL_INCINERATE);
                break;
            case EVENT_ENRAGE:
                DoCast(SPELL_BERSERK);
                Talk(SAY_ENRAGE);
                break;
            }
        }
    private:
        GuidVector m_shadowTargets;
    };
};

class spell_spirit_strike : public SpellScriptLoader
{
public:
    spell_spirit_strike() : SpellScriptLoader("spell_spirit_strike") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        SpellCastResult HandleCheckCast()
        {
            if (Unit* pUnit = GetExplTargetUnit())
            {
                if (pUnit->ToCreature())
                    if (pUnit->ToCreature()->GetEntry() == NPC_TERON_GOREFIEND)
                        return SPELL_CAST_OK;
            }

            return SPELL_FAILED_BAD_TARGETS;
        }

        void Register() override
        {
            OnCheckCast += SpellCheckCastFn(spell_impl::HandleCheckCast);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

class spell_spirit_lance : public SpellScriptLoader
{
public:
    spell_spirit_lance() : SpellScriptLoader("spell_spirit_lance") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        SpellCastResult HandleCheckCast()
        {
            if (Unit* pUnit = GetExplTargetUnit())
            {
                if (pUnit->ToCreature())
                    if (pUnit->ToCreature()->GetEntry() == CREATURE_SHADOWY_CONSTRUCT)
                        return SPELL_CAST_OK;
            }

            return SPELL_FAILED_BAD_TARGETS;
        }

        void Register() override
        {
            OnCheckCast += SpellCheckCastFn(spell_impl::HandleCheckCast);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

class spell_spirit_volley : public SpellScriptLoader
{
public:
    spell_spirit_volley() : SpellScriptLoader("spell_spirit_volley") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void SelectTargets(std::list<WorldObject*>&targets)
        {
            targets.remove_if([](WorldObject* target) -> bool
            {
                if (target->ToCreature())
                    if (target->ToCreature()->GetEntry() == CREATURE_SHADOWY_CONSTRUCT)
                        return false;

                return true;
            });
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::SelectTargets, EFFECT_ALL, TARGET_UNIT_SRC_AREA_ENEMY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

class spell_shadow_of_death : public SpellScriptLoader
{
public:
    spell_shadow_of_death() : SpellScriptLoader("spell_shadow_of_death") {}

    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl);

        void CalculateAmount(AuraEffect const* /*aurEff*/, int32 & amount, bool & /*canBeRecalculated*/)
        {
            // Set absorbtion amount to unlimited
            amount = -1;
        }

        void Absorb(AuraEffect* /*aurEff*/, DamageInfo & dmgInfo, uint32& absorbAmount)
        {
            if (Unit* pTarget = GetTarget())
            {
                if (dmgInfo.GetDamage() >= pTarget->GetHealth())
                {
                    absorbAmount = dmgInfo.GetDamage();
                    SetDuration(1);
                }
                else
                    absorbAmount = 0;
            }
        }

        void HandleOnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if (const AuraApplication* application = GetTargetApplication())
            {
                if (application->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE || application->GetRemoveMode() == AURA_REMOVE_BY_ENEMY_SPELL)
                {
                    if (Unit* pTarget = GetTarget())
                    {
                        for (uint32 m_spell = SPELL_SUMMON_SKELETON_START; m_spell < SPELL_SUMMON_SKELETON_END; ++m_spell)
                            pTarget->CastSpell(pTarget, m_spell, true);

                        pTarget->CastSpell(pTarget, SPELL_SUMMON_BULLIED_SKELETON, true);
                        pTarget->CastSpell(pTarget, SPELL_SUMMON_SPIRIT, true);
                        pTarget->CastSpell(pTarget, SPELL_SPIRITUAL_VENGEANCE, true);
                        pTarget->AddAura(SPELL_POSSESS_SPIRIT_IMMUNE, pTarget);

                        if (GetCaster())
                        {
                            // Something went horribly wrong if caster isn't teron gorefiend, might as well crash
                            if (Creature* pTeron = GetCaster()->ToCreature())
                                CAST_AI(boss_teron_gorefiend::boss_teron_gorefiendAI, pTeron->AI())->RemoveShadowTarget(pTarget->GetGUID());
                        }
                    }
                }
                else if (application->GetRemoveMode() == AURA_REMOVE_BY_DEFAULT)
                {
                    if (Unit* pTarget = GetTarget())
                        TC_LOG_ERROR("Developer", "Player %s (guid: %u) left Black Temple with Shadow of Death still active", pTarget->GetName().c_str(), pTarget->GetGUID().GetRawValue());
                }
            }
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(aura_impl::HandleOnRemove, EFFECT_1, SPELL_AURA_OVERRIDE_CLASS_SCRIPTS, AURA_EFFECT_HANDLE_REAL);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(aura_impl::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
            OnEffectAbsorb += AuraEffectAbsorbFn(aura_impl::Absorb, EFFECT_0);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_impl();
    }
};

class spell_shadow_of_death_remove : public SpellScriptLoader
{
public:
    spell_shadow_of_death_remove() : SpellScriptLoader("spell_shadow_of_death_remove") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void HandleEffectHitTarget(SpellEffIndex)
        {
            GetHitUnit()->RemoveAura(SPELL_SHADOW_OF_DEATH, ObjectGuid::Empty, 0, AURA_REMOVE_BY_CANCEL);
            GetHitUnit()->RemoveAura(SPELL_SPIRITUAL_VENGEANCE);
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

class spell_spiritual_vengeance : public SpellScriptLoader
{
public:
    spell_spiritual_vengeance() : SpellScriptLoader("spell_spiritual_vengeance") {}

    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl);

        void HandleOnRemove(AuraEffect const*, AuraEffectHandleModes)
        {
            if (Unit* pOwner = GetUnitOwner())
            {
                if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_DEFAULT)
                    pOwner->DealDamage(pOwner, pOwner->GetHealth(), 0, DIRECT_DAMAGE, SPELL_SCHOOL_MASK_NONE, NULL, false);

                pOwner->RemoveAura(SPELL_POSSESS_SPIRIT_IMMUNE);
            }
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(aura_impl::HandleOnRemove, EFFECT_2, SPELL_AURA_MOD_PACIFY_SILENCE, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_impl();
    }
};

class AreaTrigger_at_teron_intro : public AreaTriggerScript
{
public:
    AreaTrigger_at_teron_intro() : AreaTriggerScript("at_teron_intro") {}

    bool OnTrigger(Player* player, AreaTriggerEntry const*)
    {
        if (InstanceScript* instance = player->GetInstanceScript())
        {
            if (instance->GetData(DATA_TERON_INTRO) == DONE)
                return true;

            if (Creature* pCreature = ObjectAccessor::GetCreature(*player, instance->GetGuidData(NPC_TERON_GOREFIEND)))
                if (pCreature->IsAIEnabled())
                    pCreature->AI()->DoAction(0);
        }
        return true;
    }
};

void AddSC_boss_teron_gorefiend()
{
    new npc_doom_blossom();
    new npc_shadowy_construct();
    new boss_teron_gorefiend();

    new spell_spirit_lance();
    new spell_spirit_strike();
    new spell_spirit_volley();
    new spell_shadow_of_death();
    new spell_shadow_of_death_remove();
    new spell_spiritual_vengeance();

    new AreaTrigger_at_teron_intro();
}

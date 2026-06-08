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
#include "icecrown_citadel.h"

enum
{
    EVENT_BONE_SPIKE_GRAVEYARD  = 1,
    EVENT_COLDFLAME             = 2,
    EVENT_BONE_STORM_PREPARE    = 3,
    EVENT_BONE_STORM_BEGIN      = 4,
    EVENT_BONE_STORM_MOVE       = 5,
    EVENT_BONE_STORM_END        = 6,
    EVENT_BONE_STORM_COLDFLAME  = 7,
    EVENT_ENABLE_BONE_SLICE     = 8,
    EVENT_ENRAGE                = 9,

    SAY_ENTER_ZONE              = 0,
    SAY_AGGRO                   = 1,
    SAY_BONE_STORM              = 2,
    SAY_BONESPIKE               = 3,
    SAY_KILL                    = 4,
    SAY_DEATH                   = 5,
    SAY_BERSERK                 = 6,
    EMOTE_BONE_STORM            = 7,

    // Lord Marrowgar
    SPELL_BONE_SLICE            = 69055,
    SPELL_BONE_STORM            = 69076,
    SPELL_BONE_SPIKE_GRAVEYARD  = 69057,
    SPELL_COLDFLAME_NORMAL      = 69140,
    SPELL_COLDFLAME_BONE_STORM  = 72705,

    // Bone Spike
    SPELL_IMPALED               = 69065,
    SPELL_RIDE_VEHICLE          = 46598,
    SPELL_BONE_SPIKE_PROTECTION = 69807,

    // Coldflame
    SPELL_COLDFLAME_PASSIVE     = 69145,
    SPELL_COLDFLAME_SUMMON      = 69147,

    TYPE_COLDFLAME_GUID         = 100,
};

class boss_lord_marrowgar : public CreatureScript
{
    public:
        boss_lord_marrowgar() : CreatureScript("boss_lord_marrowgar") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_LORD_MARROWGAR) { }

            ObjectGuid coldflameTarget;
            uint8 boneStormCounter;
            bool introDone;
            bool boneSlice;

            void InitializeAI()
            {
                introDone = false;
                boneSlice = false;
                Reset();
            }

            void Reset() override
            {
                _Reset();
                boneSlice = false;
                boneStormCounter = 0;
                me->SetReactState(REACT_AGGRESSIVE);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_BONE_SPIKE_PROTECTION);
            }

            void JustReachedHome() override
            {
                instance->SetBossState(DATA_LORD_MARROWGAR, FAIL);
                instance->SetData(DATA_BONED_ACHIEVEMENT, uint32(true));    // reset
            }

            void MoveInLineOfSight(Unit* who) override
            {
                if (!introDone && me->IsWithinDistInMap(who, 70.0f))
                {
                    Talk(SAY_ENTER_ZONE);
                    introDone = true;
                }
            }

            ObjectGuid GetGUID(int32 type /*= 0 */) const override
            {
                if (type == TYPE_COLDFLAME_GUID)
                    return coldflameTarget;

                return ObjectGuid::Empty;
            }

            void SetGUID(ObjectGuid guid, int32 type /*= 0 */) override
            {
                if (type)
                    coldflameTarget = guid;
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_COLDFLAME, 5000);
                events.ScheduleEvent(EVENT_ENABLE_BONE_SLICE, 10000);
                events.ScheduleEvent(EVENT_BONE_SPIKE_GRAVEYARD, 15000);
                events.ScheduleEvent(EVENT_BONE_STORM_PREPARE, urand(45000, 50000));
                events.ScheduleEvent(EVENT_ENRAGE, 600000);
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_KILL);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_BONE_SPIKE_PROTECTION);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim() || !CheckInRoom())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ENABLE_BONE_SLICE:
                            boneSlice = true;
                            break;
                        case EVENT_ENRAGE:
                            DoCast(me, SPELL_BERSERK, true);
                            Talk(SAY_BERSERK);
                            break;
                        case EVENT_BONE_SPIKE_GRAVEYARD:
                            DoCastAOE(SPELL_BONE_SPIKE_GRAVEYARD, bool(boneStormCounter));
                            events.ScheduleEvent(EVENT_BONE_SPIKE_GRAVEYARD, urand(15000, 20000));
                            break;
                        case EVENT_COLDFLAME:
                            DoCastAOE(SPELL_COLDFLAME_NORMAL);
                            events.ScheduleEvent(EVENT_COLDFLAME, 5000);
                            break;
                        case EVENT_BONE_STORM_PREPARE:
                            {
                                boneSlice = false;
                                Talk(EMOTE_BONE_STORM);
                                me->SetReactState(REACT_PASSIVE);
                                AttackStop();
                                DoCast(me, SPELL_BONE_STORM);

                                if (!IsHeroic())
                                    events.CancelEvent(EVENT_BONE_SPIKE_GRAVEYARD);

                                events.CancelEvent(EVENT_COLDFLAME);
                                events.ScheduleEvent(EVENT_BONE_STORM_BEGIN, 3000);
                            }
                            break;
                        case EVENT_BONE_STORM_BEGIN:
                            Talk(SAY_BONE_STORM);
                            // no break here
                        case EVENT_BONE_STORM_MOVE:
                            {
                                Unit* unit = SelectTarget(SELECT_TARGET_RANDOM, 0, NonTankTargetSelector(me));

                                if (!unit)
                                    unit = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true);

                                if (unit)
                                    me->GetMotionMaster()->MoveSplinePoint(*unit, 35.0f, false);

                                ++boneStormCounter;

                                if (boneStormCounter < (IsHeroic() ? 5 : 4))
                                    events.ScheduleEvent(EVENT_BONE_STORM_MOVE, me->GetSplineDuration() + 6000);
                                else
                                    events.ScheduleEvent(EVENT_BONE_STORM_END, me->GetSplineDuration() + 6000);

                                events.ScheduleEvent(EVENT_BONE_STORM_COLDFLAME, me->GetSplineDuration() + 250);
                            }
                            break;
                        case EVENT_BONE_STORM_COLDFLAME:
                            DoCast(me, SPELL_COLDFLAME_BONE_STORM, true);
                            break;
                        case EVENT_BONE_STORM_END:
                            {
                                boneStormCounter = 0;
                                me->RemoveAurasDueToSpell(SPELL_BONE_STORM);
                                me->SetReactState(REACT_AGGRESSIVE);
                                events.ScheduleEvent(EVENT_COLDFLAME, 5000);
                                events.ScheduleEvent(EVENT_ENABLE_BONE_SLICE, 10000);
                                events.ScheduleEvent(EVENT_BONE_STORM_PREPARE, 30000);

                                if (!IsHeroic())
                                    events.ScheduleEvent(EVENT_BONE_SPIKE_GRAVEYARD, 15000);
                            }
                            break;
                    }
                }

                // 10 seconds since encounter start Bone Slice replaces melee attacks
                if (boneSlice && !me->GetCurrentSpell(CURRENT_MELEE_SPELL))
                    DoCastVictim(SPELL_BONE_SLICE);

                DoMeleeAttackIfReady();
            }
        };
};

class npc_marrowgar_coldflame : public CreatureScript
{
    public:
        npc_marrowgar_coldflame() : CreatureScript("npc_marrowgar_coldflame") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_COLDFLAME_TRIGGER = 1,
            };

            EventMap events;

            void IsSummonedBy(Unit* owner) override
            {
                if (owner->GetTypeId() != TYPEID_UNIT)
                    return;

                Position pos;
                pos.Relocate(owner);

                if (owner->HasAura(SPELL_BONE_STORM))
                {
                    float ang = Position::NormalizeOrientation(pos.GetAngle(me));
                    me->SetOrientation(ang);
                    owner->GetNearPoint2D(pos.m_positionX, pos.m_positionY, 5.0f - owner->GetObjectSize(), ang);
                }
                else
                {
                    Player* target = ObjectAccessor::GetPlayer(*owner, owner->GetAI()->GetGUID(TYPE_COLDFLAME_GUID));

                    if (!target)
                    {
                        me->DespawnOrUnsummon();
                        return;
                    }

                    float ang = Position::NormalizeOrientation(pos.GetAngle(target));
                    me->SetOrientation(ang);
                    owner->GetNearPoint2D(pos.m_positionX, pos.m_positionY, 15.0f - owner->GetObjectSize(), ang);
                }

                float x, y, z;
                me->GetPosition(x, y, z);
                z = me->GetMap()->GetHeight(x, y, z);
                me->NearTeleportTo(x, y, z, me->GetOrientation());
                DoCast(SPELL_COLDFLAME_SUMMON);
                events.ScheduleEvent(EVENT_COLDFLAME_TRIGGER, 500);
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_COLDFLAME_TRIGGER)
                {
                    Position newPos = me->GetNearPosition(5.0f, 0.0f);
                    me->NearTeleportTo(newPos.GetPositionX(), newPos.GetPositionY(), me->GetPositionZ(), me->GetOrientation());
                    DoCast(SPELL_COLDFLAME_SUMMON);
                    events.ScheduleEvent(EVENT_COLDFLAME_TRIGGER, 500);
                }
            }
        };
};

class npc_marrowgar_bone_spike : public CreatureScript
{
    public:
        npc_marrowgar_bone_spike() : CreatureScript("npc_marrowgar_bone_spike") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , hasTrappedUnit(false)
            { }

            enum
            {
                EVENT_FAIL_BONED = 1,
            };

            EventMap events;
            bool hasTrappedUnit;

            void InitializeAI()
            {
                SetCombatMovement(false);
                SetImmuneToPullPushEffects(true);
            }

            void IsSummonedBy(Unit* summoner) override
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* marrowgar = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LORD_MARROWGAR)))
                        if (marrowgar->IsAIEnabled())
                            marrowgar->AI()->JustSummoned(me);

                DoCast(summoner, SPELL_IMPALED);
                summoner->CastSpell(me, SPELL_RIDE_VEHICLE, true);
                events.ScheduleEvent(EVENT_FAIL_BONED, 8000);
                hasTrappedUnit = true;
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seatId)
            {
                passenger->m_movementInfo.transport.pos.Relocate(-0.02206125f, -0.02132235f, 5.514783f);
                enterPos.Relocate(-0.02206125f, -0.02132235f, 5.514783f);
            }

            void KilledUnit(Unit* victim) override
            {
                me->DespawnOrUnsummon();
                victim->RemoveAurasDueToSpell(SPELL_IMPALED);
            }

            void JustDied(Unit* /*killer*/) override
            {
                if (TempSummon* summ = me->ToTempSummon())
                    if (Unit* trapped = summ->GetSummoner())
                        trapped->RemoveAurasDueToSpell(SPELL_IMPALED);

                me->DespawnOrUnsummon();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!hasTrappedUnit)
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_FAIL_BONED)
                    if (InstanceScript* instance = me->GetInstanceScript())
                        instance->SetData(DATA_BONED_ACHIEVEMENT, uint32(false));
            }
        };
};

class spell_marrowgar_coldflame : public SpellScriptLoader
{
    public:
        spell_marrowgar_coldflame() : SpellScriptLoader("spell_marrowgar_coldflame") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            class ColdflameCheck
            {
                public:
                    ColdflameCheck(Unit* caster)
                        : m_caster(caster)
                    { }

                    bool operator()(WorldObject* object) const
                    {
                        if (Unit* target = object->ToUnit())
                            if (target->HasAura(SPELL_IMPALED) ||
                                target->HasAura(SPELL_BONE_SPIKE_PROTECTION))
                                return true;

                        return true;
                    }

                private:
                    Unit* m_caster;
            };

            void FilterTargets(WorldObjectList& targets)
            {
                if (Creature* caster = GetCreatureCaster())
                {
                    if (targets.empty())
                    {
                        FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
                        return;
                    }

                    WorldObjectList tempTargets = targets;

                    targets.remove_if(ColdflameCheck(caster));

                    if (targets.empty())
                        targets = tempTargets;
                    else
                        tempTargets = targets;

                    targets.remove_if(Trinity::UnitAuraCheck(true, SPELL_BONE_SPIKE_PROTECTION));

                    if (targets.empty())
                        targets = tempTargets;

                    if (targets.size() > 1)
                        targets.remove_if(ExcludeTargetCheck(caster->GetVictim()));

                    if (targets.size() > 1)
                        Trinity::Containers::RandomResizeList(targets, 1);
                }
            }

            void HandleScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    caster->GetAI()->SetGUID(target->GetGUID(), TYPE_COLDFLAME_GUID);
                    caster->CastSpell(target, uint32(GetEffectValue()), true);
                }
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_marrowgar_coldflame_bonestorm : public SpellScriptLoader
{
    public:
        spell_marrowgar_coldflame_bonestorm() : SpellScriptLoader("spell_marrowgar_coldflame_bonestorm") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                for (uint8 i = 0; i < 4; ++i)
                    GetCaster()->CastSpell(GetHitUnit(), uint32(GetEffectValue() + i), true);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_marrowgar_coldflame_damage : public SpellScriptLoader
{
    public:
        spell_marrowgar_coldflame_damage() : SpellScriptLoader("spell_marrowgar_coldflame_damage") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            bool CanBeAppliedOn(Unit* target)
            {
                if (target->HasAura(SPELL_IMPALED))
                    return false;

                if (target->GetExactDist2d(GetOwner()) > GetSpellInfo()->Effects[EFFECT_0].CalcRadius())
                    return false;

                if (Aura* aur = target->GetAura(GetId()))
                    if (aur->GetOwner() != GetOwner())
                        return false;

                return true;
            }

            void Register() override
            {
                DoCheckAreaTarget += AuraCheckAreaTargetFn(aura_script_impl::CanBeAppliedOn);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_marrowgar_bone_storm : public SpellScriptLoader
{
    public:
        spell_marrowgar_bone_storm() : SpellScriptLoader("spell_marrowgar_bone_storm") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void RecalculateDamage()
            {
                float dist = GetHitUnit()->GetExactDist2d(GetCaster());

                if (dist >= 9.0f)
                    dist -= 9.0f;
                else
                    dist = 0.0f;

                SetHitDamage(int32(GetHitDamage() / std::max(sqrtf(dist), 1.0f)));
            }

            void Register() override
            {
                OnHit += SpellHitFn(spell_script_impl::RecalculateDamage);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_marrowgar_bone_spike_graveyard : public SpellScriptLoader
{
    public:
        spell_marrowgar_bone_spike_graveyard() : SpellScriptLoader("spell_marrowgar_bone_spike_graveyard") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            class BoneSpikeCheck
            {
                public:
                    BoneSpikeCheck(Unit* excludeTarget)
                        : m_excludeTarget(excludeTarget)
                    { }

                    bool operator()(WorldObject* object) const
                    {
                        if (Unit* target = object->ToUnit())
                            if (m_excludeTarget == target ||
                                target->HasAura(SPELL_IMPALED) ||
                                target->HasAura(SPELL_BONE_SPIKE_PROTECTION))
                                return true;

                        return true;
                    }

                private:
                    Unit* m_excludeTarget;
            };

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                {
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
                    return;
                }

                if (Creature* caster = GetCreatureCaster())
                {
                    WorldObjectList tempTargets = targets;

                    Unit* victim = NULL;

                    if (HostileReference* ref = caster->getThreatManager().getCurrentVictim())
                        victim = ref->getTarget();

                    targets.remove_if(BoneSpikeCheck(victim));

                    if (targets.empty())
                    {
                        targets.swap(tempTargets);

                        if (victim)
                            targets.remove_if(ExcludeTargetCheck(victim));

                        if (targets.empty())
                        {
                            FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
                            return;
                        }
                    }

                    uint8 boneSpikeCount = uint8(GetCaster()->GetMap()->GetSpawnMode() & 1 ? 3 : 1);

                    if (targets.size() > boneSpikeCount)
                        Trinity::Containers::RandomResizeList(targets, boneSpikeCount);

                    uint32 const BoneSpikeSummonId[3] = { 69062, 72669, 72670 };

                    uint8 i = 0;

                    for (auto itr = targets.begin(); itr != targets.end(); ++itr, ++i)
                        if (Unit* target = (*itr)->ToUnit())
                            target->CastSpell(target, BoneSpikeSummonId[i], true);

                    if (caster->IsAIEnabled())
                        caster->AI()->Talk(SAY_BONESPIKE);
                }
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_marrowgar_bone_slice : public SpellScriptLoader
{
    public:
        spell_marrowgar_bone_slice() : SpellScriptLoader("spell_marrowgar_bone_slice") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl()
            {
                targetsCount = 0;
            }

        private:
            void RemoveProtection()
            {
                if (Unit* caster = GetCaster())
                    if (InstanceScript* instance = caster->GetInstanceScript())
                        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_BONE_SPIKE_PROTECTION);
            }

            void CountTargets(WorldObjectList& targets)
            {
                targetsCount = std::min<uint32>(targets.size(), GetSpellInfo()->MaxAffectedTargets);
            }

            void SplitDamage()
            {
                GetHitUnit()->CastSpell(GetHitUnit(), SPELL_BONE_SPIKE_PROTECTION, true);

                if (!targetsCount)
                    return; // This spell can miss all targets

                SetHitDamage(GetHitDamage() / targetsCount);
            }

            void Register() override
            {
                BeforeCast += SpellCastFn(spell_script_impl::RemoveProtection);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::CountTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
                OnHit += SpellHitFn(spell_script_impl::SplitDamage);
            }

            uint32 targetsCount;
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_lord_marrowgar()
{
    new boss_lord_marrowgar();
    new npc_marrowgar_coldflame();
    new npc_marrowgar_bone_spike();

    new spell_marrowgar_coldflame();
    new spell_marrowgar_coldflame_bonestorm();
    new spell_marrowgar_coldflame_damage();
    new spell_marrowgar_bone_spike_graveyard();
    new spell_marrowgar_bone_storm();
    new spell_marrowgar_bone_slice();
}

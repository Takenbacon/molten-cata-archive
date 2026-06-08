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

#include "ScriptedCreature.h"
#include "ahnkahet.h"

enum Spells
{
    SPELL_BLOODTHIRST                       = 55968, // Trigger Spell + add aura
    SPELL_CONJURE_FLAME_SPHERE              = 55931,
    SPELL_FLAME_SPHERE_SUMMON_1             = 55895, // 1x 30106
    SPELL_FLAME_SPHERE_SUMMON_2             = 59511, // 1x 31686
    SPELL_FLAME_SPHERE_SUMMON_3             = 59512, // 1x 31687
    SPELL_FLAME_SPHERE_SPAWN_EFFECT         = 55891,
    SPELL_FLAME_SPHERE_VISUAL               = 55928,
    SPELL_FLAME_SPHERE_PERIODIC             = 55926,
    SPELL_FLAME_SPHERE_PERIODIC_H           = 59508,
    SPELL_FLAME_SPHERE_DEATH_EFFECT         = 55947,
    SPELL_EMBRACE_OF_THE_VAMPYR             = 55959,
    SPELL_EMBRACE_OF_THE_VAMPYR_H           = 59513,
    SPELL_VANISH                            = 55964,

    NPC_FLAME_SPHERE_1                      = 30106,
    NPC_FLAME_SPHERE_2                      = 31686,
    NPC_FLAME_SPHERE_3                      = 31687,

    SPELL_BEAM_VISUAL                       = 60342,
    SPELL_HOVER_FALL                        = 60425
};

enum Misc
{
    DATA_EMBRACE_DMG                        = 20000,
    H_DATA_EMBRACE_DMG                      = 40000
};

#define DATA_SPHERE_DISTANCE                25.0f
#define DATA_SPHERE_ANGLE_OFFSET            float(M_PI) / 2
#define DATA_GROUND_POSITION_Z              11.30809f

enum Yells
{
    SAY_1                                   = 0,
    SAY_WARNING                             = 1,
    SAY_AGGRO                               = 2,
    SAY_SLAY                                = 3,
    SAY_DEATH                               = 4,
    SAY_FEED                                = 5,
    SAY_VANISH                              = 6
};

enum Events
{
    EVENT_CONJURE_FLAME_SPHERES             = 1,
    EVENT_BLOODTHIRST,
    EVENT_VANISH,
    EVENT_JUST_VANISHED,
    EVENT_VANISHED,

    // Flame Sphere
    EVENT_START_MOVE,
    EVENT_DESPAWN
};

class DelayEventCastDummy : public BasicEvent
{
public:
    DelayEventCastDummy(Creature* creature) : me(creature) { }

    bool Execute(uint64, uint32) override
    {
        std::list<Creature*> triggers;
        me->GetCreatureListWithEntryInGrid(triggers, 30181, 200.0f);
        if (!triggers.empty())
            for (auto& trigger : triggers)
                trigger->CastSpell(me, SPELL_BEAM_VISUAL, true);

        return true;
    }

private:
    Creature* me;
};

class boss_prince_taldaram : public CreatureScript
{
public:
    boss_prince_taldaram() : CreatureScript("boss_prince_taldaram") { }

    struct boss_prince_taldaramAI : public BossAI
    {
        boss_prince_taldaramAI(Creature* creature) : BossAI(creature, DATA_PRINCE_TALDARAM)
        {
            me->SetDisableGravity(true);
            me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
            _embraceTakenDamage = 0;
            vanished = false;
        }

        void InitializeAI() override
        {
            if (!CheckSpheres())
            {
                me->NearTeleportTo(me->GetHomePosition());
                me->m_Events.AddEvent(new DelayEventCastDummy(me), me->m_Events.CalculateTime(3000));
            }

            _Reset();
        }

        void Reset() override
        {
            _Reset();
            vanished = false;
            me->SetVisible(true);
            SetCombatMovement(true);
            me->RemoveAurasDueToSpell(SPELL_BEAM_VISUAL);
            flameSphereTargetGUID.Clear();
            embraceTargetGUID.Clear();
            _embraceTakenDamage = 0;
        }

        void EnterCombat(Unit* /*who*/) override
        {
            _EnterCombat();
            Talk(SAY_AGGRO);
            me->RemoveAurasDueToSpell(SPELL_HOVER_FALL);
            events.ScheduleEvent(EVENT_BLOODTHIRST, 10000);
            events.ScheduleEvent(EVENT_VANISH, urand(25000, 35000));
            events.ScheduleEvent(EVENT_CONJURE_FLAME_SPHERES, 5000);
        }

        void JustSummoned(Creature* summon) override
        {
            BossAI::JustSummoned(summon);

            switch (summon->GetEntry())
            {
                case NPC_FLAME_SPHERE_1:
                case NPC_FLAME_SPHERE_2:
                case NPC_FLAME_SPHERE_3:
                    summon->AI()->SetGUID(flameSphereTargetGUID);
                    break;
            }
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
                    case EVENT_BLOODTHIRST:
                        DoCast(me, SPELL_BLOODTHIRST);
                        events.ScheduleEvent(EVENT_BLOODTHIRST, 10000);
                        break;
                    case EVENT_CONJURE_FLAME_SPHERES:
                        if (Unit* victim = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                        {
                            flameSphereTargetGUID = victim->GetGUID();
                            DoCast(victim, SPELL_CONJURE_FLAME_SPHERE);
                        }

                        events.ScheduleEvent(EVENT_CONJURE_FLAME_SPHERES, 15000);
                        break;
                    case EVENT_VANISH:
                    {
                        vanished = true;
                        Talk(SAY_VANISH);
                        me->SetVisible(false);
                        SetCombatMovement(false);
                        events.DelayEvents(3000);

                        if (Unit* embraceTarget = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                            embraceTargetGUID = embraceTarget->GetGUID();

                        events.ScheduleEvent(EVENT_JUST_VANISHED, 2000);
                        events.ScheduleEvent(EVENT_VANISH, urand(25000, 35000));
                        break;
                    }
                    case EVENT_JUST_VANISHED:
                        if (Unit* embraceTarget = GetEmbraceTarget())
                            me->NearTeleportTo(embraceTarget->GetNearPosition(2.0f, float(M_PI)));

                        events.ScheduleEvent(EVENT_VANISHED, 500);
                        break;
                    case EVENT_VANISHED:
                        me->SetVisible(true);
                        SetCombatMovement(true);

                        if (Unit* embraceTarget = GetEmbraceTarget())
                            DoCast(embraceTarget, IsHeroic() ? SPELL_EMBRACE_OF_THE_VAMPYR_H : SPELL_EMBRACE_OF_THE_VAMPYR);

                        Talk(SAY_FEED);
                        break;
                }
            }

            if (vanished)
                return;

            DoMeleeAttackIfReady();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            Unit* embraceTarget = GetEmbraceTarget();

            if (embraceTarget && embraceTarget->IsAlive())
            {
                _embraceTakenDamage += damage;
                if (_embraceTakenDamage > DUNGEON_MODE<uint32>(DATA_EMBRACE_DMG, H_DATA_EMBRACE_DMG))
                {
                    embraceTargetGUID.Clear();
                    me->CastStop();
                }
            }
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(SAY_DEATH);
            _JustDied();
        }

        void KilledUnit(Unit* victim) override
        {
            if (victim->GetTypeId() != TYPEID_PLAYER)
                return;

            if (victim->GetGUID() == embraceTargetGUID)
                embraceTargetGUID.Clear();

            Talk(SAY_SLAY);
        }
        
        bool CheckSpheres()
        {
            for (uint8 i = 0; i < 2; ++i)
                if (!instance->GetData(DATA_SPHERE_1 + i))
                    return false;

            RemovePrison();
            return true;
        }

        Unit* GetEmbraceTarget()
        {
            if (embraceTargetGUID)
                return ObjectAccessor::GetUnit(*me, embraceTargetGUID);

            return NULL;
        }

        void RemovePrison()
        {
            me->SetDisableGravity(false);
            me->RemoveByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            me->RemoveAurasDueToSpell(SPELL_BEAM_VISUAL);
            me->GetMotionMaster()->MoveFall();
            me->SetHomePosition(me->GetPositionX(), me->GetPositionY(), DATA_GROUND_POSITION_Z, me->GetOrientation());
            DoCast(SPELL_HOVER_FALL);
            me->GetMotionMaster()->MoveLand(0, me->GetHomePosition());
            Talk(SAY_WARNING);
            instance->HandleGameObject(instance->GetGuidData(DATA_PRINCE_TALDARAM_PLATFORM), true);
        }

    private:
        ObjectGuid flameSphereTargetGUID;
        ObjectGuid embraceTargetGUID;
        uint32 _embraceTakenDamage;
        bool vanished;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetAhnKahetAI<boss_prince_taldaramAI>(creature);
    }
};

// 30106, 31686, 31687 - Flame Sphere
class npc_prince_taldaram_flame_sphere : public CreatureScript
{
public:
    npc_prince_taldaram_flame_sphere() : CreatureScript("npc_prince_taldaram_flame_sphere") { }

    struct npc_prince_taldaram_flame_sphereAI : public ScriptedAI
    {
        npc_prince_taldaram_flame_sphereAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            DoCast(me, SPELL_FLAME_SPHERE_SPAWN_EFFECT, true);
            DoCast(me, SPELL_FLAME_SPHERE_VISUAL, true);

            flameSphereTargetGUID.Clear();

            me->SetCanFly(true);
            me->SetDisableGravity(true);

            _events.Reset();
            _events.ScheduleEvent(EVENT_START_MOVE, 3000);
            _events.ScheduleEvent(EVENT_DESPAWN, 10000);
        }

        void SetGUID(ObjectGuid guid, int32 /*id = 0*/) override
        {
            flameSphereTargetGUID = guid;
        }

        void EnterCombat(Unit* /*who*/) override { }

        void MoveInLineOfSight(Unit* /*who*/) override { }

        void UpdateAI(uint32 diff) override
        {
            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_START_MOVE:
                    {
                        DoCast(me, IsHeroic() ? SPELL_FLAME_SPHERE_PERIODIC_H : SPELL_FLAME_SPHERE_PERIODIC, true);

                        /// @todo: find correct values
                        float angleOffset = 0.0f;
                        float distOffset = DATA_SPHERE_DISTANCE;

                        switch (me->GetEntry())
                        {
                            case NPC_FLAME_SPHERE_1:
                                break;
                            case NPC_FLAME_SPHERE_2:
                                angleOffset = DATA_SPHERE_ANGLE_OFFSET;
                                break;
                            case NPC_FLAME_SPHERE_3:
                                angleOffset = -DATA_SPHERE_ANGLE_OFFSET;
                                break;
                        }

                        Unit* sphereTarget = ObjectAccessor::GetUnit(*me, flameSphereTargetGUID);

                        if (!sphereTarget)
                            return;

                        float angle = me->GetAngle(sphereTarget) + angleOffset;
                        float x = me->GetPositionX() + distOffset * std::cos(angle);
                        float y = me->GetPositionY() + distOffset * std::sin(angle);

                        me->GetMotionMaster()->MoveSplinePoint(x, y, me->GetPositionZ(), 3.0f, true, true);
                        break;
                    }
                    case EVENT_DESPAWN:
                        DoCast(me, SPELL_FLAME_SPHERE_DEATH_EFFECT, true);
                        me->DespawnOrUnsummon(1000);
                        break;
                }
            }
        }

    private:
        EventMap _events;
        ObjectGuid flameSphereTargetGUID;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_prince_taldaram_flame_sphereAI(creature);
    }
};

// 193093, 193094 - Ancient Nerubian Device
class go_prince_taldaram_sphere : public GameObjectScript
{
public:
    go_prince_taldaram_sphere() : GameObjectScript("go_prince_taldaram_sphere") { }

    bool OnGossipHello(Player* /*player*/, GameObject* go) override
    {
        InstanceScript* instance = go->GetInstanceScript();

        if (!instance)
            return false;

        Creature* PrinceTaldaram = ObjectAccessor::GetCreature(*go, instance->GetGuidData(DATA_PRINCE_TALDARAM));

        if (PrinceTaldaram && PrinceTaldaram->IsAlive())
        {
            go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
            go->SetGoState(GO_STATE_ACTIVE);

            switch (go->GetEntry())
            {
                case GO_SPHERE_1:
                    instance->SetData(DATA_SPHERE_1, DONE);
                    PrinceTaldaram->AI()->Talk(SAY_1);
                    break;
                case GO_SPHERE_2:
                    instance->SetData(DATA_SPHERE_2, DONE);
                    PrinceTaldaram->AI()->Talk(SAY_1);
                    break;
            }

            ENSURE_AI(boss_prince_taldaram::boss_prince_taldaramAI, PrinceTaldaram->AI())->CheckSpheres();
        }

        return true;
    }
};

// 55931 - Conjure Flame Sphere
class spell_prince_taldaram_conjure_flame_sphere : public SpellScriptLoader
{
public:
    spell_prince_taldaram_conjure_flame_sphere() : SpellScriptLoader("spell_prince_taldaram_conjure_flame_sphere") { }

    class spell_prince_taldaram_conjure_flame_sphere_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_prince_taldaram_conjure_flame_sphere_SpellScript);

        bool Validate(SpellInfo const* /*spellInfo*/) override
        {
            if (!sSpellMgr->GetSpellInfo(SPELL_FLAME_SPHERE_SUMMON_1)
                || !sSpellMgr->GetSpellInfo(SPELL_FLAME_SPHERE_SUMMON_2)
                || !sSpellMgr->GetSpellInfo(SPELL_FLAME_SPHERE_SUMMON_3))
                return false;

            return true;
        }

        void HandleScript(SpellEffIndex /*effIndex*/)
        {
            Unit* caster = GetCaster();

            caster->CastSpell(caster, SPELL_FLAME_SPHERE_SUMMON_1, true);

            if (caster->GetMap()->IsHeroic())
            {
                caster->CastSpell(caster, SPELL_FLAME_SPHERE_SUMMON_2, true);
                caster->CastSpell(caster, SPELL_FLAME_SPHERE_SUMMON_3, true);
            }
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_prince_taldaram_conjure_flame_sphere_SpellScript::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_prince_taldaram_conjure_flame_sphere_SpellScript();
    }
};

// 55895, 59511, 59512 - Flame Sphere Summon
class spell_prince_taldaram_flame_sphere_summon : public SpellScriptLoader
{
public:
    spell_prince_taldaram_flame_sphere_summon() : SpellScriptLoader("spell_prince_taldaram_flame_sphere_summon") { }

    class spell_prince_taldaram_flame_sphere_summon_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_prince_taldaram_flame_sphere_summon_SpellScript);

        void SetDest(SpellDestination& dest)
        {
            Position offset = { 0.0f, 0.0f, 5.5f, 0.0f };
            dest.RelocateOffset(offset);
        }

        void Register() override
        {
            OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_prince_taldaram_flame_sphere_summon_SpellScript::SetDest, EFFECT_0, TARGET_DEST_CASTER);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_prince_taldaram_flame_sphere_summon_SpellScript();
    }
};

class spell_prince_taldaram_flame_sphere_periodic : public SpellScriptLoader
{
public:
    spell_prince_taldaram_flame_sphere_periodic() : SpellScriptLoader("spell_prince_taldaram_flame_sphere_periodic") { }

    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl);

        void HandleTick(AuraEffect const* aurEff)
        {
            if (urand(0, 9) < 9)
                PreventDefaultAction();
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_script_impl();
    }
};

void AddSC_boss_taldaram()
{
    new boss_prince_taldaram();
    new npc_prince_taldaram_flame_sphere();
    new go_prince_taldaram_sphere();
    new spell_prince_taldaram_conjure_flame_sphere();
    new spell_prince_taldaram_flame_sphere_summon();
    new spell_prince_taldaram_flame_sphere_periodic();
}

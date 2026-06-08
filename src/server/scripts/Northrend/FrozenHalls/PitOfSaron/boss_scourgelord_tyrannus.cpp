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
#include "pit_of_saron.h"
#include "Vehicle.h"
#include "MoveSplineInit.h"

enum Yells
{
    // Gorkun
    SAY_GORKUN_INTRO_2              = 0,
    SAY_GORKUN_OUTRO_1              = 1,
    SAY_GORKUN_OUTRO_2              = 2,

    // Tyrannus
    SAY_AMBUSH_1                    = 3,
    SAY_AMBUSH_2                    = 4,
    SAY_GAUNTLET_START              = 5,
    SAY_TYRANNUS_INTRO_1            = 6,
    SAY_TYRANNUS_INTRO_3            = 7,
    SAY_AGGRO                       = 8,
    SAY_SLAY                        = 9,
    SAY_DEATH                       = 10,
    SAY_MARK_RIMEFANG_1             = 11,
    SAY_MARK_RIMEFANG_2             = 12,
    SAY_DARK_MIGHT_1                = 13,
    SAY_DARK_MIGHT_2                = 14,

    // Jaina
    SAY_JAYNA_OUTRO_3               = 3,
    SAY_JAYNA_OUTRO_4               = 4,
    SAY_JAYNA_OUTRO_5               = 5,

    // Sylvanas
    SAY_SYLVANAS_OUTRO_3            = 3,
    SAY_SYLVANAS_OUTRO_4            = 4
};

enum Spells
{
    SPELL_OVERLORD_BRAND            = 69172,
    SPELL_OVERLORD_BRAND_HEAL       = 69190,
    SPELL_OVERLORD_BRAND_DAMAGE     = 69189,
    SPELL_FORCEFUL_SMASH            = 69155,
    SPELL_UNHOLY_POWER              = 69167,
    SPELL_MARK_OF_RIMEFANG          = 69275,
    SPELL_HOARFROST                 = 69246,

    SPELL_ICY_BLAST                 = 69232,
    SPELL_ICY_BLAST_AURA            = 69238,

    SPELL_EJECT_ALL_PASSENGERS      = 50630,
    SPELL_FULL_HEAL                 = 43979,
};

enum Events
{
    EVENT_OVERLORD_BRAND    = 1,
    EVENT_FORCEFUL_SMASH    = 2,
    EVENT_UNHOLY_POWER      = 3,
    EVENT_MARK_OF_RIMEFANG  = 4,

    // Rimefang
    EVENT_MOVE              = 5,
    EVENT_HOARFROST         = 6,
    EVENT_ICY_BLAST         = 7,

    EVENT_INTRO_1           = 8,
    EVENT_INTRO_2           = 9,
    EVENT_INTRO_3           = 10,
    EVENT_COMBAT_START      = 11,
};

enum Phases
{
    PHASE_NONE      = 0,
    PHASE_INTRO     = 1,
    PHASE_COMBAT    = 2,
    PHASE_OUTRO     = 3
};

enum Actions
{
    ACTION_START_INTRO      = 1,
    ACTION_START_RIMEFANG   = 2,
    ACTION_START_OUTRO      = 3,
    ACTION_END_COMBAT       = 4,
};

#define GUID_HOARFROST 1

G3D::Vector3 RimefangPath[10] =
{
    { 1017.299f, 168.9740f, 642.9259f },
    { 1047.868f, 126.4931f, 665.0453f },
    { 1069.828f, 138.3837f, 665.0453f },
    { 1063.042f, 164.5174f, 665.0453f },
    { 1031.158f, 195.1441f, 665.0453f },
    { 1019.087f, 197.8038f, 665.0453f },
    { 967.6233f, 168.9670f, 665.0453f },
    { 969.1198f, 140.4722f, 665.0453f },
    { 986.7153f, 141.6424f, 665.0453f },
    { 1012.601f, 142.4965f, 665.0453f },
};

static Position const LandPos = { 1022.7670f, 158.5618f, 628.1562f, 5.2375f }; // Tyrannus combat start position

class boss_tyrannus : public CreatureScript
{
public:
    boss_tyrannus() : CreatureScript("boss_tyrannus") { }

    struct boss_tyrannusAI : public BossAI
    {
        boss_tyrannusAI(Creature* creature) : BossAI(creature, DATA_TYRANNUS), didIntro(false) { }

        void InitializeAI() override 
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            Reset();
            JustReachedHome();
        }

        void Reset() override
        {
            if (me->IsSummon())
                return;

            events.Reset();
            events.SetPhase(PHASE_NONE);
            instance->SetBossState(DATA_TYRANNUS, NOT_STARTED);

            if (Creature* rimefang = GetRimefang())
                rimefang->DespawnOrUnsummon();
        }

        void JustReachedHome() override
        {
            if (me->IsSummon())
                return;

            if (Creature* rimefang = me->SummonCreature(NPC_RIMEFANG, me->GetPosition()))
                me->EnterVehicle(rimefang);
        }

        Creature* GetRimefang()
        {
            return me->FindNearestCreature(NPC_RIMEFANG, 200.0f);
        }

        void KilledUnit(Unit* victim) override
        {
            if (victim->GetTypeId() == TYPEID_PLAYER)
                Talk(SAY_SLAY);
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(SAY_DEATH);
            instance->SetBossState(DATA_TYRANNUS, DONE);

            // Stop combat for Rimefang
            if (Creature* rimefang = GetRimefang())
                rimefang->AI()->DoAction(ACTION_END_COMBAT);
        }

        void DoAction(int32 actionId) override
        {
            if (actionId == ACTION_START_INTRO && !didIntro)
            {
                Talk(SAY_TYRANNUS_INTRO_1);
                events.SetPhase(PHASE_INTRO);
                events.ScheduleEvent(EVENT_INTRO_1, 14000, 0, PHASE_INTRO);
                instance->SetBossState(DATA_TYRANNUS, IN_PROGRESS);
                didIntro = true;
            }
        }

        void StartCombat()
        {
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            me->SetReactState(REACT_AGGRESSIVE);
            DoCast(me, SPELL_FULL_HEAL);
            DoZoneInCombat();
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.SetPhase(PHASE_COMBAT);
            events.ScheduleEvent(EVENT_OVERLORD_BRAND, urand(5000, 7000));
            events.ScheduleEvent(EVENT_FORCEFUL_SMASH, urand(14000, 16000));
            events.ScheduleEvent(EVENT_MARK_OF_RIMEFANG, urand(25000, 27000));
            Talk(SAY_AGGRO);
            _EnterCombat();
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim() && !events.IsInPhase(PHASE_INTRO))
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_INTRO_1:
                        instance->DoAction(ACTION_TYRANNUS_INTRO);
                        events.ScheduleEvent(EVENT_INTRO_2, 14000, 0, PHASE_INTRO);
                        break;
                    case EVENT_INTRO_2:
                        Talk(SAY_TYRANNUS_INTRO_3);
                        events.ScheduleEvent(EVENT_INTRO_3, 12000, 0, PHASE_INTRO);
                        break;
                    case EVENT_INTRO_3:
                        me->ExitVehicle(&LandPos);
                        events.ScheduleEvent(EVENT_COMBAT_START, 4000, 0, PHASE_INTRO);
                        break;
                    case EVENT_COMBAT_START:
                        if (Creature* rimefang = GetRimefang())
                            rimefang->AI()->DoAction(ACTION_START_RIMEFANG);

                        StartCombat();
                        break;
                    case EVENT_OVERLORD_BRAND:
                        DoCast(SelectTarget(SELECT_TARGET_RANDOM, 1, 0.0f, true), SPELL_OVERLORD_BRAND);
                        events.ScheduleEvent(EVENT_OVERLORD_BRAND, urand(11000, 12000));
                        break;
                    case EVENT_FORCEFUL_SMASH:
                        DoCastVictim(SPELL_FORCEFUL_SMASH);
                        events.ScheduleEvent(EVENT_UNHOLY_POWER, 1000);
                        break;
                    case EVENT_UNHOLY_POWER:
                        Talk(SAY_DARK_MIGHT_1);
                        Talk(SAY_DARK_MIGHT_2);
                        DoCast(me, SPELL_UNHOLY_POWER);
                        events.ScheduleEvent(EVENT_FORCEFUL_SMASH, urand(40000, 48000));
                        break;
                    case EVENT_MARK_OF_RIMEFANG:
                        Talk(SAY_MARK_RIMEFANG_1);

                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.0f, true))
                        {
                            Talk(SAY_MARK_RIMEFANG_2, target);
                            DoCast(target, SPELL_MARK_OF_RIMEFANG);
                        }

                        events.ScheduleEvent(EVENT_MARK_OF_RIMEFANG, urand(24000, 26000));
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

        bool CanAIAttack(const Unit* who) const
        {
            switch (who->GetEntry())
            {
                case NPC_MARTIN_VICTUS_2:
                case NPC_GORKUN_IRONSKULL_2:
                case NPC_FREED_SLAVE_1_ALLIANCE:
                case NPC_FREED_SLAVE_2_ALLIANCE:
                case NPC_FREED_SLAVE_3_ALLIANCE:
                case NPC_FREED_SLAVE_1_HORDE:
                case NPC_FREED_SLAVE_2_HORDE:
                case NPC_FREED_SLAVE_3_HORDE:
                    return false;
                default:
                    return true;
            }
        }

    private:
        bool didIntro;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetPitOfSaronAI<boss_tyrannusAI>(creature);
    }
};

class boss_rimefang : public CreatureScript
{
public:
    boss_rimefang() : CreatureScript("boss_rimefang") { }

    struct boss_rimefangAI : public ScriptedAI
    {
        boss_rimefangAI(Creature* creature) : ScriptedAI(creature), _vehicle(creature->GetVehicleKit())
        {
            ASSERT(_vehicle);
            _currentWaypoint = 0;
        }

        void Reset() override
        {
            _events.Reset();
            _events.SetPhase(PHASE_NONE);
            me->SetCanFly(true);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
            _currentWaypoint = 0;
            _hoarfrostTargetGUID.Clear();
        }

        void DoAction(int32 actionId) override
        {
            if (actionId == ACTION_START_RIMEFANG)
            {
                SetCombatMovement(false);
                _events.SetPhase(PHASE_COMBAT);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                DoZoneInCombat();
                me->SetReactState(REACT_PASSIVE);
                _events.ScheduleEvent(EVENT_MOVE, 2000, 0, PHASE_COMBAT);
                _events.ScheduleEvent(EVENT_ICY_BLAST, 15000, 0, PHASE_COMBAT);
            }
            else if (actionId == ACTION_END_COMBAT)
            {
                me->RemoveAllAurasOnEvade();
                me->DeleteThreatList();
                me->CombatStop(true);
                me->StopMoving();
                me->GetMotionMaster()->MoveSplinePoint(876.6729f, 187.5317f, 669.1518f, 20.0f, false, true);
                me->DespawnOrUnsummon(me->GetSplineDuration());
            }
        }

        void Move()
        {
            Movement::MoveSplineInit init(me);

            for (uint8 i = 0; i < 10; i++)
                init.Path().push_back(RimefangPath[i]);

            init.SetCyclic();
            init.SetFly();
            init.SetSmooth();
            init.SetVelocity(18.0f);
            init.Launch();
        }

        void SetGUID(ObjectGuid guid, int32 type) override
        {
            if (type == GUID_HOARFROST)
            {
                _hoarfrostTargetGUID = guid;
                _events.ScheduleEvent(EVENT_HOARFROST, 1000);
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim() && !_events.IsInPhase(PHASE_COMBAT))
                return;

            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_MOVE:
                        Move();
                        break;
                    case EVENT_ICY_BLAST:
                        DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true), SPELL_ICY_BLAST);
                        _events.ScheduleEvent(EVENT_ICY_BLAST, 15000, 0, PHASE_COMBAT);
                        break;
                    case EVENT_HOARFROST:
                        if (Unit* target = ObjectAccessor::GetUnit(*me, _hoarfrostTargetGUID))
                        {
                            DoCast(target, SPELL_HOARFROST);
                            _hoarfrostTargetGUID.Clear();
                        }
                        break;
                }
            }
        }

    private:
        Vehicle* _vehicle;
        ObjectGuid _hoarfrostTargetGUID;
        EventMap _events;
        uint8 _currentWaypoint;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_rimefangAI(creature);
    }
};

class player_overlord_brandAI : public PlayerAI
{
public:
    player_overlord_brandAI(Player* player, ObjectGuid casterGUID) : PlayerAI(player), _tyrannusGUID(casterGUID) { }

    void DamageDealt(Unit* /*victim*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
    {
        if (Creature* tyrannus = ObjectAccessor::GetCreature(*me, _tyrannusGUID))
            if (Unit* victim = tyrannus->GetVictim())
                me->CastCustomSpell(SPELL_OVERLORD_BRAND_DAMAGE, SPELLVALUE_BASE_POINT0, damage, victim, true, NULL, NULL, tyrannus->GetGUID());
    }

    void HealDone(Unit* /*target*/, uint32& addHealth) override
    {
        if (Creature* tyrannus = ObjectAccessor::GetCreature(*me, _tyrannusGUID))
            me->CastCustomSpell(SPELL_OVERLORD_BRAND_HEAL, SPELLVALUE_BASE_POINT0, int32(addHealth * 5.5f), tyrannus, true, NULL, NULL, tyrannus->GetGUID());
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    ObjectGuid _tyrannusGUID;
};

class spell_tyrannus_overlord_brand : public SpellScriptLoader
{
public:
    spell_tyrannus_overlord_brand() : SpellScriptLoader("spell_tyrannus_overlord_brand") { }

    class spell_tyrannus_overlord_brand_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_tyrannus_overlord_brand_AuraScript);

    public:
        spell_tyrannus_overlord_brand_AuraScript()
        {
            oldAI = nullptr;
            oldAIState = AI_STATE_NONE;
        }

    private:
        bool Load() override
        {
            return GetCaster() && GetCaster()->GetEntry() == NPC_TYRANNUS;
        }

        void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if (GetTarget()->GetTypeId() != TYPEID_PLAYER)
                return;

            oldAI = GetTarget()->GetAI();
            oldAIState = GetTarget()->GetAIState();
            GetTarget()->SetAI(new player_overlord_brandAI(GetTarget()->ToPlayer(), GetCasterGUID()));
            GetTarget()->SetAIState(AI_STATE_ENABLED);
        }

        void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if (GetTarget()->GetTypeId() != TYPEID_PLAYER)
                return;

            GetTarget()->SetAIState(oldAIState);
            UnitAI* thisAI = GetTarget()->GetAI();
            GetTarget()->SetAI(oldAI);
            delete thisAI;
        }

        void Register() override
        {
            AfterEffectApply += AuraEffectApplyFn(spell_tyrannus_overlord_brand_AuraScript::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            AfterEffectRemove += AuraEffectRemoveFn(spell_tyrannus_overlord_brand_AuraScript::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        }

        UnitAI* oldAI;
        uint8 oldAIState;
    };

    AuraScript* GetAuraScript() const override
    {
        return new spell_tyrannus_overlord_brand_AuraScript();
    }
};

class spell_tyrannus_mark_of_rimefang : public SpellScriptLoader
{
public:
    spell_tyrannus_mark_of_rimefang() : SpellScriptLoader("spell_tyrannus_mark_of_rimefang") { }

    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl);

        void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            Unit* caster = GetCaster();

            if (!caster)
                return;

            if (InstanceScript* instance = caster->GetInstanceScript())
                if (Creature* rimefang = ObjectAccessor::GetCreature(*caster, instance->GetGuidData(DATA_RIMEFANG)))
                    rimefang->AI()->SetGUID(GetTarget()->GetGUID(), GUID_HOARFROST);
        }

        void Register() override
        {
            OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_script_impl();
    }
};

// 69232 - Icy Blast
class spell_tyrannus_rimefang_icy_blast : public SpellScriptLoader
{
public:
    spell_tyrannus_rimefang_icy_blast() : SpellScriptLoader("spell_tyrannus_rimefang_icy_blast") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        bool Validate(SpellInfo const* /*spellInfo*/) override
        {
            if (!sSpellMgr->GetSpellInfo(SPELL_ICY_BLAST_AURA))
                return false;

            return true;
        }

        void HandleTriggerMissile(SpellEffIndex effIndex)
        {
            if (Position const* pos = GetHitDest())
                if (TempSummon* summon = GetCaster()->SummonCreature(NPC_ICY_BLAST, *pos, TEMPSUMMON_TIMED_DESPAWN, 60000))
                    summon->CastSpell(summon, SPELL_ICY_BLAST_AURA, true);
        }

        void Register() override
        {
            OnEffectHit += SpellEffectFn(spell_script_impl::HandleTriggerMissile, EFFECT_1, SPELL_EFFECT_TRIGGER_MISSILE);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

class at_tyrannus_event_starter : public AreaTriggerScript
{
public:
    at_tyrannus_event_starter() : AreaTriggerScript("at_tyrannus_event_starter") { }

    bool OnTrigger(Player* player, const AreaTriggerEntry* /*at*/) override
    {
        if (player->IsGameMaster())
            return true;

        if (InstanceScript* instance = player->GetInstanceScript())
        {
            if (instance->GetBossState(DATA_TYRANNUS) != NOT_STARTED)
                return true;

            if (Creature* tyrannus = player->FindNearestCreature(NPC_TYRANNUS, 100.0f))
                tyrannus->AI()->DoAction(ACTION_START_INTRO);
        }

        return true;
    }
};

void AddSC_boss_tyrannus()
{
    new boss_tyrannus();
    new boss_rimefang();
    new spell_tyrannus_overlord_brand();
    new spell_tyrannus_mark_of_rimefang();
    new spell_tyrannus_rimefang_icy_blast();
    new at_tyrannus_event_starter();
}

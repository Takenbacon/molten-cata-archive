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
#include "CreatureTextMgr.h"
#include "MoveSpline.h"
#include "MoveSplineInit.h"
#include "naxxramas.h"

enum
{
    ACTION_START_FIGHT              = -1,
    ACTION_FEUGEN_DIED              = -2,
    ACTION_STALAGG_DIED             = -3,
    ACTION_MAGNETIC_PULL_START      = -4,
    ACTION_MAGNETIC_PULL_END        = -5,
    ACTION_POLARITY_SWITCH_FAILED   = -6,

    TYPE_POLARITY_SWITCH            = 76047605,

    SPELL_POSITIVE_CHARGE           = 28059,
    SPELL_POSITIVE_CHARGE_STACK     = 29659,

    SPELL_NEGATIVE_CHARGE           = 28084,
    SPELL_NEGATIVE_CHARGE_STACK     = 29660,
};

const CreatureSpawn MiniBossSP[2] =
{
    // Stalagg
    { 15929, { 3450.449951f, -2931.419922f, 312.09100f, 5.49779f } },
    // Feugen
    { 15930, { 3508.139893f, -2988.649902f, 312.09201f, 2.37365f } },
};

const Position TeslaCoilSP[2] =
{
    // Stalagg
    { 3487.762f, -2911.198f, 319.4061f, 3.909538f },
    // Feugen
    { 3527.807f, -2952.382f, 319.3258f, 3.909538f },
};

const GOSpawn TeslaCoilGOSP[2] =
{
    // Stalagg
    { 181478, { 3487.324f, -2911.383f, 318.8983f, 3.141593f, 0.f, 0.f, -1.f, 0.f } },
    // Feugen
    { 181477, { 3527.940f, -2952.263f, 318.8983f, 3.141593f, 0.f, 0.f, -1.f, 0.f } },
};

class boss_thaddius : public CreatureScript
{
    public:
        boss_thaddius() : CreatureScript("boss_thaddius") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_THADDIUS) { }

            enum
            {
                EVENT_SHIFT                     = 1,
                EVENT_CHAIN                     = 2,
                EVENT_BERSERK                   = 3,
                EVENT_BALL_LIGHTNING            = 4,
                EVENT_RESET_ANTISPAM            = 5,

                SPELL_POLARITY_SHIFT            = 28089,
                SPELL_BALL_LIGHTNING            = 28299,
                SPELL_CHAIN_LIGHTNING           = 28167,
                SPELL_BERSERK                   = 27680,
                SPELL_THADIUS_SPAWN             = 28160,

                SAY_GREET                       = 0,
                SAY_AGGRO                       = 1,
                SAY_SLAY                        = 2,
                SAY_ELECT                       = 3,
                SAY_DEATH                       = 4,
                SAY_SCREAM                      = 5,
                WARNING_COIL_OVERLOAD           = 2,

                ACTION_RESPAWN_FEUGEN           = 1,
                ACTION_RESPAWN_STALAGG          = 2,
                ACTION_OVERLOAD_COILS_START     = 3,
                ACTION_OVERLOAD_COILS_FINISH    = 4,
                ACTION_SAY_AWAKEN               = 5,
                ACTION_ENABLE_FRAME             = 6,
            };

            std::array<ObjectGuid, 2> teslaCoilGUID;
            std::array<ObjectGuid, 2> teslaCoilGOGUID;
            bool feugenDied;
            bool stalaggDied;
            bool slayAntiSpam;
            bool polaritySwitch;

            void InitializeAI() override
            {
                Reset();
                JustReachedHome();
                SetCombatMovement(false);
            }

            void Reset() override
            {
                _Reset();
                feugenDied = false;
                stalaggDied = false;
                slayAntiSpam = false;
                polaritySwitch = true;
                DespawnCreatureContainer(teslaCoilGUID);
                DespawnGOContainer(teslaCoilGOGUID);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_POSITIVE_CHARGE);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_NEGATIVE_CHARGE);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_POSITIVE_CHARGE_STACK);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_NEGATIVE_CHARGE_STACK);

                if (Creature* stalagg = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_STALAGG)))
                {
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, stalagg);
                    stalagg->DespawnOrUnsummon();
                }

                if (Creature* feugen = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_FEUGEN)))
                {
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, feugen);
                    feugen->DespawnOrUnsummon();
                }

                for (uint8 i = 0; i < 2; ++i)
                    if (GameObject* teslaCoilGO = me->SummonGameObject(TeslaCoilGOSP[i].entry, TeslaCoilGOSP[i].spawnPos, 0, GO_STATE_ACTIVE))
                        teslaCoilGOGUID[i] = teslaCoilGO->GetGUID();

                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void JustReachedHome() override
            {
                if (me->IsAlive())
                {
                    static const uint32 teslaCoilSpell[2] =
                    {
                        28097,
                        28109,
                    };

                    for (uint8 i = 0; i < 2; ++i)
                    {
                        me->SummonCreature(MiniBossSP[i].entry, MiniBossSP[i].spawnPos);

                        if (Creature* teslaCoil = me->SummonCreature(16218, TeslaCoilSP[i]))
                        {
                            teslaCoilGUID[i] = teslaCoil->GetGUID();
                            teslaCoil->CastSpell(teslaCoil, teslaCoilSpell[i], false);
                        }
                    }

                    DoCast(SPELL_THADIUS_SPAWN);
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_START_FIGHT:
                        {
                            if (!me->IsInCombat())
                            {
                                me->SetInCombatWithZone();

                                if (Creature* stalagg = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_STALAGG)))
                                {
                                    stalagg->SetInCombatWithZone();
                                    instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, stalagg);
                                }

                                if (Creature* feugen = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_FEUGEN)))
                                {
                                    feugen->SetInCombatWithZone();
                                    instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, feugen);
                                }
                            }
                        }
                        break;
                    case ACTION_FEUGEN_DIED:
                        {
                            feugenDied = true;

                            if (Creature* feugen = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_FEUGEN)))
                                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, feugen);

                            if (stalaggDied)
                                StartFight();
                            else
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESPAWN_FEUGEN), me->m_Events.CalculateTime(2500), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_STALAGG_DIED:
                        {
                            stalaggDied = true;

                            if (Creature* stalagg = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_STALAGG)))
                                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, stalagg);

                            if (feugenDied)
                                StartFight();
                            else
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESPAWN_STALAGG), me->m_Events.CalculateTime(2500), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_RESPAWN_FEUGEN:
                        {
                            feugenDied = false;

                            if (Creature* feugen = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_FEUGEN)))
                            {
                                feugen->Respawn();
                                feugen->SetInCombatWithZone();
                                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, feugen);
                            }
                        }
                        break;
                    case ACTION_RESPAWN_STALAGG:
                        {
                            stalaggDied = false;

                            if (Creature* stalagg = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_STALAGG)))
                            {
                                stalagg->Respawn();
                                stalagg->SetInCombatWithZone();
                                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, stalagg);
                            }
                        }
                        break;
                    case ACTION_OVERLOAD_COILS_START:
                        {
                            for (uint8 i = 0; i < 2; ++i)
                            {
                                if (Creature* coil = ObjectAccessor::GetCreature(*me, teslaCoilGUID[i]))
                                {
                                    coil->RemoveAllAurasOnEvade();
                                    coil->CastSpell(me, 28159, false);
                                }
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OVERLOAD_COILS_FINISH), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_OVERLOAD_COILS_FINISH:
                        {
                            for (uint8 i = 0; i < 2; ++i)
                            {
                                if (GameObject* coil = ObjectAccessor::GetGameObject(*me, teslaCoilGOGUID[i]))
                                    coil->SetGoState(GO_STATE_READY);

                                if (Creature* coil = ObjectAccessor::GetCreature(*me, teslaCoilGUID[i]))
                                {
                                    sCreatureTextMgr->SendChat(coil, WARNING_COIL_OVERLOAD, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                    coil->DespawnOrUnsummon(2000);
                                }
                            }

                            me->RemoveAura(SPELL_THADIUS_SPAWN);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENABLE_FRAME), me->m_Events.CalculateTime(500), true, DEFAULT_BASIC_EVENT_ID);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_AWAKEN), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_ENABLE_FRAME:
                        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                        break;
                    case ACTION_SAY_AWAKEN:
                        Talk(SAY_AGGRO);
                        events.ScheduleEvent(EVENT_BALL_LIGHTNING, 5000);
                        events.ScheduleEvent(EVENT_SHIFT, 30000);
                        events.ScheduleEvent(EVENT_CHAIN, urand(10000, 20000));
                        events.ScheduleEvent(EVENT_BERSERK, 360000);
                        break;
                    case ACTION_POLARITY_SWITCH_FAILED:
                        polaritySwitch = false;
                        break;
                }
            }

            void StartFight()
            {
                if (Creature* stalagg = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_STALAGG)))
                    stalagg->DespawnOrUnsummon(10000);

                if (Creature* feugen = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_FEUGEN)))
                    feugen->DespawnOrUnsummon(10000);

                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OVERLOAD_COILS_START), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == TYPE_POLARITY_SWITCH)
                    return uint32(polaritySwitch);

                return 0;
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
            }

            void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetReactState() != REACT_AGGRESSIVE)
                    me->SetReactState(REACT_AGGRESSIVE);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_POSITIVE_CHARGE);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_NEGATIVE_CHARGE);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_POSITIVE_CHARGE_STACK);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_NEGATIVE_CHARGE_STACK);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdatePlayerVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHIFT:
                            DoCastAOE(SPELL_POLARITY_SHIFT);
                            events.ScheduleEvent(EVENT_SHIFT, 30000);
                            return;
                        case EVENT_CHAIN:
                            DoCastVictim(SPELL_CHAIN_LIGHTNING);
                            events.ScheduleEvent(EVENT_CHAIN, urand(10000, 20000));
                            return;
                        case EVENT_BERSERK:
                            DoCast(me, SPELL_BERSERK);
                            return;
                        case EVENT_BALL_LIGHTNING:
                            {
                                if (!me->IsWithinMeleeRange(me->GetVictim()))
                                    if (Unit* target = SelectTarget(SELECT_TARGET_TOPAGGRO, 0, 0.f, true))
                                        DoCast(target, SPELL_BALL_LIGHTNING);

                                events.ScheduleEvent(EVENT_BALL_LIGHTNING, 1500);
                            }
                            break;
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_stalagg : public CreatureScript
{
    public:
        boss_stalagg() : CreatureScript("boss_stalagg") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , slayAntiSpam(false)
            { }

            enum
            {
                EVENT_POWERSURGE        = 1,
                EVENT_RESET_ANTISPAM    = 2,

                SAY_STAL_AGGRO          = 0,
                SAY_STAL_SLAY           = 1,
                SAY_STAL_DEATH          = 2,
                EMOTE_DEATH             = 3,

                SPELL_POWERSURGE        = 54529,
            };

            EventMap events;
            bool slayAntiSpam;

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_MAGNETIC_PULL_START:
                        me->SetReactState(REACT_PASSIVE);
                        AttackStop();
                        break;
                    case ACTION_MAGNETIC_PULL_END:
                        me->SetReactState(REACT_AGGRESSIVE);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                Talk(SAY_STAL_AGGRO);
                events.ScheduleEvent(EVENT_POWERSURGE, urand(10000, 15000));

                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->DoAction(ACTION_START_FIGHT);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_STAL_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                Talk(SAY_STAL_DEATH);
                Talk(EMOTE_DEATH);

                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->DoAction(ACTION_STALAGG_DIED);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdatePlayerVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_POWERSURGE:
                            DoCast(SPELL_POWERSURGE);
                            events.ScheduleEvent(EVENT_POWERSURGE, urand(15000, 20000));
                            break;
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_feugen : public CreatureScript
{
    public:
        boss_feugen() : CreatureScript("boss_feugen") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , slayAntiSpam(false)
            { }

            enum
            {
                EVENT_MAGNETIC_PULL     = 1,
                EVENT_STATIC_FIELD      = 2,
                EVENT_RESET_ANTISPAM    = 3,

                SPELL_MAGNETIC_PULL     = 54517,
                SPELL_STATIC_FIELD      = 28135,

                SAY_FEUG_AGGRO          = 0,
                SAY_FEUG_SLAY           = 1,
                SAY_FEUG_DEATH          = 2,
                EMOTE_DEATH             = 3,
            };

            EventMap events;
            bool slayAntiSpam;

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_MAGNETIC_PULL_START:
                        me->SetReactState(REACT_PASSIVE);
                        AttackStop();
                        break;
                    case ACTION_MAGNETIC_PULL_END:
                        me->SetReactState(REACT_AGGRESSIVE);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                Talk(SAY_FEUG_AGGRO);
                events.ScheduleEvent(EVENT_STATIC_FIELD, 5000);
                events.ScheduleEvent(EVENT_MAGNETIC_PULL, 20000);

                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->DoAction(ACTION_START_FIGHT);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_FEUG_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                Talk(SAY_FEUG_DEATH);
                Talk(EMOTE_DEATH);

                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->DoAction(ACTION_FEUGEN_DIED);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdatePlayerVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MAGNETIC_PULL:
                            DoCastAOE(SPELL_MAGNETIC_PULL);
                            events.ScheduleEvent(EVENT_MAGNETIC_PULL, 20000);
                            break;
                        case EVENT_STATIC_FIELD:
                            DoCastAOE(SPELL_STATIC_FIELD);
                            events.ScheduleEvent(EVENT_STATIC_FIELD, 5000);
                            break;
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_thaddius_polarity_charge : public SpellScriptLoader
{
    public:
        spell_thaddius_polarity_charge(const char* scriptName, uint32 chargeSpellId, uint32 chargeBuffSpellId)
            : SpellScriptLoader(scriptName)
            , m_chargeSpellId(chargeSpellId)
            , m_chargeBuffSpellId(chargeBuffSpellId)
        { }

    private:
        uint32 m_chargeSpellId;
        uint32 m_chargeBuffSpellId;

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl(uint32 chargeSpellId, uint32 chargeBuffSpellId)
                : m_chargeSpellId(chargeSpellId)
                , m_chargeBuffSpellId(chargeBuffSpellId)
            { }

        private:
            uint32 m_chargeSpellId;
            uint32 m_chargeBuffSpellId;

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    uint8 count = 0;

                    for (auto itr = targets.begin(); itr != targets.end();)
                    {
                        if ((*itr)->GetGUID() != GetCaster()->GetGUID())
                        {
                            if (Player* target = (*itr)->ToPlayer())
                            {
                                if (target->HasAura(m_chargeSpellId))
                                {
                                    ++count;
                                    itr = targets.erase(itr);
                                }
                                else
                                    ++itr;
                            }
                        }
                    }

                    if (count)
                        GetCaster()->SetAuraStack(m_chargeBuffSpellId, GetCaster(), count + 1);
                    else
                        caster->RemoveAura(m_chargeBuffSpellId);
                }
            }

            void HandleDamage(SpellEffIndex effIndex)
            {
                if (Unit* target = GetHitUnit())
                    if (InstanceScript* instance = target->GetInstanceScript())
                        if (Creature* thaddius = ObjectAccessor::GetCreature(*target, instance->GetGuidData(DATA_THADDIUS)))
                            if (thaddius->IsAIEnabled())
                                thaddius->AI()->DoAction(ACTION_POLARITY_SWITCH_FAILED);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl(m_chargeSpellId, m_chargeBuffSpellId);
        }
};

class spell_thaddius_polarity_shift : public SpellScriptLoader
{
    public:
        spell_thaddius_polarity_shift() : SpellScriptLoader("spell_thaddius_polarity_shift") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.size() > 1)
                {
                    std::vector<WorldObject*> vector(targets.size());
                    std::copy(targets.begin(), targets.end(), vector.begin());
                    std::random_shuffle(vector.begin(), vector.end());

                    auto middle = std::next(vector.begin(), vector.size() / 2);

                    WorldObjectList positiveTargets(vector.begin(), middle);
                    WorldObjectList negativeTargets(middle, vector.end());

                    for (auto itr : positiveTargets)
                        if (Unit* target = itr->ToUnit())
                            target->CastSpell(target, SPELL_POSITIVE_CHARGE, true);

                    for (auto itr : negativeTargets)
                        if (Unit* target = itr->ToUnit())
                            target->CastSpell(target, SPELL_NEGATIVE_CHARGE, true);
                }
                else
                {
                    for (auto itr : targets)
                        if (Unit* target = itr->ToUnit())
                            target->CastSpell(target, RAND(SPELL_POSITIVE_CHARGE, SPELL_NEGATIVE_CHARGE), true);
                }
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_thaddius_feugen_tesla_passive : public SpellScriptLoader
{
    public:
        spell_thaddius_feugen_tesla_passive() : SpellScriptLoader("spell_thaddius_feugen_tesla_passive") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_FEUGEN_CHAIN  = 28111,
                SPELL_SHOCK         = 28099,

                WARNING_LINK_LOST   = 1,
            };

            void PeriodicTick(AuraEffect const* aurEff)
            {
                PreventDefaultAction();

                if (Unit* caster = GetTarget())
                {
                    if (InstanceScript* instance = caster->GetInstanceScript())
                    {
                        if (Creature* feugen = ObjectAccessor::GetCreature(*caster, instance->GetGuidData(DATA_FEUGEN)))
                        {
                            if (!feugen->IsAlive())
                                return;

                            if (feugen->HasAura(SPELL_FEUGEN_CHAIN))
                            {
                                if (caster->GetExactDist(feugen) > 65.f)
                                {
                                    if (caster->GetTypeId() == TYPEID_UNIT)
                                        sCreatureTextMgr->SendChat(caster->ToCreature(), WARNING_LINK_LOST, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);

                                    feugen->RemoveAura(SPELL_FEUGEN_CHAIN);
                                }
                            }
                            else if (caster->GetExactDist(feugen) <= 65.f)
                                caster->CastSpell(feugen, SPELL_FEUGEN_CHAIN, false);
                            else if (feugen->IsAIEnabled())
                            {
                                if (Unit* target = feugen->AI()->SelectTarget(SELECT_TARGET_NEAREST, 0, 0.f, true))
                                    caster->CastSpell(target, SPELL_SHOCK, false);
                            }
                        }
                    }
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::PeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_thaddius_stalagg_tesla_passive : public SpellScriptLoader
{
    public:
        spell_thaddius_stalagg_tesla_passive() : SpellScriptLoader("spell_thaddius_stalagg_tesla_passive") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_STALAGG_CHAIN = 28096,
                SPELL_SHOCK         = 28099,

                WARNING_LINK_LOST   = 1,
            };

            void PeriodicTick(AuraEffect const* aurEff)
            {
                PreventDefaultAction();

                if (Unit* caster = GetTarget())
                {
                    if (InstanceScript* instance = caster->GetInstanceScript())
                    {
                        if (Creature* stalagg = ObjectAccessor::GetCreature(*caster, instance->GetGuidData(DATA_STALAGG)))
                        {
                            if (!stalagg->IsAlive())
                                return;

                            if (stalagg->HasAura(SPELL_STALAGG_CHAIN))
                            {
                                if (caster->GetExactDist(stalagg) > 65.f)
                                {
                                    if (caster->GetTypeId() == TYPEID_UNIT)
                                        sCreatureTextMgr->SendChat(caster->ToCreature(), WARNING_LINK_LOST, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);

                                    stalagg->RemoveAura(SPELL_STALAGG_CHAIN);
                                }
                            }
                            else if (caster->GetExactDist(stalagg) <= 65.f)
                                caster->CastSpell(stalagg, SPELL_STALAGG_CHAIN, false);
                            else if (stalagg->IsAIEnabled())
                            {
                                if (Unit* target = stalagg->AI()->SelectTarget(SELECT_TARGET_NEAREST, 0, 0.f, true))
                                    caster->CastSpell(target, SPELL_SHOCK, false);
                            }
                        }
                    }
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::PeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_thaddius_magnetic_pull : public SpellScriptLoader
{
    public:
        spell_thaddius_magnetic_pull() : SpellScriptLoader("spell_thaddius_magnetic_pull") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl()
                : stalaggsVictim(NULL)
                , feugensVictim(NULL)
            { }

        private:

            enum
            {
                SPELL_POSITIVE_CHARGE = 28059,
                SPELL_NEGATIVE_CHARGE = 28084,
            };

            Unit* stalaggsVictim;
            Unit* feugensVictim;
            Position stalaggsVictimPos;
            Position feugensVictimPos;

            void SwitchThreat(Unit* boss, Unit* targetA, Unit* targetB)
            {
                float targetAThreat = boss->getThreatManager().getThreat(targetA);
                float targetBThreat = boss->getThreatManager().getThreat(targetB);

                boss->getThreatManager().modifyThreatPercent(targetA, -100);
                boss->getThreatManager().modifyThreatPercent(targetB, -100);

                boss->AddThreat(targetB, targetAThreat);
                boss->AddThreat(targetA, targetBThreat);
            }

            void FilterTargetsStalagg(WorldObjectList& targets)
            {
                if (!targets.empty())
                {
                    if (Unit* stalagg = targets.front()->ToUnit())
                    {
                        stalaggsVictim = stalagg->GetVictim();

                        if (stalaggsVictim)
                            stalaggsVictimPos = *stalaggsVictim;
                    }
                }
            }

            void FilterTargetsFeugen(WorldObjectList& targets)
            {
                if (!targets.empty())
                {
                    if (Unit* feugen = targets.front()->ToUnit())
                    {
                        feugensVictim = feugen->GetVictim();

                        if (feugensVictim)
                            feugensVictimPos = *feugensVictim;
                    }
                }
            }

            void ChangeStalaggsTarget(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (stalaggsVictim && feugensVictim && stalaggsVictim != feugensVictim)
                {
                    if (Unit* target = GetHitUnit())
                    {
                        SwitchThreat(target, stalaggsVictim, feugensVictim);

                        feugensVictim->SetTarget(target->GetGUID());
                        feugensVictim->GetMotionMaster()->MoveJump(stalaggsVictimPos, 30.f, 15.f, EVENT_JUMP, stalaggsVictimPos.GetOrientation());
                        target->m_Events.AddEvent(new DelayEventDoAction(target, ACTION_MAGNETIC_PULL_END), target->m_Events.CalculateTime(feugensVictim->GetSplineDuration() + 500));

                        if (target->IsAIEnabled())
                            target->GetAI()->DoAction(ACTION_MAGNETIC_PULL_START);
                    }
                }
            }

            void ChangeFeugensTarget(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (stalaggsVictim && feugensVictim && stalaggsVictim != feugensVictim)
                {
                    if (Unit* target = GetHitUnit())
                    {
                        SwitchThreat(target, stalaggsVictim, feugensVictim);

                        stalaggsVictim->SetTarget(target->GetGUID());
                        stalaggsVictim->GetMotionMaster()->MoveJump(feugensVictimPos, 30.f, 15.f, EVENT_JUMP, feugensVictimPos.GetOrientation());
                        target->m_Events.AddEvent(new DelayEventDoAction(target, ACTION_MAGNETIC_PULL_END), target->m_Events.CalculateTime(stalaggsVictim->GetSplineDuration() + 500));

                        if (target->IsAIEnabled())
                            target->GetAI()->DoAction(ACTION_MAGNETIC_PULL_START);
                    }
                }
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsStalagg, EFFECT_0, TARGET_UNIT_DEST_AREA_ENTRY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsFeugen, EFFECT_1, TARGET_UNIT_DEST_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ChangeStalaggsTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ChangeFeugensTarget, EFFECT_1, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class achievement_polarity_switch : public AchievementCriteriaScript
{
    public:
        achievement_polarity_switch() : AchievementCriteriaScript("achievement_polarity_switch") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            return target && target->GetAI()->GetData(TYPE_POLARITY_SWITCH);
        }
};

void AddSC_boss_thaddius()
{
    new boss_thaddius();
    new boss_stalagg();
    new boss_feugen();

    new spell_thaddius_polarity_charge("spell_thaddius_positive_charge", SPELL_POSITIVE_CHARGE, SPELL_POSITIVE_CHARGE_STACK);
    new spell_thaddius_polarity_charge("spell_thaddius_negative_charge", SPELL_NEGATIVE_CHARGE, SPELL_NEGATIVE_CHARGE_STACK);
    new spell_thaddius_polarity_shift();
    new spell_thaddius_feugen_tesla_passive();
    new spell_thaddius_stalagg_tesla_passive();
    new spell_thaddius_magnetic_pull();

    new achievement_polarity_switch();
}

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
#include "naxxramas.h"

enum
{
    ACTION_GATE_OPENED  = -1,
    
    TYPE_TRIGGER_ID     = 100,
    DATA_FIRST_ANCHOR   = 1,
    DATA_SECOND_ANCHOR  = 2,
    DATA_THIRD_ANCHOR   = 3,

    DATA_LIVING_SIDE    = 1,
    DATA_SPECTRAL_SIDE  = 2,
};

const Position AnchorSP[2][2] =
{
    { { 2643.72998f, -3399.67993f, 284.183014f, 6.09120f }, { 2643.72998f, -3321.72998f, 284.233002f, 6.19592f } },
    { { 2739.98999f, -3399.78002f, 284.295013f, 6.10865f }, { 2739.98999f, -3321.72998f, 284.231995f, 2.82743f } },
};

const Position LivingSideTriggerSP[6]=
{
    { 2714.56005f, -3430.61010f, 268.645996f, 1.41372f },
    { 2714.56005f, -3428.86010f, 268.645996f, 1.41372f },
    { 2692.15991f, -3430.75000f, 268.645996f, 1.60570f },
    { 2692.20996f, -3428.78002f, 268.645996f, 1.48353f },
    { 2669.58007f, -3430.75000f, 268.645996f, 1.37881f },
    { 2669.58007f, -3428.86010f, 268.645996f, 1.37881f },
};

const Position SpectralSideTriggerSP[5] =
{
    { 2664.87011f, -3340.75000f, 267.766998f, 5.93412f },
    { 2683.88989f, -3304.20996f, 267.768005f, 2.49582f },
    { 2700.27002f, -3322.35009f, 267.768005f, 3.52556f },
    { 2725.82006f, -3309.57006f, 267.769012f, 2.82743f },
    { 2733.45996f, -3349.38989f, 267.768005f, 1.78024f },
};

#define ZONE_LIVING_SIDE_Y_COORD    -3434.56f

#define ZONE_SPECTRAL_SIDE_Y_COORD  -3286.96f

#define ZONE_DELIMITER_Y_COORD      -3360.78f

#define ZONE_UPPER_SIDE_X_COORD     2749.62f

#define ZONE_LOWER_SIDE_X_COORD     2634.37f

static const bool UnitAtLivingSide(Unit* target)
{
    return (target->GetPositionX() < ZONE_UPPER_SIDE_X_COORD) &&
        (target->GetPositionX() > ZONE_LOWER_SIDE_X_COORD) &&
        (target->GetPositionY() < ZONE_DELIMITER_Y_COORD) &&
        (target->GetPositionY() > ZONE_LIVING_SIDE_Y_COORD);
}

static const bool UnitAtSpectralSide(Unit* target)
{
    return (target->GetPositionX() < ZONE_UPPER_SIDE_X_COORD) &&
        (target->GetPositionX() > ZONE_LOWER_SIDE_X_COORD) &&
        (target->GetPositionY() > ZONE_DELIMITER_Y_COORD) &&
        (target->GetPositionY() < ZONE_SPECTRAL_SIDE_Y_COORD);
}

class boss_gothik : public CreatureScript
{
    public:
        boss_gothik() : CreatureScript("boss_gothik") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_GOTHIK) { }

            enum
            {
                EVENT_SUMMON            = 1,
                EVENT_HARVEST           = 2,
                EVENT_BOLT              = 3,
                EVENT_TELEPORT          = 4,
                EVENT_SPEECH_2          = 5,
                EVENT_SPEECH_3          = 6,
                EVENT_SPEECH_4          = 7,
                EVENT_RESET_ANTISPAM    = 8,

                SPELL_HARVEST_SOUL      = 28679,
                SPELL_SHADOW_BOLT       = 29317,

                NPC_LIVE_TRAINEE        = 16124,
                NPC_LIVE_KNIGHT         = 16125,
                NPC_LIVE_RIDER          = 16126,
                NPC_DEAD_TRAINEE        = 16127,
                NPC_DEAD_KNIGHT         = 16148,
                NPC_DEAD_RIDER          = 16150,
                NPC_DEAD_HORSE          = 16149,
                NPC_GOTHIK_TRIGGER      = 16137,

                SAY_SPEECH_1            = 1,
                SAY_SPEECH_2            = 2,
                SAY_SPEECH_3            = 3,
                SAY_SPEECH_4            = 4,
                SAY_KILL                = 5,
                SAY_DEATH               = 6,
                SAY_TELEPORT            = 7,
            };

            GuidList anchorGUID;
            std::array<ObjectGuid, 6> livingSideTriggerGUID;
            std::array<ObjectGuid, 5> spectralSideTriggerGUID;
            uint8 waveId;
            uint8 m_sideId;
            bool thirtyPercentReached;
            bool slayAntiSpam;
            bool m_gateOpened;
            bool phaseTwo;

            void InitializeAI()
            {
                Reset();
                JustReachedHome();
                SetCombatMovement(false);
            }

            void Reset() override
            {
                _Reset();
                DespawnCreatureContainer(anchorGUID);
                DespawnCreatureContainer(livingSideTriggerGUID);
                DespawnCreatureContainer(spectralSideTriggerGUID);
                m_sideId = DATA_LIVING_SIDE;
                waveId = 1;
                phaseTwo = false;
                m_gateOpened = false;
                slayAntiSpam = false;
                thirtyPercentReached = false;
                me->SetReactState(REACT_PASSIVE);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                instance->SetData(DATA_GOTHIK_GATE, GO_STATE_ACTIVE);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void JustReachedHome() override
            {
                for (uint8 i = 0; i < 2; ++i)
                {
                    if (Creature* anchor = me->SummonCreature(NPC_GOTHIK_TRIGGER, AnchorSP[i][0]))
                    {
                        anchorGUID.push_back(anchor->GetGUID());

                        if (anchor->IsAIEnabled())
                            anchor->GetAI()->SetData(TYPE_TRIGGER_ID, DATA_FIRST_ANCHOR);
                    }

                    if (Creature* anchor = me->SummonCreature(NPC_GOTHIK_TRIGGER, AnchorSP[i][1]))
                    {
                        anchorGUID.push_back(anchor->GetGUID());

                        if (anchor->IsAIEnabled())
                            anchor->GetAI()->SetData(TYPE_TRIGGER_ID, DATA_SECOND_ANCHOR);
                    }
                }

                for (uint8 i = 0; i < 6; ++i)
                    if (Creature* trigger = me->SummonCreature(NPC_GOTHIK_TRIGGER, LivingSideTriggerSP[i]))
                        livingSideTriggerGUID[i] = trigger->GetGUID();

                for (uint8 i = 0; i < 5; ++i)
                {
                    if (Creature* trigger = me->SummonCreature(NPC_GOTHIK_TRIGGER, SpectralSideTriggerSP[i]))
                    {
                        spectralSideTriggerGUID[i] = trigger->GetGUID();

                        if (trigger->IsAIEnabled())
                            trigger->GetAI()->SetData(TYPE_TRIGGER_ID, DATA_THIRD_ANCHOR);
                    }
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                if (summoned->GetEntry() == NPC_GOTHIK_TRIGGER)
                    return;

                if (m_gateOpened && summoned->IsAIEnabled())
                    summoned->GetAI()->DoAction(ACTION_GATE_OPENED);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void SummonedCreatureDespawn(Creature* summoned) override
            {
                summons.Despawn(summoned);
            }

            bool IsOnSameSide(Unit* target) const
            {
                if (m_gateOpened)
                    return true;

                return m_sideId == DATA_LIVING_SIDE ? UnitAtLivingSide(target) : UnitAtSpectralSide(target);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_SPEECH_1);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                events.ScheduleEvent(EVENT_SPEECH_2, 4250);
                events.ScheduleEvent(EVENT_SUMMON, 30000);
                instance->SetData(DATA_GOTHIK_GATE, GO_STATE_READY);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_KILL);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                instance->SetData(DATA_GOTHIK_GATE, GO_STATE_ACTIVE);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void AttackStart(Unit* target) override
            {
                if (IsOnSameSide(target))
                    ScriptedAI::AttackStart(target);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!IsOnSameSide(attacker))
                    damage = 0;

                if (!phaseTwo)
                    damage = 0;
            }

            Unit* SelectVictim()
            {
                if (!phaseTwo)
                {
                    UpdatePlayerVictim();
                    return NULL;
                }

                bool playerFound = false;

                auto const& tauntAuras = me->GetAuraEffectsByType(SPELL_AURA_MOD_TAUNT);

                if (!tauntAuras.empty())
                {
                    // Auras are pushed_back, last caster will be on the end
                    for (auto aura = tauntAuras.rbegin(); aura != tauntAuras.rend(); ++aura)
                    {
                        if (Unit* caster = (*aura)->GetCaster())
                        {
                            if (IsOnSameSide(caster) && me->CanSeeOrDetect(caster, true) && me->IsValidAttackTarget(caster) && caster->isInAccessiblePlaceFor(me))
                            {
                                if (me->GetReactState() == REACT_PASSIVE)
                                    me->SetReactState(REACT_AGGRESSIVE);

                                AttackStart(caster);
                                return caster;
                            }
                        }
                    }
                }

                auto const& threatlist = me->getThreatManager().getThreatList();

                float threat = std::numeric_limits<float>::lowest();
                Unit* target = NULL;

                for (auto i = threatlist.begin(); i != threatlist.end(); ++i)
                {
                    if (Unit* currTarget = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                    {
                        if (!playerFound && currTarget->GetTypeId() == TYPEID_PLAYER && currTarget->IsAlive() && me->IsHostileTo(currTarget))
                            playerFound = true;

                        if ((*i)->getThreat() > threat && IsOnSameSide(currTarget) && me->CanSeeOrDetect(currTarget, true) && me->IsValidAttackTarget(currTarget) && currTarget->isInAccessiblePlaceFor(me))
                        {
                            threat = (*i)->getThreat();
                            target = currTarget;
                        }
                    }
                }

                if (target)
                {
                    if (me->GetReactState() == REACT_PASSIVE)
                        me->SetReactState(REACT_AGGRESSIVE);

                    AttackStart(target);
                    return target;
                }
                else if (!m_gateOpened)
                {
                    m_gateOpened = true;
                    DummyEntryCheckPredicate pred;
                    summons.DoAction(ACTION_GATE_OPENED, pred);
                    instance->SetData(DATA_GOTHIK_GATE, GO_STATE_ACTIVE);
                }
                else
                    EnterEvadeMode();

                return NULL;
            }

            bool UpdateVictim()
            {
                if (!me->IsInCombat())
                    return false;

                return SelectVictim() || !phaseTwo;
            }

            void SummonTraineesDefault()
            {
                if (Creature* trigger = ObjectAccessor::GetCreature(*me, livingSideTriggerGUID[0]))
                    me->CastSpell(trigger, 27884, true);

                if (Creature* trigger = ObjectAccessor::GetCreature(*me, livingSideTriggerGUID[4]))
                    me->CastSpell(trigger, 27884, true);

                if (Is25ManRaid())
                    if (Creature* trigger = ObjectAccessor::GetCreature(*me, livingSideTriggerGUID[2]))
                        me->CastSpell(trigger, 27884, true);
            }

            void SummonKnightsDefault()
            {
                if (Is25ManRaid())
                {
                    if (Creature* trigger = ObjectAccessor::GetCreature(*me, livingSideTriggerGUID[1]))
                        me->CastSpell(trigger, 28008, true);

                    if (Creature* trigger = ObjectAccessor::GetCreature(*me, livingSideTriggerGUID[5]))
                        me->CastSpell(trigger, 28008, true);
                }
                else
                {
                    if (Creature* trigger = ObjectAccessor::GetCreature(*me, livingSideTriggerGUID[2]))
                        me->CastSpell(trigger, 28008, true);
                }
            }

            void SummonRiderDefault()
            {
                if (Creature* trigger = ObjectAccessor::GetCreature(*me, livingSideTriggerGUID[3]))
                    me->CastSpell(trigger, 28010, true);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim() || !CheckInRoom())
                    return;

                events.Update(diff);

                if (!thirtyPercentReached && HealthBelowPct(30))
                {
                    thirtyPercentReached = true;

                    if (!m_gateOpened)
                    {
                        m_gateOpened = true;
                        DummyEntryCheckPredicate pred;
                        summons.DoAction(ACTION_GATE_OPENED, pred);
                        instance->SetData(DATA_GOTHIK_GATE, GO_STATE_ACTIVE);
                    }
                }

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SPEECH_2:
                            Talk(SAY_SPEECH_2);
                            events.ScheduleEvent(EVENT_SPEECH_3, 5000);
                            break;
                        case EVENT_SPEECH_3:
                            Talk(SAY_SPEECH_3);
                            events.ScheduleEvent(EVENT_SPEECH_4, 5200);
                            break;
                        case EVENT_SPEECH_4:
                            Talk(SAY_SPEECH_4);
                            break;
                        case EVENT_SUMMON:
                            {
                                uint32 nextWaveTimer = 0;

                                switch (waveId)
                                {
                                    case 1:
                                        SummonTraineesDefault();
                                        nextWaveTimer = 20000;
                                        break;
                                    case 2:
                                        SummonTraineesDefault();
                                        nextWaveTimer = 20000;
                                        break;
                                    case 3:
                                        SummonTraineesDefault();
                                        nextWaveTimer = 10000;
                                        break;
                                    case 4:
                                        SummonKnightsDefault();
                                        nextWaveTimer = 10000;
                                        break;
                                    case 5:
                                        SummonTraineesDefault();
                                        nextWaveTimer = 15000;
                                        break;
                                    case 6:
                                        SummonKnightsDefault();
                                        nextWaveTimer = 10000;
                                        break;
                                    case 7:
                                        SummonTraineesDefault();
                                        nextWaveTimer = 15000;
                                        break;
                                    case 8:
                                        SummonKnightsDefault();
                                        SummonTraineesDefault();
                                        nextWaveTimer = 10000;
                                        break;
                                    case 9:
                                        SummonRiderDefault();
                                        nextWaveTimer = 10000;
                                        break;
                                    case 10:
                                        SummonTraineesDefault();
                                        nextWaveTimer = 5000;
                                        break;
                                    case 11:
                                        SummonKnightsDefault();
                                        nextWaveTimer = 15000;
                                        break;
                                    case 12:
                                        SummonKnightsDefault();
                                        SummonTraineesDefault();
                                        nextWaveTimer = 10000;
                                        break;
                                    case 13:
                                        {
                                            SummonKnightsDefault();

                                            if (Is25ManRaid())
                                            {
                                                if (Creature* trigger = ObjectAccessor::GetCreature(*me, livingSideTriggerGUID[2]))
                                                    me->CastSpell(trigger, 27884, false);

                                                if (Creature* trigger = ObjectAccessor::GetCreature(*me, livingSideTriggerGUID[3]))
                                                    me->CastSpell(trigger, 27884, false);
                                            }

                                            nextWaveTimer = 10000;
                                        }
                                        break;
                                    case 14:
                                        SummonTraineesDefault();
                                        nextWaveTimer = 10000;
                                        break;
                                    case 15:
                                        SummonRiderDefault();
                                        nextWaveTimer = 5000;
                                        break;
                                    case 16:
                                        SummonKnightsDefault();
                                        nextWaveTimer = 5000;
                                        break;
                                    case 17:
                                        SummonTraineesDefault();
                                        nextWaveTimer = 20000;
                                        break;
                                    case 18:
                                        SummonTraineesDefault();
                                        SummonKnightsDefault();
                                        SummonRiderDefault();
                                        nextWaveTimer = 15000;
                                        break;
                                    case 19:
                                        SummonTraineesDefault();
                                        nextWaveTimer = 30000;
                                        break;
                                    case 20:
                                        phaseTwo = true;
                                        Talk(SAY_TELEPORT);
                                        DoCast(28026);
                                        me->SetReactState(REACT_AGGRESSIVE);
                                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                        events.ScheduleEvent(EVENT_BOLT, 1000);
                                        events.ScheduleEvent(EVENT_HARVEST, urand(3000, 15000));
                                        events.ScheduleEvent(EVENT_TELEPORT, 20000);
                                        return;
                                }

                                if (waveId >= 11 && !m_gateOpened)
                                {
                                    auto const &players = me->GetMap()->GetPlayers();

                                    bool playerOnLivingSide = false;
                                    bool playerOnSpectralSide = false;

                                    for (auto itr = players.begin(); itr != players.end(); ++itr)
                                    {
                                        if (Player* player = itr->GetSource())
                                        {
                                            if (player->IsAlive() && !player->IsGameMaster())
                                            {
                                                if (UnitAtLivingSide(player))
                                                    playerOnLivingSide = true;
                                                else if (UnitAtSpectralSide(player))
                                                    playerOnSpectralSide = true;
                                            }
                                        }

                                        if (playerOnLivingSide && playerOnSpectralSide)
                                            break;
                                    }

                                    if (!(playerOnLivingSide && playerOnSpectralSide))
                                    {
                                        m_gateOpened = true;
                                        DummyEntryCheckPredicate pred;
                                        summons.DoAction(ACTION_GATE_OPENED, pred);
                                        instance->SetData(DATA_GOTHIK_GATE, GO_STATE_ACTIVE);
                                    }
                                }

                                ++waveId;
                                events.ScheduleEvent(EVENT_SUMMON, nextWaveTimer);
                            }
                            break;
                        case EVENT_BOLT:
                            DoCastVictim(SPELL_SHADOW_BOLT);
                            events.ScheduleEvent(EVENT_BOLT, 1000);
                            break;
                        case EVENT_HARVEST:
                            DoCastVictim(SPELL_HARVEST_SOUL, true);
                            events.ScheduleEvent(EVENT_HARVEST, urand(20000, 25000));
                            break;
                        case EVENT_TELEPORT:
                            {
                                if (!thirtyPercentReached)
                                {
                                    me->SetReactState(REACT_PASSIVE);
                                    AttackStop();

                                    if (me->GetPositionY() < ZONE_DELIMITER_Y_COORD)
                                    {
                                        DoCast(28025);
                                        m_sideId = DATA_SPECTRAL_SIDE;
                                    }
                                    else
                                    {
                                        DoCast(28026);
                                        m_sideId = DATA_LIVING_SIDE;
                                    }

                                    events.ScheduleEvent(EVENT_TELEPORT, 20000);
                                }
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

class npc_gothik_anchor : public CreatureScript
{
    public:
        npc_gothik_anchor() : CreatureScript("npc_gothik_anchor") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , anchorId(0)
            { }

            uint8 anchorId;

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_TRIGGER_ID)
                    anchorId = data;
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == TYPE_TRIGGER_ID)
                    return anchorId;

                return 0;
            }
        };
};

struct GothikMinionAI : public ScriptedAI
{
    GothikMinionAI(Creature* creature, uint8 sideId)
        : ScriptedAI(creature)
        , m_sideId(sideId)
        , m_gateOpened(false)
    { }

    EventMap events;
    uint8 m_sideId;
    bool m_gateOpened;

    void InitializeAI()
    {
        Reset();
    }

    void Reset()
    {
        events.Reset();
    }

    void IsSummonedBy(Unit* /*summoner*/) override
    {
        if (m_sideId == DATA_LIVING_SIDE)
            DoCast(41232);
    }

    bool IsOnSameSide(Unit* target) const
    {
        if (m_gateOpened)
            return true;

        return m_sideId == DATA_LIVING_SIDE ? UnitAtLivingSide(target) : UnitAtSpectralSide(target);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_GATE_OPENED)
            m_gateOpened = true;
    }

    void AttackStart(Unit* target) override
    {
        if (IsOnSameSide(target))
            ScriptedAI::AttackStart(target);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
    {
        if (!IsOnSameSide(attacker))
            damage = 0;
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
    }

    void _JustDied()
    {
        events.Reset();
    }

    Unit* SelectVictim()
    {
        auto const& tauntAuras = me->GetAuraEffectsByType(SPELL_AURA_MOD_TAUNT);

        if (!tauntAuras.empty())
        {
            // Auras are pushed_back, last caster will be on the end
            for (auto aura = tauntAuras.rbegin(); aura != tauntAuras.rend(); ++aura)
            {
                if (Unit* caster = (*aura)->GetCaster())
                {
                    if (IsOnSameSide(caster) && me->CanSeeOrDetect(caster, true) && me->IsValidAttackTarget(caster) && caster->isInAccessiblePlaceFor(me))
                    {
                        if (me->GetReactState() == REACT_PASSIVE)
                            me->SetReactState(REACT_AGGRESSIVE);

                        AttackStart(caster);
                        return caster;
                    }
                }
            }
        }

        auto const& threatlist = me->getThreatManager().getThreatList();

        float threat = std::numeric_limits<float>::lowest();
        Unit* target = NULL;

        for (auto i = threatlist.begin(); i != threatlist.end(); ++i)
        {
            if (Unit* currTarget = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
            {
                if (((*i)->getThreat() > threat) && IsOnSameSide(currTarget) && me->CanSeeOrDetect(currTarget, true) && me->IsValidAttackTarget(currTarget) && currTarget->isInAccessiblePlaceFor(me))
                {
                    threat = (*i)->getThreat();
                    target = currTarget;
                }
            }
        }

        if (target)
        {
            if (me->GetReactState() == REACT_PASSIVE)
                me->SetReactState(REACT_AGGRESSIVE);

            AttackStart(target);
            return target;
        }
        else if (threatlist.empty())
            EnterEvadeMode();
        else if (me->GetReactState() == REACT_AGGRESSIVE)
        {
            me->SetReactState(REACT_PASSIVE);
            AttackStop();
        }

        return NULL;
    }

    bool UpdateVictim()
    {
        if (!me->IsInCombat())
            return false;

        return SelectVictim();
    }
};

class npc_gothik_unrelenting_trainee : public CreatureScript
{
    public:
        npc_gothik_unrelenting_trainee() : CreatureScript("npc_gothik_unrelenting_trainee") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public GothikMinionAI
        {
            creature_script_impl(Creature* creature) : GothikMinionAI(creature, DATA_LIVING_SIDE) { }

            enum
            {
                EVENT_DEATH_PLAGUE  = 1,

                SPELL_DEATH_PLAGUE  = 55604,
            };

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_DEATH_PLAGUE, urand(2500, 5000));
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                DoCast(27892);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_DEATH_PLAGUE)
                {
                    me->CastSpell((Unit*)NULL, SPELL_DEATH_PLAGUE, false);
                    events.ScheduleEvent(EVENT_DEATH_PLAGUE, urand(5000, 10000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_gothik_unrelenting_death_knight : public CreatureScript
{
    public:
        npc_gothik_unrelenting_death_knight() : CreatureScript("npc_gothik_unrelenting_death_knight") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public GothikMinionAI
        {
            creature_script_impl(Creature* creature) : GothikMinionAI(creature, DATA_LIVING_SIDE) { }

            enum
            {
                EVENT_SHADOW_MARK   = 1,

                SPELL_SHADOW_MARK   = 27825,
            };

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_SHADOW_MARK, urand(2500, 5000));
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                DoCast(27928);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_SHADOW_MARK)
                {
                    me->CastSpell((Unit*)NULL, SPELL_SHADOW_MARK, false);
                    events.ScheduleEvent(EVENT_SHADOW_MARK, urand(5000, 10000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_gothik_unrelenting_rider : public CreatureScript
{
    public:
        npc_gothik_unrelenting_rider() : CreatureScript("npc_gothik_unrelenting_rider") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public GothikMinionAI
        {
            creature_script_impl(Creature* creature) : GothikMinionAI(creature, DATA_LIVING_SIDE) { }

            enum
            {
                EVENT_SHADOW_BOLT_VOLLEY    = 1,

                SPELL_SHADOW_BOLT_VOLLEY    = 27831,
                SPELL_UNHOLY_AURA           = 55606,
            };

            void EnterCombat(Unit* /*who*/) override
            {
                DoCast(SPELL_UNHOLY_AURA);
                events.ScheduleEvent(EVENT_SHADOW_BOLT_VOLLEY, urand(3500, 7000));
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                DoCast(27935);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_SHADOW_BOLT_VOLLEY)
                {
                    me->CastSpell((Unit*)NULL, SPELL_SHADOW_BOLT_VOLLEY, false);
                    events.ScheduleEvent(EVENT_SHADOW_BOLT_VOLLEY, urand(3500, 7000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_gothik_spectral_trainee : public CreatureScript
{
    public:
        npc_gothik_spectral_trainee() : CreatureScript("npc_gothik_spectral_trainee") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public GothikMinionAI
        {
            creature_script_impl(Creature* creature) : GothikMinionAI(creature, DATA_SPECTRAL_SIDE) { }

            enum
            {
                EVENT_ARCANE_EXPLOSION  = 1,

                SPELL_ARCANE_EXPLOSION  = 27989,
            };

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_ARCANE_EXPLOSION, urand(1500, 3000));
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_ARCANE_EXPLOSION)
                {
                    me->CastSpell((Unit*)NULL, SPELL_ARCANE_EXPLOSION, false);
                    events.ScheduleEvent(EVENT_ARCANE_EXPLOSION, urand(1500, 3000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_gothik_spectral_death_knight : public CreatureScript
{
    public:
        npc_gothik_spectral_death_knight() : CreatureScript("npc_gothik_spectral_death_knight") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public GothikMinionAI
        {
            creature_script_impl(Creature* creature) : GothikMinionAI(creature, DATA_SPECTRAL_SIDE) { }

            enum
            {
                EVENT_WHIRLWIND = 1,

                SPELL_WHIRLWIND = 56408,
            };

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_WHIRLWIND, urand(2500, 5000));
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_WHIRLWIND)
                {
                    me->CastSpell((Unit*)NULL, SPELL_WHIRLWIND, false);
                    events.ScheduleEvent(EVENT_WHIRLWIND, urand(2500, 5000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_gothik_spectral_horse : public CreatureScript
{
    public:
        npc_gothik_spectral_horse() : CreatureScript("npc_gothik_spectral_horse") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public GothikMinionAI
        {
            creature_script_impl(Creature* creature) : GothikMinionAI(creature, DATA_SPECTRAL_SIDE) { }

            enum
            {
                EVENT_STOMP = 1,

                SPELL_STOMP = 27993,
            };

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_STOMP, urand(2500, 5000));
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_STOMP)
                {
                    me->CastSpell((Unit*)NULL, SPELL_STOMP, false);
                    events.ScheduleEvent(EVENT_STOMP, urand(3500, 7000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_gothik_spectral_rider : public CreatureScript
{
    public:
        npc_gothik_spectral_rider() : CreatureScript("npc_gothik_spectral_rider") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public GothikMinionAI
        {
            creature_script_impl(Creature* creature) : GothikMinionAI(creature, DATA_SPECTRAL_SIDE) { }

            enum
            {
                EVENT_UNHOLY_FRENZY = 1,

                SPELL_UNHOLY_FRENZY = 55648,
                SPELL_UNHOLY_AURA   = 55606,
            };

            void EnterCombat(Unit* /*who*/) override
            {
                DoCast(SPELL_UNHOLY_AURA);
                events.ScheduleEvent(EVENT_UNHOLY_FRENZY, urand(1500, 3000));
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_UNHOLY_FRENZY)
                {
                    me->CastSpell((Unit*)NULL, SPELL_UNHOLY_FRENZY, false);
                    events.ScheduleEvent(EVENT_UNHOLY_FRENZY, urand(10000, 15000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class condition_gothik_first_anchor_selector : public ConditionScript
{
    public:
        condition_gothik_first_anchor_selector() : ConditionScript("condition_gothik_first_anchor_selector") { }

    private:
        bool OnConditionCheck(Condition* condition, ConditionSourceInfo& sourceInfo)
        {
            const Creature* target = sourceInfo.mConditionTargets[0] ? sourceInfo.mConditionTargets[0]->ToCreature() : NULL;
            return target && target->IsAIEnabled() && target->AI()->GetData(TYPE_TRIGGER_ID) == DATA_FIRST_ANCHOR;
        }
};

class condition_gothik_second_anchor_selector : public ConditionScript
{
    public:
        condition_gothik_second_anchor_selector() : ConditionScript("condition_gothik_second_anchor_selector") { }

    private:
        bool OnConditionCheck(Condition* condition, ConditionSourceInfo& sourceInfo)
        {
            const Creature* target = sourceInfo.mConditionTargets[0] ? sourceInfo.mConditionTargets[0]->ToCreature() : NULL;
            return target && target->IsAIEnabled() && target->AI()->GetData(TYPE_TRIGGER_ID) == DATA_SECOND_ANCHOR;
        }
};

class condition_gothik_third_anchor_selector : public ConditionScript
{
    public:
        condition_gothik_third_anchor_selector() : ConditionScript("condition_gothik_third_anchor_selector") { }

    private:
        bool OnConditionCheck(Condition* condition, ConditionSourceInfo& sourceInfo)
        {
            const Creature* target = sourceInfo.mConditionTargets[0] ? sourceInfo.mConditionTargets[0]->ToCreature() : NULL;
            return target && target->IsAIEnabled() && target->AI()->GetData(TYPE_TRIGGER_ID) == DATA_THIRD_ANCHOR;
        }
};

class spell_gothik_shadow_bolt_volley : public SpellScriptLoader
{
    public:
        spell_gothik_shadow_bolt_volley() : SpellScriptLoader("spell_gothik_shadow_bolt_volley") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_SHADOW_MARK = 27825,
            };

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove_if(Trinity::UnitAuraCheck(false, SPELL_SHADOW_MARK));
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

class spell_gothik_soul_charge : public SpellScriptLoader
{
    public:
        spell_gothik_soul_charge(const char* scriptName, uint32 nextSouldChargeSpellId)
            : SpellScriptLoader(scriptName)
            , m_nextSouldChargeSpellId(nextSouldChargeSpellId)
        { }

    private:
        uint32 m_nextSouldChargeSpellId;

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl(uint32 nextSouldChargeSpellId)
                : m_nextSouldChargeSpellId(nextSouldChargeSpellId)
            { }

        private:
            uint32 m_nextSouldChargeSpellId;

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->CastSpell((Unit*)NULL, m_nextSouldChargeSpellId, false);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl(m_nextSouldChargeSpellId);
        }
};

class spell_gothik_soul_charge_summon : public SpellScriptLoader
{
    public:
        spell_gothik_soul_charge_summon(const char* scriptName, uint32 nextSouldChargeSpellId)
            : SpellScriptLoader(scriptName)
            , m_nextSouldChargeSpellId(nextSouldChargeSpellId)
        { }

    private:
        uint32 m_nextSouldChargeSpellId;

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl(uint32 nextSouldChargeSpellId)
                : m_nextSouldChargeSpellId(nextSouldChargeSpellId)
            { }

        private:
            uint32 m_nextSouldChargeSpellId;

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    if (target->IsSummon())
                        target->CastSpell((Unit*)NULL, m_nextSouldChargeSpellId, false, NULL, NULL, target->ToTempSummon()->GetSummonerGUID());
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl(m_nextSouldChargeSpellId);
        }
};

void AddSC_boss_gothik()
{
    new boss_gothik();
    new npc_gothik_anchor();
    new npc_gothik_unrelenting_trainee();
    new npc_gothik_unrelenting_death_knight();
    new npc_gothik_unrelenting_rider();
    new npc_gothik_spectral_trainee();
    new npc_gothik_spectral_death_knight();
    new npc_gothik_spectral_horse();
    new npc_gothik_spectral_rider();

    new condition_gothik_first_anchor_selector();
    new condition_gothik_second_anchor_selector();
    new condition_gothik_third_anchor_selector();

    new spell_gothik_shadow_bolt_volley();
    new spell_gothik_soul_charge("spell_gothik_trainee_to_first_anchor", 27929);
    new spell_gothik_soul_charge("spell_gothik_knight_to_first_anchor", 27893);
    new spell_gothik_soul_charge("spell_gothik_rider_to_first_anchor", 27936);
    new spell_gothik_soul_charge("spell_gothik_trainee_to_second_anchor", 27931);
    new spell_gothik_soul_charge("spell_gothik_knight_to_second_anchor", 27915);
    new spell_gothik_soul_charge("spell_gothik_rider_to_second_anchor", 27937);
    new spell_gothik_soul_charge_summon("spell_gothik_soul_charge_summon_trainee", 27921);
    new spell_gothik_soul_charge_summon("spell_gothik_soul_charge_summon_knight", 27932);
    new spell_gothik_soul_charge_summon("spell_gothik_soul_charge_summon_rider", 27939);
}

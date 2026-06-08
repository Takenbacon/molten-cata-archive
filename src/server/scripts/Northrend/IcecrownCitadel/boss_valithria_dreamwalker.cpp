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
#include "ObjectVisitors.hpp"

enum Texts
{
    // The Lich King
    SAY_LICH_KING_INTRO                     = 0,

    // Valithria Dreamwalker
    SAY_VALITHRIA_ENTER_COMBAT              = 0,
    SAY_VALITHRIA_DREAM_PORTAL              = 1,
    SAY_VALITHRIA_75_PERCENT                = 2,
    SAY_VALITHRIA_25_PERCENT                = 3,
    SAY_VALITHRIA_DEATH                     = 4,
    SAY_VALITHRIA_PLAYER_DEATH              = 5,
    SAY_VALITHRIA_BERSERK                   = 6,
    SAY_VALITHRIA_SUCCESS                   = 7,
};

enum Spells
{
    // Valithria Dreamwalker
    SPELL_COPY_DAMAGE                       = 71948,
    SPELL_DREAM_PORTAL_VISUAL_PRE           = 71304,
    SPELL_NIGHTMARE_PORTAL_VISUAL_PRE       = 71986,
    SPELL_NIGHTMARE_CLOUD                   = 71970,
    SPELL_NIGHTMARE_CLOUD_VISUAL            = 71939,
    SPELL_PRE_SUMMON_DREAM_PORTAL           = 72224,
    SPELL_PRE_SUMMON_NIGHTMARE_PORTAL       = 72480,
    SPELL_SUMMON_DREAM_PORTAL               = 71305,
    SPELL_SUMMON_NIGHTMARE_PORTAL           = 71987,
    SPELL_DREAMWALKERS_RAGE                 = 71189,
    SPELL_DREAM_SLIP                        = 71196,
    SPELL_ACHIEVEMENT_CHECK                 = 72706,
    SPELL_CLEAR_ALL                         = 71721,
    SPELL_AWARD_REPUTATION_BOSS_KILL        = 73843,
    SPELL_CORRUPTION_VALITHRIA              = 70904,

    // The Lich King
    SPELL_TIMER_GLUTTONOUS_ABOMINATION      = 70915,
    SPELL_TIMER_SUPPRESSER                  = 70912,
    SPELL_TIMER_BLISTERING_ZOMBIE           = 70914,
    SPELL_TIMER_RISEN_ARCHMAGE              = 70916,
    SPELL_TIMER_BLAZING_SKELETON            = 70913,
    SPELL_SUMMON_SUPPRESSER                 = 70936,
    SPELL_RECENTLY_SPAWNED                  = 72954,
    SPELL_SPAWN_CHEST                       = 71207,

    // Risen Archmage
    SPELL_CORRUPTION                        = 70602,
    SPELL_FROSTBOLT_VOLLEY                  = 70759,
    SPELL_MANA_VOID                         = 71179,
    SPELL_COLUMN_OF_FROST                   = 70704,
    SPELL_COLUMN_OF_FROST_DAMAGE            = 70702,

    // Blazing Skeleton
    SPELL_FIREBALL                          = 70754,
    SPELL_LEY_WASTE                         = 69325,

    // Suppresser
    SPELL_SUPPRESSION                       = 70588,

    // Blistering Zombie
    SPELL_ACID_BURST                        = 70744,

    // Gluttonous Abomination
    SPELL_GUT_SPRAY                         = 70633,
    SPELL_ROT_WORM_SPAWNER                  = 70675,

    // Dream Cloud
    SPELL_EMERALD_VIGOR                     = 70873,

    // Nightmare Cloud
    SPELL_TWISTED_NIGHTMARE                 = 71941,
};

#define SUMMON_PORTAL RAID_MODE<uint32>(SPELL_PRE_SUMMON_DREAM_PORTAL, SPELL_PRE_SUMMON_DREAM_PORTAL, \
                                        SPELL_PRE_SUMMON_NIGHTMARE_PORTAL, SPELL_PRE_SUMMON_NIGHTMARE_PORTAL)

#define EMERALD_VIGOR RAID_MODE<uint32>(SPELL_EMERALD_VIGOR, SPELL_EMERALD_VIGOR, \
                                        SPELL_TWISTED_NIGHTMARE, SPELL_TWISTED_NIGHTMARE)

enum Events
{
    // Valithria Dreamwalker
    EVENT_INTRO_TALK                        = 1,
    EVENT_BERSERK                           = 2,
    EVENT_DREAM_PORTAL                      = 3,

    // The Lich King
    EVENT_GLUTTONOUS_ABOMINATION_SUMMONER   = 5,
    EVENT_SUPPRESSER_SUMMONER               = 6,
    EVENT_BLISTERING_ZOMBIE_SUMMONER        = 7,
    EVENT_RISEN_ARCHMAGE_SUMMONER           = 8,
    EVENT_BLAZING_SKELETON_SUMMONER         = 9,

    // Risen Archmage
    EVENT_FROSTBOLT_VOLLEY                  = 10,
    EVENT_MANA_VOID                         = 11,
    EVENT_COLUMN_OF_FROST                   = 12,

    // Blazing Skeleton
    EVENT_FIREBALL                          = 13,
    EVENT_LEY_WASTE                         = 14,

    // Suppresser
    EVENT_SUPPRESSION                       = 15,

    // Gluttonous Abomination
    EVENT_GUT_SPRAY                         = 16,

    // Dream Cloud
    // Nightmare Cloud
    EVENT_CHECK_PLAYER                      = 17,
    EVENT_EXPLODE                           = 18,
};

enum Actions
{
    TYPE_MISSED_PORTALS                     = 100,

    ACTION_DREAM_SLIP                       = -1,
    ACTION_BERSERK                          = -2,
};

const Position ValithriaSP = { 4210.813f, 2484.443f, 364.9558f, 0.01745329f };

const Position RisenArchmageSP[4] =
{
    { 4223.399902f, 2465.110107f, 364.951996f, 2.39110f },
    { 4230.439941f, 2478.560059f, 364.953003f, 2.93215f },
    { 4230.529785f, 2490.219971f, 364.957001f, 3.36849f },
    { 4222.859863f, 2504.580078f, 364.959991f, 3.90954f },
};

class boss_valithria_dreamwalker : public CreatureScript
{
    public:
        boss_valithria_dreamwalker() : CreatureScript("boss_valithria_dreamwalker") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , summons(creature)
                , instance(creature->GetInstanceScript())
                , portalCount(RAID_MODE<uint32>(3, 8, 3, 8))
                , spawnHealth(creature->GetHealth())
            { }

            EventMap events;
            SummonList summons;
            InstanceScript* instance;
            uint32 const portalCount;
            uint32 missedPortals;
            uint32 spawnHealth;
            bool under25PercentTalkDone;
            bool over75PercentTalkDone;
            bool justDied;
            bool done;

            void InitializeAI() override
            {
                if (instance->GetBossState(DATA_VALITHRIA_DREAMWALKER) != DONE)
                {
                    me->SetReactState(REACT_PASSIVE);

                    // immune to percent heals
                    me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_OBS_MOD_HEALTH, true);
                    me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_HEAL_PCT, true);

                    // Glyph of Dispel Magic - not a percent heal by effect, its cast with custom basepoints
                    me->ApplySpellImmune(0, IMMUNITY_ID, 56131, true);

                    if (CreatureData const* data = sObjectMgr->GetCreatureData(me->GetSpawnId()))
                        if (data->curhealth)
                            spawnHealth = data->curhealth;

                    if (!me->isDead())
                        Reset();
                }
                else
                    me->DespawnOrUnsummon();
            }

            void Reset() override
            {
                events.Reset();
                summons.DespawnAll();
                missedPortals = 0;
                under25PercentTalkDone = false;
                over75PercentTalkDone = false;
                justDied = false;
                done = false;

                me->SetHealth(spawnHealth);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                instance->SetBossState(DATA_VALITHRIA_DREAMWALKER, NOT_STARTED);
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_ENCOUNTER_START:
                        {
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            DoCast(me, SPELL_COPY_DAMAGE);

                            if (Creature* lichKing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_VALITHRIA_LICH_KING)))
                            {
                                me->CombatStart(lichKing);
                                me->AddThreat(lichKing, 0.f);
                                lichKing->AddThreat(me, 0.f);
                            }

                            instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                            instance->SetBossState(DATA_VALITHRIA_DREAMWALKER, IN_PROGRESS);

                            events.ScheduleEvent(EVENT_INTRO_TALK, 15000);
                            events.ScheduleEvent(EVENT_DREAM_PORTAL, urand(45000, 48000));
                            events.ScheduleEvent(EVENT_BERSERK, 420000);
                        }
                        break;
                    case ACTION_ENCOUNTER_FAIL:
                        EnterEvadeMode();
                        break;
                    case ACTION_DREAM_SLIP:
                        {
                            if (Creature* lichKing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_VALITHRIA_LICH_KING)))
                                lichKing->CastSpell(lichKing, SPELL_SPAWN_CHEST, false);

                            if (Creature* trigger = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_VALITHRIA_TRIGGER)))
                                me->Kill(trigger);

                            DoCast(me, SPELL_CLEAR_ALL);
                            DoCast(me, SPELL_AWARD_REPUTATION_BOSS_KILL);
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            me->DespawnOrUnsummon(4000);
                        }
                        break;
                }
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == TYPE_MISSED_PORTALS)
                    return missedPortals;

                return 0;
            }

            void HealReceived(Unit* healer, uint32& heal) override
            {
                if (!me->hasLootRecipient())
                    me->SetLootRecipient(instance->GetValidLootRecipient());

                me->LowerPlayerDamageReq(heal);

                // encounter complete
                if (me->HealthAbovePctHealed(100, heal) && !done)
                {
                    done = true;
                    Talk(SAY_VALITHRIA_SUCCESS);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->RemoveAllAuras();
                    me->DeleteThreatList();
                    me->CombatStop(true);
                    me->setFaction(35);
                    DoCast(me, SPELL_ACHIEVEMENT_CHECK, true);
                    DoCastAOE(SPELL_DREAMWALKERS_RAGE);

                    events.Reset();
                    summons.DespawnAll();
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DREAM_SLIP), me->m_Events.CalculateTime(7500));
                    me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_DREAM_SLIP, me->GetGUID()), me->m_Events.CalculateTime(3500));
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                    instance->SetBossState(DATA_VALITHRIA_DREAMWALKER, DONE);

                    if (Creature* trigger = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_VALITHRIA_TRIGGER)))
                        if (trigger->IsAIEnabled())
                            trigger->GetAI()->DoAction(ACTION_ENCOUNTER_DONE);
                }
                else if (!over75PercentTalkDone && me->HealthAbovePctHealed(75, heal))
                {
                    over75PercentTalkDone = true;
                    Talk(SAY_VALITHRIA_75_PERCENT);
                }
                else if (instance->GetBossState(DATA_VALITHRIA_DREAMWALKER) == NOT_STARTED)
                    if (Creature* trigger = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_VALITHRIA_TRIGGER)))
                        if (trigger->IsAIEnabled())
                            trigger->GetAI()->DoAction(ACTION_ENCOUNTER_START);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->HealthBelowPctDamaged(25, damage))
                {
                    if (!under25PercentTalkDone)
                    {
                        under25PercentTalkDone = true;
                        Talk(SAY_VALITHRIA_25_PERCENT);
                    }

                    if (damage > me->GetHealth())
                    {
                        damage = 0;

                        if (!justDied)
                        {
                            justDied = true;
                            Talk(SAY_VALITHRIA_DEATH);
                            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                            instance->SetBossState(DATA_VALITHRIA_DREAMWALKER, FAIL);

                            if (Creature* trigger = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_VALITHRIA_TRIGGER)))
                                trigger->AI()->DoAction(ACTION_ENCOUNTER_FAIL);
                        }
                    }
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_DREAM_PORTAL_PRE_EFFECT:
                        summoned->m_Events.AddEvent(new DelayEventCastSpell(summoned, SPELL_SUMMON_DREAM_PORTAL, ObjectGuid::Empty, me->GetGUID()), summoned->m_Events.CalculateTime(15000));
                        summoned->m_Events.AddEvent(new DelayEventRemoveAura(summoned, SPELL_DREAM_PORTAL_VISUAL_PRE), summoned->m_Events.CalculateTime(15500));
                        summoned->DespawnOrUnsummon(21000);
                        break;
                    case NPC_NIGHTMARE_PORTAL_PRE_EFFECT:
                        summoned->m_Events.AddEvent(new DelayEventCastSpell(summoned, SPELL_SUMMON_NIGHTMARE_PORTAL, ObjectGuid::Empty, me->GetGUID()), summoned->m_Events.CalculateTime(15000));
                        summoned->m_Events.AddEvent(new DelayEventRemoveAura(summoned, SPELL_NIGHTMARE_PORTAL_VISUAL_PRE), summoned->m_Events.CalculateTime(15500));
                        summoned->DespawnOrUnsummon(21000);
                        break;
                }

                summons.Summon(summoned);
            }

            void SummonedCreatureDespawn(Creature* summoned) override
            {
                if (summoned->GetEntry() == NPC_DREAM_PORTAL || summoned->GetEntry() == NPC_NIGHTMARE_PORTAL)
                    if (summoned->AI()->GetData(TYPE_MISSED_PORTALS))
                        ++missedPortals;
            }

            void UpdateAI(uint32 diff) override
            {
                // does not enter combat
                if (instance->GetBossState(DATA_VALITHRIA_DREAMWALKER) != IN_PROGRESS)
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_INTRO_TALK:
                            Talk(SAY_VALITHRIA_ENTER_COMBAT);
                            break;
                        case EVENT_BERSERK:
                            {
                                Talk(SAY_VALITHRIA_BERSERK);

                                if (Creature* lichKing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_VALITHRIA_LICH_KING)))
                                    if (lichKing->IsAIEnabled())
                                        lichKing->AI()->DoAction(ACTION_BERSERK);
                            }
                            break;
                        case EVENT_DREAM_PORTAL:
                            {
                                if (!IsHeroic())
                                    Talk(SAY_VALITHRIA_DREAM_PORTAL);

                                for (uint32 i = 0; i < portalCount; ++i)
                                    DoCast(me, SUMMON_PORTAL);

                                events.ScheduleEvent(EVENT_DREAM_PORTAL, urand(45000, 48000));
                            }
                            break;
                    }
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_valithria_green_dragon_combat_trigger : public CreatureScript
{
    public:
        npc_valithria_green_dragon_combat_trigger() : CreatureScript("npc_valithria_green_dragon_combat_trigger") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            bool evadeCheck;

            void InitializeAI() override
            {
                me->SetReactState(REACT_PASSIVE);
                Reset();
            }

            void Reset() override
            {
                events.Reset();
                evadeCheck = false;
                me->m_Events.DeleteEventId(COMBAT_PULSE_EVENT_ID);
            }

            void EnterEvadeMode() override
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                {
                    if (Creature* valithria = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_VALITHRIA_DREAMWALKER)))
                        valithria->AI()->DoAction(ACTION_ENCOUNTER_FAIL);

                    if (Creature* lichKing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_VALITHRIA_LICH_KING)))
                        if (lichKing->IsAIEnabled())
                            lichKing->AI()->DoAction(ACTION_ENCOUNTER_FAIL);
                }

                ScriptedAI::EnterEvadeMode();
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ENCOUNTER_START:
                        {
                            if (!me->IsInCombat())
                                me->SetInCombatWithZone();
                        }
                        break;
                    case ACTION_ENCOUNTER_FAIL:
                        EnterEvadeMode();
                        break;
                    case ACTION_ENCOUNTER_DONE:
                        {
                            if (InstanceScript* instance = me->GetInstanceScript())
                                if (Creature* lichKing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_VALITHRIA_LICH_KING)))
                                    if (lichKing->IsAIEnabled())
                                        lichKing->AI()->DoAction(ACTION_ENCOUNTER_DONE);

                            me->DeleteThreatList();
                            me->CombatStop(true);
                            me->m_Events.DeleteEventId(COMBAT_PULSE_EVENT_ID);
                        }
                        break;
                }
            }

            void EnterCombat(Unit* target) override
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                {
                    if (Creature* lichKing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_VALITHRIA_LICH_KING)))
                        if (lichKing->IsAIEnabled())
                            lichKing->AI()->DoAction(ACTION_ENCOUNTER_START);

                    if (Creature* valithria = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_VALITHRIA_DREAMWALKER)))
                        if (valithria->IsAIEnabled())
                            valithria->AI()->DoAction(ACTION_ENCOUNTER_START);
                }

                me->m_Events.AddEvent(new CombatPulseEvent(me), me->m_Events.CalculateTime(500), true, COMBAT_PULSE_EVENT_ID);
            }

            bool CanAIAttack(Unit const* target) const override
            {
                return target->GetTypeId() == TYPEID_PLAYER;
            }

            void UpdateAI(uint32 /*diff*/) override
            {
                if (!me->IsInCombat())
                    return;

                auto const& threatList = me->getThreatManager().getThreatList();

                if (threatList.empty())
                {
                    EnterEvadeMode();
                    return;
                }

                // check evade every second tick
                evadeCheck ^= true;

                if (!evadeCheck)
                    return;

                // check if there is any player on threatlist, if not - evade
                for (auto itr = threatList.begin(); itr != threatList.end(); ++itr)
                    if (Unit* target = (*itr)->getTarget())
                        if (target->GetTypeId() == TYPEID_PLAYER && me->IsValidAttackTarget(target) && target->isInAccessiblePlaceFor(me))
                            return; // found any player, return

                EnterEvadeMode();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_valithria_the_lich_king_controller : public CreatureScript
{
    public:
        npc_valithria_the_lich_king_controller() : CreatureScript("npc_valithria_the_lich_king_controller") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , summons(creature)
            { }

            InstanceScript* instance;
            SummonList summons;
            EventMap events;
            bool berserk;

            void InitializeAI() override
            {
                me->SetReactState(REACT_PASSIVE);
                Reset();
            }

            void Reset() override
            {
                events.Reset();
                summons.DespawnAll();
                berserk = false;

                if (InstanceScript* instance = me->GetInstanceScript())
                    if (instance->GetBossState(DATA_VALITHRIA_DREAMWALKER) != DONE)
                        for (uint8 i = 0; i < 4; ++i)
                            if (Creature* mage = me->SummonCreature(NPC_RISEN_ARCHMAGE, RisenArchmageSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000))
                                mage->CastSpell(mage, SPELL_CORRUPTION, false);

                me->m_Events.DeleteEventId(COMBAT_PULSE_EVENT_ID);
            }

            void JustSummoned(Creature* summoned) override
            {
                // must not be in dream phase
                summoned->SetPhaseMask(1, true);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                if (berserk)
                {
                    if (Creature* valithria = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_VALITHRIA_DREAMWALKER)))
                    {
                        summoned->CombatStart(valithria);
                        summoned->AddThreat(valithria, std::numeric_limits<float>::max());
                    }
                }

                summons.Summon(summoned);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ENCOUNTER_START:
                        {
                            if (!me->IsInCombat())
                                me->SetInCombatWithZone();
                        }
                        break;
                    case ACTION_ENCOUNTER_FAIL:
                        EnterEvadeMode();
                        break;
                    case ACTION_ENCOUNTER_DONE:
                        events.Reset();
                        me->RemoveAllAuras();
                        me->DeleteThreatList();
                        me->CombatStop(true);
                        me->m_Events.DeleteEventId(COMBAT_PULSE_EVENT_ID);
                        break;
                    case ACTION_BERSERK:
                        berserk = true;
                        break;
                }
            }

            void EnterCombat(Unit* /*target*/) override
            {
                Talk(SAY_LICH_KING_INTRO);
                events.ScheduleEvent(EVENT_GLUTTONOUS_ABOMINATION_SUMMONER, 5000);
                events.ScheduleEvent(EVENT_SUPPRESSER_SUMMONER, 10000);
                events.ScheduleEvent(EVENT_BLISTERING_ZOMBIE_SUMMONER, 15000);
                events.ScheduleEvent(EVENT_RISEN_ARCHMAGE_SUMMONER, 20000);
                events.ScheduleEvent(EVENT_BLAZING_SKELETON_SUMMONER, 30000);

                for (auto guid : summons)
                    if (Creature* summoned = ObjectAccessor::GetCreature(*me, guid))
                        summoned->SetInCombatWithZone();

                me->m_Events.AddEvent(new CombatPulseEvent(me), me->m_Events.CalculateTime(500), true, COMBAT_PULSE_EVENT_ID);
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
                        case EVENT_GLUTTONOUS_ABOMINATION_SUMMONER:
                            DoCast(me, SPELL_TIMER_GLUTTONOUS_ABOMINATION);
                            break;
                        case EVENT_SUPPRESSER_SUMMONER:
                            DoCast(me, SPELL_TIMER_SUPPRESSER);
                            break;
                        case EVENT_BLISTERING_ZOMBIE_SUMMONER:
                            DoCast(me, SPELL_TIMER_BLISTERING_ZOMBIE);
                            break;
                        case EVENT_RISEN_ARCHMAGE_SUMMONER:
                            DoCast(me, SPELL_TIMER_RISEN_ARCHMAGE);
                            break;
                        case EVENT_BLAZING_SKELETON_SUMMONER:
                            DoCast(me, SPELL_TIMER_BLAZING_SKELETON);
                            break;
                    }
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class npc_valithria_risen_archmage : public CreatureScript
{
    public:
        npc_valithria_risen_archmage() : CreatureScript("npc_valithria_risen_archmage") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*target*/) override
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* trigger = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_VALITHRIA_TRIGGER)))
                        if (trigger->IsAIEnabled())
                            trigger->GetAI()->DoAction(ACTION_ENCOUNTER_START);

                me->FinishSpell(CURRENT_CHANNELED_SPELL, false);
                events.ScheduleEvent(EVENT_FROSTBOLT_VOLLEY, urand(5000, 15000));
                events.ScheduleEvent(EVENT_MANA_VOID, urand(20000, 25000));
                events.ScheduleEvent(EVENT_COLUMN_OF_FROST, urand(10000, 20000));
            }

            void JustSummoned(Creature* summoned) override
            {
                if (summoned->GetEntry() == NPC_COLUMN_OF_FROST)
                {
                    summoned->m_Events.AddEvent(new DelayEventCastSpell(summoned, SPELL_COLUMN_OF_FROST_DAMAGE), summoned->m_Events.CalculateTime(7500));
                    summoned->DespawnOrUnsummon(10000);
                }
                else if (summoned->GetEntry() == NPC_MANA_VOID)
                    summoned->DespawnOrUnsummon(36000);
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
                        case EVENT_FROSTBOLT_VOLLEY:
                            DoCast(me, SPELL_FROSTBOLT_VOLLEY);
                            events.ScheduleEvent(EVENT_FROSTBOLT_VOLLEY, urand(8000, 15000));
                            break;
                        case EVENT_MANA_VOID:
                            {
                                DoublePredicateSelector<PowersSelector, DefaultTargetSelector> checker(PowersSelector(POWER_MANA), DefaultTargetSelector(me, -15.0f));

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, checker))
                                    DoCast(target, SPELL_MANA_VOID);

                                events.ScheduleEvent(EVENT_MANA_VOID, urand(20000, 25000));
                            }
                            break;
                        case EVENT_COLUMN_OF_FROST:
                            {
                                Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, -10.0f, true);

                                if (!target)
                                    target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.f, true);

                                if (target)
                                    DoCast(target, SPELL_COLUMN_OF_FROST);

                                events.ScheduleEvent(EVENT_COLUMN_OF_FROST, urand(15000, 25000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_valithria_blazing_skeleton : public CreatureScript
{
    public:
        npc_valithria_blazing_skeleton() : CreatureScript("npc_valithria_blazing_skeleton") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*target*/) override
            {
                events.ScheduleEvent(EVENT_FIREBALL, urand(2000, 4000));
                events.ScheduleEvent(EVENT_LEY_WASTE, urand(15000, 20000));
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
                        case EVENT_FIREBALL:
                            {
                                if (!me->IsWithinMeleeRange(me->GetVictim()))
                                    DoCastVictim(SPELL_FIREBALL);

                                events.ScheduleEvent(EVENT_FIREBALL, urand(2000, 4000));
                            }
                            break;
                        case EVENT_LEY_WASTE:
                            DoCast(me, SPELL_LEY_WASTE);
                            events.ScheduleEvent(EVENT_LEY_WASTE, urand(15000, 20000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_valithria_suppresser : public CreatureScript
{
    public:
        npc_valithria_suppresser() : CreatureScript("npc_valithria_suppresser") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            EventMap events;
            InstanceScript* const instance;

            void Reset() override
            {
                events.Reset();
                me->SetReactState(REACT_PASSIVE);
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                if (Creature* valithria = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_VALITHRIA_DREAMWALKER)))
                    AttackStart(valithria);
            }

            void EnterCombat(Unit* /*target*/) override
            {
                events.ScheduleEvent(EVENT_SUPPRESSION, urand(10000, 15000));
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                // this code will never be reached while channeling
                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SUPPRESSION:
                            DoCastAOE(SPELL_SUPPRESSION);
                            events.ScheduleEvent(EVENT_SUPPRESSION, 5000);
                            break;
                    }
                }

                // this creature has REACT_PASSIVE so it does not always have victim here
                if (Unit* victim = me->GetVictim())
                    if (victim->GetEntry() != NPC_VALITHRIA_DREAMWALKER)
                        DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_valithria_blistering_zombie : public CreatureScript
{
    public:
        npc_valithria_blistering_zombie() : CreatureScript("npc_valithria_blistering_zombie") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void JustDied(Unit* /*killer*/) override
            {
                me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_ACID_BURST, ObjectGuid::Empty, ObjectGuid::Empty, true), me->m_Events.CalculateTime(50));
            }

            void UpdateAI(uint32 /*diff*/) override
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_valithria_gluttonous_abomination : public CreatureScript
{
    public:
        npc_valithria_gluttonous_abomination() : CreatureScript("npc_valithria_gluttonous_abomination") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset() override
            {
                events.Reset();
                events.ScheduleEvent(EVENT_GUT_SPRAY, urand(10000, 13000));
            }

            void JustDied(Unit* /*killer*/) override
            {
                DoCast(me, SPELL_ROT_WORM_SPAWNER, true);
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
                        case EVENT_GUT_SPRAY:
                            DoCast(me, SPELL_GUT_SPRAY);
                            events.ScheduleEvent(EVENT_GUT_SPRAY, urand(10000, 13000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_valithria_dream_portal : public CreatureScript
{
    public:
        npc_valithria_dream_portal() : CreatureScript("npc_valithria_dream_portal") { }

    private:
        struct creature_script_impl : public CreatureAI
        {
            creature_script_impl(Creature* creature)
                : CreatureAI(creature)
                , used(false)
            { }

            bool used;

            void OnSpellClick(Unit* /*clicker*/, bool& result) override
            {
                if (!result)
                    return;

                used = true;
                me->DespawnOrUnsummon();
            }

            uint32 GetData(uint32 type) const override
            {
                return (type == TYPE_MISSED_PORTALS && used) ? 0 : 1;
            }

            void UpdateAI(uint32 /*diff*/) override
            {
                UpdateVictim();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_valithria_dream_cloud : public CreatureScript
{
    public:
        npc_valithria_dream_cloud() : CreatureScript("npc_valithria_dream_cloud") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            EventMap events;
            InstanceScript* instance;

            void Reset() override
            {
                me->SetCorpseDelay(0);  // remove corpse immediately
                me->LoadCreaturesAddon();

                events.Reset();
                events.ScheduleEvent(EVENT_CHECK_PLAYER, 1000);
            }

            void UpdateAI(uint32 diff) override
            {
                // trigger
                if (instance->GetBossState(DATA_VALITHRIA_DREAMWALKER) != IN_PROGRESS)
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CHECK_PLAYER:
                            {
                                Player* player = NULL;
                                Trinity::AnyPlayerInObjectRangeCheck check(me, 5.0f);
                                Trinity::PlayerSearcher<Trinity::AnyPlayerInObjectRangeCheck> searcher(me, player, check);
                                Trinity::VisitAllNearbyObjects(me, 7.5f, searcher);
                                events.ScheduleEvent(player ? EVENT_EXPLODE : EVENT_CHECK_PLAYER, 1000);
                            }
                            break;
                        case EVENT_EXPLODE:
                            me->GetMotionMaster()->MoveIdle();
                            // must use originalCaster the same for all clouds to allow stacking
                            me->CastSpell(me, EMERALD_VIGOR, false, NULL, NULL, instance->GetGuidData(DATA_VALITHRIA_DREAMWALKER));
                            me->DespawnOrUnsummon(100);
                            break;
                    }
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class spell_valithria_mana_void : public SpellScriptLoader
{
    public:
        spell_valithria_mana_void() : SpellScriptLoader("spell_valithria_mana_void") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void PeriodicTick(AuraEffect const* aurEff)
            {
                // first 3 ticks have amplitude 1 second
                // remaining tick every 500ms
                if (aurEff->GetTickNumber() <= 5)
                    if (!(aurEff->GetTickNumber() & 1))
                        PreventDefaultAction();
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

class spell_valithria_decay_periodic_timer : public SpellScriptLoader
{
    public:
        spell_valithria_decay_periodic_timer(char const* scriptName, int32 decayRate)
            : SpellScriptLoader(scriptName)
            , m_decayRate(decayRate)
        { }

    private:
        int32 m_decayRate;

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

        public:
            aura_script_impl(int32 decayRate)
                : AuraScript()
                , m_decayRate(decayRate)
            { }

        private:
            int32 m_decayRate;

            void DecayPeriodicTimer(AuraEffect* aurEff)
            {
                int32 timer = aurEff->GetPeriodicTimer();

                if (timer <= m_decayRate)
                    return;

                aurEff->SetPeriodicTimer(timer - m_decayRate);
            }

            void Register() override
            {
                OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(aura_script_impl::DecayPeriodicTimer, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl(m_decayRate);
        }
};

class spell_valithria_summoner : public SpellScriptLoader
{
    public:
        spell_valithria_summoner() : SpellScriptLoader("spell_valithria_summoner") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void FilterTargets(WorldObjectList& targets)
            {
                if (!targets.empty())
                {
                    WorldObjectList initialTargets = targets;

                    targets.remove_if(Trinity::UnitAuraCheck(true, SPELL_RECENTLY_SPAWNED));

                    if (targets.empty())
                        targets.swap(initialTargets);

                    WorldObject* target = Trinity::Containers::SelectRandomContainerElement(targets);
                    targets.clear();
                    targets.push_back(target);
                }
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_valithria_summon_suppresser : public SpellScriptLoader
{
    public:
        spell_valithria_summon_suppresser() : SpellScriptLoader("spell_valithria_summon_suppresser") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void PeriodicTick(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();
                Unit* caster = GetCaster();

                if (!caster)
                    return;

                std::list<Creature*> summoners;
                GetCreatureListWithEntryInGrid(summoners, caster, NPC_WORLD_TRIGGER, 100.0f);

                if (summoners.empty())
                    return;

                std::list<Creature*> summonersInitial = summoners;

                summoners.remove_if(Trinity::UnitAuraCheck(true, SPELL_RECENTLY_SPAWNED));

                if (summoners.size() < 2)
                    summoners.swap(summonersInitial);

                Trinity::Containers::RandomResizeList(summoners, 2);

                for (uint32 i = 0; i < 3; ++i)
                    caster->CastSpell(summoners.front(), SPELL_SUMMON_SUPPRESSER, true);

                for (uint32 i = 0; i < 3; ++i)
                    caster->CastSpell(summoners.back(), SPELL_SUMMON_SUPPRESSER, true);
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

class spell_valithria_summon_suppresser_effect : public SpellScriptLoader
{
    public:
        spell_valithria_summon_suppresser_effect() : SpellScriptLoader("spell_valithria_summon_suppresser_effect") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            bool Load() override
            {
                if (!GetCaster()->GetInstanceScript())
                    return false;

                return true;
            }

            void HandleForceCast(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (!GetHitUnit())
                    return;

                GetHitUnit()->CastSpell(GetCaster(), GetSpellInfo()->Effects[effIndex].TriggerSpell, true, NULL, NULL, GetCaster()->GetInstanceScript()->GetGuidData(DATA_VALITHRIA_LICH_KING));
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleForceCast, EFFECT_0, SPELL_EFFECT_FORCE_CAST);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_valithria_summon_dream_portal : public SpellScriptLoader
{
    public:
        spell_valithria_summon_dream_portal() : SpellScriptLoader("spell_valithria_summon_dream_portal") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (!GetHitUnit())
                    return;

                uint32 spellId = RAND<uint32>(71301, 72220, 72223, 72225);
                GetHitUnit()->CastSpell(GetHitUnit(), spellId, true);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_valithria_summon_nightmare_portal : public SpellScriptLoader
{
    public:
        spell_valithria_summon_nightmare_portal() : SpellScriptLoader("spell_valithria_summon_nightmare_portal") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (!GetHitUnit())
                    return;

                uint32 spellId = RAND<uint32>(71977, 72481, 72482, 72483);
                GetHitUnit()->CastSpell(GetHitUnit(), spellId, true);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_valithria_nightmare_cloud : public SpellScriptLoader
{
    public:
        spell_valithria_nightmare_cloud() : SpellScriptLoader("spell_valithria_nightmare_cloud") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

        public:
            aura_script_impl()
            {
                instance = nullptr;
            }

        private:
            bool Load() override
            {
                instance = GetOwner()->GetInstanceScript();
                return instance != NULL;
            }

            void PeriodicTick(AuraEffect const* /*aurEff*/)
            {
                if (instance->GetBossState(DATA_VALITHRIA_DREAMWALKER) != IN_PROGRESS)
                    PreventDefaultAction();
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::PeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }

            InstanceScript* instance;
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_valithria_twisted_nightmares : public SpellScriptLoader
{
    public:
        spell_valithria_twisted_nightmares() : SpellScriptLoader("spell_valithria_twisted_nightmares") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                // impossible with TARGET_UNIT_CASTER
                //if (!GetHitUnit())
                //    return;

                if (InstanceScript* instance = GetHitUnit()->GetInstanceScript())
                    GetHitUnit()->CastSpell((Unit*)NULL, GetSpellInfo()->Effects[effIndex].TriggerSpell, true, NULL, NULL, instance->GetGuidData(DATA_VALITHRIA_DREAMWALKER));
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_2, SPELL_EFFECT_FORCE_CAST);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_valithria_dream_slip : public SpellScriptLoader
{
    public:
        spell_valithria_dream_slip() : SpellScriptLoader("spell_valithria_dream_slip") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ExtraEffect()
            {
                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_DREAM_SLIP);
            }

            void Register() override
            {
                AfterHit += SpellHitFn(spell_script_impl::ExtraEffect);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class achievement_portal_jockey : public AchievementCriteriaScript
{
    public:
        achievement_portal_jockey() : AchievementCriteriaScript("achievement_portal_jockey") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            return target && !target->GetAI()->GetData(TYPE_MISSED_PORTALS);
        }
};

void AddSC_boss_valithria_dreamwalker()
{
    new boss_valithria_dreamwalker();
    new npc_valithria_green_dragon_combat_trigger();
    new npc_valithria_the_lich_king_controller();
    new npc_valithria_risen_archmage();
    new npc_valithria_blazing_skeleton();
    new npc_valithria_suppresser();
    new npc_valithria_blistering_zombie();
    new npc_valithria_gluttonous_abomination();
    new npc_valithria_dream_portal();
    new npc_valithria_dream_cloud();

    new spell_valithria_mana_void();
    new spell_valithria_decay_periodic_timer("spell_valithria_archmage_decay_periodic_timer", 1000);
    new spell_valithria_decay_periodic_timer("spell_valithria_suppresser_decay_periodic_timer", 2000);
    new spell_valithria_decay_periodic_timer("spell_valithria_abomination_decay_periodic_timer", 3500);
    new spell_valithria_decay_periodic_timer("spell_valithria_skeleton_decay_periodic_timer", 5000);
    new spell_valithria_summoner();
    new spell_valithria_summon_suppresser();
    new spell_valithria_summon_suppresser_effect();
    new spell_valithria_summon_dream_portal();
    new spell_valithria_summon_nightmare_portal();
    new spell_valithria_nightmare_cloud();
    new spell_valithria_twisted_nightmares();
    new spell_valithria_dream_slip();

    new achievement_portal_jockey();
}

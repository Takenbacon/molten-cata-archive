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

/*
Name: Boss_Shade_of_Akama
%Complete: 80
Comment: WIP A few more adds to script, ending script, and bugs.
Category: Black Temple
*/

#include "black_temple.h"

enum Says
{
    // Akama Ending cinematic text
    SAY_BROKEN_FREE_0                = 0,
    SAY_BROKEN_FREE_1                = 1,
    SAY_BROKEN_FREE_2                = 2
};

enum Spells
{
    // Akama
    SPELL_STEALTH                    = 34189, // On Spawn
    SPELL_AKAMA_SOUL_CHANNEL         = 40447, // Cast on self hits Shade
    SPELL_FIXATE                     = 40607, // Cast on self hits Shade
    SPELL_CHAIN_LIGHTNING            = 39945, // Combat
    SPELL_DESTRUCTIVE_POISON         = 40874, // Combat
    // Shade
    SPELL_THREAT                     = 41602, // self cast hits Akama
    SPELL_SHADE_OF_AKAMA_TRIGGER     = 40955, // Cast on death
    SPELL_AKAMA_SOUL_EXPEL_CHANNEL   = 40927, // must hit shade
    SPELL_AKAMA_SOUL_EXPEL           = 40902, // the one he cast
    // Ashtongue Channeler
    SPELL_SHADE_SOUL_CHANNEL         = 40401,
    SPELL_SHADE_SOUL_CHANNEL_2       = 40520,
    SPELL_SHADOWFORM                 = 40973, // Cast on Shade
    // Creature Spawner
    SPELL_ASHTONGUE_WAVE_B           = 42035,
    SPELL_SUMMON_ASHTONGUE_SORCERER  = 40476,
    SPELL_SUMMON_ASHTONGUE_DEFENDER  = 40474,
    // Ashtongue Defender
    SPELL_DEBILITATING_STRIKE        = 41178,
    SPELL_HEROIC_STRIKE              = 41975,
    SPELL_SHIELD_BASH                = 41180,
    SPELL_WINDFURY                   = 38229,
    // Ashtongue Rogue
    SPELL_DEBILITATING_POISON        = 41978,
    SPELL_EVISCERATE                 = 41177,
    // Ashtongue Elementalist
    SPELL_RAIN_OF_FIRE               = 42023,
    SPELL_LIGHTNING_BOLT             = 42024,
    // Ashtongue Spiritbinder
    SPELL_SPIRIT_MEND                = 42025,
    SPELL_CHAIN_HEAL                 = 42027,
    SPELL_SPIRITBINDER_SPIRIT_HEAL   = 42317
};

enum Creatures
{
    NPC_ASHTONGUE_CHANNELER          = 23421,
    NPC_ASHTONGUE_SORCERER           = 23215,
    NPC_ASHTONGUE_DEFENDER           = 23216,
    NPC_ASHTONGUE_ELEMENTALIST       = 23523,
    NPC_ASHTONGUE_ROGUE              = 23318,
    NPC_ASHTONGUE_SPIRITBINDER       = 23524,
    NPC_ASHTONGUE_BROKEN             = 23319,
    NPC_CREATURE_SPAWNER_AKAMA       = 23210
};

enum Factions
{
    FACTION_FRIENDLY                 = 1820,
    FACTION_COMBAT                   = 1868
};

enum Actions
{
    ACTION_CHANNELER_DIED       = 1,
    ACTION_START_SPAWNING,
    ACTION_STOP_SPAWNING,
    ACTION_DESPAWN_ALL_SPAWNS,
    ACTION_SUMMON_DEFENDER,
    ACTION_SUMMON_SORCERER,
    ACTION_RESET,
    ACTION_AKAMA_DIED
};

enum Events
{
    // Akama
    EVENT_SHADE_START                = 1,
    EVENT_KILL_EVENT,
    EVENT_CHAIN_LIGHTNING,
    EVENT_DESTRUCTIVE_POISON,
    // Shade
    EVENT_RESET_ENCOUNTER,
    EVENT_GRAB_ENCOUNTER,
    EVENT_ASHTOUNGE_DEFENDER,
    EVENT_ASHTOUNGE_SORCERER,
    EVENT_CHECK_DISTANCE,
    // Creature spawner
    EVENT_SPAWN_WAVE_B,
    // Channeler
    EVENT_CHANNEL,
    // Ashtongue Sorcerer
    EVENT_SORCERER_CHANNEL,
    // Ashtongue Defender
    EVENT_DEBILITATING_STRIKE,
    EVENT_HEROIC_STRIKE,
    EVENT_SHIELD_BASH,
    EVENT_WINDFURY,
    // Ashtongue Rogue
    EVENT_DEBILITATING_POISON,
    EVENT_EVISCERATE,
    // Ashtongue Elementalist
    EVENT_RAIN_OF_FIRE,
    EVENT_LIGHTNING_BOLT,
    // Ashtongue Spiritbinder
    EVENT_SPIRIT_HEAL,
    EVENT_SPIRIT_MEND,
    EVENT_CHAIN_HEAL
};

static Position const ShadeWP = { 512.4877f, 400.7993f, 112.7837f };

static Position const AkamaWP[] =
{
    { 517.4877f, 400.7993f, 112.7837f },
    { 468.4435f, 401.1062f, 118.5379f }
};

static const Position afBrokenSpawnLoc[] =
{
    { 540.287598f, 393.304535f, 112.784f, 3.1f},       // The place where Akama channels
    { 534.130005f, 352.394531f, 112.784f, 2.47f},       // Behind a 'pillar' which is behind the east alcove
};

static const Position afGeneratorLoc[] =
{
    { 501.79f, 332.34f, 112.8f, 2.01f },
    { 502.75f, 470.88f, 112.8f, 4.16f },
};

// ########################################################
// Shade of Akama
// ########################################################

/*
class boss_shade_of_akama : public CreatureScript
{
public:
    boss_shade_of_akama() : CreatureScript("boss_shade_of_akama") { }

    struct boss_shade_of_akamaAI : public BossAI
    {
        boss_shade_of_akamaAI(Creature* creature) : BossAI(creature, DATA_SHADE_OF_AKAMA)
        {
            Initialize();
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        }

        void Initialize()
        {
            combatStarted = false;
            akamaReached = false;
            HasKilledAkama = false;
            HasKilledAkamaAndReseting = false;
        }

        void Reset() override
        {
            _Reset();
            if (!HasKilledAkamaAndReseting)
            {
                for (GuidList::const_iterator itr = Channelers.begin(); itr != Channelers.end(); ++itr)
                    if (Creature* Channeler = ObjectAccessor::GetCreature(*me, *itr))
                        Channeler->DespawnOrUnsummon();

                for (GuidList::const_iterator itr = Spawners.begin(); itr != Spawners.end(); ++itr)
                    if (Creature* Spawner = ObjectAccessor::GetCreature(*me, *itr))
                        Spawner->AI()->DoAction(ACTION_DESPAWN_ALL_SPAWNS);

                events.ScheduleEvent(EVENT_FIND_CHANNELERS_SPAWNERS, 3000);
                events.ScheduleEvent(EVENT_RESET_ENCOUNTER, 5000);
            }

            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);

            me->SetWalk(true);
            Initialize();
        }

        void EnterCombat(Unit* /*who) override { }

        void AttackStart(Unit* who) override
        {
            if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE))
            {
                if (Creature* Akama = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_AKAMA_SHADE)))
                    if (Akama->IsAlive())
                        ScriptedAI::AttackStart(Akama);
            }
            else
                ScriptedAI::AttackStart(who);
        }

        void DoAction(int32 actionId) override
        {
            
            if (actionId == ACTION_CHANNELER_DIED)
                me->RemoveAuraFromStack(SPELL_SHADE_SOUL_CHANNEL_2);

            UpdateSpeed();
        }

        void SpellHit(Unit* /*caster, SpellInfo const* spell) override
        {
            if (spell->Id == SPELL_AKAMA_SOUL_CHANNEL)
            {
                combatStarted = true;
                events.ScheduleEvent(EVENT_START_ATTACK_AKAMA, 500);
                events.ScheduleEvent(EVENT_SET_CHANNELERS_SPAWNERS, 1000);
                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_NONE);
                if (Creature* Akama = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_AKAMA_SHADE)))
                    me->AddThreat(Akama, 10000000.0f);
            }
            else if (spell->Id == SPELL_SHADE_SOUL_CHANNEL_2)
                UpdateSpeed();
        }

        void UpdateSpeed()
        {
            float moveSpeed = 0.2f;

            if (me->GetAuraCount(SPELL_SHADE_SOUL_CHANNEL_2) <= 3)
            {
                moveSpeed = (2.0f - (0.6f * me->GetAuraCount(SPELL_SHADE_SOUL_CHANNEL_2)));
                me->SetSpeed(MOVE_WALK, moveSpeed / 2.5f);
                me->SetSpeed(MOVE_RUN, (moveSpeed * 2) / 7);
                me->ClearUnitState(UNIT_STATE_ROOT);
                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
            }
            else
            {
                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_STUN);
                me->AddUnitState(UNIT_STATE_ROOT);
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (HasKilledAkamaAndReseting)
                return;

            events.Update(diff);

            if (!combatStarted)
            {
                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_RESET_ENCOUNTER:
                            if (Creature* Akama = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_AKAMA_SHADE)))
                                if (!Akama->IsAlive())
                                    Akama->Respawn();
                            break;
                        case EVENT_FIND_CHANNELERS_SPAWNERS:
                        {
                            std::list<Creature*> ChannelerList;
                            me->GetCreatureListWithEntryInGrid(ChannelerList, NPC_ASHTONGUE_CHANNELER, 15.0f);

                            if (!ChannelerList.empty())
                                for (std::list<Creature*>::const_iterator itr = ChannelerList.begin(); itr != ChannelerList.end(); ++itr)
                                {
                                    Channelers.push_back((*itr)->GetGUID());
                                    if ((*itr)->isDead())
                                        (*itr)->Respawn();
                                }

                            std::list<Creature*> SpawnerList;
                            me->GetCreatureListWithEntryInGrid(SpawnerList, NPC_CREATURE_SPAWNER_AKAMA, 90.0f);

                            if (!SpawnerList.empty())
                                for (std::list<Creature*>::const_iterator itr = SpawnerList.begin(); itr != SpawnerList.end(); ++itr)
                                    Spawners.push_back((*itr)->GetGUID());

                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_STUN);
                            break;
                        }
                        default:
                            break;
                    }
                }
            }
            else
            {
                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SET_CHANNELERS_SPAWNERS:
                        {
                            for (GuidList::const_iterator itr = Channelers.begin(); itr != Channelers.end(); ++itr)
                                if (Creature* Channeler = ObjectAccessor::GetCreature(*me, *itr))
                                    Channeler->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

                            for (GuidList::const_iterator itr = Spawners.begin(); itr != Spawners.end(); ++itr)
                                if (Creature* Spawner = ObjectAccessor::GetCreature(*me, *itr))
                                    Spawner->AI()->DoAction(ACTION_START_SPAWNING);
                            break;
                        }
                        case EVENT_START_ATTACK_AKAMA:
                            me->GetMotionMaster()->MovePoint(0, ShadeWP.x, ShadeWP.y, ShadeWP.z, false);
                            events.ScheduleEvent(EVENT_START_ATTACK_AKAMA, 1000);
                            break;
                        case EVENT_ADD_THREAT:
                            DoCast(SPELL_THREAT);
                            events.ScheduleEvent(EVENT_ADD_THREAT, 3500);
                            break;
                        default:
                            break;
                    }
                }

                if (HasKilledAkama)
                {
                    if (!HasKilledAkamaAndReseting)
                    {
                        HasKilledAkamaAndReseting = true;
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                        instance->SetBossState(DATA_SHADE_OF_AKAMA, NOT_STARTED);
                        me->RemoveAllAurasExceptType(SPELL_AURA_DUMMY);
                        me->DeleteThreatList();
                        me->CombatStop();
                        me->GetMotionMaster()->MoveTargetedHome();
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                        combatStarted = false;

                        if (Creature* Akama = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_AKAMA_SHADE)))
                            Akama->DespawnOrUnsummon();

                        for (GuidList::const_iterator itr = Channelers.begin(); itr != Channelers.end(); ++itr)
                            if (Creature* Channeler = ObjectAccessor::GetCreature(*me, *itr))
                                Channeler->DespawnOrUnsummon();

                        for (GuidList::const_iterator itr = Spawners.begin(); itr != Spawners.end(); ++itr)
                            if (Creature* Spawner = ObjectAccessor::GetCreature(*me, *itr))
                                Spawner->AI()->DoAction(ACTION_DESPAWN_ALL_SPAWNS);

                        events.ScheduleEvent(EVENT_FIND_CHANNELERS_SPAWNERS, 10000);
                        events.ScheduleEvent(EVENT_RESET_ENCOUNTER, 20000);
                    }
                }

                if (!akamaReached)
                {
                    if (Creature* Akama = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_AKAMA_SHADE)))
                    {
                        if (me->IsWithinDist(Akama, 2.0f, false))
                        {
                            akamaReached = true;
                            me->GetMotionMaster()->Clear(true);
                            me->GetMotionMaster()->MoveIdle();
                            me->SetWalk(false);

                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

                            events.CancelEvent(EVENT_START_ATTACK_AKAMA);
                            events.ScheduleEvent(EVENT_ADD_THREAT, 100);

                            for (GuidList::const_iterator itr = Spawners.begin(); itr != Spawners.end(); ++itr)
                                if (Creature* Spawner = ObjectAccessor::GetCreature(*me, *itr))
                                    Spawner->AI()->DoAction(ACTION_STOP_SPAWNING);
                        }
                    }
                }
                else
                    DoMeleeAttackIfReady();
            }
        }

        public:
            bool HasKilledAkama;
        private:
            GuidList Channelers;
            GuidList Spawners;
            bool akamaReached;
            bool combatStarted;
            bool HasKilledAkamaAndReseting;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_shade_of_akamaAI>(creature);
    }
};
*/

class boss_shade_of_akama : public CreatureScript
{
public:
    boss_shade_of_akama() : CreatureScript("boss_shade_of_akama") {}

    class ai_impl : public BossAI
    {
    public:
        ai_impl(Creature* pCreature) : BossAI(pCreature, DATA_SHADE_OF_AKAMA), m_bEvading(false), m_bAttackingAkama(false), auraCount(6)
        {
        }

        void Reset() override
        {
            _Reset();

            m_lChannelerList.clear();
            m_lSpawnerList.clear();

            events.ScheduleEvent(EVENT_GRAB_ENCOUNTER, 500);
            me->SetWalk(true);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

            m_bEvading = false;
            m_bAttackingAkama = false;

            SetCombatMovement(false);

            auraCount = 6;

            me->SetCanDualWield(true);
            me->SetStatFloatValue(UNIT_FIELD_MINDAMAGE, 27540);
            me->SetStatFloatValue(UNIT_FIELD_MAXDAMAGE, 33660);
            me->SetStatFloatValue(UNIT_FIELD_MINOFFHANDDAMAGE, 7818);
            me->SetStatFloatValue(UNIT_FIELD_MAXOFFHANDDAMAGE, 9331);
            me->SetBaseWeaponDamage(BASE_ATTACK, MINDAMAGE, 27540);
            me->SetBaseWeaponDamage(OFF_ATTACK, MINDAMAGE, 7818);
            me->SetBaseWeaponDamage(BASE_ATTACK, MAXDAMAGE, 33660);
            me->SetBaseWeaponDamage(OFF_ATTACK, MAXDAMAGE, 9331);
            
            me->SetAttackTime(OFF_ATTACK, 1350);
            me->SetAttackTime(BASE_ATTACK, 1800);
            me->UpdateDamagePhysical(BASE_ATTACK);
            me->UpdateDamagePhysical(OFF_ATTACK);

            me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
        }

        void EnterCombat(Unit* /*pWho*/) override
        {
            _EnterCombat();

            events.ScheduleEvent(EVENT_ASHTOUNGE_DEFENDER, 5000);
            events.ScheduleEvent(EVENT_ASHTOUNGE_SORCERER, 60000);
            events.ScheduleEvent(EVENT_CHECK_DISTANCE, 2000);

            for (ObjectGuid a : m_lSpawnerList)
            {
                if (Creature* pSpawner = ObjectAccessor::GetCreature(*me, a))
                {
                    if (pSpawner->IsAIEnabled())
                        pSpawner->AI()->DoAction(ACTION_START_SPAWNING);
                }
            }

            for (ObjectGuid b : m_lChannelerList)
            {
                if (Creature* pChanneler = ObjectAccessor::GetCreature(*me, b))
                    pChanneler->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            }

            DoCast(me, SPELL_THREAT, true);
        }

        void JustDied(Unit* /*pKiller*/) override
        {
            for (ObjectGuid guid : m_lChannelerList)
            {
                if (Creature* pChanneler = ObjectAccessor::GetCreature(*me, guid))
                    pChanneler->DisappearAndDie();
            }

            for (ObjectGuid guid : m_lSpawnerList)
            {
                if (Creature* pSpawner = ObjectAccessor::GetCreature(*me, guid))
                    pSpawner->AI()->DoAction(ACTION_RESET);
            }

            _JustDied();

            if (Creature* pAkama = GetAkama())
                pAkama->AI()->DoAction(5);
        }

        void SpellHit(Unit* caster, SpellInfo const* spell) override
        {     
            if (spell->Id == SPELL_SHADE_SOUL_CHANNEL_2)
            {
                auraCount < 6 ? ++auraCount : auraCount = 6;
                UpdateSpeed();
            }
        }

        void MoveInLineOfSight(Unit* pWho) override
        { }

        void EnterEvadeMode() override
        {
            m_bEvading = true;

            for (ObjectGuid guid : m_lChannelerList)
            {
                if (Creature* pChanneler = ObjectAccessor::GetCreature(*me, guid))
                    pChanneler->DisappearAndDie();
            }

            for (ObjectGuid guid : m_lSpawnerList)
            {
                if (Creature* pSpawner = ObjectAccessor::GetCreature(*me, guid))
                    pSpawner->AI()->DoAction(ACTION_RESET);
            }

            BossAI::EnterEvadeMode();
        }

        void DoAction(int32 iAction) override
        {
            switch (iAction)
            {
            case ACTION_AKAMA_DIED:
                events.ScheduleEvent(EVENT_RESET_ENCOUNTER, 4000);
                break;
            case ACTION_CHANNELER_DIED:
                if (!me->IsInCombat() || m_bEvading)
                    return;
                me->RemoveAuraFromStack(SPELL_SHADE_SOUL_CHANNEL_2);
                --auraCount;
                UpdateSpeed();
                break;
            }
        }

        void UpdateAI(uint32 uiDiff) override
        {
            events.Update(uiDiff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_RESET_ENCOUNTER:
                    EnterEvadeMode();
                    break;
                case EVENT_ASHTOUNGE_DEFENDER:
                case EVENT_ASHTOUNGE_SORCERER:
                    SummonSpecialNpc(eventId == EVENT_ASHTOUNGE_DEFENDER);
                    events.ScheduleEvent(eventId, 40000);
                    break;
                case EVENT_CHECK_DISTANCE:
                    CheckDistanceToAkama();
                    break;
                case EVENT_GRAB_ENCOUNTER:
                    GrabPreEncounter();
                    break;
                }
            }

            if (m_bAttackingAkama)
                if (UpdateVictimWithGaze() && UpdateVictim())
                    DoMeleeAttackIfReady();
        }

        bool isAttackingAkama() const { return m_bAttackingAkama; }

    private:
        void GrabPreEncounter()
        {
            std::list<Creature*> ChannelerList;
            me->GetCreatureListWithEntryInGrid(ChannelerList, NPC_ASHTONGUE_CHANNELER, 15.0f);

            for (Creature* pChanneler : ChannelerList)
            {
                m_lChannelerList.push_back(pChanneler->GetGUID());

                if (pChanneler->isDead())
                    (pChanneler->Respawn());
            }

            std::list<Creature*> SpawnerList;
            me->GetCreatureListWithEntryInGrid(SpawnerList, NPC_CREATURE_SPAWNER_AKAMA, 150.0f);

            for (Creature* Spawner : SpawnerList)
            {
                m_lSpawnerList.push_back(Spawner->GetGUID());

                if (Spawner->IsAIEnabled())
                    Spawner->AI()->DoAction(ACTION_RESET);
            }

            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_STUN);

            if (Creature* pAkama = GetAkama())
            {
                if (pAkama->isDead())
                    pAkama->Respawn();
                else if (pAkama->IsAIEnabled())
                    pAkama->AI()->EnterEvadeMode();
            }
        }

        void CheckDistanceToAkama()
        {
            if (Creature* pAkama = GetAkama())
            {
                if (me->IsWithinMeleeRange(pAkama))
                {
                    AttackStart(pAkama);
                    m_bAttackingAkama = true;
                }
                else
                    events.ScheduleEvent(EVENT_CHECK_DISTANCE, 500);
            }
        }

        void UpdateSpeed()
        {
            if (auraCount < 3)
            {
                Creature* pAkama = GetAkama();

                me->SetWalk(true);
                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);

                if (pAkama)
                {
                    me->GetMotionMaster()->MoveChase(pAkama);
                    me->SetTarget(pAkama->GetGUID());
                    SetGazeOn(pAkama);
                }

                if (auraCount == 0)
                {
                    m_bAttackingAkama = true;
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

                    if (pAkama)
                    {
                        pAkama->InterruptNonMeleeSpells(true);
                        pAkama->AddThreat(me, 900000.f);
                        pAkama->Attack(me, true);
                    }
                }
            }
        }

        void SummonSpecialNpc(bool Defender)
        {
            if (!Defender && auraCount >= 6)
                return;

            if (!m_lSpawnerList.empty())
            {
                if (Creature* pSpawner = ObjectAccessor::GetCreature(*me, Trinity::Containers::SelectRandomContainerElement(m_lSpawnerList)))
                {
                    if (pSpawner->IsAIEnabled())
                        pSpawner->AI()->DoAction(Defender ? ACTION_SUMMON_DEFENDER : ACTION_SUMMON_SORCERER);
                }
            }
        }

        Creature* GetAkama() const { return ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_AKAMA_SHADE)); }

        GuidList m_lChannelerList;
        GuidList m_lSpawnerList;
        bool m_bEvading;
        bool m_bAttackingAkama;
        uint8 auraCount;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<ai_impl>(creature);
    }
};

// ########################################################
// Akama
// ########################################################

class npc_akama_shade : public CreatureScript
{
public:
    npc_akama_shade() : CreatureScript("npc_akama_shade") { }

    struct npc_akamaAI : public ScriptedAI
    {
        npc_akamaAI(Creature* creature) : ScriptedAI(creature), eventCount(0)
        {
            instance = creature->GetInstanceScript();
        }

        void Reset() override
        {
            if (instance->GetBossState(DATA_SHADE_OF_AKAMA) != DONE)
            {
                me->AddAura(SPELL_STEALTH, me);
                me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            }

            events.Reset();
            SetCombatMovement(false);

            me->setFaction(FACTION_FRIENDLY);
        }

        void DoAction(int32 iAction) override
        {
            if (iAction == 5)
            {
                events.ScheduleEvent(EVENT_KILL_EVENT, 2000);
                eventCount = 0;
            }
        }

        void JustSummoned(Creature* pSummoned) override
        {
            if (pSummoned->GetEntry() == NPC_ASHTONGUE_BROKEN)
                ashtongueBroken.push_back(pSummoned->GetGUID());
        }

        void MovementInform(uint32 uiType, uint32 uiPointId) override
        {
            if (uiType != POINT_MOTION_TYPE)
                return;

            switch (uiPointId)
            {
            case 2:
                events.ScheduleEvent(EVENT_SHADE_START, 4000);
                break;
            case 6:
                events.ScheduleEvent(EVENT_KILL_EVENT, 500);
                break;
            }
        }

        void DoSummonBrokenAshtongue()
        {
            float fX, fY, fZ, x, y, z, m_fOri;

            // Spawn 4 Broken in the center and behind the column
            for (uint8 i = 0; i < sizeof(afBrokenSpawnLoc); ++i)
            {
                for (uint8 j = 0; j < (6 - (i * 2)); ++j)
                {
                    fX = afBrokenSpawnLoc[i].GetPositionX();
                    fY = afBrokenSpawnLoc[i].GetPositionY() + (j * (4 + (i * 2)));
                    fZ = afBrokenSpawnLoc[i].GetPositionZ();

                    if (Creature* pAshtongue = me->SummonCreature(NPC_ASHTONGUE_BROKEN, fX, fY, fZ, afBrokenSpawnLoc[i].GetOrientation(), TEMPSUMMON_TIMED_DESPAWN, 10 * MINUTE * IN_MILLISECONDS))
                    {
                        pAshtongue->SetWalk(true);
                        pAshtongue->setFaction(1847);
                        pAshtongue->SetReactState(REACT_PASSIVE);
                        pAshtongue->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                        x = fX + (i == 0 ? 25 : 15) * cos(pAshtongue->GetOrientation());
                        y = fY + (i == 0 ? 25 : 15) * sin(pAshtongue->GetOrientation());
                        z = fZ;

                        pAshtongue->GetMotionMaster()->MovePoint(0, x, y, z);
                    }
                }
            }

            std::for_each(std::begin(afGeneratorLoc), std::end(afGeneratorLoc), [this, &m_fOri, &fX, &fY, &fZ, &x, &y, &z](Position pos)
            {
                for (int i = 0; i < 3; ++i)
                {
                    fZ = pos.GetPositionZ();

                    switch (i)
                    {
                    case 0:
                        m_fOri = pos.GetOrientation();
                        fX = pos.GetPositionX();
                        fY = pos.GetPositionY();
                        break;
                    case 1:
                        m_fOri = pos.GetOrientation() + M_PI_2;
                        Position::NormalizeOrientation(m_fOri);
                        fX = pos.GetPositionX() + 5 * cos(m_fOri);
                        fY = pos.GetPositionY() + 5 * sin(m_fOri);
                        break;
                    case 2:
                        m_fOri = pos.GetOrientation() - M_PI_2;
                        Position::NormalizeOrientation(m_fOri);
                        fX = pos.GetPositionX() + 5 * cos(m_fOri);
                        fY = pos.GetPositionY() + 5 * sin(m_fOri);
                        break;
                    }

                    if (Creature* pAshtongue = me->SummonCreature(NPC_ASHTONGUE_BROKEN, fX, fY, fZ, 0, TEMPSUMMON_TIMED_DESPAWN, 10 * MINUTE * IN_MILLISECONDS))
                    {
                        pAshtongue->SetWalk(true);
                        pAshtongue->setFaction(1847);
                        pAshtongue->SetReactState(REACT_PASSIVE);
                        pAshtongue->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                        x = fX + 45 * cos(pos.GetOrientation());
                        y = fY + 45 * sin(pos.GetOrientation());
                        z = fZ;

                        pAshtongue->GetMotionMaster()->MovePoint(0, x, y, z);
                    }
                }
            });
        }

        void JustDied(Unit* /*pKiller*/) override
        {
            if (Creature* pShade = GetShade())
                pShade->AI()->DoAction(ACTION_AKAMA_DIED);
        }

        void EnterEvadeMode() override
        {
            if (instance->GetBossState(DATA_SHADE_OF_AKAMA) == IN_PROGRESS)
                return;

            me->RemoveAllAurasOnEvade();
            me->CombatStop();
            me->DeleteThreatList();
            me->GetMotionMaster()->MoveIdle();
            me->SetRegeneratingHealth(false);
        }

        void StartShade()
        {
            me->setFaction(FACTION_COMBAT);
            DoCast(SPELL_AKAMA_SOUL_CHANNEL);

            if (Creature* pShade = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_SHADE_OF_AKAMA)))
            {
                pShade->AddThreat(me, 900000.f);
                DoZoneInCombat(pShade, 100.f);
                me->AddThreat(pShade, 900000.f);
            }

            events.ScheduleEvent(EVENT_DESTRUCTIVE_POISON, 5000);
            events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 10000);
        }

        void sGossipSelect(Player* player, uint32 /*sender*/, uint32 action) override
        {
            if (action == 0)
            {
                player->CLOSE_GOSSIP_MENU();
                me->RemoveAllAurasOnEvade();
                me->SetWalk(true);
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                me->GetMotionMaster()->MovePoint(2, AkamaWP[0]);
            }
        }

        void UpdateAI(uint32 uiDiff) override
        {
            events.Update(uiDiff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_SHADE_START:
                    StartShade();
                    break;
                case EVENT_DESTRUCTIVE_POISON:
                    DoCastVictim(SPELL_DESTRUCTIVE_POISON);
                    events.ScheduleEvent(EVENT_DESTRUCTIVE_POISON, 15000);
                    break;
                case EVENT_CHAIN_LIGHTNING:
                    DoCastVictim(SPELL_CHAIN_LIGHTNING);
                    events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 20000);
                    break;
                case EVENT_KILL_EVENT:
                    switch (eventCount)
                    {
                    case 0:
                        me->GetMotionMaster()->MovePoint(6, AkamaWP[1]);
                        break;
                    case 1:
                    {
                        events.ScheduleEvent(EVENT_KILL_EVENT, 2000);
                        float m_fOri = me->GetOrientation() + M_PI;
                        Position::NormalizeOrientation(m_fOri);
                        me->SetFacingTo(m_fOri);
                    }
                        break;
                    case 2:
                        DoCast(40902);
                        events.ScheduleEvent(EVENT_KILL_EVENT, 15500);
                        break;
                    case 3:
                        Talk(0, ObjectGuid::Empty, false, 300.f);
                        events.ScheduleEvent(EVENT_KILL_EVENT, 5000);
                        DoSummonBrokenAshtongue();
                        break;
                    case 4:
                        Talk(1, ObjectGuid::Empty, false, 300.f);
                        events.ScheduleEvent(EVENT_KILL_EVENT, 8000);
                        break;
                    case 5:
                        Talk(2, ObjectGuid::Empty, false, 300.f);
                        events.ScheduleEvent(EVENT_KILL_EVENT, 10000);
                        break;
                    case 6:
                        events.ScheduleEvent(EVENT_KILL_EVENT, 4000);

                        if (!ashtongueBroken.empty())
                        {
                            for (ObjectGuid guid : ashtongueBroken)
                            {
                                if (Creature* pBroken = ObjectAccessor::GetCreature(*me, guid))
                                    pBroken->SetStandState(UNIT_STAND_STATE_KNEEL);
                            }

                            ObjectGuid a = Trinity::Containers::SelectRandomContainerElement(ashtongueBroken);
                            if (Creature* pCoolDude = ObjectAccessor::GetCreature(*me, a))
                                pCoolDude->AI()->Talk(0, ObjectGuid::Empty, false, 300.f);
                        }
                        break;
                    case 7:
                        for (ObjectGuid guid : ashtongueBroken)
                        {
                            if (Creature* pBroken = ObjectAccessor::GetCreature(*me, guid))
                            {
                                pBroken->AI()->Talk(1, ObjectGuid::Empty, false, 300.f);
                                pBroken->setFaction(FACTION_FRIENDLY);
                            }
                        }
                        break;                  
                    }
                    ++eventCount;
                    break;
                }
            }

            DoMeleeAttackIfReady();
        }

        private:
            InstanceScript* instance;
            EventMap events;
            uint8 eventCount;
            GuidList ashtongueBroken;

            Creature* GetShade() const { return ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_SHADE_OF_AKAMA)); }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<npc_akamaAI>(creature);
    }
};

// ########################################################
// Ashtongue Channeler
// ########################################################

class npc_ashtongue_channeler : public CreatureScript
{
public:
    npc_ashtongue_channeler() : CreatureScript("npc_ashtongue_channeler") { }

    struct npc_ashtongue_channelerAI : public ScriptedAI
    {
        npc_ashtongue_channelerAI(Creature* creature) : ScriptedAI(creature)
        {
            instance = creature->GetInstanceScript();
        }

        void Reset() override
        {
            me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);

            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            me->SetReactState(REACT_DEFENSIVE);
            me->SetRegeneratingHealth(false);
            events.ScheduleEvent(EVENT_CHANNEL, 2000);
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (Creature* Shade = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_SHADE_OF_AKAMA)))
                Shade->AI()->DoAction(ACTION_CHANNELER_DIED);
        }

        void EnterCombat(Unit* /*who*/) override { }
        void AttackStart(Unit* /*who*/) override { }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_CHANNEL:
                        if (Creature* Shade = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_SHADE_OF_AKAMA)))
                        {
                            if (Shade->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE))
                                DoCast(me, SPELL_SHADE_SOUL_CHANNEL);
                            else
                            {
                                me->InterruptSpell(CURRENT_CHANNELED_SPELL);
                                Shade->AI()->DoAction(ACTION_CHANNELER_DIED);
                            }
                        }
                        events.ScheduleEvent(EVENT_CHANNEL, 2000);
                        break;
                    default:
                        break;
                }
            }
        }

        private:
            InstanceScript* instance;
            EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<npc_ashtongue_channelerAI>(creature);
    }
};

// ########################################################
// Creature Generator Akama
// ########################################################

class npc_creature_generator_akama : public CreatureScript
{
public:
    npc_creature_generator_akama() : CreatureScript("npc_creature_generator_akama") { }

    struct npc_creature_generator_akamaAI : public ScriptedAI
    {
        npc_creature_generator_akamaAI(Creature* creature) : ScriptedAI(creature), summons(me)
        {
        }

        void JustSummoned(Creature* pSummoned) override
        {
            summons.Summon(pSummoned);
            pSummoned->setFaction(1847);
        }

        void DoAction(int32 iAction) override
        {
            switch (iAction)
            {
            case ACTION_START_SPAWNING:
                events.ScheduleEvent(EVENT_SPAWN_WAVE_B, 2000);
                break;
            case ACTION_SUMMON_DEFENDER:
                DoCast(SPELL_SUMMON_ASHTONGUE_DEFENDER);
                break;
            case ACTION_SUMMON_SORCERER:
                DoCast(SPELL_SUMMON_ASHTONGUE_SORCERER);
                break;
            case ACTION_DESPAWN_ALL_SPAWNS:
                summons.DespawnAll();
                break;
            case ACTION_STOP_SPAWNING:
                events.Reset();
                break;
            case ACTION_RESET:
                DoAction(ACTION_DESPAWN_ALL_SPAWNS);
                DoAction(ACTION_STOP_SPAWNING);
                break;
            }
        }

        void UpdateAI(uint32 uiDiff) override
        {
            events.Update(uiDiff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_SPAWN_WAVE_B:
                    DoCast(SPELL_ASHTONGUE_WAVE_B);
                    events.ScheduleEvent(EVENT_SPAWN_WAVE_B, 35000);
                    break;
                }
            }
        }

    private:
        SummonList summons;
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<npc_creature_generator_akamaAI>(creature);
    }
};

// ########################################################
// Ashtongue Sorcerer
// ########################################################

class npc_ashtongue_sorcerer : public CreatureScript
{
public:
    npc_ashtongue_sorcerer() : CreatureScript("npc_ashtongue_sorcerer") { }

    struct npc_ashtongue_sorcererAI : public ScriptedAI
    {
        npc_ashtongue_sorcererAI(Creature* creature) : ScriptedAI(creature), startedBanishing(false), switchToCombat(false)
        {
            Initialize();
            instance = creature->GetInstanceScript();
        }

        void Initialize()
        {
            startedBanishing = false;
            switchToCombat = false;
        }

        void Reset() override
        {
            me->SetReactState(REACT_PASSIVE);

            if (!startedBanishing)
            {
                events.ScheduleEvent(14, 2000);
            }
        }

        void MovementInform(uint32 uiType, uint32 uiPointId) override
        {
            if (uiType == POINT_MOTION_TYPE && uiPointId == 10)
                events.ScheduleEvent(EVENT_SORCERER_CHANNEL, 500);
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (Creature* Shade = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_SHADE_OF_AKAMA)))
                Shade->AI()->DoAction(ACTION_CHANNELER_DIED);
            me->DespawnOrUnsummon(5000);
        }

        void EnterCombat(Unit* /*who*/) override { }

        void AttackStart(Unit* who) override
        {
            if (!switchToCombat)
                return;
            ScriptedAI::AttackStart(who);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_SORCERER_CHANNEL:
                    if (Creature* Shade = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_SHADE_OF_AKAMA)))
                    {
                        if (!CAST_AI(boss_shade_of_akama::ai_impl, Shade->AI())->isAttackingAkama())
                        {
                            me->SetFacingToObject(Shade);
                            DoCast(me, SPELL_SHADE_SOUL_CHANNEL);
                            events.ScheduleEvent(EVENT_SORCERER_CHANNEL, 2000);
                        }
                        else
                        {
                            me->InterruptSpell(CURRENT_CHANNELED_SPELL);
                            Shade->AI()->DoAction(ACTION_CHANNELER_DIED);
                            switchToCombat = true;
                            if (Unit* target = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_AKAMA_SHADE)))
                                AttackStart(target);
                        }
                    }
                    break;
                case 14:
                    if (Creature* Shade = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_SHADE_OF_AKAMA)))
                    {
                        float x, y, z;
                        x = Shade->GetPositionX() - 10.f * cos(me->GetAngle(Shade));
                        y = Shade->GetPositionY() - 10.f * sin(me->GetAngle(Shade));
                        z = me->GetMap()->GetHeight(x, y, me->GetPositionZ());

                        me->GetMotionMaster()->MovePoint(10, x, y, z);
                    }
                default:
                    break;
                }
            }

            DoMeleeAttackIfReady();
        }

        private:
            InstanceScript* instance;
            EventMap events;
            bool startedBanishing;
            bool switchToCombat;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<npc_ashtongue_sorcererAI>(creature);
    }
};

// ########################################################
// Ashtongue Defender
// ########################################################

class npc_ashtongue_defender : public CreatureScript
{
public:
    npc_ashtongue_defender() : CreatureScript("npc_ashtongue_defender") { }

    struct npc_ashtongue_defenderAI : public ScriptedAI
    {
        npc_ashtongue_defenderAI(Creature* creature) : ScriptedAI(creature)
        {
            instance = creature->GetInstanceScript();
        }

        void Reset() override
        {
            if (Unit* target = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_AKAMA_SHADE)))
                AttackStart(target);
        }

        void JustDied(Unit* /*killer*/) override
        {
            me->DespawnOrUnsummon(5000);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_HEROIC_STRIKE, 5000);
            events.ScheduleEvent(EVENT_SHIELD_BASH, urand(10000, 16000));
            events.ScheduleEvent(EVENT_DEBILITATING_STRIKE, urand(10000, 16000));
            events.ScheduleEvent(EVENT_WINDFURY, urand(8000, 12000));
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_DEBILITATING_STRIKE:
                        DoCastVictim(SPELL_DEBILITATING_STRIKE);
                        events.ScheduleEvent(EVENT_DEBILITATING_STRIKE, urand(8000, 16000));
                        break;
                    case EVENT_HEROIC_STRIKE:
                        DoCast(me, SPELL_HEROIC_STRIKE);
                        events.ScheduleEvent(EVENT_HEROIC_STRIKE, urand(50000, 60000));
                        break;
                    case EVENT_SHIELD_BASH:
                        DoCastVictim(SPELL_SHIELD_BASH);
                        events.ScheduleEvent(EVENT_SHIELD_BASH, urand(8000, 16000));
                        break;
                    case EVENT_WINDFURY:
                        DoCastVictim(SPELL_WINDFURY);
                        events.ScheduleEvent(EVENT_WINDFURY, urand(6000 , 8000));
                        break;
                    default:
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

        private:
            InstanceScript* instance;
            EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<npc_ashtongue_defenderAI>(creature);
    }
};

// ########################################################
// Ashtongue Rogue
// ########################################################

class npc_ashtongue_rogue : public CreatureScript
{
public:
    npc_ashtongue_rogue() : CreatureScript("npc_ashtongue_rogue") { }

    struct npc_ashtongue_rogueAI : public ScriptedAI
    {
        npc_ashtongue_rogueAI(Creature* creature) : ScriptedAI(creature)
        {
            instance = creature->GetInstanceScript();
        }

        void Reset() override
        {
            if (Unit* target = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_AKAMA_SHADE)))
                AttackStart(target);
        }

        void JustDied(Unit* /*killer*/) override
        {
            me->DespawnOrUnsummon(5000);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_DEBILITATING_POISON, urand(500, 2000));
            events.ScheduleEvent(EVENT_EVISCERATE, urand(2000, 5000));
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_DEBILITATING_POISON:
                        DoCastVictim(SPELL_DEBILITATING_POISON);
                        events.ScheduleEvent(EVENT_DEBILITATING_POISON, urand(14000, 18000));
                        break;
                    case EVENT_EVISCERATE:
                        DoCastVictim(SPELL_EVISCERATE);
                        events.ScheduleEvent(EVENT_EVISCERATE, urand(12000, 16000));
                        break;
                    default:
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

        private:
            InstanceScript* instance;
            EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<npc_ashtongue_rogueAI>(creature);
    }
};

// ########################################################
// Ashtongue Elementalist
// ########################################################

class npc_ashtongue_elementalist : public CreatureScript
{
public:
    npc_ashtongue_elementalist() : CreatureScript("npc_ashtongue_elementalist") { }

    struct npc_ashtongue_elementalistAI : public ScriptedAI
    {
        npc_ashtongue_elementalistAI(Creature* creature) : ScriptedAI(creature)
        {
            instance = creature->GetInstanceScript();
        }

        void Reset() override
        {
            if (Unit* target = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_AKAMA_SHADE)))
                AttackStart(target);
        }

        void JustDied(Unit* /*killer*/) override
        {
            me->DespawnOrUnsummon(5000);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_RAIN_OF_FIRE, 18000);
            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 6000);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_RAIN_OF_FIRE:
                        DoCastVictim(SPELL_RAIN_OF_FIRE);
                        events.ScheduleEvent(EVENT_RAIN_OF_FIRE, 20000);
                        break;
                    case EVENT_LIGHTNING_BOLT:
                        DoCastVictim(SPELL_LIGHTNING_BOLT);
                        events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 15000);
                        break;
                    default:
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

        private:
            InstanceScript* instance;
            EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<npc_ashtongue_elementalistAI>(creature);
    }
};

// ########################################################
// Ashtongue Spiritbinder
// ########################################################

class npc_ashtongue_spiritbinder : public CreatureScript
{
public:
    npc_ashtongue_spiritbinder() : CreatureScript("npc_ashtongue_spiritbinder") { }

    struct npc_ashtongue_spiritbinderAI : public ScriptedAI
    {
        npc_ashtongue_spiritbinderAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript())
        {
        }

        void Reset() override
        {
            DoZoneInCombat(me);

            if (Unit* target = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_AKAMA_SHADE)))
                AttackStart(target);
        }

        void JustDied(Unit* /*killer*/) override
        {
            me->DespawnOrUnsummon(5000);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_SPIRIT_HEAL, 5000 + rand32() % 5000);
            events.ScheduleEvent(EVENT_SPIRIT_MEND, 2000);
            events.ScheduleEvent(EVENT_CHAIN_HEAL, 10000 + rand32() % 5000);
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
                case EVENT_SPIRIT_HEAL:
                    DoCast(me, SPELL_SPIRITBINDER_SPIRIT_HEAL);
                    events.ScheduleEvent(EVENT_SPIRIT_HEAL, 5000 + rand32() % 5000);
                    break;
                case EVENT_SPIRIT_MEND:
                    if (Unit* pTarget = DoSelectLowestHpFriendly(39.9f))
                        DoCast(pTarget, SPELL_SPIRIT_MEND);
                    events.ScheduleEvent(1, 10000);
                    break;
                case EVENT_CHAIN_HEAL:
                    if (Unit* pTarget = DoSelectLowestHpFriendly(39.f))
                        DoCast(pTarget, SPELL_CHAIN_HEAL);
                    events.ScheduleEvent(2, 10000 + rand() % 5000);
                    break;
                default:
                    break;
                }
            }

            DoMeleeAttackIfReady();
        }

        private:
            InstanceScript* instance;
            EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<npc_ashtongue_spiritbinderAI>(creature);
    }
};

class spell_akama_soul_expel : public SpellScriptLoader
{
public:
    spell_akama_soul_expel() : SpellScriptLoader("spell_akama_soul_expel") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void HandleOnCast()
        {
            uint8 pos = 0 + rand() % 6;
            
            Position casterPos = GetCaster()->GetPosition();
            casterPos.m_positionZ += frand(16.f, 20.f);
            casterPos.m_positionY += frand(-15.f, 15.f);
            casterPos.m_positionX += frand(-15.f, 15.f);

            WorldLocation loc = WorldLocation(564, casterPos.m_positionX, casterPos.m_positionY, casterPos.m_positionZ);
            SetExplTargetDest(loc);
        }

        void Register()
        {
            OnCast += SpellCastFn(spell_impl::HandleOnCast);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

void AddSC_boss_shade_of_akama()
{
    new boss_shade_of_akama();
    new npc_akama_shade();
    new npc_ashtongue_channeler();
    new npc_creature_generator_akama();
    new npc_ashtongue_sorcerer();
    new npc_ashtongue_defender();
    new npc_ashtongue_rogue();
    new npc_ashtongue_elementalist();
    new npc_ashtongue_spiritbinder();

    new spell_akama_soul_expel();
}

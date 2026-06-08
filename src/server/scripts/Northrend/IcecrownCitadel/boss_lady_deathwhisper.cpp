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
#include "Group.h"
#include "PoolMgr.h"
#include "icecrown_citadel.h"

enum
{
    // Lady Deathwhisper
    SAY_INTRO_1                         = 0,
    SAY_INTRO_2                         = 1,
    SAY_INTRO_3                         = 2,
    SAY_INTRO_4                         = 3,
    SAY_INTRO_5                         = 4,
    SAY_INTRO_6                         = 5,
    SAY_INTRO_7                         = 6,
    SAY_AGGRO                           = 7,
    SAY_PHASE_2                         = 8,
    EMOTE_PHASE_2                       = 9,
    SAY_DOMINATE_MIND                   = 10,
    SAY_DARK_EMPOWERMENT                = 11,
    SAY_DARK_TRANSFORMATION             = 12,
    SAY_ANIMATE_DEAD                    = 13,
    SAY_KILL                            = 14,
    SAY_BERSERK                         = 15,
    SAY_DEATH                           = 16,

    // Darnavan
    SAY_DARNAVAN_AGGRO                  = 0,
    SAY_DARNAVAN_RESCUED                = 1,

    // Lady Deathwhisper
    SPELL_MANA_BARRIER                  = 70842,
    SPELL_SHADOW_BOLT                   = 71254,
    SPELL_DEATH_AND_DECAY               = 71001,
    SPELL_DOMINATE_MIND_H               = 71289,
    SPELL_FROSTBOLT                     = 71420,
    SPELL_FROSTBOLT_VOLLEY              = 72905,
    SPELL_TOUCH_OF_INSIGNIFICANCE       = 71204,
    SPELL_SUMMON_SHADE                  = 71363,
    SPELL_SHADOW_CHANNELING             = 43897, // Prefight, during intro
    SPELL_DARK_TRANSFORMATION_T         = 70895,
    SPELL_DARK_EMPOWERMENT_T            = 70896,
    SPELL_DARK_MARTYRDOM_T              = 70897,
    SPELL_PERMANENT_FEIGN_DEATH         = 58951,

    // Achievement
    SPELL_FULL_HOUSE                    = 72827, // does not exist in dbc but still can be used for criteria check

    // Both Adds
    SPELL_TELEPORT_VISUAL               = 41236,

    // Fanatics
    SPELL_DARK_TRANSFORMATION           = 70900,
    SPELL_NECROTIC_STRIKE               = 70659,
    SPELL_SHADOW_CLEAVE                 = 70670,
    SPELL_VAMPIRIC_MIGHT                = 70674,
    SPELL_FANATIC_S_DETERMINATION       = 71235,
    SPELL_DARK_MARTYRDOM_FANATIC        = 71236,

    //  Adherents
    SPELL_DARK_EMPOWERMENT              = 70901,
    SPELL_FROST_FEVER                   = 67767,
    SPELL_DEATHCHILL_BOLT               = 70594,
    SPELL_DEATHCHILL_BLAST              = 70906,
    SPELL_CURSE_OF_TORPOR               = 71237,
    SPELL_SHORUD_OF_THE_OCCULT          = 70768,
    SPELL_ADHERENT_S_DETERMINATION      = 71234,
    SPELL_DARK_MARTYRDOM_ADHERENT       = 70903,

    // Vengeful Shade
    SPELL_VENGEFUL_BLAST                = 71544,
    SPELL_VENGEFUL_BLAST_PASSIVE        = 71494,
    SPELL_VENGEFUL_BLAST_25N            = 72010,
    SPELL_VENGEFUL_BLAST_10H            = 72011,
    SPELL_VENGEFUL_BLAST_25H            = 72012,

    // Darnavan
    SPELL_BLADESTORM                    = 65947,
    SPELL_CHARGE                        = 65927,
    SPELL_INTIMIDATING_SHOUT            = 65930,
    SPELL_MORTAL_STRIKE                 = 65926,
    SPELL_SHATTERING_THROW              = 65940,
    SPELL_SUNDER_ARMOR                  = 65936,

    // Lady Deathwhisper
    ACTION_INTRO_2                      = 1,
    ACTION_INTRO_3                      = 2,
    ACTION_INTRO_4                      = 3,
    ACTION_INTRO_5                      = 4,
    ACTION_INTRO_6                      = 5,
    ACTION_INTRO_7                      = 6,
    EVENT_BERSERK                       = 7,
    EVENT_DEATH_AND_DECAY               = 8,
    EVENT_DOMINATE_MIND_H               = 9,

    // Phase 1 only
    EVENT_P1_SUMMON_WAVE                = 10,
    EVENT_P1_SHADOW_BOLT                = 11,
    EVENT_P1_EMPOWER_CULTIST            = 12,
    EVENT_P1_REANIMATE_CULTIST          = 13,

    // Phase 2 only
    EVENT_P2_SUMMON_WAVE                = 14,
    EVENT_P2_FROSTBOLT                  = 15,
    EVENT_P2_FROSTBOLT_VOLLEY           = 16,
    EVENT_P2_TOUCH_OF_INSIGNIFICANCE    = 17,
    EVENT_P2_SUMMON_SHADE               = 18,

    // Shared adds events
    EVENT_CULTIST_DARK_MARTYRDOM        = 19,

    // Cult Fanatic
    EVENT_FANATIC_NECROTIC_STRIKE       = 20,
    EVENT_FANATIC_SHADOW_CLEAVE         = 21,
    EVENT_FANATIC_VAMPIRIC_MIGHT        = 22,

    // Cult Adherent
    EVENT_ADHERENT_FROST_FEVER          = 23,
    EVENT_ADHERENT_DEATHCHILL           = 24,
    EVENT_ADHERENT_CURSE_OF_TORPOR      = 25,
    EVENT_ADHERENT_SHORUD_OF_THE_OCCULT = 26,

    // Darnavan
    EVENT_DARNAVAN_BLADESTORM           = 27,
    EVENT_DARNAVAN_CHARGE               = 28,
    EVENT_DARNAVAN_INTIMIDATING_SHOUT   = 29,
    EVENT_DARNAVAN_MORTAL_STRIKE        = 30,
    EVENT_DARNAVAN_SHATTERING_THROW     = 31,
    EVENT_DARNAVAN_SUNDER_ARMOR         = 32,

    TYPE_GUID_CULTIST                   = 100,

    PHASE_ALL                           = 0,
    PHASE_ONE                           = 1,
    PHASE_TWO                           = 2,

    NPC_DARNAVAN_10                     = 38472,
    NPC_DARNAVAN_25                     = 38485,
    NPC_DARNAVAN_CREDIT_10              = 39091,
    NPC_DARNAVAN_CREDIT_25              = 39092,

    ACTION_COMPLETE_QUEST               = -384720,
    ACTION_RETREAT                      = -384721,
    ACTION_DARK_MARTYRDOM               = -1,
    ACTION_DARK_MARTYRDOM_REVIVE        = -2,
};

#define NPC_DARNAVAN        RAID_MODE<uint32>(NPC_DARNAVAN_10, NPC_DARNAVAN_25, NPC_DARNAVAN_10, NPC_DARNAVAN_25)

#define NPC_DARNAVAN_CREDIT RAID_MODE<uint32>(NPC_DARNAVAN_CREDIT_10, NPC_DARNAVAN_CREDIT_25, NPC_DARNAVAN_CREDIT_10, NPC_DARNAVAN_CREDIT_25)

#define QUEST_DEPROGRAMMING RAID_MODE<uint32>(QUEST_DEPROGRAMMING_10, QUEST_DEPROGRAMMING_25, QUEST_DEPROGRAMMING_10, QUEST_DEPROGRAMMING_25)

uint32 const SummonEntries[2] = { NPC_CULT_FANATIC, NPC_CULT_ADHERENT };

Position const SummonPositions[7] =
{
    { -578.7066f, 2154.167f, 51.01529f, 1.692969f }, // 1 Left Door 1 (Cult Fanatic)
    { -598.9028f, 2155.005f, 51.01530f, 1.692969f }, // 2 Left Door 2 (Cult Adherent)
    { -619.2864f, 2154.460f, 51.01530f, 1.692969f }, // 3 Left Door 3 (Cult Fanatic)
    { -578.6996f, 2269.856f, 51.01529f, 4.590216f }, // 4 Right Door 1 (Cult Adherent)
    { -598.9688f, 2269.264f, 51.01529f, 4.590216f }, // 5 Right Door 2 (Cult Fanatic)
    { -619.4323f, 2268.523f, 51.01530f, 4.590216f }, // 6 Right Door 3 (Cult Adherent)
    { -524.2480f, 2211.920f, 62.90960f, 3.141592f }, // 7 Upper (Random Cultist)
};

class boss_lady_deathwhisper : public CreatureScript
{
    public:
        boss_lady_deathwhisper() : CreatureScript("boss_lady_deathwhisper") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, DATA_LADY_DEATHWHISPER)
                , dominateMindCount(RAID_MODE<uint8>(0, 1, 1, 3))
                , introDone(false)
            { }

            GuidDeque reanimationQueue;
            ObjectGuid nextVengefulShadeTargetGUID;
            ObjectGuid darnavanGUID;
            uint32 waveCounter;
            uint8 const dominateMindCount;
            bool introDone;

            void InitializeAI()
            {
                Reset();
                me->SetSightDistance(110.f);
            }

            void Reset() override
            {
                _Reset();
                waveCounter = 0;
                nextVengefulShadeTargetGUID.Clear();
                events.SetPhase(PHASE_ONE);

                me->SetPower(POWER_MANA, me->GetMaxPower(POWER_MANA));

                DoCast(me, SPELL_SHADOW_CHANNELING);
                me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, false);
                me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, false);

                if (Creature* darnavan = ObjectAccessor::GetCreature(*me, darnavanGUID))
                {
                    darnavan->DespawnOrUnsummon();
                    darnavanGUID.Clear();
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                if (summoned->GetEntry() == NPC_DARNAVAN)
                    darnavanGUID = summoned->GetGUID();
                else
                    summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                if (summoned->GetEntry() == NPC_VENGEFUL_SHADE)
                {
                    if (Unit* target = ObjectAccessor::GetUnit(*me, nextVengefulShadeTargetGUID)) // Vengeful Shade
                    {
                        nextVengefulShadeTargetGUID.Clear();
                        summoned->AddThreat(target, std::numeric_limits<float>::max());
                    }
                }
            }

            // summoning function for first phase
            void SummonWaveP1()
            {
                uint8 addIndex = waveCounter & 1;
                uint8 addIndexOther = uint8(addIndex ^ 1);

                // Summon first add, replace it with Darnavan if weekly quest is active
                if (waveCounter || !sPoolMgr->IsSpawnedObject<Quest>(QUEST_DEPROGRAMMING))
                    Summon(SummonEntries[addIndex], SummonPositions[addIndex * 3]);
                else
                    Summon(NPC_DARNAVAN, SummonPositions[addIndex * 3]);

                Summon(SummonEntries[addIndexOther], SummonPositions[addIndex * 3 + 1]);
                Summon(SummonEntries[addIndex], SummonPositions[addIndex * 3 + 2]);

                if (Is25ManRaid())
                {
                    Summon(SummonEntries[addIndexOther], SummonPositions[addIndexOther * 3]);
                    Summon(SummonEntries[addIndex], SummonPositions[addIndexOther * 3 + 1]);
                    Summon(SummonEntries[addIndexOther], SummonPositions[addIndexOther * 3 + 2]);
                    Summon(SummonEntries[urand(0, 1)], SummonPositions[6]);
                }

                ++waveCounter;
            }

            // summoning function for second phase
            void SummonWaveP2()
            {
                if (Is25ManRaid())
                {
                    uint8 addIndex = waveCounter & 1;
                    Summon(SummonEntries[addIndex], SummonPositions[addIndex * 3]);
                    Summon(SummonEntries[addIndex ^ 1], SummonPositions[addIndex * 3 + 1]);
                    Summon(SummonEntries[addIndex], SummonPositions[addIndex * 3+ 2]);
                }
                else
                    Summon(SummonEntries[urand(0, 1)], SummonPositions[6]);

                ++waveCounter;
            }

            // helper for summoning wave mobs
            void Summon(uint32 entry, const Position& pos)
            {
                if (TempSummon* summoned = me->SummonCreature(entry, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000))
                    summoned->CastSpell(summoned, SPELL_TELEPORT_VISUAL);
            }

            void SetGUID(ObjectGuid guid, int32 type) override
            {
                if (type == TYPE_GUID_CULTIST)
                {
                    reanimationQueue.push_back(guid);
                    events.ScheduleEvent(EVENT_P1_REANIMATE_CULTIST, 3000, 0, PHASE_ONE);
                }
            }

            void ReanimateCultist()
            {
                if (reanimationQueue.empty())
                    return;

                ObjectGuid cultistGUID = reanimationQueue.front();
                Creature* cultist = ObjectAccessor::GetCreature(*me, cultistGUID);
                reanimationQueue.pop_front();

                if (!cultist)
                    return;

                Talk(SAY_ANIMATE_DEAD);
                DoCast(cultist, SPELL_DARK_MARTYRDOM_T);
            }

            void EmpowerCultist()
            {
                if (summons.empty())
                    return;

                std::list<Creature*> temp;
                for (SummonList::iterator itr = summons.begin(); itr != summons.end(); ++itr)
                    if (Creature* cre = ObjectAccessor::GetCreature(*me, *itr))
                        if (cre->IsAlive() && (cre->GetEntry() == NPC_CULT_FANATIC || cre->GetEntry() == NPC_CULT_ADHERENT))
                            temp.push_back(cre);

                // noone to empower
                if (temp.empty())
                    return;

                // select random cultist
                Creature* cultist = Trinity::Containers::SelectRandomContainerElement(temp);
                DoCast(cultist, cultist->GetEntry() == NPC_CULT_FANATIC ? SPELL_DARK_TRANSFORMATION_T : SPELL_DARK_EMPOWERMENT_T, true);
                Talk(uint8(cultist->GetEntry() == NPC_CULT_FANATIC ? SAY_DARK_TRANSFORMATION : SAY_DARK_EMPOWERMENT));
            }

            void MoveInLineOfSight(Unit* who) override
            {
                if (!introDone && me->IsWithinDistInMap(who, 110.0f))
                {
                    introDone = true;
                    Talk(SAY_INTRO_1);

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_2), me->m_Events.CalculateTime(11000), true, DEFAULT_BASIC_EVENT_ID);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_3), me->m_Events.CalculateTime(21000), true, DEFAULT_BASIC_EVENT_ID);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_4), me->m_Events.CalculateTime(31500), true, DEFAULT_BASIC_EVENT_ID);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_5), me->m_Events.CalculateTime(39500), true, DEFAULT_BASIC_EVENT_ID);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_6), me->m_Events.CalculateTime(48500), true, DEFAULT_BASIC_EVENT_ID);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_7), me->m_Events.CalculateTime(58000), true, DEFAULT_BASIC_EVENT_ID);
                }
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_INTRO_2:
                        Talk(SAY_INTRO_2);
                        break;
                    case ACTION_INTRO_3:
                        Talk(SAY_INTRO_3);
                        break;
                    case ACTION_INTRO_4:
                        Talk(SAY_INTRO_4);
                        break;
                    case ACTION_INTRO_5:
                        Talk(SAY_INTRO_5);
                        break;
                    case ACTION_INTRO_6:
                        Talk(SAY_INTRO_6);
                        break;
                    case ACTION_INTRO_7:
                        Talk(SAY_INTRO_7);
                        break;
                }
            }

            void AttackStart(Unit* victim) override
            {
                if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE))
                    return;

                if (victim && me->Attack(victim, true) && !events.IsInPhase(PHASE_ONE))
                    me->GetMotionMaster()->MoveChase(victim);
            }

            void EnterCombat(Unit* who) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                me->RemoveAurasDueToSpell(SPELL_SHADOW_CHANNELING);
                DoCast(me, SPELL_MANA_BARRIER, true);

                events.SetPhase(PHASE_ONE);
                // phase-independent events
                events.ScheduleEvent(EVENT_BERSERK, 600000);
                events.ScheduleEvent(EVENT_DEATH_AND_DECAY, 10000);
                // phase one only
                events.ScheduleEvent(EVENT_P1_SUMMON_WAVE, 5000, 0, PHASE_ONE);
                events.ScheduleEvent(EVENT_P1_SHADOW_BOLT, urand(5500, 6000), 0, PHASE_ONE);
                events.ScheduleEvent(EVENT_P1_EMPOWER_CULTIST, urand(20000, 30000), 0, PHASE_ONE);

                if (GetDifficulty() != RAID_DIFFICULTY_10MAN_NORMAL)
                    events.ScheduleEvent(EVENT_DOMINATE_MIND_H, 27000);

                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_KILL);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                // phase transition
                if (events.IsInPhase(PHASE_ONE) && damage > (uint32)me->GetPower(POWER_MANA))
                {
                    Talk(SAY_PHASE_2);
                    Talk(EMOTE_PHASE_2);
                    DoStartMovement(me->GetVictim());
                    damage -= me->GetPower(POWER_MANA);
                    me->SetPower(POWER_MANA, 0);
                    me->RemoveAurasDueToSpell(SPELL_MANA_BARRIER);
                    me->getThreatManager().resetAllAggro();
                    events.SetPhase(PHASE_TWO);
                    events.ScheduleEvent(EVENT_P2_FROSTBOLT, urand(10000, 12000), 0, PHASE_TWO);
                    events.ScheduleEvent(EVENT_P2_FROSTBOLT_VOLLEY, urand(19000, 21000), 0, PHASE_TWO);
                    events.ScheduleEvent(EVENT_P2_TOUCH_OF_INSIGNIFICANCE, urand(6000, 9000), 0, PHASE_TWO);
                    events.ScheduleEvent(EVENT_P2_SUMMON_SHADE, urand(12000, 15000), 0, PHASE_TWO);

                    // on heroic mode Lady Deathwhisper is immune to taunt effects in phase 2 and continues summoning adds
                    if (IsHeroic())
                    {
                        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
                        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
                        events.ScheduleEvent(EVENT_P2_SUMMON_WAVE, 45000, 0, PHASE_TWO);
                    }
                }
            }

            void JustDied(Unit* killer) override
            {
                Talk(SAY_DEATH);

                std::set<uint32> livingAddEntries;
                // Full House achievement
                for (SummonList::iterator itr = summons.begin(); itr != summons.end(); ++itr)
                    if (Unit* unit = ObjectAccessor::GetUnit(*me, *itr))
                        if (unit->IsAlive() && unit->GetEntry() != NPC_VENGEFUL_SHADE)
                            livingAddEntries.insert(unit->GetEntry());

                if (livingAddEntries.size() >= 5)
                    instance->DoUpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BE_SPELL_TARGET, SPELL_FULL_HOUSE, 0, me);

                if (Creature* darnavan = ObjectAccessor::GetCreature(*me, darnavanGUID))
                {
                    if (darnavan->IsAlive())
                    {
                        darnavan->setFaction(35);
                        darnavan->CombatStop(true);
                        darnavan->GetMotionMaster()->MoveIdle();
                        darnavan->SetReactState(REACT_PASSIVE);
                        darnavan->m_Events.AddEvent(new DelayEventDoAction(darnavan, ACTION_RETREAT), me->m_Events.CalculateTime(10000), true, DEFAULT_BASIC_EVENT_ID);

                        if (darnavan->IsAIEnabled())
                            darnavan->AI()->Talk(SAY_DARNAVAN_RESCUED);

                        if (Player* owner = killer->GetCharmerOrOwnerPlayerOrPlayerItself())
                        {
                            if (Group* group = owner->GetGroup())
                            {
                                for (GroupReference* itr = group->GetFirstMember(); itr != NULL; itr = itr->next())
                                    if (Player* member = itr->GetSource())
                                        member->KilledMonsterCredit(NPC_DARNAVAN_CREDIT);
                            }
                            else
                                owner->KilledMonsterCredit(NPC_DARNAVAN_CREDIT);
                        }
                    }
                }

                _JustDied();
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
                        case EVENT_DEATH_AND_DECAY:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM))
                                    DoCast(target, SPELL_DEATH_AND_DECAY);

                                events.ScheduleEvent(EVENT_DEATH_AND_DECAY, urand(22000, 30000));
                            }
                            break;
                        case EVENT_DOMINATE_MIND_H:
                            {
                                Talk(SAY_DOMINATE_MIND);

                                for (uint8 i = 0; i < dominateMindCount; i++)
                                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.0f, true, -SPELL_DOMINATE_MIND_H))
                                        DoCast(target, SPELL_DOMINATE_MIND_H);

                                events.ScheduleEvent(EVENT_DOMINATE_MIND_H, urand(40000, 45000));
                            }
                            break;
                        case EVENT_P1_SUMMON_WAVE:
                            SummonWaveP1();
                            events.ScheduleEvent(EVENT_P1_SUMMON_WAVE, IsHeroic() ? 45000 : 60000, 0, PHASE_ONE);
                            break;
                        case EVENT_P1_SHADOW_BOLT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM))
                                    DoCast(target, SPELL_SHADOW_BOLT);

                                events.ScheduleEvent(EVENT_P1_SHADOW_BOLT, urand(5000, 8000), 0, PHASE_ONE);
                            }
                            break;
                        case EVENT_P1_REANIMATE_CULTIST:
                            ReanimateCultist();
                            break;
                        case EVENT_P1_EMPOWER_CULTIST:
                            EmpowerCultist();
                            events.ScheduleEvent(EVENT_P1_EMPOWER_CULTIST, urand(18000, 25000));
                            break;
                        case EVENT_P2_FROSTBOLT:
                            DoCastVictim(SPELL_FROSTBOLT);
                            events.ScheduleEvent(EVENT_P2_FROSTBOLT, urand(10000, 11000), 0, PHASE_TWO);
                            break;
                        case EVENT_P2_FROSTBOLT_VOLLEY:
                            DoCastAOE(SPELL_FROSTBOLT_VOLLEY);
                            events.ScheduleEvent(EVENT_P2_FROSTBOLT_VOLLEY, urand(13000, 15000), 0, PHASE_TWO);
                            break;
                        case EVENT_P2_TOUCH_OF_INSIGNIFICANCE:
                            DoCastVictim(SPELL_TOUCH_OF_INSIGNIFICANCE);
                            events.ScheduleEvent(EVENT_P2_TOUCH_OF_INSIGNIFICANCE, urand(9000, 13000), 0, PHASE_TWO);
                            break;
                        case EVENT_P2_SUMMON_SHADE:
                            {
                                Unit* shadeTarget = SelectTarget(SELECT_TARGET_RANDOM, 1);

                                if (!shadeTarget)
                                    shadeTarget = me->GetVictim();

                                if (shadeTarget)
                                {
                                    nextVengefulShadeTargetGUID = shadeTarget->GetGUID();
                                    DoCast(shadeTarget, SPELL_SUMMON_SHADE);
                                }

                                events.ScheduleEvent(EVENT_P2_SUMMON_SHADE, urand(18000, 23000), 0, PHASE_TWO);
                            }
                            break;
                        case EVENT_P2_SUMMON_WAVE:
                            SummonWaveP2();
                            events.ScheduleEvent(EVENT_P2_SUMMON_WAVE, 45000, 0, PHASE_TWO);
                            break;
                        case EVENT_BERSERK:
                            DoCast(me, SPELL_BERSERK);
                            Talk(SAY_BERSERK);
                            break;
                    }
                }

                // We should not melee attack when barrier is up
                if (!events.IsInPhase(PHASE_TWO))
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deathwhisper_cult_fanatic : public CreatureScript
{
    public:
        npc_deathwhisper_cult_fanatic() : CreatureScript("npc_deathwhisper_cult_fanatic") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
            {
                if (spell->Id == SPELL_DARK_TRANSFORMATION)
                    me->UpdateEntry(NPC_DEFORMED_FANATIC, ALLIANCE, NULL, true);
                else if (spell->Id == SPELL_DARK_TRANSFORMATION_T)
                {
                    events.CancelEvent(EVENT_CULTIST_DARK_MARTYRDOM);
                    me->InterruptNonMeleeSpells(true);
                    DoCast(me, SPELL_DARK_TRANSFORMATION);
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_DARK_MARTYRDOM:
                        events.Reset();
                        me->CombatStop();
                        me->DeleteThreatList();
                        me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_PERMANENT_FEIGN_DEATH, me->GetGUID()), me->m_Events.CalculateTime(50));
                        break;
                    case ACTION_DARK_MARTYRDOM_REVIVE:
                        me->UpdateEntry(NPC_REANIMATED_FANATIC, ALLIANCE, NULL, true);
                        me->CastSpell(me, SPELL_FANATIC_S_DETERMINATION, true);
                        me->RemoveAura(SPELL_PERMANENT_FEIGN_DEATH);
                        me->SetHealth(me->GetMaxHealth());
                        me->SetInCombatWithZone();
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_FANATIC_NECROTIC_STRIKE, urand(10000, 12000));
                events.ScheduleEvent(EVENT_FANATIC_SHADOW_CLEAVE, urand(14000, 16000));
                events.ScheduleEvent(EVENT_FANATIC_VAMPIRIC_MIGHT, urand(20000, 27000));

                if (me->GetEntry() == NPC_CULT_FANATIC)
                    events.ScheduleEvent(EVENT_CULTIST_DARK_MARTYRDOM, urand(18000, 32000));
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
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
                        case EVENT_FANATIC_NECROTIC_STRIKE:
                            DoCastVictim(SPELL_NECROTIC_STRIKE);
                            events.ScheduleEvent(EVENT_FANATIC_NECROTIC_STRIKE, urand(11000, 13000));
                            break;
                        case EVENT_FANATIC_SHADOW_CLEAVE:
                            DoCastVictim(SPELL_SHADOW_CLEAVE);
                            events.ScheduleEvent(EVENT_FANATIC_SHADOW_CLEAVE, urand(9500, 11000));
                            break;
                        case EVENT_FANATIC_VAMPIRIC_MIGHT:
                            DoCast(me, SPELL_VAMPIRIC_MIGHT);
                            events.ScheduleEvent(EVENT_FANATIC_VAMPIRIC_MIGHT, urand(20000, 27000));
                            break;
                        case EVENT_CULTIST_DARK_MARTYRDOM:
                            DoCast(me, SPELL_DARK_MARTYRDOM_FANATIC);
                            events.ScheduleEvent(EVENT_CULTIST_DARK_MARTYRDOM, urand(16000, 21000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deathwhisper_cult_adherent : public CreatureScript
{
    public:
        npc_deathwhisper_cult_adherent() : CreatureScript("npc_deathwhisper_cult_adherent") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
            {
                if (spell->Id == SPELL_DARK_EMPOWERMENT)
                    me->UpdateEntry(NPC_EMPOWERED_ADHERENT, ALLIANCE, NULL, true);
                else if (spell->Id == SPELL_DARK_EMPOWERMENT_T)
                {
                    me->InterruptNonMeleeSpells(true);
                    DoCast(me, SPELL_DARK_EMPOWERMENT);
                    events.CancelEvent(EVENT_CULTIST_DARK_MARTYRDOM);
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_DARK_MARTYRDOM:
                        events.Reset();
                        me->CombatStop();
                        me->DeleteThreatList();
                        me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_PERMANENT_FEIGN_DEATH, me->GetGUID()), me->m_Events.CalculateTime(50));
                        break;
                    case ACTION_DARK_MARTYRDOM_REVIVE:
                        me->UpdateEntry(NPC_REANIMATED_ADHERENT, ALLIANCE, NULL, true);
                        me->CastSpell(me, SPELL_ADHERENT_S_DETERMINATION, true);
                        me->RemoveAura(SPELL_PERMANENT_FEIGN_DEATH);
                        me->SetHealth(me->GetMaxHealth());
                        me->SetInCombatWithZone();
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_ADHERENT_FROST_FEVER, urand(10000, 12000));
                events.ScheduleEvent(EVENT_ADHERENT_DEATHCHILL, urand(14000, 16000));
                events.ScheduleEvent(EVENT_ADHERENT_CURSE_OF_TORPOR, urand(14000, 16000));
                events.ScheduleEvent(EVENT_ADHERENT_SHORUD_OF_THE_OCCULT, urand(32000, 39000));

                if (me->GetEntry() == NPC_CULT_ADHERENT)
                    events.ScheduleEvent(EVENT_CULTIST_DARK_MARTYRDOM, urand(1800, 3200));
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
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
                        case EVENT_ADHERENT_FROST_FEVER:
                            DoCastVictim(SPELL_FROST_FEVER);
                            events.ScheduleEvent(EVENT_ADHERENT_FROST_FEVER, urand(9000, 13000));
                            break;
                        case EVENT_ADHERENT_DEATHCHILL:
                            {
                                if (me->GetEntry() == NPC_EMPOWERED_ADHERENT)
                                    DoCastVictim(SPELL_DEATHCHILL_BLAST);
                                else
                                    DoCastVictim(SPELL_DEATHCHILL_BOLT);

                                events.ScheduleEvent(EVENT_ADHERENT_DEATHCHILL, urand(9000, 13000));
                            }
                            break;
                        case EVENT_ADHERENT_CURSE_OF_TORPOR:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1))
                                    DoCast(target, SPELL_CURSE_OF_TORPOR);

                                events.ScheduleEvent(EVENT_ADHERENT_CURSE_OF_TORPOR, urand(9000, 13000));
                            }
                            break;
                        case EVENT_ADHERENT_SHORUD_OF_THE_OCCULT:
                            DoCast(me, SPELL_SHORUD_OF_THE_OCCULT);
                            events.ScheduleEvent(EVENT_ADHERENT_SHORUD_OF_THE_OCCULT, urand(27000, 32000));
                            break;
                        case EVENT_CULTIST_DARK_MARTYRDOM:
                            DoCast(me, SPELL_DARK_MARTYRDOM_ADHERENT);
                            events.ScheduleEvent(EVENT_CULTIST_DARK_MARTYRDOM, urand(16000, 21000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_deathwhisper_vengeful_shade : public CreatureScript
{
    public:
        npc_deathwhisper_vengeful_shade() : CreatureScript("npc_deathwhisper_vengeful_shade") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void Reset() override
            {
                me->AddAura(SPELL_VENGEFUL_BLAST_PASSIVE, me);
            }

            void SpellHitTarget(Unit* /*target*/, SpellInfo const* spell) override
            {
                switch (spell->Id)
                {
                    case SPELL_VENGEFUL_BLAST:
                    case SPELL_VENGEFUL_BLAST_25N:
                    case SPELL_VENGEFUL_BLAST_10H:
                    case SPELL_VENGEFUL_BLAST_25H:
                        me->Kill(me);
                        break;
                }
            }
        };
};

class npc_deathwhisper_darnavan : public CreatureScript
{
    public:
        npc_deathwhisper_darnavan() : CreatureScript("npc_deathwhisper_darnavan") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            bool canCharge;
            bool canShatter;

            void Reset() override
            {
                events.Reset();
                canCharge = true;
                canShatter = true;
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_RETREAT)
                {
                    me->GetMotionMaster()->MoveSplinePoint(SummonPositions[6], 0.f, false);
                    me->DespawnOrUnsummon(me->GetSplineDuration() + 500);
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                Talk(SAY_DARNAVAN_AGGRO);
                events.ScheduleEvent(EVENT_DARNAVAN_BLADESTORM, 10000);
                events.ScheduleEvent(EVENT_DARNAVAN_INTIMIDATING_SHOUT, urand(20000, 25000));
                events.ScheduleEvent(EVENT_DARNAVAN_MORTAL_STRIKE, urand(25000, 30000));
                events.ScheduleEvent(EVENT_DARNAVAN_SUNDER_ARMOR, urand(5000, 8000));
            }

            void JustDied(Unit* killer) override
            {
                events.Reset();

                if (Player* owner = killer->GetCharmerOrOwnerPlayerOrPlayerItself())
                {
                    if (Group* group = owner->GetGroup())
                    {
                        for (GroupReference* itr = group->GetFirstMember(); itr != NULL; itr = itr->next())
                            if (Player* member = itr->GetSource())
                                member->FailQuest(QUEST_DEPROGRAMMING);
                    }
                    else
                        owner->FailQuest(QUEST_DEPROGRAMMING);
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (canShatter && me->GetVictim() && me->EnsureVictim()->IsImmunedToDamage(SPELL_SCHOOL_MASK_NORMAL))
                {
                    DoCastVictim(SPELL_SHATTERING_THROW);
                    canShatter = false;
                    events.ScheduleEvent(EVENT_DARNAVAN_SHATTERING_THROW, 30000);
                    return;
                }

                if (canCharge && !me->IsWithinMeleeRange(me->GetVictim()))
                {
                    DoCastVictim(SPELL_CHARGE);
                    canCharge = false;
                    events.ScheduleEvent(EVENT_DARNAVAN_CHARGE, 20000);
                    return;
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_DARNAVAN_BLADESTORM:
                            DoCast(SPELL_BLADESTORM);
                            events.ScheduleEvent(EVENT_DARNAVAN_BLADESTORM, urand(90000, 100000));
                            break;
                        case EVENT_DARNAVAN_CHARGE:
                            canCharge = true;
                            break;
                        case EVENT_DARNAVAN_INTIMIDATING_SHOUT:
                            DoCast(SPELL_INTIMIDATING_SHOUT);
                            events.ScheduleEvent(EVENT_DARNAVAN_INTIMIDATING_SHOUT, urand(90000, 120000));
                            break;
                        case EVENT_DARNAVAN_MORTAL_STRIKE:
                            DoCastVictim(SPELL_MORTAL_STRIKE);
                            events.ScheduleEvent(EVENT_DARNAVAN_MORTAL_STRIKE, urand(15000, 30000));
                            break;
                        case EVENT_DARNAVAN_SHATTERING_THROW:
                            canShatter = true;
                            break;
                        case EVENT_DARNAVAN_SUNDER_ARMOR:
                            DoCastVictim(SPELL_SUNDER_ARMOR);
                            events.ScheduleEvent(EVENT_DARNAVAN_SUNDER_ARMOR, urand(3000, 7000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_deathwhisper_mana_barrier : public SpellScriptLoader
{
    public:
        spell_deathwhisper_mana_barrier() : SpellScriptLoader("spell_deathwhisper_mana_barrier") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandlePeriodicTick(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();
                if (Unit* caster = GetCaster())
                {
                    int32 missingHealth = int32(caster->GetMaxHealth() - caster->GetHealth());
                    caster->ModifyHealth(missingHealth);
                    caster->ModifyPower(POWER_MANA, -missingHealth);
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_deathwhisper_dark_martyrdom : public SpellScriptLoader
{
    public:
        spell_deathwhisper_dark_martyrdom() : SpellScriptLoader("spell_deathwhisper_dark_martyrdom") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ExtraEffect()
            {
                if (Creature* target = GetHitCreature())
                {
                    if (target->IsSummon())
                        if (Unit* owner = GetCaster()->ToTempSummon()->GetSummoner())
                            if (owner->IsAIEnabled())
                                owner->GetAI()->SetGUID(GetCaster()->GetGUID(), TYPE_GUID_CULTIST);

                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_DARK_MARTYRDOM);
                }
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

class spell_deathwhisper_dark_martyrdom_revive : public SpellScriptLoader
{
    public:
        spell_deathwhisper_dark_martyrdom_revive() : SpellScriptLoader("spell_deathwhisper_dark_martyrdom_revive") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Creature* target = GetHitCreature())
                    target->m_Events.AddEvent(new DelayEventDoAction(target, ACTION_DARK_MARTYRDOM_REVIVE), target->m_Events.CalculateTime(50));
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_lady_deathwhisper()
{
    new boss_lady_deathwhisper();
    new npc_deathwhisper_cult_fanatic();
    new npc_deathwhisper_cult_adherent();
    new npc_deathwhisper_vengeful_shade();
    new npc_deathwhisper_darnavan();

    new spell_deathwhisper_mana_barrier();
    new spell_deathwhisper_dark_martyrdom();
    new spell_deathwhisper_dark_martyrdom_revive();
}

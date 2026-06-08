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

#include "ScriptedGossip.h"
#include "the_black_morass.h"

enum MedivhBm
{
    SAY_ENTER                   = 0,
    SAY_INTRO                   = 1,
    SAY_WEAK75                  = 2,
    SAY_WEAK50                  = 3,
    SAY_WEAK25                  = 4,
    SAY_DEATH                   = 5,
    SAY_WIN                     = 6,
    SAY_ORCS_ENTER              = 7,

    SAY_ORCS_ANSWER             = 0,

    SPELL_CHANNEL               = 31556,
    SPELL_PORTAL_RUNE           = 32570,        // Ground rune effect
    SPELL_MANA_SHIELD           = 31635,

    SPELL_BLACK_CRYSTAL         = 32563,        // Cosmetic aura
    ENTRY_CRYSTAL_DUMMY         = 18553,        // Dummy, has aura SPELL_BLACK_CRYSTAL

    SPELL_BANISH_PURPLE         = 32566,        // Cosmetic aura
    ENTRY_BEAM_DUMMY            = 18555,        // Dummy, has aura SPELL_BANISH_PURPLE

    ENTRY_PURPLE_PORTAL_GO      = 185103,     

    SPELL_CORRUPT               = 31326,
    SPELL_CORRUPT_AEONUS        = 37853,

    ENTRY_COUNCIL_ENFORCER      = 17023,

    ACTION_START_ENCOUNTER      = 0,
    ACTION_SHIELD_DAMAGED,
    ACTION_SUMMON_BEAM_DUMMY,
    ACTION_REMOVE_CORPSE,
    ACTION_OUTRO_1,
    ACTION_OUTRO_2,
    ACTION_OUTRO_3,
    ACTION_OUTRO_4,
    ACTION_OUTRO_5,
    ACTION_OUTRO_6,
    ACTION_OUTRO_7,
    ACTION_OUTRO_8,
    ACTION_OUTRO_9,
    ACTION_OUTRO_10
};

Position const OutroEnforcerPositions[4][6] =
{
    {
        { -2085.9562f, 7132.9697f, 34.5881f, 6.1325f },
        { -2086.3605f, 7130.3051f, 34.5881f, 6.1325f },
        { -2086.7829f, 7127.5234f, 34.5881f, 6.1325f },
        { -2087.2399f, 7124.5126f, 34.5881f, 6.1325f },
        { -2087.6967f, 7121.5019f, 34.5881f, 6.1325f },
        { -2088.1171f, 7118.7333f, 34.5881f, 6.1325f }
    },
    {
        { -2072.4431f, 7133.2407f, 30.5522f, 6.1508f },
        { -2072.5729f, 7130.0234f, 30.5760f, 6.1508f },
        { -2072.5463f, 7125.7973f, 30.5876f, 6.2110f },
        { -2072.9926f, 7122.1660f, 30.5889f, 6.1207f },
        { -2074.2473f, 7118.8261f, 30.5906f, 6.1207f },
        { -2075.3964f, 7115.5756f, 30.5906f, 6.1508f },
    },
    {
        { -2051.7790f, 7132.1699f, 28.2892f, 6.1923f },
        { -2052.2043f, 7127.4990f, 27.3361f, 6.1923f },
        { -2052.6391f, 8233.6645f, 26.9417f, 6.0468f },
        { -2053.3903f, 7119.6533f, 26.9030f, 6.0368f },
        { -2053.0263f, 7115.1240f, 26.6090f, 6.2224f },
        { -2051.1342f, 7110.6933f, 25.8765f, 0.1098f }
    },
    {
        { -2044.6790f, 7130.6000f, 24.5059f, 6.1790f },
        { -2045.2612f, 7127.3481f, 24.3885f, 6.2046f },
        { -2045.1679f, 7124.3276f, 24.1099f, 0.0468f },
        { -2042.3059f, 7120.9350f, 23.2848f, 6.2447f },
        { -2045.8895f, 7117.8422f, 24.0312f, 6.1293f },
        { -2045.7564f, 7114.4150f, 23.9652f, 6.1995f }
    }
};

class npc_medivh_bm : public CreatureScript
{
public:
    npc_medivh_bm() : CreatureScript("npc_medivh_bm") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<npc_medivh_bmAI>(creature);
    }

    struct npc_medivh_bmAI : public ScriptedAI
    {
        npc_medivh_bmAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()), summons(creature)
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
        }

        void Reset() override
        {
            DoCast(me, SPELL_CHANNEL, true);
            DoCast(me, SPELL_MANA_SHIELD, true);
            DoCast(me, SPELL_PORTAL_RUNE, true);
        }

        void MoveInLineOfSight(Unit* who) override
        {
            if (instance->GetData(DATA_ENCOUNTER) == IN_PROGRESS || instance->GetData(DATA_ENCOUNTER) == DONE)
                return;

            if (who->GetTypeId() == TYPEID_PLAYER && me->IsWithinDistInMap(who, 10.0f))
                DoAction(ACTION_START_ENCOUNTER);
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_START_ENCOUNTER:
                    Talk(SAY_ENTER);
                    instance->SetData(DATA_ENCOUNTER, IN_PROGRESS);
                    // Summons the 3 black crystals, they're an indicator of how strong the shield is
                    for (uint8 i = 0; i < 3; i++)
                    {
                        if (Creature* crystal = me->SummonCreature(ENTRY_CRYSTAL_DUMMY, me->GetNearPosition(8.0f, i * 2.1)))
                        {
                            crystal->m_Events.AddEvent(new DelayEventCastSpell(crystal, SPELL_BLACK_CRYSTAL, crystal->GetGUID()), crystal->m_Events.CalculateTime(i * 3000));
                            crystal->GetMotionMaster()->MoveCirclePath(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), 8.0f, false, 10, true, false, 3.0f);
                        }
                    }
                    // Periodically summons the beams
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_BEAM_DUMMY), me->m_Events.CalculateTime(1000));
                    break;
                case ACTION_SHIELD_DAMAGED:
                    instance->SetData(DATA_SHIELD, IN_PROGRESS);
                    switch (instance->GetData(DATA_SHIELD))
                    {
                        case 75:
                            Talk(SAY_WEAK75);
                            if (Creature* crystal = me->FindNearestCreature(ENTRY_CRYSTAL_DUMMY, 10.0f))
                                crystal->DespawnOrUnsummon();
                            break;
                        case 50:
                            Talk(SAY_WEAK50);
                            if (Creature* crystal = me->FindNearestCreature(ENTRY_CRYSTAL_DUMMY, 10.0f))
                                crystal->DespawnOrUnsummon();
                            break;
                        case 25:
                            Talk(SAY_WEAK25);
                            if (Creature* crystal = me->FindNearestCreature(ENTRY_CRYSTAL_DUMMY, 10.0f))
                                crystal->DespawnOrUnsummon();
                            break;
                        case 0:
                            me->Kill(me);
                            break;
                    }
                    break;
                case ACTION_SUMMON_BEAM_DUMMY:
                    if (me->IsAlive())
                    {
                        if (Creature* dummy = me->SummonCreature(ENTRY_BEAM_DUMMY, -2025.422f, 7119.652f, 22.8304f, 0.0f))
                        {
                            dummy->AddAura(SPELL_BANISH_PURPLE, dummy);
                            dummy->SetCanFly(true);
                            dummy->SetDisableGravity(true);
                            dummy->GetMotionMaster()->MoveSplinePath(1, true, false, 15.0f, false, true);
                            dummy->DespawnOrUnsummon(dummy->GetSplineDuration());
                        }
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_BEAM_DUMMY), me->m_Events.CalculateTime(1000));
                    }
                    break;
                case ACTION_REMOVE_CORPSE:
                    me->RemoveCorpse();
                    break;
                case ACTION_OUTRO_1:    
                    me->InterruptNonMeleeSpells(false);
                    me->RemoveAurasDueToSpell(SPELL_CHANNEL);
                    me->m_Events.KillAllEvents(true);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO_2), me->m_Events.CalculateTime(10000));
                    break;
                case ACTION_OUTRO_2:
                    me->SetFacingTo(0.0f);
                    Talk(SAY_WIN);
                    me->SummonGameObject(ENTRY_PURPLE_PORTAL_GO, -2089.21f, 7125.97f, 29.88f, 6.132f, 0.0f, 0.0f, 0.0f, 0.0f, 800000);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO_3), me->m_Events.CalculateTime(18000));
                    break;
                case ACTION_OUTRO_3:
                    me->SetFacingTo(3.07f);
                    SummonEnforcers(0);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO_4), me->m_Events.CalculateTime(2000));
                    break;
                case ACTION_OUTRO_4:
                    SummonEnforcers(1);
                    MoveEnforcers(0);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO_5), me->m_Events.CalculateTime(2000));
                    break;
                case ACTION_OUTRO_5:
                    SummonEnforcers(2);
                    MoveEnforcers(1);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO_6), me->m_Events.CalculateTime(2000));
                    break;
                case ACTION_OUTRO_6:
                    SummonEnforcers(3);
                    MoveEnforcers(2);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO_7), me->m_Events.CalculateTime(2000));
                    break;
                case ACTION_OUTRO_7:
                    Talk(SAY_ORCS_ENTER);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO_8), me->m_Events.CalculateTime(10000));
                    break;
                case ACTION_OUTRO_8:
                    if (Creature* enforcer = me->FindNearestCreature(ENTRY_COUNCIL_ENFORCER, 50.0f))
                    {
                        enforcer->SetFacingTo(3.04f);
                        enforcer->AI()->Talk(SAY_ORCS_ANSWER);
                    }
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO_9), me->m_Events.CalculateTime(8000));
                    break;
                case ACTION_OUTRO_9:
                    DespawnEnforcers();
                    me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                    break;
            }
        }

        void SummonEnforcers(uint8 wave)
        {
            for (uint8 i = 0; i < 6; i++)
                if (Creature* enforcer = me->SummonCreature(ENTRY_COUNCIL_ENFORCER, OutroEnforcerPositions[0][i]))
                {
                    enforcer->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_PACIFIED);
                    outroEnforcerGUIDs[wave].push_back(enforcer->GetGUID());
                }
        }

        void MoveEnforcers(uint8 wave)
        {
            uint8 i = 0;
            for (auto& guid : outroEnforcerGUIDs[wave])
                if (Creature* enforcer = ObjectAccessor::GetCreature(*me, guid))
                    enforcer->GetMotionMaster()->MoveSplinePoint(OutroEnforcerPositions[3 - wave][i++], 0.0f, false, false, (Unit*)0, 0.0f, false, true);
        }

        void DespawnEnforcers()
        {
            for (uint8 i = 0; i < 3; i++)
            {
                uint8 j = 0;
                for (auto& guid : outroEnforcerGUIDs[i])
                    if (Creature* enforcer = ObjectAccessor::GetCreature(*me, guid))
                    {
                        enforcer->GetMotionMaster()->MoveSplinePoint(OutroEnforcerPositions[0][j++], 0.0f, false, false, (Unit*)0, 0.0f, false, true);
                        enforcer->DespawnOrUnsummon(enforcer->GetSplineDuration());
                    }
            }
        }

        void JustRespawned() override
        {
            if (instance)
                instance->SetData(DATA_ENCOUNTER, NOT_STARTED);
        }

        void DespawnSummons(bool exceptVisuals = false)
        {
            if (summons.empty())
                return;

            SummonList summonGuids = summons;

            for (auto& guid : summonGuids)
            {
                if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                {
                    uint32 entry = summon->GetEntry();

                    // Skips the bosses, don't remove their corpses to preserve loot
                    if (entry == NPC_AEONUS || entry == NPC_TEMPORUS || entry == NPC_CHRONO_LORD_DEJA)
                        if (summon->isDead())
                            continue;

                    if (exceptVisuals && (entry == ENTRY_CRYSTAL_DUMMY || entry == ENTRY_BEAM_DUMMY))
                        continue;

                    summon->DespawnOrUnsummon();
                }
            }
        }

        void JustDied(Unit* killer) override
        {
            if (instance)
                instance->SetData(DATA_ENCOUNTER, FAIL);
                        
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REMOVE_CORPSE), me->m_Events.CalculateTime(300000));
            Talk(SAY_DEATH);
            DespawnSummons();
        }

        void JustSummoned(Creature* summoned)
        {
            if (summoned->GetEntry() == ENTRY_COUNCIL_ENFORCER)
                return;

            summons.Summon(summoned);
        }

        void SummonedCreatureDespawn(Creature* summon)
        {
            summons.Despawn(summon);
        }

        InstanceScript* instance;
        GuidVector outroEnforcerGUIDs[4];
        SummonList summons;
        GuidVector bosses;
    };
};

uint32 WaveStructure[3][4] =
{
    { NPC_INFINITE_ASSASIN, NPC_INFINITE_WHELP, NPC_INFINITE_CHRONOMANCER, 0 },
    { NPC_INFINITE_EXECUTIONER, NPC_INFINITE_CHRONOMANCER, NPC_INFINITE_WHELP, NPC_INFINITE_ASSASIN },
    { NPC_INFINITE_EXECUTIONER, NPC_INFINITE_VANQUISHER, NPC_INFINITE_CHRONOMANCER, NPC_INFINITE_ASSASIN }
};

class npc_time_rift : public CreatureScript
{
public:
    npc_time_rift() : CreatureScript("npc_time_rift") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<npc_time_riftAI>(creature);
    }

    struct npc_time_riftAI : public ScriptedAI
    {
        npc_time_riftAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) 
        {
            riftPos = 4;
            wave = 0;
            summonTimer = 0;
            checkTimer = 0;
            phase = 0;
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        }

        enum TimeRift
        {
            PHASE_1                 = 0,
            PHASE_2,
            PHASE_3,
            PHASE_AEONUS
        };

        void Initialize()
        {
            uint8 progress = instance->GetData(DATA_RIFT);

            if (progress == 18)
                phase = PHASE_AEONUS;
            else if (progress > 12 && progress < 18)    // After Temporus
                phase = PHASE_3;
            else if (progress > 6)                      // After Deja to and including Temporus
                phase = PHASE_2;
            else if (progress <= 6)                     // Up to and including Deja
                phase = PHASE_1;
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type != DATA_RIFT)
                return;

            riftPos = data;
            Initialize();

            // Aeonus rift, rift does nothing, just stands there and looks good
            if (phase == PHASE_AEONUS)
                return;

            summonTimer = phase == PHASE_3 ? 10000 : 15000;
            checkTimer = 1000;
        }
        
        void DoSummon(uint32 entry)
        {
            Position pos = me->GetRandomNearPosition(20.0f);
            pos.m_positionZ = me->GetMap()->GetWaterOrGroundLevel(pos.m_positionX, pos.m_positionY, pos.m_positionZ);
            
            if (Creature* medivh = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_MEDIVH)))
            {
                Creature* add = medivh->SummonCreature(entry, pos);

                if (!add)
                    return;

                add->SetReactState(REACT_DEFENSIVE);
                add->AI()->SetTauntImmune(true);
                add->SetTarget(medivh->GetGUID());
                add->GetMotionMaster()->MoveChase(medivh, frand(10, 30)/*, medivh->GetOrientation() - M_PI_2 - (frand(-M_PI_4, M_PI_4))*/);
                add->CastSpell(medivh, SPELL_CORRUPT);
            }
        }

        void UpdateAI(uint32 diff) override
        {
            // If we're not channeling "Time Rift Channel", it means that the wave protector has died, thus despawn
            if (checkTimer <= diff)
            {
                Unit* protector = me->GetMap()->GetCreature(me->GetTarget());
                if (riftPos < 4 && !(phase == PHASE_AEONUS) && (!protector || (protector && !protector->IsAlive())))
                {
                    summonTimer = 0;
                    instance->SetData(DATA_RIFT, riftPos);
                    riftPos = 4;
                    me->DespawnOrUnsummon(3000);
                    return;
                }
                else
                    checkTimer = 1000;
            }
            else
                checkTimer -= diff;

            if (!summonTimer)
                return;

            if (summonTimer <= diff)
            {
                summonTimer = phase == PHASE_3 ? 10000 : 15000;

                if (phase >= 3 || wave >= 4)
                {
                    // Never want this code executing if this is possible, else entry will point to random memory and can cause all sorts of problems
                    return;
                }

                uint32 entry = WaveStructure[phase][wave];
                ++wave;

                // Start all over again
                if (wave == (phase == PHASE_1 ? 3 : 4))
                    wave = 0;
                
                // Special case for the whelps, they're summoned in groups of 3
                if (entry == NPC_INFINITE_WHELP)
                {
                    for (uint8 i = 0; i < 3; i++)
                        DoSummon(entry);
                }
                else
                    DoSummon(entry);
            }
            else
                summonTimer -= diff;
        }

        InstanceScript* instance;
        uint32 summonTimer, checkTimer;
        uint8 riftPos;
        uint8 phase;
        uint8 wave;
    };
};

class npc_bm_rift_protector : public CreatureScript
{
public:
    npc_bm_rift_protector() : CreatureScript("npc_bm_rift_protector") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<creature_script_impl>(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature)
        {
            m_class = me->GetEntry() == ENTRY_RIFT_LORD ? CLASS_RIFT_LORD_WARRIOR : urand(CLASS_RIFT_KEEPER_MAGE, CLASS_RIFT_KEEPER_WARLOCK);
        }

        enum Protector
        {
            CLASS_RIFT_LORD_WARRIOR         = 0,
            CLASS_RIFT_KEEPER_MAGE,
            CLASS_RIFT_KEEPER_WARLOCK,

            ENTRY_RIFT_LORD                 = 17839,
            ENTRY_RIFT_KEEPER               = 21104,

            SPELL_SUNDER_ARMOR              = 16145,
            SPELL_THUNDERCLAP               = 36214,
            SPELL_THUNDERCLAP_H             = 38537,
            SPELL_KNOCKDOWN                 = 11428,
            SPELL_MORTAL_STRIKE             = 15708,
            SPELL_MORTAL_STRIKE_H           = 35054,
            SPELL_HAMSTRING                 = 9080,

            EVENT_SUNDER_ARMOR              = 1,
            EVENT_THUNDERCLAP               = 2,
            EVENT_KNOCKDOWN                 = 3,
            EVENT_MORTAL_STRIKE             = 4,
            EVENT_HAMSTRING                 = 5,

            SPELL_FROSTBOLT                 = 36279,
            SPELL_FROSTBOLT_H               = 38534,
            SPELL_PYROBLAST                 = 36277,
            SPELL_PYROBLAST_H               = 38535,
            SPELL_BLAST_WAVE                = 36278,
            SPELL_BLAST_WAVE_H              = 38536,
            SPELL_POLYMORPH                 = 13323,

            EVENT_FROSTBOLT                 = 6,
            EVENT_PYROBLAST                 = 7,
            EVENT_BLAST_WAVE                = 8,
            EVENT_POLYMORPH                 = 9,

            SPELL_SHADOW_BOLT_VOLLEY        = 36275,
            SPELL_SHADOW_BOLT_VOLLEY_H      = 38533,
            SPELL_CURSE_OF_VULNERABILITY    = 36276,
            SPELL_FEAR                      = 12542,

            EVENT_SHADOW_BOLT_VOLLEY        = 10,
            EVENT_CURSE_OF_VULNERABILITY    = 11,
            EVENT_FEAR                      = 12,

            SPELL_FRENZY                    = 8269,

            SAY_SPAWN                       = 0,
            SAY_COMBAT,
            SAY_DEATH
        };

        void InitializeAI() override
        {
            Talk(SAY_SPAWN);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            Talk(SAY_COMBAT);

            switch (m_class)
            {
                case CLASS_RIFT_LORD_WARRIOR:
                    events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(6000, 12000));
                    events.ScheduleEvent(EVENT_THUNDERCLAP, urand(5000, 25000));
                    events.ScheduleEvent(EVENT_KNOCKDOWN, urand (5000, 15000));
                    events.ScheduleEvent(EVENT_MORTAL_STRIKE, urand(10000, 20000));
                    events.ScheduleEvent(EVENT_HAMSTRING, urand(8000, 15000));
                    break;
                case CLASS_RIFT_KEEPER_MAGE:
                    events.ScheduleEvent(EVENT_FROSTBOLT, 0);
                    events.ScheduleEvent(EVENT_PYROBLAST, IsHeroic() ? urand(18000, 30000) : 12000);
                    events.ScheduleEvent(EVENT_BLAST_WAVE, IsHeroic() ? urand(10000, 25000) : 10000);
                    events.ScheduleEvent(EVENT_POLYMORPH, urand(15000, 30000));
                    break;
                case CLASS_RIFT_KEEPER_WARLOCK:
                    events.ScheduleEvent(EVENT_SHADOW_BOLT_VOLLEY, urand(7000, 12000));
                    events.ScheduleEvent(EVENT_CURSE_OF_VULNERABILITY, urand(5000, 20000));
                    events.ScheduleEvent(EVENT_FEAR, urand(5000, 25000));
                    break;
            }
        }

        void ExecuteEvent(uint32 eventId)
        {
            switch (eventId)
            {
                // Warrior
                case EVENT_SUNDER_ARMOR:
                    DoCastVictim(SPELL_SUNDER_ARMOR);
                    events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(6000, 10000));
                    break;
                case EVENT_THUNDERCLAP:
                    DoCastVictim(IsHeroic() ? SPELL_THUNDERCLAP_H : SPELL_THUNDERCLAP);
                    events.ScheduleEvent(EVENT_THUNDERCLAP, urand(10000, IsHeroic() ? 18000 : 25000));
                    break;
                case EVENT_KNOCKDOWN:
                    DoCastVictim(SPELL_KNOCKDOWN);
                    events.ScheduleEvent(EVENT_KNOCKDOWN, urand(IsHeroic() ? 13000 : 18000, IsHeroic() ? 20000 : 40000));
                    break;
                case EVENT_MORTAL_STRIKE:
                    DoCastVictim(IsHeroic() ? SPELL_MORTAL_STRIKE_H : SPELL_MORTAL_STRIKE);
                    events.ScheduleEvent(EVENT_MORTAL_STRIKE, urand(10000, 15000));
                    break;
                case EVENT_HAMSTRING:
                    DoCastVictim(IsHeroic() ? SPELL_MORTAL_STRIKE_H : SPELL_MORTAL_STRIKE);
                    events.ScheduleEvent(EVENT_HAMSTRING, urand(IsHeroic() ? 10000 : 15000, IsHeroic() ? 20000 : 25000));
                    break;
                // Mage
                case EVENT_FROSTBOLT:
                    DoCastVictim(IsHeroic() ? SPELL_FROSTBOLT_H : SPELL_FROSTBOLT);
                    events.ScheduleEvent(EVENT_FROSTBOLT, urand(3000, 5000));
                    break;
                case EVENT_PYROBLAST:
                    DoCastVictim(IsHeroic() ? SPELL_PYROBLAST_H : SPELL_PYROBLAST);
                    events.ScheduleEvent(EVENT_PYROBLAST, urand(15000, IsHeroic() ? 25000 : 18000));
                    break;
                case EVENT_BLAST_WAVE:
                    DoCast(IsHeroic() ? SPELL_BLAST_WAVE_H : SPELL_BLAST_WAVE);
                    events.ScheduleEvent(EVENT_BLAST_WAVE, urand(15000, IsHeroic() ? 30000 : 15000));
                    break;
                case EVENT_POLYMORPH:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM), SPELL_POLYMORPH);
                    events.ScheduleEvent(EVENT_POLYMORPH, 25000);
                    break;
                // Warlock
                case EVENT_SHADOW_BOLT_VOLLEY:
                    DoCastVictim(IsHeroic() ? SPELL_SHADOW_BOLT_VOLLEY_H : SPELL_SHADOW_BOLT_VOLLEY);
                    events.ScheduleEvent(EVENT_SHADOW_BOLT_VOLLEY, urand(10000, 25000));
                    break;
                case EVENT_CURSE_OF_VULNERABILITY:
                    DoCastVictim(SPELL_CURSE_OF_VULNERABILITY);
                    events.ScheduleEvent(EVENT_CURSE_OF_VULNERABILITY, urand(IsHeroic() ? 12000 : 20000, IsHeroic() ? 20000 : 45000));
                    break;
                case EVENT_FEAR:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM), SPELL_FEAR);
                    events.ScheduleEvent(EVENT_FEAR, urand(15000, 25000));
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
                ExecuteEvent(eventId);

            DoMeleeAttackIfReady();
        }

        void EnterEvadeMode() override
        {
            me->RemoveAllAurasExcept(SPELL_RIFT_CHANNEL);
            me->DeleteThreatList();
            me->CombatStop(true);
            me->SetLootRecipient(NULL);
            me->ResetPlayerDamageReq();
            me->GetMotionMaster()->MoveTargetedHome();
        }

        void JustReachedHome() override
        {
            if (Creature* rift = me->FindNearestCreature(NPC_TIME_RIFT, 30.0f))
                DoCast(rift, SPELL_RIFT_CHANNEL, true);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (!me->HasAura(SPELL_FRENZY) && me->HealthBelowPctDamaged(30, damage))
                DoCast(me, SPELL_FRENZY, true);
        }

        void JustDied(Unit* /*who*/) override
        {
            Talk(SAY_DEATH);
        }

        EventMap events;
        uint8 m_class;
    };
};

enum Saat
{
    SPELL_CHRONO_BEACON     = 34975,
    ITEM_CHRONO_BEACON      = 24289,
    SAY_SAAT_ENTER          = 0
};

class npc_saat : public CreatureScript
{
public:
    npc_saat() : CreatureScript("npc_saat") { }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        if (action == GOSSIP_ACTION_INFO_DEF + 1)
        {
            player->CLOSE_GOSSIP_MENU();
            creature->CastSpell(player, SPELL_CHRONO_BEACON, false);
        }
        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (player->GetQuestStatus(QUEST_OPENING_PORTAL) == QUEST_STATUS_INCOMPLETE && !player->HasItemCount(ITEM_CHRONO_BEACON))
        {
            player->ADD_GOSSIP_ITEM_DB(8088, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
            player->SEND_GOSSIP_MENU(10000, creature->GetGUID());
            return true;
        }
        else if (player->GetQuestRewardStatus(QUEST_OPENING_PORTAL) && !player->HasItemCount(ITEM_CHRONO_BEACON))
        {
            player->ADD_GOSSIP_ITEM_DB(8088, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
            player->SEND_GOSSIP_MENU(10001, creature->GetGUID());
            return true;
        }

        player->SEND_GOSSIP_MENU(10002, creature->GetGUID());
        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<creature_script_impl>(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature)
        {
            talkTimer = 0;
        }

        uint32 talkTimer;

        void MoveInLineOfSight(Unit* who) override
        {
            if (!talkTimer && who->GetTypeId() == TYPEID_PLAYER && me->IsWithinDist(who, 30.0f))
            {
                talkTimer = 60000;
                Talk(SAY_SAAT_ENTER);
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (talkTimer)
            {
                if (talkTimer <= diff)
                    talkTimer = 0;
                else
                    talkTimer -= diff;
            }
        }
    };
};

class spell_bm_corrupt_medivh : public SpellScriptLoader
{
public:
    spell_bm_corrupt_medivh() : SpellScriptLoader("spell_bm_corrupt_medivh") { }

    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl);

        void PeriodicTick(AuraEffect const* aurEff)
        {
            PreventDefaultAction();

            if (GetTarget() && GetTarget()->GetTypeId() == TYPEID_UNIT)
                if (Creature* target = GetTarget()->ToCreature())
                    if (target->GetEntry() == NPC_MEDIVH)
                        target->AI()->DoAction(ACTION_SHIELD_DAMAGED);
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

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void CheckTarget(SpellEffIndex /*effIndex*/)
        {
            if (GetSpellInfo()->Id == SPELL_CORRUPT_AEONUS)
                return;

            Creature* caster = GetCaster() ? GetCaster()->ToCreature() : nullptr;
            Unit* target = GetHitUnit();

            if (!caster || !target)
                return;

            if (caster->GetDistance(target) > 15.0f)
            {
                caster->CastStop();
                Position pos;
                target->GetContactPoint(caster, pos.m_positionX, pos.m_positionY, pos.m_positionZ, frand(10.0f, 15.0f));
                caster->GetMotionMaster()->MoveSplinePoint(pos, 0.0f, false, false, (Unit*)0, 0.0f, false, true);
                caster->m_Events.AddEvent(new DelayEventCastSpell(caster, SPELL_CORRUPT, target->GetGUID()), caster->m_Events.CalculateTime(caster->GetSplineDuration() + 250));
            }

            return ;
        }

        void Register() override
        {
            OnEffectLaunchTarget += SpellEffectFn(spell_script_impl::CheckTarget, EFFECT_0, SPELL_EFFECT_APPLY_AURA);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

void AddSC_the_black_morass()
{
    new npc_medivh_bm();
    new npc_time_rift();
    new npc_bm_rift_protector();
    new npc_saat();
    new spell_bm_corrupt_medivh();
}

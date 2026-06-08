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
#include "MoveSplineInit.h"
#include "CreatureTextMgr.h"
#include "obsidian_sanctum.h"

enum
{
    ACTION_SARTHARION_ENGAGED               = -1,
    ACTION_SARTHARION_CALL                  = -2,
    ACTION_PLAYER_EXIT_PORTAL               = -3,

    TYPE_DRAKE_OPENED_PORTAL                = 100,
    TYPE_DRAKE_CLOSED_PORTAL                = 101,
    TYPE_TWILIGHT_ACHIEVEMENTS              = 102,
    TYPE_TORNMENT_AMOUNT                    = 103,

    SPELL_SUMMON_TWILIGHT_WHELP             = 58035,
    SPELL_SUMMON_SARTHARION_TWILIGHT_WHELP  = 58826,
};

const Position AcolyteofShadronSP[2] =
{
    // Sartharion
    { 3246.57f, 551.263f, 58.6164f, 0.0f },
    // Shadron
    { 3363.92f, 534.703f, 97.2683f, 0.0f },
};

const Position AcolyteofVesperonSP[2] =
{
    // Sartharion
    { 3246.57f, 551.263f, 58.6164f, 0.0f },
    // Vesperon
    { 3145.68f, 520.71f, 89.7f, 0.0f },
};

const Position TwilightEggsSP[] =
{
    { 3219.28f, 669.121f, 88.5549f, 0.0f },
    { 3221.55f, 682.852f, 90.5361f, 0.0f },
    { 3239.77f, 685.94f,  90.3168f, 0.0f },
    { 3250.33f, 669.749f, 88.7637f, 0.0f },
    { 3246.6f,  642.365f, 84.8752f, 0.0f },
    { 3233.68f, 653.117f, 85.7051f, 0.0f },
};

const Position SartharionTwilightEggsSP[] =
{
    { 3252.73f, 515.762f, 58.5501f, 0.0f },
    { 3256.56f, 521.119f, 58.6061f, 0.0f },
    { 3255.63f, 527.513f, 58.7568f, 0.0f },
    { 3264.90f, 525.865f, 58.6436f, 0.0f },
    { 3264.26f, 516.364f, 58.8011f, 0.0f },
    { 3257.54f, 502.285f, 58.2077f, 0.0f },
};

const Position FlameSP[5]=
{
    // Right wave
    { 3200.00f, 573.211f, 57.1551f, 0.f },
    { 3200.00f, 532.211f, 57.1551f, 0.f },
    { 3200.00f, 491.211f, 57.1551f, 0.f },
    // Left wave
    { 3289.28f, 511.711f, 57.1551f, 0.f },
    { 3289.28f, 552.711f, 57.1551f, 0.f },
};

const float FlameMovePos[5][3] =
{
    // Right wave
    { 3289.28f, 573.211f, 57.1551f },
    { 3289.28f, 532.211f, 57.1551f },
    { 3289.28f, 491.211f, 57.1551f },
    // Left wave
    { 3200.00f, 511.711f, 57.1551f },
    { 3200.00f, 552.711f, 57.1551f },
};

const Position DrakeSP[3] =
{
    // Tenebron
    { 3239.070068f, 657.234985f, 86.877502f, 4.74729f },
    // Shadron
    { 3363.060059f, 525.280029f, 98.362000f, 4.76475f },
    // Vesperon
    { 3145.679932f, 520.710022f, 89.699997f, 4.64258f },
};

const float DrakeLandingPos[3][3] =
{
    // Tenebron
    { 3249.739f, 566.9496f, 59.56577f },
    // Shadron
    { 3230.501f, 533.0398f, 59.59578f },
    // Vesperon
    { 3263.620f, 532.5680f, 59.67280f },
};

const GOPosition PortalSP[4] =
{
    // Tenebron
    { 3211.47f, 662.216f, 88.678f, 0.050f, 0.f, 0.f, 0.024842f, 0.999691f },
    // Shadron
    { 3369.35f, 551.057f, 96.517f, 4.490f, 0.f, 0.f, 0.781329f, -0.62412f },
    // Vesperon
    { 3135.89f, 508.316f, 88.953f, 1.533f, 0.f, 0.f, 0.693506f, 0.720450f },
    // Sartharion
    { 3240.12f, 520.535f, 58.894f, 5.026f, 0.f, 0.f, -0.58778f, 0.809017f },
};

const Position FireCycloneSP[5] =
{
    { 3200.969971f, 480.928986f, 57.083302f, 5.86197f },
    { 3235.280029f, 591.179993f, 57.083302f, 0.59037f },
    { 3281.570068f, 507.984009f, 57.083302f, 5.54346f },
    { 3210.110107f, 531.956970f, 57.083302f, 3.76777f },
    { 3286.419922f, 585.010010f, 57.083302f, 4.10307f },
};

const float RoomCoords[8][2] =
{
    { 3219.35f, 563.605f },
    { 3217.66f, 483.555f },
    { 3232.26f, 484.143f },
    { 3266.59f, 499.333f },
    { 3277.13f, 525.231f },
    { 3276.69f, 565.979f },
    { 3267.58f, 573.051f },
    { 3230.09f, 576.749f },
};

class boss_sartharion : public CreatureScript
{
    public:
        boss_sartharion() : CreatureScript("boss_sartharion") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetObsidianSanctumAI<creature_script_impl>(creature);
        }

    public:
        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, DATA_SARTHARION)
                , cyclons(creature)
            { }

        public:
            void AddLavaStrikeTarget(ObjectGuid targetGUID)
            {
                lavaStrikeTargets.push_back(targetGUID);
            }

            bool IsLavaStrikeTarget(ObjectGuid targetGUID)
            {
                auto itr = std::find(lavaStrikeTargets.begin(), lavaStrikeTargets.end(), targetGUID);
                return itr != lavaStrikeTargets.end();
            }

        private:
            enum
            {
                EVENT_RESET_ANTISPAM            = 1,
                EVENT_FLAME_TSUNAMI             = 2,
                EVENT_FLAME_BREATH              = 3,
                EVENT_TAIL_SWEEP                = 4,
                EVENT_CLEAVE_ATTACK             = 5,
                EVENT_LAVA_STRIKE               = 6,
                EVENT_CALL_TENEBRON             = 7,
                EVENT_CALL_SHADRON              = 8,
                EVENT_CALL_VESPERON             = 9,

                SAY_SARTHARION_AGGRO            = 0,
                SAY_SARTHARION_BERSERK          = 1,
                SAY_SARTHARION_BREATH           = 2,
                SAY_SARTHARION_CALL_SHADRON     = 3,
                SAY_SARTHARION_CALL_TENEBRON    = 4,
                SAY_SARTHARION_CALL_VESPERON    = 5,
                SAY_SARTHARION_DEATH            = 6,
                SAY_SARTHARION_SLAY             = 8,
                WHISPER_LAVA_CHURN              = 9,
                SAY_LAVA_CHURN                  = 10,

                SPELL_BERSERK                   = 61632,    // Increases the caster's attack speed by 150% and all damage it deals by 500% for 5 min.
                SPELL_CLEAVE                    = 56909,    // Inflicts 35% weapon damage to an enemy and its nearest allies, affecting up to 10 targets.
                SPELL_FLAME_BREATH              = 56908,    // Inflicts 8750 to 11250 Fire damage to enemies in a cone in front of the caster.
                SPELL_TAIL_LASH                 = 56910,    // A sweeping tail strike hits all enemies behind the caster, inflicting 3063 to 3937 damage and stunning them for 2 sec.
                SPELL_WILL_OF_SARTHARION        = 61254,    // Sartharion's presence bolsters the resolve of the Twilight Drakes, increasing their total health by 25%. This effect also increases Sartharion's health by 25%.
                SPELL_LAVA_STRIKE               = 57598,
                SPELL_PYROBUFFET                = 56916,    // currently used for hard enrage after 15 minutes
                SPELL_PYROBUFFET_RANGE          = 58907,    // possibly used when player get too far away from dummy creatures (2x Creature entry 30494)
                SPELL_TWILIGHT_SHIFT_ENTER      = 57620,    // enter phase. Player get this when click GO
                SPELL_TWILIGHT_SHIFT            = 57874,    // Twilight Shift Aura

                NPC_FIRE_CYCLONE                = 30648,
                NPC_FLAME_TSUNAMI               = 30616,

                GO_TWILIGHT_PORTAL              = 193988,
                GO_NORMAL_PORTAL                = 193989,
            };

            GuidList lavaStrikeTargets;
            SummonList cyclons;
            ObjectGuid normalPortalGUID;
            ObjectGuid twilightPortalGUID;
            ObjectGuid drakeGUID[3];
            uint8 portalMask;
            bool slayAntiSpam;
            bool berserk;

            void InitializeAI() override
            {
                me->SetPhaseMask(5, true);
                Reset();
            }

            void Reset() override
            {
                _Reset();
                me->ResetLootMode();
                slayAntiSpam = false;
                berserk = false;
                portalMask = 0;
                DespawnGO(twilightPortalGUID);
                DespawnGO(normalPortalGUID);
                cyclons.DespawnAll();
                lavaStrikeTargets.clear();

                for (uint8 i = 0; i < 5; ++i)
                    if (Creature* cyclone = me->SummonCreature(NPC_FIRE_CYCLONE, FireCycloneSP[i]))
                        cyclons.Summon(cyclone);

                static const uint32 DrakeEntry[3] =
                {
                    NPC_TENEBRON,
                    NPC_SHADRON,
                    NPC_VESPERON,
                };

                for (uint8 i = DATA_TENEBRON; i <= DATA_VESPERON; ++i)
                {
                    if (instance->GetBossState(i) == DONE)
                        continue;

                    DespawnCreature(drakeGUID[i]);

                    if (Creature* drake = me->SummonCreature(DrakeEntry[i], DrakeSP[i]))
                    {
                        drakeGUID[i] = drake->GetGUID();
                        drake->SetPhaseMask(5, true);
                        float x, y, z, o;
                        DrakeSP[i].GetPosition(x, y, z, o);
                        drake->SetHomePosition(x, y, z + 2.f, o);
                    }
                }

                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            ObjectGuid GetGUID(int32 type) const override
            {
                if (type >= DATA_TENEBRON && type <= DATA_VESPERON)
                    return drakeGUID[type];

                return ObjectGuid::Empty;
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case TYPE_DRAKE_OPENED_PORTAL:
                        {
                            uint8 portalPhase = uint8(1 << (data + 1));
                            portalMask |= portalPhase;

                            if (twilightPortalGUID.IsEmpty())
                            {
                                if (GameObject* go = me->GetMap()->SummonGameObject(GO_TWILIGHT_PORTAL, PortalSP[DATA_SARTHARION]))
                                    twilightPortalGUID = go->GetGUID();

                                if (GameObject* go = me->GetMap()->SummonGameObject(GO_NORMAL_PORTAL, PortalSP[DATA_SARTHARION]))
                                {
                                    normalPortalGUID = go->GetGUID();
                                    go->SetPhaseMask(16, true);
                                }
                            }
                        }
                        break;
                    case TYPE_DRAKE_CLOSED_PORTAL:
                        {
                            uint8 portalPhase = uint8(1 << (data + 1));
                            portalMask &= ~portalPhase;

                            if (!portalMask)
                            {
                                DespawnGO(twilightPortalGUID);
                                DespawnGO(normalPortalGUID);
                                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_SHIFT_ENTER);
                                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_SHIFT);
                            }
                        }
                        break;
                }
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == TYPE_TWILIGHT_ACHIEVEMENTS)
                {
                    uint8 drakeCount = 0;

                    for (uint8 i = DATA_TENEBRON; i <= DATA_VESPERON; ++i)
                    {
                        if (instance->GetBossState(i) == DONE)
                            continue;

                        ++drakeCount;
                    }

                    return drakeCount;
                }

                return 0;
            }

            void JustSummoned(Creature* summoned) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_FIRE_CYCLONE:
                    case NPC_TENEBRON:
                    case NPC_SHADRON:
                    case NPC_VESPERON:
                        return;
                }

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void CallDrake(uint8 drakeId)
            {
                if (instance->GetBossState(drakeId) != DONE)
                {
                    if (Creature* drake = ObjectAccessor::GetCreature(*me, drakeGUID[drakeId]))
                        if (drake->IsAIEnabled())
                            drake->AI()->DoAction(ACTION_SARTHARION_CALL);

                    static const uint8 callDrakeTextId[3] =
                    {
                        SAY_SARTHARION_CALL_TENEBRON,
                        SAY_SARTHARION_CALL_SHADRON,
                        SAY_SARTHARION_CALL_VESPERON,
                    };

                    Talk(callDrakeTextId[drakeId]);
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_SARTHARION_AGGRO);
                DoCast(me, SPELL_PYROBUFFET, true);

                bool drakesAlive = false;

                for (uint8 i = DATA_TENEBRON; i <= DATA_VESPERON; ++i)
                {
                    if (instance->GetBossState(i) == DONE)
                        continue;

                    drakesAlive = true;

                    if (me->HasLootMode(LOOT_MODE_HARD_MODE_2))
                        me->AddLootMode(LOOT_MODE_HARD_MODE_3);
                    else if (me->HasLootMode(LOOT_MODE_HARD_MODE_1))
                        me->AddLootMode(LOOT_MODE_HARD_MODE_2);
                    else
                        me->AddLootMode(LOOT_MODE_HARD_MODE_1);

                    if (Creature* drake = ObjectAccessor::GetCreature(*me, drakeGUID[i]))
                        if (drake->IsAIEnabled())
                            drake->AI()->DoAction(ACTION_SARTHARION_ENGAGED);
                }

                if (drakesAlive)
                    DoCast(me, SPELL_WILL_OF_SARTHARION);

                me->CallForHelp(150.f);
                events.ScheduleEvent(EVENT_LAVA_STRIKE, 5000);
                events.ScheduleEvent(EVENT_CLEAVE_ATTACK, 7000);
                events.ScheduleEvent(EVENT_FLAME_BREATH, 20000);
                events.ScheduleEvent(EVENT_TAIL_SWEEP, 20000);
                events.ScheduleEvent(EVENT_FLAME_TSUNAMI, 30000);
                events.ScheduleEvent(EVENT_CALL_TENEBRON, 30000);
                events.ScheduleEvent(EVENT_CALL_SHADRON, 75000);
                events.ScheduleEvent(EVENT_CALL_VESPERON, 120000);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_SARTHARION_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_SARTHARION_DEATH);
                cyclons.DespawnAll();
                lavaStrikeTargets.clear();

                if (Player* player = instance->GetValidLootRecipient())
                {
                    for (uint8 i = DATA_TENEBRON; i <= DATA_VESPERON; ++i)
                    {
                        if (instance->GetBossState(i) == DONE)
                            continue;

                        if (Creature* drake = ObjectAccessor::GetCreature(*me, drakeGUID[i]))
                        {
                            player->RewardPlayerAndGroupAtKill(drake, false);
                            drake->DespawnOrUnsummon(30000);
                            drakeGUID[i].Clear();
                        }

                        instance->SetBossState(i, DONE);
                    }
                }

                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (!berserk && !HealthAbovePct(35))
                {
                    berserk = true;

                    for (uint8 i = DATA_TENEBRON; i <= DATA_VESPERON; ++i)
                    {
                        if (instance->GetBossState(i) == DONE)
                            continue;

                        if (Creature* drake = ObjectAccessor::GetCreature(*me, drakeGUID[i]))
                        {
                            if (drake->IsAlive())
                            {
                                Talk(SAY_SARTHARION_BERSERK);
                                DoCast(SPELL_BERSERK);
                                break;
                            }
                        }
                    }
                }

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FLAME_TSUNAMI:
                            {
                                Talk(WHISPER_LAVA_CHURN);
                                Talk(SAY_LAVA_CHURN);

                                if (urand(0, 1))
                                {
                                    for (uint8 i = 0; i < 3; ++i)
                                    {
                                        if (Creature* flame = me->SummonCreature(NPC_FLAME_TSUNAMI, FlameSP[i]))
                                        {
                                            flame->GetMotionMaster()->MoveSplinePoint(FlameMovePos[i][0], FlameMovePos[i][1], FlameMovePos[i][2], 5.f, true, true);
                                            flame->DespawnOrUnsummon(flame->GetSplineDuration());
                                        }
                                    }
                                }
                                else
                                {
                                    for (uint8 i = 3; i < 5; ++i)
                                    {
                                        if (Creature* flame = me->SummonCreature(NPC_FLAME_TSUNAMI, FlameSP[i]))
                                        {
                                            flame->GetMotionMaster()->MoveSplinePoint(FlameMovePos[i][0], FlameMovePos[i][1], FlameMovePos[i][2], 5.f, true, true);
                                            flame->DespawnOrUnsummon(flame->GetSplineDuration());
                                        }
                                    }
                                }

                                events.ScheduleEvent(EVENT_FLAME_TSUNAMI, 30000);
                            }
                            break;
                        case EVENT_FLAME_BREATH:
                            Talk(SAY_SARTHARION_BREATH);
                            DoCastVictim(SPELL_FLAME_BREATH);
                            events.ScheduleEvent(EVENT_FLAME_BREATH, urand(25000, 35000));
                            break;
                        case EVENT_TAIL_SWEEP:
                            DoCastVictim(SPELL_TAIL_LASH);
                            events.ScheduleEvent(EVENT_TAIL_SWEEP, urand(15000, 20000));
                            break;
                        case EVENT_CLEAVE_ATTACK:
                            DoCastVictim(SPELL_CLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE_ATTACK, urand(7000, 10000));
                            break;
                        case EVENT_LAVA_STRIKE:
                            {
                                if (HealthAbovePct(35))
                                {
                                    if (!cyclons.empty())
                                        if (auto guid = Trinity::Containers::SelectRandomContainerElement(cyclons))
                                            if (Creature* cyclon = ObjectAccessor::GetCreature(*me, guid))
                                                cyclon->CastSpell(cyclon, 58964, false, NULL, NULL, me->GetGUID());

                                    events.ScheduleEvent(EVENT_LAVA_STRIKE, 15000);
                                }
                                else
                                {
                                    for (auto guid : cyclons)
                                        if (Creature* cyclon = ObjectAccessor::GetCreature(*me, guid))
                                            cyclon->CastSpell(cyclon, SPELL_LAVA_STRIKE, false, NULL, NULL, me->GetGUID());

                                    events.ScheduleEvent(EVENT_LAVA_STRIKE, 10000);
                                }
                            }
                            break;
                        case EVENT_CALL_TENEBRON:
                            CallDrake(DATA_TENEBRON);
                            break;
                        case EVENT_CALL_SHADRON:
                            CallDrake(DATA_SHADRON);
                            break;
                        case EVENT_CALL_VESPERON:
                            CallDrake(DATA_VESPERON);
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

struct SartharionDrakeAI : public BossAI
{
    SartharionDrakeAI(Creature* creature, uint32 drakeId) : BossAI(creature, drakeId) { }

    enum
    {
        EVENT_SHADOW_FISSURE                = 1,
        EVENT_SHADOW_BREATH                 = 2,
        EVENT_OPEN_PORTAL                   = 3,
        EVENT_SAY_PORTAL_SPECIAL            = 4,
        EVENT_RESET_ANTISPAM                = 5,

        ACTION_FLY_UP                       = -101,
        ACTION_FLY_AROUND                   = -102,
        ACTION_START_FIGHT                  = -103,

        SPELL_TWILIGHT_REVENGE              = 60639,
        SPELL_SHADOW_BREATH                 = 57570,    // Inflicts 6938 to 8062 Fire damage to enemies in a cone in front of the caster.
        SPELL_SHADOW_FISSURE                = 57579,    // Deals 6188 to 8812 Shadow damage to any enemy within the Shadow fissure after 5 sec.

        SPELL_TWILIGHT_SHIFT_ENTER          = 57620,    // enter phase. Player get this when click GO
        SPELL_TWILIGHT_SHIFT                = 57874,    // Twilight Shift Aura
        SPELL_TWILIGHT_SHIFT_REMOVAL        = 61187,    // leave phase
        SPELL_TWILIGHT_SHIFT_REMOVAL_ALL    = 61190,    // leave phase (probably version to make all leave)

        GO_TWILIGHT_PORTAL                  = 193988,
        GO_NORMAL_PORTAL                    = 193989,

        SAY_AGGRO                           = 0,
        SAY_SLAY                            = 1,
        SAY_DEATH                           = 2,
        SAY_BREATH                          = 3,
        SAY_RESPOND                         = 4,
        SAY_SPECIAL                         = 5,
        WHISPER_PORTAL_OPENED               = 6,
        WHISPER_PORTAL_SPECIAL              = 7,
    };

    ObjectGuid normalPortalGUID;
    ObjectGuid twilightPortalGUID;
    bool slayAntiSpam;
    bool fightAlone;

    void InitializeAI()
    {
        ASSERT(instance);
        ASSERT(me->IsSummon());
        Reset();
    }

    void Reset() override
    {
        _Reset();
        fightAlone = true;
        slayAntiSpam = false;
        DespawnGO(twilightPortalGUID);
        DespawnGO(normalPortalGUID);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_SHIFT_ENTER);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_SHIFT);
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetDisableGravity(false);
        me->SetHover(true);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    virtual void OpenPortal() = 0;

    void ClosePortal(Creature* portalKeeper)
    {
        if (fightAlone)
        {
            DespawnGO(normalPortalGUID);
            DespawnGO(twilightPortalGUID);
            portalKeeper->CastSpell((Unit*)NULL, SPELL_TWILIGHT_SHIFT_REMOVAL_ALL, true);
        }
        else if (Unit* summoner = me->ToTempSummon()->GetSummoner())
            if (summoner->IsAIEnabled())
                summoner->GetAI()->SetData(TYPE_DRAKE_CLOSED_PORTAL, DATA_VESPERON);
    }

    void DoAction(int32 action)
    {
        switch (action)
        {
            case ACTION_SARTHARION_ENGAGED:
                {
                    fightAlone = false;
                    slayAntiSpam = false;
                    events.Reset();
                    summons.DespawnAll();
                    DespawnGO(twilightPortalGUID);
                    DespawnGO(normalPortalGUID);
                    instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_SHIFT_ENTER);
                    instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_SHIFT);
                    me->CastSpell(me, 43978, false);
                    me->SetReactState(REACT_PASSIVE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                    if (me->IsInCombat())
                        AttackStop();
                    else
                        me->SetInCombatWithZone();

                    me->SetHover(false);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FLY_UP), me->m_Events.CalculateTime(500));
                }
                break;
            case ACTION_FLY_UP:
                {
                    me->SetDisableGravity(true);
                    me->SendMovementUpdate();
                    me->SetUInt32Value(UNIT_FIELD_BYTES_1, 50331648);

                    float x, y, z;
                    me->GetPosition(x, y, z);
                    me->Relocate(x, y, z + 3.f);

                    me->GetMotionMaster()->MoveTakeoff(0, x, y, z + 5.f);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FLY_AROUND), me->m_Events.CalculateTime(me->GetSplineDuration()));
                }
                break;
            case ACTION_FLY_AROUND:
                me->GetMotionMaster()->MoveSplinePath(1, true, false, 15.f, true, true, true);
                break;
            case ACTION_SARTHARION_CALL:
                me->StopMoving();
                me->GetMotionMaster()->MoveLand(0, DrakeLandingPos[GetBossId()][0], DrakeLandingPos[GetBossId()][1], DrakeLandingPos[GetBossId()][2], 15.f);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_FIGHT), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                break;
            case ACTION_START_FIGHT:
                Talk(SAY_RESPOND);
                me->SetDisableGravity(false);
                me->SetReactState(REACT_AGGRESSIVE);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                events.ScheduleEvent(EVENT_SHADOW_FISSURE, 5000);
                events.ScheduleEvent(EVENT_SHADOW_BREATH, 20000);
                events.ScheduleEvent(EVENT_OPEN_PORTAL, urand(15000, 20000));
                break;
        }
    }

    void OnDespawn() override
    {
        DespawnGO(twilightPortalGUID);
        DespawnGO(normalPortalGUID);
        summons.DespawnAll();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void EnterCombat(Unit* who) override
    {
        if (fightAlone)
        {
            _EnterCombat();
            Talk(SAY_AGGRO);
            events.ScheduleEvent(EVENT_SHADOW_FISSURE, 5000);
            events.ScheduleEvent(EVENT_SHADOW_BREATH, 20000);
            events.ScheduleEvent(EVENT_OPEN_PORTAL, urand(15000, 20000));
        }

        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 2);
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

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
    {
        if (!fightAlone && me->GetHealth() <= damage)
        {
            me->SetLootRecipient(NULL);
            me->SetPlayerDamageReq(me->GetMaxHealth() * 2);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        DespawnGO(twilightPortalGUID);
        DespawnGO(normalPortalGUID);

        if (!fightAlone)
        {
            events.Reset();
            summons.DespawnAll();
            instance->SetBossState(GetBossId(), NOT_STARTED);

            if (Unit* summoner = me->ToTempSummon()->GetSummoner())
            {
                DoCast(summoner, SPELL_TWILIGHT_REVENGE, true);

                if (summoner->IsAIEnabled())
                    summoner->GetAI()->SetData(TYPE_DRAKE_CLOSED_PORTAL, GetBossId());
            }
        }
        else
        {
            _JustDied();
            me->DespawnOrUnsummon(60000);
            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_SHIFT_ENTER);
            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_SHIFT);
        }

        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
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
                case EVENT_OPEN_PORTAL:
                    {
                        OpenPortal();

                        if (fightAlone)
                        {
                            if (twilightPortalGUID.IsEmpty())
                            {
                                if (GameObject* go = me->GetMap()->SummonGameObject(GO_TWILIGHT_PORTAL, PortalSP[GetBossId()]))
                                    twilightPortalGUID = go->GetGUID();

                                if (GameObject* go = me->GetMap()->SummonGameObject(GO_NORMAL_PORTAL, PortalSP[GetBossId()]))
                                {
                                    normalPortalGUID = go->GetGUID();
                                    go->SetPhaseMask(20, true);
                                }
                            }
                        }
                        else if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            if (summoner->IsAIEnabled())
                                summoner->GetAI()->SetData(TYPE_DRAKE_OPENED_PORTAL, GetBossId());

                        Talk(WHISPER_PORTAL_OPENED);
                        events.ScheduleEvent(EVENT_SAY_PORTAL_SPECIAL, 2500);
                        events.ScheduleEvent(EVENT_OPEN_PORTAL, 30000);
                    }
                    break;
                case EVENT_SAY_PORTAL_SPECIAL:
                    Talk(WHISPER_PORTAL_SPECIAL);
                    break;
                case EVENT_SHADOW_FISSURE:
                    {
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                            me->CastSpell(target, SPELL_SHADOW_FISSURE, false);

                        events.ScheduleEvent(eventId, urand(15000, 20000));
                    }
                    break;
                case EVENT_SHADOW_BREATH:
                    Talk(SAY_BREATH);
                    me->CastSpell(me->GetVictim(), SPELL_SHADOW_BREATH, false);
                    events.ScheduleEvent(eventId, urand(20000, 25000));
                    break;
                case EVENT_RESET_ANTISPAM:
                    slayAntiSpam = false;
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }
};

class boss_vesperon : public CreatureScript
{
    public:
        boss_vesperon() : CreatureScript("boss_vesperon") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetObsidianSanctumAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public SartharionDrakeAI
        {
            creature_script_impl(Creature* creature) : SartharionDrakeAI(creature, DATA_VESPERON) { }

            enum
            {
                SPELL_POWER_OF_VESPERON                     = 61251, // Vesperon's presence decreases the maximum health of all enemies by 25%.
                SPELL_TWILIGHT_TORMENT                      = 57948, // (Shadow only) trigger 57935 then 57988
                SPELL_TWILIGHT_TORMENT_SARTHARION           = 58853, // (Fire and Shadow) trigger 58835 then 57988
                SPELL_TWILIGHT_TORMENT_DAMAGE               = 57935,
                SPELL_TWILIGHT_TORMENT_DAMAGE_SARTHARION    = 58835,
            };

            void Reset() override
            {
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_TORMENT_DAMAGE_SARTHARION);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_TORMENT_SARTHARION);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_TORMENT_DAMAGE);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_TORMENT);
                SartharionDrakeAI::Reset();
            }

            void OpenPortal()
            {
                if (Creature* acolyte = me->SummonCreature(NPC_ACOLYTE_OF_VESPERON, AcolyteofVesperonSP[uint8(fightAlone)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                    acolyte->SetPhaseMask(20, true);
            }

            void DoAction(int32 action)
            {
                SartharionDrakeAI::DoAction(action);

                switch (action)
                {
                    case ACTION_SARTHARION_ENGAGED:
                        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_TORMENT_DAMAGE_SARTHARION);
                        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_TORMENT_DAMAGE);
                        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_TORMENT);
                        me->CastSpell(me, SPELL_POWER_OF_VESPERON, false);
                        break;
                    case ACTION_PLAYER_EXIT_PORTAL:
                        {
                            for (auto guid : summons)
                                me->CastSpell((Unit*)NULL, fightAlone ? SPELL_TWILIGHT_TORMENT : SPELL_TWILIGHT_TORMENT_SARTHARION, true);
                        }
                        break;
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);

                if (summoned->GetEntry() == NPC_ACOLYTE_OF_VESPERON)
                    me->CastSpell((Unit*)NULL, fightAlone ? SPELL_TWILIGHT_TORMENT : SPELL_TWILIGHT_TORMENT_SARTHARION, true);
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == TYPE_TORNMENT_AMOUNT)
                {
                    uint32 acolyteCount = 0;

                    for (auto guid : summons)
                        if (guid.GetEntry() == NPC_ACOLYTE_OF_VESPERON)
                            ++acolyteCount;

                    return acolyteCount;
                }

                return 0;
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*who*/) override
            {
                summons.Despawn(summoned);

                if (summoned->GetEntry() == NPC_ACOLYTE_OF_VESPERON)
                {
                    bool canClosePortal = true;

                    for (auto guid : summons)
                        if (guid.GetEntry() == NPC_ACOLYTE_OF_VESPERON)
                            canClosePortal = false;

                    if (canClosePortal)
                    {
                        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_TORMENT_DAMAGE_SARTHARION);
                        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_TORMENT_SARTHARION);
                        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_TORMENT_DAMAGE);
                        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_TORMENT);
                        ClosePortal(summoned);
                    }
                    else
                    {
                        Map::PlayerList const &players = me->GetMap()->GetPlayers();

                        for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                        {
                            if (Player* player = itr->GetSource())
                            {
                                player->RemoveAuraFromStack(SPELL_TWILIGHT_TORMENT_DAMAGE);
                                player->RemoveAuraFromStack(SPELL_TWILIGHT_TORMENT_DAMAGE_SARTHARION);
                            }
                        }
                    }
                }
            }

            void JustDied(Unit* killer) override
            {
                if (fightAlone)
                {
                    instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_TORMENT_DAMAGE_SARTHARION);
                    instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_TORMENT_SARTHARION);
                    instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_TORMENT_DAMAGE);
                    instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_TORMENT);
                }

                SartharionDrakeAI::JustDied(killer);
            }
        };
};

class boss_shadron : public CreatureScript
{
    public:
        boss_shadron() : CreatureScript("boss_shadron") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetObsidianSanctumAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public SartharionDrakeAI
        {
            creature_script_impl(Creature* creature) : SartharionDrakeAI(creature, DATA_SHADRON) { }

            enum
            {
                SPELL_POWER_OF_SHADRON      = 58105,    // Shadron's presence increases Fire damage taken by all enemies by 100%.
                SPELL_GIFT_OF_TWILIGTH_SHA  = 57835,
                SPELL_GIFT_OF_TWILIGTH_SAR  = 58766,
            };

            void OpenPortal()
            {
                if (Creature* acolyte = me->SummonCreature(NPC_ACOLYTE_OF_SHADRON, AcolyteofShadronSP[uint8(fightAlone)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                {
                    acolyte->SetPhaseMask(20, true);
                    acolyte->m_Events.AddEvent(new DelayEventCastSpell(acolyte, fightAlone ? SPELL_GIFT_OF_TWILIGTH_SHA : SPELL_GIFT_OF_TWILIGTH_SAR, me->GetGUID(), ObjectGuid::Empty, true), acolyte->m_Events.CalculateTime(50));
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_SARTHARION_ENGAGED)
                {
                    me->RemoveAura(SPELL_GIFT_OF_TWILIGTH_SHA);
                    me->CastSpell(me, SPELL_POWER_OF_SHADRON, false);
                }

                SartharionDrakeAI::DoAction(action);
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*who*/) override
            {
                summons.Despawn(summoned);

                if (summoned->GetEntry() == NPC_ACOLYTE_OF_SHADRON)
                {
                    bool canClosePortal = true;

                    for (auto guid : summons)
                        if (guid.GetEntry() == NPC_ACOLYTE_OF_SHADRON)
                            canClosePortal = false;

                    if (canClosePortal)
                    {
                        ClosePortal(summoned);

                        if (fightAlone)
                            me->RemoveAura(SPELL_GIFT_OF_TWILIGTH_SHA);
                        else if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            summoner->RemoveAura(SPELL_GIFT_OF_TWILIGTH_SAR);
                    }
                }
            }

            void JustDied(Unit* killer) override
            {
                if (!fightAlone)
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        summoner->RemoveAura(SPELL_GIFT_OF_TWILIGTH_SAR);

                SartharionDrakeAI::JustDied(killer);
            }
        };
};

class boss_tenebron : public CreatureScript
{
    public:
        boss_tenebron() : CreatureScript("boss_tenebron") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetObsidianSanctumAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public SartharionDrakeAI
        {
            creature_script_impl(Creature* creature) : SartharionDrakeAI(creature, DATA_TENEBRON) { }

            enum
            {
                SPELL_POWER_OF_TENEBRON     = 61248, // Tenebron's presence increases Shadow damage taken by all enemies by 100%.

                NPC_TWILIGHT_EGG            = 30882,
                NPC_SARTHARION_TWILIGHT_EGG = 31204,

                ACTION_CLOSE_PORTAL         = 1,
            };

            uint8 eggsCount;

            void Reset() override
            {
                eggsCount = 0;
                SartharionDrakeAI::Reset();
            }

            void OpenPortal()
            {
                Unit* summoner = fightAlone ? me : me->ToTempSummon()->GetSummoner();

                if (summoner)
                    for (uint32 i = 0; i < 6; ++i)
                        if (Creature* egg = me->SummonCreature(fightAlone ? NPC_TWILIGHT_EGG : NPC_SARTHARION_TWILIGHT_EGG,
                            fightAlone ? TwilightEggsSP[i] : SartharionTwilightEggsSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                            egg->SetPhaseMask(20, true);

                eggsCount = 6;
                me->CastSpell((Unit*)NULL, 58793, false);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CLOSE_PORTAL), me->m_Events.CalculateTime(18500), true, DEFAULT_BASIC_EVENT_ID);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_SARTHARION_ENGAGED:
                        eggsCount = 0;
                        me->CastSpell(me, SPELL_POWER_OF_TENEBRON, false);
                        me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_CLOSE_PORTAL:
                        {
                            eggsCount = 0;

                            if (!fightAlone)
                            {
                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    if (summoner->IsAIEnabled())
                                        summoner->GetAI()->SetData(TYPE_DRAKE_CLOSED_PORTAL, DATA_TENEBRON);
                            }
                            else
                            {
                                DespawnGO(twilightPortalGUID);
                                DespawnGO(normalPortalGUID);
                                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_SHIFT_ENTER);
                                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_SHIFT);
                            }
                        }
                        return;
                }

                SartharionDrakeAI::DoAction(action);
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*who*/) override
            {
                summons.Despawn(summoned);

                switch (summoned->GetEntry())
                {
                    case NPC_TWILIGHT_EGG:
                    case NPC_SARTHARION_TWILIGHT_EGG:
                        {
                            if (eggsCount)
                                --eggsCount;

                            if (!eggsCount)
                            {
                                ClosePortal(summoned);
                                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                            }
                        }
                        break;
                }
            }
        };
};

class npc_sartharion_acolyte : public CreatureScript
{
    public:
        npc_sartharion_acolyte() : CreatureScript("npc_sartharion_acolyte") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void Reset()
            {
                me->SetReactState(REACT_AGGRESSIVE);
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
                            if (me->CanSeeOrDetect(caster, true) && me->IsValidAttackTarget(caster) && caster->isInAccessiblePlaceFor(me))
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
                        if (((*i)->getThreat() > threat) && me->CanSeeOrDetect(currTarget, true) && me->IsValidAttackTarget(currTarget) && currTarget->isInAccessiblePlaceFor(me))
                        {
                            threat = (*i)->getThreat();
                            target = currTarget;
                        }
                    }
                }

                bool targetFound = target;

                if (!targetFound)
                {
                    auto const& offlineThreatlist = me->getThreatManager().getOfflineThreatList();

                    for (auto i = offlineThreatlist.begin(); i != offlineThreatlist.end(); ++i)
                    {
                        if (Unit* offlineTarget = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                        {
                            if (offlineTarget->IsInWorld() && offlineTarget->IsAlive() && offlineTarget->GetMap() == me->GetMap())
                            {
                                targetFound = true;
                                break;
                            }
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
                else if (threatlist.empty() && !targetFound)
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

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_sartharion_twilight_egg : public CreatureScript
{
    public:
        npc_sartharion_twilight_egg(const char* scriptName, uint32 summonSpellEntry)
            : CreatureScript(scriptName)
            , m_summonSpellEntry(summonSpellEntry)
        { }

    private:
        uint32 m_summonSpellEntry;

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetObsidianSanctumAI<creature_script_impl>(creature, m_summonSpellEntry);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature, uint32 summonSpellEntry)
                : ScriptedAI(creature)
                , m_summonSpellEntry(summonSpellEntry)
            { }

            enum
            {
                ACTION_SUMMON_WHELP = 1,
            };

            uint32 m_summonSpellEntry;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_WHELP), me->m_Events.CalculateTime(18000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_SUMMON_WHELP)
                {
                    me->CastSpell((Unit*)NULL, m_summonSpellEntry, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                    me->DespawnOrUnsummon();
                }
            }
        };
};

class npc_sartharion_twilight_whelp : public CreatureScript
{
    public:
        npc_sartharion_twilight_whelp() : CreatureScript("npc_sartharion_twilight_whelp") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetObsidianSanctumAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_FADE_ARMOR = 15,

                SPELL_FADE_ARMOR = 60708,
            };

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* who) override
            {
                events.ScheduleEvent(EVENT_FADE_ARMOR, 1000);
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

                if (events.ExecuteEvent() == EVENT_FADE_ARMOR)
                {
                    DoCastVictim(SPELL_FADE_ARMOR);
                    events.ScheduleEvent(EVENT_FADE_ARMOR, urand(5000, 10000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_sartharion_twilight_fissure : public CreatureScript
{
    public:
        npc_sartharion_twilight_fissure() : CreatureScript("npc_sartharion_twilight_fissure") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetObsidianSanctumAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_VOID_BLAST   = 1,

                SPELL_VOID_BLAST    = 57581,
            };

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                me->CastSpell(me, 46265, false);
                me->CastSpell(me, 69422, false);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_VOID_BLAST), me->m_Events.CalculateTime(5000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_VOID_BLAST)
                {
                    DoCastAOE(SPELL_VOID_BLAST);
                    me->RemoveAllAurasOnEvade();
                    me->DespawnOrUnsummon(2000);
                }
            }
        };
};

class npc_sartharion_fire_cyclone : public CreatureScript
{
    public:
        npc_sartharion_fire_cyclone() : CreatureScript("npc_sartharion_fire_cyclone") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_RANDOM_MOVEMENT   = 1,
            };

            void InitializeAI()
            {
                me->SetReactState(REACT_PASSIVE);
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RANDOM_MOVEMENT), me->m_Events.CalculateTime(urand(0, 2000)));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_RANDOM_MOVEMENT:
                        {
                            Position pos = me->GetHomePosition();
                            float x, y;
                            float dist = frand(5.f, 7.f);
                            float angle = frand(0, float(M_PI) * 2);

                            x = pos.GetPositionX() + dist * std::cos(angle);
                            y = pos.GetPositionY() + dist * std::sin(angle);

                            Movement::MoveSplineInit init(me);
                            init.MoveTo(x, y, me->GetPositionZ(), false);
                            init.SetOrientationFixed(true);
                            init.SetVelocity(2.f);
                            init.SetWalk(true);
                            init.SetFly();
                            init.Launch();

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RANDOM_MOVEMENT), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        }
                        break;
                }
            }

            void UpdateAI(uint32 diff) { }
        };
};

class go_sartharion_portal : public GameObjectScript
{
    public:
        go_sartharion_portal() : GameObjectScript("go_sartharion_portal") { }

    private:
        bool OnGossipHello(Player* player, GameObject* go)
        {
            if (GameObjectTemplate const* info = go->GetGOInfo())
                player->CastSpell(player, info->goober.spellId, false);

            return true;
        }
};

class achievement_twilight_assist : public AchievementCriteriaScript
{
    public:
        achievement_twilight_assist() : AchievementCriteriaScript("achievement_twilight_assist") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
        {
            return target && target->GetAI()->GetData(TYPE_TWILIGHT_ACHIEVEMENTS) >= 1;
        }
};

class achievement_twilight_duo : public AchievementCriteriaScript
{
    public:
        achievement_twilight_duo() : AchievementCriteriaScript("achievement_twilight_duo") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
        {
            return target && target->GetAI()->GetData(TYPE_TWILIGHT_ACHIEVEMENTS) >= 2;
        }
};

class achievement_twilight_zone : public AchievementCriteriaScript
{
    public:
        achievement_twilight_zone() : AchievementCriteriaScript("achievement_twilight_zone") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
        {
            return target && target->GetAI()->GetData(TYPE_TWILIGHT_ACHIEVEMENTS) == 3;
        }
};

typedef boss_sartharion::creature_script_impl SartharionAI;

class achievement_gonna_go_when_the_volcano_blows : public AchievementCriteriaScript
{
    public:
        achievement_gonna_go_when_the_volcano_blows() : AchievementCriteriaScript("achievement_gonna_go_when_the_volcano_blows") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* player, Unit* target) override
        {
            if (target->IsAIEnabled())
                if (SartharionAI* sartharionAI = dynamic_cast<SartharionAI*>(target->GetAI()))
                    return !sartharionAI->IsLavaStrikeTarget(player->GetGUID());

            return false;
        }
};

class spell_sartharion_lava_strike : public SpellScriptLoader
{
    public:
        spell_sartharion_lava_strike() : SpellScriptLoader("spell_sartharion_lava_strike") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();
                Unit* originalCaster = GetOriginalCaster();

                if (caster && target && originalCaster)
                    caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].CalcValue(), true, NULL, NULL, originalCaster->GetGUID());
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_sartharion_lava_strike_damage : public SpellScriptLoader
{
    public:
        spell_sartharion_lava_strike_damage() : SpellScriptLoader("spell_sartharion_lava_strike_damage") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl /*effIndex*/);

            void HandleScript(SpellEffIndex)
            {
                if (Unit* target = GetHitUnit())
                    if (InstanceScript* instance = target->GetInstanceScript())
                        if (Creature* sartharion = ObjectAccessor::GetCreature(*target, instance->GetGuidData(DATA_SARTHARION)))
                            if (sartharion->IsAIEnabled())
                                if (SartharionAI* sartharionAI = dynamic_cast<SartharionAI*>(sartharion->GetAI()))
                                {
                                    sartharionAI->AddLavaStrikeTarget(target->GetGUID());

                                    if (uint32 drakeCount = sartharion->AI()->GetData(TYPE_TWILIGHT_ACHIEVEMENTS))
                                        SetHitDamage(GetHitDamage() + (drakeCount * 750));
                                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_sartharion_lava_strike_summon_trigger : public SpellScriptLoader
{
    public:
        spell_sartharion_lava_strike_summon_trigger() : SpellScriptLoader("spell_sartharion_lava_strike_summon_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SAY_SARTHARION_SPECIAL = 7,
            };

            void HandleTriggerMissile(SpellEffIndex effIndex)
            {
                if (roll_chance_i(10))
                {
                    if (Unit* originalCaster = GetOriginalCaster())
                        if (Creature* sender = originalCaster->ToCreature())
                            sCreatureTextMgr->SendChat(sender, SAY_SARTHARION_SPECIAL);

                    return;
                }

                PreventHitDefaultEffect(effIndex);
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

class spell_sartharion_twilight_shift : public SpellScriptLoader
{
    public:
        spell_sartharion_twilight_shift() : SpellScriptLoader("spell_sartharion_twilight_shift") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_TWILIGHT_TORMENT                      = 57948, // (Shadow only) trigger 57935 then 57988
                SPELL_TWILIGHT_TORMENT_SARTHARION           = 58853, // (Fire and Shadow) trigger 58835 then 57988
                SPELL_TWILIGHT_TORMENT_DAMAGE               = 57935,
                SPELL_TWILIGHT_TORMENT_DAMAGE_SARTHARION    = 58835,
            };

            void HandleEffectApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                {
                    target->RemoveAurasDueToSpell(SPELL_TWILIGHT_TORMENT);
                    target->RemoveAurasDueToSpell(SPELL_TWILIGHT_TORMENT_DAMAGE);
                    target->RemoveAurasDueToSpell(SPELL_TWILIGHT_TORMENT_SARTHARION);
                    target->RemoveAurasDueToSpell(SPELL_TWILIGHT_TORMENT_DAMAGE_SARTHARION);
                }
            }

            void Register() override
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::HandleEffectApply, EFFECT_0, SPELL_AURA_PHASE, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_sartharion_twilight_shift_removal : public SpellScriptLoader
{
    public:
        spell_sartharion_twilight_shift_removal() : SpellScriptLoader("spell_sartharion_twilight_shift_removal") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_TWILIGHT_SHIFT_ENTER  = 57620,
                SPELL_TWILIGHT_SHIFT        = 57874,
            };

            void HandleEffectApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                {
                    target->RemoveAurasDueToSpell(SPELL_TWILIGHT_SHIFT_ENTER);
                    target->RemoveAurasDueToSpell(SPELL_TWILIGHT_SHIFT);

                    if (InstanceScript* instance = target->GetInstanceScript())
                        if (Creature* sartharion = ObjectAccessor::GetCreature(*target, instance->GetGuidData(DATA_SARTHARION)))
                            if (sartharion->IsAIEnabled())
                                if (Creature* vesperon = ObjectAccessor::GetCreature(*target, sartharion->AI()->GetGUID(DATA_VESPERON)))
                                    if (vesperon->IsAIEnabled())
                                        vesperon->AI()->DoAction(ACTION_PLAYER_EXIT_PORTAL);
                }
            }

            void Register() override
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::HandleEffectApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_sartharion_flame_tsunami : public SpellScriptLoader
{
    public:
        spell_sartharion_flame_tsunami() : SpellScriptLoader("spell_sartharion_flame_tsunami") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            class WaveFilter
            {
                public:
                    WaveFilter(Unit* caster)
                        : m_caster(caster)
                    { }

                    bool operator()(WorldObject* object)
                    {
                        float angle = m_caster->GetRelativeAngle(object);
                        float hypotenuse = m_caster->GetExactDist2d(object);
                        float cathetus = abs(hypotenuse * cos(angle));

                        return m_caster->isInFront(object) ? (cathetus > 3.5f) : (cathetus > 12.f);
                    }

                private:
                    Unit* m_caster;
            };

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    targets.remove_if(WaveFilter(caster));

                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets = sharedTargets;
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_2, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_sartharion_pyrobuffet : public SpellScriptLoader
{
    public:
        spell_sartharion_pyrobuffet() : SpellScriptLoader("spell_sartharion_pyrobuffet") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            WorldObjectList m_targets;

            class PyrobuffetCheck
            {
                public:
                    bool operator()(WorldObject* target) const
                    {
                        float x = target->GetPositionX();
                        float y = target->GetPositionY();

                        for (uint8 i = 0; i < 8; ++i)
                        {
                            uint8 j = i + 1;

                            if (j == 8)
                                j = 0;

                            float D = (x - RoomCoords[i][0]) * (RoomCoords[j][1] - RoomCoords[i][1]) - (y - RoomCoords[i][1]) * (RoomCoords[j][0] - RoomCoords[i][0]);

                            if (D >= 0)
                                return false;
                        }

                        return true;
                    }
            };

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                targets.remove_if(PyrobuffetCheck());

                if (targets.empty())
                {
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
                    return;
                }

                m_targets = targets;
            }

            void FillTargetsSubsequential(WorldObjectList& targets)
            {
                targets = m_targets;
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FillTargetsSubsequential, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FillTargetsSubsequential, EFFECT_2, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_sartharion_twilight_torment : public SpellScriptLoader
{
    public:
        spell_sartharion_twilight_torment() : SpellScriptLoader("spell_sartharion_twilight_torment") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            class AuraFilter
            {
                public:
                    AuraFilter(uint32 spellEntry, uint8 stackAmount)
                        : m_spellEntry(spellEntry)
                        , m_stackAmount(stackAmount)
                    { }

                    bool operator()(WorldObject* object)
                    {
                        if (Unit* target = object->ToUnit())
                            if (Aura* aura = target->GetAura(m_spellEntry))
                                return aura->GetStackAmount() >= m_stackAmount;

                        return false;
                    }

                private:
                    uint32 m_spellEntry;
                    uint8 m_stackAmount;
            };

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    if (caster->IsAIEnabled())
                        targets.remove_if(AuraFilter(GetSpellInfo()->Id, caster->GetAI()->GetData(TYPE_TORNMENT_AMOUNT)));

                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets.swap(sharedTargets);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_sartharion_twilight_torment_damage : public SpellScriptLoader
{
    public:
        spell_sartharion_twilight_torment_damage() : SpellScriptLoader("spell_sartharion_twilight_torment_damage") {}

    private:
        class spell_impl : public SpellScript
        {
            PrepareSpellScript(spell_impl);

            void HandleEffectHitTarget(SpellEffIndex)
            {
                Unit* caster = GetOriginalCaster();
                Unit* target = GetHitUnit();

                if (caster && target && caster->HasAura(61254))
                    SetHitDamage(GetHitDamage() + ((628 + rand() % 224) * (0.75f * (target->GetAuraCount(58853) > 1 ? target->GetAuraCount(58853) : 1))));
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_impl::HandleEffectHitTarget, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_impl();
        }
};

class spell_will_of_sartharion_filter : public SpellScriptLoader
{
    public:
        spell_will_of_sartharion_filter() : SpellScriptLoader("spell_will_of_sartharion_filter") { }
    
    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);
    
            void FilterTargets(WorldObjectList &unitList)
            {
                unitList.remove_if([](WorldObject* unit) -> bool {
                    if (Creature* creature = unit->ToCreature())
                    {
                        uint32 entry = creature->GetEntry();
                        if (entry == NPC_SARTHARION || entry == NPC_TENEBRON || entry == NPC_SHADRON || entry == NPC_VESPERON)
                            return false;
                    }

                    return true;
                });
            }
    
            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };
    
        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_sartharion()
{
    new boss_sartharion();
    new boss_vesperon();
    new boss_shadron();
    new boss_tenebron();
    new npc_sartharion_acolyte();
    new npc_sartharion_twilight_egg("npc_sartharion_twilight_egg", SPELL_SUMMON_TWILIGHT_WHELP);
    new npc_sartharion_twilight_egg("npc_sartharion_twilight_egg_sartharion", SPELL_SUMMON_SARTHARION_TWILIGHT_WHELP);
    new npc_sartharion_twilight_whelp();
    new npc_sartharion_twilight_fissure();
    new npc_sartharion_fire_cyclone();

    new go_sartharion_portal();

    new achievement_twilight_assist();
    new achievement_twilight_duo();
    new achievement_twilight_zone();
    new achievement_gonna_go_when_the_volcano_blows();

    new spell_sartharion_lava_strike();
    new spell_sartharion_lava_strike_damage();
    new spell_sartharion_lava_strike_summon_trigger();
    new spell_sartharion_twilight_shift();
    new spell_sartharion_twilight_shift_removal();
    new spell_sartharion_flame_tsunami();
    new spell_sartharion_pyrobuffet();
    new spell_sartharion_twilight_torment();
    new spell_sartharion_twilight_torment_damage();
    new spell_will_of_sartharion_filter();
}

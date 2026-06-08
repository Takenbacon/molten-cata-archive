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
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "ScriptedEscortAI.h"
#include "halls_of_stone.h"
#include "Player.h"

enum Texts
{
    SAY_KILL                            = 0,
    SAY_LOW_HEALTH                      = 1,
    SAY_DEATH                           = 2,
    SAY_PLAYER_DEATH                    = 3,
    SAY_ESCORT_START                    = 4,

    SAY_SPAWN_DWARF                     = 5,
    SAY_SPAWN_TROGG                     = 6,
    SAY_SPAWN_OOZE                      = 7,
    SAY_SPAWN_EARTHEN                   = 8,

    SAY_EVENT_INTRO_1                   = 9,
    SAY_EVENT_INTRO_2                   = 10,
    SAY_EVENT_A_1                       = 11,
    SAY_EVENT_A_3                       = 12,
    SAY_EVENT_B_1                       = 13,
    SAY_EVENT_B_3                       = 14,
    SAY_EVENT_C_1                       = 15,
    SAY_EVENT_C_3                       = 16,
    SAY_EVENT_D_1                       = 17,
    SAY_EVENT_D_3                       = 18,

    SAY_EVENT_END_01                    = 19,
    SAY_EVENT_END_02                    = 20,
    SAY_EVENT_END_04                    = 21,
    SAY_EVENT_END_06                    = 22,
    SAY_EVENT_END_08                    = 23,
    SAY_EVENT_END_10                    = 24,
    SAY_EVENT_END_12                    = 25,
    SAY_EVENT_END_14                    = 26,
    SAY_EVENT_END_16                    = 27,
    SAY_EVENT_END_18                    = 28,
    SAY_EVENT_END_20                    = 29,

    SAY_VICTORY_SJONNIR_1               = 30,
    SAY_VICTORY_SJONNIR_2               = 31,
    SAY_ENTRANCE_MEET                   = 32,

    SAY_EVENT_INTRO_3_ABED              = 0,
    SAY_EVENT_C_2_ABED                  = 1,
    SAY_EVENT_D_2_ABED                  = 2,
    SAY_EVENT_D_4_ABED                  = 3,
    SAY_EVENT_END_03_ABED               = 4,
    SAY_EVENT_END_05_ABED               = 5,
    SAY_EVENT_END_07_ABED               = 6,
    SAY_EVENT_END_21_ABED               = 7,

    SAY_EVENT_A_2_KADD                  = 0,
    SAY_EVENT_END_09_KADD               = 1,
    SAY_EVENT_END_11_KADD               = 2,
    SAY_EVENT_END_13_KADD               = 3,

    SAY_EVENT_B_2_MARN                  = 0,
    SAY_EVENT_END_15_MARN               = 1,
    SAY_EVENT_END_17_MARN               = 2,
    SAY_EVENT_END_19_MARN               = 3,

    TEXT_ID_START                       = 13100,
    TEXT_ID_PROGRESS                    = 13101
};

enum Creatures
{
    NPC_TRIBUNAL_OF_THE_AGES       = 28234,
    NPC_BRANN_BRONZEBEARD          = 28070,
    NPC_DARK_MATTER_TARGET         = 28237,
    NPC_SEARING_GAZE_TARGET        = 28265,
    NPC_DARK_RUNE_PROTECTOR        = 27983,
    NPC_DARK_RUNE_STORMCALLER      = 27984,
    NPC_IRON_GOLEM_CUSTODIAN       = 27985,
};

enum Spells
{
    SPELL_STEALTH                       = 58506,

    // Kadrak
    SPELL_GLARE_OF_THE_TRIBUNAL         = 50988,

    // Marnak
    SPELL_DARK_MATTER                   = 51012,

    // Abedneum
    SPELL_SEARING_GAZE                  = 51136,
    SPELL_SEARING_GAZE_H                = 59867,
    SPELL_SUMMON_SEARING_GAZE_TARGET    = 51146,

    SPELL_REWARD_ACHIEVEMENT            = 59046,

    SPELL_KILL_TRIBUNAL_ADD             = 51289,
};

enum Misc
{
    QUEST_HALLS_OF_STONE                = 13207,

    DATA_BRANN_SPARKLIN_NEWS            = 1

};

#define GOSSIP_ITEM_START               "Brann, it would be our honor!"
#define GOSSIP_ITEM_PROGRESS            "Let's move Brann, enough of the history lessons!"
#define GOSSIP_ITEM_LASTBOSS            "We're with you Brann! Open it!"

static Position SpawnLocations[]=
{
    {946.992f, 397.016f, 208.374f, 0.0f},
    {973.984f, 380.9946f, 205.994f, 0.0f},
};

class MoveToEvent : public BasicEvent
{
public:
    MoveToEvent(Creature* _creature) : creature(_creature), BasicEvent() { }

    bool Execute(uint64, uint32) override
    {
        creature->GetMotionMaster()->MoveSplinePoint(aBrannWp[1], 12.f, false, false, NULL, 0.0f, false, true);
        creature->m_Events.AddEvent(new DelayEventTalkTo(creature, SAY_SPAWN_DWARF, ObjectGuid::Empty, false), creature->m_Events.CalculateTime(creature->GetSplineDuration() + 1000), true, DEFAULT_BASIC_EVENT_ID);
        return true;
    }

private:
    Creature* creature;
};

class OpenDoorEvent : public BasicEvent
{
public:
    OpenDoorEvent(Creature* _creature) : creature(_creature), BasicEvent() { }

    bool Execute(uint64, uint32) override
    {
        creature->GetInstanceScript()->HandleGameObject(creature->GetInstanceScript()->GetGuidData(GO_SJONNIR_DOOR), true);
        return true;
    }

private:
    Creature* creature;
};

class UseStandingEvent : public BasicEvent
{
public:
    UseStandingEvent(Creature* _creature) : creature(_creature), BasicEvent() { }

    bool Execute(uint64, uint32) override
    {
        creature->HandleEmoteCommand(EMOTE_ONESHOT_USE_STANDING);
        return true;
    }

private:
    Creature* creature;
};

class npc_tribuna_controller : public CreatureScript
{
public:
    npc_tribuna_controller() : CreatureScript("npc_tribuna_controller") { }

    enum eEvents : uint32
    {
        EVENT_GLARE     = 1,
        EVENT_GAZE,
        EVENT_DARK_MATTER,
        EVENT_FINISH_FIGHT,
        EVENT_KILL_MYSELF,
        EVENT_TURN_SHIT_OFF
    };

    class npc_tribuna_controllerAI : public BossAI
    {
    public:
        npc_tribuna_controllerAI(Creature* creature) : BossAI(creature, DATA_TRIBUNAL_OF_AGES)
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
        }

        void AttackStart(Unit* pUnit) override { AttackStartNoMove(pUnit); }
        void Reset() override { }
        void EnterCombat(Unit*) override { }
        void EnterEvadeMode() override { }
        void JustDied(Unit*) override { }

        void DeactivateWipe()
        {
            DespawnCreatureContainer(m_lSummons);

            Deactivate();

            if (Creature* pKadrak = GetKaddrak())
                pKadrak->AI()->EnterEvadeMode();

            if (Creature* pAben = GetAbedneum())
                pAben->AI()->EnterEvadeMode();

            if (Creature* pMarnak = GetMarnak())
                pMarnak->AI()->EnterEvadeMode();

            BossAI::EnterEvadeMode();
        }

        void JustSummoned(Creature* pSummoned) override
        {
            m_lSummons.push_back(pSummoned->GetGUID());

            switch (pSummoned->GetEntry())
            {
            case NPC_SEARING_GAZE_TARGET:
                pSummoned->SetReactState(REACT_PASSIVE);
                pSummoned->SetDisplayId(11686);
                pSummoned->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_DISABLE_MOVE | UNIT_FLAG_NON_ATTACKABLE);
                pSummoned->CastSpell(pSummoned, IsHeroic() ? SPELL_SEARING_GAZE_H : SPELL_SEARING_GAZE, true);
                break;
            }
        }

        void ActivateHead(uint32 uiData)
        {
            switch (uiData)
            {
            case DATA_ABEDNEUM:
                events.ScheduleEvent(EVENT_GAZE, 5000);
                break;
            case DATA_MARNAK:
                events.ScheduleEvent(EVENT_DARK_MATTER, 5000);
                break;
            case DATA_KADDRAK:
                events.ScheduleEvent(EVENT_GLARE, 3000);
                break;
            default:
                break;
            }
        }

        void Deactivate()
        {
            events.Reset();
        }

        void ActivateOutro()
        {
            events.Reset();
            events.ScheduleEvent(EVENT_FINISH_FIGHT, 2500);
            events.ScheduleEvent(EVENT_TURN_SHIT_OFF, 10000);
            events.ScheduleEvent(EVENT_KILL_MYSELF, 30000);
        }

        void Finish()
        {
            if (Creature* pKadrak = GetKaddrak())
                me->AddAura(SPELL_KILL_TRIBUNAL_ADD, pKadrak);

            if (Creature* pAben = GetAbedneum())
            {
                me->AddAura(SPELL_KILL_TRIBUNAL_ADD, pAben);

                if (Creature* pAbenTrig = GetClosestCreatureWithEntry(pAben, 22515, 20.f))
                    pAbenTrig->AddAura(SPELL_KILL_TRIBUNAL_ADD, pAbenTrig);
            }

            if (Creature* pMarnak = GetMarnak())
            {
                me->AddAura(SPELL_KILL_TRIBUNAL_ADD, pMarnak);

                if (Creature* pMarnakTrig = GetClosestCreatureWithEntry(pMarnak, 22515, 20.f))
                    pMarnakTrig->AddAura(SPELL_KILL_TRIBUNAL_ADD, pMarnakTrig);
            }

            me->AddAura(SPELL_KILL_TRIBUNAL_ADD, me);
        }

        void UpdateAI(uint32 uiDiff) override
        {
            events.Update(uiDiff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_GLARE:
                    if (urand(0, 1))
                    {
                        if (Creature* pKaddrak = GetKaddrak())
                            pKaddrak->CastSpell((Unit*)NULL, SPELL_GLARE_OF_THE_TRIBUNAL, true);
                    }
                    else
                        DoCast(SPELL_GLARE_OF_THE_TRIBUNAL);

                    events.ScheduleEvent(EVENT_GLARE, 3000);
                    break;
                case EVENT_GAZE:
                    DoCast(SPELL_SUMMON_SEARING_GAZE_TARGET);
                    events.ScheduleEvent(EVENT_GAZE, 32000);
                    break;
                case EVENT_DARK_MATTER:
                    events.ScheduleEvent(EVENT_DARK_MATTER, 15000);
                    break;
                case EVENT_FINISH_FIGHT:
                    Finish();
                    break;
                case EVENT_TURN_SHIT_OFF:
                    me->RemoveAllAurasOnEvade();
                    DeactivateWipe();
                    DespawnCreatureContainer(m_lSummons);
                    break;
                case EVENT_KILL_MYSELF:
                    me->DisappearAndDie();
                    break;
                }
            }
        }

    private:
        Creature* GetAbedneum() const { return ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ABEDNEUM)); }
        Creature* GetMarnak() const { return ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_MARNAK)); }
        Creature* GetKaddrak() const { return ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_KADDRAK)); }

        GuidList m_lSummons;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetHallsOfStoneAI<npc_tribuna_controllerAI>(creature);
    }
};

class npc_brann_hos : public CreatureScript
{
public:
    npc_brann_hos() : CreatureScript("npc_brann_hos") { }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        if (action == GOSSIP_ACTION_INFO_DEF+1 || action == GOSSIP_ACTION_INFO_DEF+2)
        {

            if (action == GOSSIP_ACTION_INFO_DEF + 2)
            {
                if (creature->GetInstanceScript()->GetBossState(DATA_TRIBUNAL_OF_AGES) == IN_PROGRESS)
                    return true;

                creature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                creature->GetInstanceScript()->SetBossState(DATA_TRIBUNAL_OF_AGES, IN_PROGRESS);
                creature->m_Events.AddEvent(new DelayEventDoAction(creature, DATA_TRIBUNAL), creature->m_Events.CalculateTime(2000), true, DEFAULT_BASIC_EVENT_ID);
            }
            else
                ENSURE_AI(npc_brann_hos::npc_brann_hosAI, creature->AI())->StartWP();
        }
        else if (action == GOSSIP_ACTION_INFO_DEF + 3)
        {
            creature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            creature->m_Events.AddEvent(new DelayEventDoAction(creature, DATA_SJONNIR), creature->m_Events.CalculateTime(500), true, DEFAULT_BASIC_EVENT_ID);
        }

        player->CLOSE_GOSSIP_MENU();

        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->GetInstanceScript()->GetBossState(DATA_TRIBUNAL_OF_AGES) == IN_PROGRESS)
            return true;

        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (creature->GetInstanceScript()->GetData(DATA_BRANN_INTRO) == DONE)
        {
            if (creature->GetInstanceScript()->GetBossState(DATA_TRIBUNAL_OF_AGES) == DONE)
            {
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_LASTBOSS, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 3);
                player->SEND_GOSSIP_MENU(13883, creature->GetGUID());
                return true;
            }

            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_PROGRESS, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
            player->SEND_GOSSIP_MENU(TEXT_ID_START + 1, creature->GetGUID());
            return true;
        }
        
        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_START, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SEND_GOSSIP_MENU(TEXT_ID_START, creature->GetGUID());

        return true;
    }

    struct npc_brann_hosAI : public npc_escortAI
    {
        npc_brann_hosAI(Creature* creature) : npc_escortAI(creature), m_bLastBossDone(false), bIsLowHP(false), bIsBattle(false),
            uiStep(0), uiPhaseTimer(0), brannSparklinNews(true)
        {
            Initialize();
            instance = creature->GetInstanceScript();
        }

        void Initialize()
        {
            bIsLowHP = false;
            bIsBattle = false;
            uiStep = 0;
            uiPhaseTimer = 0;
            brannSparklinNews = true;
        }

        uint32 uiStep;
        uint32 uiPhaseTimer;

        ObjectGuid uiControllerGUID;
        GuidList lDwarfGUIDList;

        InstanceScript* instance;

        bool bIsBattle;
        bool bIsLowHP;
        bool brannSparklinNews;
        bool m_bLastBossDone;

        void Reset() override
        {
            if (!HasEscortState(STATE_ESCORT_ESCORTING) && (instance->GetBossState(DATA_TRIBUNAL_OF_AGES) != DONE))
            {
                Initialize();

                DespawnCreatureContainer(lDwarfGUIDList);
                instance->SetBossState(DATA_TRIBUNAL_OF_AGES, NOT_STARTED);
            }

            if (instance->GetData(DATA_BRANN_INTRO) == DONE)
            {
                if (instance->GetBossState(DATA_TRIBUNAL_OF_AGES) != DONE)
                {
                    me->SetVisible(false);
                    SetEscortPaused(true);
                    SetNextWaypoint(14, false);
                    if (!me->HasFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP))
                        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    me->NearTeleportTo(941.102f, 377.373f, 207.421f, 3.471f);
                    me->SetVisible(true);
                    me->SendMovementUpdate();
                    uiStep = 2;

                    if (Creature* creature = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_TRIBUNAL)))
                        uiControllerGUID = creature->GetGUID();
                }
            }
        }

        void GoToLastBoss()
        {
            if (Creature* pBrann = me->SummonCreature(me->GetEntry(), aBrannBossPos))
            {
                pBrann->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                pBrann->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                pBrann->SetReactState(REACT_PASSIVE);
                pBrann->AddAura(58506, me);

                me->DespawnOrUnsummon();
            }
        }

        void JustDied(Unit*) override
        {
            instance->SetBossState(DATA_TRIBUNAL_OF_AGES, FAIL);
            // Reset encounter
            instance->HandleGameObject(instance->GetGuidData(DATA_GO_KADDRAK), false);
            instance->HandleGameObject(instance->GetGuidData(DATA_GO_MARNAK), false);
            instance->HandleGameObject(instance->GetGuidData(DATA_GO_ABEDNEUM), false);
            instance->HandleGameObject(instance->GetGuidData(DATA_GO_SKY_FLOOR), false);

            DespawnCreatureContainer(lDwarfGUIDList);

            if (Creature* creature = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_TRIBUNAL)))
                ENSURE_AI(npc_tribuna_controller::npc_tribuna_controllerAI, creature->AI())->DeactivateWipe();
        }

        void WaypointReached(uint32 waypointId) override
        {
            switch (waypointId)
            {
                case 7:
                    if (Creature* creature = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_TRIBUNAL)))
                    {
                        if (!creature->IsAlive())
                            creature->Respawn();
                        //ENSURE_AI(npc_tribuna_controller::npc_tribuna_controllerAI, creature->AI())->UpdateFacesList();
                        uiControllerGUID = creature->GetGUID();
                    }
                    break;
                case 13:
                    me->GetInstanceScript()->SetData(DATA_BRANN_INTRO, DONE);
                    me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    SetEscortPaused(true);
                    me->SetReactState(REACT_PASSIVE);
                    me->SetRegeneratingHealth(false);
                    me->SetFullHealth();
                    break;
                case 17:
                    Talk(SAY_EVENT_INTRO_2);
                    instance->HandleGameObject(instance->GetGuidData(DATA_GO_TRIBUNAL_CONSOLE), true);
                    me->HandleEmoteCommand(EMOTE_STATE_USE_STANDING);
                    SetEscortPaused(true);
                    JumpToNextStep(8500);
                    break;
                case 18:
                    SetEscortPaused(true);
                    break;
            }
         }

         void SpawnDwarf(uint32 uiType)
         {
           switch (uiType)
           {
               case 1:
               {
                   uint32 uiSpawnNumber = DUNGEON_MODE(1, 2);
                   for (uint8 i = 0; i < uiSpawnNumber; ++i)
                       me->SummonCreature(NPC_DARK_RUNE_PROTECTOR, SpawnLocations[urand(0,1)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000);
                   me->SummonCreature(NPC_DARK_RUNE_STORMCALLER, SpawnLocations[urand(0, 1)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000);
                   break;
               }
               case 2:
                   for (uint8 i = 0; i < 2; ++i)
                       me->SummonCreature(NPC_DARK_RUNE_STORMCALLER, SpawnLocations[urand(0, 1)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000);
                   break;
               case 3:
                   me->SummonCreature(NPC_IRON_GOLEM_CUSTODIAN, SpawnLocations[urand(0, 1)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000);
                   break;
           }
         }

        void JustSummoned(Creature* summoned) override
        {
            lDwarfGUIDList.push_back(summoned->GetGUID());
            summoned->AddThreat(me, 0.0f);
            summoned->AI()->AttackStart(me);
        }

        void JumpToNextStep(uint32 uiTimer)
        {
            uiPhaseTimer = uiTimer;
            ++uiStep;
        }

        void DoAction(int32 iAction) override
        {
            if (iAction == DATA_TRIBUNAL)
            {
                JumpToNextStep(5000);
                Talk(SAY_EVENT_INTRO_1);
                if (Creature* temp = ObjectAccessor::GetCreature(*me, uiControllerGUID))
                    DoZoneInCombat(temp, 200.f);
            }
            else if (iAction == DATA_SJONNIR)
            {
                me->GetMotionMaster()->MoveSplinePoint(aBrannWp[0], 3.f, true);
                me->m_Events.AddEvent(new MoveToEvent(me), me->m_Events.CalculateTime(me->GetSplineDuration() + 7000), true, DEFAULT_BASIC_EVENT_ID + 32);
                me->m_Events.AddEvent(new UseStandingEvent(me), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000), true, DEFAULT_BASIC_EVENT_ID + 41);
                me->m_Events.AddEvent(new OpenDoorEvent(me), me->m_Events.CalculateTime(me->GetSplineDuration() + 4500), true, DEFAULT_BASIC_EVENT_ID + 47);
                instance->SetData(DATA_SJONNIR_INTRO, DONE);
                me->RemoveAura(58506);
            }
        }

        void StartWP()
        {
            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            SetEscortPaused(false);
            uiStep = 1;
            Start();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (instance->GetBossState(DATA_TRIBUNAL_OF_AGES) == IN_PROGRESS)
                brannSparklinNews = false;
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_BRANN_SPARKLIN_NEWS)
                return brannSparklinNews ? 1 : 0;

            return 0;
        }
        
        void ActivateShit()
        {
            if (GameObject* pA = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_GO_ABEDNEUM)))
            {
                //pA->SetGoState(GO_STATE_READY);
                pA->SendCustomAnim(1);
            }
            if (GameObject* pM = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_GO_MARNAK)))
            {
                //pM->SetGoState(GO_STATE_READY);
                pM->SendCustomAnim(1);
            }
            if (GameObject* pK = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_GO_KADDRAK)))
            {
                //pK->SetGoState(GO_STATE_READY);
                pK->SendCustomAnim(1);
            }
        }

        void UpdateEscortAI(uint32 uiDiff) override
        {
            if (uiPhaseTimer <= uiDiff)
            {
                switch (uiStep)
                {
                    case 1:
                        if (instance->GetBossState(DATA_TRIBUNAL_OF_AGES) != NOT_STARTED)
                            return;
                        bIsBattle = false;
                        Talk(SAY_ESCORT_START);
                        SetRun(true);
                        JumpToNextStep(0);
                        break;
                    case 3:
                        SetEscortState(STATE_ESCORT_ESCORTING);
                        SetEscortPaused(false);
                        JumpToNextStep(0);
                        break;
                    case 5:
                        if (Creature* temp = (ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ABEDNEUM))))
                            temp->AI()->Talk(SAY_EVENT_INTRO_3_ABED);
                        JumpToNextStep(12500);
                        break;
                    case 6:
                        Talk(SAY_EVENT_A_1);
                        JumpToNextStep(6500);
                        break;
                    case 7:
                        if (Creature* temp = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_KADDRAK)))
                            temp->AI()->Talk(SAY_EVENT_A_2_KADD);
                        JumpToNextStep(12500);
                        break;
                    case 8:
                        Talk(SAY_EVENT_A_3);
                        instance->HandleGameObject(instance->GetGuidData(DATA_GO_KADDRAK), true);
                        if (Creature* temp = ObjectAccessor::GetCreature(*me, uiControllerGUID))
                            ENSURE_AI(npc_tribuna_controller::npc_tribuna_controllerAI, temp->AI())->ActivateHead(DATA_KADDRAK);
                        JumpToNextStep(5000);
                        break;
                    case 9:
                        SpawnDwarf(1);
                        JumpToNextStep(20000);
                        break;
                    case 10:
                        Talk(SAY_EVENT_B_1);
                        JumpToNextStep(6000);
                        break;
                    case 11:
                        if (Creature* temp = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_MARNAK)))
                            temp->AI()->Talk(SAY_EVENT_B_2_MARN);
                        SpawnDwarf(1);
                        JumpToNextStep(20000);
                        break;
                    case 12:
                        Talk(SAY_EVENT_B_3);
                        instance->HandleGameObject(instance->GetGuidData(DATA_GO_MARNAK), true);
                        if (Creature* temp = ObjectAccessor::GetCreature(*me, uiControllerGUID))
                            ENSURE_AI(npc_tribuna_controller::npc_tribuna_controllerAI, temp->AI())->ActivateHead(DATA_MARNAK);
                        JumpToNextStep(10000);
                        break;
                    case 13:
                        SpawnDwarf(1);
                        JumpToNextStep(10000);
                        break;
                    case 14:
                        SpawnDwarf(2);
                        JumpToNextStep(20000);
                        break;
                    case 15:
                        Talk(SAY_EVENT_C_1);
                        SpawnDwarf(1);
                        JumpToNextStep(10000);
                        break;
                    case 16:
                        SpawnDwarf(2);
                        JumpToNextStep(20000);
                        break;
                    case 17:
                        if (Creature* temp = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ABEDNEUM)))
                            temp->AI()->Talk(SAY_EVENT_C_2_ABED);
                        SpawnDwarf(1);
                        JumpToNextStep(10000);
                        break;
                    case 18:
                        Talk(SAY_EVENT_C_3);
                        instance->HandleGameObject(instance->GetGuidData(DATA_GO_ABEDNEUM), true);
                        if (Creature* temp = ObjectAccessor::GetCreature(*me, uiControllerGUID))
                            ENSURE_AI(npc_tribuna_controller::npc_tribuna_controllerAI, temp->AI())->ActivateHead(DATA_ABEDNEUM);
                        JumpToNextStep(5000);
                        break;
                    case 19:
                        SpawnDwarf(2);
                        JumpToNextStep(10000);
                        break;
                    case 20:
                        SpawnDwarf(1);
                        JumpToNextStep(15000);
                        break;
                    case 21:
                        Talk(SAY_EVENT_D_1);
                        SpawnDwarf(3);
                        JumpToNextStep(20000);
                        break;
                    case 22:
                        SpawnDwarf(1);
                        JumpToNextStep(5000);
                        break;
                    case 23:
                        SpawnDwarf(2);
                        JumpToNextStep(15000);
                        break;
                    case 24:
                        SpawnDwarf(3);
                        JumpToNextStep(7500);
                        if (Creature* temp = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ABEDNEUM)))
                            temp->AI()->Talk(SAY_EVENT_D_2_ABED);
                        break;
                    case 25:
                        SpawnDwarf(1);
                        JumpToNextStep(6000);
                        Talk(SAY_EVENT_D_3);
                        break;
                    case 26:
                        SpawnDwarf(2);
                        JumpToNextStep(7500);
                        if (Creature* temp = ObjectAccessor::GetCreature(*me, uiControllerGUID))
                            ENSURE_AI(npc_tribuna_controller::npc_tribuna_controllerAI, temp->AI())->ActivateOutro();
                        break;
                    case 27:
                        if (Creature* temp = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ABEDNEUM)))
                            temp->AI()->Talk(SAY_EVENT_D_4_ABED);
                        ActivateShit();
                        JumpToNextStep(10000);
                        break;
                    case 28:
                        Talk(SAY_EVENT_END_01);
                        me->SetStandState(UNIT_STAND_STATE_STAND);
                        instance->HandleGameObject(instance->GetGuidData(DATA_GO_SKY_FLOOR), true);
                        bIsBattle = true;
                        SetEscortPaused(false);
                        JumpToNextStep(6500);
                        break;
                    case 29:
                        Talk(SAY_EVENT_END_02);
                        instance->SetBossState(DATA_TRIBUNAL_OF_AGES, DONE);
                        me->CastSpell(me, SPELL_REWARD_ACHIEVEMENT, true);
                        JumpToNextStep(5500);
                        break;
                    case 30:
                        if (Creature* temp = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ABEDNEUM)))
                            temp->AI()->Talk(SAY_EVENT_END_03_ABED);
                        JumpToNextStep(8500);
                        break;
                    case 31:
                        Talk(SAY_EVENT_END_04);
                        JumpToNextStep(11500);
                        break;
                    case 32:
                        if (Creature* temp = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ABEDNEUM)))
                            temp->AI()->Talk(SAY_EVENT_END_05_ABED);
                        JumpToNextStep(11500);
                        break;
                    case 33:
                        Talk(SAY_EVENT_END_06);
                        JumpToNextStep(4500);
                        break;
                    case 34:
                        if (Creature* temp = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ABEDNEUM)))
                            temp->AI()->Talk(SAY_EVENT_END_07_ABED);
                        JumpToNextStep(22500);
                        break;
                    case 35:
                        Talk(SAY_EVENT_END_08);
                        JumpToNextStep(7500);
                        break;
                    case 36:
                        if (Creature* temp = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_KADDRAK)))
                            temp->AI()->Talk(SAY_EVENT_END_09_KADD);
                        JumpToNextStep(18500);
                        break;
                    case 37:
                        Talk(SAY_EVENT_END_10);
                        JumpToNextStep(5500);
                        break;
                    case 38:
                        if (Creature* temp = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_KADDRAK)))
                            temp->AI()->Talk(SAY_EVENT_END_11_KADD);
                        JumpToNextStep(20500);
                        break;
                    case 39:
                        Talk(SAY_EVENT_END_12);
                        JumpToNextStep(2500);
                        break;
                    case 40:
                        if (Creature* temp = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_KADDRAK)))
                            temp->AI()->Talk(SAY_EVENT_END_13_KADD);
                        JumpToNextStep(19500);
                        break;
                    case 41:
                        Talk(SAY_EVENT_END_14);
                        JumpToNextStep(10500);
                        break;
                    case 42:
                        if (Creature* temp = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_MARNAK)))
                            temp->AI()->Talk(SAY_EVENT_END_15_MARN);
                        JumpToNextStep(6500);
                        break;
                    case 43:
                        Talk(SAY_EVENT_END_16);
                        JumpToNextStep(6500);
                        break;
                    case 44:
                        if (Creature* temp = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_MARNAK)))
                            temp->AI()->Talk(SAY_EVENT_END_17_MARN);
                        JumpToNextStep(25500);
                        break;
                    case 45:
                        Talk(SAY_EVENT_END_18);
                        JumpToNextStep(23500);
                        break;
                    case 46:
                        if (Creature* temp = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_MARNAK)))
                            temp->AI()->Talk(SAY_EVENT_END_19_MARN);
                        JumpToNextStep(3500);
                        break;
                    case 47:
                        Talk(SAY_EVENT_END_20);
                        JumpToNextStep(8500);
                        break;
                    case 48:
                        if (Creature* temp = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ABEDNEUM)))
                            temp->AI()->Talk(SAY_EVENT_END_21_ABED);
                        JumpToNextStep(5500);
                        break;
                    case 49:
                    {
                        instance->HandleGameObject(instance->GetGuidData(DATA_GO_KADDRAK), false);
                        instance->HandleGameObject(instance->GetGuidData(DATA_GO_MARNAK), false);
                        instance->HandleGameObject(instance->GetGuidData(DATA_GO_ABEDNEUM), false);
                        instance->HandleGameObject(instance->GetGuidData(DATA_GO_SKY_FLOOR), false);
                        Player* player = GetPlayerForEscort();
                        if (player)
                            player->GroupEventHappens(QUEST_HALLS_OF_STONE, me);
                        Talk(32);
                        JumpToNextStep(10000);
                        break;
                    }
                    case 50:
                        JumpToNextStep(0);
                        GoToLastBoss();
                        break;
                }
            } else uiPhaseTimer -= uiDiff;

            if (!bIsLowHP && HealthBelowPct(30))
            {
                Talk(SAY_LOW_HEALTH);
                bIsLowHP = true;
            }
            else if (bIsLowHP && !HealthBelowPct(30))
                bIsLowHP = false;

            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetHallsOfStoneAI<npc_brann_hosAI>(creature);
    }
};

class spell_searing_gaze : public SpellScriptLoader
{
public:
    spell_searing_gaze() : SpellScriptLoader("spell_searing_gaze") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void SelectTargets(std::list<WorldObject*>&targets)
        {
            for (auto pTarget : targets)
            {
                if (Creature* pCreature = pTarget->ToCreature())
                {
                    if (pTarget->GetEntry() == 22515)
                        continue;

                    if (Creature* trig = GetClosestCreatureWithEntry(pCreature, 22515, 30.f))
                        targets.push_back(trig);
                }
            }
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::SelectTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

class spell_kill_tribunal_add : public SpellScriptLoader
{
public:
    spell_kill_tribunal_add() : SpellScriptLoader("spell_kill_tribunal_add") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void SelectTargets(std::list<WorldObject*>&targets)
        {
            targets.remove_if([](WorldObject* target) -> bool
            {
                if (Creature* pTarget = target->ToCreature())
                {
                    switch (pTarget->GetEntry())
                    {
                    case NPC_DARK_RUNE_PROTECTOR:
                    case NPC_DARK_RUNE_STORMCALLER:
                    case NPC_IRON_GOLEM_CUSTODIAN:
                        return false;
                    }
                }
                
                return true;
            });

            if (targets.size() > 1)
                Trinity::Containers::RandomResizeList(targets, 1);
        }

        void Register() override
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::SelectTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

class achievement_brann_spankin_new : public AchievementCriteriaScript
{
    public:
        achievement_brann_spankin_new() : AchievementCriteriaScript("achievement_brann_spankin_new") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
        {
            if (!target)
                return false;

            if (Creature* Brann = target->ToCreature())
                if (Brann->AI()->GetData(DATA_BRANN_SPARKLIN_NEWS))
                    return true;

            return false;
        }
};

void AddSC_halls_of_stone()
{
    new npc_brann_hos();
    new npc_tribuna_controller();
    new achievement_brann_spankin_new();
    new spell_searing_gaze();
    new spell_kill_tribunal_add();
}

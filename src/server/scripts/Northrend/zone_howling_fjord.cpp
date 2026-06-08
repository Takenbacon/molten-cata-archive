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

/* ScriptData
SDName: Sholazar_Basin
SD%Complete: 100
SDComment: Quest support: 11253, 11241.
SDCategory: howling_fjord
EndScriptData */

/* ContentData
npc_plaguehound_tracker
npc_apothecary_hanes
EndContentData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "ScriptedEscortAI.h"
#include "Player.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "MoveSplineInit.h"
#include "Vehicle.h"

/*######
## npc_apothecary_hanes
######*/
enum Entries
{
    NPC_APOTHECARY_HANES         = 23784,
    FACTION_ESCORTEE_A           = 774,
    FACTION_ESCORTEE_H           = 775,
    NPC_HANES_FIRE_TRIGGER       = 23968,
    QUEST_TRAIL_OF_FIRE          = 11241,
    SPELL_COSMETIC_LOW_POLY_FIRE = 56274,
    SPELL_HEALING_POTION         = 17534
};

class npc_apothecary_hanes : public CreatureScript
{
public:
    npc_apothecary_hanes() : CreatureScript("npc_apothecary_hanes") { }

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_TRAIL_OF_FIRE)
        {
            switch (player->GetTeam())
            {
                case ALLIANCE:
                    creature->setFaction(FACTION_ESCORTEE_A);
                    break;
                case HORDE:
                    creature->setFaction(FACTION_ESCORTEE_H);
                    break;
            }
            ENSURE_AI(npc_escortAI, (creature->AI()))->Start(true, false, player->GetGUID());
        }
        return true;
    }

    struct npc_Apothecary_HanesAI : public npc_escortAI
    {
        npc_Apothecary_HanesAI(Creature* creature) : npc_escortAI(creature)
        {
            Initialize();
        }

        void Initialize()
        {
            PotTimer = 10000; //10 sec cooldown on potion
        }

        uint32 PotTimer;

        void Reset() override
        {
            SetDespawnAtFar(false);
            Initialize();
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (Player* player = GetPlayerForEscort())
                player->FailQuest(QUEST_TRAIL_OF_FIRE);
        }

        void UpdateEscortAI(uint32 diff) override
        {
            if (HealthBelowPct(75))
            {
                if (PotTimer <= diff)
                {
                    DoCast(me, SPELL_HEALING_POTION, true);
                    PotTimer = 10000;
                } else PotTimer -= diff;
            }
            if (GetAttack() && UpdateVictim())
                DoMeleeAttackIfReady();
        }

        void WaypointReached(uint32 waypointId) override
        {
            Player* player = GetPlayerForEscort();
            if (!player)
                return;

            switch (waypointId)
            {
                case 1:
                    me->SetReactState(REACT_AGGRESSIVE);
                    SetRun(true);
                    break;
                case 23:
                    player->GroupEventHappens(QUEST_TRAIL_OF_FIRE, me);
                    me->DespawnOrUnsummon();
                    break;
                case 5:
                    if (Unit* Trigger = me->FindNearestCreature(NPC_HANES_FIRE_TRIGGER, 10.0f))
                        Trigger->CastSpell(Trigger, SPELL_COSMETIC_LOW_POLY_FIRE, false);
                    SetRun(false);
                    break;
                case 6:
                    if (Unit* Trigger = me->FindNearestCreature(NPC_HANES_FIRE_TRIGGER, 10.0f))
                        Trigger->CastSpell(Trigger, SPELL_COSMETIC_LOW_POLY_FIRE, false);
                    SetRun(true);
                    break;
                case 8:
                    if (Unit* Trigger = me->FindNearestCreature(NPC_HANES_FIRE_TRIGGER, 10.0f))
                        Trigger->CastSpell(Trigger, SPELL_COSMETIC_LOW_POLY_FIRE, false);
                    SetRun(false);
                    break;
                case 9:
                    if (Unit* Trigger = me->FindNearestCreature(NPC_HANES_FIRE_TRIGGER, 10.0f))
                        Trigger->CastSpell(Trigger, SPELL_COSMETIC_LOW_POLY_FIRE, false);
                    break;
                case 10:
                    SetRun(true);
                    break;
                case 13:
                    SetRun(false);
                    break;
                case 14:
                    if (Unit* Trigger = me->FindNearestCreature(NPC_HANES_FIRE_TRIGGER, 10.0f))
                        Trigger->CastSpell(Trigger, SPELL_COSMETIC_LOW_POLY_FIRE, false);
                    SetRun(true);
                    break;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_Apothecary_HanesAI(creature);
    }
};

/*######
## npc_plaguehound_tracker
######*/

enum Plaguehound
{
    QUEST_SNIFF_OUT_ENEMY        = 11253
};

class npc_plaguehound_tracker : public CreatureScript
{
public:
    npc_plaguehound_tracker() : CreatureScript("npc_plaguehound_tracker") { }

    struct npc_plaguehound_trackerAI : public npc_escortAI
    {
        npc_plaguehound_trackerAI(Creature* creature) : npc_escortAI(creature) { }

        void Reset() override
        {
            ObjectGuid summonerGUID;

            if (me->IsSummon())
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->GetTypeId() == TYPEID_PLAYER)
                        summonerGUID = summoner->GetGUID();

            if (!summonerGUID)
                return;

            me->SetWalk(true);
            Start(false, false, summonerGUID);
        }

        void WaypointReached(uint32 waypointId) override
        {
            if (waypointId != 26)
                return;

            me->DespawnOrUnsummon();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_plaguehound_trackerAI(creature);
    }
};

/*######
## npc_razael_and_lyana
######*/

#define GOSSIP_RAZAEL_REPORT "High Executor Anselm wants a report on the situation."
#define GOSSIP_LYANA_REPORT "High Executor Anselm requests your report."

enum Razael
{
    QUEST_REPORTS_FROM_THE_FIELD = 11221,
    NPC_RAZAEL = 23998,
    NPC_LYANA = 23778,
    GOSSIP_TEXTID_RAZAEL1 = 11562,
    GOSSIP_TEXTID_RAZAEL2 = 11564,
    GOSSIP_TEXTID_LYANA1 = 11586,
    GOSSIP_TEXTID_LYANA2 = 11588
};

class npc_razael_and_lyana : public CreatureScript
{
public:
    npc_razael_and_lyana() : CreatureScript("npc_razael_and_lyana") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (player->GetQuestStatus(QUEST_REPORTS_FROM_THE_FIELD) == QUEST_STATUS_INCOMPLETE)
            switch (creature->GetEntry())
            {
                case NPC_RAZAEL:
                    if (!player->GetReqKillOrCastCurrentCount(QUEST_REPORTS_FROM_THE_FIELD, NPC_RAZAEL))
                    {
                        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_RAZAEL_REPORT, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
                        player->SEND_GOSSIP_MENU(GOSSIP_TEXTID_RAZAEL1, creature->GetGUID());
                        return true;
                    }
                break;
                case NPC_LYANA:
                    if (!player->GetReqKillOrCastCurrentCount(QUEST_REPORTS_FROM_THE_FIELD, NPC_LYANA))
                    {
                        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_LYANA_REPORT, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
                        player->SEND_GOSSIP_MENU(GOSSIP_TEXTID_LYANA1, creature->GetGUID());
                        return true;
                    }
                break;
            }
        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF + 1:
                player->SEND_GOSSIP_MENU(GOSSIP_TEXTID_RAZAEL2, creature->GetGUID());
                player->TalkedToCreature(NPC_RAZAEL, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF + 2:
                player->SEND_GOSSIP_MENU(GOSSIP_TEXTID_LYANA2, creature->GetGUID());
                player->TalkedToCreature(NPC_LYANA, creature->GetGUID());
                break;
        }
        return true;
    }

    enum
    {
        EVENT_SAY_DIG = 0,

        SAY_DIG_THE_WHEELS = 0,
    };

    struct npc_razael_and_lyanaAI : public ScriptedAI
    {
        npc_razael_and_lyanaAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            events.ScheduleEvent(EVENT_SAY_DIG, urand(45000, 60000));
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_SAY_DIG:
                        if (!me->IsInCombat())
                            Talk(SAY_DIG_THE_WHEELS);
                        events.ScheduleEvent(EVENT_SAY_DIG, urand(45000, 60000));
                        break;
                }
            }
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_razael_and_lyanaAI(creature);
    }
};

/*######
## npc_daegarn
######*/

enum Daegarnn
{
    QUEST_DEFEAT_AT_RING            = 11300,

    NPC_FIRJUS                      = 24213,
    NPC_JLARBORN                    = 24215,
    NPC_YOROS                       = 24214,
    NPC_OLUF                        = 23931,

    NPC_PRISONER_1                  = 24253,  // looks the same but has different abilities
    NPC_PRISONER_2                  = 24254,
    NPC_PRISONER_3                  = 24255,
};

static float afSummon[] = {838.81f, -4678.06f, -94.182f};
static float afCenter[] = {801.88f, -4721.87f, -96.143f};

class npc_daegarn : public CreatureScript
{
public:
    npc_daegarn() : CreatureScript("npc_daegarn") { }

    bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest) override
    {
        if (quest->GetQuestId() == QUEST_DEFEAT_AT_RING)
        {
            if (npc_daegarnAI* pDaegarnAI = CAST_AI(npc_daegarn::npc_daegarnAI, creature->AI()))
                pDaegarnAI->StartEvent(player->GetGUID());
        }

        return true;
    }

    /// @todo make prisoners help (unclear if summoned or using npc's from surrounding cages (summon inside small cages?))
    struct npc_daegarnAI : public ScriptedAI
    {
        npc_daegarnAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
        }

        void Initialize()
        {
            bEventInProgress = false;
            uiPlayerGUID.Clear();
        }

        bool bEventInProgress;
        ObjectGuid uiPlayerGUID;

        void Reset() override
        {
            Initialize();
        }

        void StartEvent(ObjectGuid uiGUID)
        {
            if (bEventInProgress)
                return;

            uiPlayerGUID = uiGUID;

            SummonGladiator(NPC_FIRJUS);
        }

        void JustSummoned(Creature* summon) override
        {
            if (Player* player = ObjectAccessor::GetPlayer(*me, uiPlayerGUID))
            {
                if (player->IsAlive())
                {
                    summon->SetWalk(false);
                    summon->GetMotionMaster()->MovePoint(0, afCenter[0], afCenter[1], afCenter[2]);
                    summon->AI()->AttackStart(player);
                    return;
                }
            }

            Reset();
        }

        void SummonGladiator(uint32 uiEntry)
        {
            me->SummonCreature(uiEntry, afSummon[0], afSummon[1], afSummon[2], 0.0f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30*IN_MILLISECONDS);
        }

        void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/) override
        {
            uint32 uiEntry = 0;

            // will eventually reset the event if something goes wrong
            switch (summoned->GetEntry())
            {
                case NPC_FIRJUS:    uiEntry = NPC_JLARBORN; break;
                case NPC_JLARBORN:  uiEntry = NPC_YOROS;    break;
                case NPC_YOROS:     uiEntry = NPC_OLUF;     break;
                case NPC_OLUF:      Reset();                return;
            }

            SummonGladiator(uiEntry);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_daegarnAI(creature);
    }
};

enum MindlessAbomination
{
    EVENT_CHECK_CHARMED                = 1
};

class npc_mindless_abomination : public CreatureScript
{
public:
    npc_mindless_abomination() : CreatureScript("npc_mindless_abomination") { }

    struct npc_mindless_abominationAI : public ScriptedAI
    {
        npc_mindless_abominationAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            events.ScheduleEvent(EVENT_CHECK_CHARMED, 1000);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_CHECK_CHARMED:
                        if (!me->IsCharmedOwnedByPlayerOrPlayer())
                            me->DespawnOrUnsummon();
                        else
                            events.ScheduleEvent(EVENT_CHECK_CHARMED, 1000);
                        break;
                }
            }
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_mindless_abominationAI(creature);
    }
};

const float WinterskornDefenderPositions[2][3] =
{
    { 1503.305f, -5371.248f, 189.032f },
    { 1443.227f, -5336.769f, 197.349f }
};

const float WinterskornDefenderWPPath[5][3] =
{
    { 1493.064f, -5361.098f, 189.310f },
    { 1483.509f, -5347.753f, 192.566f },
    { 1484.201f, -5329.735f, 194.685f },
    { 1457.002f, -5341.125f, 196.166f },
    { 1484.201f, -5329.735f, 194.685f }
};

class npc_alliance_banner_qditri : public CreatureScript
{
public:
    npc_alliance_banner_qditri() : CreatureScript("npc_alliance_banner_qditri") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_alliance_banner_qditritAI(creature);
    }

    enum
    {
        NPC_WINTERSKORN_DEFENDER          = 24015,
        NPC_DITRI_CREDIT                  = 24641,

        EVENT_SUMMON_WINTERSKORN_DEFENDER = 1,
        EVENT_START_ATTACK                = 2,

        QUEST_DITRI                       = 11429
    };

    struct npc_alliance_banner_qditritAI : public ScriptedAI
    {
        npc_alliance_banner_qditritAI(Creature* creature) : ScriptedAI(creature) {}

        EventMap events;
        uint8 winterskornCnt;
        ObjectGuid defenderGUID;

        void IsSummonedBy(Unit* summoner) override
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
            me->SetReactState(REACT_PASSIVE);
            winterskornCnt = 0;

            if (summoner->GetTypeId() == TYPEID_PLAYER && summoner->ToPlayer()->GetQuestStatus(QUEST_DITRI) == QUEST_STATUS_INCOMPLETE)
                 events.ScheduleEvent(EVENT_SUMMON_WINTERSKORN_DEFENDER, 3 * IN_MILLISECONDS);
        }

        void DoAction(int32 action) override
        {
            if (action == 1)
            {
                if (++winterskornCnt == 1)
                    events.ScheduleEvent(EVENT_SUMMON_WINTERSKORN_DEFENDER, 7 * IN_MILLISECONDS);
                else
                {
                    if (me->IsSummon())
                    {
                        if (auto const summonner = me->ToTempSummon()->GetSummoner())
                        {
                            if (summonner->GetTypeId() == TYPEID_PLAYER && summonner->ToPlayer()->GetQuestStatus(QUEST_DITRI) == QUEST_STATUS_INCOMPLETE)
                                 summonner->ToPlayer()->CompleteQuest(QUEST_DITRI);

                            me->DespawnOrUnsummon(5 * IN_MILLISECONDS);
                        }
                    }
                }
            }
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_SUMMON_WINTERSKORN_DEFENDER:
                        {
                            if (auto const defender = me->SummonCreature(NPC_WINTERSKORN_DEFENDER, WinterskornDefenderPositions[winterskornCnt][0], WinterskornDefenderPositions[winterskornCnt][1], WinterskornDefenderPositions[winterskornCnt][2], 0.0f))
                            {
                                defenderGUID = defender->GetGUID();
                                defender->SetReactState(REACT_PASSIVE);

                                if (defender->IsAIEnabled())
                                     defender->AI()->Talk(winterskornCnt);

                                Movement::MoveSplineInit init(defender);
                                for (uint8 i = (winterskornCnt == 0 ? 0 : 3); i < (winterskornCnt == 0 ? 3 : 5); ++i)
                                {
                                    G3D::Vector3 path(WinterskornDefenderWPPath[i][0], WinterskornDefenderWPPath[i][1], WinterskornDefenderWPPath[i][2]);
                                    init.Path().push_back(path);
                                }
                                init.SetSmooth();
                                init.SetVelocity(10.0f);
                                init.Launch();

                                events.ScheduleEvent(EVENT_START_ATTACK, defender->GetSplineDuration());
                            }
                        }
                        break;
                    case EVENT_START_ATTACK:
                        if (auto const defender = ObjectAccessor::GetCreature(*me, defenderGUID))
                        {
                            if (defender->IsAIEnabled())
                                 defender->AI()->AttackStart(me);

                            defender->SetReactState(REACT_AGGRESSIVE);
                        }
                        break;
                }
            }
        }
    };
};

class npc_winterskorn_defender_qditri : public CreatureScript
{
public:
    npc_winterskorn_defender_qditri() : CreatureScript("npc_winterskorn_defender_qditri") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_winterskorn_defender_qditriAI(creature);
    }

    struct npc_winterskorn_defender_qditriAI : public ScriptedAI
    {
        npc_winterskorn_defender_qditriAI(Creature* creature) : ScriptedAI(creature) {}

        void JustDied(Unit* /*killer*/) override
        {
            if (me->IsSummon())
            {
                if (auto const summoner = me->ToTempSummon()->GetSummoner())
                {
                    if (summoner->IsAIEnabled())
                         summoner->GetAI()->DoAction(1);
                }
            }
        }
    };
};

class npc_trained_rock_falcon_qtenhab : public CreatureScript
{
public:
    npc_trained_rock_falcon_qtenhab() : CreatureScript("npc_trained_rock_falcon_qtenhab") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_trained_rock_falcon_qtenhabAI(creature);
    }

    struct npc_trained_rock_falcon_qtenhabAI : public ScriptedAI
    {
        npc_trained_rock_falcon_qtenhabAI(Creature* creature) : ScriptedAI(creature) {}

        void Reset() override
        {
            me->SetCanFly(true);
            me->SetDisableGravity(true);
            me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
        }
    };
};

class npc_vrykul_prisioner_qatww : public CreatureScript
{
public:
    npc_vrykul_prisioner_qatww() : CreatureScript("npc_vrykul_prisioner_qatww") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_vrykul_prisioner_qatww_qtenhabAI(creature);
    }

    enum
    {
        SPELL_PEPPYS_MIX = 43386,
        SPELL_RADIATE    = 21862,

        QUEST_ATWW       = 11330,

        EVENT_RADIATE    = 1,
        EVENT_UNAURA     = 2,

        NPC_DEFENDER     = 23842
    };

    struct npc_vrykul_prisioner_qatww_qtenhabAI : public ScriptedAI
    {
        npc_vrykul_prisioner_qatww_qtenhabAI(Creature* creature) : ScriptedAI(creature) {}

        EventMap events;

        void SpellHit(Unit* caster, SpellInfo const* spell) override
        {
            if (spell->Id == SPELL_PEPPYS_MIX)
            {
                if (caster->GetTypeId() == TYPEID_PLAYER && caster->ToPlayer()->GetQuestStatus(QUEST_ATWW) == QUEST_STATUS_INCOMPLETE)
                {
                    me->HandleEmoteCommand(EMOTE_ONESHOT_EAT);
                    caster->ToPlayer()->KilledMonsterCredit(me->GetEntry(), me->GetGUID());
                    events.ScheduleEvent(EVENT_RADIATE, 3 * IN_MILLISECONDS);
                }
            }
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_RADIATE:
                        me->CastSpell(me, SPELL_RADIATE, false);
                        me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
                        me->PlayDirectSound(9110);
                        events.ScheduleEvent(EVENT_UNAURA, 10 * IN_MILLISECONDS);

                        if (auto const defender = me->FindNearestCreature(NPC_DEFENDER, 15.0f))
                            if (defender->IsAIEnabled())
                                 defender->AI()->Talk(0);
                        break;
                    case EVENT_UNAURA:
                        me->RemoveAllAurasOnEvade();
                        break;
                }
            }
        }
    };
};

class npc_wyrmcaller_vile_qtfwaim : public CreatureScript
{
public:
    npc_wyrmcaller_vile_qtfwaim() : CreatureScript("npc_wyrmcaller_vile_qtfwaim") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_wyrmcaller_vile_qtfwaimAI(creature);
    }

    enum
    {
        SPELL_FROST_POWER = 43576,
        SPELL_FROST_BOLT  = 9672,
        SPELL_FROST_ARMOR = 12544,

        EVENT_FROST_BOLT  = 1
    };

    struct npc_wyrmcaller_vile_qtfwaimAI : public ScriptedAI
    {
        npc_wyrmcaller_vile_qtfwaimAI(Creature* creature) : ScriptedAI(creature) {}

        EventMap events;

        void InitializeAI() override
        {
            me->CastSpell(me, SPELL_FROST_POWER, false);
        }

        void JustReachedHome() override
        {
            me->CastSpell(me, SPELL_FROST_POWER, false);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            me->CastSpell(me, SPELL_FROST_ARMOR, false);
            me->RemoveAurasDueToSpell(SPELL_FROST_POWER);
            events.ScheduleEvent(EVENT_FROST_BOLT, 3 * IN_MILLISECONDS);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (events.ExecuteEvent() == EVENT_FROST_BOLT)
            {
                me->CastSpell((Unit*)NULL, SPELL_FROST_BOLT, false);
                events.ScheduleEvent(EVENT_FROST_BOLT, 4 * IN_MILLISECONDS);
            }
        }
    };
};

const float GlacionWPPath[11][3] =
{
    { 2659.064f, -3577.602f, 349.8053f },
    { 2690.094f, -3613.495f, 334.4227f },
    { 2707.714f, -3641.225f, 322.2284f },
    { 2722.596f, -3679.388f, 307.423f  },
    { 2730.915f, -3710.658f, 298.1174f },
    { 2748.428f, -3729.19f,  291.0064f },
    { 2781.527f, -3724.066f, 277.9788f },
    { 2809.253f, -3684.278f, 267.0343f },
    { 2818.267f, -3643.415f, 256.3403f },
    { 2818.188f, -3609.933f, 247.8404f },
    { 2822.673f, -3601.625f, 245.632f  }
};

class npc_glacion_qtfwaim : public CreatureScript
{
public:
    npc_glacion_qtfwaim() : CreatureScript("npc_glacion_qtfwaim") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_glacion_qtfwaimAI(creature);
    }

    struct npc_glacion_qtfwaimAI : public ScriptedAI
    {
        npc_glacion_qtfwaimAI(Creature* creature) : ScriptedAI(creature) {}

        EventMap events;

        void InitializeAI() override
        {
            if (me->IsSummon())
            {
                me->setActive(true);
                me->SetHomePosition(2822.673f, -3601.625f, 245.632f, 0.0f);
                Movement::MoveSplineInit init(me);
                for (uint8 i = 0; i < 11; ++i)
                {
                    G3D::Vector3 path(GlacionWPPath[i][0], GlacionWPPath[i][1], GlacionWPPath[i][2]);
                    init.Path().push_back(path);
                }
                init.SetSmooth();
                init.SetFly();
                init.SetVelocity(30.0f);
                init.Launch();
            }
        }
    };
};

class npc_steelfeather_qwchs: public CreatureScript
{
public:
    npc_steelfeather_qwchs() : CreatureScript("npc_steelfeather_qwchs") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_steelfeather_qwchsAI(creature);
    }

    enum
    {
        SPELL_FEATHERED_CHARM = 43969,

        QUEST_QWCHS           = 11418,
        QUEST_QWCHS_CREDIT    = 24515,

        EVENT_DONE            = 1,
        EVENT_HOME            = 2
    };

    struct npc_steelfeather_qwchsAI : public ScriptedAI
    {
        npc_steelfeather_qwchsAI(Creature* creature) : ScriptedAI(creature) {}

        EventMap events;
        ObjectGuid casterGUID;

        void SpellHit(Unit* caster, SpellInfo const* spell) override
        {
            if (spell->Id == SPELL_FEATHERED_CHARM)
            {
                casterGUID = caster->GetGUID();

                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->SetReactState(REACT_PASSIVE);
                me->CombatStop();
                me->StopMoving();
                float speed = me->GetExactDist(2576.803f, -5220.318f, 378.099f) / 15;
                me->GetMotionMaster()->MoveSplinePoint(2576.803f, -5220.318f, 378.099f, speed, false, true);
                events.ScheduleEvent(EVENT_DONE, me->GetSplineDuration() + 10 * IN_MILLISECONDS);
            }
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_DONE:
                        me->SetFacingTo(3.68f);
                        me->SetOrientation(3.68f);
                        if (auto const player = ObjectAccessor::FindPlayer(casterGUID))
                        {
                            if (player->GetQuestStatus(QUEST_QWCHS) == QUEST_STATUS_INCOMPLETE)
                                 player->KilledMonsterCredit(QUEST_QWCHS_CREDIT);
                        }
                        events.ScheduleEvent(EVENT_HOME, 15 * IN_MILLISECONDS);
                        break;
                    case EVENT_HOME:
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->GetMotionMaster()->MoveTargetedHome();
                        break;
                }
            }
        }
    };
};

class npc_vrykul_harpoon_gun_qitt : public CreatureScript
{
    public:
        npc_vrykul_harpoon_gun_qitt() : CreatureScript("npc_vrykul_harpoon_gun_qitt") { }

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_vrykul_harpoon_gun_qittAI(creature);
        }

        struct npc_vrykul_harpoon_gun_qittAI : public ScriptedAI
        {
            npc_vrykul_harpoon_gun_qittAI(Creature* creature) : ScriptedAI(creature) {}

            void InitializeAI() override
            {
                me->SetControlled(true, UNIT_STATE_ROOT);
                me->AddExtraUnitMovementFlag(MOVEMENTFLAG2_FULL_SPEED_PITCHING);
                me->AddExtraUnitMovementFlag(MOVEMENTFLAG2_ALWAYS_ALLOW_PITCHING);
            }
        };
};

class npc_vrykul_defender_qitt : public CreatureScript
{
    public:
        npc_vrykul_defender_qitt() : CreatureScript("npc_vrykul_defender_qitt") { }

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_vrykul_defender_qittAI(creature);
        }

        enum
        {
            SPELL_FIERY_HARPOON = 43997,
            SPELL_BONE          = 42274,
            SPELL_POISION       = 42266,
            SPELL_HARPOON       = 44188,

            QUEST_ITT           = 11421,

            EVENT_HARPOON       = 1
        };

        struct npc_vrykul_defender_qittAI : public ScriptedAI
        {
            npc_vrykul_defender_qittAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            ObjectGuid casterGUID;

            void InitializeAI() override
            {
                SetCombatMovement(false);
                me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
            }

            void IsSummonedBy(Unit* summoner) override
            {
                AttackStart(summoner);

                float x = 0.0f, y = 0.0f, z = 0.0f;
                summoner->GetNearPoint2D(x, y, frand(20.f, 40.f), summoner->GetAngle(me));
                z = 200.f + frand(-5.f, 5.f);

                me->SetHomePosition(x, y, z, me->GetRelativeAngle(summoner));
                me->GetMotionMaster()->MoveSplinePoint(x, y, z, 20.f, false, true, summoner);

                events.ScheduleEvent(EVENT_HARPOON, 5 * IN_MILLISECONDS);
            }

            void SpellHit(Unit* caster, SpellInfo const* spell) override
            {
                if (spell->Id == SPELL_FIERY_HARPOON)
                {
                    if (auto vehicle = caster->GetVehicleKit())
                    {
                        if (auto p = vehicle->GetPassenger(0))
                        {
                            if (Player* passenger = p->ToPlayer())
                            {
                                    me->SetDisplayId(11686);

                                    for (uint8 i = 0; i < 8; i++)
                                        me->CastSpell(me, SPELL_BONE, false);

                                    me->CastSpell(me, SPELL_POISION, false);
                                    passenger->DealDamage(me, me->GetHealth());
                            }
                        }
                    }
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!me->GetVictim())
                    me->DespawnOrUnsummon(1000);

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_HARPOON)
                {
                    me->CastSpell((Unit*)NULL, SPELL_HARPOON, false);
                    events.ScheduleEvent(EVENT_HARPOON, urand(4, 7) * IN_MILLISECONDS);
                }
            }
        };
};

class npc_dragonflyer_harpoon_qlgsn : public CreatureScript
{
    public:
        npc_dragonflyer_harpoon_qlgsn() : CreatureScript("npc_dragonflyer_harpoon_qlgsn") { }

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_dragonflyer_harpoon_qlgsnAI(creature);
        }

        enum
        {
            EVENT_DONE = 1,

            QUEST_LGSN = 11436
        };

        struct npc_dragonflyer_harpoon_qlgsnAI : public ScriptedAI
        {
            npc_dragonflyer_harpoon_qlgsnAI(Creature* creature) : ScriptedAI(creature) {}
            EventMap events;

            void IsSummonedBy(Unit* summoner) override
            {
                me->GetMotionMaster()->MoveSplinePath(1, true, false, 15.0f, false, true);
                events.ScheduleEvent(EVENT_DONE, me->GetSplineDuration() + 1 * IN_MILLISECONDS);
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_DONE)
                {
                    if (me->IsSummon())
                    {
                        if (auto const summoner = me->ToTempSummon()->GetSummoner()->ToPlayer())
                        {
                            if (summoner->GetQuestStatus(QUEST_LGSN) == QUEST_STATUS_INCOMPLETE)
                                summoner->CompleteQuest(QUEST_LGSN);
                        }
                    }

                    me->DespawnOrUnsummon();
                }
            }
        };
};

const Position DefenderSpawnPositions[3] =
{
    { 953.537f, -5193.39f, 190.156f, 4.94261f },
    { 1016.58f, -5179.58f, 194.728f, 3.43072f },
    { 1137.33f, -5206.97f, 198.743f, 5.29762f },
};

class spell_fiery_harpoon_qitt : public SpellScriptLoader
{
    public:
        spell_fiery_harpoon_qitt() : SpellScriptLoader("spell_fiery_harpoon_qitt") { }

        SpellScript* GetSpellScript() const override
        {
            return new spell_fiery_harpoon_qitt_SpellScript();
        }

        enum
        {
            QUEST_ITT       = 11421,

            NPC_DEFENDER    = 24533,
        };

        class spell_fiery_harpoon_qitt_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_fiery_harpoon_qitt_SpellScript);

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                auto const target = GetHitCreature();
                auto const caster = GetCaster()->ToCreature();

                if (!(target && caster))
                    return;

                if (auto vehicle = caster->GetVehicleKit())
                {
                    if (auto p = vehicle->GetPassenger(0))
                    {
                        if (Player* passenger = p->ToPlayer())
                        {
                            if (passenger->GetQuestStatus(QUEST_ITT) == QUEST_STATUS_INCOMPLETE)
                            {
                                QuestStatusMap::iterator itr = passenger->getQuestStatusMap().find(QUEST_ITT);

                                if (itr == passenger->getQuestStatusMap().end())
                                    return;

                                QuestStatusData& questStatus = itr->second;

                                switch (target->GetEntry())
                                {
                                case 24538:
                                {
                                    if (questStatus.CreatureOrGOCount[1] < 1)
                                    {
                                        if (caster->IsAIEnabled())
                                            caster->AI()->Talk(0, passenger->GetGUID(), true);

                                        for (uint8 i = 0; i < 3; i++)
                                            caster->SummonCreature(NPC_DEFENDER, DefenderSpawnPositions[i], TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000);
                                    }
                                }
                                break;
                                case 24646:
                                {
                                    if (questStatus.CreatureOrGOCount[2] < 1)
                                    {
                                        if (caster->IsAIEnabled())
                                            caster->AI()->Talk(1, passenger->GetGUID(), true);

                                        for (uint8 i = 0; i < 3; i++)
                                            caster->SummonCreature(NPC_DEFENDER, DefenderSpawnPositions[i], TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000);
                                    }
                                }
                                break;
                                case 24647:
                                {
                                    if (questStatus.CreatureOrGOCount[3] < 1)
                                    {
                                        if (caster->IsAIEnabled())
                                            caster->AI()->Talk(2, passenger->GetGUID(), true);

                                        for (uint8 i = 0; i < 2; i++)
                                            caster->SummonCreature(NPC_DEFENDER, DefenderSpawnPositions[i], TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000);
                                    }
                                }
                                break;
                                }

                                passenger->KilledMonsterCredit(target->GetEntry());
                            }
                        }
                    }
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_fiery_harpoon_qitt_SpellScript::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };
};

class spell_mindless_abomination_explosion_fx_master : public SpellScriptLoader
{
    enum Spells
    {
        SPELL_RANDOM_CIRCUMFERENCE_POINT_POISON = 42266,
        SPELL_COSMETIC_BLOOD_EXPLOSION_GREEN_LARGE = 43401
    };

public:
    spell_mindless_abomination_explosion_fx_master() : SpellScriptLoader("spell_mindless_abomination_explosion_fx_master") { }

    class spell_mindless_abomination_explosion_fx_master_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_mindless_abomination_explosion_fx_master_SpellScript);

        bool Validate(SpellInfo const* /*spellInfo*/) override
        {
            if (!sSpellMgr->GetSpellInfo(SPELL_RANDOM_CIRCUMFERENCE_POINT_POISON) || !sSpellMgr->GetSpellInfo(SPELL_COSMETIC_BLOOD_EXPLOSION_GREEN_LARGE))
                return false;
            return true;
        }

        void HandleScript(SpellEffIndex /*eff*/)
        {
            Creature* caster = GetCaster()->ToCreature();
            if (!caster)
                return;

            caster->CastSpell(caster, SPELL_COSMETIC_BLOOD_EXPLOSION_GREEN_LARGE);

            for (uint8 i = 0; i < 10; ++i)
                caster->CastSpell(caster, SPELL_RANDOM_CIRCUMFERENCE_POINT_POISON);

            caster->DespawnOrUnsummon(4000);
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_mindless_abomination_explosion_fx_master_SpellScript::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_mindless_abomination_explosion_fx_master_SpellScript();
    }
};

class spell_scavenge_qtenhab : public SpellScriptLoader
{
public:
    spell_scavenge_qtenhab() : SpellScriptLoader("spell_scavenge_qtenhab") { }

    SpellScript* GetSpellScript() const override
    {
        return new spell_scavenge_qtenhab_SpellScript();
    }

    class spell_scavenge_qtenhab_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_scavenge_qtenhab_SpellScript);

        void FilterTargets(WorldObject*& target)
        {
            auto const caster = GetCaster();
            if (!caster)
                return;

            auto const egg = caster->FindNearestGameObject(186946, 15.0f);
            if (!egg)
                FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
        }

        void Register() override
        {
            OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_scavenge_qtenhab_SpellScript::FilterTargets, EFFECT_1, TARGET_UNIT_CASTER);
        }
    };
};


void AddSC_howling_fjord()
{
    new npc_apothecary_hanes();
    new npc_plaguehound_tracker();
    new npc_razael_and_lyana();
    new npc_daegarn();
    new npc_mindless_abomination();
    new npc_alliance_banner_qditri();
    new npc_winterskorn_defender_qditri();
    new npc_trained_rock_falcon_qtenhab();
    new npc_vrykul_prisioner_qatww();
    new npc_wyrmcaller_vile_qtfwaim();
    new npc_glacion_qtfwaim();
    new npc_steelfeather_qwchs();
    new npc_vrykul_harpoon_gun_qitt();
    new npc_vrykul_defender_qitt();
    new npc_dragonflyer_harpoon_qlgsn();
    new spell_mindless_abomination_explosion_fx_master();
    new spell_scavenge_qtenhab();
    new spell_fiery_harpoon_qitt();
}

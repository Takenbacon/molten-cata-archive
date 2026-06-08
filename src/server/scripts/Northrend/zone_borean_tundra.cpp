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
#include "ScriptedEscortAI.h"
#include "ScriptedFollowerAI.h"
#include "MoveSplineInit.h"
#include "Vehicle.h"
#include "Group.h"

/*######
## npc_sinkhole_kill_credit
######*/

enum Sinkhole
{
    GO_EXPLOSIVES_CART            = 188160,
    NPC_SCOURGED_BURROWER         = 26250,
    QUEST_PLUG_THE_SINKHOLES      = 11897,
    SPELL_SET_CART                = 46797,
    SPELL_EXPLODE_CART            = 46799,
    SPELL_SUMMON_CART             = 46798,
    SPELL_SUMMON_WORM             = 46800,
};

class npc_sinkhole_kill_credit : public CreatureScript
{
public:
    npc_sinkhole_kill_credit() : CreatureScript("npc_sinkhole_kill_credit") { }

    struct npc_sinkhole_kill_creditAI : public ScriptedAI
    {
        npc_sinkhole_kill_creditAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
        }

        void Initialize()
        {
            phaseTimer = 500;
            phase = 0;
            casterGuid.Clear();
        }

        uint32 phaseTimer;
        uint8  phase;
        ObjectGuid casterGuid;

        void Reset() override
        {
            Initialize();
        }

        void SpellHit(Unit* caster, const SpellInfo* spell) override
        {
            if (phase || spell->Id != SPELL_SET_CART)
                return;

            Player* player = caster->ToPlayer();
            if (player && player->GetQuestStatus(QUEST_PLUG_THE_SINKHOLES) == QUEST_STATUS_INCOMPLETE)
            {
                phase = 1;
                casterGuid = caster->GetGUID();
            }
        }

        void EnterCombat(Unit* /*who*/) override { }

        void UpdateAI(uint32 diff) override
        {
            if (!phase)
                return;

            if (phaseTimer <= diff)
            {
                switch (phase)
                {
                    case 1:
                        DoCast(me, SPELL_EXPLODE_CART, true);
                        DoCast(me, SPELL_SUMMON_CART, true);
                        if (GameObject* cart = me->FindNearestGameObject(GO_EXPLOSIVES_CART, 3.0f))
                            cart->SetUInt32Value(GAMEOBJECT_FACTION, 14);
                        phaseTimer = 3000;
                        phase = 2;
                        break;
                    case 2:
                        if (GameObject* cart = me->FindNearestGameObject(GO_EXPLOSIVES_CART, 3.0f))
                            cart->UseDoorOrButton();
                        DoCast(me, SPELL_EXPLODE_CART, true);
                        phaseTimer = 3000;
                        phase = 3;
                        break;
                    case 3:
                        DoCast(me, SPELL_EXPLODE_CART, true);
                        phaseTimer = 2000;
                        phase = 5; // @fixme: phase 4 is missing...
                        break;
                    case 5:
                        DoCast(me, SPELL_SUMMON_WORM, true);
                        if (Unit* worm = me->FindNearestCreature(NPC_SCOURGED_BURROWER, 3.0f))
                        {
                            worm->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            worm->HandleEmoteCommand(EMOTE_ONESHOT_EMERGE);
                        }
                        phaseTimer = 1000;
                        phase = 6;
                        break;
                    case 6:
                        DoCast(me, SPELL_EXPLODE_CART, true);
                        if (Unit* worm = me->FindNearestCreature(NPC_SCOURGED_BURROWER, 3.0f))
                        {
                            me->Kill(worm);
                            worm->RemoveFlag(UNIT_DYNAMIC_FLAGS, UNIT_DYNFLAG_LOOTABLE);
                        }
                        phaseTimer = 2000;
                        phase = 7;
                        break;
                    case 7:
                        DoCast(me, SPELL_EXPLODE_CART, true);
                        if (Player* caster = ObjectAccessor::GetPlayer(*me, casterGuid))
                            caster->KilledMonster(me->GetCreatureTemplate(), me->GetGUID());
                        phaseTimer = 5000;
                        phase = 8;
                        break;
                    case 8:
                        EnterEvadeMode();
                        break;
                }
            } else phaseTimer -= diff;

        }

    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_sinkhole_kill_creditAI(creature);
    }
};

/*######
## npc_khunok_the_behemoth
######*/

enum Khunok
{
    NPC_ORPHANED_MAMMOTH_CALF        = 25861,
    SPELL_MAMMOTH_CALF_ESCORT_CREDIT = 46231
};

class npc_khunok_the_behemoth : public CreatureScript
{
public:
    npc_khunok_the_behemoth() : CreatureScript("npc_khunok_the_behemoth") { }

    struct npc_khunok_the_behemothAI : public ScriptedAI
    {
        npc_khunok_the_behemothAI(Creature* creature) : ScriptedAI(creature) { }

        void MoveInLineOfSight(Unit* who) override

        {
            ScriptedAI::MoveInLineOfSight(who);

            if (who->GetTypeId() != TYPEID_UNIT)
                return;

            if (who->GetEntry() == NPC_ORPHANED_MAMMOTH_CALF && me->IsWithinDistInMap(who, 10.0f))
            {
                if (Unit* owner = who->GetOwner())
                {
                    if (owner->GetTypeId() == TYPEID_PLAYER)
                    {
                        owner->CastSpell(owner, SPELL_MAMMOTH_CALF_ESCORT_CREDIT, true);
                        who->ToCreature()->DespawnOrUnsummon();
                    }
                }
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_khunok_the_behemothAI(creature);
    }
};

/*######
## npc_corastrasza
######*/

#define GOSSIP_ITEM_C_1 "I... I think so..."

enum Corastrasza
{
    SPELL_SUMMON_WYRMREST_SKYTALON               = 61240,
    SPELL_WYRMREST_SKYTALON_RIDE_PERIODIC        = 61244,

    QUEST_ACES_HIGH_DAILY                        = 13414,
    QUEST_ACES_HIGH                              = 13413
};

class npc_corastrasza : public CreatureScript
{
public:
    npc_corastrasza() : CreatureScript("npc_corastrasza") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (player->GetQuestStatus(QUEST_ACES_HIGH) == QUEST_STATUS_INCOMPLETE || player->GetQuestStatus(QUEST_ACES_HIGH_DAILY) == QUEST_STATUS_INCOMPLETE) //It's the same dragon for both quests.
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_C_1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF+1);

        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());

        return true;
    }

    bool OnGossipSelect(Player* player, Creature* /*creature*/, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();

        if (action == GOSSIP_ACTION_INFO_DEF+1)
        {
            player->CLOSE_GOSSIP_MENU();

            player->RemoveAllMinionsByEntry(32535);

            player->CastSpell(player, SPELL_SUMMON_WYRMREST_SKYTALON, true);
            player->CastSpell(player, SPELL_WYRMREST_SKYTALON_RIDE_PERIODIC, true);
        }

        return true;
    }
};

/*######
## npc_iruk
######*/

#define GOSSIP_ITEM_I  "<Search corpse for Issliruk's Totem.>"

enum Iruk
{
    QUEST_SPIRITS_WATCH_OVER_US             = 11961,
    SPELL_CREATURE_TOTEM_OF_ISSLIRUK        = 46816,
    GOSSIP_TEXT_I                           = 12585
};

class npc_iruk : public CreatureScript
{
public:
    npc_iruk() : CreatureScript("npc_iruk") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (player->GetQuestStatus(QUEST_SPIRITS_WATCH_OVER_US) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_I, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF+1);

        player->PlayerTalkClass->SendGossipMenu(GOSSIP_TEXT_I, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* /*creature*/, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF+1:
                player->CastSpell(player, SPELL_CREATURE_TOTEM_OF_ISSLIRUK, true);
                player->CLOSE_GOSSIP_MENU();
                break;

        }
        return true;
    }
};

/*######
## npc_nerubar_victim
######*/

enum Nerubar
{
    NPC_WARSONG_PEON                        = 25270,
    QUEST_TAKEN_BY_THE_SCOURGE              = 11611,
    SPELL_FREED_WARSONG_MAGE                = 45526,
    SPELL_FREED_WARSONG_SHAMAN              = 45527,
    SPELL_FREED_WARSONG_WARRIOR             = 45514,
    SPELL_FREED_WARSONG_PEON                = 45532
};

const uint32 nerubarVictims[3] =
{
    SPELL_FREED_WARSONG_MAGE, SPELL_FREED_WARSONG_SHAMAN, SPELL_FREED_WARSONG_WARRIOR
};

class npc_nerubar_victim : public CreatureScript
{
public:
    npc_nerubar_victim() : CreatureScript("npc_nerubar_victim") { }

    struct npc_nerubar_victimAI : public ScriptedAI
    {
        npc_nerubar_victimAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
        void EnterCombat(Unit* /*who*/) override { }
        void MoveInLineOfSight(Unit* /*who*/) override { }


        void JustDied(Unit* killer) override
        {
            Player* player = killer->ToPlayer();
            if (!player)
                return;

            if (player->GetQuestStatus(QUEST_TAKEN_BY_THE_SCOURGE) == QUEST_STATUS_INCOMPLETE)
            {
                uint8 uiRand = urand(0, 99);
                if (uiRand < 25)
                {
                    player->CastSpell(me, SPELL_FREED_WARSONG_PEON, true);
                    if (Group* pGroup = player->GetGroup())
                    {
                        for (GroupReference* itr = pGroup->GetFirstMember(); itr != NULL; itr = itr->next())
                            if (Player* pMember = itr->GetSource())
                                pMember->KilledMonsterCredit(NPC_WARSONG_PEON);
                    }
                    else
                        player->KilledMonsterCredit(NPC_WARSONG_PEON);
                }
                else if (uiRand < 75)
                    player->CastSpell(me, nerubarVictims[urand(0, 2)], true);
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_nerubar_victimAI(creature);
    }
};

/*######
## npc_nesingwary_trapper
######*/

enum NesingwaryTrapper
{
    GO_HIGH_QUALITY_FUR = 187983,

    GO_CARIBOU_TRAP_1   = 187982,
    GO_CARIBOU_TRAP_2   = 187995,
    GO_CARIBOU_TRAP_3   = 187996,
    GO_CARIBOU_TRAP_4   = 187997,
    GO_CARIBOU_TRAP_5   = 187998,
    GO_CARIBOU_TRAP_6   = 187999,
    GO_CARIBOU_TRAP_7   = 188000,
    GO_CARIBOU_TRAP_8   = 188001,
    GO_CARIBOU_TRAP_9   = 188002,
    GO_CARIBOU_TRAP_10  = 188003,
    GO_CARIBOU_TRAP_11  = 188004,
    GO_CARIBOU_TRAP_12  = 188005,
    GO_CARIBOU_TRAP_13  = 188006,
    GO_CARIBOU_TRAP_14  = 188007,
    GO_CARIBOU_TRAP_15  = 188008,

    SPELL_TRAPPED       = 46104,

    // Texts
    SAY_NESINGWARY_1    = 0
};

#define CaribouTrapsNum 15
const uint32 CaribouTraps[CaribouTrapsNum] =
{
    GO_CARIBOU_TRAP_1, GO_CARIBOU_TRAP_2, GO_CARIBOU_TRAP_3, GO_CARIBOU_TRAP_4, GO_CARIBOU_TRAP_5,
    GO_CARIBOU_TRAP_6, GO_CARIBOU_TRAP_7, GO_CARIBOU_TRAP_8, GO_CARIBOU_TRAP_9, GO_CARIBOU_TRAP_10,
    GO_CARIBOU_TRAP_11, GO_CARIBOU_TRAP_12, GO_CARIBOU_TRAP_13, GO_CARIBOU_TRAP_14, GO_CARIBOU_TRAP_15,
};

class npc_nesingwary_trapper : public CreatureScript
{
public:
    npc_nesingwary_trapper() : CreatureScript("npc_nesingwary_trapper") { }

    struct npc_nesingwary_trapperAI : public ScriptedAI
    {
        npc_nesingwary_trapperAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
        }

        void Initialize()
        {
            me->SetVisible(false);
            phaseTimer = 2500;
            phase = 1;
            go_caribouGUID.Clear();
        }

        ObjectGuid go_caribouGUID;
        uint8  phase;
        uint32 phaseTimer;

        void Reset() override
        {
            Initialize();
        }

        void EnterCombat(Unit* /*who*/) override { }
        void MoveInLineOfSight(Unit* /*who*/) override { }


        void JustDied(Unit* /*killer*/) override
        {
            if (GameObject* go_caribou = me->GetMap()->GetGameObject(go_caribouGUID))
                go_caribou->SetLootState(GO_JUST_DEACTIVATED);

            if (TempSummon* summon = me->ToTempSummon())
                if (summon->IsSummon())
                    if (Unit* temp = summon->GetSummoner())
                        if (Player* player = temp->ToPlayer())
                            player->KilledMonsterCredit(me->GetEntry());

            if (GameObject* go_caribou = me->GetMap()->GetGameObject(go_caribouGUID))
                go_caribou->SetGoState(GO_STATE_READY);
        }

        void UpdateAI(uint32 diff) override
        {
            if (phaseTimer <= diff)
            {
                switch (phase)
                {
                    case 1:
                        me->SetVisible(true);
                        phaseTimer = 2000;
                        phase = 2;
                        break;
                    case 2:
                        if (GameObject* go_fur = me->FindNearestGameObject(GO_HIGH_QUALITY_FUR, 11.0f))
                            me->GetMotionMaster()->MovePoint(0, go_fur->GetPositionX(), go_fur->GetPositionY(), go_fur->GetPositionZ());
                        phaseTimer = 1500;
                        phase = 3;
                        break;
                    case 3:
                        Talk(SAY_NESINGWARY_1);
                        phaseTimer = 2000;
                        phase = 4;
                        break;
                    case 4:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_LOOT);
                        phaseTimer = 1000;
                        phase = 5;
                        break;
                    case 5:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_NONE);
                        phaseTimer = 500;
                        phase = 6;
                        break;
                    case 6:
                        if (GameObject* go_fur = me->FindNearestGameObject(GO_HIGH_QUALITY_FUR, 11.0f))
                            go_fur->Delete();
                        phaseTimer = 500;
                        phase = 7;
                        break;
                    case 7:
                    {
                        GameObject* go_caribou = NULL;
                        for (uint8 i = 0; i < CaribouTrapsNum; ++i)
                        {
                            go_caribou = me->FindNearestGameObject(CaribouTraps[i], 5.0f);
                            if (go_caribou)
                            {
                                go_caribou->SetGoState(GO_STATE_ACTIVE);
                                go_caribouGUID = go_caribou->GetGUID();
                                break;
                            }
                        }
                        phase = 8;
                        phaseTimer = 1000;
                    }
                    break;
                    case 8:
                        DoCast(me, SPELL_TRAPPED, true);
                        phase = 0;
                        break;
                }
            } else phaseTimer -= diff;
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_nesingwary_trapperAI(creature);
    }
};

/*######
## npc_lurgglbr
######*/

enum Lurgglbr
{
    QUEST_ESCAPE_WINTERFIN_CAVERNS      = 11570,

    GO_CAGE                             = 187369,

    FACTION_ESCORTEE_A                  = 774,
    FACTION_ESCORTEE_H                  = 775,

    SAY_START_1                         = 0,
    SAY_START_2                         = 1,
    SAY_END_1                           = 2,
    SAY_END_2                           = 3
};

class npc_lurgglbr : public CreatureScript
{
public:
    npc_lurgglbr() : CreatureScript("npc_lurgglbr") { }

    struct npc_lurgglbrAI : public npc_escortAI
    {
        npc_lurgglbrAI(Creature* creature) : npc_escortAI(creature)
        {
            Initialize();
        }

        void Initialize()
        {
            IntroTimer = 0;
            IntroPhase = 0;
        }

        uint32 IntroTimer;
        uint32 IntroPhase;

        void Reset() override
        {
            if (!HasEscortState(STATE_ESCORT_ESCORTING))
                Initialize();
        }

        void WaypointReached(uint32 waypointId) override
        {
            switch (waypointId)
            {
                case 0:
                    IntroPhase = 1;
                    IntroTimer = 2000;
                    break;
                case 41:
                    IntroPhase = 4;
                    IntroTimer = 2000;
                    break;
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (IntroPhase)
            {
                if (IntroTimer <= diff)
                {
                    switch (IntroPhase)
                    {
                        case 1:
                            Talk(SAY_START_1);
                            IntroPhase = 2;
                            IntroTimer = 7500;
                            break;
                        case 2:
                            Talk(SAY_START_2);
                            IntroPhase = 3;
                            IntroTimer = 7500;
                            break;
                        case 3:
                            me->SetReactState(REACT_AGGRESSIVE);
                            IntroPhase = 0;
                            IntroTimer = 0;
                            break;
                        case 4:
                            Talk(SAY_END_1);
                            IntroPhase = 5;
                            IntroTimer = 8000;
                            break;
                        case 5:
                            Talk(SAY_END_2);
                            IntroPhase = 6;
                            IntroTimer = 2500;
                            break;

                        case 6:
                            if (Player* player = GetPlayerForEscort())
                                player->GroupEventHappens(QUEST_ESCAPE_WINTERFIN_CAVERNS, me);
                            IntroPhase = 7;
                            IntroTimer = 2500;
                            break;

                        case 7:
                            me->DespawnOrUnsummon();
                            IntroPhase = 0;
                            IntroTimer = 0;
                            break;
                    }
                } else IntroTimer -= diff;
            }
            npc_escortAI::UpdateAI(diff);

            if (!UpdateVictim())
                return;
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_lurgglbrAI(creature);
    }

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_ESCAPE_WINTERFIN_CAVERNS)
        {
            if (GameObject* go = creature->FindNearestGameObject(GO_CAGE, 5.0f))
            {
                go->SetRespawnTime(0);
                go->SetGoType(GAMEOBJECT_TYPE_BUTTON);
                go->UseDoorOrButton(20);
            }

            if (npc_escortAI* pEscortAI = CAST_AI(npc_lurgglbr::npc_lurgglbrAI, creature->AI()))
                pEscortAI->Start(true, false, player->GetGUID());

            switch (player->GetTeam())
            {
                case ALLIANCE:
                    creature->setFaction(FACTION_ESCORTEE_A);
                    break;
                default:
                case HORDE:
                    creature->setFaction(FACTION_ESCORTEE_H);
                    break;
            }

            return true;
        }
        return false;
    }
};

/*######
## npc_nexus_drake_hatchling
######*/

enum NexusDrakeHatchling
{
    SPELL_DRAKE_HARPOON             = 46607,
    SPELL_RED_DRAGONBLOOD           = 46620,
    SPELL_DRAKE_HATCHLING_SUBDUED   = 46691,
    SPELL_SUBDUED                   = 46675,

    NPC_RAELORASZ                   = 26117,

    QUEST_DRAKE_HUNT                = 11919,
    QUEST_DRAKE_HUNT_D              = 11940
};

class npc_nexus_drake_hatchling : public CreatureScript
{
public:
    npc_nexus_drake_hatchling() : CreatureScript("npc_nexus_drake_hatchling") { }

    struct npc_nexus_drake_hatchlingAI : public FollowerAI //The spell who makes the npc follow the player is missing, also we can use FollowerAI!
    {
        npc_nexus_drake_hatchlingAI(Creature* creature) : FollowerAI(creature)
        {
            Initialize();
        }

        void Initialize()
        {
            WithRedDragonBlood = false;
        }

        ObjectGuid HarpoonerGUID;
        bool WithRedDragonBlood;

        void Reset() override
        {
            Initialize();
        }

        void EnterCombat(Unit* who) override
        {
            if (me->IsValidAttackTarget(who))
                AttackStart(who);
        }

        void SpellHit(Unit* caster, const SpellInfo* spell) override
        {
            if (spell->Id == SPELL_DRAKE_HARPOON && caster->GetTypeId() == TYPEID_PLAYER)
            {
                HarpoonerGUID = caster->GetGUID();
                DoCast(me, SPELL_RED_DRAGONBLOOD, true);
            }
            WithRedDragonBlood = true;
        }

        void MoveInLineOfSight(Unit* who) override

        {
            FollowerAI::MoveInLineOfSight(who);

            if (!HarpoonerGUID)
                return;

            if (me->HasAura(SPELL_SUBDUED) && who->GetEntry() == NPC_RAELORASZ)
            {
                if (me->IsWithinDistInMap(who, INTERACTION_DISTANCE))
                {
                    if (Player* pHarpooner = ObjectAccessor::GetPlayer(*me, HarpoonerGUID))
                    {
                        pHarpooner->KilledMonsterCredit(26175);
                        pHarpooner->RemoveAura(SPELL_DRAKE_HATCHLING_SUBDUED);
                        SetFollowComplete();
                        HarpoonerGUID.Clear();
                        me->DisappearAndDie();
                    }
                }
            }
        }

        void UpdateAI(uint32 /*diff*/) override
        {
            if (WithRedDragonBlood && HarpoonerGUID && !me->HasAura(SPELL_RED_DRAGONBLOOD))
            {
                if (Player* pHarpooner = ObjectAccessor::GetPlayer(*me, HarpoonerGUID))
                {
                    EnterEvadeMode();
                    StartFollow(pHarpooner, 35, NULL);

                    DoCast(me, SPELL_SUBDUED, true);
                    pHarpooner->CastSpell(pHarpooner, SPELL_DRAKE_HATCHLING_SUBDUED, true);

                    me->AttackStop();
                    WithRedDragonBlood = false;
                }
            }

            if ((me->getFaction() == 35) && (!me->HasAura(SPELL_SUBDUED)))
            {
                HarpoonerGUID.Clear();
                me->DisappearAndDie();
            }

            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_nexus_drake_hatchlingAI(creature);
    }
};

/*######
## npc_thassarian
######*/

enum Thassarian
{
    QUEST_LAST_RITES        = 12019,

    SPELL_TRANSFORM_VALANAR = 46753,
    SPELL_STUN              = 46957,
    SPELL_SHADOW_BOLT       = 15537,

    NPC_IMAGE_LICH_KING     = 26203,
    NPC_COUNSELOR_TALBOT    = 25301,
    NPC_PRINCE_VALANAR      = 25601,
    NPC_GENERAL_ARLOS       = 25250,
    NPC_LERYSSA             = 25251,

    SAY_THASSARIAN_1        = 0,
    SAY_THASSARIAN_2        = 1,
    SAY_THASSARIAN_3        = 2,
    SAY_THASSARIAN_4        = 3,
    SAY_THASSARIAN_5        = 4,
    SAY_THASSARIAN_6        = 5,
    SAY_THASSARIAN_7        = 6,

    SAY_TALBOT_1            = 1,
    SAY_TALBOT_2            = 2,
    SAY_TALBOT_3            = 3,
    SAY_TALBOT_4            = 4,

    SAY_LICH_1              = 0,
    SAY_LICH_2              = 1,
    SAY_LICH_3              = 2,

    SAY_ARLOS_1             = 0,
    SAY_ARLOS_2             = 1,

    SAY_LERYSSA_1           = 0,
    SAY_LERYSSA_2           = 1,
    SAY_LERYSSA_3           = 2,
    SAY_LERYSSA_4           = 3
};

#define GOSSIP_ITEM_T   "Let's do this, Thassarian. It's now or never."

class npc_thassarian : public CreatureScript
{
public:
    npc_thassarian() : CreatureScript("npc_thassarian") { }

    struct npc_thassarianAI : public npc_escortAI
    {
        npc_thassarianAI(Creature* creature) : npc_escortAI(creature)
        {
            Initialize();
        }

        void Initialize()
        {
            arthasInPosition = false;
            arlosInPosition = false;
            leryssaInPosition = false;
            talbotInPosition = false;

            phase = 0;
            phaseTimer = 0;
        }

        ObjectGuid arthasGUID;
        ObjectGuid talbotGUID;
        ObjectGuid leryssaGUID;
        ObjectGuid arlosGUID;

        bool arthasInPosition;
        bool arlosInPosition;
        bool leryssaInPosition;
        bool talbotInPosition;

        uint32 phase;
        uint32 phaseTimer;
        Position pos;

        void Reset() override
        {
            me->RemoveStandFlags(UNIT_STAND_STATE_KNEEL);
            pos = me->GetHomePosition();
            SetMaxPlayerDistance(200.0f);
        }

        void WaypointReached(uint32 waypointId) override
        {
            switch (waypointId)
            {
                case 3:
                    SetEscortPaused(true);

                    if (Creature* arthas = me->SummonCreature(NPC_IMAGE_LICH_KING, 3730.313f, 3518.689f, 473.324f, 1.562f, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 120000))
                    {
                        arthasGUID = arthas->GetGUID();
                        arthas->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        arthas->SetReactState(REACT_PASSIVE);
                        arthas->SetWalk(true);
                        arthas->GetMotionMaster()->MovePoint(0, 3737.374756f, 3564.841309f, 477.433014f);
                    }

                    if (Creature* talbot = me->SummonCreature(NPC_COUNSELOR_TALBOT, 3747.23f, 3614.936f, 473.321f, 4.462012f, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 120000))
                    {
                        talbotGUID = talbot->GetGUID();
                        talbot->SetWalk(true);
                        talbot->GetMotionMaster()->MovePoint(0, 3738.000977f, 3568.882080f, 477.433014f);
                    }

                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H);
                    me->SetWalk(false);
                    break;
                case 4:
                    SetEscortPaused(true);
                    phase = 7;
                    break;
            }
        }

        void UpdateEscortAI(uint32 diff) override
        {
            npc_escortAI::UpdateEscortAI(diff);

            if (arthasInPosition && talbotInPosition)
            {
                phase = 1;
                arthasInPosition = false;
                talbotInPosition = false;
            }

            if (arlosInPosition && leryssaInPosition)
            {
                arlosInPosition   = false;
                leryssaInPosition = false;
                Talk(SAY_THASSARIAN_1);
                SetEscortPaused(false);
            }

            if (phaseTimer <= diff)
            {
                Creature* talbot = ObjectAccessor::GetCreature(*me, talbotGUID);
                Creature* arthas = ObjectAccessor::GetCreature(*me, arthasGUID);

                switch (phase)
                {
                    case 1:
                        if (talbot)
                            talbot->SetStandState(UNIT_STAND_STATE_KNEEL);

                        phaseTimer = 3000;
                        ++phase;
                        break;
                    case 2:
                        if (talbot)
                        {
                            talbot->UpdateEntry(NPC_PRINCE_VALANAR);
                            me->setFaction(1974);
                            talbot->setFaction(974);
                            talbot->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            talbot->SetReactState(REACT_PASSIVE);
                        }

                        phaseTimer = 4000;
                        ++phase;
                        break;
                    case 3:
                        if (talbot)
                            TalkToParty(talbot, SAY_TALBOT_1);

                        phaseTimer = 10000;
                        ++phase;
                        break;
                    case 4:
                        if (arthas)
                            TalkToParty(arthas, SAY_LICH_1);

                        phaseTimer = 10000;
                        ++phase;
                        break;
                    case 5:
                        if (talbot)
                            TalkToParty(talbot, SAY_TALBOT_2);

                        phaseTimer = 2000;
                        ++phase;
                        break;
                    case 6:
                        if (Creature* arlos = me->SummonCreature(NPC_GENERAL_ARLOS, 3745.527100f, 3615.655029f, 473.321533f, 4.447805f, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 120000))
                        {
                            arlosGUID = arlos->GetGUID();
                            arlos->SetWalk(true);
                            arlos->GetMotionMaster()->MovePoint(0, 3735.570068f, 3572.419922f, 477.441010f);
                        }

                        if (Creature* leryssa = me->SummonCreature(NPC_LERYSSA, 3749.654541f, 3614.959717f, 473.323486f, 4.524959f, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 120000))
                        {
                            leryssaGUID = leryssa->GetGUID();
                            leryssa->SetWalk(true);
                            leryssa->SetReactState(REACT_PASSIVE);
                            leryssa->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            leryssa->GetMotionMaster()->MovePoint(0, 3741.969971f, 3571.439941f, 477.441010f);
                        }

                        phaseTimer = 2000;
                        phase = 0;
                        break;
                    case 7:
                        if (arthas)
                        {
                            me->SetFacingToObject(arthas);
                            arthas->SetFacingToObject(me);
                        }

                        Talk(SAY_THASSARIAN_2);
                        phaseTimer = 7000;
                        ++phase;
                        break;
                    case 8:
                        if (talbot && arthas)
                        {
                            talbot->SetStandState(UNIT_STAND_STATE_STAND);
                            TalkToParty(arthas, SAY_LICH_2);
                        }

                        phaseTimer = 15000;
                        ++phase;
                        break;
                    case 9:
                        Talk(SAY_THASSARIAN_3);
                        phaseTimer = 12000;
                        ++phase;
                        break;
                    case 10:
                        if (talbot)
                            TalkToParty(talbot, SAY_TALBOT_3);

                        phaseTimer = 8000;
                        ++phase;
                        break;
                    case 11:
                        if (arthas)
                            TalkToParty(arthas, SAY_LICH_3);

                        phaseTimer = 10000;
                        ++phase;
                        break;
                    case 12:
                        if (talbot)
                            TalkToParty(talbot, SAY_TALBOT_4);

                        phaseTimer = 2000;
                        ++phase;
                        break;
                    case 13:
                        if (arthas)
                            arthas->DespawnOrUnsummon();
                        
						phaseTimer = 1000;
                        ++phase;
                        break;
                    case 14:
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                        if (talbot)
                        {
                            talbot->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            talbot->SetReactState(REACT_AGGRESSIVE);
                            talbot->CastSpell(me, SPELL_SHADOW_BOLT, false);
                        }
                        else
                            me->Kill(me);

                        phaseTimer = 1500;
                        ++phase;
                        break;
                    case 15:
                        if (talbot)
                            AttackStart(talbot);

                        phase = 0;
                        break;
                    case 16:
                        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
                        phaseTimer = 20000;
                        ++phase;
                        break;
                    case 17:
                        SetEscortPaused(false);
                        JustDied(me);
                        phaseTimer = 0;
                        phase = 0;
                        break;
                    case 18:
                        Talk(SAY_THASSARIAN_4);
                        phaseTimer = 5000;
                        ++phase;
                        break;
                    case 19:
                        if (Creature* leryssa = ObjectAccessor::GetCreature(*me, leryssaGUID))
                            TalkToParty(leryssa, SAY_LERYSSA_2);

                        phaseTimer = 10000;
                        ++phase;
                        break;
                    case 20:
                        Talk(SAY_THASSARIAN_5);
                        phaseTimer = 10000;
                        ++phase;
                        break;
                    case 21:
                        if (Creature* leryssa = ObjectAccessor::GetCreature(*me, leryssaGUID))
                            TalkToParty(leryssa, SAY_LERYSSA_3);

                        phaseTimer = 10000;
                        ++phase;
                        break;
                    case 22:
                        (SAY_THASSARIAN_6);
                        phaseTimer = 10000;
                        ++phase;
                        break;
                    case 23:
                        if (Creature* leryssa = ObjectAccessor::GetCreature(*me, leryssaGUID))
                            TalkToParty(leryssa, SAY_LERYSSA_4);

                        phaseTimer = 10000;
                        ++phase;
                        break;
                    case 24:
                        Talk(SAY_THASSARIAN_7);
                        phaseTimer = 1000;
                        phase = 16;
                        break;
                }
            }
            else
                phaseTimer -= diff;
        }

        void DoAction(int32 action)
        {
            if (action == -1)
            {
                Creature* leryssa = ObjectAccessor::GetCreature(*me, leryssaGUID);
                Creature* arlos = ObjectAccessor::GetCreature(*me, arlosGUID);

                if (!leryssa || !arlos)
                    return;

                TalkToParty(leryssa, SAY_LERYSSA_1);
                arlos->DespawnOrUnsummon();
                leryssa->RemoveAura(SPELL_STUN);
                leryssa->ClearUnitState(UNIT_STATE_STUNNED);
                leryssa->SetWalk(false);
                me->SetFacingToObject(leryssa);
                leryssa->GetMotionMaster()->MovePoint(1, me->GetNearPosition(2.0f, me->GetRelativeAngle(leryssa)));

                if (Player* player = GetPlayerForEscort())
                    player->RewardPlayerAndGroupAtEvent(28189, player);
            }
            else
            {
                phaseTimer = 1500;
                phase = 18;
            }
        }
    };

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (player->GetQuestStatus(QUEST_LAST_RITES) == QUEST_STATUS_INCOMPLETE && creature->GetAreaId() == 4128)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_T, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();

        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF + 1:
                ENSURE_AI(npc_escortAI, (creature->AI()))->StartEscortCopy(true, false, player->GetGUID());
                break;
        }

        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_thassarianAI(creature);
    }
};

/*######
## npc_image_lich_king
######*/

class npc_image_lich_king : public CreatureScript
{
public:
    npc_image_lich_king() : CreatureScript("npc_image_lich_king") { }

    struct npc_image_lich_kingAI : public ScriptedAI
    {
        npc_image_lich_kingAI(Creature* creature) : ScriptedAI(creature) { }
        
        void MovementInform(uint32 uiType, uint32 /*uiId*/) override
        {
            if (uiType != POINT_MOTION_TYPE)
                return;

            if (me->IsSummon())
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    ENSURE_AI(npc_thassarian::npc_thassarianAI, summoner->ToCreature()->AI())->arthasInPosition = true;
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_image_lich_kingAI(creature);
    }
};

/*######
## npc_general_arlos
######*/

class npc_general_arlos : public CreatureScript
{
public:
    npc_general_arlos() : CreatureScript("npc_general_arlos") { }

    struct npc_general_arlosAI : public ScriptedAI
    {
        npc_general_arlosAI(Creature* creature) : ScriptedAI(creature) { }

        void MovementInform(uint32 uiType, uint32 /*uiId*/) override
        {
            if (uiType != POINT_MOTION_TYPE)
                return;

            me->AddUnitState(UNIT_STATE_STUNNED);
            me->CastSpell(me, SPELL_STUN, true);
            if (me->IsSummon())
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    ENSURE_AI(npc_thassarian::npc_thassarianAI, summoner->ToCreature()->AI())->arlosInPosition = true;
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_general_arlosAI(creature);
    }
};

/*######
## npc_counselor_talbot
######*/

enum CounselorTalbot
{
    SPELL_DEFLECTION    = 51009,
    SPELL_SOUL_BLAST    = 50992,
};

class npc_counselor_talbot : public CreatureScript
{
public:
    npc_counselor_talbot() : CreatureScript("npc_counselor_talbot") { }

    struct npc_counselor_talbotAI : public ScriptedAI
    {
        npc_counselor_talbotAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
        }

        void Initialize()
        {
            shadowBoltTimer = urand(5000, 12000);
            deflectionTimer = urand(20000, 25000);
            soulBlastTimer = urand(12000, 18000);
        }
        
        uint32 shadowBoltTimer;
        uint32 deflectionTimer;
        uint32 soulBlastTimer;

        void Reset() override
        {
            Initialize();
        }

        void MovementInform(uint32 uiType, uint32 /*uiId*/) override
        {
            if (uiType != POINT_MOTION_TYPE)
                return;

            if (me->IsSummon())
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    ENSURE_AI(npc_thassarian::npc_thassarianAI, summoner->ToCreature()->AI())->talbotInPosition = true;
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (me->GetAreaId() == 4125)
            {
                if (shadowBoltTimer <= diff)
                {
                    DoCastVictim(SPELL_SHADOW_BOLT);
                    shadowBoltTimer = urand(5000, 12000);
                } else shadowBoltTimer -= diff;

                if (deflectionTimer <= diff)
                {
                    DoCastVictim(SPELL_DEFLECTION);
                    deflectionTimer = urand(20000, 25000);
                } else deflectionTimer -= diff;

                if (soulBlastTimer <= diff)
                {
                    DoCastVictim(SPELL_SOUL_BLAST);
                    soulBlastTimer  = urand(12000, 18000);
                } else soulBlastTimer -= diff;
            }

            DoMeleeAttackIfReady();
       }

       void JustDied(Unit* killer) override
       {
            if (me->IsSummon())
                if (Unit* owner = me->ToTempSummon()->GetSummoner())
                    if (Creature* thassarian = owner->ToCreature())
                        thassarian->AI()->DoAction(-1);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_counselor_talbotAI(creature);
    }
};

/*######
## npc_leryssa
######*/

class npc_leryssa : public CreatureScript
{
public:
    npc_leryssa() : CreatureScript("npc_leryssa") { }

    struct npc_leryssaAI : public ScriptedAI
    {
        npc_leryssaAI(Creature* creature) : ScriptedAI(creature)
        {
            creature->RemoveStandFlags(UNIT_STAND_STATE_SIT);
        }
        
        void MovementInform(uint32 type, uint32 id) override
        {
            if (type != POINT_MOTION_TYPE)
                return;

            if (id == 0)
            {
                me->CastSpell(me, SPELL_STUN, true);

                if (me->IsSummon())
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        ENSURE_AI(npc_thassarian::npc_thassarianAI, summoner->GetAI())->leryssaInPosition = true;
            }
            else if (id == 1)
            {
                me->SetStandState(UNIT_STAND_STATE_KNEEL);

                if (me->IsSummon())
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    {
                        summoner->SetStandState(UNIT_STAND_STATE_KNEEL);

                        if (summoner->ToCreature() && summoner->ToCreature()->IsAIEnabled())
                            summoner->ToCreature()->AI()->DoAction(-2);
                    }
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_leryssaAI(creature);
    }
};

/*######
## npc_beryl_sorcerer
######*/

enum BerylSorcerer
{
    NPC_CAPTURED_BERYL_SORCERER         = 25474,
    NPC_LIBRARIAN_DONATHAN              = 25262,

    SPELL_ARCANE_CHAINS                 = 45611,
    SPELL_COSMETIC_CHAINS               = 45632,
    SPELL_COSMETIC_ENSLAVE_CHAINS_SELF  = 45631,

    SPELL_FROSTBOLT                     = 9672,
    SPELL_BLINK                         = 50648,

    EVENT_FROSTBOLT                     = 1,
    EVENT_BLINK                         = 2,
    EVENT_CHECK_DIST                    = 3,

    EMOTE_CAN_BE_CAPTURED               = 0
};

class npc_beryl_sorcerer : public CreatureScript
{
public:
    npc_beryl_sorcerer() : CreatureScript("npc_beryl_sorcerer") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), bEmote(false) {}

        bool bEmote;
        EventMap events;

        void Reset() override
        {
            bEmote = false;
            events.Reset();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (!bEmote && me->HealthBelowPctDamaged(50, damage))
            {
                Talk(0);
                bEmote = true;
            }
        }

        void SpellHit(Unit* pCaster, const SpellInfo* pSpell) override
        {
            if (HealthBelowPct(50) && pSpell->Id == SPELL_ARCANE_CHAINS && pCaster->GetTypeId() == TYPEID_PLAYER)
            {
                me->AttackStop();
                events.Reset();

                if (Creature* captured = me->SummonCreature(NPC_CAPTURED_BERYL_SORCERER, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 120000))
                {
                    captured->SetOwnerGUID(pCaster->GetGUID());
                    captured->GetMotionMaster()->MoveFollow(pCaster, PET_FOLLOW_DIST, PET_FOLLOW_DIST);
                    captured->CastSpell(captured, SPELL_COSMETIC_ENSLAVE_CHAINS_SELF, true);
                    captured->m_Events.AddEvent(new DelayEventCastSpell(captured, SPELL_COSMETIC_CHAINS, pCaster->GetGUID()), captured->m_Events.CalculateTime(1000));
                }

                me->DespawnOrUnsummon();
            }
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_FROSTBOLT, 0);
            events.ScheduleEvent(EVENT_BLINK, 10000);
            events.ScheduleEvent(EVENT_CHECK_DIST, 0);
        }

        void ExecuteEvent(uint32 eventId)
        {
            switch (eventId)
            {
                case EVENT_FROSTBOLT:
                    DoCastVictim(SPELL_FROSTBOLT);
                    events.ScheduleEvent(EVENT_FROSTBOLT, urand(3000, 5000));
                    break;
                case EVENT_BLINK:
                    if (SelectTarget(SELECT_TARGET_RANDOM, 0, ATTACK_DISTANCE))
                        DoCast(SPELL_BLINK);
                    events.ScheduleEvent(EVENT_BLINK, 20000);
                    break;
                case EVENT_CHECK_DIST:
                    if (!SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f) || me->GetPower(POWER_MANA) < 500)
                        SetCombatMovement(true);
                    else
                        SetCombatMovement(false);
                    events.ScheduleEvent(EVENT_CHECK_DIST, 2000);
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
            {
                ExecuteEvent(eventId);
                return;
            }

            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class npc_captured_beryl_sorcerer : public CreatureScript
{
public:
    npc_captured_beryl_sorcerer() : CreatureScript("npc_captured_beryl_sorcerer") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), despawned(false) { }

        bool despawned;

        void MoveInLineOfSight(Unit* who) override
        {
            if (!despawned && who->GetEntry() == NPC_LIBRARIAN_DONATHAN && me->IsWithinDistInMap(who, INTERACTION_DISTANCE))
            {
                if (Player* const player = me->GetCharmerOrOwnerPlayerOrPlayerItself())
                    player->KilledMonsterCredit(NPC_CAPTURED_BERYL_SORCERER);

                me->SetWalk(true);
                me->DespawnOrUnsummon(3000);
                despawned = true;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

/*######
## npc_imprisoned_beryl_sorcerer
######*/
enum ImprisionedBerylSorcerer
{
    SPELL_NEURAL_NEEDLE             = 45634,

    NPC_IMPRISONED_BERYL_SORCERER   = 25478,

    SAY_IMPRISIONED_BERYL_1         = 0,
    SAY_IMPRISIONED_BERYL_2         = 1,
    SAY_IMPRISIONED_BERYL_3         = 2,
    SAY_IMPRISIONED_BERYL_4         = 3,
    SAY_IMPRISIONED_BERYL_5         = 4,
    SAY_IMPRISIONED_BERYL_6         = 5,
    SAY_IMPRISIONED_BERYL_7         = 6
};

class npc_imprisoned_beryl_sorcerer : public CreatureScript
{
public:
    npc_imprisoned_beryl_sorcerer() : CreatureScript("npc_imprisoned_beryl_sorcerer") { }

    struct npc_imprisoned_beryl_sorcererAI : public ScriptedAI
    {
        npc_imprisoned_beryl_sorcererAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
        }

        void Initialize()
        {
            rebuff = 0;
        }

        uint32 rebuff;

        void Reset() override
        {
            if (me->GetReactState() != REACT_PASSIVE)
                me->SetReactState(REACT_PASSIVE);

            Initialize();
        }

        void UpdateAI(uint32 diff) override
        {
            UpdateVictim();

            if (rebuff <= diff)
            {
                if (!me->HasAura(SPELL_COSMETIC_ENSLAVE_CHAINS_SELF))
                {
                    DoCast(me, SPELL_COSMETIC_ENSLAVE_CHAINS_SELF);
                }
                rebuff = 180000;
            }
            else
                rebuff -= diff;

            DoMeleeAttackIfReady();
        }

        void SpellHit(Unit* unit, const SpellInfo* spell) override
        {
            if (spell->Id == SPELL_NEURAL_NEEDLE && unit->GetTypeId() == TYPEID_PLAYER)
                if (Player* player = unit->ToPlayer())
                    GotStinged(player->GetGUID());
        }

        void GotStinged(ObjectGuid casterGUID)
        {
            if (Player* caster = ObjectAccessor::GetPlayer(*me, casterGUID))
            {
                uint32 step = caster->GetAuraCount(SPELL_NEURAL_NEEDLE) + 1;
                switch (step)
                {
                    case 1:
                        Talk(SAY_IMPRISIONED_BERYL_1);
                        break;
                    case 2:
                        Talk(SAY_IMPRISIONED_BERYL_2, caster);
                        break;
                    case 3:
                        Talk(SAY_IMPRISIONED_BERYL_3);
                        break;
                    case 4:
                        Talk(SAY_IMPRISIONED_BERYL_4);
                        break;
                    case 5:
                        Talk(SAY_IMPRISIONED_BERYL_5);
                        break;
                    case 6:
                        Talk(SAY_IMPRISIONED_BERYL_6, caster);
                        break;
                    case 7:
                        Talk(SAY_IMPRISIONED_BERYL_7);
                        caster->KilledMonsterCredit(NPC_IMPRISONED_BERYL_SORCERER);
                        break;
                }
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_imprisoned_beryl_sorcererAI(creature);
    }
};

/*######
## npc_mootoo_the_younger
######*/
enum MootooTheYounger
{
    SAY_1                       = 0,
    SAY_2                       = 1,
    SAY_3                       = 2,
    SAY_4                       = 3,
    SAY_5                       = 4,

    NPC_MOOTOO_THE_YOUNGER      = 25504,
    QUEST_ESCAPING_THE_MIST     = 11664
};

class npc_mootoo_the_younger : public CreatureScript
{
public:
    npc_mootoo_the_younger() : CreatureScript("npc_mootoo_the_younger") { }

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_ESCAPING_THE_MIST)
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
            creature->SetStandState(UNIT_STAND_STATE_STAND);
            creature->AI()->Talk(SAY_1, player);
            ENSURE_AI(npc_escortAI, (creature->AI()))->Start(true, false, player->GetGUID());
        }
        return true;
    }

    struct npc_mootoo_the_youngerAI : public npc_escortAI
    {
        npc_mootoo_the_youngerAI(Creature* creature) : npc_escortAI(creature) { }

        void Reset() override
        {
            SetDespawnAtFar(false);
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (Player* player=GetPlayerForEscort())
                player->FailQuest(QUEST_ESCAPING_THE_MIST);
        }

        void WaypointReached(uint32 waypointId) override
        {
            Player* player = GetPlayerForEscort();
            if (!player)
                return;

            switch (waypointId)
            {
                case 10:
                    me->HandleEmoteCommand(EMOTE_ONESHOT_EXCLAMATION);
                    Talk(SAY_2);
                    break;
                case 12:
                    Talk(SAY_3);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_LOOT);
                    break;
                case 16:
                    Talk(SAY_4);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_EXCLAMATION);
                    break;
                case 20:
                    me->SetPhaseMask(1, true);
                    Talk(SAY_5);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_EXCLAMATION);
                    player->GroupEventHappens(QUEST_ESCAPING_THE_MIST, me);
                    SetRun(true);
                    break;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_mootoo_the_youngerAI(creature);
    }
};

/*######
## npc_bonker_togglevolt
######*/

enum BonkerTogglevolt
{
    NPC_BONKER_TOGGLEVOLT   = 25589,
    QUEST_GET_ME_OUTA_HERE  = 11673,

    SAY_BONKER_1            = 0,
    SAY_BONKER_2            = 1
};

class npc_bonker_togglevolt : public CreatureScript
{
public:
    npc_bonker_togglevolt() : CreatureScript("npc_bonker_togglevolt") { }

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_GET_ME_OUTA_HERE)
            ENSURE_AI(npc_escortAI, (creature->AI()))->StartEscortCopy(true, true, player->GetGUID(), quest);

        return true;
    }

    struct npc_bonker_togglevoltAI : public npc_escortAI
    {
        npc_bonker_togglevoltAI(Creature* creature) : npc_escortAI(creature)
        {
            Bonker_agro = 0;
        }

        void Reset() override
        {
            Bonker_agro = 0;
        }

        void OnEscortStart() override
        {
            if (Player* player = GetPlayerForEscort())
                Talk(SAY_BONKER_2, player);

            me->SetStandState(UNIT_STAND_STATE_STAND);
        }

        void JustDied(Unit* killer) override
        {
            if (Player* player = GetPlayerForEscort())
                player->FailQuest(QUEST_GET_ME_OUTA_HERE);

            npc_escortAI::JustDied(killer);
        }

        void UpdateEscortAI(uint32 /*diff*/) override
        {
            if (GetAttack() && UpdateVictim())
            {
                if (Bonker_agro == 0)
                {
                    Talk(SAY_BONKER_1);
                    Bonker_agro++;
                }

                DoMeleeAttackIfReady();
            }
            else
                Bonker_agro = 0;
        }

        void WaypointReached(uint32 waypointId) override
        {
            Player* player = GetPlayerForEscort();
            if (!player)
                return;

            switch (waypointId)
            {
                case 29:
                    player->GroupEventHappens(QUEST_GET_ME_OUTA_HERE, me);
                    break;
            }
        }

        uint32 Bonker_agro;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_bonker_togglevoltAI(creature);
    }
};

/*######
## Help Those That Cannot Help Themselves, Quest 11876
######*/

enum HelpThemselves
{
    QUEST_CANNOT_HELP_THEMSELVES            = 11876,
    NPC_TRAPPED_MAMMOTH_CALF                = 25850,
    SPELL_FEIGN_DEATH                       = 58806
};

class npc_trapped_mammoth_calf : public CreatureScript
{
public:
    npc_trapped_mammoth_calf() : CreatureScript("npc_trapped_mammoth_calf") { }

    struct npc_trapped_mammoth_calfAI : public ScriptedAI
    {
        npc_trapped_mammoth_calfAI(Creature* creature) : ScriptedAI(creature), timer(0) {}

        uint32 timer;

        void UpdateAI(uint32 diff) override
        {
            if (timer)
            {
                if (timer <= diff)
                {
                    Talk(0);
                    me->DespawnOrUnsummon(10000);
                    timer = 0;
                }
                else
                    timer -= diff;
            }
        }

        void DoAction(int32 param) override
        {
            timer = 1500;
            me->SetStandState(UNIT_STAND_STATE_STAND);
            if (Player* player = me->SelectNearestPlayer(10.0f))
                me->SetFacingToObject(player);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_trapped_mammoth_calfAI(creature);
    }
};

/*######
## Quest 11653: Hah... You're Not So Big Now!
######*/

enum NotSoBig
{
    QUEST_YOU_RE_NOT_SO_BIG_NOW                   = 11653,
    SPELL_AURA_NOTSOBIG_1                         = 45672,
    SPELL_AURA_NOTSOBIG_2                         = 45673,
    SPELL_AURA_NOTSOBIG_3                         = 45677,
    SPELL_AURA_NOTSOBIG_4                         = 45681
};

class npc_magmoth_crusher : public CreatureScript
{
public:
    npc_magmoth_crusher() : CreatureScript("npc_magmoth_crusher") { }

    struct npc_magmoth_crusherAI : public ScriptedAI
    {
        npc_magmoth_crusherAI(Creature* creature) : ScriptedAI(creature) { }

        void JustDied(Unit* killer) override
        {
            Player* player = killer->ToPlayer();
            if (!player)
                return;

            if (player->GetQuestStatus(QUEST_YOU_RE_NOT_SO_BIG_NOW) == QUEST_STATUS_INCOMPLETE &&
                (me->HasAura(SPELL_AURA_NOTSOBIG_1) || me->HasAura(SPELL_AURA_NOTSOBIG_2) ||
                me->HasAura(SPELL_AURA_NOTSOBIG_3) || me->HasAura(SPELL_AURA_NOTSOBIG_4)))
            {
                Quest const* qInfo = sObjectMgr->GetQuestTemplate(QUEST_YOU_RE_NOT_SO_BIG_NOW);
                if (qInfo)
                    player->KilledMonsterCredit(qInfo->RequiredNpcOrGo[0]);
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_magmoth_crusherAI(creature);
    }
};

/*######
## Help Those That Cannot Help Themselves, Quest 11876
######*/

enum Valiancekeepcannons
{
    GO_VALIANCE_KEEP_CANNON_1                     = 187560,
    GO_VALIANCE_KEEP_CANNON_2                     = 188692
};

class npc_valiance_keep_cannoneer : public CreatureScript
{
public:
    npc_valiance_keep_cannoneer() : CreatureScript("npc_valiance_keep_cannoneer") { }

    struct npc_valiance_keep_cannoneerAI : public ScriptedAI
    {
        npc_valiance_keep_cannoneerAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
        }

        void Initialize()
        {
            uiTimer = urand(13000, 18000);
        }

        uint32 uiTimer;

        void Reset() override
        {
            Initialize();
        }

        void UpdateAI(uint32 diff) override
        {
            if (uiTimer <= diff)
            {
                me->HandleEmoteCommand(EMOTE_ONESHOT_KNEEL);
                GameObject* pCannon = me->FindNearestGameObject(GO_VALIANCE_KEEP_CANNON_1, 10);
                if (!pCannon)
                    pCannon = me->FindNearestGameObject(GO_VALIANCE_KEEP_CANNON_2, 10);
                if (pCannon)
                    pCannon->Use(me);
                uiTimer = urand(13000, 18000);
            }
            else uiTimer -= diff;

            if (!UpdateVictim())
                return;
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_valiance_keep_cannoneerAI(creature);
    }
};

/*******************************************************
 * npc_warmage_coldarra
 *******************************************************/

enum Spells
{
    SPELL_TRANSITUS_SHIELD_BEAM = 48310
};

enum NPCs
{
    NPC_TRANSITUS_SHIELD_DUMMY   = 27306,
    NPC_WARMAGE_HOLLISTER        = 27906,
    NPC_WARMAGE_CALANDRA         = 27173,
    NPC_WARMAGE_WATKINS          = 27904
};

class npc_warmage_coldarra : public CreatureScript
{
public:
    npc_warmage_coldarra() : CreatureScript("npc_warmage_coldarra") { }

    struct npc_warmage_coldarraAI : public ScriptedAI
    {
        npc_warmage_coldarraAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
        }

        void Initialize()
        {
            m_uiTimer = 0;
        }

        uint32 m_uiTimer;                 //Timer until recast

        void Reset() override
        {
            Initialize();
        }

        void EnterCombat(Unit* /*who*/) override { }

        void AttackStart(Unit* /*who*/) override { }

        void UpdateAI(uint32 uiDiff) override
        {
            if (m_uiTimer <= uiDiff)
            {
                std::list<Creature*> orbList;
                GetCreatureListWithEntryInGrid(orbList, me, NPC_TRANSITUS_SHIELD_DUMMY, 32.0f);

                switch (me->GetEntry())
                {
                    case NPC_WARMAGE_HOLLISTER:
                    {
                        if (!orbList.empty())
                        {
                            for (std::list<Creature*>::const_iterator itr = orbList.begin(); itr != orbList.end(); ++itr)
                            {
                                if (Creature* pOrb = *itr)
                                    if (pOrb->GetPositionY() > 6680)
                                        DoCast(pOrb, SPELL_TRANSITUS_SHIELD_BEAM);
                            }
                        }
                        m_uiTimer = urand(90000, 120000);
                    }
                        break;
                    case NPC_WARMAGE_CALANDRA:
                    {
                        if (!orbList.empty())
                        {
                            for (std::list<Creature*>::const_iterator itr = orbList.begin(); itr != orbList.end(); ++itr)
                            {
                                if (Creature* pOrb = *itr)
                                    if ((pOrb->GetPositionY() < 6680) && (pOrb->GetPositionY() > 6630))
                                        DoCast(pOrb, SPELL_TRANSITUS_SHIELD_BEAM);
                            }
                        }
                        m_uiTimer = urand(90000, 120000);
                    }
                        break;
                    case NPC_WARMAGE_WATKINS:
                    {
                        if (!orbList.empty())
                        {
                            for (std::list<Creature*>::const_iterator itr = orbList.begin(); itr != orbList.end(); ++itr)
                            {
                                if (Creature* pOrb = *itr)
                                    if (pOrb->GetPositionY() < 6630)
                                        DoCast(pOrb, SPELL_TRANSITUS_SHIELD_BEAM);
                            }
                        }
                        m_uiTimer = urand(90000, 120000);
                    }
                        break;
                }
            }
            else m_uiTimer -= uiDiff;

            ScriptedAI::UpdateAI(uiDiff);

            if (!UpdateVictim())
                return;
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_warmage_coldarraAI(creature);
    }
};

/*######
## npc_hidden_cultist
######*/

enum HiddenCultist
{
    SPELL_SHROUD_OF_THE_DEATH_CULTIST           = 46077, //not working
    SPELL_RIGHTEOUS_VISION                      = 46078, //player aura

    QUEST_THE_HUNT_IS_ON                        = 11794,

    GOSSIP_TEXT_SALTY_JOHN_THORPE               = 12529,
    GOSSIP_TEXT_GUARD_MITCHELSS                 = 12530,
    GOSSIP_TEXT_TOM_HEGGER                      = 12528,

    NPC_TOM_HEGGER                              = 25827,
    NPC_SALTY_JOHN_THORPE                       = 25248,
    NPC_GUARD_MITCHELLS                         = 25828,

    SAY_HIDDEN_CULTIST_1                        = 0,
    SAY_HIDDEN_CULTIST_2                        = 1,
    SAY_HIDDEN_CULTIST_3                        = 2,
    SAY_HIDDEN_CULTIST_4                        = 3
};

const char* GOSSIP_ITEM_TOM_HEGGER = "What do you know about the Cult of the Damned?";
const char* GOSSIP_ITEM_GUARD_MITCHELLS = "How long have you worked for the Cult of the Damned?";
const char* GOSSIP_ITEM_SALTY_JOHN_THORPE = "I have a reason to believe you're involved in the cultist activity";

class npc_hidden_cultist : public CreatureScript
{
public:
    npc_hidden_cultist() : CreatureScript("npc_hidden_cultist") { }

    struct npc_hidden_cultistAI : public ScriptedAI
    {
        npc_hidden_cultistAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
            uiEmoteState = creature->GetUInt32Value(UNIT_NPC_EMOTESTATE);
            uiNpcFlags = creature->GetUInt32Value(UNIT_NPC_FLAGS);
        }

        void Initialize()
        {
            uiEventTimer = 0;
            uiEventPhase = 0;

            uiPlayerGUID.Clear();
        }

        uint32 uiEmoteState;
        uint32 uiNpcFlags;

        uint32 uiEventTimer;
        uint8 uiEventPhase;

        ObjectGuid uiPlayerGUID;

        void Reset() override
        {
            if (uiEmoteState)
                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, uiEmoteState);

            if (uiNpcFlags)
                me->SetUInt32Value(UNIT_NPC_FLAGS, uiNpcFlags);

            Initialize();

            DoCast(SPELL_SHROUD_OF_THE_DEATH_CULTIST);

            me->RestoreFaction();
        }

        void DoAction(int32 /*iParam*/) override
        {
            me->StopMoving();
            me->SetUInt32Value(UNIT_NPC_FLAGS, 0);
            if (Player* player = ObjectAccessor::GetPlayer(*me, uiPlayerGUID))
                me->SetFacingToObject(player);
            uiEventTimer = 3000;
            uiEventPhase = 1;
        }

        void SetGUID(ObjectGuid uiGuid, int32 /*iId*/) override
        {
            uiPlayerGUID = uiGuid;
        }

        void AttackPlayer()
        {
            me->setFaction(14);
            if (Player* player = ObjectAccessor::GetPlayer(*me, uiPlayerGUID))
                AttackStart(player);
        }

        void UpdateAI(uint32 uiDiff) override
        {
            if (uiEventTimer && uiEventTimer <= uiDiff)
            {
                switch (uiEventPhase)
                {
                    case 1:
                        switch (me->GetEntry())
                        {
                            case NPC_SALTY_JOHN_THORPE:
                                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                                Talk(SAY_HIDDEN_CULTIST_1);
                                uiEventTimer = 5000;
                                uiEventPhase = 2;
                                break;
                            case NPC_GUARD_MITCHELLS:
                                Talk(SAY_HIDDEN_CULTIST_2);
                                uiEventTimer = 5000;
                                uiEventPhase = 2;
                                break;
                            case NPC_TOM_HEGGER:
                                Talk(SAY_HIDDEN_CULTIST_3, uiPlayerGUID);
                                uiEventTimer = 5000;
                                uiEventPhase = 2;
                                break;
                        }
                        break;
                    case 2:
                        switch (me->GetEntry())
                        {
                            case NPC_SALTY_JOHN_THORPE:
                                Talk(SAY_HIDDEN_CULTIST_4);
                                if (Player* player = ObjectAccessor::GetPlayer(*me, uiPlayerGUID))
                                    me->SetFacingToObject(player);
                                uiEventTimer = 3000;
                                uiEventPhase = 3;
                                break;
                            case NPC_GUARD_MITCHELLS:
                            case NPC_TOM_HEGGER:
                                AttackPlayer();
                                uiEventPhase = 0;
                                break;
                        }
                        break;
                    case 3:
                        if (me->GetEntry() == NPC_SALTY_JOHN_THORPE)
                        {
                            AttackPlayer();
                            uiEventPhase = 0;
                        }
                        break;
                }
            }else uiEventTimer -= uiDiff;

            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_hidden_cultistAI(creature);
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        uint32 uiGossipText = 0;
        const char* charGossipItem;

        switch (creature->GetEntry())
        {
            case NPC_TOM_HEGGER:
                uiGossipText = GOSSIP_TEXT_TOM_HEGGER;
                charGossipItem = GOSSIP_ITEM_TOM_HEGGER;
                break;
            case NPC_SALTY_JOHN_THORPE:
                uiGossipText = GOSSIP_TEXT_SALTY_JOHN_THORPE;
                charGossipItem = GOSSIP_ITEM_SALTY_JOHN_THORPE;
                break;
            case NPC_GUARD_MITCHELLS:
                uiGossipText = GOSSIP_TEXT_GUARD_MITCHELSS;
                charGossipItem = GOSSIP_ITEM_GUARD_MITCHELLS;
                break;
            default:
                charGossipItem = "";
                return false;
        }

        if (player->HasAura(SPELL_RIGHTEOUS_VISION) && player->GetQuestStatus(QUEST_THE_HUNT_IS_ON) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, charGossipItem, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF+1);

        if (creature->IsVendor())
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_VENDOR, GOSSIP_TEXT_BROWSE_GOODS, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_TRADE);

        player->SEND_GOSSIP_MENU(uiGossipText, creature->GetGUID());

        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();

        if (action == GOSSIP_ACTION_INFO_DEF+1)
        {
            player->CLOSE_GOSSIP_MENU();
            creature->AI()->SetGUID(player->GetGUID());
            creature->AI()->DoAction(1);
        }

        if (action == GOSSIP_ACTION_TRADE)
            player->GetSession()->SendListInventory(creature->GetGUID());

        return true;
    }
};

class npc_springing_the_trap_dummy : public CreatureScript
{
public:
    npc_springing_the_trap_dummy() : CreatureScript("npc_springing_the_trap_dummy") {}

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }

    enum
    {
        SPELL_RAELORASZ_SPARK = 62272,

        QUEST_SPRINGING_THE_TRAP = 11969,

        GO_SIGNAL_FIRE = 194151,
        GO_SIGNAL_FIRE_LIT = 194152,

        NPC_KERISTRASZA = 26237,
    };

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

        void SpellHit(Unit* who, SpellInfo const* spellinfo) override
        {
            if (Player* player = who->ToPlayer())
            {
                if (player->GetQuestStatus(QUEST_SPRINGING_THE_TRAP) != QUEST_STATUS_INCOMPLETE)
                    return;

                if (GameObject* go = me->FindNearestGameObject(GO_SIGNAL_FIRE, 10.0f))
                {
                    player->SummonCreature(NPC_KERISTRASZA, 4105.4916f, 7080.8364f, 196.4729f, 3.0178f, TEMPSUMMON_TIMED_DESPAWN, 180000);
                    me->SummonGameObject(GO_SIGNAL_FIRE_LIT, go->GetPositionX(), go->GetPositionY(), go->GetPositionZ(), go->GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f, 20);
                    go->SetRespawnTime(20);
                    go->UpdateObjectVisibility();
                }
            }
        }
    };
};

const float KeristrazaWPPath[16][3] =
{
    { 4038.010f, 7108.311f, 200.068f },
    { 3957.166f, 7137.429f, 297.912f },
    { 3828.683f, 7135.479f, 450.784f },
    { 3701.921f, 7085.209f, 528.636f },
    { 3675.455f, 7000.187f, 570.269f },
    { 3707.583f, 6930.508f, 573.547f },
    { 3740.682f, 6854.155f, 578.440f },
    { 3859.815f, 6857.917f, 609.786f },
    { 3915.415f, 6883.603f, 615.872f },
    { 3939.255f, 6961.012f, 617.157f },
    { 3922.314f, 7027.900f, 618.888f },
    { 3852.143f, 7041.591f, 621.997f },
    { 3807.703f, 6991.318f, 617.169f },
    { 3813.132f, 6926.734f, 577.167f },
    { 3862.917f, 6777.606f, 409.281f },
    { 3917.089f, 6586.710f, 169.919f }
};

Position const positions[6] =
{
    { 4063.6800f, 7083.6700f, 167.9820f, 0.0000f }, // Landing
    { 4034.1342f, 7089.9243f, 167.5948f, 3.7336f }, // Saragosa SP
    { 4042.4431f, 7086.6552f, 168.2161f, 0.0000f }, // Near Saragosa
    { 3813.1590f, 6886.0940f, 541.6880f, 4.4360f }, // Malygos SP
    { 3802.7089f, 6527.1308f, 175.5717f, 1.5013f }, // Taxi End
    { 3724.2475f, 6551.1367f, 242.6087f, 5.9855f }  // Malygos Dest
};

Position const soldierSP[3] =
{
    { 3780.5850f, 6961.8910f, 615.3891f, 0.0000f }, // Soldier SP1
    { 3694.5910f, 6905.6240f, 588.2004f, 0.0000f }, // Soldier SP2
    { 3715.5990f, 6790.9090f, 576.1764f, 0.0000f }, // Soldier SP3
};

class npc_springing_the_trap_keristraza : public CreatureScript
{
public:
    npc_springing_the_trap_keristraza() : CreatureScript("npc_springing_the_trap_keristraza") {}

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), waiting(false) {}

        enum
        {
            TALK_0                  = 0,
            TALK_1                  = 1,
            TALK_2                  = 2,
            TALK_3                  = 3,
            TALK_4                  = 4,
            TALK_5                  = 5,
            TALK_6                  = 6,

            EVENT_TALK_1            = 1,
            EVENT_TALK_2,
            EVENT_MOVE_1,
            EVENT_TALK_3,
            EVENT_BURN_SARAGOSA,
            EVENT_TALK_4,
            EVENT_TALK_5,
            EVENT_TAXI_BEGIN,
            EVENT_TAXI_DONE,
            EVENT_LANCE,
            EVENT_MALYGOS_TELEPORT,

            QUEST_STT               = 11969,
            NPC_STT_CREDIT          = 26237,

            NPC_CORPSE_OF_SARAGOSA  = 26299,
            NPC_SOLDIER             = 24769,
            NPC_MALYGOS             = 26310,

            SPELL_FIRE_BREATH       = 31962,
            SPELL_FIRE_CORPSE       = 39199,
            SPELL_TAXI              = 46814,
            SPELL_FIREBALL_PERIODIC = 65185,
            SPELL_MALYGOS_PERIODIC  = 65137,
            SPELL_MALYGOS_SHAKE     = 46853,
            SPELL_FROSTBOLT         = 61461,
            SPELL_ICE_BLOCK         = 56644,
            SPELL_MALYGOS_TELEPORT  = 65137
        };

        bool waiting;
        EventMap events;
        ObjectGuid malygosGUID;

        void IsSummonedBy(Unit* summoner) override
        {
            me->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, summoner->GetGUID());
            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);

            me->GetMotionMaster()->MoveLand(0, positions[0]);
            events.ScheduleEvent(EVENT_TALK_1, me->GetSplineDuration() + 3000);
        }

        void UpdateAI(uint32 diff) override
        {
            if (waiting)
            {
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                {
                    if (!summoner->IsInFlight())
                    {
                        if (Creature* ancient = me->FindNearestCreature(25707, 40.0f))  // Magic-bound Ancient spawned on-top of the taxi end positions
                            ancient->DespawnOrUnsummon();

                        me->SetVisible(false);
                        events.ScheduleEvent(EVENT_TAXI_DONE, 6000);
                        waiting = false;
                        return;
                    }
                }

                return;
            }

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                if (!me->IsSummon())
                    return;

                Unit* summoner = me->ToTempSummon()->GetSummoner();

                if (!summoner)
                {
                    me->DespawnOrUnsummon();
                    return;
                }

                switch (eventId)
                {
                    case EVENT_TALK_1:
                        me->SetFacingToObject(summoner);
                        Talk(TALK_0, summoner);
                        events.ScheduleEvent(EVENT_TALK_2, 7000);
                        break;
                    case EVENT_TALK_2:
                        Talk(TALK_1, summoner);
                        events.ScheduleEvent(EVENT_MOVE_1, 5000);
                        break;
                    case EVENT_MOVE_1:
                        me->SummonCreature(NPC_CORPSE_OF_SARAGOSA, positions[1], TEMPSUMMON_TIMED_DESPAWN, 30000);
                        me->GetMotionMaster()->MoveSplinePoint(positions[2]);
                        events.ScheduleEvent(EVENT_TALK_3, me->GetSplineDuration() + 5000);
                        break;
                    case EVENT_TALK_3:
                        Talk(TALK_2, summoner);
                        events.ScheduleEvent(EVENT_BURN_SARAGOSA, 4000);
                        break;
                    case EVENT_BURN_SARAGOSA:
                        DoCast(SPELL_FIRE_BREATH);

                        if (Creature* saragosa = me->FindNearestCreature(NPC_CORPSE_OF_SARAGOSA, 10.0f))
                            me->AddAura(SPELL_FIRE_CORPSE, saragosa);

                        events.ScheduleEvent(EVENT_TALK_4, 6000);
                        break;
                    case EVENT_TALK_4:
                        Talk(TALK_3, summoner);
                        events.ScheduleEvent(EVENT_TALK_5, 8000);
                        break;
                    case EVENT_TALK_5:
                        me->SetFacingToObject(summoner);
                        Talk(TALK_4, summoner);
                        events.ScheduleEvent(EVENT_TAXI_BEGIN, 3000);
                        break;
                    case EVENT_TAXI_BEGIN:
                        if (summoner->GetTypeId() == TYPEID_PLAYER && summoner->ToPlayer()->GetQuestStatus(QUEST_STT) == QUEST_STATUS_INCOMPLETE)
                        {
                            if (!me->IsWithinDist(summoner, 20.0f))
                            {
                                if (me->IsWithinDist(summoner, 50.0f))
                                {
                                    summoner->NearTeleportTo(positions[1]);
                                    events.ScheduleEvent(EVENT_TAXI_BEGIN, 1000);
                                }
                                else
                                    me->DespawnOrUnsummon();

                                return;
                            }

                            summoner->ToPlayer()->KilledMonsterCredit(NPC_STT_CREDIT);
                            summoner->CastSpell(summoner, SPELL_TAXI, true);
                        }
                        else
                            return;

                        if (auto const malygos = me->SummonCreature(NPC_MALYGOS, positions[3]))
                        {
                            malygosGUID = malygos->GetGUID();
                            malygos->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, summoner->GetGUID());
                            malygos->CastSpell(malygos, SPELL_MALYGOS_PERIODIC, true);
                        }

                        for (uint8 i = 0; i < 3; i++)
                            if (Creature* soldier = me->SummonCreature(NPC_SOLDIER, soldierSP[i]))
                            {
                                soldier->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, summoner->GetGUID());
                                soldier->CastSpell(soldier, SPELL_FIREBALL_PERIODIC, true);
                                soldier->SetDisableGravity(true);
                                soldier->SetCanFly(true);
                                soldier->GetMotionMaster()->MoveSplinePath(i, true, false, 0.0f, true);
                            }

                        me->NearTeleportTo(positions[4]);
                        me->SetVisible(false);
                        waiting = true;
                        break;
                    case EVENT_TAXI_DONE:
                        Talk(TALK_5, summoner);
                        me->RemoveAllMinionsByEntry(NPC_SOLDIER);
                        me->CastSpell(me, SPELL_ICE_BLOCK, false);
                        summoner->CastSpell(summoner, SPELL_MALYGOS_SHAKE, true);

                        if (auto const malygos = ObjectAccessor::GetCreature(*me, malygosGUID))
                        {
                            malygos->RemoveAurasDueToSpell(SPELL_MALYGOS_PERIODIC);
                            malygos->GetMotionMaster()->MoveSplinePoint(positions[5], 18.0f, false, true, (Unit*)0, positions[5].GetOrientation());
                            malygos->CastSpell(me, SPELL_FROSTBOLT, false);
                            malygos->m_Events.AddEvent(new DelayEventCastSpell(malygos, SPELL_FROSTBOLT, me->GetGUID()), malygos->m_Events.CalculateTime(malygos->GetSplineDuration() / 2));
                            events.ScheduleEvent(EVENT_LANCE, malygos->GetSplineDuration() + 250);
                        }
                        break;
                    case EVENT_LANCE:
                        if (auto const malygos = ObjectAccessor::GetCreature(*me, malygosGUID))
                        {
                            malygos->CastSpell(me, SPELL_FROSTBOLT, false);
                            malygos->m_Events.AddEvent(new DelayEventTalkTo(malygos, TALK_0, summoner->GetGUID(), false), malygos->m_Events.CalculateTime(2000));
                            me->m_Events.AddEvent(new DelayEventTalkTo(me, TALK_6, summoner->GetGUID(), false), me->m_Events.CalculateTime(8000));
                        }
                        events.ScheduleEvent(EVENT_MALYGOS_TELEPORT, 12000);
                        break;
                    case EVENT_MALYGOS_TELEPORT:
                        if (auto const malygos = ObjectAccessor::GetCreature(*me, malygosGUID))
                        {
                            malygos->CastSpell(me, SPELL_MALYGOS_TELEPORT, false);
                            malygos->DespawnOrUnsummon(1000);
                            me->DespawnOrUnsummon(1000);
                        }
                        break;
                }
            }
        }
    };
};

class npc_flyint_carpet_qmcr : public CreatureScript
{
public:
    npc_flyint_carpet_qmcr() : CreatureScript("npc_flyint_carpet_qmcr") {}

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_flyint_carpet_qmcrAI(creature);
    }

    enum
    {
        ACTION_DONE = 1,
        SPELL_RIDE_CARPET = 45603,
        QUEST_MAGIC_CARPET_RIDE = 11636
    };

    struct npc_flyint_carpet_qmcrAI : public VehicleAI
    {
        npc_flyint_carpet_qmcrAI(Creature* creature) : VehicleAI(creature) {}

        void IsSummonedBy(Unit* summoner) override
        {
            summoner->CastSpell(me, SPELL_RIDE_CARPET, false);
        }

        void PassengerBoarded(Unit* who, int8 seatId, bool apply) override
        {
            if (apply && who->GetTypeId() == TYPEID_PLAYER)
            {
                if (apply)
                {
                    me->GetMotionMaster()->MoveSplinePath(1, true, false, 19.3f);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DONE), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                }
            }
        }

        void DoAction(int32 actionId) override
        {
            if (actionId == ACTION_DONE)
            {
                if (auto vehicle = me->GetVehicleKit())
                {
                    if (auto p = vehicle->GetPassenger(0))
                    {
                        if (Player* passenger = p->ToPlayer())
                        {
                            if (passenger->GetQuestStatus(QUEST_MAGIC_CARPET_RIDE) == QUEST_STATUS_INCOMPLETE)
                                passenger->CompleteQuest(QUEST_MAGIC_CARPET_RIDE);

                            vehicle->RemoveAllPassengers();
                            me->DespawnOrUnsummon(2 * IN_MILLISECONDS);
                        }
                    }
                }
            }
        }
    };
};

class npc_yanni_qmcr : public CreatureScript
{
public:
    npc_yanni_qmcr() : CreatureScript("npc_yanni_qmcr") {}

    enum
    {
        SPELL_CALL_OF_THE_CARPET = 45600
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_yanni_qmcrAI(creature);
    }

    struct npc_yanni_qmcrAI : public ScriptedAI
    {
        npc_yanni_qmcrAI(Creature* creature) : ScriptedAI(creature) {}

        void sGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
        {
            player->PlayerTalkClass->ClearMenus();

            if (gossipListId == 0)
                 player->CastSpell(player, SPELL_CALL_OF_THE_CARPET, false);
        }
    };
};

class go_mammoth_trap : public GameObjectScript
{
public:
    go_mammoth_trap() : GameObjectScript("go_mammoth_trap") { }

    bool OnGossipHello(Player* player, GameObject* go) override
    {
        if (player->GetQuestStatus(QUEST_CANNOT_HELP_THEMSELVES) != QUEST_STATUS_INCOMPLETE)
            return false;

        if (Creature* mammoth = go->FindNearestCreature(25850, 10.0f))
        {
            go->UseDoorOrButton();
            mammoth->AI()->DoAction(0);
            player->KilledMonsterCredit(NPC_TRAPPED_MAMMOTH_CALF);
        }

        return true;
    }
};

enum WindsoulTotemAura
{
    SPELL_WINDSOUL_CREDT = 46378
};

class spell_windsoul_totem_aura : public SpellScriptLoader
{
public:
    spell_windsoul_totem_aura() : SpellScriptLoader("spell_windsoul_totem_aura") { }

    class spell_windsoul_totem_aura_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_windsoul_totem_aura_AuraScript);

        void OnRemove(AuraEffect const*, AuraEffectHandleModes)
        {
            if (GetTarget()->isDead())
                if (Unit* caster = GetCaster())
                    caster->CastSpell(NULL, SPELL_WINDSOUL_CREDT);
        }

        void Register() override
        {
            OnEffectRemove += AuraEffectRemoveFn(spell_windsoul_totem_aura_AuraScript::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new spell_windsoul_totem_aura_AuraScript();
    }
};

const Position NerubanSP[9]
{
    {2593.4f, 6046.29f, 150.617f, 0.258117f},
    { 2588.25f, 6028.48f, 148.069f, 0.544001f },
    { 2598.72f, 6036.51f, 134.885f, 0.657884f },
    { 2575.45f, 6088.62f, 134.353f, 0.577773f },
    { 2590.62f, 6084.33f, 133.82f, 0.0177827f },
    { 2579.34f, 6084.49f, 153.248f, 0.481172f },
    { 2571.33f, 6085.63f, 125.866f, 0.190569f },
    { 2583.78f, 6084.59f, 130.829f, 4.62414f },
    { 2601.12f, 6075.59f, 157.176f, 0.1945f },
};

const Position NerubanFP[18]
{
    {2696.5f, 6096.78f, 75.7796f, 0.655292f},
    { 2692.43f, 6091.02f, 75.4526f, 5.7541f },
    { 2693.42f, 6082.51f, 74.482f, 0.00733924f },
    { 2693.36f, 6077.27f, 74.482f, 0.136931f },
    { 2696.18f, 6068.89f, 73.9857f, 0.231178f },
    { 2707.47f, 6064.76f, 73.682f, 0.403966f },
    { 2702.06f, 6068.1f, 73.1258f, 0.953745f },
    { 2698.46f, 6076.76f, 71.3075f, 0.817086f },
    { 2702.71f, 6078.87f, 74.4819f, 0.462871f },
    { 2701.7f, 6084.64f, 77.2694f, 1.00872f },
    { 2698.52f, 6090.6f, 75.0079f, 0.682782f },
    { 2708.68f, 6076.09f, 75.0175f, 0.443235f },
    { 2687.22f, 6083.22f, 72.8714f, 0.537483f },
    { 2692.5f, 6074.2f, 71.1684f, 0.419673f },
    { 2696.58f, 6066.85f, 70.7796f, 0.254739f },
    { 2704.93f, 6063.79f, 69.2108f, 0.338777f },
    { 2715.37f, 6071.24f, 71.1926f, 1.00479f },
    { 2704.61f, 6073.4f, 72.1255f, 0.415746f },
};

const Position ItrixSP = { 2605.12f, 6046.65f, 143.691f, 0.310634f };

const Position ItrixFP = { 2697.57f, 6078.65f, 82.5621f, 0.554892f };

enum
{
    ACTION_START_ENCOUNTER  = -1,
};

const float ItrixArea[7][2] =
{
    { 2713.49f, 6083.16f },
    { 2695.21f, 6081.42f },
    { 2679.62f, 6077.86f },
    { 2657.58f, 6074.20f },
    { 2634.14f, 6068.87f },
    { 2606.89f, 6062.26f },
    { 2584.56f, 6056.96f },
};

class npc_borean_tundra_warsong_captain : public CreatureScript
{
    public:
        npc_borean_tundra_warsong_captain() : CreatureScript("npc_borean_tundra_warsong_captain") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public LandAttackerAI
        {
            creature_script_impl(Creature* creature) : LandAttackerAI(creature) { }

            enum
            {
                ACTION_SUMMON_NERUBAN   = 1,
                ACTION_SUMMON_ITHRIX    = 2,

                NPC_NERUBAR             = 25451,
                NPC_ITRIX               = 25453,

                AREA_QUEST_ITHRIX       = 11632,
            };

            EventMap events;

            void InitializeAI()
            {
                for (uint8 i = 0; i < 7; ++i)
                    me->GetMap()->SetActiveArea(AREA_QUEST_ITHRIX, ItrixArea[i][0], ItrixArea[i][1], 25.f);

                Reset();
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_NERUBAN), me->m_Events.CalculateTime(0), true, DEFAULT_BASIC_EVENT_ID);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_ITHRIX), me->m_Events.CalculateTime(300000), true, DEFAULT_BASIC_EVENT_ID);
            }

            void Reset()
            {
                events.Reset();
            }

            void SummonNerubars()
            {
                uint8 summonIndex[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8 };
                std::random_shuffle(summonIndex, summonIndex + 9);

                uint8 attackIndex[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 };
                std::random_shuffle(attackIndex, attackIndex + 18);

                uint8 count = urand(5, 9);

                for (uint8 i = 0; i < count; ++i)
                {
                    if (Creature* neruban = me->SummonCreature(NPC_NERUBAR, NerubanSP[summonIndex[i]], TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT_NOT_RESET, 30000))
                    {
                        neruban->SetHomePosition(NerubanFP[summonIndex[i]]);
                        neruban->GetMotionMaster()->MoveSplinePoint(NerubanFP[summonIndex[i]], 10.f, true, true);
                        neruban->m_Events.AddEvent(new DelayEventDoAction(neruban, ACTION_START_ENCOUNTER), neruban->m_Events.CalculateTime(neruban->GetSplineDuration()), true, DEFAULT_BASIC_EVENT_ID);
                        neruban->DespawnOrUnsummon(150000);
                    }
                }
            }

            void ActionSummonItrix()
            {
                if (Creature* itrix = me->SummonCreature(NPC_ITRIX, ItrixSP, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT_NOT_RESET, 30000))
                {
                    itrix->SetHomePosition(ItrixFP);
                    itrix->GetMotionMaster()->MoveSplinePoint(ItrixFP, 10.f, true, true);
                    itrix->m_Events.AddEvent(new DelayEventDoAction(itrix, ACTION_START_ENCOUNTER), itrix->m_Events.CalculateTime(itrix->GetSplineDuration()), true, DEFAULT_BASIC_EVENT_ID);
                    itrix->DespawnOrUnsummon(300000);
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_SUMMON_ITHRIX:
                        ActionSummonItrix();
                        SummonNerubars();
                        me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_NERUBAN), me->m_Events.CalculateTime(300000), true, DEFAULT_BASIC_EVENT_ID);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_ITHRIX), me->m_Events.CalculateTime(600000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_SUMMON_NERUBAN:
                        SummonNerubars();
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_NERUBAN), me->m_Events.CalculateTime(urand(30000, 40000)), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_borean_tundra_nerubar_sky_darkener : public CreatureScript
{
    public:
        npc_borean_tundra_nerubar_sky_darkener() : CreatureScript("npc_borean_tundra_nerubar_sky_darkener") { }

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
                EVENT_VENOM_SPIT    = 45577,
                EVENT_WEB_BOLT      = 45587,

                SPELL_VENOM_SPIT    = 45577,
                SPELL_WEB_BOLT      = 45587,
            };

            EventMap events;

            void InitializeAI()
            {
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                SetCombatMovement(false);
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_START_ENCOUNTER && me->IsSummon())
                {
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                    std::list<Creature*> marksmans;
                    me->GetCreatureListWithEntryInGrid(marksmans, 25244, 30.f);

                    for (auto marksman : marksmans)
                    {
                        me->CombatStart(marksman);
                        me->AddThreat(marksman, 0.f);
                        marksman->AddThreat(me, 0.f);
                    }
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_VENOM_SPIT, urand(0, 2000));
                events.ScheduleEvent(EVENT_WEB_BOLT, urand(3000, 10000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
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
                        case EVENT_VENOM_SPIT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.f))
                                    DoCast(target, SPELL_VENOM_SPIT);

                                events.ScheduleEvent(EVENT_VENOM_SPIT, urand(2000, 3000));
                            }
                            break;
                        case EVENT_WEB_BOLT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.f))
                                    DoCast(target, SPELL_WEB_BOLT);

                                events.ScheduleEvent(EVENT_WEB_BOLT, urand(10000, 20000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_borean_tundra_ithrix_the_harvester : public CreatureScript
{
    public:
        npc_borean_tundra_ithrix_the_harvester() : CreatureScript("npc_borean_tundra_ithrix_the_harvester") { }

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
                EVENT_VENOM_SPIT        = 45592,
                EVENT_STINGER_RAGE      = 34392,
                EVENT_POISON_STINGER    = 25748,

                SPELL_VENOM_SPIT        = 45592,
                SPELL_STINGER_RAGE      = 34392,
                SPELL_POISON_STINGER    = 25748,
                SPELL_ITHRIXS_CARAPACE  = 45593,
            };

            EventMap events;

            void InitializeAI()
            {
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                SetCombatMovement(false);
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_START_ENCOUNTER && me->IsSummon())
                {
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                    std::list<Creature*> marksmans;
                    me->GetCreatureListWithEntryInGrid(marksmans, 25244, 30.f);

                    for (auto marksman : marksmans)
                    {
                        me->CombatStart(marksman);
                        me->AddThreat(marksman, 0.f);
                        marksman->AddThreat(me, std::numeric_limits<float>::max());
                    }
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_VENOM_SPIT, urand(1000, 3000));
                events.ScheduleEvent(EVENT_POISON_STINGER, urand(1000, 3000));
                events.ScheduleEvent(EVENT_STINGER_RAGE, urand(4000, 8000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_ITHRIXS_CARAPACE, me->GetGUID()), me->m_Events.CalculateTime(me->GetSplineDuration() + 500));
                me->DespawnOrUnsummon(30000);
            }

            void UpdateAI(uint32 diff)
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
                        case EVENT_VENOM_SPIT:
                            DoCastAOE(SPELL_VENOM_SPIT);
                            events.ScheduleEvent(EVENT_VENOM_SPIT, urand(4000, 8000));
                            break;
                        case EVENT_STINGER_RAGE:
                            DoCast(SPELL_STINGER_RAGE);
                            events.ScheduleEvent(EVENT_STINGER_RAGE, urand(8000, 12000));
                            break;
                        case EVENT_POISON_STINGER:
                            DoCastVictim(SPELL_POISON_STINGER);
                            events.ScheduleEvent(EVENT_POISON_STINGER, 2500);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_borean_tundra_warsong_marksman : public CreatureScript
{
    public:
        npc_borean_tundra_warsong_marksman() : CreatureScript("npc_borean_tundra_warsong_marksman") { }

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
                EVENT_SHOOT     = 1,
            };

            EventMap events;

            void InitializeAI()
            {
                SetCombatMovement(false);
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void AttackStart(Unit* who)
            {
                bool melee = me->IsWithinMeleeRange(who);
                me->Attack(who, melee);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_SHOOT, urand(0, 3000));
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
                            if (me->GetDistance(caster) <= 30.f)
                            {
                                AttackStart(caster);
                                return caster;
                            }
                        }
                    }
                }

                auto const& threatlist = me->getThreatManager().getThreatList();

                for (auto i = threatlist.begin(); i != threatlist.end(); ++i)
                {
                    if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                    {
                        if (me->GetDistance(target) <= 30.f)
                        {
                            AttackStart(target);
                            return target;
                        }
                    }
                }

                EnterEvadeMode();
                return NULL;
            }

            bool UpdateVictim()
            {
                if (!me->IsInCombat())
                    return false;

                return SelectVictim();
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_SHOOT)
                {
                    if (Unit* victim = me->GetVictim())
                    {
                        if (!me->IsWithinMeleeRange(victim))
                        {
                            if (me->HasUnitState(UNIT_STATE_MELEE_ATTACKING))
                            {
                                me->ClearUnitState(UNIT_STATE_MELEE_ATTACKING);
                                me->SendMeleeAttackStart(victim->GetGUID());
                            }

                            me->CastSpell(victim, 16496, false);
                        }
                        else
                        {
                            if (!me->HasUnitState(UNIT_STATE_MELEE_ATTACKING))
                            {
                                me->AddUnitState(UNIT_STATE_MELEE_ATTACKING);
                                me->SendMeleeAttackStart(victim->GetGUID());
                            }
                        }
                    }

                    events.ScheduleEvent(EVENT_SHOOT, urand(2000, 3000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_borean_tundra_jenny : public CreatureScript
{
public:
    npc_borean_tundra_jenny() : CreatureScript("npc_borean_tundra_jenny") { }

private:
    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), state(0) { }

        enum
        {
            SPELL_CRATES_CARRIED        = 46338,
            SPELL_DROP_CRATES           = 46342,
            SPELL_GIVE_JENNY_CREDIT     = 46358,

            ENTRY_FEZZIX_GEARTWIST      = 25849,

            STATE_CARRYING              = 1,
            STATE_DROPPED,
            STATE_DELIVERED
        };

        void InitializeAI() override
        {
            DoCast(SPELL_CRATES_CARRIED);
            state = STATE_CARRYING;
        }

        void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (state == STATE_CARRYING)
            {
                state = STATE_DROPPED;
                DoCast(SPELL_DROP_CRATES);
                me->DespawnOrUnsummon(5000);
            }
        }

        void MoveInLineOfSight(Unit* who) override
        {
            if (who->GetEntry() == ENTRY_FEZZIX_GEARTWIST && who->IsWithinDist(me, 15.0f) && state == STATE_CARRYING)
            {
                state = STATE_DELIVERED;
                DoCast(SPELL_GIVE_JENNY_CREDIT);
                me->DespawnOrUnsummon(2000);
            }
        }

        void UpdateAI(uint32 diff) { }

    private:
        uint8 state;
    };
};

enum
{
    QUEST_FOOLISH_ENDEAVORS     = 11705,

    ENTRY_VARIDUS               = 25618,
    ENTRY_NECROLORD             = 25730,
    ENTRY_SAURFANG              = 25751,
    ENTRY_ABERRATION            = 25625,
    ENTRY_INFESTED_PRISONER     = 25624,

    SPELL_ON_GETRYS_QUEST       = 45924,
    SPELL_STEALTH               = 34189,
    SPELL_SHADOW_PRISON         = 45922,
    SPELL_RELEASE_ABERRATIONS   = 45949,
    SPELL_SAURFANGS_RAGE        = 45950,
    SPELL_SHIELD_OF_SUFFERING   = 45908,

    EVENT_SHADOW_PRISON         = 1,
    EVENT_SUMMON_NECROLORD,
    EVENT_VARIDUS_TALK_2,
    EVENT_VARIDUS_TALK_3,
    EVENT_VARIDUS_TALK_4,
    EVENT_VARIDUS_TALK_5,
    EVENT_VARIDUS_TALK_6,
    EVENT_NECROLORD_TURN,
    EVENT_SAURFANG_TALK_0,
    EVENT_SAURFANG_TALK_1,
    EVENT_SAURFANG_TALK_2,
    EVENT_SAURFANG_TALK_3,
    EVENT_VARIDUS_TALK_8, 
    EVENT_SAURFANG_TALK_4,
    EVENT_VARIDUS_TALK_9,
    EVENT_RELEASE_ABERRATIONS,
    EVENT_DONE,
    EVENT_SAURFANG_TALK_7
};

Position const varidusSP = { 3106.8195f, 6550.8989f, 80.0383f, 5.6041f };
Position const varidusMP = { 3119.97f, 6539.04f, 80.1591f,  3.899726f };
Position const necrolordSP = { 3137.51f, 6532.55f, 80.4014f, 2.28042f };
Position const necrolordMP = { 3120.6052f, 6543.9804f, 79.9090f, 0.0f };

class npc_shadowstalker_getry : public CreatureScript
{
public:
    npc_shadowstalker_getry() : CreatureScript("npc_shadowstalker_getry") { }

private:
    struct creature_script_impl : public npc_escortAI
    {
        creature_script_impl(Creature* creature) : npc_escortAI(creature) { }

        void InitializeAI() override
        {
            JustRespawned();
        }

        void JustRespawned() override
        {
            npc_escortAI::JustRespawned();

            if (!varidusGUID.IsEmpty())
                DespawnCreature(varidusGUID);

            if (Creature* varidus = me->SummonCreature(ENTRY_VARIDUS, varidusSP))
            {
                varidus->GetMotionMaster()->MoveRandom(10.0f);
                varidusGUID = varidus->GetGUID();
                varidus->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
            }
        }

        void sQuestAccept(Player* player, Quest const* quest) override
        {
            if (quest->GetQuestId() == QUEST_FOOLISH_ENDEAVORS)
            {
                Start(true, false, player->GetGUID(), quest);

                Talk(0, player);
                me->m_Events.AddEvent(new DelayEventTalkTo(me, 1, player->GetGUID(), false), me->m_Events.CalculateTime(5000));
                SetDelay(5000);

                if (Creature* varidus = ObjectAccessor::GetCreature(*me, varidusGUID))
                {
                    varidus->StopMovingAndDisableMovementGenerators();
                    varidus->GetMotionMaster()->MoveSplinePoint(varidusMP, 0.0f, true, false, (Unit*)0, varidusMP.GetOrientation());
                }

                if (Player* player = GetPlayerForEscort())
                    DoCast(player, SPELL_ON_GETRYS_QUEST);

                std::list<Creature*> prisoners;
                me->GetCreatureListWithEntryInGrid(prisoners, ENTRY_INFESTED_PRISONER, 150.0f);
                if (!prisoners.empty())
                    for (auto& prisoner : prisoners)
                        prisoner->Respawn();

                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
            }
        }   

        void WaypointReached(uint32 id) override
        {
            switch (id)
            {
                case 8:
                    DoCast(SPELL_STEALTH);
                    break;
                case 9:
                    if (Creature* varidus = ObjectAccessor::GetCreature(*me, varidusGUID))
                        if (Player* player = GetPlayerForEscort())
                        {
                            varidus->SetFacingToObject(player);
                            varidus->AI()->Talk(0);
                        }
                    break;
                case 10:
                    if (Creature* varidus = ObjectAccessor::GetCreature(*me, varidusGUID))
                        me->SetFacingToObject(varidus);

                    SetEscortPaused(true);
                    events.ScheduleEvent(EVENT_SHADOW_PRISON, 2000);
                    break;
            }
        }

        void ExecuteEvent(uint32 eventId)
        {
            Player* player = GetPlayerForEscort();

            if (!player)
                return;

            switch (eventId)
            {
                case EVENT_SHADOW_PRISON:
                    if (Creature* varidus = ObjectAccessor::GetCreature(*me, varidusGUID))
                        varidus->AI()->Talk(1);

                    player->CastSpell(player, SPELL_SHADOW_PRISON, true);
                    DoCast(SPELL_SHADOW_PRISON);
                    me->RemoveAurasDueToSpell(SPELL_STEALTH);
                    events.ScheduleEvent(EVENT_SUMMON_NECROLORD, 1000);
                    break;
                case EVENT_SUMMON_NECROLORD:
                    if (Creature* necrolord = me->SummonCreature(ENTRY_NECROLORD, necrolordSP))
                    {
                        saurfangGUID = necrolord->GetGUID();
                        necrolord->SetHomePosition(necrolordMP);
                        necrolord->GetMotionMaster()->MoveSplinePoint(necrolordMP);
                        events.ScheduleEvent(EVENT_VARIDUS_TALK_2, necrolord->GetSplineDuration());
                    }
                    break;
                case EVENT_VARIDUS_TALK_2:
                    if (Creature* varidus = ObjectAccessor::GetCreature(*me, varidusGUID))
                        varidus->AI()->Talk(2);

                    if (Creature* saurfang = ObjectAccessor::GetCreature(*me, saurfangGUID))
                        saurfang->SetFacingToObject(player);

                    events.ScheduleEvent(EVENT_VARIDUS_TALK_3, 4000);
                    break;
                case EVENT_VARIDUS_TALK_3:
                    if (Creature* varidus = ObjectAccessor::GetCreature(*me, varidusGUID))
                        varidus->AI()->Talk(3);

                    events.ScheduleEvent(EVENT_VARIDUS_TALK_4, 4000);
                    break;
                case EVENT_VARIDUS_TALK_4:
                    if (Creature* varidus = ObjectAccessor::GetCreature(*me, varidusGUID))
                        varidus->AI()->Talk(4);

                    events.ScheduleEvent(EVENT_VARIDUS_TALK_5, 4000);
                    break;
                case EVENT_VARIDUS_TALK_5:
                    if (Creature* varidus = ObjectAccessor::GetCreature(*me, varidusGUID))
                        varidus->AI()->Talk(5);

                    events.ScheduleEvent(EVENT_VARIDUS_TALK_6, 5000);
                    break;
                case EVENT_VARIDUS_TALK_6:
                    if (Creature* varidus = ObjectAccessor::GetCreature(*me, varidusGUID))
                    {
                        if (Creature* saurfang = ObjectAccessor::GetCreature(*me, saurfangGUID))
                            varidus->SetFacingToObject(saurfang);

                        varidus->AI()->Talk(6, player);
                    }

                    events.ScheduleEvent(EVENT_NECROLORD_TURN, 5000);
                    break;
                case EVENT_NECROLORD_TURN:
                    if (Creature* varidus = ObjectAccessor::GetCreature(*me, varidusGUID))
                    {
                        if (Creature* saurfang = ObjectAccessor::GetCreature(*me, saurfangGUID))
                        {
                            saurfang->SetFacingToObject(varidus);
                            saurfang->UpdateEntry(ENTRY_SAURFANG);
                        }

                        varidus->AI()->Talk(7);
                    }

                    events.ScheduleEvent(EVENT_SAURFANG_TALK_0, 2000);
                    break;
                case EVENT_SAURFANG_TALK_0:
                    if (Creature* saurfang = ObjectAccessor::GetCreature(*me, saurfangGUID))
                        saurfang->AI()->Talk(0);

                    events.ScheduleEvent(EVENT_SAURFANG_TALK_1, 4000);
                    break;
                case EVENT_SAURFANG_TALK_1:
                    if (Creature* saurfang = ObjectAccessor::GetCreature(*me, saurfangGUID))
                    {
                        saurfang->SetFacingToObject(player);
                        saurfang->AI()->Talk(1, player);
                    }

                    events.ScheduleEvent(EVENT_SAURFANG_TALK_2, 4000);
                    break;
                case EVENT_SAURFANG_TALK_2:
                    if (Creature* saurfang = ObjectAccessor::GetCreature(*me, saurfangGUID))
                    {
                        if (Creature* varidus = ObjectAccessor::GetCreature(*me, varidusGUID))
                            saurfang->SetFacingToObject(varidus);

                        saurfang->AI()->Talk(2);
                    }

                    events.ScheduleEvent(EVENT_SAURFANG_TALK_3, 4000);
                    break;
                case EVENT_SAURFANG_TALK_3:
                    if (Creature* saurfang = ObjectAccessor::GetCreature(*me, saurfangGUID))
                        saurfang->AI()->Talk(3);

                    events.ScheduleEvent(EVENT_VARIDUS_TALK_8, 5000);
                    break;
                case EVENT_VARIDUS_TALK_8:
                    if (Creature* varidus = ObjectAccessor::GetCreature(*me, varidusGUID))
                        varidus->AI()->Talk(8);

                    events.ScheduleEvent(EVENT_SAURFANG_TALK_4, 4000);
                    break;
                case EVENT_SAURFANG_TALK_4:
                    if (Creature* saurfang = ObjectAccessor::GetCreature(*me, saurfangGUID))
                        saurfang->AI()->Talk(4);

                    events.ScheduleEvent(EVENT_VARIDUS_TALK_9, 4000);
                    break;
                case EVENT_VARIDUS_TALK_9:
                    if (Creature* varidus = ObjectAccessor::GetCreature(*me, varidusGUID))
                        varidus->AI()->Talk(9);

                    events.ScheduleEvent(EVENT_RELEASE_ABERRATIONS, 2000);
                    break;
                case EVENT_RELEASE_ABERRATIONS:
                    if (Creature* varidus = ObjectAccessor::GetCreature(*me, varidusGUID))
                    {
                        varidus->AI()->Talk(10);
                        varidus->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
                        varidus->RemoveAurasDueToSpell(SPELL_SHIELD_OF_SUFFERING);
                        varidus->CastSpell(varidus, SPELL_RELEASE_ABERRATIONS);
                    }

                    if (Creature* saurfang = ObjectAccessor::GetCreature(*me, saurfangGUID))
                    {
                        saurfang->AI()->Talk(5);
                        saurfang->m_Events.AddEvent(new DelayEventTalkTo(saurfang, 6, ObjectGuid::Empty, false), saurfang->m_Events.CalculateTime(10000));
                        saurfang->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                        saurfang->CastSpell(saurfang, SPELL_SAURFANGS_RAGE);
                        saurfang->SetDisplayId(23033);
                    }

                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);

                    me->RemoveAurasDueToSpell(SPELL_SHADOW_PRISON);
                    player->RemoveAurasDueToSpell(SPELL_SHADOW_PRISON);

                    SetDelay(20000);
                    SetEscortPaused(false);
                    break;
                case EVENT_DONE:
                    if (Creature* saurfang = ObjectAccessor::GetCreature(*me, saurfangGUID))
                    {
                        saurfang->SetFacingToObject(me);
                        me->SetFacingToObject(saurfang);
                    }

                    Talk(3);
                    events.ScheduleEvent(EVENT_SAURFANG_TALK_7, 5000);
                    break;
                case EVENT_SAURFANG_TALK_7:
                    if (Creature* saurfang = ObjectAccessor::GetCreature(*me, saurfangGUID))
                    {
                        saurfang->SetFacingToObject(player);
                        saurfang->AI()->Talk(7);
                        saurfang->DespawnOrUnsummon(5000);
                    }
                    break;
            }
        }

        void UpdateEscortAI(uint32 diff) override
        {
            events.Update(diff);
            
            if (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent(eventId);

            npc_escortAI::UpdateEscortAI(diff);
        }

        void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/) override
        {
            if (summoned->GetEntry() == ENTRY_VARIDUS)
            {
                if (Player* player = GetPlayerForEscort())
                    player->GroupEventHappens(QUEST_FOOLISH_ENDEAVORS, me);

                if (Creature* saurfang = ObjectAccessor::GetCreature(*me, saurfangGUID))
                {
                    saurfang->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                    saurfang->AI()->EnterEvadeMode();
                }
                
                std::list<Creature*> aberrations;
                GetCreatureListWithEntryInGrid(aberrations, me, ENTRY_ABERRATION, 200.0f);
                if (!aberrations.empty())
                    for (Creature* aberration : aberrations)
                        aberration->DespawnOrUnsummon();

                Talk(2);
                events.ScheduleEvent(EVENT_DONE, 5000);
            }
        }

    private:
        ObjectGuid varidusGUID;
        ObjectGuid saurfangGUID;
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class npc_varidus_the_flenser : public CreatureScript
{
public:
    npc_varidus_the_flenser() : CreatureScript("npc_varidus_the_flenser") { }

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
            SPELL_SHADOW_NOVA           = 32711,
            SPELL_SHIELD                = 50329,

            EVENT_SHADOW_NOVA           = 1,
            EVENT_SHIELD
        };

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_SHADOW_NOVA, 5000);
            events.ScheduleEvent(EVENT_SHIELD, 1000);
        }

        void Reset() override
        {
            events.Reset();
        }

        void JustDied(Unit* /*killer*/) override
        {
            events.Reset();
            me->DespawnOrUnsummon(10000);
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
                    case EVENT_SHADOW_NOVA:
                        if (SelectTarget(SELECT_TARGET_NEAREST, 0, 10.0f))
                        {
                            DoCast(SPELL_SHADOW_NOVA);
                            events.ScheduleEvent(EVENT_SHADOW_NOVA, 10000);
                        }
                        else
                            events.ScheduleEvent(EVENT_SHADOW_NOVA, 3000);
                        break;
                    case EVENT_SHIELD:
                        DoCast(SPELL_SHIELD);
                        events.ScheduleEvent(EVENT_SHIELD, urand(10000, 15000));
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
        
    private:
        EventMap events;
    };
};

class npc_high_overlord_saurfang : public CreatureScript
{
public:
    npc_high_overlord_saurfang() : CreatureScript("npc_high_overlord_saurfang") { }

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
            SPELL_WHIRLWIND         = 41097,
            SPELL_CLEAVE            = 16044,
            SPELL_MORTAL_STRIKE     = 24573,
            SPELL_SHIELD_CHARGE     = 15749,

            EVENT_WHIRLWIND         = 1,
            EVENT_CLEAVE,
            EVENT_MORTAL_STRIKE,
            EVENT_SHIELD_CHARGE,
        };

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_WHIRLWIND, 10000);
            events.ScheduleEvent(EVENT_CLEAVE, urand(3000, 7000));
            events.ScheduleEvent(EVENT_MORTAL_STRIKE, urand(2000, 7000));
            events.ScheduleEvent(EVENT_SHIELD_CHARGE, 0);
        }

        void Reset() override
        {
            events.Reset();
        }

        void JustDied(Unit* /*killer*/) override
        {
            events.Reset();
            me->DespawnOrUnsummon(10000);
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
                    case EVENT_WHIRLWIND:
                        if (SelectTarget(SELECT_TARGET_NEAREST, 0, 7.0f))
                        {
                            DoCast(SPELL_WHIRLWIND);
                            events.ScheduleEvent(EVENT_WHIRLWIND, urand(20000, 25000));
                        }
                        else
                            events.ScheduleEvent(EVENT_WHIRLWIND, 1000);
                        break;
                    case EVENT_CLEAVE:
                        DoCast(SPELL_CLEAVE);
                        events.ScheduleEvent(EVENT_CLEAVE, urand(3000, 8000));
                        break;
                    case EVENT_MORTAL_STRIKE:
                        DoCastVictim(SPELL_MORTAL_STRIKE);
                        events.ScheduleEvent(EVENT_MORTAL_STRIKE, urand(5000, 7000));
                        break;
                    case EVENT_SHIELD_CHARGE:
                        if (me->GetVictim() && me->GetVictim()->IsWithinDist(me, 25.0f) && !me->GetVictim()->IsWithinDist(me, 8.0f))
                            DoCastVictim(SPELL_SHIELD_CHARGE);

                        events.ScheduleEvent(EVENT_SHIELD_CHARGE, 1000);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

    private:
        EventMap events;
    };
};

const uint32 CrewEntry[5] =
{
    32580,
    32579,
    32577,
    32578,
    32576,
};

const Position HelmsmansShipSP = { 2839.486f, 7150.922f, -0.4196813f, 4.248762f };

const Position ShipExitPos[5] =
{
    { 2803.319f, 7051.411f, -0.3144064f },
    { 2801.480f, 7051.379f, -0.3144064f },
    { 2801.480f, 7051.379f, -0.3144064f },
    { 2803.729f, 7046.516f, -0.3144064f },
    { 2807.858f, 7038.571f, -0.5644064f },
};

class npc_borean_tundra_the_helmsmans_ship : public CreatureScript
{
    public:
        npc_borean_tundra_the_helmsmans_ship() : CreatureScript("npc_borean_tundra_the_helmsmans_ship") { }

    private:
        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) { }

            enum
            {
                ACTION_SEND_FIRST_CREWMAN_ATTACK    = 1,
                ACTION_SEND_SECOND_CREWMAN_ATTACK   = 2,
                ACTION_SEND_THRID_CREWMAN_ATTACK    = 3,
                ACTION_SEND_FOURTH_CREWMAN_ATTACK   = 4,
                ACTION_SEND_HELMSMAN_ATTACK         = 5,
                ACTION_FIRST_CREWMAN_START_ATTACK   = 6,
                ACTION_SECOND_CREWMAN_START_ATTACK  = 7,
                ACTION_THRID_CREWMAN_START_ATTACK   = 8,
                ACTION_FOURTH_CREWMAN_START_ATTACK  = 9,
                ACTION_HELMSMAN_START_ATTACK        = 10,
                ACTION_CHECK_VALID_TARGETS          = 11,

                HELMSMAN_SAY_INTRO                  = 1,
                HELMSMAN_SAY_FIRST_CREWMAN_ATTACK   = 2,
                HELMSMAN_SAY_SECOND_CREWMAN_ATTACK  = 3,
                HELMSMAN_SAY_THRID_CREWMAN_ATTACK   = 4,
                HELMSMAN_SAY_FOURTH_CREWMAN_ATTACK  = 5,
                HELMSMAN_SAY_HELMSMAN_ATTACK        = 6,
                CREWMAN_SAY_AYE                     = 1,
            };

            std::array<ObjectGuid, 5> crewGUID;

            void InitializeAI() override
            {
                ASSERT(me->IsSummon());
            }

            void IsSummonedBy(Unit* summoner) override
            {
                me->setActive(true);

                for (uint8 i = 0; i < 5; ++i)
                {
                    if (Creature* crewman = me->SummonCreature(CrewEntry[i], *me, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000))
                    {
                        crewGUID[i] = crewman->GetGUID();
                        crewman->SetReactState(REACT_PASSIVE);
                        crewman->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        crewman->EnterVehicle(me, i);
                        crewman->setActive(true);

                        if (i == 4 && crewman->IsAIEnabled())
                            crewman->AI()->Talk(HELMSMAN_SAY_INTRO);
                    }
                }

                me->GetMotionMaster()->MoveSplinePath(1, false, false, 10.f);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CHECK_VALID_TARGETS), me->m_Events.CalculateTime(me->GetSplineDuration()));
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SEND_FIRST_CREWMAN_ATTACK), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000));
            }

            void SendCrewmanAttack(uint8 crewmanId, uint32 attackText, int32 attackActionId, uint32 timeToAttack)
            {
                Player* summoner = me->ToTempSummon()->GetSummonerPlayer();
                Creature* crewman = ObjectAccessor::GetCreature(*me, crewGUID[crewmanId]);
                Creature* helmsman = ObjectAccessor::GetCreature(*me, crewGUID[4]);

                if (summoner && crewman && helmsman && crewman->IsAIEnabled() && helmsman->IsAIEnabled())
                {
                    helmsman->AI()->Talk(attackText, me->ToTempSummon()->GetSummonerGUID(), true);
                    crewman->AI()->Talk(CREWMAN_SAY_AYE, me->ToTempSummon()->GetSummonerGUID(), true);

                    crewman->SetHomePosition(ShipExitPos[crewmanId]);
                    crewman->setVehicleEjectPos(&ShipExitPos[crewmanId]);
                    crewman->ExitVehicle();
                    me->m_Events.AddEvent(new DelayEventDoAction(me, attackActionId), me->m_Events.CalculateTime(timeToAttack));
                }
            }

            void CrewmanStartAttack(uint8 crewmanId)
            {
                Player* summoner = me->ToTempSummon()->GetSummonerPlayer();
                Creature* crewman = ObjectAccessor::GetCreature(*me, crewGUID[crewmanId]);

                if (summoner && crewman && crewman->IsAIEnabled())
                {
                    crewman->SetReactState(REACT_AGGRESSIVE);
                    crewman->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    crewman->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);

                    if (Unit* target = GetSummonerPlayerOrGroumemberForAttack())
                    {
                        crewman->CombatStart(summoner, true);
                        crewman->AddThreat(summoner, 1000.0f);
                    }
                }
            }

            Unit* GetSummonerPlayerOrGroumemberForAttack() const
            {
                if (Player* summoner = me->ToTempSummon()->GetSummonerPlayer())
                {
                    if (summoner->IsAlive() && me->GetDistance(summoner) < 50.f)
                        return summoner;

                    if (Group* group = summoner->GetGroup())
                        for (GroupReference* itr = group->GetFirstMember(); itr != NULL; itr = itr->next())
                            if (Player* member = itr->GetSource())
                                if (member->IsAlive() && me->GetDistance(member) < 50.f)
                                    return member;
                }

                return NULL;
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_SEND_FIRST_CREWMAN_ATTACK:
                        SendCrewmanAttack(0, HELMSMAN_SAY_FIRST_CREWMAN_ATTACK, ACTION_FIRST_CREWMAN_START_ATTACK, 1000);
                        break;
                    case ACTION_FIRST_CREWMAN_START_ATTACK:
                        CrewmanStartAttack(0);
                        break;
                    case ACTION_SEND_SECOND_CREWMAN_ATTACK:
                        SendCrewmanAttack(1, HELMSMAN_SAY_SECOND_CREWMAN_ATTACK, ACTION_SECOND_CREWMAN_START_ATTACK, 2000);
                        break;
                    case ACTION_SECOND_CREWMAN_START_ATTACK:
                        CrewmanStartAttack(1);
                        break;
                    case ACTION_SEND_THRID_CREWMAN_ATTACK:
                        SendCrewmanAttack(2, HELMSMAN_SAY_THRID_CREWMAN_ATTACK, ACTION_THRID_CREWMAN_START_ATTACK, 2000);
                        break;
                    case ACTION_THRID_CREWMAN_START_ATTACK:
                        CrewmanStartAttack(2);
                        break;
                    case ACTION_SEND_FOURTH_CREWMAN_ATTACK:
                        SendCrewmanAttack(3, HELMSMAN_SAY_FOURTH_CREWMAN_ATTACK, ACTION_FOURTH_CREWMAN_START_ATTACK, 1500);
                        break;
                    case ACTION_FOURTH_CREWMAN_START_ATTACK:
                        CrewmanStartAttack(3);
                        break;
                    case ACTION_SEND_HELMSMAN_ATTACK:
                        {
                            Player* summoner = me->ToTempSummon()->GetSummonerPlayer();
                            Creature* helmsman = ObjectAccessor::GetCreature(*me, crewGUID[4]);

                            if (summoner && helmsman && helmsman->IsAIEnabled())
                            {
                                helmsman->AI()->Talk(HELMSMAN_SAY_HELMSMAN_ATTACK, me->ToTempSummon()->GetSummonerGUID(), true);

                                helmsman->SetHomePosition(ShipExitPos[4]);
                                helmsman->setVehicleEjectPos(&ShipExitPos[4]);
                                helmsman->ExitVehicle();
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_HELMSMAN_START_ATTACK), me->m_Events.CalculateTime(1500));
                            }
                        }
                        break;
                    case ACTION_HELMSMAN_START_ATTACK:
                        {
                            Player* summoner = me->ToTempSummon()->GetSummonerPlayer();
                            Creature* crewman = ObjectAccessor::GetCreature(*me, crewGUID[4]);

                            if (summoner && crewman)
                            {
                                crewman->SetReactState(REACT_AGGRESSIVE);
                                crewman->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                                if (Unit* target = GetSummonerPlayerOrGroumemberForAttack())
                                {
                                    crewman->CombatStart(summoner, true);
                                    crewman->AddThreat(summoner, 1000.0f);
                                }
                            }
                        }
                        break;
                    case ACTION_CHECK_VALID_TARGETS:
                        {
                            if (GetSummonerPlayerOrGroumemberForAttack())
                            {
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CHECK_VALID_TARGETS), me->m_Events.CalculateTime(500));
                                return;
                            }

                            me->DespawnOrUnsummon();
                        }
                        break;
                }
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/) override
            {
                switch (summoned->GetEntry())
                {
                    case 32580:
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SEND_SECOND_CREWMAN_ATTACK), me->m_Events.CalculateTime(5000));
                        break;
                    case 32579:
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SEND_THRID_CREWMAN_ATTACK), me->m_Events.CalculateTime(5000));
                        break;
                    case 32577:
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SEND_FOURTH_CREWMAN_ATTACK), me->m_Events.CalculateTime(5000));
                        break;
                    case 32578:
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SEND_HELMSMAN_ATTACK), me->m_Events.CalculateTime(5000));
                        break;
                    case 32576:
                        me->DespawnOrUnsummon(10000);
                        break;
                }
            }

            void OnDespawn() override
            {
                for (uint8 i = 0; i < 5; ++i)
                    if (Creature* crewman = ObjectAccessor::GetCreature(*me, crewGUID[i]))
                        if (crewman->IsAlive())
                            crewman->DespawnOrUnsummon();
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seatId)
            {
                switch (seatId)
                {
                    case 0:
                        passenger->m_movementInfo.transport.pos.Relocate(0.0652f, -4.0196f, 1.2366f);
                        enterPos.Relocate(0.0652f, -4.0196f, 1.2366f);
                        break;
                    case 1:
                        passenger->m_movementInfo.transport.pos.Relocate(0.0652f, 4.1404f, 1.2366f);
                        enterPos.Relocate(0.0652f, 4.1404f, 1.2366f);
                        break;
                    case 2:
                        passenger->m_movementInfo.transport.pos.Relocate(4.9681f, 3.7183f, 1.2357f);
                        enterPos.Relocate(4.9681f, 3.7183f, 1.2357f);
                        break;
                    case 3:
                        passenger->m_movementInfo.transport.pos.Relocate(4.9681f, -3.7187f, 1.2357f);
                        enterPos.Relocate(4.9681f, -3.7187f, 1.2357f);
                        break;
                    case 4:
                        passenger->m_movementInfo.transport.pos.Relocate(13.0009f, -1.7694f, 4.9495f);
                        enterPos.Relocate(13.0009f, -1.7694f, 4.9495f);
                        break;
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }
};

class spell_borean_tundra_call_of_the_ancient_mariner : public SpellScriptLoader
{
    public:
        spell_borean_tundra_call_of_the_ancient_mariner() : SpellScriptLoader("spell_borean_tundra_call_of_the_ancient_mariner") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                NPC_THE_HELMSMANS_SHIP      = 27939,

                QUEST_ORABUS_THE_HELMSMAN   = 11661,
            };

            SpellCastResult CheckCast()
            {
                Player* player = GetPlayerCaster();

                if (player && !player->SelectSummonedCreature(NPC_THE_HELMSMANS_SHIP, false) &&
                    player->GetQuestStatus(QUEST_ORABUS_THE_HELMSMAN) == QUEST_STATUS_INCOMPLETE)
                    return SPELL_CAST_OK;

                return SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
            }

            void HandleSendEvent(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Player* caster = GetPlayerCaster())
                    caster->SummonCreature(NPC_THE_HELMSMANS_SHIP, HelmsmansShipSP, TEMPSUMMON_TIMED_DESPAWN, 300000);
            }

            void Register()
            {
                OnCheckCast += SpellCheckCastFn(spell_script_impl::CheckCast);
                OnEffectHit += SpellEffectFn(spell_script_impl::HandleSendEvent, EFFECT_0, SPELL_EFFECT_SEND_EVENT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_borean_tundra()
{
    new npc_sinkhole_kill_credit();
    new npc_khunok_the_behemoth();
    new npc_corastrasza();
    new npc_iruk();
    new npc_nerubar_victim();
    new npc_nesingwary_trapper();
    new npc_lurgglbr();
    new npc_nexus_drake_hatchling();
    new npc_thassarian();
    new npc_image_lich_king();
    new npc_counselor_talbot();
    new npc_leryssa();
    new npc_general_arlos();
    new npc_beryl_sorcerer();
    new npc_captured_beryl_sorcerer();
    new npc_imprisoned_beryl_sorcerer();
    new npc_mootoo_the_younger();
    new npc_bonker_togglevolt();
    new npc_trapped_mammoth_calf();
    new npc_magmoth_crusher();
    new npc_valiance_keep_cannoneer();
    new npc_warmage_coldarra();
    new npc_hidden_cultist();
    new npc_springing_the_trap_dummy();
    new npc_springing_the_trap_keristraza();
    new npc_flyint_carpet_qmcr();
    new npc_yanni_qmcr();
    new npc_borean_tundra_warsong_captain();
    new npc_borean_tundra_nerubar_sky_darkener();
    new npc_borean_tundra_ithrix_the_harvester();
    new npc_borean_tundra_warsong_marksman();
    new npc_borean_tundra_jenny();
    new npc_shadowstalker_getry();
    new npc_varidus_the_flenser();
    new npc_high_overlord_saurfang();
    new npc_borean_tundra_the_helmsmans_ship();

    new go_mammoth_trap();

    new spell_windsoul_totem_aura();
    new spell_borean_tundra_call_of_the_ancient_mariner();
}

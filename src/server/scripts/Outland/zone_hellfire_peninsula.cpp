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

/* ScriptData
SDName: Hellfire_Peninsula
SD%Complete: 100
SDComment: Quest support: 9375, 9410, 9418, 10129, 10146, 10162, 10163, 10340, 10346, 10347, 10382 (Special flight paths) "Needs update"
SDCategory: Hellfire Peninsula
EndScriptData */

/* ContentData
npc_aeranas
npc_ancestral_wolf
npc_wounded_blood_elf
npc_fel_guard_hound
EndContentData */

#include "ScriptedGossip.h"
#include "ScriptedEscortAI.h"
#include "MoveSplineInit.h"

/*######
## npc_aeranas
######*/

enum Aeranas
{
    SAY_SUMMON                  = 0,
    SAY_FREE                    = 1,
    FACTION_HOSTILE             = 16,
    FACTION_FRIENDLY            = 35,
    SPELL_ENVELOPING_WINDS      = 15535,
    SPELL_SHOCK                 = 12553
};

class npc_aeranas : public CreatureScript
{
public:
    npc_aeranas() : CreatureScript("npc_aeranas") { }

    struct npc_aeranasAI : public ScriptedAI
    {
        npc_aeranasAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
        }

        void Initialize()
        {
            faction_Timer = 8000;
            envelopingWinds_Timer = 9000;
            shock_Timer = 5000;
        }

        void Reset() override
        {
            Initialize();

            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
            me->setFaction(FACTION_FRIENDLY);

            Talk(SAY_SUMMON);
        }

        void UpdateAI(uint32 diff) override
        {
            if (faction_Timer)
            {
                if (faction_Timer <= diff)
                {
                    me->setFaction(FACTION_HOSTILE);
                    faction_Timer = 0;
                } else faction_Timer -= diff;
            }

            if (!UpdateVictim())
                return;

            if (HealthBelowPct(30))
            {
                me->setFaction(FACTION_FRIENDLY);
                me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
                me->RemoveAllAurasOnEvade();
                me->DeleteThreatList();
                me->CombatStop(true);
                Talk(SAY_FREE);
                return;
            }

            if (shock_Timer <= diff)
            {
                DoCastVictim(SPELL_SHOCK);
                shock_Timer = 10000;
            } else shock_Timer -= diff;

            if (envelopingWinds_Timer <= diff)
            {
                DoCastVictim(SPELL_ENVELOPING_WINDS);
                envelopingWinds_Timer = 25000;
            } else envelopingWinds_Timer -= diff;

            DoMeleeAttackIfReady();
        }

    private:
        uint32 faction_Timer;
        uint32 envelopingWinds_Timer;
        uint32 shock_Timer;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_aeranasAI(creature);
    }
};

/*######
## npc_ancestral_wolf
######*/

enum AncestralWolf
{
    EMOTE_WOLF_LIFT_HEAD        = 0,
    EMOTE_WOLF_HOWL             = 1,
    SAY_WOLF_WELCOME            = 0,
    SPELL_ANCESTRAL_WOLF_BUFF   = 29938,
    NPC_RYGA                    = 17123
};

class npc_ancestral_wolf : public CreatureScript
{
public:
    npc_ancestral_wolf() : CreatureScript("npc_ancestral_wolf") { }

    struct npc_ancestral_wolfAI : public npc_escortAI
    {
        npc_ancestral_wolfAI(Creature* creature) : npc_escortAI(creature)
        {
            if (creature->GetOwner() && creature->GetOwner()->GetTypeId() == TYPEID_PLAYER)
                Start(false, false, creature->GetOwner()->GetGUID());
            else
                TC_LOG_ERROR("scripts", "TRINITY: npc_ancestral_wolf can not obtain owner or owner is not a player.");

            creature->SetSpeed(MOVE_WALK, 1.5f);
            Reset();
        }

        void Reset() override
        {
            ryga = NULL;
        }

        // Override Evade Mode event, recast buff that was removed by standard handler
        void EnterEvadeMode() override
        {
            npc_escortAI::EnterEvadeMode();
            DoCast(me, SPELL_ANCESTRAL_WOLF_BUFF, true);
        }

        void MoveInLineOfSight(Unit* who) override
        {
            if (!ryga && who->GetEntry() == NPC_RYGA && me->IsWithinDistInMap(who, 15.0f))
                if (Creature* temp = who->ToCreature())
                    ryga = temp;

            npc_escortAI::MoveInLineOfSight(who);
        }

        void WaypointReached(uint32 waypointId) override
        {
            switch (waypointId)
            {
                case 0:
                    Talk(EMOTE_WOLF_LIFT_HEAD);
                    break;
                case 2:
                    Talk(EMOTE_WOLF_HOWL);
                    DoCast(me, SPELL_ANCESTRAL_WOLF_BUFF, true);
                    break;
                // Move Ryga into position
                case 48:
                    if (Creature* ryga = me->FindNearestCreature(NPC_RYGA,70))
                    {
                        if (ryga->IsAlive() && !ryga->IsInCombat())
                        {
                            ryga->SetWalk(true);
                            ryga->SetSpeed(MOVE_WALK, 1.5f);
                            ryga->GetMotionMaster()->MovePoint(0, 517.340698f, 3885.03975f, 190.455978f, true);
                            Reset();
                        }
                    }
                    break;
                // Ryga Kneels and welcomes spirit wolf
                case 50:
                    if (Creature* ryga = me->FindNearestCreature(NPC_RYGA,70))
                    {
                        if (ryga->IsAlive() && !ryga->IsInCombat())
                        {
                            ryga->SetFacingTo(0.776773f);
                            ryga->SetStandState(UNIT_STAND_STATE_KNEEL);
                            ryga->AI()->Talk(SAY_WOLF_WELCOME);
                            Reset();
                        }
                    }
                    break;
                // Ryga returns to spawn point
                case 51:
                    if (Creature* ryga = me->FindNearestCreature(NPC_RYGA,70))
                    {
                        if (ryga->IsAlive() && !ryga->IsInCombat())
                        {
                            float fRetX, fRetY, fRetZ, fRetO;
                            ryga->GetRespawnPosition(fRetX, fRetY, fRetZ, &fRetO);
                            ryga->SetHomePosition(fRetX, fRetY, fRetZ, fRetO);
                            ryga->SetStandState(UNIT_STAND_STATE_STAND);
                            ryga->GetMotionMaster()->MoveTargetedHome();
                            Reset();
                        }
                    }
                    break;
            }
        }

    private:
        Creature* ryga;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_ancestral_wolfAI(creature);
    }
};

/*######
## npc_wounded_blood_elf
######*/

enum WoundedBloodElf
{
    SAY_ELF_START               = 0,
    SAY_ELF_SUMMON1             = 1,
    SAY_ELF_RESTING             = 2,
    SAY_ELF_SUMMON2             = 3,
    SAY_ELF_COMPLETE            = 4,
    SAY_ELF_AGGRO               = 5,
    QUEST_ROAD_TO_FALCON_WATCH  = 9375,
    NPC_HAALESHI_WINDWALKER     = 16966,
    NPC_HAALESHI_TALONGUARD     = 16967,
    FACTION_FALCON_WATCH_QUEST  = 775
};

class npc_wounded_blood_elf : public CreatureScript
{
public:
    npc_wounded_blood_elf() : CreatureScript("npc_wounded_blood_elf") { }

    struct npc_wounded_blood_elfAI : public npc_escortAI
    {
        npc_wounded_blood_elfAI(Creature* creature) : npc_escortAI(creature) { }

        void Reset() override { }

        void EnterCombat(Unit* /*who*/) override
        {
            if (HasEscortState(STATE_ESCORT_ESCORTING))
                Talk(SAY_ELF_AGGRO);
        }

        void JustSummoned(Creature* summoned) override
        {
            summoned->AI()->AttackStart(me);
        }

        void sQuestAccept(Player* player, Quest const* quest) override
        {
            if (quest->GetQuestId() == QUEST_ROAD_TO_FALCON_WATCH)
            {
                me->setFaction(FACTION_FALCON_WATCH_QUEST);
                npc_escortAI::Start(true, false, player->GetGUID());
            }
        }

        void WaypointReached(uint32 waypointId) override
        {
            Player* player = GetPlayerForEscort();
            if (!player)
                return;

            switch (waypointId)
            {
                case 0:
                    Talk(SAY_ELF_START, player);
                    break;
                case 9:
                    Talk(SAY_ELF_SUMMON1, player);
                    // Spawn two Haal'eshi Talonguard
                    DoSpawnCreature(NPC_HAALESHI_TALONGUARD, -15, -15, 0, 0, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 5000);
                    DoSpawnCreature(NPC_HAALESHI_TALONGUARD, -17, -17, 0, 0, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 5000);
                    break;
                case 13:
                    Talk(SAY_ELF_RESTING, player);
                    break;
                case 14:
                    Talk(SAY_ELF_SUMMON2, player);
                    // Spawn two Haal'eshi Windwalker
                    DoSpawnCreature(NPC_HAALESHI_WINDWALKER, -15, -15, 0, 0, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 5000);
                    DoSpawnCreature(NPC_HAALESHI_WINDWALKER, -17, -17, 0, 0, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 5000);
                    break;
                case 27:
                    Talk(SAY_ELF_COMPLETE, player);
                    // Award quest credit
                    player->GroupEventHappens(QUEST_ROAD_TO_FALCON_WATCH, me);
                    break;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_wounded_blood_elfAI(creature);
    }
};

/*######
## npc_fel_guard_hound
######*/

enum FelGuard
{
    SPELL_SUMMON_POO            = 37688,
    NPC_DERANGED_HELBOAR        = 16863
};

class npc_fel_guard_hound : public CreatureScript
{
public:
    npc_fel_guard_hound() : CreatureScript("npc_fel_guard_hound") { }

    struct npc_fel_guard_houndAI : public ScriptedAI
    {
        npc_fel_guard_houndAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
        }

        void Initialize()
        {
            checkTimer = 5000; //check for creature every 5 sec
            helboarGUID.Clear();
        }

        void Reset() override
        {
            Initialize();
        }

        void MovementInform(uint32 type, uint32 id) override
        {
            if (type != POINT_MOTION_TYPE || id != 1)
                return;

            if (Creature* helboar = ObjectAccessor::GetCreature(*me, helboarGUID))
            {
                helboar->RemoveCorpse();
                DoCast(SPELL_SUMMON_POO);

                if (Player* owner = me->GetCharmerOrOwnerPlayerOrPlayerItself())
                    me->GetMotionMaster()->MoveFollow(owner, 0.0f, 0.0f);
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (checkTimer <= diff)
            {
                if (Creature* helboar = me->FindNearestCreature(NPC_DERANGED_HELBOAR, 10.0f, false))
                {
                    if (helboar->GetGUID() != helboarGUID && me->GetMotionMaster()->GetCurrentMovementGeneratorType() != POINT_MOTION_TYPE && !me->FindCurrentSpellBySpellId(SPELL_SUMMON_POO))
                    {
                        helboarGUID = helboar->GetGUID();
                        me->GetMotionMaster()->MovePoint(1, helboar->GetPositionX(), helboar->GetPositionY(), helboar->GetPositionZ());
                    }
                }
                checkTimer = 5000;
            }
            else checkTimer -= diff;

            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }

    private:
        uint32 checkTimer;
        ObjectGuid helboarGUID;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_fel_guard_houndAI(creature);
    }
};

enum ExorcismSpells
{
    SPELL_BARADAS_COMMAND      = 39277,
    SPELL_BARADA_FALTERS       = 39278,

    SPELL_FLYING_SKULL_DESPAWN = 39307
};

enum ExorcismTexts
{
    SAY_BARADA_1 = 0,
    SAY_BARADA_2 = 1,
    SAY_BARADA_3 = 2,
    SAY_BARADA_4 = 3,
    SAY_BARADA_5 = 4,
    SAY_BARADA_6 = 5,
    SAY_BARADA_7 = 6,
    SAY_BARADA_8 = 7,

    SAY_JULES_1  = 0,
    SAY_JULES_2  = 1,
    SAY_JULES_3  = 2,
    SAY_JULES_4  = 3,
    SAY_JULES_5  = 4
};

Position const exorcismPos = { -710.332f, 2754.394f, 103.280f, 3.207566f };

enum ExorcismMisc
{
    NPC_DARKNESS_RELEASED               = 22507,
    NPC_FOUL_PURGE                      = 22506,
    NPC_COLONEL_JULES                   = 22432,
    NPC_BARADA                          = 22431,

    BARADAS_GOSSIP_MESSAGE              = 10683,

    QUEST_THE_EXORCISM_OF_COLONEL_JULES = 10935,

    ACTION_MOVE                         = 1,
    ACTION_RETURNED                     = 2,
    ACTION_JULES_HOVER                  = 3,
    ACTION_JULES_FLIGHT                 = 4,
    ACTION_JULES_FLIGHT_2               = 5,
    ACTION_JULES_MOVE_HOME              = 7,
    ACTION_RESET                        = 8,
    ACTION_SUMMON_SKULL                 = 9,
    ACTION_UPDATE_DROWN_ANIM            = 10,
};

enum ExorcismEvents
{
    EVENT_BARADAS_TALK = 1
};

/*######
## npc_barada
######*/

class npc_barada : public CreatureScript
{
public:
    npc_barada() : CreatureScript("npc_barada") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature)
        {
            step = 0;
        }

        void Reset() override
        {
            step = 0;
            events.Reset();
            me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            playerGUID.Clear();
            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            me->SetReactState(REACT_PASSIVE);
            me->SetStandState(UNIT_STAND_STATE_KNEEL);
        }

        void sGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
        {
            player->PlayerTalkClass->ClearMenus();
            player->PlayerTalkClass->SendCloseGossip();

            switch (gossipListId)
            {
                case 1:
                    playerGUID = player->GetGUID();
                    me->SetStandState(UNIT_STAND_STATE_STAND);
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    Talk(SAY_BARADA_1);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE), me->m_Events.CalculateTime(4000), 0, DEFAULT_BASIC_EVENT_ID);

                    if (Creature* jules = me->FindNearestCreature(NPC_COLONEL_JULES, 20.0f, true))
                    {
                        jules->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        julesGUID = jules->GetGUID();
                        jules->m_Events.AddEvent(new DelayEventTalkTo(jules, SAY_JULES_1, ObjectGuid::Empty, false), jules->m_Events.CalculateTime(7000), true, DEFAULT_BASIC_EVENT_ID);
                    }
                    break;
            }
        }

        void DoAction(int32 action) override
        {
            if (action == ACTION_MOVE)
            {
                me->GetMotionMaster()->MoveSplinePath(1, false, true, 0.0f, false, true, false, false, 1.513f);
                Talk(SAY_BARADA_2);
                events.ScheduleEvent(EVENT_BARADAS_TALK, me->GetSplineDuration() + 1000);
            }
            else if (action == ACTION_RETURNED)
                EnterEvadeMode();
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (Creature* jules = ObjectAccessor::GetCreature(*me, julesGUID))
            {
                jules->AI()->DoAction(ACTION_JULES_MOVE_HOME);
                jules->RemoveAllAurasOnEvade();
            }

            me->DespawnOrUnsummon(5000);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (events.ExecuteEvent() == EVENT_BARADAS_TALK)
            {
                switch (step)
                {
                    case 0:
                        me->SetStandState(UNIT_STAND_STATE_KNEEL);
                        events.ScheduleEvent(EVENT_BARADAS_TALK, 3000);
                        step++;
                        break;
                    case 1:
                        DoCast(SPELL_BARADAS_COMMAND);
                        events.ScheduleEvent(EVENT_BARADAS_TALK, 5000);
                        step++;
                        break;
                    case 2:
                        Talk(SAY_BARADA_3);
                        events.ScheduleEvent(EVENT_BARADAS_TALK, 5000);
                        step++;
                        break;
                    case 3:
                        {
                            if (Creature* jules = ObjectAccessor::GetCreature(*me, julesGUID))
                                jules->AI()->Talk(SAY_JULES_2);

                            events.ScheduleEvent(EVENT_BARADAS_TALK, 16000);
                            step++;
                        }
                        break;
                    case 4:
                        {
                            if (Creature* jules = ObjectAccessor::GetCreature(*me, julesGUID))
                            {
                                jules->AI()->DoAction(ACTION_JULES_HOVER);
                            }

                            DoCast(SPELL_BARADA_FALTERS);
                            events.ScheduleEvent(EVENT_BARADAS_TALK, 11000);
                            step++;
                        }
                        break;
                    case 5:
                        {
                            if (Creature* jules = ObjectAccessor::GetCreature(*me, julesGUID))
                                jules->AI()->Talk(SAY_JULES_3);

                            events.ScheduleEvent(EVENT_BARADAS_TALK, 13000);
                            step++;
                        }
                        break;
                    case 6:
                        Talk(SAY_BARADA_4);
                        events.ScheduleEvent(EVENT_BARADAS_TALK, 5000);
                        step++;
                        break;
                    case 7:
                        {
                            if (Creature* jules = ObjectAccessor::GetCreature(*me, julesGUID))
                                jules->AI()->Talk(SAY_JULES_3);

                            events.ScheduleEvent(EVENT_BARADAS_TALK, 13000);
                            step++;
                        }
                        break;
                    case 8:
                        Talk(SAY_BARADA_4);
                        events.ScheduleEvent(EVENT_BARADAS_TALK, 12000);
                        step++;
                        break;
                    case 9:
                        {
                            if (Creature* jules = ObjectAccessor::GetCreature(*me, julesGUID))
                                jules->AI()->Talk(SAY_JULES_4);

                            events.ScheduleEvent(EVENT_BARADAS_TALK, 12000);
                            step++;
                        }
                        break;
                    case 10:
                        Talk(SAY_BARADA_4);
                        events.ScheduleEvent(EVENT_BARADAS_TALK, 8000);
                        step++;
                        break;
                    case 11:
                        {
                            if (Creature* jules = ObjectAccessor::GetCreature(*me, julesGUID))
                                jules->AI()->DoAction(ACTION_JULES_FLIGHT);

                            events.ScheduleEvent(EVENT_BARADAS_TALK, 10000);
                            step++;
                        }
                        break;
                    case 12:
                        {
                            if (Creature* jules = ObjectAccessor::GetCreature(*me, julesGUID))
                                jules->AI()->Talk(SAY_JULES_4);

                            events.ScheduleEvent(EVENT_BARADAS_TALK, 12000);
                            step++;
                        }
                        break;
                    case 13:
                        Talk(SAY_BARADA_5);
                        events.ScheduleEvent(EVENT_BARADAS_TALK, 12000);
                        step++;
                        break;
                    case 14:
                        Talk(SAY_BARADA_6);
                        events.ScheduleEvent(EVENT_BARADAS_TALK, 12000);
                        step++;
                        break;
                    case 15:
                        {
                            if (Creature* jules = ObjectAccessor::GetCreature(*me, julesGUID))
                                jules->AI()->Talk(SAY_JULES_5);

                            events.ScheduleEvent(EVENT_BARADAS_TALK, 12000);
                            step++;
                        }
                        break;
                    case 16:
                        Talk(SAY_BARADA_7);
                        events.ScheduleEvent(EVENT_BARADAS_TALK, 12000);
                        step++;
                        break;
                    case 17:
                        {
                            if (Creature* jules = ObjectAccessor::GetCreature(*me, julesGUID))
                                jules->AI()->Talk(SAY_JULES_3);

                            events.ScheduleEvent(EVENT_BARADAS_TALK, 10000);
                            step++;
                        }
                        break;
                    case 18:
                        {
                            if (Creature* jules = ObjectAccessor::GetCreature(*me, julesGUID))
                                jules->AI()->DoAction(ACTION_JULES_MOVE_HOME);

                            events.ScheduleEvent(EVENT_BARADAS_TALK, 5000);
                            step++;
                        }
                        break;
                    case 19:
                        {
                            //End
                            if (Creature* jules = ObjectAccessor::GetCreature(*me, julesGUID))
                            {
                                if (Player* player = ObjectAccessor::FindPlayer(playerGUID))
                                    player->RewardPlayerAndGroupAtEvent(NPC_COLONEL_JULES, jules);

                                jules->AI()->EnterEvadeMode();
                            }

                            Talk(SAY_BARADA_8);
                            me->RemoveAllAurasOnEvade();
                            events.ScheduleEvent(EVENT_BARADAS_TALK, 5000);
                            step++;
                        }
                        break;
                    case 20:
                        me->GetMotionMaster()->MoveSplinePath(2, false, true, 0.0f, false, true, false, me->GetHomePosition().GetOrientation());
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RETURNED), me->m_Events.CalculateTime(me->GetSplineDuration() + 200));
                        break;
                }
            }
        }

    private:
        EventMap events;
        uint8 step;
        ObjectGuid julesGUID;
        ObjectGuid playerGUID;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

/*######
## npc_colonel_jules
######*/

Position const RoomCenter = { -710.9580f, 2747.6135f, 104.0f, 0.0f };

class npc_colonel_jules : public CreatureScript
{
public:
    npc_colonel_jules() : CreatureScript("npc_colonel_jules") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        uint32 textId = 0;

        switch (player->GetQuestStatus(QUEST_THE_EXORCISM_OF_COLONEL_JULES))
        {
            case QUEST_STATUS_COMPLETE:
            case QUEST_STATUS_REWARDED:
                textId = 10706;
                break;
            default:
                textId = 10707;
                break;
        }

        player->SEND_GOSSIP_MENU(textId, creature->GetGUID());
        return true;
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), summons(me) { }

        enum
        {
            SPELL_JULES_GOES_PRONE     = 39283,
            SPELL_JULES_THREATENS_AURA = 39284,
            SPELL_JULES_GOES_UPRIGHT   = 39294,
            SPELL_JULES_VOMITS_AURA    = 39295,

        };

        void InitializeAI() override
        {
            JustReachedHome();
        }

        void JustReachedHome()
        {
            me->SetDisplayId(14533);    // This is needed because his model has a female version, so his gender is randomized on spawn causing the model to change.
            me->SetNativeDisplayId(14533);
            me->SetDisableGravity(true);
            me->NearTeleportTo(me->GetHomePosition());
            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            me->SetFlag(UNIT_FIELD_BYTES_1, UNIT_STAND_STATE_SLEEP);
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_JULES_HOVER:
                    DoCast(me, SPELL_JULES_GOES_PRONE, true);
                    DoCast(me, SPELL_JULES_THREATENS_AURA, true);
                    me->GetMotionMaster()->MoveJump(exorcismPos, 0.4f, 0.4f, 1004, 3.207f);
                    me->m_Events.AddEvent(new DelayEventCastSpell(me, 36545), me->m_Events.CalculateTime(50));
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_SKULL), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                    break;
                case ACTION_JULES_FLIGHT:
                    me->RemoveAurasDueToSpell(SPELL_JULES_GOES_PRONE);
                    DoCast(me, SPELL_JULES_VOMITS_AURA, true);
                    DoCast(SPELL_JULES_GOES_UPRIGHT);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_JULES_FLIGHT_2), me->m_Events.CalculateTime(3200), true, DEFAULT_BASIC_EVENT_ID);
                    break;
                case ACTION_JULES_FLIGHT_2:
                    {
                        me->GetMotionMaster()->MoveCirclePath(RoomCenter.GetPositionX(), RoomCenter.GetPositionY(), RoomCenter.GetPositionZ(), 3.8f, true, 12, true, false, 0.8f, true, true, true);
                        me->RemoveFlag(UNIT_FIELD_BYTES_1, UNIT_STAND_STATE_SLEEP);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_UPDATE_DROWN_ANIM), me->m_Events.CalculateTime(50), true, DEFAULT_BASIC_EVENT_ID);
                    }
                    break;
                case ACTION_UPDATE_DROWN_ANIM:
                    DoCast(36545);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_UPDATE_DROWN_ANIM), me->m_Events.CalculateTime(250), true, DEFAULT_BASIC_EVENT_ID);
                    break;
                case ACTION_JULES_MOVE_HOME:
                    me->RemoveAurasDueToSpell(SPELL_JULES_VOMITS_AURA);
                    me->RemoveAurasDueToSpell(SPELL_JULES_THREATENS_AURA);
                    summons.DespawnAll();
                    me->GetMotionMaster()->MoveTargetedHome(false);
                    me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_UPDATE_DROWN_ANIM), me->m_Events.CalculateTime(250), true, DEFAULT_BASIC_EVENT_ID);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESET), me->m_Events.CalculateTime(me->GetSplineDuration()), true, DEFAULT_BASIC_EVENT_ID);
                    break;
                case ACTION_RESET:
                    me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                    EnterEvadeMode();
                    break;
                case ACTION_SUMMON_SKULL:
                    {
                        if (Creature* darkness = me->SummonCreature(NPC_DARKNESS_RELEASED, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 0.3f, 4.697f, TEMPSUMMON_MANUAL_DESPAWN))
                        {
                            darkness->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PACIFIED);
                            darkness->SetDisableGravity(true);
                            darkness->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);

                            if (Creature* barada = me->FindNearestCreature(NPC_BARADA, 20.0f))
                            {
                                Position pos = barada->GetNearPosition(4.0f, frand(float(M_PI_2), float(M_PI + M_PI_2)));
                                pos.m_positionZ = me->GetPositionZ() + 1.0f;
                                darkness->GetMotionMaster()->MoveSplinePoint(pos, 1.0f, false, true, barada, 0.0f, false);
                            }
                        }

                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_SKULL), me->m_Events.CalculateTime(urand(4000, 10000)), true, DEFAULT_BASIC_EVENT_ID);
                    }
                    break;
            }
        }

        void JustSummoned(Creature* summon) override
        {
            summons.Summon(summon);
        }

        void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
        {
            summon->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            summon->CastSpell(summon, SPELL_FLYING_SKULL_DESPAWN, true);
            summon->DespawnOrUnsummon(2000);
        }

        void SummonedCreatureDespawn(Creature* summon) override
        {
            summons.Despawn(summon);
        }

        void UpdateAI(uint32 diff) override { }

    private:
        SummonList summons;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class spell_the_exorcism_jules_vomits : public SpellScriptLoader
{
public:
    spell_the_exorcism_jules_vomits() : SpellScriptLoader("spell_the_exorcism_jules_vomits") { }

private:
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void AddEffect(SpellEffIndex effIndex)
        {
            if (Creature* jules = GetCreatureCaster())
            {
                Position pos = jules->GetPosition();
                pos.m_positionZ = 101.591f;
                jules->SummonCreature(NPC_FOUL_PURGE, pos, TEMPSUMMON_CORPSE_DESPAWN);
            }
        }

        void Register() override
        {
            OnEffectHit += SpellEffectFn(spell_script_impl::AddEffect, EFFECT_0, SPELL_EFFECT_SUMMON);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

class spell_prayer_beads : public SpellScriptLoader
{
public:
    spell_prayer_beads() : SpellScriptLoader("spell_prayer_beads") { }

private:
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleDummy(SpellEffIndex effIndex)
        {
            Creature* target = GetHitCreature();
            Player* caster = GetPlayerCaster();

            if (!target || !caster)
                return;

            switch (target->GetEntry())
            {
                case NPC_DARKNESS_RELEASED:
                case NPC_FOUL_PURGE:
                    caster->DealDamage(target, target->GetHealth(), (const CleanDamage*)0, DIRECT_DAMAGE, SPELL_SCHOOL_MASK_HOLY, GetSpellInfo());
                    break;
                case NPC_BARADA:
                    caster->CastSpell(target, 39322, true);
                    break;
            }
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

void AddSC_hellfire_peninsula()
{
    new npc_aeranas();
    new npc_ancestral_wolf();
    new npc_wounded_blood_elf();
    new npc_fel_guard_hound();
    new npc_barada();
    new npc_colonel_jules();
    new spell_the_exorcism_jules_vomits();
    new spell_prayer_beads();
}

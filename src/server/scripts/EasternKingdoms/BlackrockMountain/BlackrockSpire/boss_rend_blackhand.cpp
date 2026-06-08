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

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Player.h"
#include "blackrock_spire.h"

enum Spells
{
    SPELL_WHIRLWIND                 = 13736, // sniffed
    SPELL_CLEAVE                    = 15284,
    SPELL_MORTAL_STRIKE             = 16856,
    SPELL_FRENZY                    = 8269,
    SPELL_KNOCKDOWN                 = 13360  // On spawn during Gyth fight
};

enum Says
{
    // Rend Blackhand
    SAY_BLACKHAND_1                 = 0,
    SAY_BLACKHAND_2                 = 1,
    EMOTE_BLACKHAND_DISMOUNT        = 2,
    // Victor Nefarius
    SAY_NEFARIUS_0                  = 0,
    SAY_NEFARIUS_1                  = 1,
    SAY_NEFARIUS_2                  = 2,
    SAY_NEFARIUS_3                  = 3,
    SAY_NEFARIUS_4                  = 4,
    SAY_NEFARIUS_5                  = 5,
    SAY_NEFARIUS_6                  = 6,
    SAY_NEFARIUS_7                  = 7,
    SAY_NEFARIUS_8                  = 8,
    SAY_NEFARIUS_9                  = 9,
};

enum Adds
{
    NPC_CHROMATIC_WHELP             = 10442,
    NPC_CHROMATIC_DRAGONSPAWN       = 10447,
    NPC_BLACKHAND_DRAGON_HANDLER    = 10742
};

enum Misc
{
    NEFARIUS_PATH_1 = 1,
    NEFARIUS_PATH_2 = 2,
    NEFARIUS_PATH_3 = 3,
    REND_PATH_1     = 1,
    REND_PATH_2     = 2
};

struct Wave
{
    uint32 entry;
    float  x_pos;
    float  y_pos;
    float  z_pos;
    float  o_pos;
};

static Wave Wave1[] =
{
    { 10447, 209.8637f, -428.2729f, 110.9877f, 0.6632251f },
    { 10442, 209.3122f, -430.8724f, 110.9814f, 2.9147f },
    { 10442, 211.3309f, -425.9111f, 111.0006f, 1.727876f }
};

static Wave Wave2[] =
{
    { 10447, 209.8637f, -428.2729f, 110.9877f, 0.6632251f },
    { 10442, 209.3122f, -430.8724f, 110.9814f, 2.9147f },
    { 10442, 211.3309f, -425.9111f, 111.0006f, 1.727876f }
};

static Wave Wave3[]=
{
    { 10742, 208.6493f, -424.5787f, 110.9872f, 5.8294f    },
    { 10447, 203.9482f, -428.9446f, 110.982f,  4.677482f  },
    { 10442, 203.3441f, -426.8668f, 110.9772f, 4.712389f  },
    { 10442, 206.3079f, -424.7509f, 110.9943f, 4.08407f   }
};

static Wave Wave4[]=
{
    { 10742, 212.3541f, -412.6826f, 111.0352f, 5.88176f   },
    { 10447, 212.5754f, -410.2841f, 111.0296f, 2.740167f  },
    { 10442, 212.3449f, -414.8659f, 111.0348f, 2.356194f  },
    { 10442, 210.6568f, -412.1552f, 111.0124f, 0.9773844f }
};

static Wave Wave5[]=
{
    { 10742, 210.2188f, -410.6686f, 111.0211f, 5.8294f    },
    { 10447, 209.4078f, -414.13f,   111.0264f, 4.677482f  },
    { 10442, 208.0858f, -409.3145f, 111.0118f, 4.642576f  },
    { 10442, 207.9811f, -413.0728f, 111.0098f, 5.288348f  },
    { 10442, 208.0854f, -412.1505f, 111.0057f, 4.08407f   }
};

static Wave Wave6[]=
{
    { 10742, 213.9138f, -426.512f,  111.0013f, 3.316126f  },
    { 10447, 213.7121f, -429.8102f, 110.9888f, 1.413717f  },
    { 10447, 213.7157f, -424.4268f, 111.009f,  3.001966f  },
    { 10442, 210.8935f, -423.913f,  111.0125f, 5.969026f  },
    { 10442, 212.2642f, -430.7648f, 110.9807f, 5.934119f  }
};

static Wave Wave7[] =
{
    { 10742, 212.3541f, -412.6826f, 111.0352f, 5.88176f },
    { 10447, 212.5754f, -410.2841f, 111.0296f, 2.740167f },
    { 10442, 212.3449f, -414.8659f, 111.0348f, 2.356194f },
    { 10442, 210.6568f, -412.1552f, 111.0124f, 0.9773844f }
};

static Wave Wave8[] =
{
    { 10742, 213.9138f, -426.512f, 111.0013f, 3.316126f },
    { 10447, 213.7121f, -429.8102f, 110.9888f, 1.413717f },
    { 10447, 213.7157f, -424.4268f, 111.009f, 3.001966f },
    { 10442, 210.8935f, -423.913f, 111.0125f, 5.969026f },
    { 10442, 212.2642f, -430.7648f, 110.9807f, 5.934119f }
};

Position const GythLoc      = { 211.762f,  -397.5885f, 111.1817f,  4.747295f   };
Position const Teleport1Loc = { 194.2993f, -474.0814f, 121.4505f, -0.01225555f };
Position const Teleport2Loc = { 216.485f,  -434.93f,   110.888f,  -0.01225555f };
Position const MovePoint    = { 129.6764f, -420.1796f, 110.4722f, 6.2796f };

enum Events
{       
    EVENT_START_1                   = 1,
    EVENT_START_2                   = 2,
    EVENT_START_3                   = 3,
    EVENT_START_4                   = 4,
    EVENT_TURN_TO_REND              = 5,
    EVENT_TURN_TO_PLAYER            = 6,
    EVENT_TURN_TO_FACING_1          = 7,
    EVENT_TURN_TO_FACING_2          = 8,
    EVENT_TURN_TO_FACING_3          = 9,
    EVENT_WAVE_1                    = 10,
    EVENT_WAVE_2                    = 11,
    EVENT_WAVE_3                    = 12,
    EVENT_WAVE_4                    = 13,
    EVENT_WAVE_5                    = 14,
    EVENT_WAVE_6                    = 15,
    EVENT_WAVE_7                    = 16,
    EVENT_WAVE_8                    = 17,
    EVENT_CHECK_WAVE                = 18,
    EVENT_WAVES_TEXT_1              = 19,
    EVENT_WAVES_TEXT_2              = 20,
    EVENT_WAVES_TEXT_3              = 21,
    EVENT_WAVES_TEXT_4              = 22,
    EVENT_WAVES_TEXT_5              = 23,
    EVENT_WAVES_TEXT_6              = 24,
    EVENT_WAVES_COMPLETE_TEXT_1     = 25,
    EVENT_WAVES_COMPLETE_TEXT_2     = 26,
    EVENT_WAVES_EMOTE_1             = 27,
    EVENT_WAVES_EMOTE_2             = 28,
    EVENT_PATH_REND                 = 29,
    EVENT_PATH_NEFARIUS             = 30,
    EVENT_START_GYTH                = 31,
    EVENT_WHIRLWIND                 = 32,
    EVENT_CLEAVE                    = 33,
    EVENT_MORTAL_STRIKE             = 34,
    EVENT_TELEPORT_TO_GYTH          = 35,
    EVENT_ARE_PLAYERS_ALIVE         = 36
};

class boss_rend_blackhand : public CreatureScript
{
public:
    boss_rend_blackhand() : CreatureScript("boss_rend_blackhand") { }

    struct boss_rend_blackhandAI : public BossAI
    {
        boss_rend_blackhandAI(Creature* creature) : BossAI(creature, DATA_WARCHIEF_REND_BLACKHAND)
        {
            gythEvent = false;
            victorGUID.Clear();
            portcullisGUID.Clear();
        }

        void Reset() override
        {
            _Reset();
            gythEvent = false;
            isEnraged = false;
            victorGUID.Clear();
            portcullisGUID.Clear();
        }

        void EnterCombat(Unit* /*who*/) override
        {
            _EnterCombat();
            gythEvent = false;
            events.ScheduleEvent(EVENT_WHIRLWIND,     urand(13000, 15000));
            events.ScheduleEvent(EVENT_CLEAVE,        urand(15000, 17000));
            events.ScheduleEvent(EVENT_MORTAL_STRIKE, urand(17000, 19000));
        }

        void JustDied(Unit* /*killer*/) override
        {
            _JustDied();
            if (Creature* victor = me->FindNearestCreature(NPC_LORD_VICTOR_NEFARIUS, 100.0f, true))
                victor->AI()->SetData(1, 2);
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type == AREATRIGGER && data == AREATRIGGER_BLACKROCK_STADIUM)
            {
                if (!gythEvent)
                {
                    gythEvent = true;

                    if (Creature* victor = me->FindNearestCreature(NPC_LORD_VICTOR_NEFARIUS, 5.0f, true))
                        victorGUID = victor->GetGUID();

                    if (GameObject* portcullis = me->FindNearestGameObject(GO_DR_PORTCULLIS, 50.0f))
                        portcullisGUID = portcullis->GetGUID();

                    events.ScheduleEvent(EVENT_TURN_TO_PLAYER, 0);
                    events.ScheduleEvent(EVENT_START_1, 1000);
                    events.ScheduleEvent(EVENT_ARE_PLAYERS_ALIVE, 3000);
                }
            }
            else if (type == 2 && data == 1)
            {
                DoCast(SPELL_KNOCKDOWN);
            }
        }

        bool arePlayersAlive()
        {
            bool alive = false;

            std::list<Player*> players;
            GetPlayerListInGrid(players, me, 100.0f);

            if (players.empty())
                return false;

            for (Player* player : players)
            {
                if (player->IsGameMaster() || player->HasAuraType(SPELL_AURA_FEIGN_DEATH) || player->HasAuraType(SPELL_AURA_MOD_STEALTH))
                    continue;

                if (player->IsAlive())
                    alive = true;
            }

            return alive;
        }

        void UpdateAI(uint32 diff) override
        {
            if (gythEvent)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ARE_PLAYERS_ALIVE:
                            if (arePlayersAlive())
                                events.ScheduleEvent(EVENT_ARE_PLAYERS_ALIVE, 3000);
                            else Reset();
                            break;
                        case EVENT_START_1:
                            if (Creature* victor = ObjectAccessor::GetCreature(*me, victorGUID))
                            {
                                victor->SetStandState(UNIT_STAND_STATE_STAND);
                                victor->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                                victor->AI()->Talk(SAY_NEFARIUS_0);
                            }
                            events.ScheduleEvent(EVENT_START_2, 4000);
                            break;
                        case EVENT_START_2:
                            events.ScheduleEvent(EVENT_TURN_TO_PLAYER, 0);
                            if (Creature* victor = ObjectAccessor::GetCreature(*me, victorGUID))
                                victor->HandleEmoteCommand(EMOTE_ONESHOT_POINT);
                            events.ScheduleEvent(EVENT_START_3, 4000);
                            break;
                        case EVENT_START_3:
                            if (Creature* victor = ObjectAccessor::GetCreature(*me, victorGUID))
                                victor->AI()->Talk(SAY_NEFARIUS_1);
                            events.ScheduleEvent(EVENT_WAVE_1, 2000);
                            events.ScheduleEvent(EVENT_TURN_TO_REND, 4000);
                            break;
                        case EVENT_TURN_TO_REND:
                            if (Creature* victor = ObjectAccessor::GetCreature(*me, victorGUID))
                            {
                                victor->SetFacingToObject(me);
                                victor->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                            }
                            break;
                        case EVENT_TURN_TO_PLAYER:
                            if (Creature* victor = ObjectAccessor::GetCreature(*me, victorGUID))
                                if (Unit* player = victor->SelectNearestPlayer(60.0f))
                                    victor->SetFacingToObject(player);
                            break;
                        case EVENT_TURN_TO_FACING_1:
                            if (Creature* victor = ObjectAccessor::GetCreature(*me, victorGUID))
                                victor->SetFacingTo(1.518436f);
                            break;
                        case EVENT_TURN_TO_FACING_2:
                            me->SetFacingTo(1.658063f);
                            break;
                        case EVENT_TURN_TO_FACING_3:
                            me->SetFacingTo(1.500983f);
                            break;
                        case EVENT_WAVES_EMOTE_1:
                            if (Creature* victor = ObjectAccessor::GetCreature(*me, victorGUID))
                                victor->HandleEmoteCommand(EMOTE_ONESHOT_QUESTION);
                            break;
                        case EVENT_WAVES_EMOTE_2:
                                me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
                            break;
                        case EVENT_WAVES_TEXT_1:
                            events.ScheduleEvent(EVENT_TURN_TO_PLAYER, 0);
                            if (Creature* victor = ObjectAccessor::GetCreature(*me, victorGUID))
                                    victor->AI()->Talk(SAY_NEFARIUS_2);
                            me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                            events.ScheduleEvent(EVENT_TURN_TO_FACING_1, 4000);
                            events.ScheduleEvent(EVENT_WAVES_EMOTE_1, 5000);
                            break;
                        case EVENT_WAVES_TEXT_2:
                            events.ScheduleEvent(EVENT_TURN_TO_PLAYER, 0);
                            if (Creature* victor = ObjectAccessor::GetCreature(*me, victorGUID))
                                victor->AI()->Talk(SAY_NEFARIUS_3);
                            events.ScheduleEvent(EVENT_TURN_TO_FACING_1, 4000);
                            break;
                        case EVENT_WAVES_TEXT_3:
                            events.ScheduleEvent(EVENT_TURN_TO_PLAYER, 0);
                            if (Creature* victor = ObjectAccessor::GetCreature(*me, victorGUID))
                                victor->AI()->Talk(SAY_NEFARIUS_4);
                            events.ScheduleEvent(EVENT_TURN_TO_FACING_1, 4000);
                            break;
                        case EVENT_WAVES_TEXT_4:
                            Talk(SAY_BLACKHAND_1);
                            events.ScheduleEvent(EVENT_WAVES_EMOTE_2, 4000);
                            events.ScheduleEvent(EVENT_TURN_TO_FACING_3, 8000);
                            break;
                        case EVENT_WAVES_TEXT_5:
                            events.ScheduleEvent(EVENT_TURN_TO_PLAYER, 0);
                            if (Creature* victor = ObjectAccessor::GetCreature(*me, victorGUID))
                                victor->AI()->Talk(SAY_NEFARIUS_5);
                            events.ScheduleEvent(EVENT_TURN_TO_FACING_1, 4000);
                            break;
                        case EVENT_WAVES_TEXT_6:
                            events.ScheduleEvent(EVENT_TURN_TO_PLAYER, 0);
                            if (Creature* victor = ObjectAccessor::GetCreature(*me, victorGUID))
                                victor->AI()->Talk(SAY_NEFARIUS_6);
                            events.ScheduleEvent(EVENT_TURN_TO_FACING_1, 4000);
                            break;
                        case EVENT_WAVES_COMPLETE_TEXT_1:
                            if (Creature* victor = ObjectAccessor::GetCreature(*me, victorGUID))
                                victor->AI()->Talk(SAY_NEFARIUS_7);
                            events.ScheduleEvent(EVENT_WAVES_COMPLETE_TEXT_2, 3000);
                            break;
                        case EVENT_WAVES_COMPLETE_TEXT_2:
                            Talk(SAY_BLACKHAND_2);
                            events.ScheduleEvent(EVENT_PATH_NEFARIUS, 3000);
                            events.ScheduleEvent(EVENT_PATH_REND, 1000);
                            break;
                        case EVENT_PATH_NEFARIUS:
                            if (Creature* victor = ObjectAccessor::GetCreature(*me, victorGUID))
                            {
                                victor->AI()->Talk(SAY_NEFARIUS_8);
                                victor->GetMotionMaster()->MoveSplinePath(NEFARIUS_PATH_1, false, true);
                            }
                            break;
                        case EVENT_PATH_REND:
                            me->GetMotionMaster()->MoveSplinePath(REND_PATH_1, false, true);
                            events.ScheduleEvent(EVENT_TELEPORT_TO_GYTH, me->GetSplineDuration());
                            break;
                        case EVENT_TELEPORT_TO_GYTH:
                            me->NearTeleportTo(Teleport2Loc.GetPositionX(), Teleport2Loc.GetPositionY(), Teleport2Loc.GetPositionZ(), Teleport2Loc.GetOrientation());
                            me->GetMotionMaster()->MoveSplinePath(REND_PATH_2, false, true, 4.0f);
                            events.ScheduleEvent(EVENT_START_GYTH, me->GetSplineDuration() + 1000);
                            break;
                        case EVENT_START_GYTH:
                            if (Creature* gyth = me->SummonCreature(NPC_GYTH, 211.762f, -397.5885f, 111.1817f, 4.747295f))
                                gyth->AI()->SetData(1, 1);
                            me->DespawnOrUnsummon(1000);
                            break;
                        case EVENT_CHECK_WAVE:
                            Count = 1;
                            for (GuidVector::const_iterator i = WaveList.begin(); i != WaveList.end(); ++i)
                            {
                                if (Creature* creature = ObjectAccessor::GetCreature(*me, *i))
                                    if (creature->IsAlive())
                                    {
                                        events.ScheduleEvent(EVENT_CHECK_WAVE, 3000);
                                        break;
                                    }
                                
                                if (Count == WaveList.size())
                                {
                                    switch (Wave)
                                    {
                                    case 1:
                                        events.ScheduleEvent(EVENT_WAVES_TEXT_1, 0);
                                        events.ScheduleEvent(EVENT_WAVE_2, 4000);
                                        break;
                                    case 2:
                                        events.ScheduleEvent(EVENT_WAVES_TEXT_2, 0);
                                        events.ScheduleEvent(EVENT_WAVE_3, 4000);
                                        break;
                                    case 3:
                                        events.ScheduleEvent(EVENT_WAVES_TEXT_3, 0);
                                        events.ScheduleEvent(EVENT_WAVE_4, 4000);
                                        break;
                                    case 4:
                                        events.ScheduleEvent(EVENT_WAVES_TEXT_4, 0);
                                        events.ScheduleEvent(EVENT_WAVE_5, 4000);
                                        break;
                                    case 5:
                                        events.ScheduleEvent(EVENT_WAVES_TEXT_5, 0);
                                        events.ScheduleEvent(EVENT_WAVE_6, 4000);
                                        break;
                                    case 6:
                                        events.ScheduleEvent(EVENT_WAVES_TEXT_6, 0);
                                        events.ScheduleEvent(EVENT_WAVE_7, 4000);
                                        break;
                                    case 7:
                                        events.ScheduleEvent(EVENT_WAVE_8, 4000);
                                        break;
                                    case 8:
                                        events.ScheduleEvent(EVENT_WAVES_COMPLETE_TEXT_1, 0);
                                        break;
                                    }
                                    break;
                                }
                                else Count++;
                            }
                            break;
                        case EVENT_WAVE_1:
                            if (GameObject* portcullis = me->GetMap()->GetGameObject(portcullisGUID))
                                portcullis->UseDoorOrButton();

                            Wave = 1;
                            WaveList.clear();

                            for (uint8 i = 0; i < 3; i++)
                            {
                                if (Creature* creature = me->SummonCreature(Wave1[i].entry, Wave1[i].x_pos, Wave1[i].y_pos, Wave1[i].z_pos, Wave1[i].o_pos))
                                {
                                    WaveList.push_back(creature->GetGUID());
                                    creature->GetMotionMaster()->MovePoint(0, MovePoint);
                                }
                            }

                            events.ScheduleEvent(EVENT_CHECK_WAVE, 5000);
                            break;
                        case EVENT_WAVE_2:
                            if (GameObject* portcullis = me->GetMap()->GetGameObject(portcullisGUID))
                                portcullis->UseDoorOrButton();

                            Wave = 2;
                            WaveList.clear();

                            for (uint8 i = 0; i < 3; i++)
                            {
                                if (Creature* creature = me->SummonCreature(Wave2[i].entry, Wave2[i].x_pos, Wave2[i].y_pos, Wave2[i].z_pos, Wave2[i].o_pos))
                                {
                                    WaveList.push_back(creature->GetGUID());
                                    creature->GetMotionMaster()->MovePoint(0, MovePoint);
                                }
                            }

                            events.ScheduleEvent(EVENT_CHECK_WAVE, 5000);
                            break;
                        case EVENT_WAVE_3:
                            if (GameObject* portcullis = me->GetMap()->GetGameObject(portcullisGUID))
                                portcullis->UseDoorOrButton();

                            Wave = 3;
                            WaveList.clear();

                            for (uint8 i = 0; i < 4; i++)
                            {
                                if (Creature* creature = me->SummonCreature(Wave3[i].entry, Wave3[i].x_pos, Wave3[i].y_pos, Wave3[i].z_pos, Wave3[i].o_pos))
                                {
                                    WaveList.push_back(creature->GetGUID());
                                    creature->GetMotionMaster()->MovePoint(0, MovePoint);
                                }
                            }

                            events.ScheduleEvent(EVENT_CHECK_WAVE, 5000);
                            break;
                        case EVENT_WAVE_4:
                            if (GameObject* portcullis = me->GetMap()->GetGameObject(portcullisGUID))
                                portcullis->UseDoorOrButton();

                            Wave = 4;
                            WaveList.clear();

                            for (uint8 i = 0; i < 4; i++)
                            {
                                if (Creature* creature = me->SummonCreature(Wave4[i].entry, Wave4[i].x_pos, Wave4[i].y_pos, Wave4[i].z_pos, Wave4[i].o_pos))
                                {
                                    WaveList.push_back(creature->GetGUID());
                                    creature->GetMotionMaster()->MovePoint(0, MovePoint);
                                }
                            }

                            events.ScheduleEvent(EVENT_CHECK_WAVE, 5000);
                            break;
                        case EVENT_WAVE_5:
                            if (GameObject* portcullis = me->GetMap()->GetGameObject(portcullisGUID))
                                portcullis->UseDoorOrButton();

                            Wave = 5;
                            WaveList.clear();

                            for (uint8 i = 0; i < 5; i++)
                            {
                                if (Creature* creature = me->SummonCreature(Wave5[i].entry, Wave5[i].x_pos, Wave5[i].y_pos, Wave5[i].z_pos, Wave5[i].o_pos))
                                {
                                    WaveList.push_back(creature->GetGUID());
                                    creature->GetMotionMaster()->MovePoint(0, MovePoint);
                                }
                            }

                            events.ScheduleEvent(EVENT_CHECK_WAVE, 5000);
                            break;
                        case EVENT_WAVE_6:
                            if (GameObject* portcullis = me->GetMap()->GetGameObject(portcullisGUID))
                                portcullis->UseDoorOrButton();

                            Wave = 6;
                            WaveList.clear();

                            for (uint8 i = 0; i < 5; i++)
                            {
                                if (Creature* creature = me->SummonCreature(Wave6[i].entry, Wave6[i].x_pos, Wave6[i].y_pos, Wave6[i].z_pos, Wave6[i].o_pos))
                                {
                                    WaveList.push_back(creature->GetGUID());
                                    creature->GetMotionMaster()->MovePoint(0, MovePoint);
                                }
                            }

                            events.ScheduleEvent(EVENT_CHECK_WAVE, 5000);
                            break;
                        case EVENT_WAVE_7:
                            if (GameObject* portcullis = me->GetMap()->GetGameObject(portcullisGUID))
                                portcullis->UseDoorOrButton();

                            Wave = 7;
                            WaveList.clear();

                            for (uint8 i = 0; i < 4; i++)
                            {
                                if (Creature* creature = me->SummonCreature(Wave7[i].entry, Wave7[i].x_pos, Wave7[i].y_pos, Wave7[i].z_pos, Wave7[i].o_pos))
                                {
                                    WaveList.push_back(creature->GetGUID());
                                    creature->GetMotionMaster()->MovePoint(0, MovePoint);
                                }
                            }

                            events.ScheduleEvent(EVENT_CHECK_WAVE, 5000);
                            break;
                        case EVENT_WAVE_8:
                            if (GameObject* portcullis = me->GetMap()->GetGameObject(portcullisGUID))
                                portcullis->UseDoorOrButton();

                            Wave = 8;
                            WaveList.clear();

                            for (uint8 i = 0; i < 5; i++)
                            {
                                if (Creature* creature = me->SummonCreature(Wave8[i].entry, Wave8[i].x_pos, Wave8[i].y_pos, Wave8[i].z_pos, Wave8[i].o_pos))
                                {
                                    WaveList.push_back(creature->GetGUID());
                                    creature->GetMotionMaster()->MovePoint(0, MovePoint);
                                }
                            }

                            events.ScheduleEvent(EVENT_CHECK_WAVE, 5000);
                            break;
                        default:
                            break;
                    }
                }
            }

            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (!isEnraged && HealthBelowPct(20))
            {
                DoCast(SPELL_FRENZY);
                isEnraged = true;
            }

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_WHIRLWIND:
                        DoCast(SPELL_WHIRLWIND);
                        events.ScheduleEvent(EVENT_WHIRLWIND, urand(13000, 18000));
                        break;
                    case EVENT_CLEAVE:
                        DoCastVictim(SPELL_CLEAVE);
                        events.ScheduleEvent(EVENT_CLEAVE, urand(10000, 14000));
                        break;
                    case EVENT_MORTAL_STRIKE:
                        DoCastVictim(SPELL_MORTAL_STRIKE);
                        events.ScheduleEvent(EVENT_MORTAL_STRIKE, urand(14000, 16000));
                        break;
                }
            }
            DoMeleeAttackIfReady();
        }

        void JustSummoned(Creature* summon)
        {
            summon->SetReactState(REACT_AGGRESSIVE);
            summon->SetWalk(false);
        }

        private:
            uint8 Wave;
            uint8 Count;
            bool gythEvent;
            bool isEnraged;
            GuidVector WaveList;
            ObjectGuid victorGUID;
            ObjectGuid portcullisGUID;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_rend_blackhandAI>(creature);
    }
};

class npc_blackhand_victor_nefarius : public CreatureScript
{
    public:
        npc_blackhand_victor_nefarius() : CreatureScript("npc_blackhand_victor_nefarius") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_CHAOS_1               = 10,
                EVENT_CHAOS_2               = 11,
                EVENT_PATH_2                = 12,
                EVENT_PATH_3                = 13,
                EVENT_SUCCESS_1             = 14,
                EVENT_SUCCESS_2             = 15,
                EVENT_SUCCESS_3             = 16,

                SPELL_CHROMATIC_CHAOS       = 16337, // Self Cast hits 10339
                SPELL_VAELASTRASZZ_SPAWN    = 16354, // Self Cast Depawn one sec after

                NPC_GYTH                    = 10339,

                SAY_CHAOS_SPELL             = 9,
                SAY_SUCCESS                 = 10,
                SAY_FAILURE                 = 11,

                GOSSIP_ID                   = 21332,
                GOSSIP_OPTION_ID            = 0,

                NEFARIUS_PATH_2             = 2,
                NEFARIUS_PATH_3             = 3,

                GO_PORTCULLIS_ACTIVE        = 164726,
                GO_PORTCULLIS_TOBOSSROOMS   = 175186,
            };

            EventMap events;

            void Reset() override
            {
                me->setFaction(35);
                me->SetReactState(REACT_PASSIVE);
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == 1 && data == 1)
                {
                    me->StopMoving();
                    events.ScheduleEvent(EVENT_PATH_2, 9000);
                }

                if (type == 1 && data == 2)
                    events.ScheduleEvent(EVENT_SUCCESS_1, 5000);
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_PATH_2:
                            me->GetMotionMaster()->MoveSplinePath(NEFARIUS_PATH_2, false, true);
                            events.ScheduleEvent(EVENT_CHAOS_1, 7000);
                            break;
                        case EVENT_CHAOS_1:
                            {
                                if (Creature* gyth = me->FindNearestCreature(NPC_GYTH, 75.0f, true))
                                {
                                    me->SetFacingToObject(gyth);
                                    Talk(SAY_CHAOS_SPELL);
                                }

                                events.ScheduleEvent(EVENT_CHAOS_2, 2000);
                            }
                            break;
                        case EVENT_CHAOS_2:
                            DoCast(SPELL_CHROMATIC_CHAOS);
                            me->SetFacingTo(1.570796f);
                            break;
                        case EVENT_SUCCESS_1:
                            {
                                if (Unit* player = me->SelectNearestPlayer(60.0f))
                                {
                                    me->SetInFront(player);
                                    Talk(SAY_SUCCESS);

                                    if (GameObject* portcullis1 = me->FindNearestGameObject(GO_PORTCULLIS_ACTIVE, 65.0f))
                                        portcullis1->SetGoState(GO_STATE_ACTIVE);

                                    if (GameObject* portcullis2 = me->FindNearestGameObject(GO_PORTCULLIS_TOBOSSROOMS, 80.0f))
                                        portcullis2->SetGoState(GO_STATE_ACTIVE);
                                }

                                events.ScheduleEvent(EVENT_SUCCESS_2, 4000);
                            }
                            break;
                        case EVENT_SUCCESS_2:
                            DoCast(me, SPELL_VAELASTRASZZ_SPAWN);
                            me->DespawnOrUnsummon(1000);
                            break;
                        case EVENT_PATH_3:
                            me->GetMotionMaster()->MoveSplinePath(NEFARIUS_PATH_3, false, true);
                            break;
                    }
                }
            }
        };
};

void AddSC_boss_rend_blackhand()
{
    new boss_rend_blackhand();
    new npc_blackhand_victor_nefarius();
}

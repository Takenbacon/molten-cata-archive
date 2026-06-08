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
SDName: Boss_Majordomo_Executus
SD%Complete: 30
SDComment: Correct spawning and Event NYI
SDCategory: Molten Core
EndScriptData */

#include "ObjectMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "molten_core.h"
#include "Player.h"

enum Texts
{
    SAY_AGGRO           = 0,
    SAY_SPAWN           = 1,
    SAY_SLAY            = 2,
    SAY_SPECIAL         = 3,
    SAY_DEFEAT          = 4,

    SAY_OUTRO_1         = 7,
    SAY_OUTRO_2         = 8,

    SAY_VERY_WELL       = 9,
    SAY_SUMMON_1        = 10,
    SAY_SUMMON_2        = 5,
    SAY_ARRIVAL         = 6
};

enum Spells
{
    SPELL_MAGIC_REFLECTION  = 20619,
    SPELL_DAMAGE_REFLECTION = 21075,
    SPELL_BLAST_WAVE        = 20229,
    SPELL_AEGIS_OF_RAGNAROS = 20620,
    SPELL_TELEPORT          = 20618,
    SPELL_TELEPORT_VISUAL   = 19484,
    SPELL_SUMMON_RAGNAROS   = 19774,
};

#define GOSSIP_TEXT_1 4995
#define GOSSIP_TEXT_2 5011
#define GOSSIP_TEXT_3 5012
#define GOSSIP_SELECT_1 "Tell me more."
#define GOSSIP_SELECT_2 "What else do you have to say?"
#define GOSSIP_SELECT_3 "You challenged us and we have come. Where is this master you speak of?"


enum Events
{
    // Spells
    EVENT_AEGIS_OF_RAGNAROS     = 1,
    EVENT_MAGIC_REFLECTION      = 2,
    EVENT_DAMAGE_REFLECTION     = 3,
    EVENT_BLAST_WAVE            = 4,
    EVENT_TELEPORT              = 5,
    EVENT_ADDS_DISPELL          = 6,
    // Misc
    EVENT_OUTRO_1               = 7,
    EVENT_OUTRO_2               = 8,
    EVENT_OUTRO_3               = 9,
    EVENT_SUMMON_1              = 10,
    EVENT_SUMMON_2              = 11,
    EVENT_SUMMON_3              = 12,
    EVENT_SUMMON_4              = 13,
    EVENT_SUMMON_5              = 14
};

Position const NearCache = { 753.429871f, -1180.730225f, -118.352028f, 2.835092f };

class boss_majordomo : public CreatureScript
{
    public:
        boss_majordomo() : CreatureScript("boss_majordomo") { }

        struct boss_majordomoAI : public BossAI
        {
            boss_majordomoAI(Creature* creature) : BossAI(creature, BOSS_MAJORDOMO_EXECUTUS)
            {
            }

            void KilledUnit(Unit* /*victim*/) override
            {
                if (urand(0, 99) < 25)
                    Talk(SAY_SLAY);
            }

            void Reset() override
            {
                if (instance->GetBossState(BOSS_MAJORDOMO_EXECUTUS) == DONE)
                    return;

                _Reset();
            }

            void JustReachedHome() override
            {
                if (instance->GetBossState(BOSS_MAJORDOMO_EXECUTUS) == DONE)
                    return;

                instance->SetData(DATA_MAJORDOMO_RESET, 0);
            }

            void EnterCombat(Unit* who) override
            {
                BossAI::EnterCombat(who);
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_AEGIS_OF_RAGNAROS, 10000);
                events.ScheduleEvent(EVENT_MAGIC_REFLECTION, 30000);
                events.ScheduleEvent(EVENT_DAMAGE_REFLECTION, 15000);
                events.ScheduleEvent(EVENT_BLAST_WAVE, 10000);
                events.ScheduleEvent(EVENT_TELEPORT, 20000);
                events.ScheduleEvent(EVENT_ADDS_DISPELL, 20000);
                me->CallForHelp(30.0f);
            }

            void UpdateAI(uint32 diff) override
            {
                if (instance->GetBossState(BOSS_MAJORDOMO_EXECUTUS) != DONE)
                {
                    if (!UpdateVictim())
                        return;

                    events.Update(diff);

                    if (me->HasUnitState(UNIT_STATE_CASTING))
                        return;

                    // A fail safe, probably not needed.
                    if (HealthBelowPct(50))
                        DoCast(me, SPELL_AEGIS_OF_RAGNAROS, true);

                    if (uint32 eventId = events.ExecuteEvent())
                    {
                        switch (eventId)
                        {
                            case EVENT_AEGIS_OF_RAGNAROS:
                                DoCast(me, SPELL_AEGIS_OF_RAGNAROS, true);
                                events.ScheduleEvent(EVENT_AEGIS_OF_RAGNAROS, 10000);
                                break;
                            case EVENT_MAGIC_REFLECTION:
                                DoCast(me, SPELL_MAGIC_REFLECTION);
                                events.ScheduleEvent(EVENT_MAGIC_REFLECTION, 30000);
                                break;
                            case EVENT_DAMAGE_REFLECTION:
                                DoCast(me, SPELL_DAMAGE_REFLECTION);
                                events.ScheduleEvent(EVENT_DAMAGE_REFLECTION, 30000);
                                break;
                            case EVENT_BLAST_WAVE:
                                DoCastVictim(SPELL_BLAST_WAVE);
                                events.ScheduleEvent(EVENT_BLAST_WAVE, 10000);
                                break;
                            case EVENT_TELEPORT:
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1))
                                    DoCast(target, SPELL_TELEPORT);
                                events.ScheduleEvent(EVENT_TELEPORT, 20000);
                                break;
                            case EVENT_ADDS_DISPELL:
                                instance->SetData(DATA_MAJORDOMO_DISPELL, 0);
                                events.ScheduleEvent(EVENT_ADDS_DISPELL, 1000);
                                break;
                            default:
                                break;
                        }
                    }

                    DoMeleeAttackIfReady();
                }
                else
                {
                    events.Update(diff);

                    if (uint32 eventId = events.ExecuteEvent())
                    {
                        switch (eventId)
                        {
                            case EVENT_OUTRO_1:
                                Talk(SAY_OUTRO_1);
                                me->SetFacingTo(2.8350f);
                                events.ScheduleEvent(EVENT_OUTRO_2, 6000);
                                break;
                            case EVENT_OUTRO_2:
                                Talk(SAY_OUTRO_2);
                                events.ScheduleEvent(EVENT_OUTRO_3, 18000);
                                break;
                            case EVENT_OUTRO_3:
                                DoCast(SPELL_TELEPORT_VISUAL);
                                me->DespawnOrUnsummon(1500);
                                break;
                            case EVENT_SUMMON_1:
                                Talk(SAY_SUMMON_1);
                                me->SummonGameObject(GO_LAVA_SPLASH, RagnarosSummonPos.GetPositionX(), RagnarosSummonPos.GetPositionY(), RagnarosSummonPos.GetPositionZ(), RagnarosSummonPos.GetOrientation(), 0, 0, 0, 0);
                                me->SummonGameObject(GO_LAVA_STEAM, RagnarosSummonPos.GetPositionX(), RagnarosSummonPos.GetPositionY(), RagnarosSummonPos.GetPositionZ(), RagnarosSummonPos.GetOrientation(), 0, 0, 0, 0);
                                DoCast(SPELL_SUMMON_RAGNAROS);
                                events.ScheduleEvent(EVENT_SUMMON_2, 10000);
                                break;
                            case EVENT_SUMMON_2:
                                Talk(SAY_SUMMON_2);
                                events.ScheduleEvent(EVENT_SUMMON_3, 6000);
                                break;
                            case EVENT_SUMMON_3:
                                instance->instance->SummonCreature(NPC_RAGNAROS, RagnarosSummonPos);
                                events.ScheduleEvent(EVENT_SUMMON_4, 18000);
                                break;
                            case EVENT_SUMMON_4:
                                Talk(SAY_ARRIVAL);
                            default:
                                break;
                        }
                    }
                }
            }

            void MovementInform(uint32 type, uint32 id) override
            {
                if (type != POINT_MOTION_TYPE || id != 0)
                    return;

                events.ScheduleEvent(EVENT_OUTRO_1, 2000);
            }

            void EnterEvadeMode() override
            {
                if (instance->GetBossState(BOSS_MAJORDOMO_EXECUTUS) == DONE)
                    return;

                BossAI::EnterEvadeMode();
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_MAJORDOMO_SUBMIT)
                {
                    instance->UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, me->GetEntry(), me);
                    _JustDied();
                    me->setFaction(35);
                    me->AttackStop();
                    me->DeleteThreatList();
                    me->InterruptNonMeleeSpells(true);
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    Talk(SAY_DEFEAT);
                    me->GetMotionMaster()->MovePoint(0, NearCache);
                }
                else if (action == ACTION_START_RAGNAROS)
                {
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    events.ScheduleEvent(EVENT_SUMMON_1, 5000);
                }
                else if (action == ACTION_START_RAGNAROS_GOSSIP)
                {
                    me->setFaction(35);
                    me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                }
            }
        };

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SELECT_1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF+1);
            player->SEND_GOSSIP_MENU(GOSSIP_TEXT_1, creature->GetGUID());
            return true;
        }

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
        {
            player->PlayerTalkClass->ClearMenus();
            switch (action)
            {
                case GOSSIP_ACTION_INFO_DEF+1:
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SELECT_2, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF+2);
                    player->SEND_GOSSIP_MENU(GOSSIP_TEXT_2, creature->GetGUID());
                    break;
                case GOSSIP_ACTION_INFO_DEF+2:
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SELECT_3, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF+3);
                    player->SEND_GOSSIP_MENU(GOSSIP_TEXT_3, creature->GetGUID());
                    break;
                case GOSSIP_ACTION_INFO_DEF+3:
                    player->CLOSE_GOSSIP_MENU();
                    creature->AI()->Talk(SAY_VERY_WELL, player);
                    creature->AI()->DoAction(ACTION_START_RAGNAROS);
                    break;
            }
            return true;
        }

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<boss_majordomoAI>(creature);
        }
};

void AddSC_boss_majordomo()
{
    new boss_majordomo();
}

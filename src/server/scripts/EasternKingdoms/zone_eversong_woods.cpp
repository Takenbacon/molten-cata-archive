/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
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
#include "ScriptedGossip.h"
#include "ScriptedEscortAI.h"
#include "Player.h"

enum UnexpectedResults
{
    // Quest
    QUEST_UNEXPECTED_RESULT         = 8488,

    // Creatures
    NPC_GHARZUL                     = 15958,
    NPC_ANGERSHADE                  = 15656
};

class npc_apprentice_mirveda : public CreatureScript
{
public:
    npc_apprentice_mirveda() : CreatureScript("npc_apprentice_mirveda") { }

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) override
    {
        return true;
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), Summons(me) { }

        uint32 KillCount;
        ObjectGuid PlayerGUID;
        SummonList Summons;

        void Reset() override
        {
            KillCount = 0;
            PlayerGUID.Clear();
            Summons.DespawnAll();
            me->RestoreFaction();
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
        }

        void sQuestAccept(Player* player, Quest const* quest) override
        {
            if (quest->GetQuestId() == QUEST_UNEXPECTED_RESULT)
            {
                me->setFaction(734);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                PlayerGUID = player->GetGUID();

                me->SummonCreature(NPC_GHARZUL, 8745, -7134.32f, 35.22f, 0, TEMPSUMMON_CORPSE_DESPAWN, 4000);
                me->SummonCreature(NPC_ANGERSHADE, 8745, -7134.32f, 35.22f, 0, TEMPSUMMON_CORPSE_DESPAWN, 4000);
                me->SummonCreature(NPC_ANGERSHADE, 8745, -7134.32f, 35.22f, 0, TEMPSUMMON_CORPSE_DESPAWN, 4000);
            }
        }

        void JustSummoned(Creature* summoned) override
        {
            summoned->AI()->AttackStart(me);
            Summons.Summon(summoned);
        }

        void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/) override
        {
            ++KillCount;

            if (KillCount >= 3 && PlayerGUID)
            {
                if (Player* player = ObjectAccessor::GetPlayer(*me, PlayerGUID))
                    player->CompleteQuest(QUEST_UNEXPECTED_RESULT);

                Reset();
            }
        }

        void SummonedCreatureDespawns(Creature* summoned)
        {
            Summons.Despawn(summoned);
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (PlayerGUID)
            {
                if (Player* player = ObjectAccessor::GetPlayer(*me, PlayerGUID))
                {
                    player->FailQuest(QUEST_UNEXPECTED_RESULT);
                    me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                }
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

/*######
## npc_infused_crystal
######*/

enum InfusedCrystal
{
    // Quest
    QUEST_POWERING_OUR_DEFENSES     = 8490,

    // Says
    EMOTE                           = 0,

    // Creatures
    NPC_ENRAGED_WRAITH              = 17086,

    EVENT_SPAWN_1                   = 1 ,
    EVENT_SPAWN_2,
    EVENT_END,
    EVENT_RESET
};

class npc_infused_crystal : public CreatureScript
{
public:
    npc_infused_crystal() : CreatureScript("npc_infused_crystal") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), summons(me)
        {
            SetCombatMovement(false);
            counter = 0;
        }

        void IsSummonedBy(Unit* summoner) override
        {
            if (summoner->ToPlayer() && summoner->ToPlayer()->GetQuestStatus(QUEST_POWERING_OUR_DEFENSES) == QUEST_STATUS_INCOMPLETE)
            {
                counter = 6;
                PlayerGUID = summoner->GetGUID();
                events.ScheduleEvent(EVENT_SPAWN_1, 5000);
                events.ScheduleEvent(EVENT_RESET, 90000);
            }
            else
                me->DespawnOrUnsummon();
        }

        void JustSummoned(Creature* summoned) override
        {
            summoned->AI()->AttackStart(me);
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (PlayerGUID)
            {
                if (Player* player = ObjectAccessor::GetPlayer(*me, PlayerGUID))
                    if (player->GetQuestStatus(QUEST_POWERING_OUR_DEFENSES) == QUEST_STATUS_INCOMPLETE)
                        player->FailQuest(QUEST_POWERING_OUR_DEFENSES);
            }
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);
            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_SPAWN_1:
                    case EVENT_SPAWN_2:
                        for (uint8 i = 0; i < 3; i++)
                        {
                            Position pos = me->GetNearPosition(20.0f, frand((float)M_PI_2 * 3.0f, (float)M_PI_2 * 5.0f));
                            if (Creature* wraith = me->SummonCreature(NPC_ENRAGED_WRAITH, pos, TEMPSUMMON_DESPAWN_OUT_OF_COMBAT_OR_CORPSE_TIMED_DESPAWN, 20000))
                            {
                                wraith->AI()->AttackStart(me);
                                summons.Summon(wraith);
                            }
                        }
                        break;
                    case EVENT_END:
                        if (PlayerGUID)
                        {
                            if (Player* player = ObjectAccessor::GetPlayer(*me, PlayerGUID))
                            {
                                player->KilledMonsterCredit(16364);
                                Talk(EMOTE, PlayerGUID);
                            }
                        }

                        events.CancelEvent(EVENT_RESET);
                        me->DespawnOrUnsummon(5000);
                        break;
                    case EVENT_RESET:
                        JustDied(me);
                        summons.DespawnAll();
                        me->DespawnOrUnsummon();
                        break;
                }
            }
        }

        void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/) override
        {
            counter--;
            if (counter = 3)
                events.ScheduleEvent(EVENT_SPAWN_2, 5000);
            else if (counter == 0)
                events.ScheduleEvent(EVENT_END, 3000);
        }

    private:
        EventMap events;
        ObjectGuid PlayerGUID;
        uint8 counter;
        SummonList summons;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class npc_skymistress_gloaming : public CreatureScript
{
public:
    npc_skymistress_gloaming() : CreatureScript("npc_skymistress_gloaming") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            QUEST_RETURN_TO_SATHIEL         = 9135
        };

        void sQuestAccept(Player* player, Quest const* quest) override
        {
            if (quest->GetQuestId() == QUEST_RETURN_TO_SATHIEL)
                player->GetSession()->SendDiscoverNewTaxiNode(625);
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

void AddSC_eversong_woods()
{
    new npc_apprentice_mirveda();
    new npc_infused_crystal();
    new npc_skymistress_gloaming();
}

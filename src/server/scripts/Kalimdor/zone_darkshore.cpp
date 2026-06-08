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

#include "ScriptedCreature.h"
#include "ScriptMgr.h"

enum SoothingTheElements
{
    QUEST_SOOTHING_THE_ELEMENTS         = 13580,
    NPC_SOOTHING_THE_ELEMENTS_CREDIT    = 34371,
    NPC_FIRE_ELEMENTAL_REMNTANT         = 34368,
    NPC_FIRE_ELEMENTAL_RAGER            = 34370,

    TALK_EVENT_START                    = 0,
    TALK_EVENT_COMPLETED                = 1,
};

class npc_energized_soothing_totem_q12053 : public CreatureScript
{
public:
    npc_energized_soothing_totem_q12053() : CreatureScript("npc_energized_soothing_totem_q12053") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_energized_soothing_totem_q12053AI(creature);
    }

    struct npc_energized_soothing_totem_q12053AI : public ScriptedAI
    {
        npc_energized_soothing_totem_q12053AI(Creature* creature) : ScriptedAI(creature), summons(me) {  }

        SummonList summons;
        uint32 m_delayTimer,
        m_waveCounter;

        void Reset()
        {
            Talk(TALK_EVENT_START, me->GetCharmerOrOwnerOrOwnGUID());
            summons.DespawnAll();
            m_delayTimer = 4000;
            m_waveCounter = 0;
        }

        void JustSummoned(Creature* summoned)
        {
            summons.Summon(summoned);
            summoned->AI()->AttackStart(me);
        }

        void SummonedCreatureDies(Creature* summoned, Unit* /*who*/)
        {
            summons.Despawn(summoned);
            m_delayTimer = 4000;
        }

        void MoveInLineOfSight(Unit* /*who*/) { }
        void AttackedBy(Unit* /*who*/) { }

        void UpdateAI(uint32 diff)
        {
            if (summons.empty())
            {
                Position pos = { 5546.0f, 467.0f, 29.0f, 0.0f};
                pos.m_orientation = 3.95f;
                float x,y,z;
                if (m_waveCounter == 4)
                {
                    if (Player * pPlayer = me->GetCharmerOrOwnerPlayerOrPlayerItself())
                    {
                        pPlayer->KilledMonsterCredit(NPC_SOOTHING_THE_ELEMENTS_CREDIT);
                        Talk(TALK_EVENT_COMPLETED, pPlayer->GetGUID());
                    }
                    me->Kill(me);
                    return;
                }

                if (m_delayTimer < diff)
                {
                    // Spawn creatures
                    if (m_waveCounter < 3)
                    {
                        uint8 count = urand(2, 3);
                        for (uint32 i = 0; i < count; ++i)
                        {
                            me->GetRandomPoint(pos, 4.0f, x,y,z);
                            me->SummonCreature(NPC_FIRE_ELEMENTAL_REMNTANT, x, y, z, pos.GetOrientation(), TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 60000);
                        }
                    }
                    else if (m_waveCounter == 3)
                        me->SummonCreature(NPC_FIRE_ELEMENTAL_RAGER, pos, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 60000);
                    ++m_waveCounter;
                    m_delayTimer = 4000;
                }
                else m_delayTimer -= diff;

            }
        }

        void JustDied(Unit* killer)
        {
            if (killer != me) // If we kill ourselves, dont fail quest
                if (Player * pPlayer = me->GetCharmerOrOwnerPlayerOrPlayerItself())
                    pPlayer->FailQuest(QUEST_SOOTHING_THE_ELEMENTS);
        }
    };
};

class npc_doomspeaker_trevellion : public CreatureScript
{
public:
    npc_doomspeaker_trevellion() : CreatureScript("npc_doomspeaker_trevellion") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_doomspeaker_trevellionAI(creature);
    }

    struct npc_doomspeaker_trevellionAI : public ScriptedAI
    {
        npc_doomspeaker_trevellionAI(Creature* creature) : ScriptedAI(creature) { }

        uint8 eventPhase;
        uint32 eventTimer;
        ObjectGuid playerGUID;

        void Reset()
        {
            eventPhase = 0;
            eventTimer = 1000;
            playerGUID.Clear();
        }

        void StartEvent(ObjectGuid guid)
        {
            ++eventPhase;
            playerGUID = guid;
        }

        void UpdateAI(uint32 diff)
        {
            if (eventPhase)
            {
                if (eventTimer <= diff)
                {
                    if (eventPhase == 1)
                    {
                        Talk(0);
                    }
                    else if (eventPhase == 2)
                    {
                        if (Creature const * const thalya = GetClosestCreatureWithEntry(me, 34427, 15.0f))
                            thalya->AI()->Talk(0);
                    }
                    else if (eventPhase == 3)
                    {
                        Talk(1);
                    }
                    else if(eventPhase == 4)
                    {
                        if (Player * const player = Unit::GetPlayer(*me, playerGUID))
                            player->CastSpell(player, 65463, true);

                        Reset();
                        return;
                    }

                    ++eventPhase;
                    eventTimer = eventPhase != 4 ? 7000 : 5000;
                    return;
                }
                else
                    eventTimer -= diff;
            }

            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }
    };
};

typedef npc_doomspeaker_trevellion::npc_doomspeaker_trevellionAI doomspeakerAI;

class AreaTrigger_at_the_masters_glaive : public AreaTriggerScript
{
public:
    AreaTrigger_at_the_masters_glaive() : AreaTriggerScript("at_the_masters_glaive") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* trigger ) override
    {
        if (Creature* const doomspeaker = GetClosestCreatureWithEntry(player, 34326, 30.0f))
        {
            if (player->HasAura(65426) && player->GetQuestStatus(13948) == QUEST_STATUS_INCOMPLETE)
            {
                if (doomspeakerAI * const AI = static_cast<doomspeakerAI*>(doomspeaker->GetAI()))
                    if (AI->eventPhase == 0)
                        AI->StartEvent(player->GetGUID());
            }
        }
        return true;
    }
};

void AddSC_darkshore()
{
    new npc_energized_soothing_totem_q12053();
    new npc_doomspeaker_trevellion();
    new AreaTrigger_at_the_masters_glaive();
}

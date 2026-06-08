/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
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

GOPosition const PortalSP  = { 7746.380f, -2509.940f, 501.4720f, 1.117f, 0.0f, 0.0f, 0.0f, 1.0f };
Position const DeathwingSP = { 3919.505f, -3138.938f, 1042.473f, 0.548f };
Position const RagnarosSP  = { 4039.558f, -3061.701f, 972.6672f, 0.548f };

class npc_aronus : public CreatureScript
{
public:
    npc_aronus() : CreatureScript("npc_aronus") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            NPC_DEATHWING                   = 39867,
            NPC_RAGNAROS                    = 38806,

            SPELL_ARONUS_CUSTOM_RIDE        = 73518,
            SPELL_HYJAL_INTRO_PORT          = 73519,

            GO_EMERALD_PORTAL               = 202516,

            EVENT_REACHED_PORTAL            = 1,
            EVENT_TELEPORT,
            EVENT_START_PATH_2,
            EVENT_TALK_1,
            EVENT_START_PATH_3,
            EVENT_TALK_2,
            EVENT_SUMMON_RAGNAROS,
            EVENT_RAGNAROS_ATTACK,
            EVENT_START_PATH_4,
            EVENT_DROP_PLAYER,
            EVENT_FLY_AWAY
        };

        void PlayMusic(uint32 musicId)
        {
            if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                me->PlayDirectSound(musicId, player);
        }

        void IsSummonedBy(Unit* summoner) override
        {
            playerGUID = summoner->GetGUID();
            summoner->CastSpell(me, SPELL_ARONUS_CUSTOM_RIDE, true);
            PlayMusic(23521);
            me->GetMotionMaster()->MoveSplinePath(1, true, false, 9.0f);

            if (me->GetSplineDuration() > 2500)
                events.ScheduleEvent(EVENT_REACHED_PORTAL, me->GetSplineDuration() - 2500);
            else
                me->DespawnOrUnsummon(3000);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);
            
            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_REACHED_PORTAL:
                        me->SummonGameObject(GO_EMERALD_PORTAL, PortalSP, 5);
                        events.ScheduleEvent(EVENT_TELEPORT, 2500);
                        break;
                    case EVENT_TELEPORT:
                        DoCast(SPELL_HYJAL_INTRO_PORT);
                        events.ScheduleEvent(EVENT_START_PATH_2, 300);
                        break;
                    case EVENT_START_PATH_2:
                        me->GetMotionMaster()->MoveSplinePath(2, true, false, 9.0f);
                        events.ScheduleEvent(EVENT_TALK_1, me->GetSplineDuration());
                        break;
                    case EVENT_TALK_1:
                        Talk(0, playerGUID, true);
                        PlayMusic(23522);
                        events.ScheduleEvent(EVENT_START_PATH_3, 4000);
                        break;
                    case EVENT_START_PATH_3:
                        me->GetMotionMaster()->MoveSplinePath(3, true, false, 9.0f);
                        events.ScheduleEvent(EVENT_TALK_2, 50000);
                        break;
                    case EVENT_TALK_2:
                        Talk(1, playerGUID, true);
                        PlayMusic(23523);
                        me->SummonCreature(NPC_DEATHWING, DeathwingSP, TEMPSUMMON_TIMED_DESPAWN, 60000);

                        if (me->GetSplineDuration() > 5000)
                            events.ScheduleEvent(EVENT_SUMMON_RAGNAROS, me->GetSplineDuration() - 5000);
                        else
                            me->DespawnOrUnsummon(3000);
                        break;
                    case EVENT_SUMMON_RAGNAROS:
                        if (Creature* ragnaros = me->SummonCreature(NPC_RAGNAROS, RagnarosSP, TEMPSUMMON_TIMED_DESPAWN, 90000))
                        {
                            ragnarosGUID = ragnaros->GetGUID();
                            ragnaros->m_Events.AddEvent(new DelayEventTalkTo(ragnaros, 0, playerGUID, true), ragnaros->m_Events.CalculateTime(500));
                        }
                        events.ScheduleEvent(EVENT_RAGNAROS_ATTACK, 1500);
                        break;
                    case EVENT_RAGNAROS_ATTACK:
                        if (Creature* ragnaros = ObjectAccessor::GetCreature(*me, ragnarosGUID))
                            ragnaros->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK1H);
                        events.ScheduleEvent(EVENT_START_PATH_4, 6000);
                        break;
                    case EVENT_START_PATH_4:
                        Talk(2, playerGUID, true);
                        PlayMusic(23524);
                        me->GetMotionMaster()->MoveSplinePath(4, true, false, 25.0f);
                        events.ScheduleEvent(EVENT_DROP_PLAYER, me->GetSplineDuration() + 1000);
                        break;
                    case EVENT_DROP_PLAYER:
                        me->RemoveAllAuras();
                        events.ScheduleEvent(EVENT_FLY_AWAY, 3000);
                        break;
                    case EVENT_FLY_AWAY:
                        me->GetMotionMaster()->MoveSplinePath(5, true, false, 5.0f);
                        me->DespawnOrUnsummon(8000);
                        break;
                }
            }
        }

        void JustSummoned(Creature* summoned) override
        {
            summoned->setActive(true);
            summoned->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, playerGUID);
        }

    private:
        EventMap events;
        ObjectGuid playerGUID;
        ObjectGuid ragnarosGUID;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

/*####
# npc_omen
####*/

enum Omen
{
    NPC_OMEN                    = 15467,

    SPELL_OMEN_CLEAVE           = 15284,
    SPELL_OMEN_STARFALL         = 26540,
    SPELL_OMEN_SUMMON_SPOTLIGHT = 26392,
    SPELL_ELUNE_CANDLE          = 26374,

    GO_ELUNE_TRAP_1             = 180876,
    GO_ELUNE_TRAP_2             = 180877,

    EVENT_CAST_CLEAVE           = 1,
    EVENT_CAST_STARFALL         = 2,
    EVENT_DESPAWN               = 3,
};

class npc_omen : public CreatureScript
{
public:
    npc_omen() : CreatureScript("npc_omen") { }

    struct npc_omenAI : public ScriptedAI
    {
        npc_omenAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
            me->GetMotionMaster()->MovePoint(1, 7549.977f, -2855.137f, 456.9678f);
        }

        EventMap events;

        void MovementInform(uint32 type, uint32 pointId) override
        {
            if (type != POINT_MOTION_TYPE)
                return;

            if (pointId == 1)
            {
                me->SetHomePosition(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation());
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                if (Player* player = me->SelectNearestPlayer(40.0f))
                    AttackStart(player);
            }
        }

        void EnterCombat(Unit* /*attacker*/) override
        {
            events.Reset();
            events.ScheduleEvent(EVENT_CAST_CLEAVE, urand(3000, 5000));
            events.ScheduleEvent(EVENT_CAST_STARFALL, urand(8000, 10000));
        }

        void JustDied(Unit* /*killer*/) override
        {
            DoCast(SPELL_OMEN_SUMMON_SPOTLIGHT);
        }

        void SpellHit(Unit* /*caster*/, const SpellInfo* spell) override
        {
            if (spell->Id == SPELL_ELUNE_CANDLE)
            {
                if (me->HasAura(SPELL_OMEN_STARFALL))
                    me->RemoveAurasDueToSpell(SPELL_OMEN_STARFALL);

                events.RescheduleEvent(EVENT_CAST_STARFALL, urand(14000, 16000));
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            switch (events.ExecuteEvent())
            {
                case EVENT_CAST_CLEAVE:
                    DoCastVictim(SPELL_OMEN_CLEAVE);
                    events.ScheduleEvent(EVENT_CAST_CLEAVE, urand(8000, 10000));
                    break;
                case EVENT_CAST_STARFALL:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                        DoCast(target, SPELL_OMEN_STARFALL);
                    events.ScheduleEvent(EVENT_CAST_STARFALL, urand(14000, 16000));
                    break;
            }

            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_omenAI(creature);
    }
};

class npc_giant_spotlight : public CreatureScript
{
public:
    npc_giant_spotlight() : CreatureScript("npc_giant_spotlight") { }

    struct npc_giant_spotlightAI : public ScriptedAI
    {
        npc_giant_spotlightAI(Creature* creature) : ScriptedAI(creature) { }

        EventMap events;

        void Reset() override
        {
            events.Reset();
            events.ScheduleEvent(EVENT_DESPAWN, 5*MINUTE*IN_MILLISECONDS);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (events.ExecuteEvent() == EVENT_DESPAWN)
            {
                if (GameObject* trap = me->FindNearestGameObject(GO_ELUNE_TRAP_1, 5.0f))
                    trap->RemoveFromWorld();

                if (GameObject* trap = me->FindNearestGameObject(GO_ELUNE_TRAP_2, 5.0f))
                    trap->RemoveFromWorld();

                if (Creature* omen = me->FindNearestCreature(NPC_OMEN, 5.0f, false))
                    omen->DespawnOrUnsummon();

                me->DespawnOrUnsummon();
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_giant_spotlightAI(creature);
    }
};

void AddSC_moonglade()
{
    new npc_aronus();
    new npc_omen();
    new npc_giant_spotlight();
}

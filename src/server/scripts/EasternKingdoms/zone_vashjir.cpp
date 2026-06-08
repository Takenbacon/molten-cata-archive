/*
 * Copyright (C) 2008-2012 TrinityCore <http://www.trinitycore.org/>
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
SDName: vashjir
SD%Complete: 0
SDComment: Quest support: 25477
SDCategory: Vashj'ir
EndScriptData */

/* ContentData
moanah_stormhoof
EndContentData */

#include "ScriptPCH.h"
#include "Vehicle.h"

/*######
## moanah_stormhoof
######*/

class moanah_stormhoof : public CreatureScript
{
public:
    moanah_stormhoof() : CreatureScript("moanah_stormhoof") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new moanah_stormhoofAI (creature);
    }

    struct moanah_stormhoofAI : public ScriptedAI
    {
        moanah_stormhoofAI(Creature* c) : ScriptedAI(c) { }

        void MoveInLineOfSight(Unit* who)
        {
            ScriptedAI::MoveInLineOfSight(who);

            if (who->GetTypeId() != TYPEID_UNIT)
                return;

            if (who->GetEntry() == 40223 && me->IsWithinDistInMap(who, 6.0f) && who->GetCharmerOrOwner())
            {
                who->CastSpell(who, 75385, true);
                who->ToCreature()->DisappearAndDie();
            }
        }
    };
};

class npc_abyssal_seahorse : public CreatureScript
{
public:
    npc_abyssal_seahorse() : CreatureScript("npc_abyssal_seahorse") { }

    enum Spells
    {
        SPELL_SPEED_WARNING         = 86257,
        SPELL_BUCK_LEFT_WARNING     = 86255,
        SPELL_BUCK_RIGHT_WARNING    = 86256,

        // triggered on dummy aura removal
        SPELL_SPEED_CHECK           = 86254,
        SPELL_LEFT_CHECK            = 86253,
        SPELL_RIGHT_CHECK           = 86252,

        SPELL_RIDE_VEHICLE          = 57346,
        SPELL_PECK_PUFFERFISH       = 86328,
        SPELL_GRIP                  = 74633,
        SPELL_VICTORY_EMOTE         = 87372,
        SPELL_KILL_CREDIT           = 75538,
        SPELL_ENTER_VEHICLE         = 74573
    };

    enum Misc
    {
        PATH_SPAWN              = 1,
        PATH_QUEST              = 2,

        GRIP_PENALTY            = 20,
        NPC_ABYSSAL_LURE        = 39942
    };

    enum Quotes
    {
        EMOTE_START,
        EMOTE_DISTRACTED,
        EMOTE_HOLD,
        EMOTE_NONE,
        EMOTE_RIGHT,
        EMOTE_LEFT,
        EMOTE_GRIP,
        EMOTE_GOOD
    };

    enum Events
    {
        EVENT_MOVE              = 1,
        EVENT_CATCH_LURE,
        EVENT_CATCH_LURE_2,
        EVENT_FAIL_DESPAWN,
        EVENT_START_MOVEMENT,
        EVENT_END
    };

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void InitializeAI()
        {
            done = false;
            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
            me->SetReactState(REACT_PASSIVE);
            me->SetSpeed(MOVE_SWIM, 2.0f, true);
            me->SetUnitMovementFlags(MOVEMENTFLAG_SWIMMING | MOVEMENTFLAG_DISABLE_GRAVITY);
            me->GetMotionMaster()->MoveSplinePath(PATH_SPAWN);
            events.ScheduleEvent(EVENT_CATCH_LURE, me->GetSplineDuration() + 100);
        }

        void PassengerBoarded(Unit* who, int8 seatId, bool apply)
        {
            if (apply)
            {
                switch (seatId)
                {
                    case 0: // Lure seat
                        who->AddUnitTypeMask(UNIT_MASK_ACCESSORY);
                        break;
                    case 1: // Player seat
                        Talk(EMOTE_START);
                        Talk(EMOTE_NONE);

                        passengerGUID = who->GetGUID();
                        events.ScheduleEvent(EVENT_START_MOVEMENT, 500);

                        DoCast(me, SPELL_GRIP, true);
                        if (Aura * aur = me->GetAura(SPELL_GRIP))
                            aur->SetStackAmount(80);
                        break;
                }
            }

            if (!apply && who->GetTypeId() == TYPEID_PLAYER)
            {
                events.Reset();
                me->DespawnOrUnsummon(1000);
            }
        }

        void OnCharmed(bool /*apply*/) { }

        void OnSpellClick(Unit* /*player*/, bool& /*result*/)
        {
            events.CancelEvent(EVENT_FAIL_DESPAWN);
        }

        void SpellHitTarget(Unit* target, const SpellInfo * spell)
        {
            if (done)
                return;

            // Check if player has triggered aura (removed when correct spell is cast)
            // if true - apply penalty
            bool checkFailed = false;

            switch(spell->Id)
            {
                case SPELL_SPEED_CHECK:
                case SPELL_LEFT_CHECK:
                case SPELL_RIGHT_CHECK:
                    if(!target->HasAura(spell->Effects[EFFECT_0].BasePoints))
                        checkFailed = true;
                    break;
                case SPELL_PECK_PUFFERFISH:
                    target->CastSpell(me, SPELL_RIDE_VEHICLE, true);
                    break;
                default:
                    return;
            }

            if (checkFailed)
            {
                Aura* aur = me->GetAura(SPELL_GRIP);
                if(!aur || aur->GetStackAmount() <= GRIP_PENALTY)
                {
                    me->GetVehicleKit()->RemoveAllPassengers();
                    me->ForcedDespawn(1000);
                }
                else
                {
                    aur->ModStackAmount(-GRIP_PENALTY);
                    Talk(EMOTE_GRIP, passengerGUID);
                    Talk(EMOTE_NONE, passengerGUID);
                }
            }
            else
            {
                Talk(EMOTE_GOOD, passengerGUID);
                Talk(EMOTE_NONE, passengerGUID);
            }
        }

        void UpdateAI(uint32 diff)
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch(eventId)
                {
                    case EVENT_MOVE:
                        {
                            // Notify player -  each aura triggers
                            // a check after 2 seconds
                            switch(urand(0, 2))
                            {
                                case 0:
                                    Talk(EMOTE_LEFT, passengerGUID);
                                    Talk(EMOTE_NONE, passengerGUID);
                                    DoCast(me, SPELL_BUCK_LEFT_WARNING, true);
                                    break;
                                case 1:
                                    Talk(EMOTE_HOLD, passengerGUID);
                                    Talk(EMOTE_NONE, passengerGUID);
                                    DoCast(me, SPELL_SPEED_WARNING, true);
                                    break;
                                case 2:
                                    Talk(EMOTE_RIGHT, passengerGUID);
                                    Talk(EMOTE_NONE, passengerGUID);
                                    DoCast(me, SPELL_BUCK_RIGHT_WARNING, true);
                                    break;
                            }
                            events.ScheduleEvent(EVENT_MOVE, urand(6000, 9000));
                            break;
                        }
                    case EVENT_CATCH_LURE:
                        if (Creature* lure = me->FindNearestCreature(NPC_ABYSSAL_LURE, 30.0f, true))
                        {
                            lure->StopMovingAndDisableMovementGenerators();
                            me->GetMotionMaster()->Clear();
                            me->GetMotionMaster()->MoveSplinePoint(lure->GetPosition(), 0.0f, false);
                            events.ScheduleEvent(EVENT_CATCH_LURE_2, me->GetSplineDuration());
                        }
                        break;
                    case EVENT_CATCH_LURE_2:
                        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                        Talk(EMOTE_DISTRACTED, me->GetOwnerGUID());
                        DoCast(me, SPELL_PECK_PUFFERFISH, true);
                        events.ScheduleEvent(EVENT_FAIL_DESPAWN, 6000);
                        break;
                    case EVENT_FAIL_DESPAWN:
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                        me->GetMotionMaster()->Clear();
                        me->GetMotionMaster()->MovePoint(0, me->GetHomePosition());
                        me->DespawnOrUnsummon(4000);
                        break;
                    case EVENT_START_MOVEMENT:
                        me->SetSpeed(MOVE_RUN, 4.7f, true);
                        me->GetMotionMaster()->MoveSplinePath(PATH_QUEST);
                        events.ScheduleEvent(EVENT_END, me->GetSplineDuration());
                        events.ScheduleEvent(EVENT_MOVE, 6000);
                        break;
                    case EVENT_END:
                        events.Reset();
                        me->GetMotionMaster()->MoveIdle();
                        DoCast(me, SPELL_KILL_CREDIT, true);
                        DoCast(me, SPELL_VICTORY_EMOTE, false);
                        done = true;
                        me->GetVehicleKit()->RemoveAllPassengers();
                        me->DespawnOrUnsummon(3000);
                        break;
                }
            }
        }

    private:
        EventMap events;
        ObjectGuid passengerGUID;
        bool done;
    };

    CreatureAI * GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_abyssal_lure : public CreatureScript
{
public:
    npc_abyssal_lure() : CreatureScript("npc_abyssal_lure") { }

    enum
    {
        SPELL_LURE_ROPE         = 74536,
        POINT_MOVE              = 1
    };

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void MovementInform(uint32 type, uint32 id)
        {
            if(type == POINT_MOTION_TYPE && id == POINT_MOVE)
            {
                me->SetHomePosition(-4896.85f, 3808.43f, -147.63f, 0.0f);
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MoveRandom(5.0f);
            }
        }

        void IsSummonedBy(Unit* summoner)
        {
            me->SetUnitMovementFlags(MOVEMENTFLAG_SWIMMING | MOVEMENTFLAG_DISABLE_GRAVITY);
            DoCast(me, SPELL_LURE_ROPE, true);
            summonerGUID = summoner->GetGUID();
            me->GetMotionMaster()->MovePoint(POINT_MOVE, -4896.85f, 3808.43f, -147.63f);
            me->DespawnOrUnsummon(12000);
        }

    private:
        ObjectGuid summonerGUID;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

enum GimmeShelter
{
    QUEST_GIMME_SHELTER         = 25587,
    ENTRY_FIRST_CREDIT          = 46316,
    ENTRY_SECOND_CREDIT         = 46312,
};

class AreaTrigger_at_smugglers_scar : public AreaTriggerScript
{
public:
    AreaTrigger_at_smugglers_scar() : AreaTriggerScript("at_smugglers_scar") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* trigger ) override
    {
        if (player->GetQuestStatus(QUEST_GIMME_SHELTER) != QUEST_STATUS_INCOMPLETE)
            return true;

        // First quest trigger - in cave
        if (trigger->id == 6315)
        {
            player->KilledMonsterCredit(ENTRY_FIRST_CREDIT);
            if (Creature* trigger = player->FindNearestCreature(ENTRY_FIRST_CREDIT, 20.0f))
                trigger->AI()->Talk(0, player->GetGUID(), true);

        }
        // Second quest trigger - outside cave
        else
        {
            // Must have first completed to trigger second
            QuestStatusMap::iterator itr = player->getQuestStatusMap().find(QUEST_GIMME_SHELTER);
            if (itr == player->getQuestStatusMap().end())
                return false;

            if (itr->second.CreatureOrGOCount[0] != 0)
                player->KilledMonsterCredit(ENTRY_SECOND_CREDIT);
        }
        return true;
    }
};

class npc_faceless_defiler : public CreatureScript
{
public:
    npc_faceless_defiler() : CreatureScript("npc_faceless_defiler") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_faceless_defilerAI(creature);
    }

    struct npc_faceless_defilerAI : public ScriptedAI
    {
        npc_faceless_defilerAI(Creature* creature) : ScriptedAI(creature) { }

        void JustDied(Unit* /*killer*/)
        {
            if (Creature* totem = me->FindNearestCreature(42054, 40.f))
                if (Player * player = totem->GetCharmerOrOwnerPlayerOrPlayerItself())
                    player->KilledMonsterCredit(42027);
        }

        void UpdateAI(uint32 /*diff*/)
        {
            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }
    };
};

void AddSC_vashjir()
{
    new moanah_stormhoof();
    new npc_abyssal_seahorse();
    new npc_abyssal_lure();
    new AreaTrigger_at_smugglers_scar();
    new npc_faceless_defiler();
}

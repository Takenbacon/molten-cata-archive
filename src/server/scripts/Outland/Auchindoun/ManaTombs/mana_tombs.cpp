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

#include "ScriptedEscortAI.h"
#include "mana_tombs.h"

enum Shaheen
{
    QUEST_HARD_WORK             = 10218,

    NPC_SHAHEEN                 = 19671,
    NPC_CONSORTIUM_LABORER      = 19672,
    NPC_ETHEREAL_SPELLBINDER    = 18312,
    NPC_ETHEREAL_THEURGIST      = 18315,
    NPC_ETHEREAL_SORCERER       = 18313,
    NPC_ETHEREAL_CRYPT_RAIDER   = 18311,
    NPC_NEXUS_TERROR            = 19307,
    NPC_SHADOW_LORD_XIRAXIS     = 19666,

    SPELL_ETHEREAL_TELEPORT     = 34427,

    EMOTE_TELEPORT              = 0,
    SAY_SPAWN,
    EMOTE_PANEL,
    SAY_CHOP,
    SAY_WATCH,
    SAY_ESCORT_START,
    SAY_FIRST_STOP,
    SAY_FIRST_STOP_COMPLETE,
    SAY_COLLECTOR_SEARCH,
    SAY_COLLECTOR_FOUND,
    SAY_SECOND_STOP,
    SAY_THIRD_STOP,
    SAY_REST,
    SAY_READY_GO,
    SAY_BREAK_OVER,
    SAY_FINAL_STOP_2,
    SAY_XIRAXIS_DEAD,
    SAY_COMPLETE
};

Position const LaborersPos[2][3] =
{
    {
        { -353.3450f, -69.6579f, -0.9601f, 3.2848f },
        { -356.2941f, -67.7613f, -0.9620f, 3.2848f },
        { -355.0843f, -72.8012f, -0.9599f, 3.2848f }
    },
    {
        { -365.2027f, -77.3121f, -0.9526f, 2.6002f },
        { -372.2917f, -64.1368f, -0.9593f, 4.5895f },
        { -373.1522f, -82.2420f, -0.9587f, 1.5969f }
    }
};

class npc_cryo_engineer_shaheen : public CreatureScript
{
public:
    npc_cryo_engineer_shaheen() : CreatureScript("npc_cryo_engineer_shaheen") { }

    struct creature_script_impl : public npc_escortAI
    {
        creature_script_impl(Creature* creature) : npc_escortAI(creature) { }

        void InitializeAI() override
        {
            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
            DoCast(SPELL_ETHEREAL_TELEPORT);
            DelayAction(1, 2000);
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case 1:
                    Talk(EMOTE_TELEPORT);
                    DelayAction(2, 3000);
                    break;
                case 2:
                    if (Player* player = me->SelectNearestPlayer(100.0f))
                        Talk(SAY_SPAWN, player);
                    DelayAction(3, 2000);
                    break;
                case 3:
                    me->GetMotionMaster()->MoveSplinePoint(-357.1188f, -66.4128f, -0.9640f);
                    DelayAction(4, me->GetSplineDuration() + 250);
                    break;
                case 4:
                    me->SetFacingTo(0.709f);
                    Talk(EMOTE_PANEL);
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_WORK_MINING);
                    DelayAction(5, 5000);
                    break;
                case 5:
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_NONE);
                    me->SetFacingTo(5.654f);
                    for (uint8 i = 0; i < 3; i++)
                        if (Creature* laborer = me->SummonCreature(NPC_CONSORTIUM_LABORER, LaborersPos[0][i]))
                        {
                            laborer->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_NONE);
                            laborer->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                            laborer->CastSpell(laborer, SPELL_ETHEREAL_TELEPORT);
                            laborerGUIDs.push_back(laborer->GetGUID());
                        }
                    DelayAction(6, 3000);
                    break;
                case 6:
                    Talk(SAY_CHOP);
                    me->GetMotionMaster()->MoveSplinePoint(-362.876f, -71.333f, -0.960f);
                    for (uint8 i = 0; i < 3; i++)
                        if (Creature* laborer = ObjectAccessor::GetCreature(*me, laborerGUIDs[i]))
                            laborer->GetMotionMaster()->MoveSplinePoint(LaborersPos[1][i], 0.0f, false);
                    DelayAction(7, 3000);
                    DelayAction(8, me->GetSplineDuration() + 250);
                    break;
                case 7:
                    for (uint8 i = 0; i < 3; i++)
                        if (Creature* laborer = ObjectAccessor::GetCreature(*me, laborerGUIDs[i]))
                        {
                            laborer->SetFacingTo(LaborersPos[1][i].GetOrientation());
                            laborer->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_WORK_MINING);
                        }
                    break;
                case 8:
                    Talk(SAY_WATCH);
                    me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_WORK_MINING);
                    break;
                case 9:
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_NONE);
                    break;
                case 10:
                    Talk(SAY_READY_GO);
                    break;
                case 11:
                    Talk(SAY_FINAL_STOP_2);
                    break;
                case 12:
                    Talk(SAY_XIRAXIS_DEAD);
                    SetEscortPaused(false);
                    break;
            }
        }

        void sQuestAccept(Player* player, Quest const* quest) override
        {
            if (quest->GetQuestId() == QUEST_HARD_WORK)
            {
                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_NONE);
                Talk(SAY_ESCORT_START);
                Start(true, false, player->GetGUID(), quest);
            }
        }

        void JustSummoned(Creature* summon) override
        {
            if (Player* player = GetPlayerForEscort())
                summon->AI()->AttackStart(player);
        }

        void DelayAction(int32 action, uint32 time)
        {
            me->m_Events.AddEvent(new DelayEventDoAction(me, action), me->m_Events.CalculateTime(time));
        }

        void EnterCombat(Unit* who) override
        {
            if (who->ToCreature() && who->GetEntry() == NPC_NEXUS_TERROR)
                Talk(SAY_THIRD_STOP);
        }

        void WaypointReached(uint32 waypointId) override
        {
            switch (waypointId)
            {
                case 7:
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                    Talk(SAY_FIRST_STOP);
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_WORK_MINING);
                    // summon first wave
                    me->SummonCreature(NPC_ETHEREAL_THEURGIST, -375.86f, -129.16f, -0.95f, 4.82f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 60000);
                    me->SummonCreature(NPC_ETHEREAL_THEURGIST, -370.67f, -199.79f, -0.95f, 1.52f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 60000);
                    me->SummonCreature(NPC_ETHEREAL_SPELLBINDER, -371.12f, -129.07f, -0.95f, 4.82f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 60000);
                    me->SummonCreature(NPC_ETHEREAL_SPELLBINDER, -375.18f, -199.58f, -0.95f, 1.52f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 60000);
                    break;
                case 8:
                    Talk(SAY_FIRST_STOP_COMPLETE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_NONE);
                    break;
                case 9:
                    Talk(SAY_COLLECTOR_SEARCH);
                    break;
                case 13:
                    Talk(SAY_COLLECTOR_FOUND);
                    break;
                case 17:
                    Talk(SAY_SECOND_STOP);
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_WORK_MINING);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                    // summon second wave
                    me->SummonCreature(NPC_ETHEREAL_SORCERER, -278.17f, -195.50f, 0.68f, 1.22f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 60000);
                    me->SummonCreature(NPC_ETHEREAL_SORCERER, -234.51f, -197.03f, -0.95f, 1.92f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 60000);
                    me->SummonCreature(NPC_ETHEREAL_CRYPT_RAIDER, -282.28f, -194.44f, 0.44f, 1.22f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 60000);
                    me->SummonCreature(NPC_ETHEREAL_CRYPT_RAIDER, -231.15f, -194.53f, -0.95f, 1.52f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 60000);
                    DelayAction(9, 15000);
                    break;
                case 24:
                    // summon third wave
                    me->SummonCreature(NPC_NEXUS_TERROR, -37.30f, -222.44f, -0.33f, 3.01f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 240000);
                    me->SummonCreature(NPC_NEXUS_TERROR, -15.76f, -225.36f, 0.79f, 2.93f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 240000);
                    break;
                case 29:
                    Talk(SAY_REST);
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_WORK_MINING);
                    DelayAction(10, 30000);
                    break;
                case 30:
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_NONE);
                    Talk(SAY_BREAK_OVER);
                    break;
                case 40:
                    SetEscortPaused(true);
                    me->SummonCreature(NPC_SHADOW_LORD_XIRAXIS, -47.10f, -0.49f, -0.95f, 3.45f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 60000);
                    break;
                case 43:
                    Talk(SAY_COMPLETE);
                    if (Player* player = GetPlayerForEscort())
                        player->GroupEventHappens(QUEST_HARD_WORK, me);
                    break;
            }
        }

    private:
        GuidVector laborerGUIDs;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

enum Xiraxis
{
    SAY_XIRAXIS_SPAWN               = 0,
    SAY_FINAL_STOP_1,
    SAY_FINAL_STOP_3
};

class npc_shadow_lord_xiraxis : public CreatureScript
{
public:
    npc_shadow_lord_xiraxis() : CreatureScript("npc_shadow_lord_xiraxis") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void IsSummonedBy(Unit* /*summoner*/) override
        {
            Talk(SAY_SPAWN);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
            me->GetMotionMaster()->MoveSplinePath(1);
            me->m_Events.AddEvent(new DelayEventDoAction(me, 1), me->m_Events.CalculateTime(me->GetSplineDuration()));
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (Creature* shaheen = me->FindNearestCreature(NPC_SHAHEEN, 200.0f))
                shaheen->AI()->DoAction(12);
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case 1:
                    Talk(SAY_FINAL_STOP_1);
                    if (Creature* shaheen = me->FindNearestCreature(NPC_SHAHEEN, 50.0f))
                        shaheen->m_Events.AddEvent(new DelayEventDoAction(shaheen, 11), me->m_Events.CalculateTime(4000));
                    me->m_Events.AddEvent(new DelayEventDoAction(me, 2), me->m_Events.CalculateTime(8000));
                    break;
                case 2:
                    Talk(SAY_FINAL_STOP_3);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
                    if (Creature* shaheen = me->FindNearestCreature(NPC_SHAHEEN, 50.0f))
                        AttackStart(shaheen);
                    break;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

enum Yor
{
    SPELL_DOUBLE_BREATH             = 38361,
    SPELL_STOMP                     = 36405,

    EVENT_DOUBLE_BREATH             = 1,
    EVENT_STOMP                     = 2
};

class npc_yor : public CreatureScript
{
public:
    npc_yor() : CreatureScript("npc_yor") { }

    struct npc_yorAI : public ScriptedAI
    {
        npc_yorAI(Creature* creature) : ScriptedAI(creature) { }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_DOUBLE_BREATH, urand(6000, 9000));
            events.ScheduleEvent(EVENT_STOMP, 10000);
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
                    case EVENT_DOUBLE_BREATH:
                        if (me->IsWithinDist(me->GetVictim(), ATTACK_DISTANCE))
                            DoCastVictim(SPELL_DOUBLE_BREATH);
                        events.ScheduleEvent(EVENT_DOUBLE_BREATH, urand(6000, 9000));
                        break;
                    case EVENT_STOMP:
                        DoCast(SPELL_STOMP);
                        events.ScheduleEvent(EVENT_STOMP, 10000);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_yorAI(creature);
    }
};

class go_mana_tombs_teleporter : public GameObjectScript
{
public:

    go_mana_tombs_teleporter() : GameObjectScript("go_mana_tombs_teleporter")
    {
        summonedOnce = false;
    }

private:

    bool OnGossipHello(Player* player, GameObject* go) override
    {
        if (summonedOnce)
            return true;

        return false;
    }

    bool OnGossipSelect(Player* player, GameObject* go, uint32 /*sender*/, uint32 action) override
    {
        player->CLOSE_GOSSIP_MENU();

        go->SummonCreature(NPC_SHAHEEN, -351.345f, -69.7118f, -0.875432f, 4.34587f);
        summonedOnce = true;

        return true;
    }

    bool summonedOnce;
};

enum StatisChamber
{
    QUEST_STASIS_CHAMBER            = 10977,
    NPC_PAXIVI                      = 22928,

    QUEST_SHAFFAR_STASIS_CHAMBER    = 10981,
    NPC_YOR                         = 22930
};

class go_mana_tombs_statis_chamber : public GameObjectScript
{
public:
    go_mana_tombs_statis_chamber() : GameObjectScript("go_mana_tombs_statis_chamber") { }

private:
    bool OnGossipHello(Player* player, GameObject* go) override
    {
        player->GroupEventHappens(QUEST_STASIS_CHAMBER, go);
        if (Creature* pax = go->SummonCreature(NPC_PAXIVI, go->GetPosition()))
        {
            pax->AI()->Talk(0);
            pax->m_Events.AddEvent(new DelayEventTalkTo(pax, 1, player->GetGUID(), false), pax->m_Events.CalculateTime(5000));
        }
        return false;
    }
};

class go_shaffars_statis_chamber : public GameObjectScript
{
public:
    go_shaffars_statis_chamber() : GameObjectScript("go_shaffars_statis_chamber") { }

private:
    bool OnGossipHello(Player* player, GameObject* go) override
    {
        player->GroupEventHappens(QUEST_SHAFFAR_STASIS_CHAMBER, go);
        go->SummonCreature(NPC_YOR, go->GetPosition());
        return false;
    }
};

void AddSC_mana_tombs()
{
    new npc_cryo_engineer_shaheen();
    new npc_shadow_lord_xiraxis();
    new npc_yor();
    new go_mana_tombs_teleporter();
    new go_mana_tombs_statis_chamber();
    new go_shaffars_statis_chamber();
}
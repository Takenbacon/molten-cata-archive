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

#include "ScriptedGossip.h"
#include "ScriptedEscortAI.h"
#include "GameObjectAI.h"
#include "PassiveAI.h"
#include "Vehicle.h"
#include "CellVisitors.hpp"
#include "ObjectVisitors.hpp"

/*######
##Quest 12848
######*/

#define GCD_CAST    1

enum UnworthyInitiate
{
    SPELL_SOUL_PRISON_CHAIN_SELF    = 54612,
    SPELL_SOUL_PRISON_CHAIN         = 54613,
    SPELL_DK_INITIATE_VISUAL        = 51519,

    SPELL_ICY_TOUCH                 = 52372,
    SPELL_PLAGUE_STRIKE             = 52373,
    SPELL_BLOOD_STRIKE              = 52374,
    SPELL_DEATH_COIL                = 52375,

    SAY_EVENT_START                 = 0,
    SAY_EVENT_ATTACK                = 1,

    EVENT_ICY_TOUCH                 = 1,
    EVENT_PLAGUE_STRIKE             = 2,
    EVENT_BLOOD_STRIKE              = 3,
    EVENT_DEATH_COIL                = 4
};

enum UnworthyInitiatePhase
{
    PHASE_CHAINED,
    PHASE_UNCHAINED,
    PHASE_TO_EQUIP,
    PHASE_EQUIPING,
    PHASE_EQUIPPED,
    PHASE_THREATEN,
    PHASE_TO_ATTACK,
    PHASE_ATTACKING,
};

uint32 acherus_soul_prison[12] =
{
    191577,
    191580,
    191581,
    191582,
    191583,
    191584,
    191585,
    191586,
    191587,
    191588,
    191589,
    191590
};

uint32 acherus_unworthy_initiate[5] =
{
    29519,
    29520,
    29565,
    29566,
    29567
};

class npc_unworthy_initiate : public CreatureScript
{
public:
    npc_unworthy_initiate() : CreatureScript("npc_unworthy_initiate") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_unworthy_initiateAI(creature);
    }

    struct npc_unworthy_initiateAI : public ScriptedAI
    {
        npc_unworthy_initiateAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
            me->SetReactState(REACT_PASSIVE);
            if (!me->GetCurrentEquipmentId())
                me->SetCurrentEquipmentId(me->GetOriginalEquipmentId());

            wait_timer = 0;
            anchorX = 0.f;
            anchorY = 0.f;
        }

        void Initialize()
        {
            anchorGUID.Clear();
            phase = PHASE_CHAINED;
        }

        ObjectGuid playerGUID;
        UnworthyInitiatePhase phase;
        uint32 wait_timer;
        float anchorX, anchorY;
        ObjectGuid anchorGUID;

        EventMap events;

        void Reset() override
        {
            Initialize();
            events.Reset();
            me->setFaction(7);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
            me->SetUInt32Value(UNIT_FIELD_BYTES_1, 8);
            me->LoadEquipment(0, true);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_ICY_TOUCH, 1000, GCD_CAST);
            events.ScheduleEvent(EVENT_PLAGUE_STRIKE, 3000, GCD_CAST);
            events.ScheduleEvent(EVENT_BLOOD_STRIKE, 2000, GCD_CAST);
            events.ScheduleEvent(EVENT_DEATH_COIL, 5000, GCD_CAST);
        }

        void EventStart(Creature* anchor, Player* target)
        {
            wait_timer = 5000;
            phase = PHASE_UNCHAINED;

            me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0);
            me->RemoveAurasDueToSpell(SPELL_SOUL_PRISON_CHAIN_SELF);
            me->RemoveAurasDueToSpell(SPELL_SOUL_PRISON_CHAIN);

            me->SetFacingToObject(anchor);

            float z;
            anchor->GetContactPoint(me, anchorX, anchorY, z, 1.0f);

            playerGUID = target->GetGUID();
        }

        void UpdateAI(uint32 diff) override
        {
            switch (phase)
            {
                case PHASE_CHAINED:
                    if (!anchorGUID)
                    {
                        if (Creature* anchor = me->FindNearestCreature(29521, 30))
                        {
                            anchor->AI()->SetGUID(me->GetGUID());
                            anchor->CastSpell(me, SPELL_SOUL_PRISON_CHAIN, true);
                            anchorGUID = anchor->GetGUID();
                        }

                        float dist = 99.0f;
                        GameObject* prison = NULL;

                        for (uint8 i = 0; i < 12; ++i)
                        {
                            if (GameObject* temp_prison = me->FindNearestGameObject(acherus_soul_prison[i], 30))
                            {
                                if (me->IsWithinDist(temp_prison, dist, false))
                                {
                                    dist = me->GetDistance2d(temp_prison);
                                    prison = temp_prison;
                                }
                            }
                        }

                        if (prison)
                            prison->ResetDoorOrButton();
                    }
                    break;
                case PHASE_UNCHAINED:
                    if (wait_timer)
                    {
                        if (wait_timer <= diff)
                        {
                            if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                                Talk(SAY_EVENT_START, player);

                            phase = PHASE_TO_EQUIP;
                            wait_timer = 5000;
                        }
                        else
                            wait_timer -= diff;
                    }
                    break;
                case PHASE_TO_EQUIP:
                    if (wait_timer)
                    {
                        if (wait_timer <= diff)
                        {
                            me->GetMotionMaster()->MoveSplinePoint(anchorX, anchorY, me->GetPositionZ());
                            phase = PHASE_EQUIPING;
                            wait_timer = me->GetSplineDuration() + 250;
                        }
                        else
                            wait_timer -= diff;
                    }
                    break;
                case PHASE_EQUIPING:
                    if (wait_timer)
                    {
                        if (wait_timer <= diff)
                        {
                            me->HandleEmoteCommand(EMOTE_ONESHOT_USE_STANDING);
                            phase = PHASE_EQUIPPED;
                            wait_timer = 3000;
                        }
                        else
                            wait_timer -= diff;
                    }
                    break;
                case PHASE_EQUIPPED:
                    if (wait_timer)
                    {
                        if (wait_timer <= diff)
                        {
                            DoCast(SPELL_DK_INITIATE_VISUAL);

                            if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                                me->SetFacingToObject(player);

                            phase = PHASE_THREATEN;
                            wait_timer = 3000;
                        }
                        else
                            wait_timer -= diff;
                    }
                    break;
                case PHASE_THREATEN:
                    if (wait_timer)
                    {
                        if (wait_timer <= diff)
                        {
                            if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                                Talk(SAY_EVENT_ATTACK, player);
                            me->HandleEmoteCommand(EMOTE_ONESHOT_POINT_NO_SHEATHE);
                            phase = PHASE_TO_ATTACK;
                            wait_timer = 3000;
                        }
                        else
                            wait_timer -= diff;
                    }
                    break;
                case PHASE_TO_ATTACK:
                    if (wait_timer)
                    {
                        if (wait_timer <= diff)
                        {
                            me->setFaction(14);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                            phase = PHASE_ATTACKING;

                            if (Player* target = ObjectAccessor::GetPlayer(*me, playerGUID))
                                AttackStart(target);

                            wait_timer = 0;
                        }
                        else
                            wait_timer -= diff;
                    }
                    break;
                case PHASE_ATTACKING:
                    if (!UpdateVictim())
                        return;

                    events.Update(diff);

                    if (uint32 eventId = events.ExecuteEvent())
                    {
                        switch (eventId)
                        {
                            case EVENT_ICY_TOUCH:
                                DoCastVictim(SPELL_ICY_TOUCH);
                                events.DelayEvents(1000, GCD_CAST);
                                events.ScheduleEvent(EVENT_ICY_TOUCH, 5000, GCD_CAST);
                                break;
                            case EVENT_PLAGUE_STRIKE:
                                DoCastVictim(SPELL_PLAGUE_STRIKE);
                                events.DelayEvents(1000, GCD_CAST);
                                events.ScheduleEvent(EVENT_PLAGUE_STRIKE, 5000, GCD_CAST);
                                break;
                            case EVENT_BLOOD_STRIKE:
                                DoCastVictim(SPELL_BLOOD_STRIKE);
                                events.DelayEvents(1000, GCD_CAST);
                                events.ScheduleEvent(EVENT_BLOOD_STRIKE, 5000, GCD_CAST);
                                break;
                            case EVENT_DEATH_COIL:
                                DoCastVictim(SPELL_DEATH_COIL);
                                events.DelayEvents(1000, GCD_CAST);
                                events.ScheduleEvent(EVENT_DEATH_COIL, 5000, GCD_CAST);
                                break;
                        }
                    }

                    DoMeleeAttackIfReady();
                    break;
            }
        }
    };
};

class npc_unworthy_initiate_anchor : public CreatureScript
{
public:
    npc_unworthy_initiate_anchor() : CreatureScript("npc_unworthy_initiate_anchor") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_unworthy_initiate_anchorAI(creature);
    }

    struct npc_unworthy_initiate_anchorAI : public PassiveAI
    {
        npc_unworthy_initiate_anchorAI(Creature* creature) : PassiveAI(creature) { }

        ObjectGuid prisonerGUID;

        void SetGUID(ObjectGuid guid, int32 /*id*/) override
        {
            if (!prisonerGUID)
                prisonerGUID = guid;
        }

        ObjectGuid GetGUID(int32 /*id*/) const override
        {
            return prisonerGUID;
        }
    };
};

class go_acherus_soul_prison : public GameObjectScript
{
public:
    go_acherus_soul_prison() : GameObjectScript("go_acherus_soul_prison") { }

    bool OnGossipHello(Player* player, GameObject* go) override
    {
        if (Creature* anchor = go->FindNearestCreature(29521, 15))
            if (ObjectGuid prisonerGUID = anchor->AI()->GetGUID())
                if (Creature* prisoner = ObjectAccessor::GetCreature(*player, prisonerGUID))
                    if (auto* ai = ENSURE_AI(npc_unworthy_initiate::npc_unworthy_initiateAI, prisoner->AI()))
                        ai->EventStart(anchor, player);

        return false;
    }
};

 /*######
## npc_eye_of_acherus
######*/

class npc_eye_of_acherus : public CreatureScript
{
    public:
        npc_eye_of_acherus() : CreatureScript("npc_eye_of_acherus") { }

        struct npc_eye_of_acherusAI : public ScriptedAI
        {
            npc_eye_of_acherusAI(Creature* creature) : ScriptedAI(creature)
            {
                me->SetDisplayId(me->GetCreatureTemplate()->Modelid1);
            }

            enum EyeOfAcherus
            {
                SPELL_EYE_VISUAL            = 51892,
                SPELL_EYE_FLIGHT_BOOST      = 51923,
                SPELL_EYE_FLIGHT            = 51890,

                EVENT_RISE                  = 1,
                EVENT_WAIT,
                EVENT_MOVE_START,
                EVENT_REACHED_POINT,

                TALK_MOVE_START             = 0,
                TALK_CONTROL                = 1,

                ENTRY_LANDGREN              = 28558
            };

            void InitializeAI() override
            {
                if (Unit* owner = me->GetCharmerOrOwner())
                    if (Player* playerOwner = owner->ToPlayer())
                        playerOwner->SendAutoRepeatCancel(me);

                me->SetDisableGravity(true);
                me->SetControlled(true, UNIT_STATE_ROOT);
                events.ScheduleEvent(EVENT_RISE, 3000);
            }

            void OnCharmed(bool /*apply*/) override { }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_RISE:
                        {
                            me->SetControlled(false, UNIT_STATE_ROOT);
                            Position pos = me->GetPosition();
                            pos.m_positionZ += 12.0f;
                            me->GetMotionMaster()->MoveTakeoff(0, pos);
                            events.ScheduleEvent(EVENT_WAIT, me->GetSplineDuration());
                            break;
                        }
                        case EVENT_WAIT:
                            me->SetControlled(true, UNIT_STATE_ROOT);
                            events.ScheduleEvent(EVENT_MOVE_START, 2000);
                            break;
                        case EVENT_MOVE_START:
                            if (Unit* owner = me->GetCharmerOrOwner())
                                Talk(TALK_MOVE_START, owner->GetGUID(), true);

                            me->SetControlled(false, UNIT_STATE_ROOT);
                            me->GetMotionMaster()->MoveSplinePath(1, true, false, 20.0f);
                            events.ScheduleEvent(EVENT_REACHED_POINT, me->GetSplineDuration() + 500);
                            break;
                        case EVENT_REACHED_POINT:
                            DoCast(me, SPELL_EYE_FLIGHT);
                            me->SetCanFly(true);

                            if (Creature* landgren = me->FindNearestCreature(ENTRY_LANDGREN, 200.0f))
                                landgren->AI()->SetGUID(me->GetGUID());

                            if (Unit* owner = me->GetCharmerOrOwner())
                            {
                                me->setFaction(owner->getFaction());
                                Talk(TALK_CONTROL, owner->GetGUID(), true);
                            }
                            break;
                    }
                }
            }

        private:
            EventMap events;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_eye_of_acherusAI(creature);
        }
};

class npc_high_abbot_landgren : public CreatureScript
{
public:
    npc_high_abbot_landgren() : CreatureScript("npc_high_abbot_landgren") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum Abbot
        {
            ACTION_SCHEDULE_TALKS                           = 1,
            ACTION_RESET,

            ENTRY_EYE_OF_ACHERUS                            = 28511,
            ENTRY_HAVENSHIRE_MALE_CITIZEN                   = 28662,
            ENTRY_HAVENSHIRE_FEMALE_CITIZEN                 = 28660,
            ENTRY_AVALON_MALE_CITIZEN                       = 28560,
            ENTRY_AVALON_FEMALE_CITIZEN                     = 28559,
            ENTRY_ABBENDIS                                  = 28548,

            SAY_HAVENSHIRE_MALE_LOST_EVERYTHING             = 0,
            SAY_ABBENDIS_FIGHT_BACK                         = 0,
            SAY_ABBENDIS_CRUSH                              = 1,
            SAY_ABBOT_LIGHT                                 = 0,
            SAY_AVALON_MALE_WIFE_CHILDREN                   = 0,
            SAY_HAVENSHIRE_FEMALE_HUSBAND_BROTHERS          = 0,
            SAY_AVALON_MALE_LIGHT_ABANDONED                 = 1,
            SAY_ABBENDIS_SILENCE                            = 2,
            SAY_HAVENSHIRE_FEMALE_LOST                      = 1,
            SAY_HAVENSHIRE_MALE_STABLES_MILL                = 1,
            SAY_ABBENDIS_CRUSADERS                          = 3,
            SAY_AVALON_FEMALE_STAY                          = 0,
            SAY_ABBENDIS_PURE_OF_HEART                      = 4,
            SAY_ABBOT_CROWD_GASP                            = 1,
            SAY_ABBOT_WORRY                                 = 2
        };

        class DelayEventTalkToEyeOwner : public BasicEvent
        {
        public:
            DelayEventTalkToEyeOwner(Creature* talker, uint32 text, ObjectGuid eyeGUID) : me(talker), m_text(text), m_eye(eyeGUID) { }

        private:
            bool Execute(uint64 /*time*/, uint32 /*diff*/)
            {
                Creature* eye = ObjectAccessor::GetCreature(*me, m_eye);

                if (!me->IsAIEnabled() || !eye || me->GetDistance(eye) > 50.0f || !eye->GetCharmerOrOwner())
                    return true;

                me->AI()->Talk(m_text, eye->GetCharmerOrOwnerGUID(), true);

                return true;
            }

            Creature* me;
            uint32 m_text;
            ObjectGuid m_eye;
        };

        void ScheduleTalk(Creature* creature, uint32 textId, uint32 time, ObjectGuid eyeGUID)
        {
            creature->m_Events.AddEvent(new DelayEventTalkToEyeOwner(creature, textId, eyeGUID), creature->m_Events.CalculateTime(time));
        }

        void SetGUID(ObjectGuid guid, int32 /*id*/) override
        {
            std::list<Creature*> havenshireMaleCitizens;
            std::list<Creature*> havenshireFemaleCitizens;
            std::list<Creature*> avalonMaleCitizens;
            std::list<Creature*> avalonFemaleCitizens;
            me->GetCreatureListWithEntryInGrid(havenshireMaleCitizens, ENTRY_HAVENSHIRE_MALE_CITIZEN, 50.0f);
            me->GetCreatureListWithEntryInGrid(havenshireFemaleCitizens, ENTRY_HAVENSHIRE_FEMALE_CITIZEN, 50.0f);
            me->GetCreatureListWithEntryInGrid(avalonMaleCitizens, ENTRY_AVALON_MALE_CITIZEN, 50.0f);
            me->GetCreatureListWithEntryInGrid(avalonFemaleCitizens, ENTRY_AVALON_FEMALE_CITIZEN, 50.0f);

            if (havenshireMaleCitizens.empty() || havenshireFemaleCitizens.empty() ||
                avalonMaleCitizens.empty() || avalonFemaleCitizens.empty())
                return;

            // What are we to do? We've lost everything!
            if (Creature* havenshireMale = Trinity::Containers::SelectRandomContainerElement(havenshireMaleCitizens))
                ScheduleTalk(havenshireMale, SAY_HAVENSHIRE_MALE_LOST_EVERYTHING, 100, guid);

            // We fight! We push them back, just as we have always done!
            // The Scourge are a blemish upon these pristine lands.  By the might of my creators,
            // I will crush every last one of their decrepit bones under my heel.
            if (Creature* abbendis = me->FindNearestCreature(ENTRY_ABBENDIS, 50.0f))
            {
                ScheduleTalk(abbendis, SAY_ABBENDIS_FIGHT_BACK, 6000, guid);
                ScheduleTalk(abbendis, SAY_ABBENDIS_CRUSH, 12000, guid);
            }

            // What does the Light say to you now, Abbendis!
            ScheduleTalk(me, SAY_ABBOT_LIGHT, 18000, guid);

            // I didn't see the Light step in to save my wife and children!
            if (Creature* avalonMale = Trinity::Containers::SelectRandomContainerElement(avalonMaleCitizens))
                ScheduleTalk(avalonMale, SAY_AVALON_MALE_WIFE_CHILDREN, 22000, guid);

            // Nor my husband and brothers!
            if (Creature* havenshireFemale = Trinity::Containers::SelectRandomContainerElement(havenshireFemaleCitizens))
                ScheduleTalk(havenshireFemale, SAY_HAVENSHIRE_FEMALE_HUSBAND_BROTHERS, 27000, guid);

            // The Light has abandoned us!
            if (Creature* avalonMale = Trinity::Containers::SelectRandomContainerElement(avalonMaleCitizens))
                ScheduleTalk(avalonMale, SAY_AVALON_MALE_LIGHT_ABANDONED, 32000, guid);

            // SILENCE! The Light has not abandoned us! The Light is stronger than ever among the pure!
            if (Creature* abbendis = me->FindNearestCreature(ENTRY_ABBENDIS, 50.0f))
                ScheduleTalk(abbendis, SAY_ABBENDIS_SILENCE, 35000, guid);

            // Havenshire is lost!
            if (Creature* havenshireFemale = Trinity::Containers::SelectRandomContainerElement(havenshireFemaleCitizens))
                ScheduleTalk(havenshireFemale, SAY_HAVENSHIRE_FEMALE_LOST, 37000, guid);

            // The stables and mill are left abandoned! What will happen to our horses?
            if (Creature* havenshireMale = Trinity::Containers::SelectRandomContainerElement(havenshireMaleCitizens))
                ScheduleTalk(havenshireMale, SAY_HAVENSHIRE_MALE_STABLES_MILL, 42000, guid);

            // We are sending crusaders to reclaim what is rightfully ours!
            // Any Scourge that stand in our way will be turned to ashes.
            if (Creature* abbendis = me->FindNearestCreature(ENTRY_ABBENDIS, 50.0f))
                ScheduleTalk(abbendis, SAY_ABBENDIS_CRUSADERS, 47000, guid);

            // Where do you expect us to stay? New Avalon cannot hold all of us!
            if (Creature* avalonMale = Trinity::Containers::SelectRandomContainerElement(avalonFemaleCitizens))
                ScheduleTalk(avalonMale, SAY_AVALON_FEMALE_STAY, 52000, guid);

            // The pure of heart will be allowed to remain in New Avalon.
            // Those that the inquisitors find bereft of the holy Light will be turned away.
            if (Creature* abbendis = me->FindNearestCreature(ENTRY_ABBENDIS, 50.0f))
                ScheduleTalk(abbendis, SAY_ABBENDIS_PURE_OF_HEART, 57000, guid);

            // The crowd gasps.
            ScheduleTalk(me, SAY_ABBOT_CROWD_GASP, 63000, guid);

            // But none of you could possibly have anything to worry about, right?
            ScheduleTalk(me, SAY_ABBOT_WORRY, 66000, guid);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

Position const ValkyrSP[5] =
{
    { 2465.47f, -5567.30f, 372.16f, 1.64f },
    { 2434.52f, -5588.56f, 372.16f, 3.26f },
    { 2455.59f, -5618.32f, 372.16f, 4.59f },
    { 2439.31f, -5608.69f, 372.16f, 3.77f },
    { 2486.72f, -5598.66f, 372.16f, 6.02f }
};

class npc_highlord_darion_mograine_acherus : public CreatureScript
{
public:
    npc_highlord_darion_mograine_acherus() : CreatureScript("npc_highlord_darion_mograine_acherus") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), valkyrsSummoned(false) {}

        bool valkyrsSummoned;

        enum Darion
        {
            ENTRY_VALKYR_BATTLE_MAIDEN = 28487,
            ENTRY_BARON_RIVENDARE = 28445,

            EVENT_PLAY_SOUND = 1,

            EVENT_RIVENDARE_EMOTE = 2,
            EVENT_RESET = 3,

            SOUNDID_DARK_WHISPER = 12893,
            SOUNDID_HORN_BLOW = 10843,

            SAY_CALL_ARMIES = 0,
            SAY_APOCALYPSE = 1
        };

        void InitializeAI() override
        {
            events.ScheduleEvent(EVENT_PLAY_SOUND, urand(60000, 90000));
        }

        void sQuestReward(Player* player, Quest const* quest, uint32 /*opt*/)
        {
            if (quest->GetQuestId() != 12657)
                return;

            if (!valkyrsSummoned)
            {
                for (uint8 i = 0; i < 5; i++)
                    me->SummonCreature(ENTRY_VALKYR_BATTLE_MAIDEN, ValkyrSP[i], TEMPSUMMON_TIMED_DESPAWN, 30000);

                valkyrsSummoned = true;
                events.ScheduleEvent(EVENT_RESET, 30000);
            }

            Talk(SAY_CALL_ARMIES, player->GetGUID(), true);
            me->m_Events.AddEvent(new DelayEventBlowHorn(me, player->GetGUID()), me->m_Events.CalculateTime(5000));
            me->m_Events.AddEvent(new DelayEventBlowHorn(me, player->GetGUID(), true), me->m_Events.CalculateTime(8000));
            me->m_Events.AddEvent(new DelayEventTalkTo(me, SAY_APOCALYPSE, player->GetGUID(), true), me->m_Events.CalculateTime(12000));
        }

        class DelayEventBlowHorn : public BasicEvent
        {
        public:
            DelayEventBlowHorn(Creature* creature, ObjectGuid targetGuid, bool rivendare = false) : m_creature(creature), m_targetGuid(targetGuid), m_rivendare(rivendare) {}

        private:
            bool Execute(uint64 /*time*/, uint32 /*diff*/)
            {
                if (m_rivendare)
                {
                    if (Creature* rivendare = m_creature->FindNearestCreature(ENTRY_BARON_RIVENDARE, 20.0f))
                    {
                        rivendare->HandleEmoteCommand(EMOTE_ONESHOT_CREATURE_SPECIAL);
                        if (Player* player = ObjectAccessor::GetPlayer(*m_creature, m_targetGuid))
                            rivendare->PlayDirectSound(SOUNDID_HORN_BLOW, player);
                    }
                }
                else
                {
                    std::list<Creature*> valkyrList;
                    m_creature->GetCreatureListWithEntryInGrid(valkyrList, ENTRY_VALKYR_BATTLE_MAIDEN, 50.0f);
                    if (Player* player = ObjectAccessor::GetPlayer(*m_creature, m_targetGuid))
                        for (auto& valkyr : valkyrList)
                            valkyr->PlayDirectSound(SOUNDID_HORN_BLOW, player);
                }

                return true;
            }

            Creature* m_creature;
            ObjectGuid m_targetGuid;
            bool m_rivendare;
        };

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_PLAY_SOUND:
                    me->PlayDirectSound(SOUNDID_DARK_WHISPER);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_EXCLAMATION);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_SHOUT);
                    events.ScheduleEvent(EVENT_PLAY_SOUND, urand(60000, 90000));
                    break;
                case EVENT_RESET:
                    valkyrsSummoned = false;
                    break;
                }
            }
        }

        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

/*######
## npc_death_knight_initiate
######*/

class npc_death_knight_initiate : public CreatureScript
{
public:
    npc_death_knight_initiate() : CreatureScript("npc_death_knight_initiate") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public CombatAI
    {
        creature_script_impl(Creature* creature) : CombatAI(creature), bDuel(false) { }

        enum DeathKnight
        {
            SPELL_DUEL                  = 52996,
            SPELL_DUEL_VICTORY          = 52994,
            SPELL_DUEL_FLAG             = 52991,

            SAY_DUEL                    = 0,
            SAY_DUEL_BEGIN_IN           = 1,
            SAY_DUEL_BEGIN_3            = 2,
            SAY_DUEL_BEGIN_2            = 3,
            SAY_DUEL_BEGIN_1            = 4,

            ACTION_START_DUEL           = 1,
            ACTION_RESET                = 2,

            FACTION_HOSTILE             = 2068
        };

        ObjectGuid duelerGUID;
        bool bDuel;

        void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
        {
            player->CLOSE_GOSSIP_MENU();

            Talk(SAY_DUEL, player);

            me->GetMotionMaster()->MoveDistract(5000);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_UNK_15);
            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

            player->CastSpell(me, SPELL_DUEL, false);
            player->CastSpell(player, SPELL_DUEL_FLAG, true);

            duelerGUID = player->GetGUID();

            bDuel = true;

            me->SetFacingToObject(player);

            me->m_Events.AddEvent(new DelayEventTalkTo(me, SAY_DUEL_BEGIN_IN, duelerGUID, true), me->m_Events.CalculateTime(1000));
            me->m_Events.AddEvent(new DelayEventTalkTo(me, SAY_DUEL_BEGIN_3, duelerGUID, true), me->m_Events.CalculateTime(2000));
            me->m_Events.AddEvent(new DelayEventTalkTo(me, SAY_DUEL_BEGIN_2, duelerGUID, true), me->m_Events.CalculateTime(3000));
            me->m_Events.AddEvent(new DelayEventTalkTo(me, SAY_DUEL_BEGIN_1, duelerGUID, true), me->m_Events.CalculateTime(4000));
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_DUEL), me->m_Events.CalculateTime(5000));
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESET), me->m_Events.CalculateTime(60000));
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_START_DUEL:
                    me->GetMotionMaster()->Clear();
                    me->StopMoving();
                    me->setFaction(FACTION_HOSTILE);
                    if (Unit* unit = ObjectAccessor::GetUnit(*me, duelerGUID))
                        AttackStart(unit);
                    break;
                case ACTION_RESET:
                    if (!me->GetVictim())
                        me->DespawnOrUnsummon();
                    else
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESET), me->m_Events.CalculateTime(60000));
                    break;
            }
        }

        void Reset() override
        {
            bDuel = false;
            duelerGUID.Clear();
            me->RestoreFaction();
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_UNK_15);
            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            CombatAI::Reset();
        }

        void SpellHit(Unit* caster, const SpellInfo* spellInfo) override
        {
            if (bDuel && caster->GetGUID() != duelerGUID)
                me->RemoveAurasDueToSpell(spellInfo->Id, caster->GetGUID());
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (bDuel && attacker->IsControlledByPlayer())
            {
                if (attacker->GetGUID() != duelerGUID && attacker->GetOwnerGUID() != duelerGUID) // other players cannot help
                    damage = 0;

                if (damage >= me->GetHealth())
                {
                    damage = me->GetHealth() -1;
                    attacker->RemoveGameObject(SPELL_DUEL_FLAG, true);
                    attacker->AttackStop();
                    me->AttackStop();
                    me->RestoreFaction();
                    me->CastSpell(attacker, SPELL_DUEL_VICTORY, true);
                    me->RemoveAllAurasOnEvade();
                    me->AddAura(7267, me);
                    me->DespawnOrUnsummon(5000);
                }
            }
        }

        void EnterEvadeMode() { }

        void UpdateAI(uint32 uiDiff) override
        {
            if (bDuel && me->GetVictim() && me->GetVictim()->GetGUID() == duelerGUID && me->GetVictim()->HealthBelowPct(10))
            {
                me->GetVictim()->CastSpell(me->GetVictim(), 7267, true); // beg
                me->GetVictim()->RemoveGameObject(SPELL_DUEL_FLAG, true);
                CombatAI::EnterEvadeMode();
                return;
            }

            CombatAI::UpdateAI(uiDiff);
        }
    };
};

/*######
## npc_dark_rider_of_acherus
######*/

class npc_dark_rider_of_acherus : public CreatureScript
{
    public:
        npc_dark_rider_of_acherus() : CreatureScript("npc_dark_rider_of_acherus") { }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature), phase(0), timer(0) { }

            enum DarkRider
            {
                SAY_DARK_RIDER              = 0,
                SPELL_DESPAWN_HORSE         = 52267
            };

            void IsSummonedBy(Unit* who) override
            {
                if (who->GetTypeId() != TYPEID_UNIT)
                    return;

                targetGUID = who->GetGUID();
                me->SetWalk(true);
                me->SetSpeed(MOVE_RUN, 0.4f);
                me->GetMotionMaster()->MoveChase(who);
                phase = 1;
                timer = 5000;
            }

            void UpdateAI(uint32 diff) override
            {
                if (!phase || !targetGUID)
                    return;

                if (timer <= diff)
                {
                    switch (phase)
                    {
                       case 1:
                            me->GetMotionMaster()->Clear();
                            Talk(SAY_DARK_RIDER);
                            timer = 5000;
                            phase = 2;
                            break;
                        case 2:
                            if (Unit* target = ObjectAccessor::GetCreature(*me, targetGUID))
                            {
                                DoCast(target, SPELL_DESPAWN_HORSE, true);
                                target->ToCreature()->DespawnOrUnsummon(3000);
                                target->HandleEmoteCommand(EMOTE_ONESHOT_MOUNT_SPECIAL);
                            }

                            phase = 0;
                            me->DespawnOrUnsummon(3000);
                            break;
                    }
                }
                else
                    timer -= diff;
            }

        private:
            uint32 timer;
            uint32 phase;
            ObjectGuid targetGUID;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }
};

/*######
## npc_salanar_the_horseman
######*/

class npc_salanar_the_horseman : public CreatureScript
{
public:
    npc_salanar_the_horseman() : CreatureScript("npc_salanar_the_horseman") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum Salanar
        {
            SPELL_REALM_OF_SHADOWS            = 52693,
            SPELL_EFFECT_STOLEN_HORSE         = 52263,
            SPELL_DELIVER_STOLEN_HORSE        = 52264,
            SPELL_CALL_DARK_RIDER             = 52266,
            SPELL_EFFECT_OVERTAKE             = 52349
        };

        void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
        {
            player->CLOSE_GOSSIP_MENU();
            player->CastSpell(player, SPELL_REALM_OF_SHADOWS, true);
        }

        void SpellHit(Unit* who, const SpellInfo* spell) override
        {
            if (spell->Id != SPELL_DELIVER_STOLEN_HORSE)
                return;

            if (who->GetTypeId() == TYPEID_UNIT && who->IsVehicle())
                if (Unit* charmer = who->GetCharmer())
                    if (charmer->HasAura(SPELL_EFFECT_STOLEN_HORSE))
                    {
                        who->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                        charmer->RemoveAurasDueToSpell(SPELL_EFFECT_STOLEN_HORSE);
                        charmer->ExitVehicle();
                        who->setFaction(me->getFaction());
                        who->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                        who->CastSpell(who, SPELL_CALL_DARK_RIDER, true);
                    }
        }

        void IsSummonedBy(Unit* who) override
        {
            me->DespawnOrUnsummon(20000);

            if (who->GetTypeId() != TYPEID_UNIT || !who->IsVehicle() || me->GetEntry() != 28788)
                return;

            Player* player = nullptr;

            if (Unit* charmer = who->GetCharmer())
                player = charmer->ToPlayer();

            if (!player)
                return;

            if (player->GetQuestStatus(12687) != QUEST_STATUS_INCOMPLETE)
                return;

            Position pos;
            me->GetContactPoint(who, pos.m_positionX, pos.m_positionY, pos.m_positionZ, 0.7f);
            me->GetMotionMaster()->MoveSplinePoint(pos, 1.0f);
            me->m_Events.AddEvent(new DelayEventTalkTo(me, 0, player->GetGUID(), true), me->m_Events.CalculateTime(me->GetSplineDuration() + 2000));
            me->m_Events.AddEvent(new DelayEventFinishQuest(me, player->GetGUID(), who->GetGUID()), me->m_Events.CalculateTime(me->GetSplineDuration() + 3500));
        }

        class DelayEventFinishQuest : public BasicEvent
        {
        public:
            DelayEventFinishQuest(Creature* creature, ObjectGuid playerGUID, ObjectGuid horseGuid) : m_creature(creature), m_playerGUID(playerGUID), m_horseGuid(horseGuid) {}

        private:
            bool Execute(uint64 /*time*/, uint32 /*diff*/)
            {
                Player* player = ObjectAccessor::GetPlayer(*m_creature, m_playerGUID);
                Creature* horse = ObjectAccessor::GetCreature(*m_creature, m_horseGuid);

                if (!player || !horse)
                    return true;

                player->GroupEventHappens(12687, m_creature);
                player->RemoveAurasDueToSpell(SPELL_EFFECT_OVERTAKE);
                player->RemoveAurasDueToSpell(SPELL_REALM_OF_SHADOWS);
                player->ExitVehicle();

                horse->HandleEmoteCommand(EMOTE_ONESHOT_MOUNT_SPECIAL);
                horse->DespawnOrUnsummon(1000);

                return true;
            }

            Creature* m_creature;
            ObjectGuid m_playerGUID;
            ObjectGuid m_horseGuid;
        };
    };

};

/*######
## npc_ros_dark_rider
######*/

class npc_ros_dark_rider : public CreatureScript
{
public:
    npc_ros_dark_rider() : CreatureScript("npc_ros_dark_rider") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), plagueStrikeTimer(5000) {}

        enum
        {
            ENTRY_DEATHCHARGER          = 28782,
            DISPLAYID_DEATHCHARGER      = 25678,

            SPELL_PLAGUE_STRIKE         = 50688
        };

        void Reset() override
        {
            me->Mount(DISPLAYID_DEATHCHARGER);
        }

        void JustDied(Unit* killer) override
        {
            me->Dismount();
            me->SummonCreature(ENTRY_DEATHCHARGER, me->GetPosition());
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (plagueStrikeTimer <= diff)
            {
                DoCastVictim(SPELL_PLAGUE_STRIKE);
                plagueStrikeTimer = urand(5000, 8000);
            }
            else
                plagueStrikeTimer -= diff;

            DoMeleeAttackIfReady();
        }

        uint32 plagueStrikeTimer;
    };
};

class npc_acherus_deathcharger : public CreatureScript
{
public:
    npc_acherus_deathcharger() : CreatureScript("npc_acherus_deathcharger") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), respawnTimer(60000) { }

        uint32 respawnTimer;

        void PassengerBoarded(Unit* who, int8 /*seatId*/, bool apply) override
        {
            if (apply)
                respawnTimer = 0;
            else
            {
                me->SetHomePosition(me->GetPosition());
                EnterEvadeMode();
                respawnTimer = 60000;
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (respawnTimer)
            {
                if (respawnTimer <= diff)
                {
                    me->DisappearAndDie();
                    respawnTimer = 0;
                }
                else
                    respawnTimer -= diff;
            }
        }
    };
};

enum Creatures_SG
{
    NPC_GHOULS          = 28845,
    NPC_GHOSTS          = 28846,
};

class npc_dkc1_gothik : public CreatureScript
{
public:
    npc_dkc1_gothik() : CreatureScript("npc_dkc1_gothik") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_dkc1_gothikAI(creature);
    }

    struct npc_dkc1_gothikAI : public ScriptedAI
    {
        npc_dkc1_gothikAI(Creature* creature) : ScriptedAI(creature) { }

        void MoveInLineOfSight(Unit* who) override
        {
            ScriptedAI::MoveInLineOfSight(who);

            if (who->GetEntry() == NPC_GHOULS && me->IsWithinDistInMap(who, 10.0f))
                if (Unit* owner = who->GetOwner())
                    if (Player* player = owner->ToPlayer())
                    {
                        Creature* creature = who->ToCreature();
                        if (player->GetQuestStatus(12698) == QUEST_STATUS_INCOMPLETE)
                        {
                            if (!creature->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_UNK_15))
                            {
                                creature->CastSpell(owner, 52517, true);
                                creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_UNK_15);
                                creature->DespawnOrUnsummon(5000);
                            }
                        }
                    }
        }
    };
};

class npc_scarlet_ghoul : public CreatureScript
{
public:
    npc_scarlet_ghoul() : CreatureScript("npc_scarlet_ghoul") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_scarlet_ghoulAI(creature);
    }

    struct npc_scarlet_ghoulAI : public ScriptedAI
    {
        npc_scarlet_ghoulAI(Creature* creature) : ScriptedAI(creature) { }

        void InitializeAI() override
        {
            Talk(0);
            me->SetReactState(REACT_DEFENSIVE);
            me->SetBaseWeaponDamage(BASE_ATTACK, MINDAMAGE, float(41.25));
            me->SetBaseWeaponDamage(BASE_ATTACK, MAXDAMAGE, float(68.75));
        }

        void AssistMinions(Unit* owner)
        {
            std::list<Creature*> minions;
            owner->GetAllMinionsByEntry(minions, NPC_GHOULS);

            if (minions.empty())
                return;

            for (auto& minion : minions)
                if (minion->IsInCombat() && minion->getAttackerForHelper())
                    AttackStart(minion->getAttackerForHelper());
        }

        void UpdateAI(uint32 /*diff*/) override
        {
            if (!me->IsInCombat())
                if (Unit* owner = me->GetOwner())
                {
                    Player* playerOwner = owner->ToPlayer();

                    if (playerOwner && playerOwner->IsInCombat())
                    {
                        if (playerOwner->getAttackerForHelper() && playerOwner->getAttackerForHelper()->GetEntry() == NPC_GHOSTS)
                            AttackStart(playerOwner->getAttackerForHelper());
                        else
                            AssistMinions(owner);
                    }
                }

            if (!UpdateVictim())
                return;

            if (me->GetVictim() && me->GetVictim()->GetEntry() != NPC_GHOSTS)
                return;

            DoMeleeAttackIfReady();
        }
    };
};

class go_gift_of_the_harvester : public GameObjectScript
{
public:
    go_gift_of_the_harvester() : GameObjectScript("go_gift_of_the_harvester") { }

    struct gameobject_script_impl : public GameObjectAI
    {
        gameobject_script_impl(GameObject* go) : GameObjectAI(go), timer(2000) { }

        uint32 timer;

        void UpdateAI(uint32 diff) override
        {
            if (timer)
            {
                if (timer <= diff)
                {
                    go->SendCustomAnim(0);
                    timer = 0;
                }
                else
                    timer -= diff;
            }
        }
    };

    GameObjectAI* GetAI(GameObject* go) const override
    {
        return new gameobject_script_impl(go);
    }
};

/*####
## npc_scarlet_miner_cart
####*/

enum ScarletMinerCart
{
    SPELL_CART_CHECK        = 54173,
    SPELL_SUMMON_CART       = 52463,
    SPELL_SUMMON_MINER      = 52464,
    SPELL_CART_DRAG         = 52465,

    NPC_MINER               = 28841
};

class npc_scarlet_miner_cart : public CreatureScript
{
    public:
        npc_scarlet_miner_cart() : CreatureScript("npc_scarlet_miner_cart") { }

        struct npc_scarlet_miner_cartAI : public PassiveAI
        {
            npc_scarlet_miner_cartAI(Creature* creature) : PassiveAI(creature)
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                me->SetDisplayId(me->GetCreatureTemplate()->Modelid1); // Modelid2 is a horse.
            }

            void JustSummoned(Creature* summon) override
            {
                if (summon->GetEntry() == NPC_MINER)
                {
                    minerGUID = summon->GetGUID();
                    summon->AI()->SetGUID(playerGUID);
                }
            }

            void SummonedCreatureDespawn(Creature* summon) override
            {
                if (summon->GetEntry() == NPC_MINER)
                    minerGUID.Clear();
            }

            void DoAction(int32 /*param*/) override
            {
                if (Creature* miner = ObjectAccessor::GetCreature(*me, minerGUID))
                {
                    me->SetWalk(false);
                    me->GetMotionMaster()->MoveFollow(miner, 1.0f, 0.0f);
                }
            }

            void PassengerBoarded(Unit* who, int8 /*seatId*/, bool apply) override
            {
                if (apply)
                {
                    playerGUID = who->GetGUID();
                    me->CastSpell((Unit*)NULL, SPELL_SUMMON_MINER, true);
                }
                else
                {
                    playerGUID.Clear();
                    me->DespawnOrUnsummon(10000);
                }
            }

        private:
            ObjectGuid minerGUID;
            ObjectGuid playerGUID;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_scarlet_miner_cartAI(creature);
        }
};

/*####
## npc_scarlet_miner
####*/

enum Says_SM
{
    SAY_SCARLET_MINER_0         = 0,
    SAY_SCARLET_MINER_1         = 1
};

class npc_scarlet_miner : public CreatureScript
{
    public:
        npc_scarlet_miner() : CreatureScript("npc_scarlet_miner") { }

        struct npc_scarlet_minerAI : public npc_escortAI
        {
            npc_scarlet_minerAI(Creature* creature) : npc_escortAI(creature)
            {
                Initialize();
                me->SetReactState(REACT_PASSIVE);
            }

            void Initialize()
            {
                carGUID.Clear();
                IntroTimer = 0;
                IntroPhase = 0;
            }

            uint32 IntroTimer;
            uint32 IntroPhase;
            ObjectGuid carGUID;
            ObjectGuid playerGUID;

            void Reset() override
            {
                Initialize();
            }

            void IsSummonedBy(Unit* summoner) override
            {
                carGUID = summoner->GetGUID();
            }

            void InitWaypoint()
            {
                AddWaypoint(1, 2389.031067f, -5902.749817f, 109.014534f, 5000);
                AddWaypoint(2, 2341.812012f, -5900.484863f, 102.61974f);
                AddWaypoint(3, 2306.561279f, -5901.738281f, 91.792419f);
                AddWaypoint(4, 2300.098389f, -5912.618652f, 86.014885f);
                AddWaypoint(5, 2294.142090f, -5927.274414f, 75.316849f);
                AddWaypoint(6, 2286.984375f, -5944.955566f, 63.714966f);
                AddWaypoint(7, 2280.001709f, -5961.186035f, 54.228283f);
                AddWaypoint(8, 2259.389648f, -5974.197754f, 42.359348f);
                AddWaypoint(9, 2242.882812f, -5984.642578f, 32.827850f);
                AddWaypoint(10, 2217.265625f, -6028.959473f, 7.675705f);
                AddWaypoint(11, 2202.595947f, -6061.325684f, 5.882018f);
                AddWaypoint(12, 2188.974609f, -6080.866699f, 3.370027f);

                if (urand(0, 1))
                {
                    AddWaypoint(13, 2176.483887f, -6110.407227f, 1.855181f);
                    AddWaypoint(14, 2172.516602f, -6146.752441f, 1.074235f);
                    AddWaypoint(15, 2138.918457f, -6158.920898f, 1.342926f);
                    AddWaypoint(16, 2129.866699f, -6174.107910f, 4.380779f);
                    AddWaypoint(17, 2117.709473f, -6193.830078f, 13.35420f, 10000);
                }
                else
                {
                    AddWaypoint(13, 2184.190186f, -6166.447266f, 0.968877f);
                    AddWaypoint(14, 2234.265625f, -6163.741211f, 0.916021f);
                    AddWaypoint(15, 2268.071777f, -6158.750977f, 1.822252f);
                    AddWaypoint(16, 2270.028320f, -6176.505859f, 6.340538f);
                    AddWaypoint(17, 2271.739014f, -6195.401855f, 13.35420f, 10000);
                }
            }

            void SetGUID(ObjectGuid guid, int32 /*id = 0*/) override
            {
                InitWaypoint();
                Start(false, false, guid);
                SetDespawnAtFar(false);
                playerGUID = guid;
            }

            void WaypointReached(uint32 waypointId) override
            {
                switch (waypointId)
                {
                    case 1:
                        if (Unit* car = ObjectAccessor::GetCreature(*me, carGUID))
                            me->SetFacingToObject(car);

                        Talk(SAY_SCARLET_MINER_0);
                        SetRun(true);
                        IntroTimer = 4000;
                        IntroPhase = 1;
                        break;
                    case 17:
                        if (Unit* car = ObjectAccessor::GetCreature(*me, carGUID))
                        {
                            me->SetFacingToObject(car);
                            car->RemoveAura(SPELL_CART_DRAG);
                        }

                        if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                            player->ExitVehicle();

                        Talk(SAY_SCARLET_MINER_1);
                        me->DespawnOrUnsummon(5000);
                        break;
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (IntroPhase)
                {
                    if (IntroTimer <= diff)
                    {
                        if (IntroPhase == 1)
                        {
                            if (Creature* car = ObjectAccessor::GetCreature(*me, carGUID))
                                DoCast(car, SPELL_CART_DRAG);

                            IntroTimer = 800;
                            IntroPhase = 2;
                        }
                        else
                        {
                            if (Creature* car = ObjectAccessor::GetCreature(*me, carGUID))
                                car->AI()->DoAction(0);

                            IntroPhase = 0;
                        }
                    }
                    else
                        IntroTimer -= diff;
                }

                npc_escortAI::UpdateAI(diff);
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_scarlet_minerAI(creature);
        }
};

class npc_rain_of_darkness_dummy : public CreatureScript
{
public:
    npc_rain_of_darkness_dummy() : CreatureScript("npc_rain_of_darkness_dummy") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), timer(5000) { }

        enum Dummy
        {
            ENTRY_CITIZEN_1             = 28576,
            ENTRY_CITIZEN_2             = 28577,

            SPELL_RAIN_OF_DARKNESS      = 52149
        };

        uint32 timer;

        class ScarletCiviliansInRange
        {
        public:
            ScarletCiviliansInRange(const WorldObject* object) : m_pObject(object) { }

            bool operator() (Unit* unit)
            {
                uint32 entry = unit->GetEntry();

                if (entry != ENTRY_CITIZEN_1 && entry != ENTRY_CITIZEN_2)
                    return false;

                if (!m_pObject->IsWithinDist(unit, 60.0f))
                    return false;

                if (unit->HasAura(SPELL_RAIN_OF_DARKNESS))
                    return false;

                return true;
            }

        private:
            const WorldObject* m_pObject;
        };

        Creature* RandomScarletCivilian()
        {
            std::list<Creature*> creatures;

            CellCoord pair(Trinity::ComputeCellCoord(me->GetPositionX(), me->GetPositionY()));
            Cell cell(pair);
            cell.SetNoCreate();

            ScarletCiviliansInRange creature_check(me);
            Trinity::CreatureListSearcher<ScarletCiviliansInRange> creature_searcher(me, creatures, creature_check);

            Trinity::VisitCell(cell, pair, Trinity::makeGridVisitor(creature_searcher), *(me->GetMap()), *me, 60.0f);

            if (!creatures.empty())
                return Trinity::Containers::SelectRandomContainerElement(creatures);

            return nullptr;
        }

        void UpdateAI(uint32 diff) override
        {
            if (timer <= diff)
            {
                DoCast(RandomScarletCivilian(), SPELL_RAIN_OF_DARKNESS, true);
                timer = 10000;
            }
            else
                timer -= diff;
        }
    };
};

class npc_scarlet_peasant : public CreatureScript
{
public:
    npc_scarlet_peasant() : CreatureScript("npc_scarlet_peasant") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void EnterCombat(Unit* who) override
        {
            me->GetMotionMaster()->Clear();
            me->SetFacingToObject(who);
            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_COWER);
            Talk(0, who);
        }

        void MoveInLineOfSight(Unit* /*who*/) override { }

        void UpdateAI(uint32 diff) override { }
    };
};

class npc_havenshire_lich_king : public CreatureScript
{
public:
    npc_havenshire_lich_king() : CreatureScript("npc_havenshire_lich_king") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), whisperTimer(20000) { }

        uint32 whisperTimer;

        void UpdateAI(uint32 diff) override
        {
            if (whisperTimer <= diff)
            {
                std::list<Player*> players;
                Trinity::AnyPlayerInObjectRangeCheck check(me, 120.0f);
                Trinity::PlayerListSearcher<Trinity::AnyPlayerInObjectRangeCheck> searcher(me, players, check);
                Trinity::VisitNearbyWorldObjects(me, 120.0f, searcher);

                if (!players.empty())
                    for (auto& player : players)
                        Talk(0, player);

                whisperTimer = 60000;
            }
            else
                whisperTimer -= diff;
        }
    };
};

class npc_scarlet_cannon : public CreatureScript
{
public:
    npc_scarlet_cannon() : CreatureScript("npc_scarlet_cannon") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void InitializeAI() override
        {
            me->SetControlled(true, UNIT_STATE_ROOT);
        }
    };
};

class spell_death_knight_initiate_visual : public SpellScriptLoader
{
public:
    spell_death_knight_initiate_visual() : SpellScriptLoader("spell_death_knight_initiate_visual") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        // Changes the model ID from unequipped to equipped
        void HandleScript(SpellEffIndex /*effIndex*/)
        {
            if (Creature* caster = GetCreatureCaster())
            {
                caster->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 0, 38707);

                switch (caster->GetNativeDisplayId())
                {
                    case 25357: // Draenei Male
                        caster->SetDisplayId(25420);
                        break;
                    case 25363: // Draenei Female
                        caster->SetDisplayId(25406);
                        break;
                    case 25358: // Night Elf Male
                        caster->SetDisplayId(25418);
                        break;
                    case 25360: // Night Elf Female
                        caster->SetDisplayId(25410);
                        break;
                    case 25373: // Blood Elf Male
                        caster->SetDisplayId(25422);
                        break;
                    case 25369: // Blood Elf Female
                        caster->SetDisplayId(25432);
                        break;
                    case 25364: // Orc Male
                        caster->SetDisplayId(25424);
                        break;
                    case 25368: // Orc Female
                        caster->SetDisplayId(25436);
                        break;
                    case 25354: // Human Male
                        caster->SetDisplayId(25375);
                        break;
                    case 25355: // Human Female
                        caster->SetDisplayId(25404);
                        break;
                    case 25366: // Tauren Male
                        caster->SetDisplayId(25430);
                        break;
                    case 25371: // Tauren Female
                        caster->SetDisplayId(25440);
                        break;
                    case 25365: // Troll Male
                        caster->SetDisplayId(25428);
                        break;
                    case 25370: // Troll Female
                        caster->SetDisplayId(25434);
                        break;
                    case 25356: // Dwarf Male
                        caster->SetDisplayId(25414);
                        break;
                    case 25361: // Dwarf Female
                        caster->SetDisplayId(25406);
                        break;
                    case 25359: // Gnome Male
                        caster->SetDisplayId(25416);
                        break;
                    case 25362: // Gnome Female
                        caster->SetDisplayId(25408);
                        break;
                    case 25367: // Forsaken Male
                        caster->SetDisplayId(25426);
                        break;
                    case 25372: // Forsaken Female
                        caster->SetDisplayId(25438);
                        break;
                }
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

class spell_skeletal_gryphon_escape : public SpellScriptLoader
{
public:
    spell_skeletal_gryphon_escape() : SpellScriptLoader("spell_skeletal_gryphon_escape") { }

private:
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleEffect(SpellEffIndex effIndex)
        {
            PreventHitDefaultEffect(effIndex);

            if (Player* caster = GetPlayerCaster())
            {
                caster->ExitVehicle();

                if (Creature* gryphon = caster->SummonCreature(28864, caster->GetPosition()))
                    caster->EnterVehicle(gryphon, 0);
            }
        }

        void Register() override
        {
            OnEffectHit += SpellEffectFn(spell_script_impl::HandleEffect, EFFECT_0, SPELL_EFFECT_SUMMON);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

class spell_rain_of_darkness : public SpellScriptLoader
{
public:
    spell_rain_of_darkness() : SpellScriptLoader("spell_rain_of_darkness") { }

private:
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleEffect(SpellEffIndex effIndex)
        {
            if (Unit* target = GetHitUnit())
                if (target->HealthAbovePct(50))
                target->DealDamage(target, urand(30, 70) * target->GetMaxHealth());
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleEffect, EFFECT_2, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

void AddSC_the_scarlet_enclave_c1()
{
    new npc_unworthy_initiate();
    new npc_unworthy_initiate_anchor();
    new npc_eye_of_acherus();
    new npc_high_abbot_landgren();
    new npc_highlord_darion_mograine_acherus();
    new npc_death_knight_initiate();
    new npc_salanar_the_horseman();
    new npc_dark_rider_of_acherus();
    new npc_ros_dark_rider();
    new npc_acherus_deathcharger();
    new npc_dkc1_gothik();
    new npc_scarlet_ghoul();
    new npc_scarlet_miner();
    new npc_scarlet_miner_cart();
    new npc_rain_of_darkness_dummy();
    new npc_scarlet_peasant();
    new npc_havenshire_lich_king();
    new npc_scarlet_cannon();
    new go_acherus_soul_prison();
    new go_gift_of_the_harvester();
    new spell_death_knight_initiate_visual();
    new spell_skeletal_gryphon_escape();
    new spell_rain_of_darkness();
}
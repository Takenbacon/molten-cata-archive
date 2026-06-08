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
#include "Vehicle.h"
#include "MoveSplineInit.h"

/////////////////////
///npc_injured_goblin
/////////////////////

enum InjuredGoblinMiner
{
    QUEST_BITTER_DEPARTURE     = 12832,
    SAY_QUEST_ACCEPT           = 0,
    SAY_END_WP_REACHED         = 1,
    GOSSIP_ID                  = 9859,
    GOSSIP_OPTION_ID           = 0
};

class npc_injured_goblin : public CreatureScript
{
public:
    npc_injured_goblin() : CreatureScript("npc_injured_goblin") { }

    struct npc_injured_goblinAI : public npc_escortAI
    {
        npc_injured_goblinAI(Creature* creature) : npc_escortAI(creature) { }

        void WaypointReached(uint32 waypointId) override
        {
            Player* player = GetPlayerForEscort();
            if (!player)
                return;

            switch (waypointId)
            {
                case 26:
                    Talk(SAY_END_WP_REACHED, player);
                    break;
                case 27:
                    player->GroupEventHappens(QUEST_BITTER_DEPARTURE, me);
                    break;
            }
        }

        void EnterCombat(Unit* /*who*/) override { }

        void Reset() override { }

        void JustDied(Unit* /*killer*/) override
        {
            Player* player = GetPlayerForEscort();
            if (HasEscortState(STATE_ESCORT_ESCORTING) && player)
                player->FailQuest(QUEST_BITTER_DEPARTURE);
        }

       void UpdateAI(uint32 uiDiff) override
        {
            npc_escortAI::UpdateAI(uiDiff);
            if (!UpdateVictim())
                return;
            DoMeleeAttackIfReady();
        }

        void sGossipSelect(Player* player, uint32 sender, uint32 action) override
        {
            if (sender == GOSSIP_ID && action == GOSSIP_OPTION_ID)
            {
                player->CLOSE_GOSSIP_MENU();
                me->setFaction(113);
                npc_escortAI::Start(true, true, player->GetGUID());
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_injured_goblinAI(creature);
    }

    bool OnQuestAccept(Player* /*player*/, Creature* creature, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_BITTER_DEPARTURE)
            creature->AI()->Talk(SAY_QUEST_ACCEPT);

        return false;
    }
};

/*######
## npc_roxi_ramrocket
######*/

enum RoxiRamrocket
{
    SPELL_MECHANO_HOG               = 60866,
    SPELL_MEKGINEERS_CHOPPER        = 60867
};

class npc_roxi_ramrocket : public CreatureScript
{
public:
    npc_roxi_ramrocket() : CreatureScript("npc_roxi_ramrocket") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        //Quest Menu
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        //Trainer Menu
        if ( creature->IsTrainer() )
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TRAINER, GOSSIP_TEXT_TRAIN, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_TRAIN);

        //Vendor Menu
        if ( creature->IsVendor() )
            if (player->HasSpell(SPELL_MECHANO_HOG) || player->HasSpell(SPELL_MEKGINEERS_CHOPPER))
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_VENDOR, GOSSIP_TEXT_BROWSE_GOODS, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_TRADE);

        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        switch (action)
        {
        case GOSSIP_ACTION_TRAIN:
            player->GetSession()->SendTrainerList(creature->GetGUID());
            break;
        case GOSSIP_ACTION_TRADE:
            player->GetSession()->SendListInventory(creature->GetGUID());
            break;
        }
        return true;
    }
};

/*######
## npc_brunnhildar_prisoner
######*/

enum BrunnhildarPrisoner
{
    SPELL_ICE_PRISON           = 54894,
    SPELL_ICE_LANCE            = 55046,
    SPELL_FREE_PRISONER        = 55048,
    SPELL_RIDE_DRAKE           = 55074,
    SPELL_SHARD_IMPACT         = 55047
};

class npc_brunnhildar_prisoner : public CreatureScript
{
public:
    npc_brunnhildar_prisoner() : CreatureScript("npc_brunnhildar_prisoner") { }

    struct npc_brunnhildar_prisonerAI : public ScriptedAI
    {
        npc_brunnhildar_prisonerAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
        }

        void Initialize()
        {
            freed = false;
        }

        bool freed;

        void Reset() override
        {
            Initialize();
            me->CastSpell(me, SPELL_ICE_PRISON, true);
        }

        void JustRespawned() override
        {
            Reset();
        }

        void UpdateAI(uint32 /*diff*/) override
        {
            if (!freed)
                return;

            if (!me->GetVehicle())
            {
                me->NearTeleportTo(me->GetHomePosition());
                me->DespawnOrUnsummon(1000);
                freed = false;
            }
        }

        void SpellHit(Unit* caster, const SpellInfo* spell) override
        {
            if (spell->Id != SPELL_ICE_LANCE)
                return;

            if (caster->GetVehicleKit()->GetAvailableSeatCount() != 0)
            {
                me->CastSpell(me, SPELL_FREE_PRISONER, true);
                me->CastSpell(caster, SPELL_RIDE_DRAKE, true);
                me->CastSpell(me, SPELL_SHARD_IMPACT, true);
                freed = true;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_brunnhildar_prisonerAI(creature);
    }
};

/*######
## npc_freed_protodrake
######*/

enum FreedProtoDrake
{
    NPC_DRAKE                           = 29709,

    AREA_VALLEY_OF_ANCIENT_WINTERS      = 4437,

    TEXT_EMOTE                          = 0,

    SPELL_KILL_CREDIT_PRISONER          = 55144,
    SPELL_SUMMON_LIBERATED              = 55073,
    SPELL_KILL_CREDIT_DRAKE             = 55143,

    EVENT_CHECK_AREA                    = 1,
    EVENT_REACHED_HOME                  = 2,
};

class npc_freed_protodrake : public CreatureScript
{
public:
    npc_freed_protodrake() : CreatureScript("npc_freed_protodrake") { }

    struct npc_freed_protodrakeAI : public VehicleAI
    {
        npc_freed_protodrakeAI(Creature* creature) : VehicleAI(creature) { }

        EventMap events;

        void Reset() override
        {
            events.ScheduleEvent(EVENT_CHECK_AREA, 5000);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            switch (events.ExecuteEvent())
            {
                case EVENT_CHECK_AREA:
                    if (me->GetAreaId() == AREA_VALLEY_OF_ANCIENT_WINTERS)
                    {
                        if (Vehicle* vehicle = me->GetVehicleKit())
                            if (Unit* passenger = vehicle->GetPassenger(0))
                            {
                                Talk(TEXT_EMOTE, passenger);
                                me->GetMotionMaster()->MoveSplinePath(1, false, true);
                                events.ScheduleEvent(EVENT_REACHED_HOME, me->GetSplineDuration() + 2000);
                            }
                    }
                    else
                        events.ScheduleEvent(EVENT_CHECK_AREA, 5000);
                    break;
                case EVENT_REACHED_HOME:
                    if (Vehicle* vehicle = me->GetVehicleKit())
                        if (Unit* player = vehicle->GetPassenger(0))
                            if (player->GetTypeId() == TYPEID_PLAYER)
                            {
                                // for each prisoner on drake, give credit
                                for (uint8 i = 1; i < 4; ++i)
                                    if (Unit* prisoner = vehicle->GetPassenger(i))
                                    {
                                        if (prisoner->GetTypeId() != TYPEID_UNIT)
                                            return;

                                        prisoner->CastSpell(player, SPELL_KILL_CREDIT_PRISONER, true);
                                        prisoner->CastSpell(prisoner, SPELL_SUMMON_LIBERATED, true);
                                        prisoner->ExitVehicle();
                                    }

                                me->CastSpell(me, SPELL_KILL_CREDIT_DRAKE, true);
                                player->ExitVehicle();
                            }
                    break;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_freed_protodrakeAI(creature);
    }
};

class npc_icefang : public CreatureScript
{
public:
    npc_icefang() : CreatureScript("npc_icefang") { }

    struct npc_icefangAI : public npc_escortAI
    {
        npc_icefangAI(Creature* creature) : npc_escortAI(creature) { }

        void AttackStart(Unit* /*who*/) override { }
        void EnterCombat(Unit* /*who*/) override { }
        void EnterEvadeMode() override { }

        void PassengerBoarded(Unit* who, int8 /*seatId*/, bool apply) override
        {
            if (who->GetTypeId() == TYPEID_PLAYER)
            {
                if (apply)
                    Start(false, true, who->GetGUID());
            }
        }

        void WaypointReached(uint32 /*waypointId*/) override { }
        void JustDied(Unit* /*killer*/) override { }
        void OnCharmed(bool /*apply*/) override { }

        void UpdateAI(uint32 diff) override
        {
            npc_escortAI::UpdateAI(diff);

            if (!UpdateVictim())
                return;
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_icefangAI(creature);
    }
};

/*######
## Quest: The Drakkensryd (12886)
######*/

Position const centerPos = { 7432.099609f, -533.930176f, 1896.850098f, 0.0f };

class npc_hyldsmeet_protodrake_static : public CreatureScript
{
public:
    npc_hyldsmeet_protodrake_static() : CreatureScript("npc_hyldsmeet_protodrake_static") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature)
        {
            respawnTimer = 0;
        }

        void InitializeAI() override
        {
            me->setActive(true);
            StartMovement();
            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
        }

        void StartMovement()
        {
            float angle = centerPos.GetAngle(me);
            float dist = me->GetExactDist2d(&centerPos) + 10.0f;
            float x, y, z;
            float Z = me->GetPositionZ();

            for (int i = 0; i < 36; ++i)
            {
                centerPos.GetPosition(x, y, z);
                angle +=  10.0f * (float)M_PI / 180.0f;
                angle = centerPos.NormalizeOrientation(angle);

                x += dist * cos(angle);
                y += dist * sin(angle);
                z = Z + frand(0.0f, 40.0f);
                vPos.push_back(G3D::Vector3(x, y, z));
            }

            Movement::MoveSplineInit init(me);
            init.Path() = vPos;
            init.SetSmooth();
            init.SetCyclic();
            init.SetWalk(false);
            init.SetFly();
            init.SetVelocity(frand(1.0f, 2.0f));
            init.Launch();
        }

        void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
        {
            summon->setActive(false);
            respawnTimer = 20000;
        }

        void PassengerBoarded(Unit* who, int8 seatId, bool apply) override
        {
            if (who->GetTypeId() == TYPEID_PLAYER)
            {
                if (apply)
                {
                    if (Unit* passenger = me->GetVehicleKit()->GetPassenger(1))
                        if (Creature* rider = passenger->ToCreature())
                            rider->AI()->AttackStart(who);

                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                }
                else
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            }

            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
        }

        void JustSummoned(Creature* summon) override
        {
            summon->setActive(true);
        }

        void UpdateAI(uint32 diff)
        {
            if (respawnTimer)
            {
                if (respawnTimer <= diff)
                {
                    me->GetVehicleKit()->InstallAllAccessories(false);
                    respawnTimer = 0;
                }
                else
                    respawnTimer -= diff;
            }
        }

    private:
        std::vector<G3D::Vector3> vPos;
        uint32 respawnTimer;
    };

    CreatureAI * GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_hyldsmeet_protodrake : public CreatureScript
{
public:
    npc_hyldsmeet_protodrake() : CreatureScript("npc_hyldsmeet_protodrake") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* pCreature) : ScriptedAI(pCreature) { }

        void Reset()
        {
            cycleTimer = 0;
            moveTimer = 0;
        }

        void PassengerBoarded(Unit* pWho, int8 /*seatId*/, bool apply) override
        {
            if (pWho && apply)
                moveTimer = 2000;
        }

        void UpdateAI(uint32 diff)
        {
            if (cycleTimer)
            {
                if (cycleTimer <= diff)
                {
                    me->GetMotionMaster()->MoveSplinePath(2, true, true, 32.0f, true);
                    cycleTimer = 0;
                }
                else cycleTimer -= diff;
            }

            if (moveTimer)
            {
                if (moveTimer <= diff)
                {
                    moveTimer = 0;
                    me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                    me->GetMotionMaster()->MoveSplinePath(1, true, false, 32.0f);
                    cycleTimer = me->GetSplineDuration();
                }
                else
                    moveTimer -= diff;
            }
        }

    private:
        uint32 cycleTimer;
        uint32 moveTimer;
    };

    CreatureAI* GetAI(Creature* pCreature) const
    {
        return new creature_script_impl(pCreature);
    }
};

class npc_hyldsmeet_drakerider : public CreatureScript
{
public:
    npc_hyldsmeet_drakerider() : CreatureScript("npc_hyldsmeet_drakerider") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), mortalStrikeTimer(urand(2000, 5000)) 
        {
            me->SetReactState(REACT_PASSIVE);
            SetImmuneToPullPushEffects(true);
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/, uint32* /*logDamage*/) override
        {
            if (attacker->GetVehicle() != me->GetVehicle())
                damage = 0;
        }

        void EnterEvadeMode() override
        {
            me->SetHealth(me->GetMaxHealth());
            me->DeleteThreatList();
            me->CombatStop(true);
            me->SetLootRecipient(NULL);
            me->ResetPlayerDamageReq();
            me->RemoveAllAurasExceptType(SPELL_AURA_CONTROL_VEHICLE);

            if (Unit* veh = me->GetVehicleBase())
            {
                Movement::MoveSplineInit init(me);
                init.MoveTo(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), false);
                init.SetFacing(veh->GetOrientation());
                init.Launch();
            }
        }

        bool UpdateVictim()
        {
            if (!me->IsInCombat())
                return false;

            auto const& threatlist = me->getThreatManager().getThreatList();

            for (auto i = threatlist.begin(); i != threatlist.end(); ++i)
            {
                if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                {
                    if (target->GetVehicle() == me->GetVehicle())
                    {
                        AttackStart(target);
                        return true;
                    }
                }
            }

            EnterEvadeMode();
            return false;
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (mortalStrikeTimer <= diff)
            {
                DoCastVictim(32736);
                mortalStrikeTimer = urand(5000, 9000);
            }
            else
                mortalStrikeTimer -= diff;

            DoMeleeAttackIfReady();
        }

    private:
        uint32 mortalStrikeTimer;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_column_ornament : public CreatureScript
{
public:
    npc_column_ornament() : CreatureScript("npc_column_ornament") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void PassengerBoarded(Unit* who, int8 /*seatId*/, bool apply) override
        {
            if (!apply || who->GetTypeId() != TYPEID_PLAYER)
                return;

            float x, y, z;
            me->GetContactPoint(who, x, y, z, 6.5f);
            ejectPos = { x, y, 1895.17f, 0.0f };
            who->ExitVehicle(&ejectPos);
        }

        Position ejectPos;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

/*#####
# npc_brann_bronzebeard for Quest 13285 "Forging the Keystone"
#####*/

enum BrannBronzebeard
{
    NPC_BRANN_BRONZEBEARD = 31810,
    NPC_A_DISTANT_VOICE   = 31814,
    OBJECT_TOL_SIGNAL_1   = 193590,
    OBJECT_TOL_SIGNAL_2   = 193591,
    OBJECT_TOL_SIGNAL_3   = 193592,
    OBJECT_TOL_SIGNAL_4   = 193593,
    OBJECT_TOL_SIGNAL_5   = 193594,
    SPELL_RESURRECTION    = 58854,
    SAY_BRANN_1           = 0,
    SAY_BRANN_2           = 1,
    SAY_BRANN_3           = 2,
    SAY_VOICE_1           = 0,
    SAY_VOICE_2           = 1,
    SAY_VOICE_3           = 2,
    SAY_VOICE_4           = 3,
    SAY_VOICE_5           = 4,

    EVENT_SCRIPT_1        = 3,
    EVENT_SCRIPT_2        = 4,
    EVENT_SCRIPT_3        = 5,
    EVENT_SCRIPT_4        = 6,
    EVENT_SCRIPT_5        = 7,
    EVENT_SCRIPT_6        = 8,
    EVENT_SCRIPT_7        = 9,
    EVENT_SCRIPT_8        = 10,
    EVENT_SCRIPT_9        = 11,
    EVENT_SCRIPT_10       = 12,
    EVENT_SCRIPT_11       = 13,
    EVENT_SCRIPT_12       = 14,
    EVENT_SCRIPT_13       = 15
};

class npc_brann_bronzebeard_keystone : public CreatureScript
{
public:
    npc_brann_bronzebeard_keystone() : CreatureScript("npc_brann_bronzebeard_keystone") { }

    struct npc_brann_bronzebeard_keystoneAI : public ScriptedAI
    {
        npc_brann_bronzebeard_keystoneAI(Creature* creature) : ScriptedAI(creature)
        {
            objectCounter = 0;
        }

        void Reset() override
        {
            for (ObjectGuid& guid : objectGUID)
                guid.Clear();

            playerGUID.Clear();
            voiceGUID.Clear();
            objectCounter = 0;
        }

        void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
        {
            player->CLOSE_GOSSIP_MENU();
            playerGUID = player->GetGUID();
            events.ScheduleEvent(EVENT_SCRIPT_1, 100);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_SCRIPT_1:
                        if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                            Talk(SAY_BRANN_1, player);
                        me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                        if (Creature* voice = me->SummonCreature(NPC_A_DISTANT_VOICE, 7863.43f, -1396.585f, 1538.076f, 2.949606f, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 49000))
                            voiceGUID = voice->GetGUID();
                        events.ScheduleEvent(EVENT_SCRIPT_2, 4000);
                        break;
                    case EVENT_SCRIPT_2:
                        me->SetWalk(true);
                        me->GetMotionMaster()->MovePoint(0, 7861.488f, -1396.376f, 1534.059f, false);
                        events.ScheduleEvent(EVENT_SCRIPT_3, 6000);
                        break;
                    case EVENT_SCRIPT_3:
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_WORK_MINING);
                        events.ScheduleEvent(EVENT_SCRIPT_4, 6000);
                        break;
                    case EVENT_SCRIPT_4:
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                        if (Creature* voice = ObjectAccessor::GetCreature(*me, voiceGUID))
                        {
                            voice->CastSpell(voice, SPELL_RESURRECTION);
                            if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                                voice->AI()->Talk(SAY_VOICE_1, player);
                        }
                        if (GameObject* go = me->SummonGameObject(OBJECT_TOL_SIGNAL_1, 7860.273f, -1383.622f, 1538.302f, -1.658062f, 0, 0,  -0.737277f, 0.6755905f, 0))
                            objectGUID[objectCounter++] = go->GetGUID();
                        events.ScheduleEvent(EVENT_SCRIPT_5, 6000);
                        break;
                    case EVENT_SCRIPT_5:
                        if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                            if (Creature* voice = ObjectAccessor::GetCreature(*me, voiceGUID))
                                voice->AI()->Talk(SAY_VOICE_2, player);
                        if (GameObject* go = me->SummonGameObject(OBJECT_TOL_SIGNAL_2, 7875.67f, -1387.266f, 1538.323f, -2.373644f, 0, 0,  -0.9271832f, 0.3746083f, 0))
                            objectGUID[objectCounter++] = go->GetGUID();
                        events.ScheduleEvent(EVENT_SCRIPT_6, 6000);
                        break;
                    case EVENT_SCRIPT_6:
                        if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                            if (Creature* voice = ObjectAccessor::GetCreature(*me, voiceGUID))
                                voice->AI()->Talk(SAY_VOICE_3, player);
                        if (GameObject* go = me->SummonGameObject(OBJECT_TOL_SIGNAL_3, 7879.212f, -1401.175f, 1538.279f, 2.967041f, 0, 0,  0.9961939f, 0.08716504f, 0))
                            objectGUID[objectCounter++] = go->GetGUID();
                        events.ScheduleEvent(EVENT_SCRIPT_7, 6000);
                        break;
                    case EVENT_SCRIPT_7:
                        if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                            if (Creature* voice = ObjectAccessor::GetCreature(*me, voiceGUID))
                                voice->AI()->Talk(SAY_VOICE_4, player);
                        if (GameObject* go = me->SummonGameObject(OBJECT_TOL_SIGNAL_4, 7868.944f, -1411.18f, 1538.213f, 2.111848f, 0, 0,  0.8703556f, 0.4924237f, 0))
                            objectGUID[objectCounter++] = go->GetGUID();
                        events.ScheduleEvent(EVENT_SCRIPT_8, 6000);
                        break;
                    case EVENT_SCRIPT_8:
                        if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                            if (Creature* voice = ObjectAccessor::GetCreature(*me, voiceGUID))
                                voice->AI()->Talk(SAY_VOICE_5, player);
                        if (GameObject* go = me->SummonGameObject(OBJECT_TOL_SIGNAL_5, 7855.11f, -1406.839f, 1538.42f, 1.151916f, 0, 0,  0.5446386f, 0.8386708f, 0))
                            objectGUID[objectCounter] = go->GetGUID();
                        events.ScheduleEvent(EVENT_SCRIPT_9, 6000);
                        break;
                    case EVENT_SCRIPT_9:
                        if (Creature* voice = ObjectAccessor::GetCreature(*me, voiceGUID))
                            voice->CastSpell(voice, SPELL_RESURRECTION);
                        events.ScheduleEvent(EVENT_SCRIPT_10, 6000);
                        break;
                    case EVENT_SCRIPT_10:
                        if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                        {
                            Talk(SAY_BRANN_2, player);
                            player->KilledMonsterCredit(me->GetEntry());
                        }
                        events.ScheduleEvent(EVENT_SCRIPT_11, 6000);
                        break;
                    case EVENT_SCRIPT_11:
                        me->SetFacingTo(2.932153f);
                        if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                            Talk(SAY_BRANN_3, player);

                        for (uint8 i = 0; i < 5; ++i)
                            if (GameObject* go = ObjectAccessor::GetGameObject(*me, objectGUID[i]))
                                go->Delete();

                        events.ScheduleEvent(EVENT_SCRIPT_12, 6000);
                        break;
                    case EVENT_SCRIPT_12:
                        me->GetMotionMaster()->Clear();
                        me->SetWalk(false);
                        me->GetMotionMaster()->MovePoint(0, 7799.908f, -1413.561f, 1534.829f, false);
                        events.ScheduleEvent(EVENT_SCRIPT_13, 10000);
                        break;
                    case EVENT_SCRIPT_13:
                        me->DisappearAndDie();
                        break;
                }
            }
        }

    private:
        EventMap events;
        ObjectGuid playerGUID;
        ObjectGuid objectGUID[5];
        ObjectGuid voiceGUID;
        uint8 objectCounter;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_brann_bronzebeard_keystoneAI(creature);
    }
};

class npc_wild_wyrm_qths : public CreatureScript
{
public:
    npc_wild_wyrm_qths() : CreatureScript("npc_wild_wyrm_qths") {}

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_wild_wyrm_qthsAI(creature);
    }

    enum
    {
        SPELL_SPEAR_OF_HODIR = 56671,
        SPELL_GRIP           = 56689,
        SPELL_CLAW_SWIPE     = 60689,

        EVENT_VEHICLE        = 1,
        EVENT_CLAW_SWIPE     = 2,

        QUEST_THS            = 13003,
        QUEST_THS_CREDIT     = 30415
    };

    struct npc_wild_wyrm_qthsAI : public VehicleAI
    {
        npc_wild_wyrm_qthsAI(Creature* creature) : VehicleAI(creature) { }

        void PassengerBoarded(Unit* who, int8 /*seatId*/, bool apply) override
        {
            if (apply)
            {
                events.ScheduleEvent(EVENT_CLAW_SWIPE, 7000);
                me->CastCustomSpell(SPELL_GRIP, SPELLVALUE_AURA_STACK, 50, me, true);
                me->GetMotionMaster()->MoveSplinePath(1, true, true, 15.0f, true, false);
            }
            else
            {
                who->CastSpell(who, VEHICLE_SPELL_PARACHUTE, true);
                who->GetMotionMaster()->MoveFall();
                EnterEvadeMode();
            }
        }

        void JustDied(Unit* killer)
        {
            if (Player* player = killer->ToPlayer())
                if (player->GetQuestStatus(QUEST_THS) == QUEST_STATUS_INCOMPLETE)
                    player->KilledMonsterCredit(QUEST_THS_CREDIT);
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/, uint32* /*logDamage*/) override
        {
            if (casterGUID.IsEmpty() || casterGUID != attacker->GetGUID())
                damage = 0;
        }

        void SpellHit(Unit* caster, const SpellInfo* spell) override
        {
            if (casterGUID.IsEmpty() && spell->Id == SPELL_SPEAR_OF_HODIR)
            {
                casterGUID = caster->GetGUID();
                me->StopMovingAndDisableMovementGenerators();
                float x, y, z;
                caster->GetContactPoint(me, x, y, z, 3.0f);
                z = me->GetMap()->GetWaterOrGroundLevel(x, y, z, (float*)0, false, 150.0f) + 13.0f;
                me->GetMotionMaster()->MoveSplinePoint(x, y, z, 15.0f, false, true, caster);
                events.ScheduleEvent(EVENT_VEHICLE, me->GetSplineDuration() + 1000);
            }
        }

        void EnterEvadeMode() override
        {
            events.Reset();
            casterGUID.Clear();
            VehicleAI::EnterEvadeMode();
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_VEHICLE:
                        {
                            auto const caster = ObjectAccessor::GetPlayer(*me, casterGUID);

                            if (caster && me->GetDistance(caster) < 30.f)
                                caster->EnterVehicle(me);
                            else
                                EnterEvadeMode();
                        }
                        break;
                    case EVENT_CLAW_SWIPE:
                        {
                            if (Vehicle* vehicle = me->GetVehicleKit())
                            {
                                if (Unit* passenger = vehicle->GetPassenger(0))
                                    if (Player* player = passenger->ToPlayer())
                                        Talk(0, player->GetGUID(), true);
                            }

                            DoCast(SPELL_CLAW_SWIPE);
                            events.ScheduleEvent(EVENT_CLAW_SWIPE, 15000);
                        }
                        break;
                }
            }
        }

    private:
        EventMap events;
        ObjectGuid casterGUID;
    };
};

/*#####
# Quest 13010 Krolmir, Hammer of Storms
#####*/

enum JokkumScriptcast
{
    NPC_KINGJOKKUM                   = 30331,
    NPC_THORIM                       = 30390,
    PATH_JOKKUM                      = 2072200,
    PATH_JOKKUM_END                  = 2072201,
    SAY_HOLD_ON                      = 0,
    SAY_JOKKUM_1                     = 1,
    SAY_JOKKUM_2                     = 2,
    SAY_JOKKUM_3                     = 3,
    SAY_JOKKUM_4                     = 4,
    SAY_JOKKUM_5                     = 5,
    SAY_JOKKUM_6                     = 6,
    SAY_JOKKUM_7                     = 7,
    SAY_JOKKUM_8                     = 8,
    SAY_THORIM_1                     = 0,
    SAY_THORIM_2                     = 1,
    SAY_THORIM_3                     = 2,
    SAY_THORIM_4                     = 3,
    SPELL_JOKKUM_SUMMON              = 56541,
    SPELL_JOKKUM_KILL_CREDIT         = 56545,
    SPELL_EJECT_ALL_PASSENGERS       = 50630,
    SPELL_PLAYER_CAST_VERANUS_SUMMON = 56650,
    SPELL_SUMMON_VERANUS_AND_THORIM  = 56649,
    EVENT_KROLMIR_1                  = 16,
    EVENT_KROLMIR_2                  = 17,
    EVENT_KROLMIR_3                  = 18,
    EVENT_KROLMIR_4                  = 19,
    EVENT_KROLMIR_5                  = 20,
    EVENT_KROLMIR_6                  = 21,
    EVENT_KROLMIR_7                  = 22,
    EVENT_KROLMIR_8                  = 23,
    EVENT_KROLMIR_9                  = 24,
};

class spell_jokkum_scriptcast : public SpellScriptLoader
{
    public: spell_jokkum_scriptcast() : SpellScriptLoader("spell_jokkum_scriptcast") { }

        class spell_jokkum_scriptcast_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_jokkum_scriptcast_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_JOKKUM_SUMMON))
                    return false;
                return true;
            }

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    target->CastSpell(target, SPELL_JOKKUM_SUMMON, true);
            }

            void Register() override
            {
                OnEffectApply += AuraEffectApplyFn(spell_jokkum_scriptcast_AuraScript::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_jokkum_scriptcast_AuraScript();
        }
};

class spell_veranus_summon : public SpellScriptLoader
{
    public: spell_veranus_summon() : SpellScriptLoader("spell_veranus_summon") { }

        class spell_veranus_summon_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_veranus_summon_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_SUMMON_VERANUS_AND_THORIM))
                    return false;
                return true;
            }

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    target->CastSpell(target, SPELL_SUMMON_VERANUS_AND_THORIM, true);
            }

            void Register() override
            {
                OnEffectApply += AuraEffectApplyFn(spell_veranus_summon_AuraScript::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_veranus_summon_AuraScript();
        }
};

enum CloseRift
{
    SPELL_DESPAWN_RIFT          = 61665
};

class spell_close_rift : public SpellScriptLoader
{
    public:
        spell_close_rift() : SpellScriptLoader("spell_close_rift") { }

        class spell_close_rift_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_close_rift_AuraScript);

        public:
            spell_close_rift_AuraScript()
            {
                _counter = 0;
            }

        private:
            bool Validate(SpellInfo const* /*spell*/) override
            {
                return sSpellMgr->GetSpellInfo(SPELL_DESPAWN_RIFT) != nullptr;
            }

            void HandlePeriodic(AuraEffect const* /* aurEff */)
            {
                if (++_counter == 5)
                {
                    if (GetTarget() && GetTarget()->GetTypeId() == TYPEID_UNIT)
                    {
                        GetTarget()->ToCreature()->DespawnOrUnsummon();

                        if (GetCaster() && GetCaster()->GetTypeId() == TYPEID_UNIT && GetCaster()->IsSummon())
                            if (Unit* owner = GetCaster()->ToTempSummon()->GetSummoner())
                                if (Player* playerOwner = owner->ToPlayer())
                                    playerOwner->KilledMonsterCredit(30444);
                    }
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_close_rift_AuraScript::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }

            uint8 _counter;
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_close_rift_AuraScript();
        }
};

class spell_grip_qths: public SpellScriptLoader
{
public:
    spell_grip_qths() : SpellScriptLoader("spell_grip_qths") { }

    AuraScript* GetAuraScript() const override
    {
        return new spell_grip_qths_AuraScript();
    }

    class spell_grip_qths_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_grip_qths_AuraScript);

        void HandlePeriodic(AuraEffect const* /*aurEff*/)
        {
            ModStackAmount(-(irand(5, 9)));

            if (GetStackAmount() <= 10)
                Remove(AURA_REMOVE_BY_DEFAULT);
        }

        void OnRemove(AuraEffect const*, AuraEffectHandleModes)
        {
            auto const owner = GetOwner()->ToCreature();
            if (!owner)
                return;

            if (owner->IsVehicle())
            {
                if (auto vehicle = owner->GetVehicleKit())
                    vehicle->RemoveAllPassengers();
            }
        }

        void Register() override
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(spell_grip_qths_AuraScript::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            OnEffectRemove += AuraEffectRemoveFn(spell_grip_qths_AuraScript::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
        }
    };
};

class spell_grab_on_qths : public SpellScriptLoader
{
public:
    spell_grab_on_qths() : SpellScriptLoader("spell_grab_on_qths") { }

    SpellScript* GetSpellScript() const override
    {
        return new spell_grab_on_qths_SpellScript();
    }
    
    class spell_grab_on_qths_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_grab_on_qths_SpellScript);

        enum
        {
            SPELL_GRIP          = 56689
        };

        void HandleScript(SpellEffIndex /*effIndex*/)
        {
            Unit* caster = GetCaster();

            if (!caster)
                return;

            if (auto const gripAura = caster->GetAura(SPELL_GRIP))
                gripAura->ModStackAmount(10);
        }

        void Register() override
        {
            OnEffectHit += SpellEffectFn(spell_grab_on_qths_SpellScript::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };
};

class spell_claw_swipe_qths : public SpellScriptLoader
{
public:
    spell_claw_swipe_qths() : SpellScriptLoader("spell_claw_swipe_qths") { }

    AuraScript* GetAuraScript() const override
    {
        return new spell_claw_swipe_qths_AuraScript();
    }

    class spell_claw_swipe_qths_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_claw_swipe_qths_AuraScript);

        enum
        {
            SPELL_GRIP              = 56689,
            SPELL_DODGE_CLAWS       = 56704,
            SPEL_CLAWS_DAMAGE       = 60776
        };

        void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            auto const caster = GetCaster()->ToCreature();
            if (!caster)
                return;

            if (auto vehicle = caster->GetVehicleKit())
            {
                if (auto passenger = vehicle->GetPassenger(0)->ToPlayer())
                {
                    if (!passenger->HasAura(SPELL_DODGE_CLAWS))
                    {
                        if (auto const gripAura = caster->GetAura(SPELL_GRIP))
                            caster->CastCustomSpell(SPEL_CLAWS_DAMAGE, SPELLVALUE_BASE_POINT0, 600 + (gripAura->GetStackAmount() * 8));
                    }
                    else
                    {
                        if (caster->IsAIEnabled())
                            caster->AI()->Talk(1, passenger->GetGUID(), true);
                    }
                }
            }
        }

        void Register() override
        {
            AfterEffectApply += AuraEffectApplyFn(spell_claw_swipe_qths_AuraScript::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        }
    };
};

class spell_summon_freed_proto_drake : public SpellScriptLoader
{
public:
    spell_summon_freed_proto_drake() : SpellScriptLoader("spell_summon_freed_proto_drake") { }

private:
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void ModDestHeight(SpellDestination& dest)
        {
            if (Unit* caster = GetCaster())
            {
                Position pos = dest._position;
                pos.m_positionZ = caster->GetPositionZ();
                dest.Relocate(pos);
            }
        }

        void Register() override
        {
            OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_script_impl::ModDestHeight, EFFECT_0, TARGET_DEST_CASTER_RANDOM);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

class spell_plant_chieftains_totem : public SpellScriptLoader
{
public:
    spell_plant_chieftains_totem() : SpellScriptLoader("spell_plant_chieftains_totem") { }

private:
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        enum
        {
            NPC_FROSTFLOE_RIFT          = 30446,
            NPC_CHIEFTAINS_TOTEM        = 30444,

            SPELL_TOTEM_VISUAL          = 56762,
            SPELL_CLOSE_RIFT            = 56763
        };

        void OverrideEffect(SpellEffIndex effIndex)
        {
            PreventHitDefaultEffect(effIndex);

            if (Player* caster = GetPlayerCaster())
                if (Creature* rift = caster->FindNearestCreature(NPC_FROSTFLOE_RIFT, 15.0f))
                    if (Creature* totem = caster->SummonCreature(NPC_CHIEFTAINS_TOTEM, rift->GetNearPosition(2.0f, rift->GetAngle(caster))))
                    {
                        totem->AddAura(SPELL_TOTEM_VISUAL, totem);
                        totem->CastSpell(rift, SPELL_CLOSE_RIFT, true);
                    }
        }

        void Register() override
        {
            OnEffectHit += SpellEffectFn(spell_script_impl::OverrideEffect, EFFECT_1, SPELL_EFFECT_SUMMON);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

class spell_blow_hodirs_horn : public SpellScriptLoader
{
public:
    spell_blow_hodirs_horn() : SpellScriptLoader("spell_blow_hodirs_horn") { }

private:
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        enum
        {
            ENTRY_NIFFELEM_FOREFATHER           = 29974,
            ENTRY_RESTLESS_FROSTBORN_WARRIOR    = 30135,
            ENTRY_RESTLESS_FROSTBORN_GHOST      = 30144,

            CREDIT_FOREFATHER                   = 30138,
            CREDIT_RESTLESS                     = 30139
        };

        void HandleDummy()//SpellEffIndex effIndex)
        {
            Player* caster = GetPlayerCaster();
            Creature* target = GetHitCreature();

            if (!caster || !target)
                return;

            if (Player* caster = GetPlayerCaster())
            {
                uint32 credit = 0;

                switch (target->GetEntry())
                {
                    case ENTRY_NIFFELEM_FOREFATHER:
                        credit = CREDIT_FOREFATHER;
                        break;
                    case ENTRY_RESTLESS_FROSTBORN_WARRIOR:
                    case ENTRY_RESTLESS_FROSTBORN_GHOST:
                        credit = CREDIT_RESTLESS;
                        break;
                    default:
                        return;
                }

                caster->RewardPlayerAndGroupAtEvent(credit, caster);
                target->DespawnOrUnsummon(1000);
            }
        }

        void Register() override
        {
            BeforeHit += SpellHitFn(spell_script_impl::HandleDummy);// , EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

void AddSC_storm_peaks()
{
    new npc_injured_goblin();
    new npc_roxi_ramrocket();
    new npc_brunnhildar_prisoner();
    new npc_freed_protodrake();
    new npc_icefang();
    new npc_hyldsmeet_protodrake_static();
    new npc_hyldsmeet_protodrake();
    new npc_hyldsmeet_drakerider();
    new npc_column_ornament();
    new npc_brann_bronzebeard_keystone();
    new npc_wild_wyrm_qths();
    new spell_jokkum_scriptcast();
    new spell_veranus_summon();
    new spell_close_rift();
    new spell_grip_qths();
    new spell_grab_on_qths();
    new spell_claw_swipe_qths();
    new spell_summon_freed_proto_drake();
    new spell_plant_chieftains_totem();
    new spell_blow_hodirs_horn();
}

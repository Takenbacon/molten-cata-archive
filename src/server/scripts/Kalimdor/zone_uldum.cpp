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

#include "ScriptedEscortAI.h"
#include "ScriptedFollowerAI.h"
#include "ScriptedGossip.h"
#include "Vehicle.h"
#include "GameObjectAI.h"

class go_neferset_frond : public GameObjectScript
{
public:
    go_neferset_frond() : GameObjectScript("go_neferset_frond") { }

    bool OnGossipHello(Player* player, GameObject* /*go*/) override
    {
        if (Creature* const camera = GetClosestCreatureWithEntry(player, 47473, 30.f))
        {
            if (!camera->GetVehicleKit()->IsVehicleInUse())
            {
                player->CastSpell(player, 88525, true);
                player->EnterVehicle(camera);
            }
        }
        return false;
    }
};

class npc_uldum_camera : public CreatureScript
{
public:
    npc_uldum_camera() : CreatureScript("npc_uldum_camera") { }

    struct npc_uldum_cameraAI : public ScriptedAI
    {
        npc_uldum_cameraAI(Creature* creature) : ScriptedAI(creature) { }

        bool eventStarted;
        uint8 phase;
        uint32 phaseTimer;

        void Reset()
        {
            phase = 0;
            phaseTimer = 5000;
            eventStarted = false;
        }

        void UpdateAI(uint32 diff)
        {
            if (eventStarted)
            {
                if (phaseTimer <= diff)
                {
                    if (phase < 2)
                    {
                        if (Creature const * const siamat = GetClosestCreatureWithEntry(me, 47451, 50.f))
                        {
                            siamat->AI()->Talk(phase);
                            phaseTimer = 10000;
                        }
                    }
                    else
                    {
                        if (Unit* const pas = me->GetVehicleKit()->GetPassenger(0))
                            if (Player * const player = pas->ToPlayer())
                                player->KilledMonsterCredit(47466);

                        me->GetVehicleKit()->RemoveAllPassengers();

                    }
                    ++phase;
                }
                else phaseTimer -= diff;
            }
        }

        void PassengerBoarded(Unit* who, int8 /*seat*/, bool enter) override
        {
            if (enter)
                eventStarted = true;
            else
                Reset();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_uldum_cameraAI(creature);
    }
};


// Lady Hump - Starts event for Easy Money quest
class npc_lady_hump_tanaris : public CreatureScript
{
public:
    npc_lady_hump_tanaris() : CreatureScript("npc_lady_hump_tanaris") { }

    bool OnGossipHello(Player * player, Creature* creature)
    {
        if (player->GetQuestStatus(27003) == QUEST_STATUS_INCOMPLETE)
        {
            //player->SendCinematicStart(161);
            player->CastSpell(player, 89404, true);
            player->TeleportTo(player->GetMapId(), -10995.93f, -1254.66f, 13.25f, 4.67f);
            player->KilledMonsterCredit(44833);
        }
        return true;
    }
};


// Lady Hump - Starts event for Easy Money quest
class npc_adarrah_easy_money : public CreatureScript
{
public:
    npc_adarrah_easy_money() : CreatureScript("npc_adarrah_easy_money") { }

    bool OnQuestComplete(Player* player, Creature* creature, const Quest* quest)
    {
        // TODO: Cages should be spawned
        /*if (GameObject * go = GetClosestGameObjectWithEntry(player, 206948, 15.f))
            go->UseDoorOrButton();*/

        // TODO: Jailer should spawn after short text event
        if (Creature* const jailer = player->SummonCreature(48029, -11025.f, -1280.f, 13.79f, 0.7f, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 180000))
        {
            // TODO: Move to creature_text
            creature->MonsterSay("Here comes the guard! Take him out!", 0, ObjectGuid::Empty);
            jailer->AI()->AttackStart(player);
        }

        return true;
    }
};

// Prince Naduun - TODO: Escape event
class npc_prince_nadun_lost_city : public CreatureScript
{
public:
    npc_prince_nadun_lost_city() : CreatureScript("npc_prince_nadun_lost_city") { }

    bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest)
    {
        // TODO: Semi-cinematic missing
        if (quest->GetQuestId() == 28112)
        {
            player->TeleportTo(player->GetMapId(), -9443.31f, -958.36f, 111.02f, 0.015f);
        }
        return true;
    }
};

// Harrison Jones for Take it to 'Em!
class npc_harrison_jones_uldum : public CreatureScript
{
public:
    npc_harrison_jones_uldum() : CreatureScript("npc_harrison_jones_uldum") { }

    struct npc_harrison_jones_uldumAI : public ScriptedAI
    {
        npc_harrison_jones_uldumAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
        }

        void MoveInLineOfSight(Unit* who) override
        {
            if (Player * const player = who->ToPlayer())
                if (player->GetQuestStatus(27993) == QUEST_STATUS_INCOMPLETE && me->GetDistance(who) < 20.f)
                    player->KilledMonsterCredit(47318);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_harrison_jones_uldumAI(creature);
    }
};

// Powder Keg for Premature Explosionation - TODO: Cinematic event
class go_powder_keg : public GameObjectScript
{
public:
    go_powder_keg() : GameObjectScript("go_powder_keg") { }

    bool OnGossipHello(Player* player, GameObject* /*go*/) override
    {
        if (player->GetQuestStatus(27141) == QUEST_STATUS_INCOMPLETE)
        {
            player->CastSpell(player, 89404, true);
            player->TeleportTo(player->GetMapId(), -9207.99f, -1560.32f, 65.46f, 0.82f);
            player->KilledMonsterCredit(45143);
        }
        return false;
    }
};

// Harrison Jones gossip to start On to Something event
class npc_harrison_jones_obelisk : public CreatureScript
{
public:
    npc_harrison_jones_obelisk() : CreatureScript("npc_harrison_jones_obelisk") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (player->GetQuestStatus(27196) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'm ready, Doctor Jones!", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        if (action == GOSSIP_ACTION_INFO_DEF + 1)
        {
            player->CLOSE_GOSSIP_MENU();
            Position pos;
            creature->GetPosition(&pos);
            if (Creature const * const harrison = player->SummonCreature(45238, pos, TEMPSUMMON_TIMED_DESPAWN, 16000))
                harrison->AI()->SetGUID(player->GetGUID(), 0);
        }

        return true;
    }
};

// Harrison Jones On to Something event
class npc_harrison_jones_on_to_something : public CreatureScript
{
public:
    npc_harrison_jones_on_to_something() : CreatureScript("npc_harrison_jones_on_to_something") { }

    struct script_impl : public ScriptedAI
    {
        script_impl(Creature* creature) : ScriptedAI(creature) { }

        uint32 moveTimer;
        bool wait;
        void Reset()
        {
            wait = false;
            moveTimer = 0;
        }

        void SetGUID(ObjectGuid guid, int32 /* = 0 */)
        {
            me->SetOwnerGUID(guid);
            Talk(0, guid);
            me->GetMotionMaster()->MovePoint(1, -9152.527f, -1532.1818f, 71.2173f);
        }

        void UpdateAI(uint32 diff)
        {
            if (wait)
            {
                if (moveTimer < diff)
                {
                    wait = false;
                    me->GetMotionMaster()->MoveJump(-9148.899f, -1535.172f, 73.777f, 10.f, 10.f, 2);
                }
                else
                    moveTimer -= diff;
            }
        }

        void MovementInform(uint32 type, uint32 pointId) override
        {
            switch (pointId)
            {
            case 1:
                Talk(1);
                if (Player * const player = me->GetCharmerOrOwnerPlayerOrPlayerItself())
                    player->KilledMonsterCredit(me->GetEntry());
                wait = true;
                moveTimer = 3000;
                break;
            case 2:
                me->GetMotionMaster()->MoveJump(-9144.42f, -1539.485f, 74.9625f, 10.f, 10.f, 3);
                break;
            case 3:
                Talk(2);
                me->GetMotionMaster()->MoveJump(-9115.3f, -1555.26f, 11.f, 10.f, 10.f, 4);
                break;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new script_impl(creature);
    }
};

class AreaTrigger_at_chambers_of_the_star: public AreaTriggerScript
{
public:
    AreaTrigger_at_chambers_of_the_star() : AreaTriggerScript("at_chambers_of_the_star") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* trigger) override
    {

        uint32 creditEntry = 0;
        if (trigger->id == 6284)
            creditEntry = 45757;
        else if (trigger->id == 6288)
            creditEntry = 45760;
        else if (trigger->id == 6289)
            creditEntry = 45759;

        if (creditEntry)
            player->KilledMonsterCredit(creditEntry);
        return true;
    }
};

// Schnottz Scout for Lessons From the Past
class npc_schnottz_scout : public CreatureScript
{
public:
    npc_schnottz_scout() : CreatureScript("npc_schnottz_scout") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (player->hasQuest(27541) && !player->HasItemCount(61930))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Take the scout's Journal.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        if (player->GetQuestStatus(27541) == QUEST_STATUS_INCOMPLETE && !player->HasItemCount(61929))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Take the scout's spectacles.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);


        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        if (action == GOSSIP_ACTION_INFO_DEF + 1)
        {
            player->AddItem(61930, 1);
            player->CLOSE_GOSSIP_MENU();
        }
        else if (action == GOSSIP_ACTION_INFO_DEF + 2)
        {
            player->AddItem(61929, 1);
            player->CLOSE_GOSSIP_MENU();
        }

        return true;
    }
};

// Spell used to activate Ancient Mechanism
// TODO: Camera and spell visuals (89317 etc)
class spell_orb_of_the_stars : public SpellScriptLoader
{
public:
    spell_orb_of_the_stars() : SpellScriptLoader("spell_orb_of_the_stars") { }

    class spell_orb_of_the_stars_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_orb_of_the_stars_SpellScript);

        void HandleDummy(SpellEffIndex /*effIndex*/)
        {
            if (Player * player = GetHitPlayer())
            {
                player->KilledMonsterCredit(46283);
                player->TeleportTo(player->GetMapId(), -9430.56f, -1515.50f, 67.674f, 6.12f);
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_orb_of_the_stars_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_APPLY_AURA);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_orb_of_the_stars_SpellScript();
    }
};

// Camel Tow quest
class npc_wild_camel : public CreatureScript
{
public:
    npc_wild_camel() : CreatureScript("npc_wild_camel") { }

    struct npc_wild_camelAI : public ScriptedAI
    {
        npc_wild_camelAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
        }

        void SpellHit(Unit* caster, SpellInfo const* spell)
        {
            // Shackle Camel
            if (spell->Id != 94428)
                return;

            if (Player * const player = caster->ToPlayer())
            {
                if (player->GetQuestStatus(28352) != QUEST_STATUS_INCOMPLETE)
                    return;

                // Summon spells 94431, 94435, 94437
                uint32 camelEntry = 51194;
                if (GetClosestCreatureWithEntry(caster, 51194, 10.f))
                {
                    camelEntry = 51197;
                    if (GetClosestCreatureWithEntry(caster, 51197, 10.f))
                    {
                        camelEntry = 51198;
                        if (GetClosestCreatureWithEntry(caster, 51198, 10.f))
                            camelEntry = 0;
                    }
                }

                if (camelEntry)
                {
                    Position pos;
                    me->GetPosition(&pos);
                    if (Creature* camel = caster->SummonCreature(camelEntry, pos, TEMPSUMMON_TIMED_DESPAWN, 600000))
                    {
                        camel->GetMotionMaster()->MoveFollow(caster, frand(1.f, 4.f), frand(1.f, 5.f));
                        caster->CastSpell(camel, 75843, true);
                        if (caster->GetTypeId() == TYPEID_PLAYER)
                            caster->ToPlayer()->KilledMonsterCredit(51199);
                    }
                    me->ForcedDespawn(1000);
                }
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_wild_camelAI(creature);
    }
};

// Lockdown! quest
class npc_schnottz_guests_trigger : public CreatureScript
{
public:
    npc_schnottz_guests_trigger() : CreatureScript("npc_schnottz_guests_trigger") { }

    struct npc_schnottz_guests_triggerAI : public ScriptedAI
    {
        npc_schnottz_guests_triggerAI(Creature* creature) : ScriptedAI(creature) { }

        void MoveInLineOfSight(Unit* who) override
        {
            if (Player * player = who->ToPlayer())
                if (player->GetQuestStatus(28193) == QUEST_STATUS_INCOMPLETE && who->GetDistance(me) < 5.f)
                    who->ToPlayer()->KilledMonsterCredit(me->GetEntry());
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_schnottz_guests_triggerAI(creature);
    }
};

// Commander Schnottz gossip for Missed Me By Zhat Much!
class npc_commander_schnottz_q28187 : public CreatureScript
{
public:
    npc_commander_schnottz_q28187() : CreatureScript("npc_commander_schnottz_q28187") { }


    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        if (action == 1)
        {
            player->CLOSE_GOSSIP_MENU();
            Position pos;
            creature->GetPosition(&pos);
            if (Creature* commander = player->SummonCreature(47957, pos, TEMPSUMMON_TIMED_DESPAWN, 100000))
                commander->AI()->SetGUID(player->GetGUID());
        }

        return true;
    }
};

// Commander Schnottz escort script for Missed Me By Zhat Much!
class npc_commander_schnottz_q28187_escort : public CreatureScript
{
public:
    npc_commander_schnottz_q28187_escort() : CreatureScript("npc_commander_schnottz_escort") { }

    struct script_impl : public npc_escortAI
    {
        script_impl(Creature* creature) : npc_escortAI(creature)
        {
        }

        void WaypointReached(uint32 waypointId) override
        {
            if (waypointId == 0)
            {
                me->SetFacingTo(4.75f);
            }
            else if (waypointId == 6)
            {
                if (Player * const player = me->GetCharmerOrOwnerPlayerOrPlayerItself())
                    player->KilledMonsterCredit(47957);
                me->ForcedDespawn(2000);
                return;
            }

            Talk(waypointId + 1);
        }

        void SetGUID(ObjectGuid guid, int32 /* = 0 */)
        {
            me->SetOwnerGUID(guid);
            Talk(0);
            Start(false, false, guid);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new script_impl(creature);
    }
};

// Commander Schnottz gossip for Missed Me By Zhat Much!
class npc_harrison_jones_q28403 : public CreatureScript
{
public:
    npc_harrison_jones_q28403() : CreatureScript("npc_harrison_jones_q28403") { }


    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        if (action == 1)
        {
            player->CLOSE_GOSSIP_MENU();
            Position pos;
            creature->GetPosition(&pos);

            if (GetClosestCreatureWithEntry(creature, 48547, 10.f))
                return true;

            if (Creature* commander = player->SummonCreature(48547, pos, TEMPSUMMON_TIMED_DESPAWN, 100000))
                commander->AI()->SetGUID(player->GetGUID());
        }

        return true;
    }
};

// Commander Schnottz escort script for Missed Me By Zhat Much!
class npc_harrison_jones_bad_datas : public CreatureScript
{
public:
    npc_harrison_jones_bad_datas() : CreatureScript("npc_harrison_jones_bad_datas") { }

    struct script_impl : public npc_escortAI
    {
        script_impl(Creature* creature) : npc_escortAI(creature)
        {
        }

        uint8 phase;
        uint32 phaseTimer;
        void Reset()
        {
            phase = 0;
            phaseTimer = 0;
        }

        void UpdateAI(uint32 diff)
        {
            npc_escortAI::UpdateAI(diff);

            if (phase > 0)
            {
                if (phaseTimer < diff)
                {
                    if (phase == 10)
                    {
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_NONE);
                        phase = 0;
                        return;
                    }
                    else if (phase == 1)
                    {
                        Talk(3);
                    }
                    else if (phase == 2)
                    {
                        SendMessageToPlayer("System failure. Internal data corruption detected.\n Constructing defense mechanism.");
                    }
                    else if (phase == 3)
                    {
                        Talk(4);
                        SetRun(true);
                        if (Player * const player = me->GetCharmerOrOwnerPlayerOrPlayerItself())
                            player->KilledMonsterCredit(me->GetEntry());
                        phase = 0;
                        return;
                    }

                    phaseTimer = 6000;
                    ++phase;
                }
                else phaseTimer -= diff;
            }
        }

        void WaypointReached(uint32 waypointId) override
        {
            if (waypointId == 0)
            {
                Talk(1);
            }
            else if (waypointId == 5)
            {
                Talk(2);
                SetRun(false);
                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_USE_STANDING);
                phase = 10;
                phaseTimer = 5000;
            }
            else if (waypointId == 6)
            {
                SendMessageToPlayer("Codes Accepted. Activating mechanism.");
                phase = 1;
                phaseTimer = 5000;
            }
            else if (waypointId == 7)
            {
                Talk(5);
            }
        }

        void SetGUID(ObjectGuid guid, int32 /* = 0 */)
        {
            me->SetOwnerGUID(guid);
            Talk(0);
            Start(false, true, guid);
        }

        void SendMessageToPlayer(const char * text)
        {
            if (Player const * const player = me->GetCharmerOrOwnerPlayerOrPlayerItself())
            {
                WorldPacket packet(SMSG_MESSAGECHAT, 200);
                me->BuildMonsterChat(&packet, CHAT_MSG_RAID_BOSS_EMOTE, text, 0, "Tho'kesh", player->GetGUID());
                player->SendDirectMessage(&packet);
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new script_impl(creature);
    }
};

// Sullah - TODO: Cinematic of accompany event
class npc_sullah_two_tents : public CreatureScript
{
public:
    npc_sullah_two_tents() : CreatureScript("npc_sullah_two_tents") { }

    bool OnQuestAccept(Player* player, Creature* creature, const Quest* quest)
    {
        // TODO: Semi-cinematic missing
        if (quest->GetQuestId() == 28274)
        {
            player->CastSpell(player, 89404, true);
            player->TeleportTo(player->GetMapId(), -8933.04f, 611.5f, 151.41f, 5.16f);
            player->KilledMonsterCredit(48431);
        }
        return true;
    }
};

class npc_salhet : public CreatureScript
{
public:
    npc_salhet() : CreatureScript("npc_salhet") { }

    struct script_impl : public ScriptedAI
    {
        script_impl(Creature* creature) : ScriptedAI(creature) { }

        void sQuestReward(Player* player, Quest const* quest, uint32 /*opt*/)
        {
            if (quest->GetQuestId() == 28500)
                Talk(0, player->GetGUID(), true);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new script_impl(creature);
    }
};

const Position SunsRadianceMP = { -9794.43f, -1728.89f, 40.554f, 0.0f };

class npc_suns_radiance_internal : public CreatureScript
{
public:
    npc_suns_radiance_internal() : CreatureScript("npc_suns_radiance_internal") { }

    struct script_impl : public ScriptedAI
    {
        script_impl(Creature* creature) : ScriptedAI(creature) { }

        void IsSummonedBy(Unit* summoner) override
        {
            me->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, summoner->GetGUID());
            me->GetMotionMaster()->MoveSplinePoint(SunsRadianceMP, 0.0f, false, true);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new script_impl(creature);
    }
};

enum
{
    QUEST_THE_DEFENSE_OF_NAHOM      = 28501,

    NPC_RAMKAHEN_CHAMPION           = 45643,
    NPC_RAMKAHEN_ARCHER             = 45679,

    NPC_MELEE_MOVE_BUNNY            = 45660,
    NPC_RANGED_TARGET_BUNNY         = 48313,
    NPC_LIGHT_TARGET_BUNNY          = 45680,
    NPC_LIGHT_BUNNY                 = 48466,

    NPC_NEFERSET_INFANTRY_1         = 45543,
    NPC_NEFERSET_INFANTRY_2         = 48462,
    NPC_NEFERSET_INFANTRY_3         = 48463,
    NPC_ENSORCELED_COLOSSUS         = 45586,
    NPC_GREATER_COLOSSUS            = 48490,

    SPELL_MOVE_RAMKAHEN_INFANTRY    = 85188,
    SPELL_FLAME_ARROWS              = 92721,
    SPELL_SUNS_RADIANCE             = 92728,

    SPELL_EXPLOSIVE_ARROWS          = 89805,
    SPELL_SUNS_RADIANCE_TRIG        = 90113,

    ACTION_FLAME_ARROWS             = 1,
    ACTION_SUNS_RADIANCE,

    EVENT_SUMMON_INFANTRY_1         = 1,
    EVENT_SUMMON_INFANTRY_2,
    EVENT_SUMMON_INFANTRY_3,
    EVENT_SUMMON_COLOSSUS,
    EVENT_SUMMON_GREATER_COLOSSUS
};

const Position NahomCameraMP{ -9758.098f, -1683.822f, 23.30271f, 0.5752221f };

const Position ChampionsPositions[6] =
{
    { -9763.75f, -1689.95f, 22.33893f, 0.7330383f },
    { -9761.63f, -1692.35f, 22.33893f, 0.7330383f },
    { -9759.45f, -1694.74f, 22.33893f, 0.7330383f },
    { -9765.75f, -1691.96f, 22.33893f, 0.7330383f },
    { -9763.65f, -1694.36f, 22.33893f, 0.7330383f },
    { -9761.43f, -1696.73f, 22.33893f, 0.7679449f }
};

const Position ArchersPositions[6] =
{
    { -9773.62f, -1704.54f, 22.33893f, 0.6981317f },
    { -9770.76f, -1707.02f, 22.33893f, 0.7853982f },
    { -9776.60f, -1701.60f, 22.33893f, 0.5934119f },
    { -9771.43f, -1702.41f, 22.33893f, 0.6806784f },
    { -9768.58f, -1704.89f, 22.33893f, 0.7853982f },
    { -9774.42f, -1699.46f, 22.33893f, 0.5759587f },
};

const Position MeleeMoveBunnySP = { -9761.76f, -1692.584f, 22.339f, 0.75f };
const Position LightBunnyPosition = { -9790.44f, -1723.18f, 58.71283f, 3.298672f };

const Position ColossusSP = { -9779.919f, -1598.629f, 18.53554f, 5.997884f };

const Position NefersetInfantryPositions[3][8] =
{
    {
        { -9706.738f, -1617.618f, 16.44003f, 5.416156f },
        { -9708.892f, -1619.386f, 16.21464f, 5.541897f },
        { -9711.789f, -1612.016f, 16.94254f, 5.423256f },
        { -9709.855f, -1614.153f, 16.76191f, 5.420248f },
        { -9708.229f, -1615.961f, 16.60651f, 5.417666f },
        { -9713.950f, -1613.863f, 16.71712f, 5.519844f },
        { -9712.003f, -1615.980f, 16.54239f, 5.526862f },
        { -9710.348f, -1617.742f, 16.36231f, 5.532311f }
    },
    {
        { -9662.350f, -1643.981f, 19.09501f, 4.600856f },
        { -9665.139f, -1651.088f, 17.93554f, 4.645943f },
        { -9663.617f, -1646.310f, 18.61028f, 4.620481f },
        { -9664.530f, -1649.041f, 18.22178f, 4.635874f },
        { -9665.162f, -1642.351f, 18.80852f, 4.657640f },
        { -9666.364f, -1645.192f, 18.32659f, 4.679202f },
        { -9667.270f, -1647.900f, 17.93597f, 4.696602f },
        { -9668.049f, -1649.710f, 17.51196f, 4.712584f }
    },
    {
        { -9762.502f, -1597.919f, 19.33585f, 5.161252f },
        { -9767.430f, -1596.865f, 19.63190f, 5.230954f },
        { -9769.067f, -1593.037f, 20.30352f, 5.222362f },
        { -9766.445f, -1594.079f, 20.03655f, 5.193272f },
        { -9764.116f, -1594.459f, 19.96367f, 5.161365f },
        { -9769.694f, -1596.605f, 19.71723f, 5.261006f },
        { -9762.390f, -1594.205f, 19.91800f, 5.130683f },
        { -9764.596f, -1597.489f, 19.51171f, 5.191770f }
    }
};

class npc_nahom_battle_camera : public CreatureScript
{
public:
    npc_nahom_battle_camera() : CreatureScript("npc_nahom_battle_camera") { }

    struct script_impl : public ScriptedAI
    {
        script_impl(Creature* creature) : ScriptedAI(creature), summons(me) { }

        void OnCharmed(bool /*apply*/) { }

        void IsSummonedBy(Unit* summoner) override
        {
            PlayerGUID = summoner->GetGUID();

            if (Creature* meleeBunny = me->SummonCreature(NPC_MELEE_MOVE_BUNNY, MeleeMoveBunnySP))
            {
                MeleeMoveBunnyGUID = meleeBunny->GetGUID();

                for (uint8 i = 0; i < 6; i++)
                {
                    if (Creature* champion = me->SummonCreature(NPC_RAMKAHEN_CHAMPION, ChampionsPositions[i]))
                    {
                        ChampionGUIDs.push_back(champion->GetGUID());
                        champion->AI()->SetGUID(MeleeMoveBunnyGUID);
                    }
                }
            }

            for (uint8 i = 0; i < 6; i++)
            {
                if (Creature* archer = me->SummonCreature(NPC_RAMKAHEN_ARCHER, ArchersPositions[i]))
                    ArcherGUIDs.push_back(archer->GetGUID());
            }

            if (Creature* lightBunny = me->SummonCreature(NPC_LIGHT_BUNNY, LightBunnyPosition))
            {
                lightBunny->SetCanFly(true);
                lightBunny->SetDisableGravity(true);
                LightBunnyGUID = lightBunny->GetGUID();
            }

            if (Creature* rangedBunny = me->SummonCreature(NPC_RANGED_TARGET_BUNNY, me->GetPosition()))
                RangedTargetBunnyGUID = rangedBunny->GetGUID();

            if (Creature* lightTargetBunny = me->SummonCreature(NPC_LIGHT_TARGET_BUNNY, me->GetPosition()))
                LightTargetBunnyGUID = lightTargetBunny->GetGUID();

            me->SetCustomVisibility(CUSTOM_VISIBILITY_SCRIPT, summoner->GetGUID());
            me->GetMotionMaster()->MoveSplinePoint(NahomCameraMP, 0.0f, false, true);

            me->m_Events.AddEvent(new DelayEventTalkTo(me, 0, PlayerGUID, true), me->m_Events.CalculateTime(3000));
            me->m_Events.AddEvent(new DelayEventTalkTo(me, 1, PlayerGUID, true), me->m_Events.CalculateTime(15000));
            me->m_Events.AddEvent(new DelayEventTalkTo(me, 2, PlayerGUID, true), me->m_Events.CalculateTime(25000));

            events.ScheduleEvent(EVENT_SUMMON_INFANTRY_1, 1000);
            events.ScheduleEvent(EVENT_SUMMON_INFANTRY_1, 25000);
            events.ScheduleEvent(EVENT_SUMMON_INFANTRY_1, 46000);
            events.ScheduleEvent(EVENT_SUMMON_INFANTRY_2, 40000);
            events.ScheduleEvent(EVENT_SUMMON_INFANTRY_2, 55000);
            events.ScheduleEvent(EVENT_SUMMON_INFANTRY_3, 48000);
            events.ScheduleEvent(EVENT_SUMMON_INFANTRY_3, 63000);
            events.ScheduleEvent(EVENT_SUMMON_COLOSSUS, 40000);
            events.ScheduleEvent(EVENT_SUMMON_COLOSSUS, 46000);
            events.ScheduleEvent(EVENT_SUMMON_COLOSSUS, 55000);
            events.ScheduleEvent(EVENT_SUMMON_GREATER_COLOSSUS, 75000);
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_FLAME_ARROWS:
                    for (ObjectGuid guid : ArcherGUIDs)
                    {
                        if (Creature* archer = ObjectAccessor::GetCreature(*me, guid))
                            archer->m_Events.AddEvent(new DelayEventCastSpell(archer, SPELL_EXPLOSIVE_ARROWS, RangedTargetBunnyGUID), archer->m_Events.CalculateTime(1000));
                    }
                    break;
                case ACTION_SUNS_RADIANCE:
                    if (Creature* lightBunny = ObjectAccessor::GetCreature(*me, LightBunnyGUID))
                        lightBunny->m_Events.AddEvent(new DelayEventCastSpell(lightBunny, SPELL_SUNS_RADIANCE_TRIG, LightTargetBunnyGUID), lightBunny->m_Events.CalculateTime(1000));
                    break;
            }
        }

        void JustSummoned(Creature* summoned) override
        {
            summoned->setActive(true);
            summoned->SetPhaseMask(8, true);
            summons.Summon(summoned);
            summoned->SetCustomVisibility(CUSTOM_VISIBILITY_SCRIPT, PlayerGUID);
        }

        bool IsCustomVisibleFor(WorldObject const* obj) override
        {
            if (obj->GetGUID() == me->GetSeerGUID())
                return true;

            if (obj->ToCreature() && (obj->ToCreature()->GetSeerGUID() == me->GetSeerGUID()))
                return true;

            return false;
        }

        void SummonInfantry(uint32 entry, uint8 index)
        {
            for (uint8 i = 0; i < 8; i++)
            {
                if (Creature* infantry = me->SummonCreature(entry, NefersetInfantryPositions[index][i]))
                {
                    infantry->GetMotionMaster()->MoveSplinePath(1);
                    infantry->m_Events.AddEvent(new DelayEventDoAction(infantry, 0), infantry->m_Events.CalculateTime(infantry->GetSplineDuration()));
                }
            }
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_SUMMON_INFANTRY_1:
                        SummonInfantry(NPC_NEFERSET_INFANTRY_1, 0);
                        break;
                    case EVENT_SUMMON_INFANTRY_2:
                        SummonInfantry(NPC_NEFERSET_INFANTRY_2, 1);
                        break;
                    case EVENT_SUMMON_INFANTRY_3:
                        SummonInfantry(NPC_NEFERSET_INFANTRY_3, 2);
                        break;
                    case EVENT_SUMMON_COLOSSUS:
                        if (Creature* colossus = me->SummonCreature(NPC_ENSORCELED_COLOSSUS, ColossusSP))
                        {
                            colossus->GetMotionMaster()->MoveSplinePath(1);
                            colossus->m_Events.AddEvent(new DelayEventDoAction(colossus, 0), colossus->m_Events.CalculateTime(colossus->GetSplineDuration()));
                        }
                        break;
                    case EVENT_SUMMON_GREATER_COLOSSUS:
                        if (Creature* colossus = me->SummonCreature(NPC_GREATER_COLOSSUS, ColossusSP))
                        {
                            colossus->GetMotionMaster()->MoveSplinePath(1);
                            colossus->m_Events.AddEvent(new DelayEventDoAction(colossus, 0), colossus->m_Events.CalculateTime(colossus->GetSplineDuration()));
                        }
                        break;
                }
            }
        }

        void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/) override
        {
            if (summoned->GetEntry() == NPC_GREATER_COLOSSUS)
            {
                if (Player* player = ObjectAccessor::GetPlayer(*me, PlayerGUID))
                    player->AreaExploredOrEventHappens(QUEST_THE_DEFENSE_OF_NAHOM);

                me->DespawnOrUnsummon(5000);
            }
        }

        void OnDespawn() override
        {
            summons.DespawnAll();
        }

    private:
        GuidVector ChampionGUIDs;
        GuidVector ArcherGUIDs;
        ObjectGuid LightBunnyGUID;
        ObjectGuid MeleeMoveBunnyGUID;
        ObjectGuid PlayerGUID;
        ObjectGuid RangedTargetBunnyGUID;
        ObjectGuid LightTargetBunnyGUID;
        EventMap events;
        SummonList summons;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new script_impl(creature);
    }
};

class npc_ramkahen_champion : public CreatureScript
{
public:
    npc_ramkahen_champion() : CreatureScript("npc_ramkahen_champion") { }

    struct script_impl : public ScriptedAI
    {
        script_impl(Creature* creature) : ScriptedAI(creature), followDist(0.0f), followAngle(0.0f) { }

        void InitializeAI() override
        {
            events.ScheduleEvent(1, 5000);
        }

        void SetGUID(ObjectGuid guid, int32 /*option*/) override
        {
            FollowBunnyGUID = guid;
            if (Creature* bunny = ObjectAccessor::GetCreature(*me, FollowBunnyGUID))
            {
                followDist = me->GetDistance(bunny);
                followAngle = bunny->GetAngle(me);
                me->GetMotionMaster()->MoveFollow(bunny, followDist, followAngle);
            }
        }

        void EnterEvadeMode() override
        {
            me->RemoveAllAurasOnEvade();
            me->SetHealth(me->GetMaxHealth());
            if (Creature* bunny = ObjectAccessor::GetCreature(*me, FollowBunnyGUID))
                me->GetMotionMaster()->MoveFollow(bunny, followDist, followAngle);
        }

        bool CanAIAttack(const Unit* attacker) const override
        {
            return attacker->ToCreature() && (attacker->ToCreature()->GetSeerGUID() == me->GetSeerGUID());
        }

        bool IsCustomVisibleFor(WorldObject const* obj) override
        {
            if (obj->GetGUID() == me->GetSeerGUID())
                return true;

            if (obj->ToCreature() && (obj->ToCreature()->GetSeerGUID() == me->GetSeerGUID()))
                return true;

            return false;
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (events.ExecuteEvent())
            {
                DoCast(90141);
                events.ScheduleEvent(1, 5000);
            }

            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }

    private:
        ObjectGuid FollowBunnyGUID;
        float followDist;
        float followAngle;
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new script_impl(creature);
    }
};

class npc_ramkahen_archer : public CreatureScript
{
public:
    npc_ramkahen_archer() : CreatureScript("npc_ramkahen_archer") { }

    struct script_impl : public ScriptedAI
    {
        script_impl(Creature* creature) : ScriptedAI(creature) { }

        void InitializeAI() override
        {
            SetCombatMovement(false);
            events.ScheduleEvent(1, 5000);
        }

        bool CanAIAttack(const Unit* attacker) const override
        {
            return attacker->ToCreature() && (attacker->ToCreature()->GetSeerGUID() == me->GetSeerGUID());
        }

        bool IsCustomVisibleFor(WorldObject const* obj) override
        {
            if (obj->GetGUID() == me->GetSeerGUID())
                return true;

            if (obj->ToCreature() && (obj->ToCreature()->GetSeerGUID() == me->GetSeerGUID()))
                return true;

            return false;
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (events.ExecuteEvent())
            {
                DoCast(90141);
                events.ScheduleEvent(1, 5000);
            }

            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new script_impl(creature);
    }
};

class npc_nahom_battle_generic : public CreatureScript
{
public:
    npc_nahom_battle_generic() : CreatureScript("npc_nahom_battle_generic") { }

    struct script_impl : public ScriptedAI
    {
        script_impl(Creature* creature) : ScriptedAI(creature) { }

        void InitializeAI() override
        {
            me->SetReactState(REACT_PASSIVE);
        }

        void DoAction(int32 action) override
        {
            me->SetReactState(REACT_AGGRESSIVE);
        }

        bool IsCustomVisibleFor(WorldObject const* obj) override
        {
            if (obj->GetGUID() == me->GetSeerGUID())
                return true;

            if (obj->ToCreature() && (obj->ToCreature()->GetSeerGUID() == me->GetSeerGUID()))
                return true;

            return false;
        }

        void EnterEvadeMode() { }

        void JustDied(Unit* /*who*/) override
        {
            me->DespawnOrUnsummon(1000);
        }

        void SpellHit(Unit* caster, SpellInfo const* spell)
        {
            if (spell->Id == 90140 && !me->GetVictim())
            {
                me->m_Events.KillAllEvents(true);
                me->SetReactState(REACT_AGGRESSIVE);
                AttackStart(caster);
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new script_impl(creature);
    }
};

class spell_nahom_battle_camera_spells : public SpellScriptLoader
{
public:
    spell_nahom_battle_camera_spells() : SpellScriptLoader("spell_nahom_battle_camera_spells") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleDummy(SpellEffIndex effIndex)
        {
            if (!GetHitDest())
                return;

            Position pos = GetHitDest()->GetPosition();

            if (Creature* caster = GetCreatureCaster())
            {
                if (Vehicle* veh = caster->GetVehicleKit())
                {
                    if (Unit* passenger = veh->GetPassenger(0))
                        passenger->CastSpell(pos, GetSpellInfo()->Effects[effIndex].BasePoints, true);
                }

                switch (GetSpellInfo()->Id)
                {
                    case SPELL_FLAME_ARROWS:
                        caster->AI()->DoAction(ACTION_FLAME_ARROWS);
                        break;
                    case SPELL_SUNS_RADIANCE:
                        caster->AI()->DoAction(ACTION_SUNS_RADIANCE);
                        break;
                }
            }
        };

        void Register() override
        {
            OnEffectHit += SpellEffectFn(spell_script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

class npc_harrison_jones_confiscated_artillery : public CreatureScript
{
public:
    npc_harrison_jones_confiscated_artillery() : CreatureScript("npc_harrison_jones_confiscated_artillery") { }

    struct script_impl : public ScriptedAI
    {
        script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            NPC_HARRISON_JONES          = 48698
        };

        void InitializeAI() override
        {
            if (Creature* harrison = me->SummonCreature(NPC_HARRISON_JONES, me->GetPosition()))
                harrison->m_Events.AddEvent(new DelayEventCastSpell(harrison, VEHICLE_SPELL_RIDE_HARDCODED, me->GetGUID()), me->m_Events.CalculateTime(500));
        }

        void PassengerBoarded(Unit* who, int8 /*seat*/, bool enter) override
        {
            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new script_impl(creature);
    }
};

enum
{
    SPELL_FADE_TO_BLACK                         = 91102,
    SPELL_RIDE_CONFISCATED_ARTILLERY            = 90763,
    SPELL_TELEPORT_CAMERA                       = 90802,
    SPELL_ARTILLERY_IMPACT                      = 91108,
    SPELL_COSMETIC_COWER                        = 78087,
    SPELL_COSMETIC_IMMOLATION                   = 91119,
    SPELL_KILL_CREDIT                           = 91122,
    SPELL_INFANTRYMAN_SUICIDE                   = 91146
};

const Position ConfiscatedArtilleyMP = { -8264.0f, -119.0f, 321.1215f, 0.0f };

class npc_confiscated_artillery : public CreatureScript
{
public:
    npc_confiscated_artillery() : CreatureScript("npc_confiscated_artillery") { }

    struct script_impl : public ScriptedAI
    {
        script_impl(Creature* creature) : ScriptedAI(creature), PlayerPosition(me->GetPosition()) { }

        void IsSummonedBy(Unit* summoner) override
        {
            me->m_SightDistance = 350.0f;
            me->SetCanFly(true);
            me->SetDisableGravity(true);
            me->GetMotionMaster()->MoveSplinePoint(ConfiscatedArtilleyMP, 0.0f, false, true);
            me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_TELEPORT_CAMERA, me->GetGUID()), me->m_Events.CalculateTime(100));
            summoner->CastSpell(summoner, SPELL_FADE_TO_BLACK, true);
            summoner->CastSpell(me, SPELL_RIDE_CONFISCATED_ARTILLERY, true);
        }

        void OnCharmed(bool apply) override { }

        void PassengerBoarded(Unit* who, int8 /*seat*/, bool enter) override
        {
            if (enter)
                PlayerPosition = who->GetPosition();
            else
                who->NearTeleportTo(PlayerPosition);
        }

    private:
        Position PlayerPosition;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new script_impl(creature);
    }
};

class npc_schnottz_infantryman : public CreatureScript
{
public:
    npc_schnottz_infantryman() : CreatureScript("npc_schnottz_infantryman") { }

    struct script_impl : public ScriptedAI
    {
        script_impl(Creature* creature) : ScriptedAI(creature) { }

        void InitializeAI() override
        {
            me->setActive(true);
        }

        void SpellHit(Unit* caster, SpellInfo const* spell)
        {
            if (spell->Id == SPELL_ARTILLERY_IMPACT)
            {
                if (urand(0, 3) == 0)
                    me->PlayDirectSound(23271);

                DoCast(SPELL_COSMETIC_COWER);
                DoCast(SPELL_COSMETIC_IMMOLATION);
                caster->CastSpell(caster, SPELL_KILL_CREDIT, true);

                me->StopMovingAndDisableMovementGenerators();
                me->GetMotionMaster()->MoveDistract(10000);

                if (!Suicide())
                {
                    Position pos = me->GetRandomNearPosition(25.0f);
                    me->GetMotionMaster()->MoveSplinePoint(pos, 0.0f, false);
                    me->DespawnOrUnsummon(8000);
                }
            }
        }

        bool Suicide()
        {
            float angle = frand(0.0f, 6.28f);
            float x = me->GetPositionX();
            float y = me->GetPositionY();
            float z = me->GetPositionZ();
            Position pos = me->GetPosition();

            for (uint8 i = 0; i < 15; i++)
            {
                pos = Position(x, y, z, 0.0f);

                x += 3.0f * cos(angle);
                y += 3.0f * sin(angle);

                me->UpdateGroundPositionZ(x, y, z);

                if (z < (me->GetPositionZ() - 20.0f))
                {
                    me->GetMotionMaster()->MoveSplinePoint(pos, 0.0f, false);
                    me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_INFANTRYMAN_SUICIDE, me->GetGUID()), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000));
                    me->DespawnOrUnsummon(me->GetSplineDuration() + 5000);
                    return true;
                }
            }

            return false;
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new script_impl(creature);
    }
};

class spell_infantryman_suicide : public SpellScriptLoader
{
public:
    spell_infantryman_suicide() : SpellScriptLoader("spell_infantryman_suicide") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleDummy(SpellEffIndex effIndex)
        {
            PreventHitDefaultEffect(effIndex);
            float x = GetCaster()->GetPositionX() + (8.0f * cos(GetCaster()->GetOrientation()));
            float y = GetCaster()->GetPositionY() + (8.0f * sin(GetCaster()->GetOrientation()));
            float z = 0.0f;
            GetCaster()->UpdateGroundPositionZ(x, y, z);
            Position pos = Position(x, y, z, 0.0f);
            GetCaster()->GetMotionMaster()->MoveJump(pos, 15.0f, 10.0f);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_KNOCK_BACK_DEST);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_script_impl();
    }
};

const Position ObsidianColossusSP = { -8738.64f, 263.365f, 329.4103f, 5.497787f };
const Position CommanderSchnottzSP = { -8772.68f, 296.972f, 329.2993f, 5.427974f };
const Position ReleaseBeamBunny = { -8761.08f, 284.839f, 336.704f, 0.0f };

const GOPosition CrystalSP = { -8761.4f, 284.842f, 329.216f, 5.358162f, 0.0f, 0.0f, -0.4461975f, 0.8949345f };

const Position RiflemenSP[2][10] =
{
    {
        { -8806.099f, 331.8415f, 346.4807f, 4.551792f },
        { -8804.185f, 328.3012f, 346.4480f, 4.802636f },
        { -8809.254f, 326.9630f, 346.4722f, 6.231274f },
        { -8806.567f, 334.1917f, 346.4776f, 6.001313f },
        { -8810.069f, 329.2950f, 346.4758f, 5.094866f },
        { -8810.665f, 333.8527f, 346.4848f, 5.305405f },
        { -8805.978f, 329.3013f, 346.4511f, 5.653495f },
        { -8804.630f, 326.8146f, 346.4907f, 0.251164f },
        { -8802.241f, 336.1794f, 346.4663f, 5.083066f },
        { -8801.072f, 332.7081f, 346.5077f, 5.581842f }
    },
    {
        { -8708.082f, 239.7988f, 329.3406f, 1.575096f },
        { -8713.819f, 237.8602f, 329.3406f, 2.218084f },
        { -8716.715f, 234.2897f, 329.3406f, 2.702589f },
        { -8708.040f, 230.2170f, 329.3406f, 2.973495f },
        { -8708.040f, 230.2170f, 329.3406f, 1.671147f },
        { -8709.910f, 239.6153f, 329.3406f, 1.767114f },
        { -8708.040f, 230.2170f, 329.3406f, 1.933176f },
        { -8715.551f, 236.1697f, 329.3406f, 2.471313f },
        { -8716.565f, 234.5943f, 329.3406f, 2.667191f },
        { -8717.378f, 232.3747f, 329.3406f, 2.914466f }
    }
};

class DelayEventSetEmote : public BasicEvent
{
public:
    DelayEventSetEmote(Unit* me, uint32 emote) : m_me(me), m_emote(emote) { }

    bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
    {
        m_me->SetUInt32Value(UNIT_NPC_EMOTESTATE, m_emote);
        return true;
    }

private:
    Unit* m_me;
    uint32 m_emote;
};

class npc_fortune_and_glory_harrison_jones : public CreatureScript
{
public:
    npc_fortune_and_glory_harrison_jones() : CreatureScript("npc_fortune_and_glory_harrison_jones") { }

    struct script_impl : public ScriptedAI
    {
        script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            QUEST_FORTUNE_AND_GLORY         = 27748,

            GO_ULDUM_TEMPLE_CRYSTAL         = 206561,
            GO_LANDSLIDE                    = 206544,

            NPC_COMMANDER_SCHNOTTZ          = 47160,
            NPC_OBSIDIAN_COLOSSUS           = 46646,
            NPC_PEREGRINE_STATUE            = 46644,
            NPC_SHNOTTZ_RIFLEMAN            = 47067,
            NPC_BUNNY                       = 42098,
            NPC_FOCUSED_LASER               = 46669,

            SPELL_BLUE_BEAM                 = 87967,
            SPELL_ACTIVATION_BEAM           = 87968,
            SPELL_RELEASE_BEAM              = 87980,
            SPELL_FOCUSED_LASER_1           = 86956,
            SPELL_FOCUSED_LASER_2           = 87115,

            EVENT_TALK_1                    = 1,
            EVENT_MOVE_1,
            EVENT_TALK_2,
            EVENT_TALK_3,
            EVENT_SUMMON_SOLDIERS_1,
            EVENT_SHNOTTZ_TALK_1,
            EVENT_SUMMON_SOLDIERS_2,
            EVENT_TALK_4,
            EVENT_SHNOTTZ_TALK_2,
            EVENT_SHNOTTZ_TALK_3,
            EVENT_ACTIVATE_CRYSTAL,
            EVENT_RELEASE_BEAM,
            EVENT_RELEASE_COLOSSUS,
            EVENT_COLOSSUS_ATTACK,
            EVENT_SHNOTTZ_TALK_4,
            EVENT_ESCAPE,
            EVENT_TALK_5,
            EVENT_RUN,
            EVENT_DISAPPEAR,
            EVENT_RESET,
            EVENT_RESET_LANDSLIDE,
            EVENT_SHNOTTZ_CAST
        };

        void InitializeAI() override
        {
            events.ScheduleEvent(EVENT_RESET_LANDSLIDE, 1000);
            events.ScheduleEvent(EVENT_SHNOTTZ_CAST, 1000);
            Reset();
        }

        void Reset() override
        {
            me->SetVisible(true);

            DespawnCreature(ColossusGUID);
            DespawnCreature(ShnottzGUID);
            DespawnGO(CrystalGUID);
            DespawnCreatureContainer(SchnottzInfantry1);
            DespawnCreatureContainer(SchnottzInfantry2);
            DespawnCreatureContainer(FocusedLaserGUIDs);

            if (Creature* colossus = me->SummonCreature(NPC_OBSIDIAN_COLOSSUS, ObsidianColossusSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 20000))
            {
                colossus->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
                ColossusGUID = colossus->GetGUID();
            }

            if (Creature* shnottz = me->SummonCreature(NPC_COMMANDER_SCHNOTTZ, CommanderSchnottzSP))
                ShnottzGUID = shnottz->GetGUID();

            if (GameObject* crystal = me->SummonGameObject(GO_ULDUM_TEMPLE_CRYSTAL, CrystalSP))
            {
                crystal->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                CrystalGUID = crystal->GetGUID();
            }
        }

        void sQuestAccept(Player* player, Quest const* quest) override
        {
            if (quest->GetQuestId() == QUEST_FORTUNE_AND_GLORY)
            {
                me->setActive(true);
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                events.ScheduleEvent(EVENT_TALK_1, 3000);
            }
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_TALK_1:
                        Talk(0);
                        events.ScheduleEvent(EVENT_MOVE_1, 2000);
                        break;
                    case EVENT_MOVE_1:
                        me->GetMotionMaster()->MoveSplinePath(1);
                        events.ScheduleEvent(EVENT_TALK_2, me->GetSplineDuration());
                        break;
                    case EVENT_TALK_2:
                        Talk(1);
                        events.ScheduleEvent(EVENT_TALK_3, 3000);
                        break;
                    case EVENT_TALK_3:
                        Talk(2);
                        events.ScheduleEvent(EVENT_SUMMON_SOLDIERS_1, 3000);
                        break;
                    case EVENT_SUMMON_SOLDIERS_1:
                        for (uint8 i = 0; i < 10; i++)
                        {
                            if (Creature* soldier = me->SummonCreature(NPC_SHNOTTZ_RIFLEMAN, RiflemenSP[0][i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                            {
                                soldier->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                                soldier->SetReactState(REACT_DEFENSIVE);
                                SchnottzInfantry1.push_back(soldier->GetGUID());
                                soldier->GetMotionMaster()->MoveSplinePath(i + 1, false, false, 0.0f, false, true, true, false, 0.0f, me);
                                soldier->m_Events.AddEvent(new DelayEventSetEmote(soldier, EMOTE_STATE_READY_RIFLE), soldier->m_Events.CalculateTime(soldier->GetSplineDuration()));
                            }
                        }
                        events.ScheduleEvent(EVENT_SHNOTTZ_TALK_1, 2000);
                        break;
                    case EVENT_SHNOTTZ_TALK_1:
                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                        {
                            shnottz->InterruptNonMeleeSpells(true);
                            shnottz->SetFacingToObject(me);
                            shnottz->AI()->Talk(0);
                        }
                        events.ScheduleEvent(EVENT_SUMMON_SOLDIERS_2, 1000);
                        break;
                    case EVENT_SUMMON_SOLDIERS_2:
                        for (uint8 i = 0; i < 10; i++)
                        {
                            if (Creature* soldier = me->SummonCreature(NPC_SHNOTTZ_RIFLEMAN, RiflemenSP[1][i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                            {
                                soldier->SetReactState(REACT_DEFENSIVE);
                                SchnottzInfantry2.push_back(soldier->GetGUID());
                                soldier->GetMotionMaster()->MoveSplinePath(i + 11, false, false, 0.0f, false, true, true, false, 2.111848f);
                                soldier->m_Events.AddEvent(new DelayEventSetEmote(soldier, EMOTE_STATE_READY_RIFLE), soldier->m_Events.CalculateTime(soldier->GetSplineDuration()));
                            }
                        }
                        events.ScheduleEvent(EVENT_TALK_4, 3000);
                        break;
                    case EVENT_TALK_4:
                        Talk(3);
                        events.ScheduleEvent(EVENT_SHNOTTZ_TALK_2, 5000);
                        break;
                    case EVENT_SHNOTTZ_TALK_2:
                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                            shnottz->AI()->Talk(1);
                        events.ScheduleEvent(EVENT_SHNOTTZ_TALK_3, 3000);
                        break;
                    case EVENT_SHNOTTZ_TALK_3:
                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                            shnottz->AI()->Talk(1);
                        events.ScheduleEvent(EVENT_ACTIVATE_CRYSTAL, 3000);
                        break;
                    case EVENT_ACTIVATE_CRYSTAL:
                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                            shnottz->CastSpell(shnottz, SPELL_ACTIVATION_BEAM);

                        if (GameObject* crystal = ObjectAccessor::GetGameObject(*me, CrystalGUID))
                            crystal->SetGoState(GO_STATE_ACTIVE);

                        events.ScheduleEvent(EVENT_RELEASE_BEAM, 3000);
                        break;
                    case EVENT_RELEASE_BEAM:
                        if (Creature* bunny = me->SummonCreature(NPC_BUNNY, ReleaseBeamBunny, TEMPSUMMON_TIMED_DESPAWN, 5000))
                            bunny->CastSpell(bunny, SPELL_RELEASE_BEAM);

                        events.ScheduleEvent(EVENT_RELEASE_COLOSSUS, 4000);
                        break;
                    case EVENT_RELEASE_COLOSSUS:
                        if (Creature* colossus = ObjectAccessor::GetCreature(*me, ColossusGUID))
                        {
                            colossus->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            colossus->RemoveAllAuras();
                        }

                        events.ScheduleEvent(EVENT_COLOSSUS_ATTACK, 1000);
                        break;
                    case EVENT_COLOSSUS_ATTACK:
                        DespawnGO(CrystalGUID);

                        if (Creature* colossus = ObjectAccessor::GetCreature(*me, ColossusGUID))
                        {
                            me->SetFacingToObject(colossus);

                            colossus->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
                            colossus->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);

                            for (ObjectGuid guid : SchnottzInfantry2)
                            {
                                if (Creature* infantry = ObjectAccessor::GetCreature(*me, guid))
                                {
                                    if (guid == SchnottzInfantry2[0])
                                        infantry->AI()->Talk(0);

                                    infantry->SetReactState(REACT_AGGRESSIVE);
                                    infantry->AI()->AttackStart(colossus);
                                }
                            }
                        }

                        events.ScheduleEvent(EVENT_SHNOTTZ_TALK_4, 3000);
                        break;
                    case EVENT_SHNOTTZ_TALK_4:
                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                            shnottz->AI()->Talk(3);
                        events.ScheduleEvent(EVENT_ESCAPE, 3000);
                        break;
                    case EVENT_ESCAPE:
                        ActivateStatues();

                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                        {
                            shnottz->GetMotionMaster()->MoveSplinePath(1);
                            shnottz->DespawnOrUnsummon(shnottz->GetSplineDuration());

                            for (ObjectGuid guid : SchnottzInfantry1)
                            {
                                if (Creature* infantry = ObjectAccessor::GetCreature(*me, guid))
                                {
                                    infantry->GetMotionMaster()->MoveSplinePoint(infantry->GetHomePosition(), 0.0f, false, false, (Unit*)0, 0.0f, false, true);
                                    infantry->DespawnOrUnsummon(infantry->GetSplineDuration());
                                }
                            }
                        }

                        events.ScheduleEvent(EVENT_TALK_5, 3000);
                        break;
                    case EVENT_TALK_5:
                        Talk(4);
                        events.ScheduleEvent(EVENT_RUN, 1500);
                        break;
                    case EVENT_RUN:
                        me->GetMotionMaster()->MoveSplinePath(2);
                        events.ScheduleEvent(EVENT_DISAPPEAR, me->GetSplineDuration());
                        break;
                    case EVENT_DISAPPEAR:
                    {
                        std::list<GameObject*> landslides;
                        me->GetGameObjectListWithEntryInGrid(landslides, GO_LANDSLIDE, 400.0f);
                        for (GameObject* landslide : landslides)
                            landslide->SetGoState(GO_STATE_READY);

                        me->SetVisible(false);
                        events.ScheduleEvent(EVENT_RESET, 180000);
                        break;
                    }
                    case EVENT_RESET:
                    {
                        std::list<GameObject*> landslides;
                        me->GetGameObjectListWithEntryInGrid(landslides, GO_LANDSLIDE, 400.0f);
                        for (GameObject* landslide : landslides)
                            landslide->SetGoState(GO_STATE_ACTIVE);

                        Reset();

                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                        {
                            if (Creature* bunny = shnottz->FindNearestCreature(NPC_BUNNY, 20.0f))
                                shnottz->CastSpell(bunny, SPELL_BLUE_BEAM);
                        }

                        me->setActive(false);
                        me->DespawnOrUnsummon();
                        break;
                    }
                    case EVENT_RESET_LANDSLIDE:
                    {
                        std::list<GameObject*> landslides;
                        me->GetGameObjectListWithEntryInGrid(landslides, GO_LANDSLIDE, 400.0f);
                        for (GameObject* landslide : landslides)
                            landslide->SetGoState(GO_STATE_ACTIVE);

                        me->setActive(false);
                        break;
                    }
                    case EVENT_SHNOTTZ_CAST:
                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                        {
                            if (Creature* bunny = shnottz->FindNearestCreature(NPC_BUNNY, 20.0f))
                                shnottz->CastSpell(bunny, SPELL_BLUE_BEAM);
                        }
                        break;
                }
            }
        }

        void ActivateStatues()
        {
            std::list<Creature*> statues;
            me->GetCreatureListWithEntryInGrid(statues, NPC_PEREGRINE_STATUE, 400.0f);
            for (Creature* statue : statues)
            {
                float angle = frand(0.0f, 6.28f);
                float dist = frand(10.0f, 50.0f);
                Position pos = ObsidianColossusSP;
                pos.m_positionX += dist * cos(angle);
                pos.m_positionY += dist * sin(angle);
                if (Creature* laser = me->SummonCreature(NPC_FOCUSED_LASER, pos))
                {
                    laser->GetMotionMaster()->MoveRandom(30.0f, true);
                    laser->CastSpell(statue, SPELL_FOCUSED_LASER_1);
                    laser->CastSpell(statue, SPELL_FOCUSED_LASER_2);
                    FocusedLaserGUIDs.push_back(laser->GetGUID());
                }
            }
        }

        void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/) override
        {
            if (summoned->GetEntry() == NPC_OBSIDIAN_COLOSSUS)
                events.RescheduleEvent(EVENT_RESET, 1000);
        }

        void DoAction(int32 /*action*/) override
        {
            events.RescheduleEvent(EVENT_RESET, 1000);
        }

    private:
        ObjectGuid ColossusGUID;
        ObjectGuid ShnottzGUID;
        ObjectGuid CrystalGUID;
        GuidVector SchnottzInfantry1;
        GuidVector SchnottzInfantry2;
        GuidVector FocusedLaserGUIDs;
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new script_impl(creature);
    }
};

class npc_fortune_and_glory_obsidian_colossus : public CreatureScript
{
public:
    npc_fortune_and_glory_obsidian_colossus() : CreatureScript("npc_fortune_and_glory_obsidian_colossus") { }

    struct script_impl : public ScriptedAI
    {
        script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_FORCE_PUNCH           = 87988,
            SPELL_SHADOW_STORM          = 87990,
            SPELL_SWEEPING_ATTACK       = 87680,

            EVENT_FORCE_PUNCH           = 1,
            EVENT_SHADOW_STORM,
            EVENT_SWEEPING_ATTACK
        };

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_FORCE_PUNCH, 8000);
            events.ScheduleEvent(EVENT_SHADOW_STORM, 30000);
            events.ScheduleEvent(EVENT_SWEEPING_ATTACK, 3000);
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
                    case EVENT_FORCE_PUNCH:
                        DoCastVictim(SPELL_FORCE_PUNCH);
                        events.ScheduleEvent(EVENT_FORCE_PUNCH, urand(17000, 18000));
                        break;
                    case EVENT_SHADOW_STORM:
                        DoCastVictim(SPELL_SHADOW_STORM);
                        events.ScheduleEvent(EVENT_SHADOW_STORM, urand(50000, 60000));
                        break;
                    case EVENT_SWEEPING_ATTACK:
                        DoCastVictim(SPELL_SWEEPING_ATTACK);
                        events.ScheduleEvent(EVENT_SWEEPING_ATTACK, urand(10000, 13000));
                        break;
                }
            }
        }

        void EnterEvadeMode() override
        {
            if (me->IsSummon())
            {
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (Creature* harrison = summoner->ToCreature())
                        harrison->AI()->DoAction(0);
            }
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new script_impl(creature);
    }
};

class npc_fortune_and_glory_shnottz_rifleman : public CreatureScript
{
public:
    npc_fortune_and_glory_shnottz_rifleman() : CreatureScript("npc_fortune_and_glory_shnottz_rifleman") { }

    struct script_impl : public ScriptedAI
    {
        script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_SHOOT             = 84837,
            SPELL_BOMB              = 8858,

            EVENT_SHOOT             = 1,
            EVENT_BOMB
        };

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_SHOOT, 0);
            events.ScheduleEvent(EVENT_BOMB, urand(8000, 15000));
        }

        void AttackStart(Unit* who) override
        {
            me->GetMotionMaster()->MoveChase(who, 25.0f);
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
                    case EVENT_SHOOT:
                        DoCastVictim(SPELL_SHOOT);
                        events.ScheduleEvent(EVENT_SHOOT, urand(3000, 4000));
                        break;
                    case EVENT_BOMB:
                        DoCastVictim(SPELL_BOMB);
                        events.ScheduleEvent(EVENT_BOMB, urand(8000, 15000));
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
        return new script_impl(creature);
    }
};

const Position CofferShieldPos = { -9300.677f, 463.7604f, 230.2726f, 0.0f };

const Position CofferSparkePositions[8] =
{
    { -9299.951f, 461.1597f, 246.3425f, 0.0f },
    { -9300.955f, 464.4705f, 244.3503f, 0.0f },
    { -9297.505f, 460.7118f, 244.1768f, 0.0f },
    { -9298.205f, 464.8455f, 244.3679f, 0.0f },
    { -9301.382f, 465.1858f, 246.3047f, 0.0f },
    { -9302.451f, 461.0174f, 244.1825f, 0.0f },
    { -9297.723f, 467.3958f, 244.6835f, 0.0f },
    { -9300.926f, 467.5347f, 246.1070f, 0.0f }
};

const Position ShnottzExitBalloonPos = { -9301.413f, 488.5558f, 254.4092f, 0.0f };
const Position ShnottzMovePos = { -9299.981f, 497.6823f, 242.8615f, 0.0f };
const Position BranJumpPos[3] =
{
    { -9300.93f, 464.344f, 249.84f, 0.0f },
    { -9304.9f, 464.59f, 242.817f, 0.0f },
    { -9303.054f, 475.3611f, 242.896f, 1.658063f }
};

const Position DragonsLandPos[2] =
{
    { -9324.68f, 436.476f, 242.792f, 0.0f },
    { -9273.41f, 443.385f, 242.918f, 0.0f }
};

const Position BranMovePos = { -9303.054f, 475.3611f, 242.896f, 0.0f };

const Position PlayerTeleportPos = { -9300.036f, 430.543f, 242.795f, 4.717f };

const GOPosition CofferPos = { -9299.951f, 464.1458f, 246.163f, 3.150327f, 0.0f, 0.0f, -0.9999905f, 0.00436732f };
const GOPosition GroundRunePos = { -9300.243f, 464.1302f, 242.9043f, 1.570796f, 0.0f, 0.0f, 0.7071066f, 0.7071069f };

const Position FocusBunnyPos = { -9299.8798f, 464.557f, 246.914f, 0.0f };

enum
{
    SPELL_SUMMON_CAMERA_BUNNY           = 94270,
    SPELL_RIDE_CAMERA                   = 52391,
    SPELL_TELEPORT_CAMERA_01            = 94279,
    SPELL_SUMMON_CLONE                  = 94273,
    SPELL_SUMMON_HARRISON               = 94276,
    SPELL_MIRROR_IMAGE_AURA             = 93996,
    SPELL_INVISIBLE_BEAM                = 86822,
    SPELL_SUMMONER_FADE_TO_BLACK        = 94044,
    SPELL_TELEPORT_CAMERA_02            = 94287,
    SPELL_TELEPORT_ACTOR                = 94291,
    SPELL_SUMMON_SHNOTTZ_BALLOON        = 94332,
    SPELL_SUMMON_MENACING_EMISSARY_1    = 94333,
    SPELL_SUMMON_MENACING_EMISSARY_2    = 94334,
    SPELL_SUMMON_BRANN_BUNNY            = 94352,
    SPELL_SUMMON_COFFER_BUNNY           = 94363,
    SPELL_SUMMON_SHNOTTZ                = 94395,
    SPELL_COFFER_SPARKLE                = 94330,
    SPELL_RIDE_CAMERA_SEAT_2            = 98709,
    SPELL_LIGHTNING_IMPACT_STATE        = 93021,
    SPELL_BANISH_STATE_SMALL_YELLOW     = 94424,
    SPELL_RIDE_CAMERA_SEAT_3            = 98707,
    SPELL_COFFER_ACTIVATION_VISUAL      = 94503,
    SPELL_BANISH_STATE_LARGE_YELLOW     = 94368,
    SPELL_COFFER_OF_PROMISE_BEAM        = 94392,
    SPELL_PERMANENT_FEIGN_DEATH         = 29266,
    SPELL_YELLOW_BANISH_STATE           = 94501,
    SPELL_COFFER_BEAM_DEATH             = 94426,
    SPELL_BRAN_TRANSFORM                = 94434,
    SPELL_BRAWLER_PARTS_00              = 87706,
    SPELL_BRAWLER_PARTS_01              = 87708,
    SPELL_BRAWLER_PARTS_02              = 87711,
    SPELL_BLOOD_EVERYWHERE              = 80701,
    SPELL_SHNOTTZ_TO_SKELETON_TRANSFORM = 94433,

    NPC_ULDUM_CAMERA_BUNNY_13           = 50403,
    NPC_CLONED_IMAGE                    = 50626,
    NPC_TEMPLE_OF_ULDUM_HARRISON_JONES  = 49460,
    NPC_TOTALLY_GENERIC_BUNNY           = 32520,
    NPC_COFFER_SHIELD                   = 49197,
    NPC_MENACING_EMISSARY_1             = 50077,
    NPC_MENACING_EMISSARY_2             = 50078,
    NPC_COMMANDER_SHNOTTZ               = 49466,
    NPC_SHNOTTZ_HOT_AIR_BALLOON         = 50076,
    NPC_COFFER_SPARKLE_BUNNY            = 32520,
    NPC_COFFER_BUNNY                    = 51187,
    NPC_BRAN_BRONZEBEARD                = 51174,

    GO_COFFER_OF_PROMISE                = 205939,
    GO_TITAN_GROUNDRUNE                 = 207278,

    EVENT_START_TEMPLE_OF_ULDUM_EVENT   = 1,
    EVENT_START_PATH,
    EVENT_FADE_TO_BLACK,
    EVENT_TELEPORT_1,
    EVENT_FOCUS_GENERIC_BUNNY,
    EVENT_PATH_2,
    EVENT_HARISSON_KNEEL,
    EVENT_PATH_3,
    EVENT_HARRISON_STAND,
    EVENT_HARRISON_PATH_3,
    EVENT_PLAYER_PATH_3,
    EVENT_SUMMON_SHNOTTZ,
    EVENT_SHOW_COFFER,
    EVENT_COFFER_SPARKLES,
    EVENT_HARRISON_TALK_2,
    EVENT_HARRISON_TALK_3,
    EVENT_FOCUS_SHNOTTZ_1,
    EVENT_SHNOTTZ_TALK_1,
    EVENT_SHNOTTZ_TALK_2,
    EVENT_SHNOTTZ_JUMP,
    EVENT_BALLOON_MOVE_AWAY,
    EVENT_SHNOTTZ_TALK_3,
    EVENT_SHNOTTZ_TALK_4,
    EVENT_SHNOTTZ_TALK_5,
    EVENT_SHNOTTZ_TALK_6,
    EVENT_HARRISON_TALK_4,
    EVENT_SHNOTTZ_TALK_7,
    EVENT_SHNOTTZ_TALK_8,
    EVENT_SHNOTTZ_TALK_9,
    EVENT_BRAN_TALK_1,
    EVENT_SHNOTTZ_TALK_10,
    EVENT_COFFER_SMALL_YELLOW_EFFECT,
    EVENT_FOCUS_SHNOTTZ_2,
    EVENT_SHNOTTZ_MOVE,
    EVENT_DRAGONS_LAND,
    EVENT_HARRISON_TALK_5,
    EVENT_SHNOTTZ_YELL,
    EVENT_COFFER_ACTIVATION_BEAM,
    EVENT_KILL_DRAGONS,
    EVENT_KILL_SHNOTTZ,
    EVENT_BRAN_TRANSFORM,
    EVENT_BRAN_JUMP,
    EVENT_BRAN_TALK_2,
    EVENT_BRAN_MOVE,
    EVENT_BRAN_TALK_3,
    EVENT_FINISH
};

class npc_temple_of_uldum_camera : public CreatureScript
{
public:
    npc_temple_of_uldum_camera() : CreatureScript("npc_temple_of_uldum_camera") { }

    struct script_impl : public ScriptedAI
    {
        script_impl(Creature* creature) : ScriptedAI(creature), initial(true) { }

        void IsSummonedBy(Unit* summoner) override
        {
            if (summoner->GetTypeId() != TYPEID_PLAYER)
            {
                me->DespawnOrUnsummon();
                return;
            }

            me->SetCanFly(true);
            me->SetDisableGravity(true);
            me->setActive(true);
            me->SetSpeed(MOVE_FLIGHT, 0.8f);

            me->SetPhaseMask(2, true);
            PlayerGUID = summoner->GetGUID();
            events.ScheduleEvent(EVENT_START_TEMPLE_OF_ULDUM_EVENT, 100);
        }

        void JustSummoned(Creature* summoned) override
        {
            switch (summoned->GetEntry())
            {
                case NPC_CLONED_IMAGE:
                    if (Player* player = ObjectAccessor::GetPlayer(*me, PlayerGUID))
                    {
                        player->CastSpell(summoned, SPELL_MIRROR_IMAGE_AURA, true);
                        if (Item* item = player->GetItemByPos(EQUIPMENT_SLOT_MAINHAND))
                            summoned->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, item->GetEntry());
                        if (Item* item = player->GetItemByPos(EQUIPMENT_SLOT_OFFHAND))
                            summoned->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 1, item->GetEntry());
                        if (Item* item = player->GetItemByPos(EQUIPMENT_SLOT_RANGED))
                            summoned->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 2, item->GetEntry());
                    }

                    CloneGUID = summoned->GetGUID();
                    summoned->GetMotionMaster()->MoveSplinePath(1);
                    break;
                case NPC_TEMPLE_OF_ULDUM_HARRISON_JONES:
                    HarrisonJonesGUID = summoned->GetGUID();
                    summoned->GetMotionMaster()->MoveSplinePath(1);
                    break;
                case NPC_COFFER_SHIELD:
                    summoned->SetCanFly(true);
                    summoned->SetDisableGravity(true);
                    CofferShieldGUID = summoned->GetGUID();
                    break;
                case NPC_SHNOTTZ_HOT_AIR_BALLOON:
                    summoned->SetCanFly(true);
                    summoned->SetDisableGravity(true);
                    BalloonGUID = summoned->GetGUID();
                    summoned->GetMotionMaster()->MoveSplinePath(1, true, false, 3.0f);
                    summoned->setActive(true);
                    break;
                case NPC_MENACING_EMISSARY_1:
                    summoned->SetCanFly(true);
                    summoned->SetDisableGravity(true);
                    DragonGUID[0] = summoned->GetGUID();
                    summoned->GetMotionMaster()->MoveSplinePath(1, true, false, 3.0f);
                    summoned->setActive(true);
                    break;
                case NPC_MENACING_EMISSARY_2:
                    summoned->SetCanFly(true);
                    summoned->SetDisableGravity(true);
                    DragonGUID[1] = summoned->GetGUID();
                    summoned->GetMotionMaster()->MoveSplinePath(1, true, false, 3.0f);
                    summoned->setActive(true);
                    break;
                case NPC_COMMANDER_SHNOTTZ:
                    summoned->setActive(true);

                    if (Creature* balloon = ObjectAccessor::GetCreature(*me, BalloonGUID))
                        summoned->m_Events.AddEvent(new DelayEventCastSpell(summoned, SPELL_RIDE_CAMERA, balloon->GetGUID()), summoned->m_Events.CalculateTime(500));

                    ShnottzGUID = summoned->GetGUID();
                    break;
                case NPC_BRAN_BRONZEBEARD:
                    BranGUID = summoned->GetGUID();
                    break;
                case NPC_COFFER_BUNNY:
                    CofferBunnyGUID = summoned->GetGUID();
                    break;
                case NPC_TOTALLY_GENERIC_BUNNY:
                    GenericBunnyGUID = summoned->GetGUID();
                    break;
            }

            summoned->SetPhaseMask(2, true);
            summoned->SetCustomVisibility(CUSTOM_VISIBILITY_SEER | CUSTOM_VISIBILITY_CREATURE, PlayerGUID);
        }

        void JustSummonedGO(GameObject* go) override
        {
            go->SetCustomVisibility(CUSTOM_VISIBILITY_SEER | CUSTOM_VISIBILITY_CREATURE, PlayerGUID);
        }

        void PassengerBoarded(Unit* who, int8 /*seat*/, bool enter) override
        {
            if (enter)
            {
                if (initial)
                {
                    initial = false;

                    if (Creature* clone = ObjectAccessor::GetCreature(*me, CloneGUID))
                        DoCast(clone, SPELL_INVISIBLE_BEAM);

                    events.Reset();
                    events.ScheduleEvent(EVENT_START_PATH, 100);
                }
                else
                    events.CancelEvent(EVENT_FINISH);
            }
            else
                events.ScheduleEvent(EVENT_FINISH, 500);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_START_TEMPLE_OF_ULDUM_EVENT:
                        if (Player* player = ObjectAccessor::GetPlayer(*me, PlayerGUID))
                        {
                            me->CastSpell(me, SPELL_SUMMON_CLONE, true);
                            me->CastSpell(me, SPELL_SUMMON_HARRISON, true);
                            player->CastSpell(me, SPELL_RIDE_CAMERA, true);
                            me->CastSpell(me, SPELL_TELEPORT_CAMERA_01);
                        }
                        break;
                    case EVENT_START_PATH:
                        me->GetMotionMaster()->MoveSplinePath(1, true);
                        events.ScheduleEvent(EVENT_FADE_TO_BLACK, 6000);
                        break;
                    case EVENT_FADE_TO_BLACK:
                        DoCast(SPELL_SUMMONER_FADE_TO_BLACK);
                        events.ScheduleEvent(EVENT_TELEPORT_1, 2500);
                        break;
                    case EVENT_TELEPORT_1:
                        if (Creature* clone = ObjectAccessor::GetCreature(*me, CloneGUID))
                        {
                            clone->StopMoving();
                            clone->CastSpell(clone, SPELL_TELEPORT_ACTOR);
                        }

                        if (Creature* harrison = ObjectAccessor::GetCreature(*me, HarrisonJonesGUID))
                        {
                            harrison->StopMoving();
                            harrison->CastSpell(harrison, SPELL_TELEPORT_ACTOR);
                        }

                        me->SummonCreature(NPC_COFFER_SHIELD, CofferShieldPos);

                        DoCast(SPELL_TELEPORT_CAMERA_02);

                        events.ScheduleEvent(EVENT_FOCUS_GENERIC_BUNNY, 100);
                        break;
                    case EVENT_FOCUS_GENERIC_BUNNY:
                        if (Creature* bunny = me->SummonCreature(NPC_TOTALLY_GENERIC_BUNNY, FocusBunnyPos))
                            DoCast(bunny, SPELL_INVISIBLE_BEAM);

                        events.ScheduleEvent(EVENT_PATH_2, 3500);
                        break;
                    case EVENT_PATH_2:
                        if (Creature* clone = ObjectAccessor::GetCreature(*me, CloneGUID))
                            clone->GetMotionMaster()->MoveSplinePath(2);

                        if (Creature* harrison = ObjectAccessor::GetCreature(*me, HarrisonJonesGUID))
                            harrison->GetMotionMaster()->MoveSplinePath(2);

                        me->GetMotionMaster()->MoveSplinePath(2, true);
                        events.ScheduleEvent(EVENT_HARISSON_KNEEL, 17000);
                        break;
                    case EVENT_HARISSON_KNEEL:
                        if (Creature* harrison = ObjectAccessor::GetCreature(*me, HarrisonJonesGUID))
                            harrison->SetStandState(UNIT_STAND_STATE_KNEEL);

                        events.ScheduleEvent(EVENT_PATH_3, 4000);
                        break;
                    case EVENT_PATH_3:
                        if (Creature* harrison = ObjectAccessor::GetCreature(*me, HarrisonJonesGUID))
                            harrison->AI()->Talk(0, PlayerGUID, true);

                        me->GetMotionMaster()->MoveSplinePath(3, true);
                        events.ScheduleEvent(EVENT_HARRISON_STAND, 1000);
                        break;
                    case EVENT_HARRISON_STAND:
                        if (Creature* harrison = ObjectAccessor::GetCreature(*me, HarrisonJonesGUID))
                            harrison->SetStandState(UNIT_STAND_STATE_STAND);

                        events.ScheduleEvent(EVENT_HARRISON_PATH_3, 1000);
                        break;
                    case EVENT_HARRISON_PATH_3:
                        if (Creature* harrison = ObjectAccessor::GetCreature(*me, HarrisonJonesGUID))
                            harrison->GetMotionMaster()->MoveSplinePath(3, false, true);

                        events.ScheduleEvent(EVENT_PLAYER_PATH_3, 4000);
                        break;
                    case EVENT_PLAYER_PATH_3:
                        if (Creature* clone = ObjectAccessor::GetCreature(*me, CloneGUID))
                            clone->GetMotionMaster()->MoveSplinePath(3, false, true);

                        events.ScheduleEvent(EVENT_SUMMON_SHNOTTZ, 8000);
                        break;
                    case EVENT_SUMMON_SHNOTTZ:
                        DoCast(SPELL_SUMMON_SHNOTTZ_BALLOON);
                        DoCast(SPELL_SUMMON_SHNOTTZ);
                        DoCast(SPELL_SUMMON_MENACING_EMISSARY_1);
                        DoCast(SPELL_SUMMON_MENACING_EMISSARY_2);
                        DoCast(SPELL_SUMMON_BRANN_BUNNY);
                        DoCast(SPELL_SUMMON_COFFER_BUNNY);
                        events.ScheduleEvent(EVENT_SHOW_COFFER, 5000);
                        break;
                    case EVENT_SHOW_COFFER:
                        DespawnCreature(CofferShieldGUID);

                        if (GameObject* coffer = me->SummonGameObject(GO_COFFER_OF_PROMISE, CofferPos))
                            CofferGUID = coffer->GetGUID();

                        if (GameObject* runes = me->SummonGameObject(GO_TITAN_GROUNDRUNE, GroundRunePos))
                            GroundrunesGUID = runes->GetGUID();

                        for (uint8 i = 0; i < 8; i++)
                        {
                            if (Creature* sparkle = me->SummonCreature(NPC_COFFER_SPARKLE_BUNNY, CofferSparkePositions[i]))
                            {
                                sparkle->CastSpell(sparkle, SPELL_COFFER_SPARKLE);
                                CofferSparkles.push_back(sparkle->GetGUID());
                            }
                        }

                        events.ScheduleEvent(EVENT_COFFER_SPARKLES, 3000);
                        events.ScheduleEvent(EVENT_HARRISON_TALK_2, 1000);
                        break;
                    case EVENT_COFFER_SPARKLES:
                        for (ObjectGuid guid : CofferSparkles)
                        {
                            if (Creature* sparkle = ObjectAccessor::GetCreature(*me, guid))
                                sparkle->CastSpell(sparkle, SPELL_COFFER_SPARKLE);
                        }
                        events.ScheduleEvent(EVENT_COFFER_SPARKLES, 3000);
                        break;
                    case EVENT_HARRISON_TALK_2:
                        if (Creature* harrison = ObjectAccessor::GetCreature(*me, HarrisonJonesGUID))
                            harrison->AI()->Talk(1, PlayerGUID, true);

                        events.ScheduleEvent(EVENT_HARRISON_TALK_3, 4000);
                        break;
                    case EVENT_HARRISON_TALK_3:
                        if (Creature* harrison = ObjectAccessor::GetCreature(*me, HarrisonJonesGUID))
                            harrison->AI()->Talk(2, PlayerGUID, true);

                        events.ScheduleEvent(EVENT_FOCUS_SHNOTTZ_1, 6000);
                        break;
                    case EVENT_FOCUS_SHNOTTZ_1:
                        if (Creature* harrison = ObjectAccessor::GetCreature(*me, HarrisonJonesGUID))
                            harrison->SetFacingTo(2.094395f);

                        if (Creature* clone = ObjectAccessor::GetCreature(*me, CloneGUID))
                            clone->SetFacingTo(1.32645f);

                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                            DoCast(shnottz, SPELL_INVISIBLE_BEAM);

                        if (Player* player = ObjectAccessor::GetPlayer(*me, PlayerGUID))
                            player->CastSpell(me, SPELL_RIDE_CAMERA_SEAT_2, true);

                        events.ScheduleEvent(EVENT_SHNOTTZ_TALK_1, 3000);
                        break;
                    case EVENT_SHNOTTZ_TALK_1:
                        if (Creature* balloon = ObjectAccessor::GetCreature(*me, BalloonGUID))
                            balloon->GetMotionMaster()->MoveSplinePath(2, true, false, 2.0f);

                        for (uint8 i = 0; i < 2; i++)
                            if (Creature* dragon = ObjectAccessor::GetCreature(*me, DragonGUID[i]))
                                dragon->GetMotionMaster()->MoveSplinePath(2, true);

                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                            shnottz->AI()->Talk(0, PlayerGUID, true);

                        events.ScheduleEvent(EVENT_SHNOTTZ_TALK_2, 5000);
                        break;
                    case EVENT_SHNOTTZ_TALK_2:
                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                            shnottz->AI()->Talk(1, PlayerGUID, true);

                        events.ScheduleEvent(EVENT_SHNOTTZ_JUMP, 8000);
                        break;
                    case EVENT_SHNOTTZ_JUMP:
                        if (Player* player = ObjectAccessor::GetPlayer(*me, PlayerGUID))
                            player->CastSpell(me, SPELL_RIDE_CAMERA, true);

                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                            shnottz->ExitVehicle(&ShnottzExitBalloonPos);

                        me->GetMotionMaster()->MoveSplinePath(4, true, false, 3.0f);
                        events.ScheduleEvent(EVENT_BALLOON_MOVE_AWAY, 1000);
                        break;
                    case EVENT_BALLOON_MOVE_AWAY:
                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                            shnottz->GetMotionMaster()->MoveFall();

                        if (Creature* balloon = ObjectAccessor::GetCreature(*me, BalloonGUID))
                        {
                            balloon->GetMotionMaster()->MoveSplinePath(3, true, false, 4.0f);
                            balloon->DespawnOrUnsummon(balloon->GetSplineDuration());
                        }

                        events.ScheduleEvent(EVENT_SHNOTTZ_TALK_3, 1000);
                        break;
                    case EVENT_SHNOTTZ_TALK_3:
                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                        {
                            shnottz->SetFacingTo(4.836185f);
                            shnottz->AI()->Talk(2, PlayerGUID, true);
                        }

                        events.ScheduleEvent(EVENT_SHNOTTZ_TALK_4, 5000);
                        break;
                    case EVENT_SHNOTTZ_TALK_4:
                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                            shnottz->AI()->Talk(3, PlayerGUID, true);

                        events.ScheduleEvent(EVENT_SHNOTTZ_TALK_5, 7000);
                        break;
                    case EVENT_SHNOTTZ_TALK_5:
                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                            shnottz->AI()->Talk(4, PlayerGUID, true);

                        events.ScheduleEvent(EVENT_SHNOTTZ_TALK_6, 5000);
                        break;
                    case EVENT_SHNOTTZ_TALK_6:
                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                            shnottz->AI()->Talk(5, PlayerGUID, true);

                        events.ScheduleEvent(EVENT_HARRISON_TALK_4, 5000);
                        break;
                    case EVENT_HARRISON_TALK_4:
                        if (Creature* harrison = ObjectAccessor::GetCreature(*me, HarrisonJonesGUID))
                            harrison->AI()->Talk(3, PlayerGUID, true);

                        events.ScheduleEvent(EVENT_SHNOTTZ_TALK_7, 5000);
                        break;
                    case EVENT_SHNOTTZ_TALK_7:
                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                            shnottz->AI()->Talk(6, PlayerGUID, true);

                        events.ScheduleEvent(EVENT_SHNOTTZ_TALK_8, 6000);
                        break;
                    case EVENT_SHNOTTZ_TALK_8:
                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                            shnottz->AI()->Talk(7, PlayerGUID, true);

                        events.ScheduleEvent(EVENT_SHNOTTZ_TALK_9, 7000);
                        break;
                    case EVENT_SHNOTTZ_TALK_9:
                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                            shnottz->AI()->Talk(8, PlayerGUID, true);

                        events.ScheduleEvent(EVENT_BRAN_TALK_1, 3000);
                        break;
                    case EVENT_BRAN_TALK_1:
                        me->GetMotionMaster()->MoveSplinePath(5, true, 0.0f, 3.0f);

                        if (Creature* bran = ObjectAccessor::GetCreature(*me, BranGUID))
                            bran->AI()->Talk(0, PlayerGUID, true);

                        if (Creature* coffer = ObjectAccessor::GetCreature(*me, CofferBunnyGUID))
                            coffer->CastSpell(coffer, SPELL_LIGHTNING_IMPACT_STATE);

                        events.ScheduleEvent(EVENT_SHNOTTZ_TALK_10, 3000);
                        break;
                    case EVENT_SHNOTTZ_TALK_10:
                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                            shnottz->AI()->Talk(9, PlayerGUID, true);

                        events.ScheduleEvent(EVENT_COFFER_SMALL_YELLOW_EFFECT, 2000);
                        break;
                    case EVENT_COFFER_SMALL_YELLOW_EFFECT:
                        if (Creature* coffer = ObjectAccessor::GetCreature(*me, CofferBunnyGUID))
                            coffer->CastSpell(coffer, SPELL_BANISH_STATE_SMALL_YELLOW);

                        events.ScheduleEvent(EVENT_FOCUS_SHNOTTZ_2, 3000);
                        break;
                    case EVENT_FOCUS_SHNOTTZ_2:
                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                            shnottz->AI()->Talk(10, PlayerGUID, true);

                        if (Player* player = ObjectAccessor::GetPlayer(*me, PlayerGUID))
                            player->CastSpell(me, SPELL_RIDE_CAMERA_SEAT_2, true);

                        if (Creature* dragon = ObjectAccessor::GetCreature(*me, DragonGUID[0]))
                            dragon->GetMotionMaster()->MoveSplinePath(3, true, false, 0.0f, false, true, true, false, 0.8901179f);

                        if (Creature* dragon = ObjectAccessor::GetCreature(*me, DragonGUID[1]))
                            dragon->GetMotionMaster()->MoveSplinePath(3, true, false, 0.0f, false, true, true, false, 2.356194f);

                        events.ScheduleEvent(EVENT_SHNOTTZ_MOVE, 5000);
                        break;
                    case EVENT_SHNOTTZ_MOVE:
                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                            shnottz->GetMotionMaster()->MoveSplinePoint(ShnottzMovePos, 0.0f, true, false, (Unit*)0, 4.747295f);

                        events.ScheduleEvent(EVENT_DRAGONS_LAND, 2000);
                        break;
                    case EVENT_DRAGONS_LAND:
                        for (uint8 i = 0; i < 2; i++)
                            if (Creature* dragon = ObjectAccessor::GetCreature(*me, DragonGUID[i]))
                                dragon->GetMotionMaster()->MoveLand(0, DragonsLandPos[i]);

                        events.ScheduleEvent(EVENT_HARRISON_TALK_5, 2000);
                        break;
                    case EVENT_HARRISON_TALK_5:
                        if (Creature* harrison = ObjectAccessor::GetCreature(*me, HarrisonJonesGUID))
                            harrison->AI()->Talk(4, PlayerGUID, true);

                        events.ScheduleEvent(EVENT_SHNOTTZ_YELL, 2000);
                        break;
                    case EVENT_SHNOTTZ_YELL:
                        if (Player* player = ObjectAccessor::GetPlayer(*me, PlayerGUID))
                            player->CastSpell(me, SPELL_RIDE_CAMERA_SEAT_3, true);

                        me->GetMotionMaster()->MoveSplinePath(6, true, false, 3.0f);

                        if (Creature* coffer = ObjectAccessor::GetCreature(*me, CofferBunnyGUID))
                        {
                            coffer->RemoveAllAuras();
                            coffer->CastSpell(coffer, SPELL_COFFER_ACTIVATION_VISUAL);
                        }

                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                            shnottz->AI()->Talk(11, PlayerGUID, true);

                        events.ScheduleEvent(EVENT_COFFER_ACTIVATION_BEAM, 3000);
                        break;
                    case EVENT_COFFER_ACTIVATION_BEAM:
                        if (Creature* harrison = ObjectAccessor::GetCreature(*me, HarrisonJonesGUID))
                            harrison->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_COWER);

                        if (Creature* clone = ObjectAccessor::GetCreature(*me, CloneGUID))
                            clone->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_COWER);

                        if (Creature* coffer = ObjectAccessor::GetCreature(*me, CofferBunnyGUID))
                        {
                            coffer->CastSpell(coffer, SPELL_COFFER_OF_PROMISE_BEAM);
                            coffer->CastSpell(coffer, SPELL_BANISH_STATE_LARGE_YELLOW);
                        }

                        events.ScheduleEvent(EVENT_KILL_DRAGONS, 2000);
                        break;
                    case EVENT_KILL_DRAGONS:
                        for (uint8 i = 0; i < 2; i++)
                            if (Creature* dragon = ObjectAccessor::GetCreature(*me, DragonGUID[i]))
                                dragon->CastSpell(dragon, SPELL_PERMANENT_FEIGN_DEATH);

                        events.ScheduleEvent(EVENT_KILL_SHNOTTZ, 2000);
                        break;
                    case EVENT_KILL_SHNOTTZ:
                        for (uint8 i = 0; i < 2; i++)
                            if (Creature* dragon = ObjectAccessor::GetCreature(*me, DragonGUID[i]))
                                dragon->CastSpell(dragon, SPELL_COFFER_BEAM_DEATH);

                        if (Creature* shnottz = ObjectAccessor::GetCreature(*me, ShnottzGUID))
                        {
                            shnottz->AI()->Talk(12, PlayerGUID, true);
                            shnottz->CastSpell(shnottz, SPELL_PERMANENT_FEIGN_DEATH);
                            shnottz->CastSpell(shnottz, SPELL_COFFER_BEAM_DEATH);
                            shnottz->CastSpell(shnottz, SPELL_BRAWLER_PARTS_00);
                            shnottz->CastSpell(shnottz, SPELL_BRAWLER_PARTS_01);
                            shnottz->CastSpell(shnottz, SPELL_BRAWLER_PARTS_02);
                            shnottz->CastSpell(shnottz, SPELL_BLOOD_EVERYWHERE);
                            shnottz->CastSpell(shnottz, SPELL_SHNOTTZ_TO_SKELETON_TRANSFORM);
                        }

                        events.ScheduleEvent(EVENT_BRAN_TRANSFORM, 3000);
                        break;
                    case EVENT_BRAN_TRANSFORM:
                        if (Creature* harrison = ObjectAccessor::GetCreature(*me, HarrisonJonesGUID))
                        {
                            harrison->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                            harrison->SetFacingTo(4.852015f);
                        }

                        if (Creature* clone = ObjectAccessor::GetCreature(*me, CloneGUID))
                        {
                            clone->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                            clone->SetFacingTo(4.118977f);
                        }

                        if (Player* player = ObjectAccessor::GetPlayer(*me, PlayerGUID))
                            player->CastSpell(me, SPELL_RIDE_CAMERA, true);

                        if (Creature* bran = ObjectAccessor::GetCreature(*me, BranGUID))
                        {
                            DoCast(bran, SPELL_INVISIBLE_BEAM);
                            bran->CastSpell(bran, SPELL_BRAN_TRANSFORM);
                        }

                        events.ScheduleEvent(EVENT_BRAN_JUMP, 1000);
                        break;
                    case EVENT_BRAN_JUMP:
                        if (Creature* bran = ObjectAccessor::GetCreature(*me, BranGUID))
                            bran->GetMotionMaster()->MoveJump(BranJumpPos[1], 20.0f, 10.0f);

                        events.ScheduleEvent(EVENT_BRAN_TALK_2, 2000);
                        break;
                    case EVENT_BRAN_TALK_2:
                        if (Creature* bran = ObjectAccessor::GetCreature(*me, BranGUID))
                            bran->AI()->Talk(1, PlayerGUID, true);

                        events.ScheduleEvent(EVENT_BRAN_MOVE, 1000);
                        break;
                    case EVENT_BRAN_MOVE:
                        if (Creature* bran = ObjectAccessor::GetCreature(*me, BranGUID))
                            bran->GetMotionMaster()->MoveSplinePoint(BranMovePos);

                        events.ScheduleEvent(EVENT_BRAN_TALK_3, 6000);
                        break;
                    case EVENT_BRAN_TALK_3:
                        if (Creature* bran = ObjectAccessor::GetCreature(*me, BranGUID))
                            bran->AI()->Talk(2, PlayerGUID, true);

                        me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_SUMMONER_FADE_TO_BLACK, me->GetGUID()), me->m_Events.CalculateTime(5000));
                        events.ScheduleEvent(EVENT_FINISH, 7000);
                        break;
                    case EVENT_FINISH:
                        events.Reset();

                        if (Player* player = ObjectAccessor::GetPlayer(*me, PlayerGUID))
                        {
                            player->KilledMonsterCredit(49204);
                            player->NearTeleportTo(PlayerTeleportPos);
                        }

                        me->DespawnOrUnsummon();
                        break;
                }
            }
        }

        void OnCharmed(bool apply) override { }

        void OnDespawn() override
        {
            DespawnCreature(GenericBunnyGUID);
            DespawnCreature(CloneGUID);
            DespawnCreature(HarrisonJonesGUID);
            DespawnCreature(CofferShieldGUID);
            DespawnCreature(BalloonGUID);
            DespawnCreature(CofferBunnyGUID);
            DespawnCreature(DragonGUID[0]);
            DespawnCreature(DragonGUID[1]);
            DespawnCreature(BranGUID);
            DespawnCreature(ShnottzGUID);
            DespawnCreatureContainer(CofferSparkles);
            DespawnGO(CofferGUID);
            DespawnGO(GroundrunesGUID);
        }

    private:
        bool initial;
        ObjectGuid PlayerGUID;
        ObjectGuid CloneGUID;
        ObjectGuid HarrisonJonesGUID;
        ObjectGuid CofferShieldGUID;
        ObjectGuid CofferGUID;
        ObjectGuid GroundrunesGUID;
        ObjectGuid BalloonGUID;
        ObjectGuid ShnottzGUID;
        ObjectGuid DragonGUID[2];
        ObjectGuid CofferBunnyGUID;
        ObjectGuid BranGUID;
        ObjectGuid GenericBunnyGUID;
        GuidVector CofferSparkles;
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new script_impl(creature);
    }
};

const GOPosition DebrisPos = { -9153.33f, -1464.13f, -128.637f, 2.33003f, 0.0f, 0.0f, 0.9187937f, 0.3947381f };

const GOPosition FallingDebrisPos[3] = 
{
    { -9152.13f, -1590.93f, -62.0f, 2.330027f, 0.0f, 0.0f, 0.9187937f, 0.3947381f },
    { -9289.53f, -1661.03f, -62.0f, 2.330027f, 0.0f, 0.0f, 0.9187937f, 0.3947381f },
    { -9286.99f, -1444.57f, -62.0f, 2.330027f, 0.0f, 0.0f, 0.9187937f, 0.3947381f }
};

const Position TTBPlayerTeleportPos = { -9154.09f, -1541.26f, -170.9103f, 1.48353f };

const Position HarrisonRopeBunnyPos[2] =
{
    { -9167.71f, -1473.44f, -143.1537f, 0.0f },
    { -9169.55f, -1475.93f, -143.9750f, 0.0f }
};

const GOPosition WatcherHeadPos = { -9120.21f, -1523.47f, -166.919f, 4.607672f, 0.0f, 0.0f, -0.743144f, 0.6691315f };
const GOPosition DustCloudPos = { -9137.93f, -1491.24f, -182.716f, 4.398232f, 0.0f, 0.0f, -0.8090162f, 0.5877863f };
const GOPosition StatueDebrisPos = { -9153.42f, -1479.5f, -178.565f, 0.6632232f, 0.0f, 0.0f, 0.3255672f, 0.9455189f };

enum
{
    QUEST_TIPPING_THE_BALANCE                       = 27431,

    SPELL_SUMMON_CLONED_IMAGE                       = 85911,
    SPELL_SUMMON_RIDE_BUNNY_FOOT                    = 85296,
    SPELL_SUMMON_RIDE_BUNNY_CALF                    = 85300,
    SPELL_SUMMON_RIDE_BUNNY_HAND                    = 85302,
    SPELL_SUMMON_RIDE_BUNNY_ARM                     = 85304,
    SPELL_SUMMON_RIDE_BUNNY_NECK                    = 85306,
    SPELL_SUMMON_RIDE_BUNNY_HEAD                    = 85312,
    SPELL_SUMMON_JUMP_SEAT                          = 85321,
    SPELL_SUMMON_WATCHER_00                         = 85019,
    SPELL_SUMMON_WATCHER_MOUNT_BUNNY_MAIN           = 85142,
    SPELL_SUMMON_WATCHER_01                         = 85885,
    SPELL_SUMMON_WATCHER_MOUNT_BUNNY_01             = 85887,
    SPELL_SUMMON_WATCHER_02                         = 85895,
    SPELL_SUMMON_WATCHER_MOUNT_BUNNY_02             = 85896,
    SPELL_SUMMON_WATCHER_03                         = 85907,
    SPELL_SUMMON_WATCHER_MOUNT_BUNNY_03             = 85908,
    SPELL_SUMMON_TTB_CAMERA_BUNNY                   = 85330,
    SPELL_SUMMON_CHEST_TARGET                       = 85338,
    SPELL_SUMMON_DUST_BUNNY_00                      = 85239,
    SPELL_SUMMON_DUST_BUNNY_01                      = 85346,
    SPELL_SUMMON_DUST_BUNNY_02                      = 85348,
    SPELL_SUMMON_DUST_BUNNY_03                      = 85937,
    SPELL_SUMMON_DUST_BUNNY_04                      = 85938,
    SPELL_SUMMON_DUST_BUNNY_05                      = 85939,
    SPELL_SUMMON_DUST_BUNNY_06                      = 85940,
    SPELL_SUMMON_DUST_BUNNY_07                      = 85941,
    SPELL_SUMMON_DUST_BUNNY_08                      = 85942,
    SPELL_SUMMON_DUST_BUNNY_09                      = 85943,
    SPELL_SUMMON_HARRISON_2                         = 85018,

    SPELL_PHASE_SHIFT_1                             = 84676,
    SPELL_TTB_TELEPORT_CAMERA                       = 94018,
    SPELL_TTB_MIRROR_IMAGE_AURA                     = 85912,
    SPELL_TRANSFORM_CREATOR                         = 85929,
    SPELL_CAMERA_TO_HARRISON_BEAM                   = 85329,
    SPELL_RIDE_GENERIC_SEAT_1                       = 84683,
    SPELL_TTB_RIDE_VEHICLE                          = 86826,
    SPELL_CREATOR_SUMMON_DEBRIS                     = 85116,
    SPELL_HARRISON_ROPE_BEAM_01                     = 85316,
    SPELL_HARRISON_ROPE_BEAM_02                     = 85323,
    SPELL_CAMERA_TO_STATUE_BEAM                     = 85333,
    SPELL_DUST_EXPLOSION                            = 85238,
    SPELL_PLAY_SOUND_ROCK_LOOP                      = 87297,
    SPELL_ALPHA_STATE_0                             = 85342,
    SPELL_SEE_INVIS_10                              = 85945,
    SPELL_SEE_QUEST_INVIS_11                        = 85967,
    SPELL_TTB_KILL_CREDIT                           = 85946,
    SPELL_SEE_QUEST_INVIS_1                         = 84637,
    SPELL_RATTLED                                   = 85953,

    NPC_TTB_CLONED_IMAGE                            = 46120,
    NPC_TTB_HARRISON_JONES                          = 45505,
    NPC_ULDUM_WATCHER_SUMMONED_00_HARRISON_RIDE     = 45507,
    NPC_ULDUM_WATCHER_SUMMONED_01                   = 46097,
    NPC_ULDUM_WATCHER_SUMMONED_02                   = 46110,
    NPC_ULDUM_WATCHER_SUMMONED_03                   = 46115,
    NPC_WATCHER_MOUNT_BUNNY                         = 45590,
    NPC_WATCHER_MOUNT_BUNNY_01                      = 46099,
    NPC_WATCHER_MOUNY_BUNNY_02                      = 46111,
    NPC_WATCHER_MOUNY_BUNNY_03                      = 46116,
    NPC_FOOT_SEAT                                   = 45723,
    NPC_CALF_SEAT                                   = 45724,
    NPC_HAND_SEAT                                   = 45722,
    NPC_ARM_SEAT                                    = 45725,
    NPC_NECK_SEAT                                   = 45726,
    NPC_HEAD_SEAT                                   = 45727,
    NPC_JUMP_SEAT                                   = 45733,
    NPC_TTB_TOTALLY_GENERIC_BUNNY                   = 28960,
    NPC_CHEST_TARGET                                = 45742,
    NPC_DUST_BUNNY                                  = 45686,

    GO_DEBRIS                                       = 205484,
    GO_FALLING_DEBRIS_HUGE_00                       = 205882,
    GO_WATCHER_HEAD                                 = 205884,
    GO_DUST_CLOUD                                   = 205888,
    GO_STATUE_DEBRIS_00                             = 205883,

    SOUND_FOOT_SEAT                                 = 21369,
    SOUND_CALF_SEAT                                 = 21422,
    SOUND_HAND_SEAT                                 = 21423,
    SOUND_CALF_SEAT_ROPE                            = 21383,
    SOUND_CALF_SEAT_EXIT                            = 21365,
    SOUND_ARM_SEAT                                  = 21425,
    SOUND_HEAD_SEAT                                 = 21426,
    SOUND_ROPE                                      = 21360,
    SOUND_LONG_SWING                                = 21381,
    SOUND_STATUE_FALL                               = 21386,
    SOUND_ROCK_FALL                                 = 21354,
    SOUND_DUST_EXPLOSION                            = 21390,
    SOUND_STATUE_FALL_2                             = 21430,
    SOUND_STATUE_IMPACT_2                           = 21427,
    SOUND_STATUE_FALL_3                             = 21431,
    SOUND_STATUE_IMPACT_3                           = 21428,
    SOUND_STATUE_FALL_4                             = 21432,
    SOUND_STATUE_IMPACT_4                           = 21429,

    ANIM_KIT_WATCHER_MOUNT_BUNNY                    = 961,

    EVENT_START_TTB                                 = 1,
    EVENT_RIDE_TTB_CAMERA,
    EVENT_HARRISON_RIDE_FOOT,
    EVENT_HARRISON_RIDE_CALF,
    EVENT_HARRISON_HAND_ROPE,
    EVENT_HARRISON_RIDE_HAND,
    EVENT_HARRISON_PLAY_HAND_SOUND,
    EVENT_HARRISON_RIDE_ARM,
    EVENT_ARM_DEBRIS,
    EVENT_HARRISON_RIDE_NECK,
    EVENT_HARRISON_RIDE_HEAD,
    EVENT_PATH_5,
    EVENT_HARRISON_SHOOT_ROPE,
    EVENT_HARRISON_RIDE_JUMP_SEAT,
    EVENT_STATUE_1_COLLAPSE,
    EVENT_ROCK_FALL,
    EVENT_STATUE_2_COLLAPSE,
    EVENT_MOVE_LAST_PATH,
    EVENT_STATUE_3_COLLAPSE,
    EVENT_STATUE_4_COLLAPSE,
    EVENT_STATUE_IMPACT_3,
    EVENT_RATTLED,
    EVENT_END
};

class DelayEventSetFacing : public BasicEvent
{
public:
    DelayEventSetFacing(Creature* creature, float ori) : me(creature), m_ori(ori) { }

private:
    bool Execute(uint64 /*time*/, uint32 /*diff*/)
    {
        me->SetFacingTo(m_ori);
        me->setActive(false);
        return true;
    }

private:
    Creature* me;
    float m_ori;
};

class npc_tipping_the_balance_harrison_jones : public CreatureScript
{
public:
    npc_tipping_the_balance_harrison_jones() : CreatureScript("npc_tipping_the_balance_harrison_jones") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (player->GetQuestStatus(QUEST_TIPPING_THE_BALANCE) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "What can I do to help?", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->CLOSE_GOSSIP_MENU();
        creature->SetFacingToObject(player);
        creature->setActive(true);
        float orientation = creature->GetOrientation();
        creature->m_Events.AddEvent(new DelayEventSetFacing(creature, creature->GetAngle(player)), creature->m_Events.CalculateTime(500));
        creature->m_Events.AddEvent(new DelayEventTalkTo(creature, 0, player->GetGUID(), true), creature->m_Events.CalculateTime(1500));
        creature->m_Events.AddEvent(new DelayEventSetFacing(creature, orientation), creature->m_Events.CalculateTime(5000));
        player->CastSpell(player, SPELL_SUMMON_TTB_CAMERA_BUNNY, true);
        return true;
    }
};

class npc_tipping_the_balance_camera : public CreatureScript
{
public:
    npc_tipping_the_balance_camera() : CreatureScript("npc_tipping_the_balance_camera") { }

    struct script_impl : public ScriptedAI
    {
        script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_SHOOT             = 84837,
            SPELL_BOMB              = 8858,

            EVENT_SHOOT             = 1,
            EVENT_BOMB
        };

        void IsSummonedBy(Unit* summoner) override
        {
            if (summoner->GetTypeId() != TYPEID_PLAYER)
            {
                me->DespawnOrUnsummon();
                return;
            }

            PlayerGUID = summoner->GetGUID();

            me->SetCustomVisibility(CUSTOM_VISIBILITY_SEER | CUSTOM_VISIBILITY_CREATURE, PlayerGUID);
            me->setActive(true);

            events.ScheduleEvent(EVENT_START_TTB, 4000);
        }
        
        void JustSummoned(Creature* summoned) override
        {
            switch (summoned->GetEntry())
            {
                case NPC_TTB_CLONED_IMAGE:
                    if (Player* player = GetPlayer())
                    {
                        if (Creature* harrison = player->FindNearestCreature(45296, 20.0f))
                            summoned->SetFacingToObject(harrison);

                        player->CastSpell(summoned, SPELL_MIRROR_IMAGE_AURA, true);
                        if (Item* item = player->GetItemByPos(EQUIPMENT_SLOT_MAINHAND))
                            summoned->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, item->GetEntry());
                        if (Item* item = player->GetItemByPos(EQUIPMENT_SLOT_OFFHAND))
                            summoned->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 1, item->GetEntry());
                        if (Item* item = player->GetItemByPos(EQUIPMENT_SLOT_RANGED))
                            summoned->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 2, item->GetEntry());
                    }

                    CloneGUID = summoned->GetGUID();
                    break;
                case NPC_TTB_HARRISON_JONES:
                    if (Creature* clone = ObjectAccessor::GetCreature(*me, CloneGUID))
                        summoned->SetFacingToObject(clone);

                    HarrisonGUID = summoned->GetGUID();
                    break;
                case NPC_FOOT_SEAT:
                    summoned->SetCanFly(true);
                    summoned->SetDisableGravity(true);
                    FootSeatGUID = summoned->GetGUID();
                    break;
                case NPC_CALF_SEAT:
                    summoned->SetCanFly(true);
                    summoned->SetDisableGravity(true);
                    CalfSeatGUID = summoned->GetGUID();
                    break;
                case NPC_HAND_SEAT:
                    summoned->SetCanFly(true);
                    summoned->SetDisableGravity(true);
                    HandSeatGUID = summoned->GetGUID();
                    break;
                case NPC_ARM_SEAT:
                    summoned->SetCanFly(true);
                    summoned->SetDisableGravity(true);
                    ArmSeatGUID = summoned->GetGUID();
                    break;
                case NPC_NECK_SEAT:
                    summoned->SetCanFly(true);
                    summoned->SetDisableGravity(true);
                    NeckSeatGUID = summoned->GetGUID();
                    break;
                case NPC_HEAD_SEAT:
                    summoned->SetCanFly(true);
                    summoned->SetDisableGravity(true);
                    HeadSeatGUID = summoned->GetGUID();
                    break;
                case NPC_JUMP_SEAT:
                    summoned->SetCanFly(true);
                    summoned->SetDisableGravity(true);
                    JumpSeatGUID = summoned->GetGUID();
                    break;
                case NPC_CHEST_TARGET:
                    summoned->SetCanFly(true);
                    summoned->SetDisableGravity(true);
                    ChestTargetGUID = summoned->GetGUID();
                    break;
                case NPC_DUST_BUNNY:
                    summoned->SetCanFly(true);
                    summoned->SetDisableGravity(true);
                    DustBunnies.push_back(summoned->GetGUID());
                    break;
                case NPC_ULDUM_WATCHER_SUMMONED_00_HARRISON_RIDE:
                    if (Creature* mount = ObjectAccessor::GetCreature(*me, WatcherMountGUID[0]))
                        summoned->m_Events.AddEvent(new DelayEventCastSpell(summoned, SPELL_TTB_RIDE_VEHICLE, mount->GetGUID()), summoned->m_Events.CalculateTime(500));

                    WatcherStatueGUID[0] = summoned->GetGUID();
                    break;
                case NPC_ULDUM_WATCHER_SUMMONED_01:
                    if (Creature* mount = ObjectAccessor::GetCreature(*me, WatcherMountGUID[1]))
                        summoned->m_Events.AddEvent(new DelayEventCastSpell(summoned, SPELL_TTB_RIDE_VEHICLE, mount->GetGUID()), summoned->m_Events.CalculateTime(500));

                    WatcherStatueGUID[1] = summoned->GetGUID();
                    break;
                case NPC_ULDUM_WATCHER_SUMMONED_02:
                    if (Creature* mount = ObjectAccessor::GetCreature(*me, WatcherMountGUID[2]))
                        summoned->m_Events.AddEvent(new DelayEventCastSpell(summoned, SPELL_TTB_RIDE_VEHICLE, mount->GetGUID()), summoned->m_Events.CalculateTime(500));
                    
                    WatcherStatueGUID[2] = summoned->GetGUID();
                    break;
                case NPC_ULDUM_WATCHER_SUMMONED_03:
                    if (Creature* mount = ObjectAccessor::GetCreature(*me, WatcherMountGUID[3]))
                        summoned->m_Events.AddEvent(new DelayEventCastSpell(summoned, SPELL_TTB_RIDE_VEHICLE, mount->GetGUID()), summoned->m_Events.CalculateTime(500));

                    WatcherStatueGUID[3] = summoned->GetGUID();
                    break;
                case NPC_WATCHER_MOUNT_BUNNY:
                    WatcherMountGUID[0] = summoned->GetGUID();
                    break;
                case NPC_WATCHER_MOUNT_BUNNY_01:
                    WatcherMountGUID[1] = summoned->GetGUID();
                    break;
                case NPC_WATCHER_MOUNY_BUNNY_02:
                    WatcherMountGUID[2] = summoned->GetGUID();
                    break;
                case NPC_WATCHER_MOUNY_BUNNY_03:
                    WatcherMountGUID[3] = summoned->GetGUID();
                    break;
            }

            summoned->SetPhaseMask(2, true);
            summoned->setActive(true);
            summoned->SetCustomVisibility(CUSTOM_VISIBILITY_SEER | CUSTOM_VISIBILITY_CREATURE, PlayerGUID);
        }

        Creature* GetHarrison()
        {
            return ObjectAccessor::GetCreature(*me, HarrisonGUID);
        }

        Creature* GetClone()
        {
            return ObjectAccessor::GetCreature(*me, CloneGUID);
        }

        Player* GetPlayer()
        {
            return ObjectAccessor::GetPlayer(*me, PlayerGUID);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_START_TTB:
                        if (Player* player = GetPlayer())
                        {
                            DoCast(SPELL_SUMMON_HARRISON_2);
                            DoCast(player, SPELL_SUMMON_CLONED_IMAGE);
                            DoCast(SPELL_SUMMON_RIDE_BUNNY_FOOT);
                            DoCast(SPELL_SUMMON_RIDE_BUNNY_CALF);
                            DoCast(SPELL_SUMMON_RIDE_BUNNY_HAND);
                            DoCast(SPELL_SUMMON_RIDE_BUNNY_ARM);
                            DoCast(SPELL_SUMMON_RIDE_BUNNY_NECK);
                            DoCast(SPELL_SUMMON_RIDE_BUNNY_HEAD);
                            DoCast(SPELL_SUMMON_JUMP_SEAT);
                            DoCast(SPELL_SUMMON_WATCHER_MOUNT_BUNNY_MAIN);
                            DoCast(SPELL_SUMMON_WATCHER_MOUNT_BUNNY_01);
                            DoCast(SPELL_SUMMON_WATCHER_MOUNT_BUNNY_02);
                            DoCast(SPELL_SUMMON_WATCHER_MOUNT_BUNNY_03);
                            DoCast(SPELL_SUMMON_WATCHER_00);
                            DoCast(SPELL_SUMMON_WATCHER_01);
                            DoCast(SPELL_SUMMON_WATCHER_02);
                            DoCast(SPELL_SUMMON_WATCHER_03);
                            DoCast(SPELL_SUMMON_CAMERA_BUNNY);
                            DoCast(SPELL_SUMMON_CHEST_TARGET);
                            DoCast(SPELL_SUMMON_DUST_BUNNY_00);
                            DoCast(SPELL_SUMMON_DUST_BUNNY_01);
                            DoCast(SPELL_SUMMON_DUST_BUNNY_02);
                            DoCast(SPELL_SUMMON_DUST_BUNNY_03);
                            DoCast(SPELL_SUMMON_DUST_BUNNY_04);
                            DoCast(SPELL_SUMMON_DUST_BUNNY_05);
                            DoCast(SPELL_SUMMON_DUST_BUNNY_06);
                            DoCast(SPELL_SUMMON_DUST_BUNNY_07);
                            DoCast(SPELL_SUMMON_DUST_BUNNY_08);
                            DoCast(SPELL_SUMMON_DUST_BUNNY_09);

                            for (uint8 i = 0; i < 2; i++)
                            {
                                if (Creature* bunny = me->SummonCreature(NPC_TTB_TOTALLY_GENERIC_BUNNY, HarrisonRopeBunnyPos[i]))
                                {
                                    RopeBunnyGUID[i] = bunny->GetGUID();
                                    bunny->SetCanFly(true);
                                    bunny->SetDisableGravity(true);
                                }
                            }

                            player->CastSpell(player, SPELL_PHASE_SHIFT_1, true);
                            me->SetPhaseMask(2, true);
                        }

                        events.ScheduleEvent(EVENT_RIDE_TTB_CAMERA, 0);
                        break;
                    case EVENT_RIDE_TTB_CAMERA:
                        DoCast(SPELL_TRANSFORM_CREATOR);

                        if (Creature* harrison = GetHarrison())
                        {
                            DoCast(harrison, SPELL_CAMERA_TO_HARRISON_BEAM);
                            harrison->GetMotionMaster()->MoveSplinePath(1);
                        }

                        if (Creature* clone = GetClone())
                            clone->GetMotionMaster()->MoveSplinePath(1, false, false, 0.0f, false, true, true, false, 1.565881f);

                        DoCast(SPELL_TELEPORT_CAMERA);

                        if (Player* player = ObjectAccessor::GetPlayer(*me, PlayerGUID))
                            player->EnterVehicle(me);

                        me->GetMotionMaster()->MoveSplinePath(1, true, false, 12.0f);

                        events.ScheduleEvent(EVENT_HARRISON_RIDE_FOOT, 11000);
                        break;
                    case EVENT_HARRISON_RIDE_FOOT:
                        if (Creature* foot = ObjectAccessor::GetCreature(*me, FootSeatGUID))
                        {
                            if (Creature* harrison = GetHarrison())
                            {
                                harrison->PlayDirectSound(SOUND_FOOT_SEAT, GetPlayer());
                                harrison->CastSpell(foot, SPELL_TTB_RIDE_VEHICLE);
                            }
                        }

                        me->GetMotionMaster()->MoveSplinePath(2, true, false, 10.0f);
                        events.ScheduleEvent(EVENT_HARRISON_RIDE_CALF, 3000);
                        break;
                    case EVENT_HARRISON_RIDE_CALF:
                        if (Unit* clone = GetClone())
                            clone->HandleEmoteCommand(EMOTE_ONESHOT_POINT);

                        if (Creature* calf = ObjectAccessor::GetCreature(*me, CalfSeatGUID))
                        {
                            if (Creature* harrison = GetHarrison())
                            {
                                harrison->PlayDirectSound(SOUND_CALF_SEAT, GetPlayer());
                                harrison->CastSpell(calf, SPELL_TTB_RIDE_VEHICLE);
                            }
                        }

                        events.ScheduleEvent(EVENT_HARRISON_HAND_ROPE, 3000);
                        break;
                    case EVENT_HARRISON_HAND_ROPE:
                        if (Creature* harrison = GetHarrison())
                        {
                            if (Creature* rope = ObjectAccessor::GetCreature(*me, RopeBunnyGUID[0]))
                                harrison->CastSpell(rope, SPELL_HARRISON_ROPE_BEAM_01);
                        }

                        events.ScheduleEvent(EVENT_HARRISON_RIDE_HAND, 1000);
                        break;
                    case EVENT_HARRISON_RIDE_HAND:
                        if (Creature* hand = ObjectAccessor::GetCreature(*me, HandSeatGUID))
                        {
                            if (Creature* harrison = GetHarrison())
                            {
                                if (Creature* rope = ObjectAccessor::GetCreature(*me, RopeBunnyGUID[0]))
                                    harrison->CastSpell(rope, SPELL_HARRISON_ROPE_BEAM_01);

                                harrison->PlayDirectSound(SOUND_HAND_SEAT, GetPlayer());
                                harrison->PlayDirectSound(SOUND_CALF_SEAT_ROPE, GetPlayer());
                                harrison->CastSpell(hand, SPELL_TTB_RIDE_VEHICLE);
                            }
                        }

                        me->GetMotionMaster()->MoveSplinePath(3, true, false, 10.0f);

                        events.ScheduleEvent(EVENT_HARRISON_PLAY_HAND_SOUND, 1000);
                        break;
                    case EVENT_HARRISON_PLAY_HAND_SOUND:
                        if (Unit* clone = GetClone())
                            clone->HandleEmoteCommand(EMOTE_ONESHOT_EXCLAMATION);

                        if (Creature* harrison = GetHarrison())
                            harrison->PlayDirectSound(SOUND_CALF_SEAT_EXIT, GetPlayer());

                        events.ScheduleEvent(EVENT_HARRISON_RIDE_ARM, 3000);
                        break;
                    case EVENT_HARRISON_RIDE_ARM:
                        if (Creature* arm = ObjectAccessor::GetCreature(*me, ArmSeatGUID))
                        {
                            if (Creature* harrison = GetHarrison())
                            {
                                harrison->PlayDirectSound(SOUND_ARM_SEAT, GetPlayer());
                                harrison->CastSpell(arm, SPELL_TTB_RIDE_VEHICLE);
                            }
                        }

                        events.ScheduleEvent(EVENT_ARM_DEBRIS, 500);
                        break;
                    case EVENT_ARM_DEBRIS:
                        if (GameObject* debris = me->SummonGameObject(GO_DEBRIS, DebrisPos, 5))
                        {
                            debris->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, PlayerGUID);
                            debris->SendCustomAnim(0);
                        }

                        DoCast(SPELL_CREATOR_SUMMON_DEBRIS);
                        events.ScheduleEvent(EVENT_HARRISON_RIDE_NECK, 2500);
                        break;
                    case EVENT_HARRISON_RIDE_NECK:
                        if (Creature* neck = ObjectAccessor::GetCreature(*me, NeckSeatGUID))
                        {
                            if (Creature* harrison = GetHarrison())
                            {
                                harrison->PlayDirectSound(SOUND_ARM_SEAT, GetPlayer());
                                harrison->CastSpell(neck, SPELL_TTB_RIDE_VEHICLE);
                            }
                        }

                        me->GetMotionMaster()->MoveSplinePath(4, true, false, 15.0f);
                        events.ScheduleEvent(EVENT_HARRISON_RIDE_HEAD, 4000);
                        break;
                    case EVENT_HARRISON_RIDE_HEAD:
                        if (Unit* clone = GetClone())
                            clone->HandleEmoteCommand(EMOTE_ONESHOT_CHEER_NO_SHEATHE);

                        if (Creature* head = ObjectAccessor::GetCreature(*me, HeadSeatGUID))
                        {
                            if (Creature* harrison = GetHarrison())
                            {
                                harrison->PlayDirectSound(SOUND_HEAD_SEAT, GetPlayer());
                                harrison->CastSpell(head, SPELL_TTB_RIDE_VEHICLE);
                            }
                        }

                        events.ScheduleEvent(EVENT_PATH_5, 5000);
                        break;
                    case EVENT_PATH_5:
                        me->GetMotionMaster()->MoveSplinePath(5, true, false, 20.0f);
                        events.ScheduleEvent(EVENT_HARRISON_SHOOT_ROPE, 3000);
                        break;
                    case EVENT_HARRISON_SHOOT_ROPE:
                        if (Unit* clone = GetClone())
                            clone->HandleEmoteCommand(EMOTE_ONESHOT_CHEER_NO_SHEATHE);

                        if (Creature* harrison = GetHarrison())
                        {
                            if (Creature* rope = ObjectAccessor::GetCreature(*me, RopeBunnyGUID[1]))
                                harrison->CastSpell(rope, SPELL_HARRISON_ROPE_BEAM_02);

                            harrison->PlayDirectSound(SOUND_ROPE, GetPlayer());
                        }

                        if (Creature* target = ObjectAccessor::GetCreature(*me, ChestTargetGUID))
                            DoCast(target, SPELL_CAMERA_TO_STATUE_BEAM);

                        events.ScheduleEvent(EVENT_HARRISON_RIDE_JUMP_SEAT, 2000);
                        break;
                    case EVENT_HARRISON_RIDE_JUMP_SEAT:
                        if (Player* player = GetPlayer())
                        {
                            if (Creature* jump = ObjectAccessor::GetCreature(*me, JumpSeatGUID))
                            {
                                if (Creature* harrison = GetHarrison())
                                {
                                    harrison->PlayDirectSound(SOUND_LONG_SWING, GetPlayer());
                                    harrison->CastSpell(jump, SPELL_TTB_RIDE_VEHICLE);
                                    harrison->DespawnOrUnsummon(6000);
                                }

                                jump->CastSpell(player, SPELL_PLAY_SOUND_ROCK_LOOP);
                            }
                        }

                        for (uint8 i = 0; i < 3; i++)
                        {
                            if (GameObject* debris = me->SummonGameObject(GO_FALLING_DEBRIS_HUGE_00, FallingDebrisPos[i], 20))
                            {
                                debris->SendCustomAnim(0);
                                debris->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, PlayerGUID);
                            }
                        }

                        if (Creature* target = ObjectAccessor::GetCreature(*me, ChestTargetGUID))
                            target->GetMotionMaster()->MoveSplinePath(1, true, false, 25.0f);

                        events.ScheduleEvent(EVENT_STATUE_1_COLLAPSE, 6000);
                        break;
                    case EVENT_STATUE_1_COLLAPSE:
                        if (Unit* clone = GetClone())
                            clone->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_COWER);

                        StatueCollapse(0);
                        events.ScheduleEvent(EVENT_MOVE_LAST_PATH, 4000);
                        break;
                    case EVENT_MOVE_LAST_PATH:
                        me->GetMotionMaster()->MoveSplinePath(6, true, false, 20.0f);
                        events.ScheduleEvent(EVENT_ROCK_FALL, 2000);
                        break;
                    case EVENT_ROCK_FALL:
                        if (Creature* statue = ObjectAccessor::GetCreature(*me, WatcherMountGUID[0]))
                            statue->PlayDirectSound(SOUND_ROCK_FALL, GetPlayer());

                        events.ScheduleEvent(EVENT_STATUE_2_COLLAPSE, 2000);
                        break;
                    case EVENT_STATUE_2_COLLAPSE:
                        if (Creature* statue = ObjectAccessor::GetCreature(*me, WatcherStatueGUID[0]))
                        {
                            statue->m_Events.AddEvent(new DelayEventCastSpell(statue, SPELL_ALPHA_STATE_0, statue->GetGUID()), statue->m_Events.CalculateTime(1000));
                            statue->ExitVehicle();

                            for (ObjectGuid guid : DustBunnies)
                            {
                                if (Creature* bunny = ObjectAccessor::GetCreature(*me, guid))
                                {
                                    if (bunny->IsWithinDist2d(statue, 50.0f))
                                    {
                                        bunny->PlayDirectSound(SOUND_DUST_EXPLOSION, GetPlayer());
                                        bunny->CastSpell(bunny, SPELL_DUST_EXPLOSION);
                                    }
                                }
                            }
                        }

                        if (Player* player = GetPlayer())
                            player->CastSpell(player, SPELL_SEE_INVIS_10, true);

                        if (GameObject* head = me->SummonGameObject(GO_WATCHER_HEAD, WatcherHeadPos, 20))
                            head->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, PlayerGUID);

                        if (GameObject* dust = me->SummonGameObject(GO_DUST_CLOUD, DustCloudPos, 20))
                            dust->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, PlayerGUID);

                        if (GameObject* debris = me->SummonGameObject(GO_STATUE_DEBRIS_00, StatueDebrisPos, 20))
                            debris->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, PlayerGUID);

                        StatueCollapse(1);
                        events.ScheduleEvent(EVENT_STATUE_3_COLLAPSE, 3000);
                        break;
                    case EVENT_STATUE_3_COLLAPSE:
                        if (Creature* statue = ObjectAccessor::GetCreature(*me, WatcherStatueGUID[1]))
                        {
                            statue->m_Events.AddEvent(new DelayEventCastSpell(statue, SPELL_ALPHA_STATE_0, statue->GetGUID()), statue->m_Events.CalculateTime(1000));
                            statue->ExitVehicle();

                            for (ObjectGuid guid : DustBunnies)
                            {
                                if (Creature* bunny = ObjectAccessor::GetCreature(*me, guid))
                                {
                                    if (bunny->IsWithinDist2d(statue, 50.0f))
                                    {
                                        bunny->PlayDirectSound(SOUND_DUST_EXPLOSION, GetPlayer());
                                        bunny->CastSpell(bunny, SPELL_DUST_EXPLOSION);
                                    }
                                }
                            }
                        }

                        if (Creature* statue = ObjectAccessor::GetCreature(*me, WatcherMountGUID[1]))
                            statue->PlayDirectSound(SOUND_STATUE_IMPACT_2, GetPlayer());

                        StatueCollapse(2);
                        events.ScheduleEvent(EVENT_STATUE_4_COLLAPSE, 3000);
                        break;
                    case EVENT_STATUE_4_COLLAPSE:
                        if (Creature* statue = ObjectAccessor::GetCreature(*me, WatcherStatueGUID[2]))
                        {
                            statue->m_Events.AddEvent(new DelayEventCastSpell(statue, SPELL_ALPHA_STATE_0, statue->GetGUID()), statue->m_Events.CalculateTime(1000));
                            statue->ExitVehicle();

                            for (ObjectGuid guid : DustBunnies)
                            {
                                if (Creature* bunny = ObjectAccessor::GetCreature(*me, guid))
                                {
                                    if (bunny->IsWithinDist2d(statue, 50.0f))
                                    {
                                        bunny->PlayDirectSound(SOUND_DUST_EXPLOSION, GetPlayer());
                                        bunny->CastSpell(bunny, SPELL_DUST_EXPLOSION);
                                    }
                                }
                            }
                        }

                        if (Creature* statue = ObjectAccessor::GetCreature(*me, WatcherMountGUID[2]))
                            statue->PlayDirectSound(SOUND_STATUE_IMPACT_2, GetPlayer());

                        StatueCollapse(3);
                        events.ScheduleEvent(EVENT_STATUE_IMPACT_3, 3000);
                        break;
                    case EVENT_STATUE_IMPACT_3:
                        if (Creature* statue = ObjectAccessor::GetCreature(*me, WatcherStatueGUID[3]))
                        {
                            statue->m_Events.AddEvent(new DelayEventCastSpell(statue, SPELL_ALPHA_STATE_0, statue->GetGUID()), statue->m_Events.CalculateTime(1000));
                            statue->ExitVehicle();

                            for (ObjectGuid guid : DustBunnies)
                            {
                                if (Creature* bunny = ObjectAccessor::GetCreature(*me, guid))
                                {
                                    if (bunny->IsWithinDist2d(statue, 50.0f))
                                    {
                                        bunny->PlayDirectSound(SOUND_DUST_EXPLOSION, GetPlayer());
                                        bunny->CastSpell(bunny, SPELL_DUST_EXPLOSION);
                                    }
                                }
                            }
                        }

                        if (Creature* statue = ObjectAccessor::GetCreature(*me, WatcherMountGUID[3]))
                            statue->PlayDirectSound(SOUND_STATUE_IMPACT_4, GetPlayer());

                        events.ScheduleEvent(EVENT_END, 8000);
                        break;
                    case EVENT_END:
                        if (Player* player = GetPlayer())
                        {
                            player->ExitVehicle();
                            events.Reset();
                            player->RemoveAurasDueToSpell(SPELL_PHASE_SHIFT_1);
                            player->RemoveAurasDueToSpell(SPELL_TRANSFORM_CREATOR);
                            player->NearTeleportTo(TTBPlayerTeleportPos);
                            player->ToPlayer()->KilledMonsterCredit(45742);
                            player->CastSpell(player, SPELL_RATTLED, true);
                            me->DespawnOrUnsummon(1);
                        }
                        break;
                }
            }
        }

        void StatueCollapse(uint8 index)
        {
            if (Creature* statueMount = ObjectAccessor::GetCreature(*me, WatcherMountGUID[index]))
            {
                switch (index)
                {
                    case 0:
                        statueMount->PlayDirectSound(SOUND_STATUE_FALL, GetPlayer());
                        break;
                    case 1:
                        statueMount->PlayDirectSound(SOUND_STATUE_FALL_2, GetPlayer());
                        break;
                    case 2:
                        statueMount->PlayDirectSound(SOUND_STATUE_FALL_3, GetPlayer());
                        break;
                    case 3:
                        statueMount->PlayDirectSound(SOUND_STATUE_FALL_4, GetPlayer());
                        break;
                }

                statueMount->PlayOneShotAnimKit(ANIM_KIT_WATCHER_MOUNT_BUNNY);
            }
        }

        void OnCharmed(bool /*apply*/) override { }

        void OnDespawn() override
        {
            DespawnCreature(CloneGUID);
            DespawnCreature(HarrisonGUID);
            DespawnCreature(FootSeatGUID);
            DespawnCreature(CalfSeatGUID);
            DespawnCreature(HandSeatGUID);
            DespawnCreature(ArmSeatGUID);
            DespawnCreature(NeckSeatGUID);
            DespawnCreature(HeadSeatGUID);
            DespawnCreature(JumpSeatGUID);
            DespawnCreature(ChestTargetGUID);
            DespawnCreatureContainer(DustBunnies);

            for (uint8 i = 0; i < 4; i++)
            {
                DespawnCreature(WatcherMountGUID[i]);
                DespawnCreature(WatcherStatueGUID[i]);
            }

            for (uint8 i = 0; i < 2; i++)
                DespawnCreature(RopeBunnyGUID[i]);
        }

    private:
        EventMap events;
        ObjectGuid PlayerGUID;
        ObjectGuid CloneGUID;
        ObjectGuid HarrisonGUID;
        ObjectGuid FootSeatGUID;
        ObjectGuid CalfSeatGUID;
        ObjectGuid HandSeatGUID;
        ObjectGuid ArmSeatGUID;
        ObjectGuid NeckSeatGUID;
        ObjectGuid HeadSeatGUID;
        ObjectGuid JumpSeatGUID;
        ObjectGuid ChestTargetGUID;
        ObjectGuid WatcherMountGUID[4];
        ObjectGuid WatcherStatueGUID[4];
        ObjectGuid RopeBunnyGUID[2];
        GuidVector DustBunnies;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new script_impl(creature);
    }
};

class go_chamber_of_stars_fallen_statues : public GameObjectScript
{
public:
    go_chamber_of_stars_fallen_statues() : GameObjectScript("go_chamber_of_stars_fallen_statues") { }

    struct gameobject_script_impl : public GameObjectAI
    {
        gameobject_script_impl(GameObject* go) : GameObjectAI(go) { }

        void InitializeAI() override
        {
            go->m_invisibility.AddFlag(INVISIBILITY_QUEST_11);
            go->m_invisibility.AddValue(INVISIBILITY_QUEST_11, 999);
        }
    };

    GameObjectAI* GetAI(GameObject* go) const override
    {
        return new gameobject_script_impl(go);
    }
};

class npc_slacking_laborer : public CreatureScript
{
public:
    npc_slacking_laborer() : CreatureScript("npc_slacking_laborer") { }

    enum
    {
        SPELL_SLEEPING_SLEEP                    = 32951,
        SPELL_DISMOUNTING_BLOW                  = 14890,
        SPELL_SLACKING_LABORER_KILL_CREDIT      = 88241,

        GUID_SLACKING_LABORER_ATTACK            = 1,
        GUID_SLACKING_LABORER_MOVE,

        ACTION_SLACKING_LABORER_HOSTILE,
        ACTION_SLACKING_LABORER_WORK,
        ACTION_SLACKING_LABORER_EMOTE
    };

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (player->GetQuestStatus(27969) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Enough slacking! You're behind schedule...", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->CLOSE_GOSSIP_MENU();
        creature->RemoveAllAuras();
        creature->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
        creature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
        if (creature->IsAIEnabled())
            creature->AI()->SetGUID(player->GetGUID(), (int32)RAND(GUID_SLACKING_LABORER_ATTACK, GUID_SLACKING_LABORER_MOVE));
        return true;
    }

    struct script_impl : public ScriptedAI
    {
        script_impl(Creature* creature) : ScriptedAI(creature) { }
        
        void InitializeAI() override
        {
            JustReachedHome();
        }

        void Reset() override
        {
            me->SetSheath(SHEATH_STATE_MELEE);
            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 2716);
            me->RestoreFaction();
            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
        }

        void JustReachedHome() override
        {
            if (urand(0, 1) == 0)
                DoCast(SPELL_SLEEPING_SLEEP);
            else
                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_EAT_NO_SHEATHE);
        }

        void JustRespawned() override
        {
            Reset();
            JustReachedHome();
        }

        void EnterCombat(Unit* /*who*/) override
        {
            DoCastVictim(SPELL_DISMOUNTING_BLOW);
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_SLACKING_LABORER_HOSTILE:
                    if (Player* player = ObjectAccessor::GetPlayer(*me, PlayerGUID))
                    {
                        me->setFaction(14);
                        AttackStart(player);
                    }
                    break;
                case ACTION_SLACKING_LABORER_WORK:
                    me->GetMotionMaster()->MovePath(me->GetSpawnId(), false);
                    me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 1959);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SLACKING_LABORER_EMOTE), me->m_Events.CalculateTime(3500));
                    break;
                case ACTION_SLACKING_LABORER_EMOTE:
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_WORK);
                    break;
            }
        }

        void SetGUID(ObjectGuid guid, int32 option) override
        {
            PlayerGUID = guid;

            switch (option)
            {
                case GUID_SLACKING_LABORER_ATTACK:
                    me->m_Events.AddEvent(new DelayEventTalkTo(me, 0, PlayerGUID, false), me->m_Events.CalculateTime(500));
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SLACKING_LABORER_HOSTILE), me->m_Events.CalculateTime(1500));
                    break;
                case GUID_SLACKING_LABORER_MOVE:
                    me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_SLACKING_LABORER_KILL_CREDIT, PlayerGUID), me->m_Events.CalculateTime(1000));
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SLACKING_LABORER_WORK), me->m_Events.CalculateTime(1500));
                    break;
            }

            me->DespawnOrUnsummon(12000);
        }

    private:
        ObjectGuid PlayerGUID;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new script_impl(creature);
    }
};

class spell_refurbished_trooper_uniform : public SpellScriptLoader
{
public:
    spell_refurbished_trooper_uniform() : SpellScriptLoader("spell_refurbished_trooper_uniform") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleDummy(SpellEffIndex effIndex)
        {
            if (Player* player = GetHitPlayer())
                player->CastSpell(player, 88210, true);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_script_impl();
    }
};

class spell_make_yourself_useful_uniform : public SpellScriptLoader
{
public:
    spell_make_yourself_useful_uniform() : SpellScriptLoader("spell_make_yourself_useful_uniform") { }

    class aura_script_impl: public AuraScript
    {
        PrepareAuraScript(aura_script_impl);

        void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if (Player* player = GetCaster() ? GetCaster()->ToPlayer() : nullptr)
            {
                player->CastSpell(player, 88225, true);
                player->CastSpell(player, 88235, true);
            }
        }

        void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if (Player* player = GetCaster() ? GetCaster()->ToPlayer() : nullptr)
            {
                player->RemoveAurasDueToSpell(88225);
                player->RemoveAurasDueToSpell(88235);
            }
        }

        void Register()
        {
            OnEffectApply += AuraEffectApplyFn(aura_script_impl::HandleApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new aura_script_impl();
    }
};

void AddSC_uldum()
{
    new go_neferset_frond();
    new npc_uldum_camera();
    new npc_lady_hump_tanaris();
    new npc_adarrah_easy_money();
    new npc_prince_nadun_lost_city();
    new npc_harrison_jones_uldum();
    new go_powder_keg();
    new npc_harrison_jones_obelisk();
    new npc_harrison_jones_on_to_something();
    new AreaTrigger_at_chambers_of_the_star();
    new npc_schnottz_scout();
    new spell_orb_of_the_stars();
    new npc_wild_camel();
    new npc_schnottz_guests_trigger();
    new npc_commander_schnottz_q28187();
    new npc_commander_schnottz_q28187_escort();
    new npc_harrison_jones_q28403();
    new npc_harrison_jones_bad_datas();
    new npc_sullah_two_tents();
    new npc_salhet();
    new npc_suns_radiance_internal();
    new npc_nahom_battle_camera();
    new npc_ramkahen_champion();
    new npc_ramkahen_archer();
    new npc_nahom_battle_generic();
    new spell_nahom_battle_camera_spells();
    new npc_harrison_jones_confiscated_artillery();
    new npc_confiscated_artillery();
    new npc_schnottz_infantryman();
    new spell_infantryman_suicide();
    new npc_fortune_and_glory_harrison_jones;
    new npc_fortune_and_glory_obsidian_colossus;
    new npc_fortune_and_glory_shnottz_rifleman;
    new npc_temple_of_uldum_camera();
    new npc_tipping_the_balance_harrison_jones();
    new npc_tipping_the_balance_camera();
    new go_chamber_of_stars_fallen_statues();
    new npc_slacking_laborer();
    new spell_refurbished_trooper_uniform();
    new spell_make_yourself_useful_uniform();
}

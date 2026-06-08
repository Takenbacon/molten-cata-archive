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
#include "ScriptedGossip.h"
#include "ScriptMgr.h"

class npc_silithid_mound_bunny : public CreatureScript
{
public:
    npc_silithid_mound_bunny() : CreatureScript("npc_silithid_mound_bunny") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_silithid_mound_bunnyAI(creature);
    }

    struct npc_silithid_mound_bunnyAI : public ScriptedAI
    {
        npc_silithid_mound_bunnyAI(Creature* creature) : ScriptedAI(creature) { }

        void SpellHit(Unit* caster, SpellInfo const* spell)
        {
            if (spell->Id == 71030 && !me->HasAura(39199))
            {
                me->CastSpell(me, 39199, true);
                me->ForcedDespawn(15000);

                if (Creature* silith = me->SummonCreature(3252, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), 0.0f, TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 30000))
                    silith->AI()->AttackStart(caster);
            }
        }
    };
};

class npc_deviate_creature : public CreatureScript
{
public:
    npc_deviate_creature() : CreatureScript("npc_deviate_creature") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_deviate_creatureAI(creature);
    }

    struct npc_deviate_creatureAI : public ScriptedAI
    {
        npc_deviate_creatureAI(Creature* creature) : ScriptedAI(creature) { }

        void SpellHit(Unit* caster, SpellInfo const* spell)
        {
            if (spell->Id == 70458)
            {
                if (caster->GetTypeId() == TYPEID_PLAYER)
                    caster->ToPlayer()->KilledMonsterCredit(37726);

                switch(urand(0, 2))
                {
                    case 0: // heal
                        if (me->GetEntry() == 37091)
                        {
                            me->UpdateEntry(37085);
                        }
                        me->ForcedDespawn(10000);
                        me->CastSpell(me, 69885, true);
                        break;
                    case 1: // enrage
                        me->CastSpell(me, 71205, true);
                        me->AI()->AttackStart(caster);
                        break;
                    case 2: // explode
                        me->CastSpell(me, 83893 , false);
                        me->ForcedDespawn(2000);
                        break;
                }
            }
        }
    };
};

class npc_wyneth : public CreatureScript
{
public:
    npc_wyneth() : CreatureScript("npc_wyneth") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_wynethAI(creature);
    }

    struct npc_wynethAI : public ScriptedAI
    {
        npc_wynethAI(Creature* creature) : ScriptedAI(creature) { }

        uint32 castTimer;

        void Reset()
        {
            castTimer = 4000;
        }

        void JustDied(Unit* killer)
        {
            if (Player * const player = killer->ToPlayer())
            {
                if (player->GetQuestStatus(851) == QUEST_STATUS_INCOMPLETE)
                    if (Creature const * const verog = me->SummonCreature(3395, -1206.66f, -2774.86f, 93.5f, 1.65f, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 120000))
                        verog->AI()->AttackStart(killer);
            }
        }

        void EnterCombat(Unit* who)
        {
            DoCast(who, 6535, false);
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            if (castTimer <= diff)
            {
                DoCast(me->GetVictim(), 9532, false);
                castTimer = 4000;
            }
            else castTimer -= diff;

            DoMeleeAttackIfReady();
        }
    };
};

class npc_captured_razormane : public CreatureScript
{
public:
    npc_captured_razormane() : CreatureScript("npc_captured_razormane") { }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
    {
        player->PlayerTalkClass->ClearMenus();
        if (action <= GOSSIP_ACTION_INFO_DEF + 2)
        {
            if (roll_chance_i(15))
            {
                creature->AI()->Talk(3);
                creature->CastSpell(player, 65629, true);
                player->KilledMonsterCredit(34529);
                // TODO: Delayed message
                //creature->AI()->Talk(4);
            }
            else
                creature->AI()->Talk(0);
        }
        else
        {
            creature->AI()->Talk(action - GOSSIP_ACTION_INFO_DEF - 2);
            creature->CastSpell(player, 65628, true);
            player->KilledMonsterCredit(34529);
            //creature->AI()->Talk(4);
        }

        player->CLOSE_GOSSIP_MENU();
        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (player->GetQuestStatus(13963) == QUEST_STATUS_INCOMPLETE)
        {
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "<Punch him in the mouth.>", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "<Kick him in his big fat face.>", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "<Offer food.>", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 3);
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "<Tickle Time!>", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 4);
        }
        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());

        return true;
    }
};

class npc_jerrik_highmountain : public CreatureScript
{
public:
    npc_jerrik_highmountain() : CreatureScript("npc_jerrik_highmountain") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_jerrik_highmountainAI(creature);
    }

    struct npc_jerrik_highmountainAI : public ScriptedAI
    {
        npc_jerrik_highmountainAI(Creature* creature) : ScriptedAI(creature) { }


        void MoveInLineOfSight(Unit* who)
        {
            if (who->GetTypeId() == TYPEID_UNIT && who->GetEntry() == 34615 && who->GetDistance(me) < 10.f)
            {
                if (Player * const player = who->GetCharmerOrOwnerPlayerOrPlayerItself())
                {
                    player->KilledMonsterCredit(34631);
                    if (GameObject const * const totem = GetClosestGameObjectWithEntry(me, 195146, 60.f))
                    {
                        Position pos;
                        totem->GetPosition(&pos);
                        who->GetMotionMaster()->MovePoint(1, pos);
                        who->ToCreature()->ForcedDespawn(5000);
                    }
                }
            }
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }
    };
};

class npc_naralex_sealing : public CreatureScript
{
public:
    npc_naralex_sealing() : CreatureScript("npc_naralex_sealing") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_naralex_sealingAI(creature);
    }

    struct npc_naralex_sealingAI : public ScriptedAI
    {
        npc_naralex_sealingAI(Creature* creature) : ScriptedAI(creature), summons(me) { }

        enum nighmareScar
        {
            NPC_NIGHTMARE_SPAWN     = 34399,
            NPC_NIGHTMARE_STALKER   = 37736,
            NPC_NIGHTMARE_MASS      = 37753,
            NPC_NIGHTMARE_TRIGGER   = 38421,

            SPELL_BEAM_BLACK        = 72735,
            SPELL_BEAM_GREEN        = 58847,
            SPELL_VOID_ZONE_VISUAL  = 82397,

            QUEST_THE_NIGHTMARE_SCAR = 24601,
        };

        SummonList summons;
        bool eventStarted;
        uint32 eventTimer;
        uint8 phaseCounter;

        void Reset()
        {
            me->InterruptNonMeleeSpells(true);
            phaseCounter = 0;
            eventTimer = 5000;
            eventStarted = false;
            me->SetFlag(UNIT_NPC_FLAGS, (UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER));
        }

        void JustSummoned(Creature* summoned)
        {
            if (summoned->GetEntry() != NPC_NIGHTMARE_TRIGGER)
            {
                summons.Summon(summoned);
                if (Player * const player = me->SelectNearestPlayer(20.f))
                    summoned->AI()->AttackStart(player);
            }
        }

        void SummonedCreatureDies(Creature* summoned, Unit* /*who*/)
        {
            summons.Despawn(summoned);
            eventTimer = 4000;
        }

        void DoAction(int32 id) override
        {
            if (id == 1)
            {
                me->RemoveFlag(UNIT_NPC_FLAGS, (UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER));
                if (Creature* const trigger = me->SummonCreature(NPC_NIGHTMARE_TRIGGER, -1721.355f, -2214.543f, 100.f, 0.16f, TEMPSUMMON_TIMED_DESPAWN, 180000))
                {
                    trigger->SetObjectScale(6.f);
                    me->CastSpell(trigger, SPELL_BEAM_GREEN, false);
                    trigger->CastSpell(trigger, SPELL_VOID_ZONE_VISUAL, true);
                }
                eventStarted = true;
            }
        }

        void SpawnCreatures(uint32 entry)
        {
            Position pos = { -1721.355f, -2214.543f, 100.f, 0.0f };
            float x,y,z;
            for (uint8 i = 0; i < 3; ++i)
            {
                me->GetRandomPoint(pos, 5.f, x,y,z);
                me->SummonCreature(entry, x,y,z, 0, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 12000);
            }
        }

        void UpdateAI(uint32 diff)
        {
            if (eventStarted)
            {
                if (!summons.empty())
                    return;

                if (eventTimer < diff)
                {
                    if (phaseCounter == 0)
                        SpawnCreatures(NPC_NIGHTMARE_SPAWN);
                    else if (phaseCounter == 1)
                        SpawnCreatures(NPC_NIGHTMARE_STALKER);
                    else if (phaseCounter == 2)
                    {
                        if (Creature* const spawn = me->SummonCreature(NPC_NIGHTMARE_MASS, -1721.355f, -2214.543f, 100.f, 0, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 12000))
                            if (Player * player = me->SelectNearestPlayer())
                                spawn->AI()->AttackStart(player);
                    }
                    else
                    {
                        Reset();
                        if (Creature* const trigger = me->FindNearestCreature(NPC_NIGHTMARE_TRIGGER, 30.f))
                            trigger->ForcedDespawn();
                        if (Player * const player = me->SelectNearestPlayer(20.f))
                        {
                            player->CompleteQuest(QUEST_THE_NIGHTMARE_SCAR);
                        }
                        return;
                    }

                    ++phaseCounter;
                    eventTimer = 5000;
                }
                else eventTimer -= diff;
            }

            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }
    };

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
    {
        player->PlayerTalkClass->ClearMenus();

        if (action == GOSSIP_ACTION_INFO_DEF +1)
        {
            creature->AI()->DoAction(1);
            creature->AI()->Talk(0, player->GetGUID());
        }

        player->CLOSE_GOSSIP_MENU();
        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (creature->HasAura(49414) && player->GetQuestStatus(24601) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'm ready, Naralex.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());

        return true;
    }
};

class npc_stonetalon_prisoner : public CreatureScript
{
public:
    npc_stonetalon_prisoner() : CreatureScript("npc_stonetalon_prisoner") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_stonetalon_prisonerAI(creature);
    }

    struct npc_stonetalon_prisonerAI : public ScriptedAI
    {
        npc_stonetalon_prisonerAI(Creature* creature) : ScriptedAI(creature) { }

        void MovementInform(uint32 type, uint32 id) override
        {
            if (type == 2 && id == 0)
                me->AI()->Talk(0);
        }
    };

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
    {
        player->PlayerTalkClass->ClearMenus();
        player->CLOSE_GOSSIP_MENU();
        if (action == GOSSIP_ACTION_INFO_DEF + 1)
        {
            player->DestroyItemCount(49769, 1, true);
            player->KilledMonsterCredit(37176);
            creature->SetStandState(UNIT_STAND_STATE_STAND);
            creature->UpdateEntry(37171);
            creature->ForcedDespawn(30000);
            creature->GetMotionMaster()->MovePath(3716701, false);
        }

        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (player->GetQuestStatus(24512) == QUEST_STATUS_INCOMPLETE && player->HasItemCount(49769, 1))
        {
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I recovered your armor and weapons. Victory or death!", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        }
        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());

        return true;
    }
};

class npc_field_banner_bunny : public CreatureScript
{
public:
    npc_field_banner_bunny() : CreatureScript("npc_field_banner_bunny") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_field_banner_bunnyAI(creature);
    }

    struct npc_field_banner_bunnyAI : public ScriptedAI
    {
        npc_field_banner_bunnyAI(Creature* creature) : ScriptedAI(creature) { }

        enum fieldEntries
        {
            NPC_HORDE_FIELD_DEFENDER    = 37659,
            NPC_HORDE_ATTACKER          = 37706,
            NPC_ALLIANCE_ATTACKER       = 37585,
            NPC_ALLIANCE_FIELD_DEFENDER = 39040,

            SPELL_HORDE_DEFENSE_CREDIT  = 70310,
            SPELL_ALLIANCE_DEFENSE_CREDIT = 73310,
        };

        uint8 phase;
        uint32 phaseTimer;
        uint32 playerTeam;

        void Reset()
        {
            playerTeam = 0;
            phase = 0;
            phaseTimer = 5000;
        }

        void DoAction(int32 action)
        {
            playerTeam = action;
            for (uint8 i = 0 ; i < 3; ++i)
            {
                float x,y,z;
                me->GetClosePoint(x, y, z, me->GetObjectSize(), 8.f, 1 + i * 2);
                me->SummonCreature(playerTeam == HORDE ? NPC_HORDE_FIELD_DEFENDER : NPC_ALLIANCE_FIELD_DEFENDER, x,y,z, 0, TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 90000);
            }
        }

        void SummonAttackers()
        {
            Position pos;
            me->GetPosition(&pos);
            for (uint8 i = 0 ; i < 4; ++i)
            {
                float x,y,z;
                me->GetClosePoint(x, y, z, me->GetObjectSize(), 15.f, i * 2);
                if (me->SummonCreature(playerTeam == HORDE ? NPC_ALLIANCE_ATTACKER : NPC_HORDE_ATTACKER, x,y,z, 0, TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 90000))
                    me->GetMotionMaster()->MovePoint(1, pos);
            }
        }

        void UpdateAI(uint32 diff)
        {
            if (!playerTeam)
                return;

            if (phaseTimer <= diff)
            {
                if (phase < 3)
                    SummonAttackers();
                else if (phase == 3)
                {
                    me->CastSpell(me, playerTeam == HORDE ? SPELL_HORDE_DEFENSE_CREDIT : SPELL_ALLIANCE_DEFENSE_CREDIT, true);
                    Reset();
                }
                phaseTimer = 15000;
                ++phase;
            }
            else
                phaseTimer -= diff;
        }
    };
};

class go_field_banner : public GameObjectScript
{
public:
    go_field_banner() : GameObjectScript("go_field_banner") { }


    bool OnGossipHello(Player* player, GameObject* go) override
    {
        if (player->GetQuestStatus(25045) == QUEST_STATUS_INCOMPLETE || player->GetQuestStatus(24546) == QUEST_STATUS_INCOMPLETE)
        {
            if (Creature* flagBunny = player->SummonCreature(37669, go->GetPositionX(), go->GetPositionY(), go->GetPositionZ(), go->GetOrientation(), TEMPSUMMON_TIMED_DESPAWN, 120000))
            {
                player->SummonGameObject(player->GetTeam() == HORDE ? 201744 : 202460, go->GetPositionX(), go->GetPositionY(), go->GetPositionZ(), go->GetOrientation(), 0.f, 0.f, 0.f, 0.f, 120000);
                flagBunny->AI()->DoAction(player->GetTeam());
                flagBunny->CastSpell(flagBunny, player->GetTeam() == HORDE ? 70261 : 73301, true);
            }
        }
        return false;
    }
};

void AddSC_barrens()
{
    new npc_silithid_mound_bunny();
    new npc_deviate_creature();
    new npc_wyneth();
    new npc_captured_razormane();
    new npc_jerrik_highmountain();
    new npc_naralex_sealing();
    new npc_stonetalon_prisoner();
    new npc_field_banner_bunny();
    new go_field_banner();
}

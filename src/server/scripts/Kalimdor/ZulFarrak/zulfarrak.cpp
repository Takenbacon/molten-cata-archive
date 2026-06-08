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

#include "ScriptedCreature.h"
#include "zulfarrak.h"

/*######
## npc_sergeant_bly
######*/

enum blyAndCrewFactions
{
    FACTION_HOSTILE           = 14,
    FACTION_FRIENDLY          = 35,  //while in cages (so the trolls won't attack them while they're caged)
    FACTION_FREED             = 250  //after release (so they'll be hostile towards trolls)
};

enum blySays
{
    SAY_1 = 0,
    SAY_2 = 1
};

enum blySpells
{
    SPELL_SHIELD_BASH          = 11972,
    SPELL_REVENGE              = 12170,
    SPELL_ESCAPE               = 11365
};

#define GOSSIP_BLY                  "In that case, I will take my reward!"

class npc_sergeant_bly : public CreatureScript
{
public:
    npc_sergeant_bly() : CreatureScript("npc_sergeant_bly") { }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        if (action == GOSSIP_ACTION_INFO_DEF + 1)
        {
            player->CLOSE_GOSSIP_MENU();
            ENSURE_AI(npc_sergeant_bly::npc_sergeant_blyAI, creature->AI())->PlayerGUID = player->GetGUID();
            creature->AI()->DoAction(0);
        }
        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (InstanceScript* instance = creature->GetInstanceScript())
        {
            if (instance->GetData(EVENT_PYRAMID) == PYRAMID_KILLED_ALL_TROLLS)
            {
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_BLY, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
                player->SEND_GOSSIP_MENU(1517, creature->GetGUID());
            }
            else if (instance->GetData(EVENT_PYRAMID) == PYRAMID_NOT_STARTED)
                    player->SEND_GOSSIP_MENU(1515, creature->GetGUID());
            else player->SEND_GOSSIP_MENU(1516, creature->GetGUID());
            return true;
        }
        return false;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<npc_sergeant_blyAI>(creature);
    }

    struct npc_sergeant_blyAI : public ScriptedAI
    {
        npc_sergeant_blyAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
            instance = creature->GetInstanceScript();
        }

        void Initialize()
        {
            postGossipStep = 0;
            Text_Timer = 0;
            Hearth_Timer = 0;
            ShieldBash_Timer = 5000;
            Revenge_Timer = 8000;

            ShouldHearth = false;
            isHearthing = false;
        }

        InstanceScript* instance;

        uint32 postGossipStep;
        uint32 ShieldBash_Timer;
        uint32 Text_Timer;
        uint32 Hearth_Timer;
        uint32 Revenge_Timer;
        ObjectGuid PlayerGUID;
        bool ShouldHearth;
        bool isHearthing;

        void HitOutcome(MeleeHitOutcome outcome, bool incoming) override
        {
            if (outcome == MELEE_HIT_DODGE && !Revenge_Timer && !incoming)
            {
                Revenge_Timer = 5000;
                DoCastVictim(SPELL_REVENGE);
            }
        }

        void SpellHit(Unit* /*caster*/, const SpellInfo* spell) override
        {
            if (spell->Id == SPELL_ESCAPE)
            {
                me->DespawnOrUnsummon();
                CrewDespawnIfAlive();
            }
        }

        void EnterCombat(Unit* who) override
        {
            if (isHearthing)
            {
                me->CastStop();
                CrewStopCastIfAlive();
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (ShouldHearth && (Hearth_Timer < diff))
            {
                isHearthing = true;
                ShouldHearth = false;
                DoCast(SPELL_ESCAPE);
                CrewCastHearthIfAlive();
            }
            else Hearth_Timer -= diff;

            if ((postGossipStep > 0) && (postGossipStep < 4))
            {
                if (Text_Timer <= diff)
                {
                    switch (postGossipStep)
                    {
                        case 1:
                            //weegli doesn't fight - he goes & blows up the door
                            if (Creature* pWeegli = instance->instance->GetCreature(instance->GetGuidData(ENTRY_WEEGLI)))
                                pWeegli->AI()->DoAction(0);
                            Talk(SAY_1);
                            Text_Timer = 5000;
                            break;
                        case 2:
                            Talk(SAY_2);
                            Text_Timer = 5000;
                            break;
                        case 3:
                            me->setFaction(FACTION_HOSTILE);
                            if (Player* target = ObjectAccessor::GetPlayer(*me, PlayerGUID))
                            {
                                me->AI()->AttackStart(target);
                                CrewSwitchAttackIfAlive(target);
                            }
                            break;
                    }
                    postGossipStep++;
                }
                else Text_Timer -= diff;
            }

            if (!UpdateVictim())
                return;

            if (Revenge_Timer <= diff)
            {
                // implemented in DoMeleeAttackIfReady()
                Revenge_Timer = 0;
            }
            else Revenge_Timer -= diff;

            if (ShieldBash_Timer <= diff)
            {
                DoCastVictim(SPELL_SHIELD_BASH);
                ShieldBash_Timer = 15000;
            }
            else
                ShieldBash_Timer -= diff;

            if (Revenge_Timer <= diff)
            {
                DoCastVictim(SPELL_REVENGE);
                Revenge_Timer = 10000;
            }
            else
                Revenge_Timer -= diff;

            DoMeleeAttackIfReady();
        }

        void DoAction(int32 param) override
        {
            if (param == 0)
            {
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                postGossipStep = 1;
                Text_Timer = 1000;
            }
            else if (param == 1)
            {
                ShouldHearth = true;
                Hearth_Timer = urand(60000, 120000);
            }
        }

        void CrewDespawnIfAlive()
        {
            if (Creature* raven = ObjectAccessor::GetCreature(*me, instance->GetGuidData(ENTRY_RAVEN)))
                if (raven->IsAlive())
                    raven->DespawnOrUnsummon();
            if (Creature* murta = ObjectAccessor::GetCreature(*me, instance->GetGuidData(ENTRY_MURTA)))
                if (murta->IsAlive())
                    murta->DespawnOrUnsummon();
            if (Creature* ori = ObjectAccessor::GetCreature(*me, instance->GetGuidData(ENTRY_ORO)))
                if (ori->IsAlive())
                    ori->DespawnOrUnsummon();
        }

        void CrewStopCastIfAlive()
        {
            if (Creature* raven = ObjectAccessor::GetCreature(*me, instance->GetGuidData(ENTRY_RAVEN)))
                if (raven->IsAlive())
                    raven->CastStop();
            if (Creature* murta = ObjectAccessor::GetCreature(*me, instance->GetGuidData(ENTRY_MURTA)))
                if (murta->IsAlive())
                    murta->CastStop();
            if (Creature* ori = ObjectAccessor::GetCreature(*me, instance->GetGuidData(ENTRY_ORO)))
                if (ori->IsAlive())
                    ori->CastStop();
        }

        void CrewCastHearthIfAlive()
        {
            if (Creature* raven = ObjectAccessor::GetCreature(*me, instance->GetGuidData(ENTRY_RAVEN)))
                if (raven->IsAlive())
                    raven->CastSpell(me, SPELL_ESCAPE);
            if (Creature* murta = ObjectAccessor::GetCreature(*me, instance->GetGuidData(ENTRY_MURTA)))
                if (murta->IsAlive())
                    murta->CastSpell(me, SPELL_ESCAPE);
            if (Creature* ori = ObjectAccessor::GetCreature(*me, instance->GetGuidData(ENTRY_ORO)))
                if (ori->IsAlive())
                    ori->CastSpell(me, SPELL_ESCAPE);
        }

        void CrewSwitchAttackIfAlive(Player* player)
        {
            if (Creature* raven = ObjectAccessor::GetCreature(*me, instance->GetGuidData(ENTRY_RAVEN)))
                if (raven->IsAlive())
                {
                    raven->setFaction(FACTION_HOSTILE);
                    raven->AI()->AttackStart(player);
                }
            if (Creature* murta = ObjectAccessor::GetCreature(*me, instance->GetGuidData(ENTRY_MURTA)))
                if (murta->IsAlive())
                {
                    murta->setFaction(FACTION_HOSTILE);
                    murta->AI()->AttackStart(player);
                }
            if (Creature* ori = ObjectAccessor::GetCreature(*me, instance->GetGuidData(ENTRY_ORO)))
                if (ori->IsAlive())
                {
                    ori->setFaction(FACTION_HOSTILE);
                    ori->AI()->AttackStart(player);
                }
        }
    };

};

/*######
+## go_troll_cage
+######*/

uint32 const CageEntries[5] = { 141070, 141071, 141072, 141073, 141074 };

class go_troll_cage : public GameObjectScript
{
public:
    go_troll_cage() : GameObjectScript("go_troll_cage") { }

    bool OnGossipHello(Player* /*player*/, GameObject* go) override
    {
        if (InstanceScript* instance = go->GetInstanceScript())
        {
            if (instance->GetData(EVENT_PYRAMID) == PYRAMID_NOT_STARTED)
            {
                instance->SetData(EVENT_PYRAMID, PYRAMID_CAGES_OPEN);

                //set bly & co to aggressive & start moving to top of stairs
                initBlyCrewMember(instance, ENTRY_BLY, 1884.99f, 1263, 41.52f);
                initBlyCrewMember(instance, ENTRY_RAVEN, 1882.5f, 1263, 41.52f);
                initBlyCrewMember(instance, ENTRY_ORO, 1886.47f, 1270.68f, 41.68f);
                initBlyCrewMember(instance, ENTRY_WEEGLI, 1890.0f, 1263.0f, 41.52f);
                initBlyCrewMember(instance, ENTRY_MURTA, 1891.19f, 1272.03f, 41.60f);

                for (uint8 i = 0; i < 5; i++)
                    if (CageEntries[i] != go->GetEntry())
                        if (GameObject* cage = go->FindNearestGameObject(CageEntries[i], 20.0f))
                            cage->UseDoorOrButton();
            }
        }
        return false;
    }

private:
    void initBlyCrewMember(InstanceScript* instance, uint32 entry, float x, float y, float z)
    {
        if (Creature* crew = instance->instance->GetCreature(instance->GetGuidData(entry)))
        {
            crew->SetReactState(REACT_AGGRESSIVE);
            crew->SetWalk(true);
            crew->SetHomePosition(x, y, z, 4.7f);
            crew->GetMotionMaster()->MovePoint(1, x, y, z, false);
            crew->setFaction(FACTION_FREED);
        }
    }
};

/*######
## npc_weegli_blastfuse
######*/

enum weegliSpells
{
    SPELL_BOMB                  = 8858,
    SPELL_GOBLIN_LAND_MINE      = 21688,
    SPELL_SHOOT                 = 6660,
    SPELL_WEEGLIS_BARREL        = 10772,
    SPELL_DETONATION            = 4043
};

enum weegliSays
{
    SAY_WEEGLI_OHNO             = 0,
    SAY_WEEGLI_OK_I_GO          = 1
};

#define GOSSIP_WEEGLI               "Please blow up the door."

class npc_weegli_blastfuse : public CreatureScript
{
public:
    npc_weegli_blastfuse() : CreatureScript("npc_weegli_blastfuse") { }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        if (action == GOSSIP_ACTION_INFO_DEF+1)
        {
            player->CLOSE_GOSSIP_MENU();
            //here we make him run to door, set the charge and run away off to nowhere
            creature->AI()->DoAction(0);
        }
        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (InstanceScript* instance = creature->GetInstanceScript())
        {
            switch (instance->GetData(EVENT_PYRAMID))
            {
                case PYRAMID_KILLED_ALL_TROLLS:
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_WEEGLI, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF+1);
                    player->SEND_GOSSIP_MENU(1514, creature->GetGUID());  //if event can proceed to end
                    break;
                case PYRAMID_NOT_STARTED:
                    player->SEND_GOSSIP_MENU(1511, creature->GetGUID());  //if event not started
                    break;
                default:
                    player->SEND_GOSSIP_MENU(1513, creature->GetGUID());  //if event are in progress
            }
            return true;
        }
        return false;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<npc_weegli_blastfuseAI>(creature);
    }

    struct npc_weegli_blastfuseAI : public ScriptedAI
    {
        npc_weegli_blastfuseAI(Creature* creature) : ScriptedAI(creature)
        {
            instance = creature->GetInstanceScript();
            destroyingDoor = false;
            Bomb_Timer = 10000;
            LandMine_Timer = 30000;
        }

        uint32 Bomb_Timer;
        uint32 LandMine_Timer;
        bool destroyingDoor;
        InstanceScript* instance;

        void Reset() override
        { }

        void AttackStart(Unit* victim) override
        {
            AttackStartCaster(victim, 10); //keep back & toss bombs/shoot
        }

        void JustDied(Unit* /*killer*/) override
        { }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (Bomb_Timer < diff)
            {
                DoCastVictim(SPELL_BOMB);
                Bomb_Timer = 10000;
            }
            else
                Bomb_Timer -= diff;

            if (LandMine_Timer < diff)
            {
                DoCast(SPELL_GOBLIN_LAND_MINE);
                LandMine_Timer = 30000;
            }
            else
                LandMine_Timer -= diff;

            if (me->isAttackReady() && !me->IsWithinMeleeRange(me->GetVictim()))
            {
                DoCastVictim(SPELL_SHOOT);
                me->SetSheath(SHEATH_STATE_RANGED);
            }
            else
            {
                me->SetSheath(SHEATH_STATE_MELEE);
                DoMeleeAttackIfReady();
            }
        }

        void MovementInform(uint32 type, uint32 id) override
        {
            if (type != POINT_MOTION_TYPE)
                return;

            if (instance->GetData(EVENT_PYRAMID) == PYRAMID_CAGES_OPEN)
            {
                instance->SetData(EVENT_PYRAMID, PYRAMID_ARRIVED_AT_STAIR);
                Talk(SAY_WEEGLI_OHNO);
            }
            else if (destroyingDoor)
            {
                destroyingDoor = false;
                instance->DoUseDoorOrButton(instance->GetGuidData(GO_END_DOOR));
                me->DespawnOrUnsummon();
            }
        }

        void DoAction(int32 /*param*/) override
        {
            if (me->IsAlive())
            {
                if (Creature* bly = me->FindNearestCreature(ENTRY_BLY, 100.0f))
                    bly->AI()->DoAction(1);
                me->setFaction(FACTION_FRIENDLY);
                me->GetMotionMaster()->MovePoint(0, 1858.57f, 1146.35f, 14.745f);
                me->SetHomePosition(1858.57f, 1146.35f, 14.745f, 3.85f); // in case he gets interrupted
                Talk(SAY_WEEGLI_OK_I_GO);
                destroyingDoor = true;
            }
        }
    };

};

class npc_weegli_goblin_land_mine : public CreatureScript
{
public:
    npc_weegli_goblin_land_mine() : CreatureScript("npc_weegli_goblin_land_mine") { }

    struct npc_weegli_goblin_land_mineAI : public ScriptedAI
    {
        npc_weegli_goblin_land_mineAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetControlled(true, UNIT_STATE_ROOT);
            Detonated = false;
        }

        bool Detonated;

        void UpdateAI(uint32 diff) override
        {
            if (me->SelectNearestPlayer(5.0f) && !Detonated)
            {
                DoCast(SPELL_DETONATION);
                me->DealDamage(me, me->GetHealth());
                me->DespawnOrUnsummon(5000);
                Detonated = true;
            }
        }

    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_weegli_goblin_land_mineAI(creature);
    }
};

/*######
## go_shallow_grave
######*/

enum ShallowGrave
{
    NPC_ZOMBIE          = 7286,
    NPC_DEAD_HERO       = 7276,
    CHANCE_ZOMBIE       = 65,
    CHANCE_DEAD_HERO    = 10
};

class go_shallow_grave : public GameObjectScript
{
public:
    go_shallow_grave() : GameObjectScript("go_shallow_grave") { }

    bool OnGossipHello(Player* /*player*/, GameObject* go) override
    {
        // randomly summon a zombie or dead hero the first time a grave is used
        if (go->GetUseCount() == 0)
        {
            uint32 randomchance = urand(0, 100);
            if (randomchance < CHANCE_ZOMBIE)
            {
                if (Creature* creature = go->SummonCreature(NPC_ZOMBIE, go->GetPositionX(), go->GetPositionY(), go->GetPositionZ(), 0, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000))
                    if (Player* target = creature->SelectNearestPlayer(100.0f))
                        creature->AI()->AttackStart(target);
            }
            else if ((randomchance - CHANCE_ZOMBIE) < CHANCE_DEAD_HERO)
            {
                if (Creature* creature = go->SummonCreature(NPC_DEAD_HERO, go->GetPositionX(), go->GetPositionY(), go->GetPositionZ(), 0, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000))
                    if (Player* target = creature->SelectNearestPlayer(100.0f))
                        creature->AI()->AttackStart(target);
            }
        }
        go->AddUse();
        return false;
    }
};

/*######
## at_zumrah
######*/

enum zumrahConsts
{
    ZUMRAH_ID = 7271,
    ZUMRAH_HOSTILE_FACTION = 37
};

class at_zumrah : public AreaTriggerScript
{
public:
    at_zumrah() : AreaTriggerScript("at_zumrah") { }

    bool OnTrigger(Player* player, const AreaTriggerEntry* /*at*/) override
    {
        Creature* pZumrah = player->FindNearestCreature(ZUMRAH_ID, 30.0f);

        if (!pZumrah)
            return false;

        pZumrah->setFaction(ZUMRAH_HOSTILE_FACTION);
        return true;
    }

};

// Used by Sandfury Shadowhunter

class spell_dismounting_shot : public SpellScriptLoader
{
public:
    spell_dismounting_shot() : SpellScriptLoader("spell_dismounting_shot") { }

    class spell_dismounting_shot_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_dismounting_shot_SpellScript);

        SpellCastResult CheckRequirement()
        {
            if (!GetExplTargetUnit() || !GetExplTargetUnit()->HasAuraType(SPELL_AURA_MOUNTED))
                return SPELL_FAILED_BAD_TARGETS;

            return SPELL_CAST_OK;
        }

        void Register() override
        {
            OnCheckCast += SpellCheckCastFn(spell_dismounting_shot_SpellScript::CheckRequirement);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_dismounting_shot_SpellScript();
    }
};

void AddSC_zulfarrak()
{
    new npc_sergeant_bly();
    new npc_weegli_blastfuse();
    new npc_weegli_goblin_land_mine();
    new go_shallow_grave();
    new at_zumrah();
    new go_troll_cage();
    new spell_dismounting_shot();
}
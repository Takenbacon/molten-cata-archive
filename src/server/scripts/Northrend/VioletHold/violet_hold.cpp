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

#include "MoveSplineInit.h"
#include "violet_hold.h"

enum AzureSaboteurSpells
{

};

enum TrashDoorSpell
{
    
};

enum DefenseSystemSpells
{

};

enum MiscSpells
{

};

enum MiscData
{
    DATA_PORTAL_PERIODIC_TICK           = 1,

    ACTION_REACHED_DOOR                 = -1
};

enum Sinclari
{
    // Sinclari
    SAY_SINCLARI_INTRO_1                = 0,
    SAY_SINCLARI_INTRO_2                = 1,
    SAY_SINCLARI_OUTRO                  = 2,

    GOSSIP_MENU_START_ENCOUNTER         = 9998,
    GOSSIP_MENU_SEND_ME_IN              = 10275,

    // Sinclari Trigger
    SAY_SINCLARI_ELITE_SQUAD            = 0,
    SAY_SINCLARI_PORTAL_GUARDIAN        = 1,
    SAY_SINCLARI_PORTAL_KEEPER          = 2
};

G3D::Vector3 const FirstPortalWPs[6] =
{
    { 1877.670288f, 842.280273f, 43.333591f },
    { 1877.338867f, 834.615356f, 38.762287f },
    { 1872.161011f, 823.854309f, 38.645401f },
    { 1864.860474f, 815.787170f, 38.784843f },
    { 1858.953735f, 810.048950f, 44.008759f },
    { 1843.707153f, 805.807739f, 44.135197f }
    //{1825.736084f, 807.305847f, 44.363785f}
};

G3D::Vector3 const SecondPortalFirstWPs[9] =
{
    { 1902.561401f, 853.334656f, 47.106117f },
    { 1895.486084f, 855.376404f, 44.334591f },
    { 1882.805176f, 854.993286f, 43.333591f },
    { 1877.670288f, 842.280273f, 43.333591f },
    { 1877.338867f, 834.615356f, 38.762287f },
    { 1872.161011f, 823.854309f, 38.645401f },
    { 1864.860474f, 815.787170f, 38.784843f },
    { 1858.953735f, 810.048950f, 44.008759f },
    { 1843.707153f, 805.807739f, 44.135197f }
    //{1825.736084f, 807.305847f, 44.363785f}
};

G3D::Vector3 const SecondPortalSecondWPs[8] =
{
    { 1929.392212f, 837.614990f, 47.136166f },
    { 1928.290649f, 824.750427f, 45.474411f },
    { 1915.544922f, 826.919373f, 38.642811f },
    { 1900.933960f, 818.855652f, 38.801647f },
    { 1886.810547f, 813.536621f, 38.490490f },
    { 1869.079712f, 808.701538f, 38.689003f },
    { 1860.843384f, 806.645020f, 44.008789f },
    { 1843.707153f, 805.807739f, 44.135197f }
    //{1825.736084f, 807.305847f, 44.363785f}
};

G3D::Vector3 const ThirdPortalWPs[8] =
{
    { 1934.049438f, 815.778503f, 52.408699f },
    { 1928.290649f, 824.750427f, 45.474411f },
    { 1915.544922f, 826.919373f, 38.642811f },
    { 1900.933960f, 818.855652f, 38.801647f },
    { 1886.810547f, 813.536621f, 38.490490f },
    { 1869.079712f, 808.701538f, 38.689003f },
    { 1860.843384f, 806.645020f, 44.008789f },
    { 1843.707153f, 805.807739f, 44.135197f }
    //{1825.736084f, 807.305847f, 44.363785f}
};

G3D::Vector3 const FourthPortalWPs[9] =
{
    { 1921.658447f, 761.657043f, 50.866741f },
    { 1910.559814f, 755.780457f, 47.701447f },
    { 1896.664673f, 752.920898f, 47.667004f },
    { 1887.398804f, 763.633240f, 47.666851f },
    { 1879.020386f, 775.396973f, 38.705990f },
    { 1872.439087f, 782.568604f, 38.808292f },
    { 1863.573364f, 791.173584f, 38.743660f },
    { 1857.811890f, 796.765564f, 43.950329f },
    { 1845.577759f, 800.681152f, 44.104248f }
    //{1827.100342f, 801.605957f, 44.363358f}
};

G3D::Vector3 const FifthPortalWPs[6] =
{
    { 1887.398804f, 763.633240f, 47.666851f },
    { 1879.020386f, 775.396973f, 38.705990f },
    { 1872.439087f, 782.568604f, 38.808292f },
    { 1863.573364f, 791.173584f, 38.743660f },
    { 1857.811890f, 796.765564f, 43.950329f },
    { 1845.577759f, 800.681152f, 44.104248f }
    //{1827.100342f, 801.605957f, 44.363358f}
};

G3D::Vector3 const SixthPoralWPs[4] =
{
    { 1888.861084f, 805.074768f, 38.375790f },
    { 1869.793823f, 804.135804f, 38.647018f },
    { 1861.541504f, 804.149780f, 43.968292f },
    { 1843.567017f, 804.288208f, 44.139091f }
    //{1826.889648f, 803.929993f, 44.363239f}
};

G3D::Vector3 const DefaultPortalWPs[1] =
{
    { 1843.567017f, 804.288208f, 44.139091f }
};

uint32 const SaboteurMoraggPathSize = 5;
G3D::Vector3 const SaboteurMoraggPath[SaboteurMoraggPathSize] = // sniff
{
    { 1886.251f, 803.0743f, 38.42326f },
    { 1885.71f,  799.8929f, 38.37241f },
    { 1889.505f, 762.3288f, 47.66684f },
    { 1894.542f, 742.1829f, 47.66684f },
    { 1894.603f, 739.9231f, 47.66684f },
};

uint32 const SaboteurErekemPathSize = 5;
G3D::Vector3 const SaboteurErekemPath[SaboteurErekemPathSize] = // sniff
{
    { 1886.251f, 803.0743f, 38.42326f },
    { 1881.047f, 829.6866f, 38.64856f },
    { 1877.585f, 844.6685f, 38.49014f },
    { 1876.085f, 851.6685f, 42.99014f },
    { 1873.747f, 864.1373f, 43.33349f }
};

uint32 const SaboteurIchoronPathSize = 3;
G3D::Vector3 const SaboteurIchoronPath[SaboteurIchoronPathSize] = // sniff
{
    { 1886.251f, 803.0743f, 38.42326f },
    { 1888.672f, 801.2348f, 38.42305f },
    { 1901.987f, 793.3254f, 38.65126f }
};

uint32 const SaboteurLavanthorPathSize = 3;
G3D::Vector3 const SaboteurLavanthorPath[SaboteurLavanthorPathSize] = // sniff
{
    { 1886.251f, 803.0743f, 38.42326f },
    { 1867.925f, 778.8035f, 38.64702f },
    { 1853.304f, 759.0161f, 38.65761f }
};

uint32 const SaboteurXevozzPathSize = 4;
G3D::Vector3 const SaboteurXevozzPath[SaboteurXevozzPathSize] = // sniff
{
    { 1886.251f, 803.0743f, 38.42326f },
    { 1889.096f, 810.0487f, 38.43871f },
    { 1896.547f, 823.5473f, 38.72863f },
    { 1906.666f, 842.3111f, 38.63351f }
};

uint32 const SaboteurZuramatPathSize = 7;
G3D::Vector3 const SaboteurZuramatPath[SaboteurZuramatPathSize] = // sniff
{
    { 1886.251f, 803.0743f, 38.42326f },
    { 1889.69f,  807.0032f, 38.39914f },
    { 1906.91f,  818.2574f, 38.86596f },
    { 1929.03f,  824.2713f, 46.09165f },
    { 1928.441f, 842.8891f, 47.15078f },
    { 1927.454f, 851.6091f, 47.19094f },
    { 1927.947f, 852.2986f, 47.19637f }
};

const Position SinclariPositions[] = // sniff
{
    { 1829.142f, 798.219f,  44.36212f, 0.122173f }, // 0 - Crystal
    { 1820.12f,  803.916f,  44.36466f, 0.010000f }, // 1 - Outside
    { 1816.185f, 804.0629f, 44.44799f, 3.176499f }, // 2 - Second Spawn Point
    { 1827.886f, 804.0555f, 44.36467f, 0.000000f }  // 3 - Outro
};

const Position GuardsMovePosition = { 1802.099f, 803.7724f, 44.36466f, 0.0f }; // sniff

class npc_violet_hold_sinclari : public CreatureScript
{
    public:
        npc_violet_hold_sinclari() : CreatureScript("npc_violet_hold_sinclari") { }

    private:
        bool OnGossipHello(Player* player, Creature* creature) override
        {
            // override default gossip
            if (InstanceScript* instance = creature->GetInstanceScript())
            {
                switch (instance->GetData(DATA_MAIN_EVENT_STATE))
                {
                    case IN_PROGRESS:
                        player->PrepareGossipMenu(creature, GOSSIP_MENU_SEND_ME_IN, true);
                        player->SendPreparedGossip(creature);
                    case DONE:
                        return true;
                    case NOT_STARTED:
                    case FAIL:
                    default:
                        break;
                }
            }

            // load default gossip
            return false;
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , summons(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                ACTION_INTRO            = 100,
                ACTION_OUTRO            = 200,

                SPELL_TELEPORT_PLAYER   = 62138,
            };

            InstanceScript* instance;
            SummonList summons;

            void Reset() override
            {
                summons.DespawnAll();

                for (uint8 i = 0; i < PortalIntroCount; ++i)
                    if (Creature* summon = me->SummonCreature(NPC_TELEPORTATION_PORTAL_INTRO, PortalIntroPositions[i], TEMPSUMMON_MANUAL_DESPAWN))
                        summon->AI()->SetData(DATA_PORTAL_LOCATION, i);

                me->SetVisible(true);
                me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

                std::list<Creature*> guards;
                me->GetCreatureListWithEntryInGrid(guards, NPC_VIOLET_HOLD_GUARD, 100.0f);

                for (Creature* guard : guards)
                {
                    guard->Respawn(true);
                    guard->SetVisible(true);
                    guard->SetReactState(REACT_AGGRESSIVE);

                    if (guard->IsAIEnabled())
                        guard->AI()->EnterEvadeMode();
                }
            }

            void sGossipSelect(Player* player, uint32 menuId, uint32 gossipListId) override
            {
                if (menuId == GOSSIP_MENU_START_ENCOUNTER && gossipListId == 0)
                {
                    instance->SetData(DATA_MAIN_EVENT_STATE, SPECIAL);
                    player->PlayerTalkClass->SendCloseGossip();
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO + 1), me->m_Events.CalculateTime(1000));
                }
                else if (menuId == GOSSIP_MENU_SEND_ME_IN && gossipListId == 0)
                {
                    player->PlayerTalkClass->SendCloseGossip();
                    me->CastSpell(player, SPELL_TELEPORT_PLAYER, true);
                }
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_INTRO + 1:
                        me->GetMotionMaster()->MoveSplinePoint(SinclariPositions[0]);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO + 2), me->m_Events.CalculateTime(1000));
                        break;
                    case ACTION_INTRO + 2:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_USE_STANDING);
                        me->GetMap()->SummonCreature(NPC_DEFENSE_SYSTEM, DefenseSystemLocation);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO + 3), me->m_Events.CalculateTime(3000));
                        break;
                    case ACTION_INTRO + 3:
                        Talk(SAY_SINCLARI_INTRO_1);
                        me->SetFacingTo(SinclariPositions[0].GetOrientation());
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO + 4), me->m_Events.CalculateTime(1000));
                        break;
                    case ACTION_INTRO + 4:
                        {
                            std::list<Creature*> guards;
                            me->GetCreatureListWithEntryInGrid(guards, NPC_VIOLET_HOLD_GUARD, 100.0f);

                            if (!guards.empty())
                            {
                                for (Creature* guard : guards)
                                {
                                    guard->SetReactState(REACT_PASSIVE);
                                    guard->SetWalk(false);
                                    guard->GetMotionMaster()->MovePoint(0, GuardsMovePosition);
                                }
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO + 5), me->m_Events.CalculateTime(1000));
                        }
                        break;
                    case ACTION_INTRO + 5:
                        summons.DespawnAll();
                        me->GetMotionMaster()->MoveSplinePoint(SinclariPositions[1]);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO + 6), me->m_Events.CalculateTime(6000));
                        break;
                    case ACTION_INTRO + 6:
                        me->SetFacingTo(SinclariPositions[1].GetOrientation());
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO + 7), me->m_Events.CalculateTime(1000));
                        break;
                    case ACTION_INTRO + 7:
                        {
                            std::list<Creature*> guards;
                            me->GetCreatureListWithEntryInGrid(guards, NPC_VIOLET_HOLD_GUARD, 100.0f);

                            if (!guards.empty())
                                for (Creature* guard : guards)
                                    guard->SetVisible(false);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO + 8), me->m_Events.CalculateTime(5000));
                        }
                        break;
                    case ACTION_INTRO + 8:
                        Talk(SAY_SINCLARI_INTRO_2);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO + 9), me->m_Events.CalculateTime(4000));
                        break;
                    case ACTION_INTRO + 9:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_TALK_NO_SHEATHE);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO + 10), me->m_Events.CalculateTime(1000));
                        break;
                    case ACTION_INTRO + 10:
                        {
                            if (GameObject* mainDoor = instance->GetGameObject(DATA_MAIN_DOOR))
                            {
                                mainDoor->SetGoState(GO_STATE_READY);
                                mainDoor->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO + 11), me->m_Events.CalculateTime(5000));
                        }
                        break;
                    case ACTION_INTRO + 11:
                        me->SetFacingTo(3.09f);
                        instance->SetData(DATA_MAIN_EVENT_STATE, IN_PROGRESS);
                        break;
                    case ACTION_SINCLARI_OUTRO:
                        me->SetVisible(true);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO + 1), me->m_Events.CalculateTime(4000));
                        break;
                    case ACTION_OUTRO + 1:
                        Talk(SAY_SINCLARI_OUTRO);
                        me->GetMotionMaster()->MovePoint(0, SinclariPositions[3]);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO + 2), me->m_Events.CalculateTime(10000));
                        break;
                    case ACTION_OUTRO + 2:
                        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        break;
                }
            }

            void JustSummoned(Creature* summon) override
            {
                summons.Summon(summon);
            }

            void SummonedCreatureDespawn(Creature* summon) override
            {
                summons.Despawn(summon);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<creature_script_impl>(creature);
        }
};

struct npc_violet_hold_teleportation_portal_commonAI : public ScriptedAI
{
    npc_violet_hold_teleportation_portal_commonAI(Creature* creature)
        : ScriptedAI(creature)
        , summons(me)
        , instance(creature->GetInstanceScript())
        , portalLocation(0)
    { }

    InstanceScript* instance;
    SummonList summons;
    uint8 portalLocation;

    void SetData(uint32 type, uint32 data) override
    {
        if (type == DATA_PORTAL_LOCATION)
            portalLocation = uint8(data);
    }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void EnterCombat(Unit* /*who*/) override { }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        summon->AI()->SetData(DATA_PORTAL_LOCATION, portalLocation);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        summons.Despawn(summon);
    }

    void OnDespawn() override
    {
        summons.DespawnAll();
    }
};

class npc_violet_hold_teleportation_portal : public CreatureScript
{
    public:
        npc_violet_hold_teleportation_portal() : CreatureScript("npc_violet_hold_teleportation_portal") { }

    private:
        struct creature_script_impl : public npc_violet_hold_teleportation_portal_commonAI
        {
            creature_script_impl(Creature* creature) : npc_violet_hold_teleportation_portal_commonAI(creature) { }

            enum
            {
                SPELL_PORTAL_PERIODIC   = 58008,
                SPELL_PORTAL_CHANNEL    = 58012,
            };

            void InitializeAI() override
            {
                me->CastSpell(me, SPELL_PORTAL_PERIODIC, true);
                me->SetControlled(true, UNIT_STATE_STUNNED);
                me->AddUnitState(UNIT_STATE_ROOT);
            }

            void SetData(uint32 type, uint32 data) override
            {
                npc_violet_hold_teleportation_portal_commonAI::SetData(type, data);

                if (type == DATA_PORTAL_PERIODIC_TICK)
                {
                    if (data == 1)
                    {
                        uint32 entry = RAND(NPC_PORTAL_GUARDIAN, NPC_PORTAL_KEEPER);

                        if (Creature* portalKeeper = DoSummon(entry, me, 2.0f, 0, TEMPSUMMON_DEAD_DESPAWN))
                            me->CastSpell(portalKeeper, SPELL_PORTAL_CHANNEL, true);

                        if (Creature* sinclariTrigger = instance->GetCreature(DATA_SINCLARI_TRIGGER))
                        {
                            if (entry == NPC_PORTAL_GUARDIAN)
                                sinclariTrigger->AI()->Talk(SAY_SINCLARI_PORTAL_GUARDIAN);
                            else if (entry == NPC_PORTAL_KEEPER)
                                sinclariTrigger->AI()->Talk(SAY_SINCLARI_PORTAL_KEEPER);
                        }
                    }
                    else
                    {
                        uint8 k = instance->GetData(DATA_WAVE_COUNT) < 12 ? 3 : 4;

                        while (k--)
                        {
                            uint32 entry = RAND(NPC_AZURE_INVADER_1, NPC_AZURE_INVADER_2, NPC_AZURE_SPELLBREAKER_1, NPC_AZURE_SPELLBREAKER_2, NPC_AZURE_MAGE_SLAYER_1, NPC_AZURE_MAGE_SLAYER_2, NPC_AZURE_BINDER_1, NPC_AZURE_BINDER_2);
                            DoSummon(entry, me, 2.0f, 20000, TEMPSUMMON_DEAD_DESPAWN);
                        }
                    }
                }
            }

            void SummonedCreatureDies(Creature* summon, Unit* killer) override
            {
                npc_violet_hold_teleportation_portal_commonAI::SummonedCreatureDies(summon, killer);

                if (summon->GetEntry() == NPC_PORTAL_GUARDIAN || summon->GetEntry() == NPC_PORTAL_KEEPER)
                {
                    instance->SetData(DATA_WAVE_COUNT, instance->GetData(DATA_WAVE_COUNT) + 1);
                    me->DespawnOrUnsummon();
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<creature_script_impl>(creature);
        }
};

class npc_violet_hold_teleportation_portal_elite : public CreatureScript
{
    public:
        npc_violet_hold_teleportation_portal_elite() : CreatureScript("npc_violet_hold_teleportation_portal_elite") { }

    private:
        struct creature_script_impl : public npc_violet_hold_teleportation_portal_commonAI
        {
            creature_script_impl(Creature* creature) : npc_violet_hold_teleportation_portal_commonAI(creature) { }

            enum
            {
                ACTION_SUMMON_ATTACKERS = 1,
                ACTION_INVISIBLE        = 2,
            };

            void InitializeAI() override
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_ATTACKERS), me->m_Events.CalculateTime(15000));
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_SUMMON_ATTACKERS:
                        {
                            uint8 k = instance->GetData(DATA_WAVE_COUNT) < 12 ? 3 : 4;

                            while (k--)
                            {
                                uint32 entry = RAND(NPC_AZURE_CAPTAIN_1, NPC_AZURE_RAIDER_1, NPC_AZURE_STALKER_1, NPC_AZURE_SORCEROR_1);
                                DoSummon(entry, me, 2.0f, 20000, TEMPSUMMON_DEAD_DESPAWN);
                            }

                            if (Creature* sinclariTrigger = instance->GetCreature(DATA_SINCLARI_TRIGGER))
                                sinclariTrigger->AI()->Talk(SAY_SINCLARI_ELITE_SQUAD);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INVISIBLE), me->m_Events.CalculateTime(1000));
                        }
                        break;
                    case ACTION_INVISIBLE:
                        me->SetVisible(false);
                        break;
                }
            }

            void SummonedCreatureDies(Creature* summon, Unit* killer) override
            {
                npc_violet_hold_teleportation_portal_commonAI::SummonedCreatureDies(summon, killer);

                if (summons.empty())
                {
                    instance->SetData(DATA_WAVE_COUNT, instance->GetData(DATA_WAVE_COUNT) + 1);
                    me->DespawnOrUnsummon();
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<creature_script_impl>(creature);
        }
};

class npc_violet_hold_teleportation_portal_intro : public CreatureScript
{
    public:
        npc_violet_hold_teleportation_portal_intro() : CreatureScript("npc_violet_hold_teleportation_portal_intro") { }

    private:
        struct creature_script_impl : public npc_violet_hold_teleportation_portal_commonAI
        {
            creature_script_impl(Creature* creature) : npc_violet_hold_teleportation_portal_commonAI(creature) { }

            enum
            {
                ACTION_SUMMON_ATTACKERS = 1,
            };

            void InitializeAI() override
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_ATTACKERS), me->m_Events.CalculateTime(15000));
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_SUMMON_ATTACKERS && instance->GetData(DATA_MAIN_EVENT_STATE) != NOT_STARTED)
                {
                    uint32 entry = RAND(NPC_AZURE_INVADER_1, NPC_AZURE_MAGE_SLAYER_1, NPC_AZURE_BINDER_1);
                    DoSummon(entry, me, 2.0f, 30000, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_ATTACKERS), me->m_Events.CalculateTime(15000));
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<creature_script_impl>(creature);
        }
};

struct violet_hold_trashAI : public ScriptedAI
{
    violet_hold_trashAI(Creature* creature)
        : ScriptedAI(creature)
        , instance(creature->GetInstanceScript())
        , lastWaypointId(0)
    { }

    enum
    {
        SPELL_DESTROY_DOOR_SEAL = 58040,
    };

    InstanceScript* instance;
    EventMap events;
    uint32 lastWaypointId;

    void Reset() override
    {
        events.Reset();
    }

    void SetData(uint32 type, uint32 data) override
    {
        if (type == DATA_PORTAL_LOCATION)
        {
            G3D::Vector3 const* path = nullptr;

            switch (data)
            {
                case 0:
                    lastWaypointId = 5;
                    path = FirstPortalWPs;
                    break;
                case 7:
                    {
                        switch (urand(0, 1))
                        {
                            case 0:
                                lastWaypointId = 8;
                                path = SecondPortalFirstWPs;
                                break;
                            case 1:
                                lastWaypointId = 7;
                                path = SecondPortalSecondWPs;
                                break;
                        }
                    }
                    break;
                case 2:
                    lastWaypointId = 7;
                    path = ThirdPortalWPs;
                    break;
                case 6:
                    lastWaypointId = 8;
                    path = FourthPortalWPs;
                    break;
                case 1:
                    lastWaypointId = 5;
                    path = FifthPortalWPs;
                    break;
                case 5:
                    lastWaypointId = 3;
                    path = SixthPoralWPs;
                    break;
                default:
                    lastWaypointId = 0;
                    path = DefaultPortalWPs;
                    break;
            }

            if (path)
            {
                Movement::MoveSplineInit init(me);

                for (uint8 i = 0; i <= lastWaypointId; i++)
                    init.Path().push_back(path[i]);

                init.SetSmooth();
                init.Launch();

                me->SetHomePosition(path[lastWaypointId].x, path[lastWaypointId].y, path[lastWaypointId].z, float(M_PI));
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REACHED_DOOR), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
            }
        }
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_REACHED_DOOR)
        {
            me->SetReactState(REACT_DEFENSIVE);
            DoCastAOE(SPELL_DESTROY_DOOR_SEAL);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        events.Reset();
    }
};

class npc_violet_hold_azure_saboteur : public CreatureScript
{
    public:
        npc_violet_hold_azure_saboteur() : CreatureScript("npc_violet_hold_azure_saboteur") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_START_MOVEMENT       = 100,
                ACTION_SHIELD_DISRUPTION    = 200,
                ACTION_DESPAWN              = 300,

                SPELL_SHIELD_DISRUPTION     = 58291,
                SPELL_TELEPORT_VISUAL       = 51347,
            };

            void InitializeAI() override
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_MOVEMENT), me->m_Events.CalculateTime(2000));
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_START_MOVEMENT:
                        {
                            uint8 bossId = 0;
                            uint32 pathSize = 0;
                            G3D::Vector3 const* path = nullptr;

                            if (InstanceScript* instance = me->GetInstanceScript())
                            {
                                if (instance->GetData(DATA_WAVE_COUNT) == 6)
                                    bossId = instance->GetData(DATA_1ST_BOSS);
                                else
                                    bossId = instance->GetData(DATA_2ND_BOSS);


                                bossId = DATA_MORAGG;

                                switch (bossId)
                                {
                                    case DATA_MORAGG:
                                        pathSize = SaboteurMoraggPathSize;
                                        path = SaboteurMoraggPath;
                                        break;
                                    case DATA_EREKEM:
                                        pathSize = SaboteurErekemPathSize;
                                        path = SaboteurErekemPath;
                                        break;
                                    case DATA_ICHORON:
                                        pathSize = SaboteurIchoronPathSize;
                                        path = SaboteurIchoronPath;
                                        break;
                                    case DATA_LAVANTHOR:
                                        pathSize = SaboteurLavanthorPathSize;
                                        path = SaboteurLavanthorPath;
                                        break;
                                    case DATA_XEVOZZ:
                                        pathSize = SaboteurXevozzPathSize;
                                        path = SaboteurXevozzPath;
                                        break;
                                    case DATA_ZURAMAT:
                                        pathSize = SaboteurZuramatPathSize;
                                        path = SaboteurZuramatPath;
                                        break;
                                }

                                if (path)
                                    me->GetMotionMaster()->MoveSmoothPath(PATH_INTRO, path, pathSize, false);
                            }
                        }
                        break;
                    case ACTION_SHIELD_DISRUPTION + 0:
                    case ACTION_SHIELD_DISRUPTION + 1:
                    case ACTION_SHIELD_DISRUPTION + 2:
                        {
                            DoCastAOE(SPELL_SHIELD_DISRUPTION);

                            if (action < ACTION_SHIELD_DISRUPTION + 2)
                                me->m_Events.AddEvent(new DelayEventDoAction(me, action + 1), me->m_Events.CalculateTime(1000));
                            else
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DESPAWN), me->m_Events.CalculateTime(2000));
                        }
                        break;
                    case ACTION_DESPAWN:
                        {
                            if (InstanceScript* instance = me->GetInstanceScript())
                                instance->SetData(DATA_START_BOSS_ENCOUNTER, 1);

                            me->CastSpell(me, SPELL_TELEPORT_VISUAL, false);
                            me->DespawnOrUnsummon(1000);
                        }
                        break;
                }
            }

            void MovementInform(uint32 type, uint32 pointId) override
            {
                if (type == EFFECT_MOTION_TYPE && pointId == PATH_INTRO)
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SHIELD_DISRUPTION + 0), me->m_Events.CalculateTime(0));
            }

            void UpdateAI(uint32 diff) override { }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<creature_script_impl>(creature);
        }
};

class npc_violet_hold_azure_invader : public CreatureScript
{
    public:
        npc_violet_hold_azure_invader() : CreatureScript("npc_violet_hold_azure_invader") { }

    private:
        struct creature_script_impl : public violet_hold_trashAI
        {
            creature_script_impl(Creature* creature) : violet_hold_trashAI(creature) { }

            enum
            {
                EVENT_CLEAVE            = 1,
                EVENT_IMPALE            = 2,
                EVENT_BRUTAL_STRIKE     = 3,
                EVENT_SUNDER_ARMOR      = 4,

                SPELL_CLEAVE            = 15496,
                SPELL_IMPALE            = 58459,
                SPELL_BRUTAL_STRIKE     = 58460,
                SPELL_SUNDER_ARMOR      = 58461
            };

            EventMap events;

            void EnterCombat(Unit* /*who*/) override
            {
                switch (me->GetEntry())
                {
                    case NPC_AZURE_INVADER_1:
                        events.ScheduleEvent(EVENT_CLEAVE, 5000);
                        events.ScheduleEvent(EVENT_IMPALE, 4000);
                        break;
                    case NPC_AZURE_INVADER_2:
                        events.ScheduleEvent(EVENT_BRUTAL_STRIKE, 5000);
                        events.ScheduleEvent(EVENT_SUNDER_ARMOR, 4000);
                        break;
                }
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
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_CLEAVE);
                            events.Repeat(8000);
                            break;
                        case EVENT_IMPALE:
                            DoCast(SelectTarget(SELECT_TARGET_RANDOM), SPELL_IMPALE);
                            events.Repeat(10000);
                            break;
                        case EVENT_BRUTAL_STRIKE:
                            DoCastVictim(SPELL_BRUTAL_STRIKE);
                            events.Repeat(7000);
                            break;
                        case EVENT_SUNDER_ARMOR:
                            DoCastVictim(SPELL_SUNDER_ARMOR);
                            events.Repeat(9000, 12000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<creature_script_impl>(creature);
        }
};

class npc_violet_hold_azure_binder : public CreatureScript
{
    public:
        npc_violet_hold_azure_binder() : CreatureScript("npc_violet_hold_azure_binder") { }

    private:
        struct creature_script_impl : public violet_hold_trashAI
        {
            creature_script_impl(Creature* creature) : violet_hold_trashAI(creature) { }

            enum
            {
                EVENT_ARCANE_EXPLOSION  = 1,
                EVENT_ARCANE_BARRAGE    = 2,
                EVENT_FROST_NOVA        = 3,
                EVENT_FROSTBOLT         = 4,

                SPELL_ARCANE_BARRAGE    = 58456,
                SPELL_ARCANE_EXPLOSION  = 58455,
                SPELL_FROST_NOVA        = 58458,
                SPELL_FROSTBOLT         = 58457,
            };

            void EnterCombat(Unit* /*who*/) override
            {
                switch (me->GetEntry())
                {
                    case NPC_AZURE_BINDER_1:
                        events.ScheduleEvent(EVENT_ARCANE_EXPLOSION, 5000);
                        events.ScheduleEvent(EVENT_ARCANE_BARRAGE, 4000);
                        break;
                    case NPC_AZURE_BINDER_2:
                        events.ScheduleEvent(EVENT_FROST_NOVA, 5000);
                        events.ScheduleEvent(EVENT_FROSTBOLT, 4000);
                        break;
                }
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
                        case EVENT_ARCANE_EXPLOSION:
                            DoCastAOE(SPELL_ARCANE_EXPLOSION);
                            events.Repeat(8000);
                            break;
                        case EVENT_ARCANE_BARRAGE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f))
                                    DoCast(target, SPELL_ARCANE_BARRAGE);

                                events.Repeat(10000);
                            }
                            break;
                        case EVENT_FROST_NOVA:
                            DoCastAOE(SPELL_FROST_NOVA);
                            events.Repeat(7000);
                            break;
                        case EVENT_FROSTBOLT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f))
                                    DoCast(target, SPELL_FROSTBOLT);

                                events.Repeat(9000, 12000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<creature_script_impl>(creature);
        }
};

class npc_violet_hold_azure_mage_slayer : public CreatureScript
{
    public:
        npc_violet_hold_azure_mage_slayer() : CreatureScript("npc_violet_hold_azure_mage_slayer") { }

    private:
        struct creature_script_impl : public violet_hold_trashAI
        {
            creature_script_impl(Creature* creature) : violet_hold_trashAI(creature) { }

            enum
            {
                EVENT_LOCK                  = 1,
                EVENT_ARCANE_EMPOWERMENT    = 2,

                SPELL_ARCANE_EMPOWERMENT    = 58469,
                SPELL_SPELL_LOCK            = 30849
            };

            void EnterCombat(Unit* /*who*/) override
            {
                switch (me->GetEntry())
                {
                    case NPC_AZURE_MAGE_SLAYER_1:
                        events.ScheduleEvent(EVENT_LOCK, 5000);
                        break;
                    case NPC_AZURE_MAGE_SLAYER_2:
                        events.ScheduleEvent(EVENT_ARCANE_EMPOWERMENT, 5000);
                        break;
                }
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
                        case EVENT_LOCK:
                            DoCast(me, SPELL_ARCANE_EMPOWERMENT);
                            events.Repeat(14000);
                            break;
                        case EVENT_ARCANE_EMPOWERMENT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f))
                                    DoCast(target, SPELL_SPELL_LOCK);

                                events.Repeat(9000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<creature_script_impl>(creature);
        }
};

class npc_violet_hold_azure_raider : public CreatureScript
{
    public:
        npc_violet_hold_azure_raider() : CreatureScript("npc_violet_hold_azure_raider") { }

    private:
        struct creature_script_impl : public violet_hold_trashAI
        {
            creature_script_impl(Creature* creature) : violet_hold_trashAI(creature) { }

            enum
            {
                EVENT_CONCUSSION_BLOW   = 1,
                EVENT_MAGIC_REFLECTION  = 2,

                SPELL_CONCUSSION_BLOW   = 52719,
                SPELL_MAGIC_REFLECTION  = 60158
            };

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_CONCUSSION_BLOW, 5000);
                events.ScheduleEvent(EVENT_MAGIC_REFLECTION, 8000);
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
                        case EVENT_CONCUSSION_BLOW:
                            DoCastVictim(SPELL_CONCUSSION_BLOW);
                            events.Repeat(5000);
                            break;
                        case EVENT_MAGIC_REFLECTION:
                            DoCast(me, SPELL_MAGIC_REFLECTION);
                            events.Repeat(10000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<creature_script_impl>(creature);
        }
};

class npc_violet_hold_azure_stalker : public CreatureScript
{
    public:
        npc_violet_hold_azure_stalker() : CreatureScript("npc_violet_hold_azure_stalker") { }

    private:
        struct creature_script_impl : public violet_hold_trashAI
        {
            creature_script_impl(Creature* creature) : violet_hold_trashAI(creature) { }

            enum
            {
                EVENT_TACTICAL_BLINK    = 1,

                SPELL_BACKSTAB          = 58471,
                SPELL_TACTICAL_BLINK    = 58470,
            };

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_TACTICAL_BLINK, 8000);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_TACTICAL_BLINK)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f))
                    {
                        DoCast(target, SPELL_TACTICAL_BLINK);
                        me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_BACKSTAB, target->GetGUID()), me->m_Events.CalculateTime(1300));
                    }

                    events.ScheduleEvent(EVENT_TACTICAL_BLINK, 8000);
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<creature_script_impl>(creature);
        }
};

class npc_violet_hold_azure_spellbreaker : public CreatureScript
{
    public:
        npc_violet_hold_azure_spellbreaker() : CreatureScript("npc_violet_hold_azure_spellbreaker") { }

    private:
        struct creature_script_impl : public violet_hold_trashAI
        {
            creature_script_impl(Creature* creature) : violet_hold_trashAI(creature) { }

            enum
            {
                EVENT_ARCANE_BLAST  = 1,
                EVENT_SLOW          = 2,
                EVENT_CHAINS_OF_ICE = 3,
                EVENT_CONE_OF_COLD  = 4,

                SPELL_ARCANE_BLAST  = 58462,
                SPELL_SLOW          = 25603,
                SPELL_CHAINS_OF_ICE = 58464,
                SPELL_CONE_OF_COLD  = 58463,
            };

            void EnterCombat(Unit* /*who*/) override
            {
                switch (me->GetEntry())
                {
                    case NPC_AZURE_SPELLBREAKER_1:
                        events.ScheduleEvent(EVENT_ARCANE_BLAST, 5000);
                        events.ScheduleEvent(EVENT_SLOW, 4000);
                        break;
                    case NPC_AZURE_SPELLBREAKER_2:
                        events.ScheduleEvent(EVENT_CHAINS_OF_ICE, 5000);
                        events.ScheduleEvent(EVENT_CONE_OF_COLD, 4000);
                        break;
                }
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
                        case EVENT_ARCANE_BLAST:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f))
                                    DoCast(target, SPELL_ARCANE_BLAST);

                                events.Repeat(6000);
                            }
                            break;
                        case EVENT_SLOW:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f))
                                    DoCast(target, SPELL_SLOW);

                                events.Repeat(5000);
                            }
                            break;
                        case EVENT_CHAINS_OF_ICE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f))
                                    DoCast(target, SPELL_CHAINS_OF_ICE);

                                events.Repeat(7000);
                            }
                            break;
                        case EVENT_CONE_OF_COLD:
                            DoCast(me, SPELL_CONE_OF_COLD);
                            events.Repeat(5000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<creature_script_impl>(creature);
        }
};

class npc_violet_hold_azure_captain : public CreatureScript
{
    public:
        npc_violet_hold_azure_captain() : CreatureScript("npc_violet_hold_azure_captain") { }

    private:
        struct  creature_script_impl : public violet_hold_trashAI
        {
            creature_script_impl(Creature* creature) : violet_hold_trashAI(creature) { }

            enum
            {
                EVENT_MORTAL_STRIKE         = 1,
                EVENT_WHIRLWIND_OF_STEEL    = 2,

                SPELL_MORTAL_STRIKE         = 32736,
                SPELL_WHIRLWIND_OF_STEEL    = 41057
            };

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_MORTAL_STRIKE, 5000);
                events.ScheduleEvent(EVENT_WHIRLWIND_OF_STEEL, 8000);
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
                        case EVENT_MORTAL_STRIKE:
                            DoCastVictim(SPELL_MORTAL_STRIKE);
                            events.Repeat(5000);
                            break;
                        case EVENT_WHIRLWIND_OF_STEEL:
                            DoCast(me, SPELL_WHIRLWIND_OF_STEEL);
                            events.Repeat(8000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<creature_script_impl>(creature);
        }
};

class npc_violet_hold_azure_sorceror : public CreatureScript
{
    public:
        npc_violet_hold_azure_sorceror() : CreatureScript("npc_violet_hold_azure_sorceror") { }

    private:
        struct  creature_script_impl : public violet_hold_trashAI
        {
            creature_script_impl(Creature* creature) : violet_hold_trashAI(creature) { }

            enum
            {
                EVENT_ARCANE_STREAM     = 1,
                EVENT_MANA_DETONATION   = 2,

                SPELL_ARCANE_STREAM     = 60181,
                SPELL_MANA_DETONATION   = 60182,
            };

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_ARCANE_STREAM, 4000);
                events.ScheduleEvent(EVENT_MANA_DETONATION, 0);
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
                        case EVENT_ARCANE_STREAM:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 35.0f))
                                    DoCast(target, SPELL_ARCANE_STREAM);

                                events.Repeat(5000, 10000);
                            }
                            break;
                        case EVENT_MANA_DETONATION:
                            DoCastAOE(SPELL_MANA_DETONATION);
                            events.Repeat(2000, 6000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<creature_script_impl>(creature);
        }
};

class npc_violet_hold_defense_system : public CreatureScript
{
    public:
        npc_violet_hold_defense_system() : CreatureScript("npc_violet_hold_defense_system") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_ARCANE_LIGHTNING             = 1,

                SPELL_ARCANE_LIGHTNING_DAMAGE       = 57912,
                SPELL_ARCANE_LIGHTNING_INSTAKILL    = 58152,
                SPELL_ARCANE_LIGHTNING_DUMMY        = 57930,
            };

            void InitializeAI() override
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ARCANE_LIGHTNING + 0), me->m_Events.CalculateTime(4000));
            }
            
            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_ARCANE_LIGHTNING + 0:
                    case ACTION_ARCANE_LIGHTNING + 1:
                        {
                            DoCastAOE(SPELL_ARCANE_LIGHTNING_DAMAGE);
                            DoCastAOE(SPELL_ARCANE_LIGHTNING_DUMMY);

                            if (action < ACTION_ARCANE_LIGHTNING + 1)
                                me->m_Events.AddEvent(new DelayEventDoAction(me, action + 1), me->m_Events.CalculateTime(1000));
                            else
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ARCANE_LIGHTNING + 2), me->m_Events.CalculateTime(1000));
                        }
                        break;
                    case ACTION_ARCANE_LIGHTNING + 2:
                        DoCastAOE(SPELL_ARCANE_LIGHTNING_INSTAKILL);
                        me->DespawnOrUnsummon(500);
                        break;
                }
            }

            void UpdateAI(uint32 diff) override { }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }
};

class go_activation_crystal : public GameObjectScript
{
    public:
        go_activation_crystal() : GameObjectScript("go_activation_crystal") { }

    private:
        enum
        {
            SPELL_CRYSTAL_ACTIVATION = 57804,
        };

        bool OnGossipHello(Player* player, GameObject* /*go*/) override
        {
            player->CastSpell(player, SPELL_CRYSTAL_ACTIVATION, true);
            return false;
        }
};

// 58040 - Destroy Door Seal
class spell_violet_hold_destroy_door_seal : public SpellScriptLoader
{
    public:
        spell_violet_hold_destroy_door_seal() : SpellScriptLoader("spell_violet_hold_destroy_door_seal") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            bool Load() override
            {
                instance = GetUnitOwner()->GetInstanceScript();
                return instance != nullptr;
            }

            void PeriodicTick(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (uint32 integrity = instance->GetData(DATA_DOOR_INTEGRITY))
                    instance->SetData(DATA_DOOR_INTEGRITY, integrity - 1);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::PeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }

        private:
            InstanceScript* instance = nullptr;
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

// 58008 - Portal Periodic
class spell_violet_hold_portal_periodic : public SpellScriptLoader
{
    public:
        spell_violet_hold_portal_periodic() : SpellScriptLoader("spell_violet_hold_portal_periodic") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void PeriodicTick(AuraEffect const* aurEff)
            {
                PreventDefaultAction();

                if (GetTarget()->IsAIEnabled())
                    GetTarget()->GetAI()->SetData(DATA_PORTAL_PERIODIC_TICK, aurEff->GetTickNumber());
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::PeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

// 62138 - Teleport to Inside Violet Hold
class spell_violet_hold_teleport_player : public SpellScriptLoader
{
    public:
        spell_violet_hold_teleport_player() : SpellScriptLoader("spell_violet_hold_teleport_player") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_TELEPORT_PLAYER_EFFECT = 62139,
            };

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, SPELL_TELEPORT_PLAYER_EFFECT, true);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

void AddSC_violet_hold()
{
    new npc_violet_hold_sinclari();
    new npc_violet_hold_teleportation_portal();
    new npc_violet_hold_teleportation_portal_elite();
    new npc_violet_hold_teleportation_portal_intro();
    new npc_violet_hold_azure_invader();
    new npc_violet_hold_azure_spellbreaker();
    new npc_violet_hold_azure_binder();
    new npc_violet_hold_azure_mage_slayer();
    new npc_violet_hold_azure_captain();
    new npc_violet_hold_azure_sorceror();
    new npc_violet_hold_azure_raider();
    new npc_violet_hold_azure_stalker();
    new npc_violet_hold_azure_saboteur();
    new npc_violet_hold_defense_system();

    new go_activation_crystal();

    new spell_violet_hold_destroy_door_seal();
    new spell_violet_hold_portal_periodic();
    new spell_violet_hold_teleport_player();
}

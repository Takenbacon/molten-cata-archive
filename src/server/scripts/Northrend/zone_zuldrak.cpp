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

/*####
## npc_drakuru_shackles
####*/

enum DrakuruShackles
{
    NPC_RAGECLAW                             = 29686,
    QUEST_TROLLS_IS_GONE_CRAZY               = 12861,
    SPELL_LEFT_CHAIN                         = 59951,
    SPELL_RIGHT_CHAIN                        = 59952,
    SPELL_UNLOCK_SHACKLE                     = 55083,
    SPELL_FREE_RAGECLAW                      = 55223
};

class npc_drakuru_shackles : public CreatureScript
{
public:
    npc_drakuru_shackles() : CreatureScript("npc_drakuru_shackles") { }

    struct npc_drakuru_shacklesAI : public ScriptedAI
    {
        npc_drakuru_shacklesAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            // Check before as reset is called on death as well respawning new rageclaw
            if (!_rageclawGUID.IsEmpty() || !me->IsAlive())
                return;

            _rageclawGUID.Clear();
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

            float x, y, z;
            me->GetClosePoint(x, y, z, me->GetObjectSize() / 3, 0.1f);

            if (Creature* summon = me->SummonCreature(NPC_RAGECLAW, x, y, z, 0, TEMPSUMMON_DEAD_DESPAWN, 1000))
            {
                _rageclawGUID = summon->GetGUID();
                LockRageclaw(summon);
            }
        }

        void LockRageclaw(Creature* rageclaw)
        {
            // pointer check not needed
            me->SetInFront(rageclaw);
            rageclaw->SetInFront(me);

            DoCast(rageclaw, SPELL_LEFT_CHAIN, true);
            DoCast(rageclaw, SPELL_RIGHT_CHAIN, true);
        }

        void UnlockRageclaw(Unit* who, Creature* rageclaw)
        {
            if (!who)
                return;

            // pointer check not needed
            DoCast(rageclaw, SPELL_FREE_RAGECLAW, true);

            me->Kill(me);
        }

        void SpellHit(Unit* caster, const SpellInfo* spell) override
        {
            if (spell->Id == SPELL_UNLOCK_SHACKLE)
            {
                if (caster->ToPlayer()->GetQuestStatus(QUEST_TROLLS_IS_GONE_CRAZY) == QUEST_STATUS_INCOMPLETE)
                {
                    if (Creature* rageclaw = ObjectAccessor::GetCreature(*me, _rageclawGUID))
                    {
                        UnlockRageclaw(caster, rageclaw);
                        _rageclawGUID.Clear();
                        caster->ToPlayer()->KilledMonster(rageclaw->GetCreatureTemplate(), _rageclawGUID);
                        me->DespawnOrUnsummon();
                    }
                    else
                        me->setDeathState(JUST_DIED);
                }
            }
        }

        private:
            ObjectGuid _rageclawGUID;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_drakuru_shacklesAI(creature);
    }
};

/*####
## npc_captured_rageclaw
####*/

enum Rageclaw
{
    SPELL_UNSHACKLED                         = 55085,
    SPELL_KNEEL                              = 39656,
    SAY_RAGECLAW                             = 0
};

class npc_captured_rageclaw : public CreatureScript
{
public:
    npc_captured_rageclaw() : CreatureScript("npc_captured_rageclaw") { }

    struct npc_captured_rageclawAI : public ScriptedAI
    {
        npc_captured_rageclawAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            me->setFaction(35);
            DoCast(me, SPELL_KNEEL, true); // Little Hack for kneel - Thanks Illy :P
        }

        void MoveInLineOfSight(Unit* /*who*/) override { }

        void SpellHit(Unit* /*caster*/, const SpellInfo* spell) override
        {
            if (spell->Id == SPELL_FREE_RAGECLAW)
            {
                me->RemoveAurasDueToSpell(SPELL_LEFT_CHAIN);
                me->RemoveAurasDueToSpell(SPELL_RIGHT_CHAIN);
                me->RemoveAurasDueToSpell(SPELL_KNEEL);
                me->setFaction(me->GetCreatureTemplate()->faction);
                DoCast(me, SPELL_UNSHACKLED, true);
                Talk(SAY_RAGECLAW);
                me->GetMotionMaster()->MoveRandom(10);
                me->DespawnOrUnsummon(10000);
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_captured_rageclawAI(creature);
    }
};


/*####
## npc_released_offspring_harkoa
####*/

class npc_released_offspring_harkoa : public CreatureScript
{
public:
    npc_released_offspring_harkoa() : CreatureScript("npc_released_offspring_harkoa") { }

    struct npc_released_offspring_harkoaAI : public ScriptedAI
    {
        npc_released_offspring_harkoaAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            float x, y, z;
            me->GetClosePoint(x, y, z, me->GetObjectSize() / 3, 25.0f);
            me->GetMotionMaster()->MovePoint(0, x, y, z);
        }

        void MovementInform(uint32 Type, uint32 /*uiId*/) override
        {
            if (Type != POINT_MOTION_TYPE)
                return;
            me->DespawnOrUnsummon();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_released_offspring_harkoaAI(creature);
    }
};

/*######
## npc_crusade_recruit
######*/

enum CrusadeRecruit
{
    SPELL_QUEST_CREDIT                       = 50633,
    QUEST_TROLL_PATROL_INTESTINAL_FORTITUDE  = 12509,
    SAY_RECRUIT                              = 0
};

enum CrusadeRecruitEvents
{
    EVENT_RECRUIT_1                          = 1,
    EVENT_RECRUIT_2                          = 2
};

class npc_crusade_recruit : public CreatureScript
{
public:
    npc_crusade_recruit() : CreatureScript("npc_crusade_recruit") { }

    struct npc_crusade_recruitAI : public ScriptedAI
    {
        npc_crusade_recruitAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
        }

        void Initialize()
        {
            _heading = me->GetOrientation();
        }

        void Reset() override
        {
            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_COWER);
            Initialize();
        }

        void UpdateAI(uint32 diff) override
        {
            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_RECRUIT_1:
                        me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                        Talk(SAY_RECRUIT);
                        _events.ScheduleEvent(EVENT_RECRUIT_2, 3000);
                        break;
                    case EVENT_RECRUIT_2:
                        me->SetWalk(true);
                        me->GetMotionMaster()->MovePoint(0, me->GetPositionX() + (std::cos(_heading) * 10), me->GetPositionY() + (std::sin(_heading) * 10), me->GetPositionZ());
                        me->DespawnOrUnsummon(5000);
                        break;
                    default:
                        break;
                }
            }

            if (!UpdateVictim())
                return;
        }

        void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
        {
            _events.ScheduleEvent(EVENT_RECRUIT_1, 100);
            player->CLOSE_GOSSIP_MENU();
            me->CastSpell(player, SPELL_QUEST_CREDIT, true);
            me->SetFacingToObject(player);
        }

        private:
        EventMap _events;
        float    _heading; // Store creature heading
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_crusade_recruitAI(creature);
    }
};

class npc_betrayal_drakuru_base : public CreatureScript
{
public:
    npc_betrayal_drakuru_base() : CreatureScript("npc_betrayal_drakuru_base") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_INFILTRATING_VOLTARUS_KC      = 52224,
            SPELL_SO_FAR_SO_BAD_KC              = 52253,
            SPELL_HAZARDOUS_MATERIALS_KC        = 52355,
            SPELL_SABOTAGE_KC_1                 = 52680,
            SPELL_SABOTAGE_KC_2                 = 52675,
            SPELL_PLAYER_DRAKURU_TELEPORT       = 52863,

            ENTRY_SUMMONED_DRAKURU              = 28998
        };

        void sGossipSelect(Player* player, uint32 /*sender*/, uint32 action) override
        {
            switch (action)
            {
                case 0:
                    DoCast(player, SPELL_PLAYER_DRAKURU_TELEPORT, true);

                    if (Creature* drakuru = me->SummonCreature(ENTRY_SUMMONED_DRAKURU, 6175.25f, -2017.66f, 590.961f, 2.9845f))
                    {
                        drakuru->setActive(true);
                        drakuru->AI()->SetGUID(player->GetGUID());
                    }
                    break;
                case 1:
                    DoCast(player, SPELL_INFILTRATING_VOLTARUS_KC);
                    break;
                case 2:
                    DoCast(player, SPELL_SO_FAR_SO_BAD_KC);
                    break;
                case 3:
                    DoCast(player, SPELL_HAZARDOUS_MATERIALS_KC);
                    break;
                case 4:
                    DoCast(player, SPELL_SABOTAGE_KC_1);
                    break;
                case 5:
                    DoCast(player, SPELL_SABOTAGE_KC_2);
                    break;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

Position const TrollPositions[4] =
{
    { 6184.15f, -1970.17f, 586.842f, 4.59022f },
    { 6222.85f, -2026.63f, 586.842f, 3.00197f },
    { 6127.51f, -2008.65f, 586.842f, 6.16101f },
    { 6166.28f, -2065.31f, 586.842f, 1.44862f }
};

Position const BunnyLocations[2] =
{
    { 6144.0097f, -2011.8000f, 590.9630f, 6.1610f },
    { 6181.5097f, -2032.4300f, 590.9609f, 1.0122f }
};

Position const ArthasMovePoint = { 6164.27f, -2016.9f, 590.878f, 0.0f };

Position const LastWishSP = { 6185.99f, -2029.7f, 590.878f, 0.0f };

class npc_betrayal_drakuru : public CreatureScript
{
public:
    npc_betrayal_drakuru() : CreatureScript("npc_betrayal_drakuru") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), rp(false), summons(me) { }
        
        enum
        {
            EVENT_TELEPORT_VISUAL           = 1,
            EVENT_SUMMON_TROLLS,
            EVENT_TALK_1,
            EVENT_DROP_DIGUISE,
            EVENT_TALK_2,
            EVENT_TURN_HOSTILE,

            EVENT_COMBAT_TALK,
            EVENT_COMBAT_SHADOW_BOLT,
            EVENT_COMBAT_THROW_CYSTAL,

            EVENT_TALK_6,
            EVENT_SPAWN_PORTAL,
            EVENT_SUMMON_ARTHAS,
            EVENT_TALK_7,
            EVENT_ARTHAS_TALK_7,
            EVENT_ARTHAS_TALK_8,
            EVENT_KILL_DRAKURU,
            EVENT_DRAKURU_DEATH_1,
            EVENT_DRAKURU_DEATH_2,
            EVENT_SPAWN_SKULL,
            EVENT_ARTHAS_TALK,
            EVENT_ARTHAS_LEAVE,
            EVENT_FINISH,

            NPC_SUMMON_VISUAL_BUNNY         = 29100,
            NPC_OTHER_BUNNY                 = 28960,
            NPC_BLIGHTHOOD_TROLL            = 28931,
            NPC_ARTHAS                      = 28498,

            GO_SKULL                        = 191458,
            GO_LAST_WISH                    = 202357,

            SPELL_TELEPORT_VISUAL           = 51347,
            SPELL_SPOTLIGHT                 = 53104,
            SPELL_DROP_DISGUISE             = 54089,
            SPELL_ARTHAS_PORTAL             = 51807,
            SPELL_TOUCH_OF_DEATH            = 54236,
            SPELL_DRAKURU_DEATH             = 54248,
            SPELL_DRAKURU_SKILL_MISSILE     = 54250,

            SPELL_SHADOW_BOLT               = 54113,
            SPELL_THROW_BLIGHT_CRYSTAL      = 54087,

            VISUAL_TELEPORT                 = 1,
            VISUAL_SPOTLIGHT                = 2,
        };

        void SetGUID(ObjectGuid guid, int32 /*id*/) override
        {
            rp = true;
            playerGUID = guid;
            me->SetCustomVisibility(CUSTOM_VISIBILITY_SCRIPT, ObjectGuid::Empty);
            events.ScheduleEvent(EVENT_TELEPORT_VISUAL, 5000);
        }

        void DoVisual(uint8 visual)
        {
            if (visual == VISUAL_TELEPORT)
            {
                for (uint8 i = 0; i < 4; i++)
                {
                    if (Creature* bunny = me->SummonCreature(NPC_SUMMON_VISUAL_BUNNY, TrollPositions[i]))
                        bunnies.push_back(bunny->GetGUID());
                }
            }

            for (auto& guid : bunnies)
                if (Creature* bunny = ObjectAccessor::GetCreature(*me, guid))
                    bunny->CastSpell(bunny, visual == VISUAL_TELEPORT ? SPELL_TELEPORT_VISUAL : SPELL_SPOTLIGHT);
        }

        void DoSummonTrolls()
        {
            for (uint8 i = 0; i < 4; i++)
            {
                if (Creature* troll = me->SummonCreature(NPC_BLIGHTHOOD_TROLL, TrollPositions[i]))
                {
                    trolls.push_back(troll->GetGUID());
                    troll->AI()->SetGUID(me->GetGUID(), 0);
                    troll->AI()->SetGUID(playerGUID, 1);
                    troll->AI()->SetGUID(bunnies[i], 2);
                }
            }

            me->UpdateObjectVisibility();
        }

        void DoTurnTrollsHostile()
        {
            for (auto& guid : trolls)
                if (Creature* troll = ObjectAccessor::GetCreature(*me, guid))
                    troll->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        }

        void StartAttack()
        {
            me->setFaction(974);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
            SetCombatMovement(false);
            rp = false;

            if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
            {
                if (player->IsWithinDist(me, 100.0f))
                {
                    AttackStart(player);
                    return;
                }
            }

            me->DespawnOrUnsummon();
        }

        void DoSpawnPortal()
        {
            if (Creature* bunny = me->SummonCreature(NPC_OTHER_BUNNY, BunnyLocations[0]))
                bunny->CastSpell(bunny, SPELL_ARTHAS_PORTAL);
        }

        void DoSpawnArthas()
        {
            if (Creature* arthas = me->SummonCreature(NPC_ARTHAS, BunnyLocations[0]))
            {
                arthasGUID = arthas->GetGUID();
                me->SetFacingToObject(arthas);
                arthas->GetMotionMaster()->MoveSplinePoint(ArthasMovePoint);
            }
        }

        void JustSummoned(Creature* summoned) override
        {
            if (summoned->GetEntry() != NPC_BLIGHTHOOD_TROLL)
                summoned->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, playerGUID);

            summons.Summon(summoned);
        }

        void JustSummonedGO(GameObject* go) override
        {
            if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                go->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, playerGUID);
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (!rp && me->HealthBelowPctDamaged(10, damage))
            {
                rp = true;
                damage = 0;
                events.Reset();
                me->SetRegeneratingHealth(false);
                ScriptedAI::EnterEvadeMode();
                me->setFaction(2082);
                Talk(5, playerGUID, true);
                DespawnCreatureContainer(trolls);
            }
        }

        void JustReachedHome() override
        {
            if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                me->SetFacingToObject(player);

            events.ScheduleEvent(EVENT_TALK_6, 2000);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.Reset();
            events.ScheduleEvent(EVENT_COMBAT_TALK, 8000);
            events.ScheduleEvent(EVENT_COMBAT_SHADOW_BOLT, 0);
            events.ScheduleEvent(EVENT_COMBAT_THROW_CYSTAL, urand(8000, 15000));
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim() && !rp)
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    // INTRO
                    case EVENT_TELEPORT_VISUAL:
                        Talk(0, playerGUID, true);
                        DoVisual(VISUAL_TELEPORT);
                        events.ScheduleEvent(EVENT_SUMMON_TROLLS, 500);
                        break;
                    case EVENT_SUMMON_TROLLS:
                        DoSummonTrolls();
                        events.ScheduleEvent(EVENT_TALK_1, 7000);
                        events.ScheduleEvent(EVENT_DROP_DIGUISE, 5500);
                        break;
                    case EVENT_TALK_1:
                        Talk(1, playerGUID, true);
                        break;
                    case EVENT_DROP_DIGUISE:
                        DoCast(SPELL_DROP_DISGUISE);
                        Talk(8, playerGUID, true);
                        events.ScheduleEvent(EVENT_TALK_2, 10000);
                        break;
                    case EVENT_TALK_2:
                        Talk(2, playerGUID, true);
                        events.ScheduleEvent(EVENT_TURN_HOSTILE, 3000);
                        break;
                    case EVENT_TURN_HOSTILE:
                        Talk(3, playerGUID, true);
                        DoVisual(VISUAL_SPOTLIGHT);
                        DoTurnTrollsHostile();
                        StartAttack();
                        break;
                    // COMBAT
                    case EVENT_COMBAT_TALK:
                        Talk(4, playerGUID, true);
                        events.ScheduleEvent(EVENT_COMBAT_TALK, 20000);
                        break;
                    case EVENT_COMBAT_SHADOW_BOLT:
                        DoCastVictim(SPELL_SHADOW_BOLT);
                        events.ScheduleEvent(EVENT_COMBAT_SHADOW_BOLT, urand(3000, 7000));
                        break;
                    case EVENT_COMBAT_THROW_CYSTAL:
                        DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true), SPELL_THROW_BLIGHT_CRYSTAL);
                        events.ScheduleEvent(EVENT_COMBAT_THROW_CYSTAL, urand(15000, 35000));
                        break;
                    // OUTRO
                    case EVENT_TALK_6:
                        Talk(6, playerGUID, true);
                        events.ScheduleEvent(EVENT_SPAWN_PORTAL, 2000);
                        break;
                    case EVENT_SPAWN_PORTAL:
                        DoSpawnPortal();
                        events.ScheduleEvent(EVENT_SUMMON_ARTHAS, 1000);
                        break;
                    case EVENT_SUMMON_ARTHAS:
                        DoSpawnArthas();
                        events.ScheduleEvent(EVENT_TALK_7, 5000);
                        break;
                    case EVENT_TALK_7:
                        Talk(7, playerGUID, true);
                        events.ScheduleEvent(EVENT_ARTHAS_TALK_7, 7000);
                        break;
                    case EVENT_ARTHAS_TALK_7:
                        if (Creature* arthas = ObjectAccessor::GetCreature(*me, arthasGUID))
                            arthas->AI()->Talk(7, playerGUID, true);

                        events.ScheduleEvent(EVENT_ARTHAS_TALK_8, 6000);
                        break;
                    case EVENT_ARTHAS_TALK_8:
                        if (Creature* arthas = ObjectAccessor::GetCreature(*me, arthasGUID))
                            arthas->AI()->Talk(8, playerGUID, true);

                        events.ScheduleEvent(EVENT_KILL_DRAKURU, 1000);
                        break;
                    case EVENT_KILL_DRAKURU:
                        if (Creature* arthas = ObjectAccessor::GetCreature(*me, arthasGUID))
                            arthas->CastSpell(me, SPELL_TOUCH_OF_DEATH);

                        events.ScheduleEvent(EVENT_DRAKURU_DEATH_1, 3200);
                        break;
                    case EVENT_DRAKURU_DEATH_1:
                        DoCast(me, SPELL_DRAKURU_DEATH, true);
                        me->CastSpell(BunnyLocations[1].GetPositionX(), BunnyLocations[1].GetPositionY(), BunnyLocations[1].GetPositionZ(), SPELL_DRAKURU_SKILL_MISSILE, true);
                        DoCast(me, SPELL_DRAKURU_SKILL_MISSILE, true);
                        me->SetStandState(UNIT_STAND_STATE_DEAD);
                        events.ScheduleEvent(EVENT_DRAKURU_DEATH_2, 1000);
                        break;
                    case EVENT_DRAKURU_DEATH_2:
                        if (Creature* arthas = ObjectAccessor::GetCreature(*me, arthasGUID))
                            arthas->RemoveAurasDueToSpell(SPELL_TOUCH_OF_DEATH);

                        me->SetFlag(UNIT_DYNAMIC_FLAGS, UNIT_DYNFLAG_DEAD);
                        me->SetFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_FEIGN_DEATH);
                        events.ScheduleEvent(EVENT_SPAWN_SKULL, 1000);
                        events.ScheduleEvent(EVENT_ARTHAS_TALK, 8000);
                        break;
                    case EVENT_SPAWN_SKULL:
                        me->SummonGameObject(GO_SKULL, BunnyLocations[1].GetPositionX(), BunnyLocations[1].GetPositionY(), BunnyLocations[1].GetPositionZ(), 0.0f, 0.0f, 0.0f, 1.0f, 120);
                        me->SummonGameObject(GO_LAST_WISH, LastWishSP.GetPositionX(), LastWishSP.GetPositionY(), LastWishSP.GetPositionZ(), 0.0f, 0.0f, 0.0f, 1.0f, 120);
                        break;
                    case EVENT_ARTHAS_TALK:
                        if (Creature* arthas = ObjectAccessor::GetCreature(*me, arthasGUID))
                        {
                            if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                                arthas->SetFacingToObject(player);

                            arthas->AI()->Talk(9, playerGUID, true);
                            arthas->m_Events.AddEvent(new DelayEventTalkTo(arthas, 10, playerGUID, true), arthas->m_Events.CalculateTime(5000));
                            arthas->m_Events.AddEvent(new DelayEventTalkTo(arthas, 11, playerGUID, true), arthas->m_Events.CalculateTime(16000));
                            arthas->m_Events.AddEvent(new DelayEventTalkTo(arthas, 12, playerGUID, true), arthas->m_Events.CalculateTime(21000));
                        }

                        events.ScheduleEvent(EVENT_ARTHAS_LEAVE, 22000);
                        break;
                    case EVENT_ARTHAS_LEAVE:
                        if (Creature* arthas = ObjectAccessor::GetCreature(*me, arthasGUID))
                        {
                            arthas->GetMotionMaster()->MoveSplinePoint(BunnyLocations[0]);
                            arthas->DespawnOrUnsummon(arthas->GetSplineDuration());
                            events.ScheduleEvent(EVENT_FINISH, arthas->GetSplineDuration() + 1000);
                        }
                        break;
                    case EVENT_FINISH:
                        summons.DespawnAll();
                        me->DespawnOrUnsummon(60000);
                        break;
                }
            }

            if (!rp)
                DoMeleeAttackIfReady();
        }

        bool IsCustomVisibleFor(WorldObject const* obj) override
        {
            if (obj->GetTypeId() == TYPEID_PLAYER && obj->GetGUID() == playerGUID)
                return true;

            for (auto guid : trolls)
                if (obj->GetGUID() == guid)
                    return true;

            return false;
        }

        void EnterEvadeMode() override
        {
            me->DespawnOrUnsummon();
        }

        void OnDespawn() override
        {
            summons.DespawnAll();
        }

    private:
        EventMap events;
        ObjectGuid playerGUID;
        ObjectGuid arthasGUID;
        GuidVector trolls;
        GuidVector bunnies;
        SummonList summons;
        bool rp;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class npc_betrayal_blightblood_troll : public CreatureScript
{
public:
    npc_betrayal_blightblood_troll() : CreatureScript("npc_betrayal_blightblood_troll") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void InitializeAI() override
        {
            me->SetCustomVisibility(CUSTOM_VISIBILITY_SCRIPT, ObjectGuid::Empty);
        }

        void SetGUID(ObjectGuid guid, int32 id) override
        {
            switch (id)
            {
                case 0:
                    drakuruGUID = guid;
                    break;
                case 1:
                    playerGUID = guid;
                    break;
                case 2:
                    bunnyGuid = guid;
                    break;
            }

            me->UpdateObjectVisibility();
        }

        void OnCharmed(bool apply) override
        {
            if (apply)
            {
                if (Creature* bunny = ObjectAccessor::GetCreature(*me, bunnyGuid))
                    bunny->RemoveAurasDueToSpell(53104);
            }

            ScriptedAI::OnCharmed(apply);
        }

        bool IsCustomVisibleFor(WorldObject const* obj) override
        {
            return obj->GetGUID() == drakuruGUID
                || obj->GetGUID() == playerGUID
                || obj->GetGUID() == bunnyGuid;
        }

        ObjectGuid drakuruGUID;
        ObjectGuid playerGUID;
        ObjectGuid bunnyGuid;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

/*######
## Quest 12916: Our Only Hope!
## go_scourge_enclosure
######*/

enum ScourgeEnclosure
{
    QUEST_OUR_ONLY_HOPE                      = 12916,
    NPC_GYMER_DUMMY                          = 29928, // From quest template
    SPELL_GYMER_LOCK_EXPLOSION               = 55529
};

class go_scourge_enclosure : public GameObjectScript
{
public:
    go_scourge_enclosure() : GameObjectScript("go_scourge_enclosure") { }

    bool OnGossipHello(Player* player, GameObject* go) override
    {
        go->UseDoorOrButton();
        if (player->GetQuestStatus(QUEST_OUR_ONLY_HOPE) == QUEST_STATUS_INCOMPLETE)
        {
            Creature* gymerDummy = go->FindNearestCreature(NPC_GYMER_DUMMY, 20.0f);
            if (gymerDummy)
            {
                player->KilledMonsterCredit(gymerDummy->GetEntry(), gymerDummy->GetGUID());
                gymerDummy->CastSpell(gymerDummy, SPELL_GYMER_LOCK_EXPLOSION, true);
                gymerDummy->DespawnOrUnsummon(4 * IN_MILLISECONDS);
            }
        }
        return true;
    }
};

/*######
## Quest: Troll Patrol: The Alchemist's Apprentice
######*/

enum Finklestein
{
    // Creature
    NPC_FINKLESTEIN                          = 28205,
    // Item
    ITEM_KNOTROOT                            = 38338,
    ITEM_PICKLED_EAGLE_EGG                   = 38341,
    ITEM_SPECKLED_GUANO                      = 38337,
    ITEM_WITHERED_BATWING                    = 38339,
    ITEM_SEASONED_SLIDER_CIDER               = 38381,
    ITEM_PULVERIZED_GARGOYLE_TEETH           = 38384,
    ITEM_MUDDY_MIRE_MAGGOT                   = 38386,
    ITEM_SPIKY_SPIDER_EGG                    = 38393,
    ITEM_HAIRY_HERRING_HEAD                  = 38396,
    ITEM_PUTRID_PIRATE_PERSPIRATION          = 38397,
    ITEM_ICECROWN_BOTTLED_WATER              = 38398,
    ITEM_WASPS_WINGS                         = 38369,
    ITEM_PRISMATIC_MOJO                      = 38343,
    ITEM_RAPTOR_CLAW                         = 38370,
    ITEM_AMBERSEED                           = 38340,
    ITEM_SHRUNKEN_DRAGONS_CLAW               = 38344,
    ITEM_CHILLED_SERPENT_MUCUS               = 38346,
    ITEM_CRYSTALLIZED_HOGSNOT                = 38336,
    ITEM_CRUSHED_BASILISK_CRYSTALS           = 38379,
    ITEM_TROLLBANE                           = 38342,
    ITEM_FROZEN_SPIDER_ICHOR                 = 38345,
    // Quest
    QUEST_THE_ALCHEMIST_APPRENTICE_DAILY     = 12541,
    // Spells
    SPELL_ALCHEMIST_APPRENTICE_INVISBUFF     = 51216,
    SPELL_RANDOM_INGREDIENT_EASY_AURA        = 51015,
    SPELL_RANDOM_INGREDIENT_MEDIUM_AURA      = 51154,
    SPELL_RANDOM_INGREDIENT_HARD_AURA        = 51157,
    SPELL_RANDOM_INGREDIENT_EASY             = 51134,
    SPELL_RANDOM_INGREDIENT_MEDIUM           = 51105,
    SPELL_RANDOM_INGREDIENT_HARD             = 51107,
    SPELL_NEXT_INGREDIENT                    = 51049,
    SPELL_POT_CHECK                          = 51046,
    SPELL_THROW_INGREDIENT                   = 51025,
    SPELL_KILL_CREDIT                        = 51111,
    // Spell Fetch Easy
    SPELL_FETCH_KNOTROOT                     = 51018,
    SPELL_FETCH_PICKLED_EAGLE_EGG            = 51055,
    SPELL_FETCH_SPECKLED_GUANO               = 51057,
    SPELL_FETCH_WITHERED_BATWING             = 51059,
    SPELL_FETCH_SEASONED_SLIDER_CIDER        = 51062,
    SPELL_FETCH_PULVERIZED_GARGOYLE_TEETH    = 51064,
    SPELL_FETCH_MUDDY_MIRE_MAGGOT            = 51067,
    SPELL_FETCH_SPIKY_SPIDER_EGG             = 51069,
    SPELL_FETCH_HAIRY_HERRING_HEAD           = 51072,
    SPELL_FETCH_PUTRID_PIRATE_PERSPIRATION   = 51077,
    SPELL_FETCH_ICECROWN_BOTTLED_WATER       = 51079,
    // Spell Have Easy
    SPELL_HAVE_KNOTROOT                      = 51047,
    SPELL_HAVE_PICKLED_EAGLE_EGG             = 51056,
    SPELL_HAVE_SPECKLED_GUANO                = 51058,
    SPELL_HAVE_WITHERED_BATWING              = 51060,
    SPELL_HAVE_SEASONED_SLIDER_CIDER         = 51063,
    SPELL_HAVE_PULVERIZED_GARGOYLE_TEETH     = 51065,
    SPELL_HAVE_MUDDY_MIRE_MAGGOT             = 51068,
    SPELL_HAVE_SPIKY_SPIDER_EGG              = 51070,
    SPELL_HAVE_HAIRY_HERRING_HEAD            = 51075,
    SPELL_HAVE_PUTRID_PIRATE_PERSPIRATION    = 51078,
    SPELL_HAVE_ICECROWN_BOTTLED_WATER        = 51080,
    // Spell Fetch Medium
    SPELL_FETCH_WASPS_WINGS                  = 51081,
    SPELL_FETCH_PRISMATIC_MOJO               = 51083,
    SPELL_FETCH_RAPTOR_CLAW                  = 51085,
    SPELL_FETCH_AMBERSEED                    = 51087,
    SPELL_FETCH_SHRUNKEN_DRAGONS_CLAW        = 51091,
    // Spell Have Medium
    SPELL_HAVE_WASPS_WINGS                   = 51082,
    SPELL_HAVE_PRISMATIC_MOJO                = 51084,
    SPELL_HAVE_RAPTOR_CLAW                   = 51086,
    SPELL_HAVE_AMBERSEED                     = 51088,
    SPELL_HAVE_SHRUNKEN_DRAGONS_CLAW         = 51092,
    // Spell Fetch Hard
    SPELL_FETCH_CHILLED_SERPENT_MUCUS        = 51093,
    SPELL_FETCH_CRYSTALLIZED_HOGSNOT         = 51095,
    SPELL_FETCH_CRUSHED_BASILISK_CRYSTALS    = 51097,
    SPELL_FETCH_TROLLBANE                    = 51100,
    SPELL_FETCH_FROZEN_SPIDER_ICHOR          = 51102,
    // Spell Have Hard
    SPELL_HAVE_CHILLED_SERPENT_MUCUS         = 51094,
    SPELL_HAVE_CRYSTALLIZED_HOGSNOT          = 51096,
    SPELL_HAVE_CRUSHED_BASILISK_CRYSTALS     = 51098,
    SPELL_HAVE_TROLLBANE                     = 51101,
    SPELL_HAVE_FROZEN_SPIDER_ICHOR           = 51104,
    // Text
    SAY_EASY_123                             = 0,
    SAY_MEDIUM_4                             = 1,
    SAY_MEDIUM_5                             = 2,
    SAY_HARD_6                               = 3,
    SAY_RUINED                               = 4,
    // Text Easy
    SAY_KNOTROOT                             = 5,
    SAY_PICKLED_EAGLE_EGG                    = 6,
    SAY_SPECKLED_GUANO                       = 7,
    SAY_WITHERED_BATWING                     = 8,
    SAY_SEASONED_SLIDER_CIDER                = 9,
    SAY_PULVERIZED_GARGOYLE_TEETH            = 10,
    SAY_MUDDY_MIRE_MAGGOT                    = 11,
    SAY_SPIKY_SPIDER_EGG                     = 12,
    SAY_HAIRY_HERRING_HEAD                   = 13,
    SAY_PUTRID_PIRATE_PERSPIRATION           = 14,
    SAY_ICECROWN_BOTTLED_WATER               = 15,
    // Text Medium
    SAY_WASPS_WINGS                          = 16,
    SAY_PRISMATIC_MOJO                       = 17,
    SAY_RAPTOR_CLAW                          = 18,
    SAY_AMBERSEED                            = 19,
    SAY_SHRUNKEN_DRAGONS_CLAW                = 20,
    // Text Hard
    SAY_CHILLED_SERPENT_MUCUS                = 21,
    SAY_CRYSTALLIZED_HOGSNOT                 = 22,
    SAY_CRUSHED_BASILISK_CRYSTALS            = 23,
    SAY_TROLLBANE                            = 24,
    SAY_FROZEN_SPIDER_ICHOR                  = 25
};

enum FinklesteinEvents
{
    EVENT_TURN_TO_POT                      = 1,
    EVENT_TURN_BACK                        = 2,
    EVENT_EASY_123                         = 3,
    EVENT_MEDIUM_4                         = 4,
    EVENT_MEDIUM_5                         = 5,
    EVENT_HARD_6                           = 6,
    EVENT_RESET                            = 7
};

class npc_alchemist_finklestein : public CreatureScript
{
public:
    npc_alchemist_finklestein() : CreatureScript("npc_alchemist_finklestein") { }

        struct npc_alchemist_finklesteinAI : public ScriptedAI
        {
            npc_alchemist_finklesteinAI(Creature* creature) : ScriptedAI(creature)
            {
                _getingredienttry = 0;
            }

            void Reset() override
            {
                _playerGUID.Clear();
                _getingredienttry = 0;
                _events.ScheduleEvent(EVENT_TURN_TO_POT, urand(15000, 26000));
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == 1)
                {
                    if (data == 1)
                    {
                        switch (_getingredienttry)
                        {
                            case 2:
                            case 3:
                                _events.ScheduleEvent(EVENT_EASY_123, 100);
                                break;
                            case 4:
                                _events.ScheduleEvent(EVENT_MEDIUM_4, 100);
                                break;
                            case 5:
                                _events.ScheduleEvent(EVENT_MEDIUM_5, 100);
                                break;
                            case 6:
                                _events.ScheduleEvent(EVENT_HARD_6, 100);
                                break;
                        }

                        _events.RescheduleEvent(EVENT_RESET, 47100);
                    }
                    else if (data == 2)
                        _events.RescheduleEvent(EVENT_RESET, 100);
                }
            }

            void UpdateAI(uint32 diff) override
            {
                _events.Update(diff);

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_TURN_TO_POT:
                            me->SetFacingTo(6.230825f);
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_USE_STANDING_NO_SHEATHE);
                            _events.ScheduleEvent(EVENT_TURN_BACK, 11000);
                            break;
                        case EVENT_TURN_BACK:
                            me->SetFacingTo(4.886922f);
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_NONE);
                            _events.ScheduleEvent(EVENT_TURN_TO_POT, urand(25000, 41000));
                            break;
                        case EVENT_EASY_123:
                            if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                            {
                                Talk(SAY_EASY_123, player);
                                DoCast(player, SPELL_RANDOM_INGREDIENT_EASY_AURA);
                                ++_getingredienttry;
                            }
                            break;
                        case EVENT_MEDIUM_4:
                            if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                            {
                                Talk(SAY_MEDIUM_4, player);
                                DoCast(player, SPELL_RANDOM_INGREDIENT_MEDIUM_AURA);
                                ++_getingredienttry;
                            }
                            break;
                        case EVENT_MEDIUM_5:
                            if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                            {
                                Talk(SAY_MEDIUM_5, player);
                                DoCast(player, SPELL_RANDOM_INGREDIENT_MEDIUM_AURA);
                                ++_getingredienttry;
                            }
                            break;
                        case EVENT_HARD_6:
                            if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                            {
                                Talk(SAY_HARD_6, player);
                                DoCast(player, SPELL_RANDOM_INGREDIENT_HARD_AURA);
                                ++_getingredienttry;
                            }
                            break;
                        case EVENT_RESET:
                            _playerGUID.Clear();
                            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                            me->setActive(false);
                            break;
                    }
                }
            }

            void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
            {
                player->CLOSE_GOSSIP_MENU();
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                DoCast(player, SPELL_ALCHEMIST_APPRENTICE_INVISBUFF);
                _playerGUID = player->GetGUID();
                _getingredienttry = 1;
                _events.ScheduleEvent(EVENT_EASY_123, 100);
                _events.RescheduleEvent(EVENT_RESET, 47100);
                me->setActive(true);
            }

        private:
            EventMap _events;
            ObjectGuid _playerGUID;
            uint8    _getingredienttry;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_alchemist_finklesteinAI(creature);
        }
};

class go_finklesteins_cauldron : public GameObjectScript
{
public:
    go_finklesteins_cauldron() : GameObjectScript("go_finklesteins_cauldron") { }

    bool OnGossipHello(Player* player, GameObject* /*go*/) override
    {
        player->CastSpell(player, SPELL_POT_CHECK);
        return true;
    }
};

uint32 const FetchIngredients[21][4] =
{
    { SPELL_FETCH_KNOTROOT,                   SPELL_HAVE_KNOTROOT,                   ITEM_KNOTROOT,                   SAY_KNOTROOT                   },
    { SPELL_FETCH_PICKLED_EAGLE_EGG,          SPELL_HAVE_PICKLED_EAGLE_EGG,          ITEM_PICKLED_EAGLE_EGG,          SAY_PICKLED_EAGLE_EGG          },
    { SPELL_FETCH_SPECKLED_GUANO,             SPELL_HAVE_SPECKLED_GUANO,             ITEM_SPECKLED_GUANO,             SAY_SPECKLED_GUANO             },
    { SPELL_FETCH_WITHERED_BATWING,           SPELL_HAVE_WITHERED_BATWING,           ITEM_WITHERED_BATWING,           SAY_WITHERED_BATWING           },
    { SPELL_FETCH_SEASONED_SLIDER_CIDER,      SPELL_HAVE_SEASONED_SLIDER_CIDER,      ITEM_SEASONED_SLIDER_CIDER,      SAY_SEASONED_SLIDER_CIDER      },
    { SPELL_FETCH_PULVERIZED_GARGOYLE_TEETH,  SPELL_HAVE_PULVERIZED_GARGOYLE_TEETH,  ITEM_PULVERIZED_GARGOYLE_TEETH,  SAY_PULVERIZED_GARGOYLE_TEETH  },
    { SPELL_FETCH_MUDDY_MIRE_MAGGOT,          SPELL_HAVE_MUDDY_MIRE_MAGGOT,          ITEM_MUDDY_MIRE_MAGGOT,          SAY_MUDDY_MIRE_MAGGOT          },
    { SPELL_FETCH_SPIKY_SPIDER_EGG,           SPELL_HAVE_SPIKY_SPIDER_EGG,           ITEM_SPIKY_SPIDER_EGG,           SAY_SPIKY_SPIDER_EGG           },
    { SPELL_FETCH_HAIRY_HERRING_HEAD,         SPELL_HAVE_HAIRY_HERRING_HEAD,         ITEM_HAIRY_HERRING_HEAD,         SAY_HAIRY_HERRING_HEAD         },
    { SPELL_FETCH_PUTRID_PIRATE_PERSPIRATION, SPELL_HAVE_PUTRID_PIRATE_PERSPIRATION, ITEM_PUTRID_PIRATE_PERSPIRATION, SAY_PUTRID_PIRATE_PERSPIRATION },
    { SPELL_FETCH_ICECROWN_BOTTLED_WATER,     SPELL_HAVE_ICECROWN_BOTTLED_WATER,     ITEM_ICECROWN_BOTTLED_WATER,     SAY_ICECROWN_BOTTLED_WATER     },
    { SPELL_FETCH_WASPS_WINGS,                SPELL_HAVE_WASPS_WINGS,                ITEM_WASPS_WINGS,                SAY_WASPS_WINGS                },
    { SPELL_FETCH_PRISMATIC_MOJO,             SPELL_HAVE_PRISMATIC_MOJO,             ITEM_PRISMATIC_MOJO,             SAY_PRISMATIC_MOJO             },
    { SPELL_FETCH_RAPTOR_CLAW,                SPELL_HAVE_RAPTOR_CLAW,                ITEM_RAPTOR_CLAW,                SAY_RAPTOR_CLAW                },
    { SPELL_FETCH_AMBERSEED,                  SPELL_HAVE_AMBERSEED,                  ITEM_AMBERSEED,                  SAY_AMBERSEED                  },
    { SPELL_FETCH_SHRUNKEN_DRAGONS_CLAW,      SPELL_HAVE_SHRUNKEN_DRAGONS_CLAW,      ITEM_SHRUNKEN_DRAGONS_CLAW,      SAY_SHRUNKEN_DRAGONS_CLAW      },
    { SPELL_FETCH_CHILLED_SERPENT_MUCUS,      SPELL_HAVE_CHILLED_SERPENT_MUCUS,      ITEM_CHILLED_SERPENT_MUCUS,      SAY_CHILLED_SERPENT_MUCUS      },
    { SPELL_FETCH_CRYSTALLIZED_HOGSNOT,       SPELL_HAVE_CRYSTALLIZED_HOGSNOT,       ITEM_CRYSTALLIZED_HOGSNOT,       SAY_CRYSTALLIZED_HOGSNOT       },
    { SPELL_FETCH_CRUSHED_BASILISK_CRYSTALS,  SPELL_HAVE_CRUSHED_BASILISK_CRYSTALS,  ITEM_CRUSHED_BASILISK_CRYSTALS,  SAY_CRUSHED_BASILISK_CRYSTALS  },
    { SPELL_FETCH_TROLLBANE,                  SPELL_HAVE_TROLLBANE,                  ITEM_TROLLBANE,                  SAY_TROLLBANE                  },
    { SPELL_FETCH_FROZEN_SPIDER_ICHOR,        SPELL_HAVE_FROZEN_SPIDER_ICHOR,        ITEM_FROZEN_SPIDER_ICHOR,        SAY_FROZEN_SPIDER_ICHOR        }
};

/*#####
# spell_random_ingredient_aura
#####*/

class spell_random_ingredient_aura : public SpellScriptLoader
{
    public: spell_random_ingredient_aura() : SpellScriptLoader("spell_random_ingredient_aura") { }

        class spell_random_ingredient_aura_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_random_ingredient_aura_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_RANDOM_INGREDIENT_EASY) || !sSpellMgr->GetSpellInfo(SPELL_RANDOM_INGREDIENT_MEDIUM) || !sSpellMgr->GetSpellInfo(SPELL_RANDOM_INGREDIENT_HARD))
                    return false;
                return true;
            }

            void PeriodicTick(AuraEffect const* /*aurEff*/)
            {
                switch (GetSpellInfo()->Id)
                {
                    case SPELL_RANDOM_INGREDIENT_EASY_AURA:
                        GetTarget()->CastSpell(GetTarget(), SPELL_RANDOM_INGREDIENT_EASY);
                        break;
                    case SPELL_RANDOM_INGREDIENT_MEDIUM_AURA:
                        GetTarget()->CastSpell(GetTarget(), SPELL_RANDOM_INGREDIENT_MEDIUM);
                        break;
                    case SPELL_RANDOM_INGREDIENT_HARD_AURA:
                        GetTarget()->CastSpell(GetTarget(), SPELL_RANDOM_INGREDIENT_HARD);
                        break;
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_random_ingredient_aura_AuraScript::PeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_random_ingredient_aura_AuraScript();
        }
};

/*#####
# spell_random_ingredient
#####*/

class spell_random_ingredient : public SpellScriptLoader
{
    public: spell_random_ingredient() : SpellScriptLoader("spell_random_ingredient") { }

        class spell_random_ingredient_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_random_ingredient_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_FETCH_KNOTROOT) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_PICKLED_EAGLE_EGG) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_SPECKLED_GUANO) ||
                    !sSpellMgr->GetSpellInfo(SPELL_FETCH_WITHERED_BATWING) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_SEASONED_SLIDER_CIDER) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_PULVERIZED_GARGOYLE_TEETH) ||
                    !sSpellMgr->GetSpellInfo(SPELL_FETCH_MUDDY_MIRE_MAGGOT) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_SPIKY_SPIDER_EGG) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_HAIRY_HERRING_HEAD) ||
                    !sSpellMgr->GetSpellInfo(SPELL_FETCH_PUTRID_PIRATE_PERSPIRATION) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_ICECROWN_BOTTLED_WATER) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_WASPS_WINGS) ||
                    !sSpellMgr->GetSpellInfo(SPELL_FETCH_PRISMATIC_MOJO) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_RAPTOR_CLAW) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_AMBERSEED) ||
                    !sSpellMgr->GetSpellInfo(SPELL_FETCH_SHRUNKEN_DRAGONS_CLAW) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_CHILLED_SERPENT_MUCUS) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_CRYSTALLIZED_HOGSNOT) ||
                    !sSpellMgr->GetSpellInfo(SPELL_FETCH_CRUSHED_BASILISK_CRYSTALS) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_TROLLBANE) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_FROZEN_SPIDER_ICHOR))
                    return false;
                return true;
            }

            void HandleScriptEffect(SpellEffIndex /* effIndex */)
            {
                if (Player* player = GetHitPlayer())
                {
                    uint8 ingredient = 0;

                    switch (GetSpellInfo()->Id)
                    {
                        case SPELL_RANDOM_INGREDIENT_EASY:
                            ingredient = urand(0, 10);
                            break;
                        case SPELL_RANDOM_INGREDIENT_MEDIUM:
                            ingredient = urand(11, 15);
                            break;
                        case SPELL_RANDOM_INGREDIENT_HARD:
                            ingredient = urand(16, 20);
                            break;
                    }

                    if (Creature* finklestein = GetClosestCreatureWithEntry(player, NPC_FINKLESTEIN, 25.0f))
                    {
                        finklestein->CastSpell(player, FetchIngredients[ingredient][0], true, NULL);
                        finklestein->AI()->Talk(FetchIngredients[ingredient][3], player);
                    }
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_random_ingredient_SpellScript::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
    };

        SpellScript* GetSpellScript() const override
        {
            return new spell_random_ingredient_SpellScript();
        }
};

/*#####
# spell_pot_check
#####*/

class spell_pot_check : public SpellScriptLoader
{
    public: spell_pot_check() : SpellScriptLoader("spell_pot_check") { }

        class spell_pot_check_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_pot_check_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_FETCH_KNOTROOT) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_PICKLED_EAGLE_EGG) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_SPECKLED_GUANO) ||
                    !sSpellMgr->GetSpellInfo(SPELL_FETCH_WITHERED_BATWING) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_SEASONED_SLIDER_CIDER) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_PULVERIZED_GARGOYLE_TEETH) ||
                    !sSpellMgr->GetSpellInfo(SPELL_FETCH_MUDDY_MIRE_MAGGOT) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_SPIKY_SPIDER_EGG) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_HAIRY_HERRING_HEAD) ||
                    !sSpellMgr->GetSpellInfo(SPELL_FETCH_PUTRID_PIRATE_PERSPIRATION) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_ICECROWN_BOTTLED_WATER) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_WASPS_WINGS) ||
                    !sSpellMgr->GetSpellInfo(SPELL_FETCH_PRISMATIC_MOJO) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_RAPTOR_CLAW) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_AMBERSEED) ||
                    !sSpellMgr->GetSpellInfo(SPELL_FETCH_SHRUNKEN_DRAGONS_CLAW) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_CHILLED_SERPENT_MUCUS) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_CRYSTALLIZED_HOGSNOT) ||
                    !sSpellMgr->GetSpellInfo(SPELL_FETCH_CRUSHED_BASILISK_CRYSTALS) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_TROLLBANE) || !sSpellMgr->GetSpellInfo(SPELL_FETCH_FROZEN_SPIDER_ICHOR) ||
                    !sSpellMgr->GetSpellInfo(SPELL_HAVE_KNOTROOT) || !sSpellMgr->GetSpellInfo(SPELL_HAVE_PICKLED_EAGLE_EGG) || !sSpellMgr->GetSpellInfo(SPELL_HAVE_SPECKLED_GUANO) ||
                    !sSpellMgr->GetSpellInfo(SPELL_HAVE_WITHERED_BATWING) || !sSpellMgr->GetSpellInfo(SPELL_HAVE_SEASONED_SLIDER_CIDER) || !sSpellMgr->GetSpellInfo(SPELL_HAVE_PULVERIZED_GARGOYLE_TEETH) ||
                    !sSpellMgr->GetSpellInfo(SPELL_HAVE_MUDDY_MIRE_MAGGOT) || !sSpellMgr->GetSpellInfo(SPELL_HAVE_SPIKY_SPIDER_EGG) || !sSpellMgr->GetSpellInfo(SPELL_HAVE_HAIRY_HERRING_HEAD) ||
                    !sSpellMgr->GetSpellInfo(SPELL_HAVE_PUTRID_PIRATE_PERSPIRATION) || !sSpellMgr->GetSpellInfo(SPELL_HAVE_ICECROWN_BOTTLED_WATER) || !sSpellMgr->GetSpellInfo(SPELL_HAVE_WASPS_WINGS) ||
                    !sSpellMgr->GetSpellInfo(SPELL_HAVE_PRISMATIC_MOJO) || !sSpellMgr->GetSpellInfo(SPELL_HAVE_RAPTOR_CLAW) || !sSpellMgr->GetSpellInfo(SPELL_HAVE_AMBERSEED) ||
                    !sSpellMgr->GetSpellInfo(SPELL_HAVE_SHRUNKEN_DRAGONS_CLAW) || !sSpellMgr->GetSpellInfo(SPELL_HAVE_CHILLED_SERPENT_MUCUS) || !sSpellMgr->GetSpellInfo(SPELL_HAVE_CRYSTALLIZED_HOGSNOT) ||
                    !sSpellMgr->GetSpellInfo(SPELL_HAVE_CRUSHED_BASILISK_CRYSTALS) || !sSpellMgr->GetSpellInfo(SPELL_HAVE_TROLLBANE) || !sSpellMgr->GetSpellInfo(SPELL_HAVE_FROZEN_SPIDER_ICHOR))
                    return false;
                return true;
            }

        void HandleScriptEffect(SpellEffIndex /* effIndex */)
        {
            if (Player* player = GetHitPlayer())
            {
                for (uint8 i = 0; i < 21; ++i)
                {
                    if (player->HasAura(FetchIngredients[i][0]))
                    {
                        player->CastSpell(player, SPELL_THROW_INGREDIENT);
                        player->RemoveAura(FetchIngredients[i][0]);
                        if (player->HasAura(FetchIngredients[i][1]))
                        {
                            player->RemoveAura(FetchIngredients[i][1]);
                            player->DestroyItemCount(FetchIngredients[i][2], 1, true);
                            if (i < 15)
                            {
                                if (Creature* finklestein = GetClosestCreatureWithEntry(player, NPC_FINKLESTEIN, 25.0f))
                                    finklestein->AI()->SetData(1, 1);
                                return;
                            }
                            else
                            {
                                if (player->GetQuestStatus(QUEST_THE_ALCHEMIST_APPRENTICE_DAILY) == QUEST_STATUS_INCOMPLETE)
                                {
                                    if (Creature* finklestein = GetClosestCreatureWithEntry(player, NPC_FINKLESTEIN, 25.0f))
                                        finklestein->AI()->SetData(1, 2);

                                    player->RemoveAura(SPELL_ALCHEMIST_APPRENTICE_INVISBUFF);
                                    player->CastSpell(player, SPELL_KILL_CREDIT);
                                }
                            }
                        }
                        else
                        {
                            RemoveItems(player);
                            player->RemoveAura(SPELL_ALCHEMIST_APPRENTICE_INVISBUFF);
                            if (Creature* finklestein = GetClosestCreatureWithEntry(player, NPC_FINKLESTEIN, 25.0f))
                                finklestein->AI()->Talk(SAY_RUINED, player);
                            return;
                        }
                    }
                 }
             }
         }

        void RemoveItems(Player* player)
        {
            for (uint8 i = 0; i < 21; ++i)
                if (player->HasItemCount(FetchIngredients[i][2], 1, true))
                    player->DestroyItemCount(FetchIngredients[i][2], 1, true);
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_pot_check_SpellScript::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

        SpellScript* GetSpellScript() const override
        {
            return new spell_pot_check_SpellScript();
        }
};

/*#####
# spell_fetch_ingredient_aura
#####*/

class spell_fetch_ingredient_aura : public SpellScriptLoader
{
    public: spell_fetch_ingredient_aura() : SpellScriptLoader("spell_fetch_ingredient_aura") { }

        class spell_fetch_ingredient_aura_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_fetch_ingredient_aura_AuraScript);

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Unit* target = GetTarget();
                if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
                    if (target->HasAura(SPELL_ALCHEMIST_APPRENTICE_INVISBUFF))
                        if (Creature* finklestein = GetClosestCreatureWithEntry(target, NPC_FINKLESTEIN, 100.0f))
                        {
                            target->RemoveAura(SPELL_ALCHEMIST_APPRENTICE_INVISBUFF);
                            finklestein->AI()->Talk(SAY_RUINED, target);
                        }
            }

            void Register() override
            {
                OnEffectRemove += AuraEffectRemoveFn(spell_fetch_ingredient_aura_AuraScript::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_fetch_ingredient_aura_AuraScript();
        }
};

enum StormCloud
{
    STORM_COULD         = 29939,
    HEALING_WINDS       = 55549,
    STORM_VISUAL        = 55708,
    GYMERS_GRAB         = 55516,
    RIDE_VEHICLE        = 43671
};

class npc_storm_cloud : public CreatureScript
{
public:
    npc_storm_cloud() : CreatureScript("npc_storm_cloud") { }

    struct npc_storm_cloudAI : public ScriptedAI
    {
        npc_storm_cloudAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            me->CastSpell(me, STORM_VISUAL, true);
        }

        void JustRespawned() override
        {
            Reset();
        }

        void SpellHit(Unit* caster, const SpellInfo* spell) override
        {
            if (spell->Id != GYMERS_GRAB)
                return;

            if (Vehicle* veh = caster->GetVehicleKit())
                if (veh->GetAvailableSeatCount() != 0)
            {
                me->CastSpell(caster, RIDE_VEHICLE, true);
                me->CastSpell(caster, HEALING_WINDS, true);
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_storm_cloudAI(creature);
    }
};

class npc_ancient_drakkari : public CreatureScript
{
public:
    npc_ancient_drakkari() : CreatureScript("npc_ancient_drakkari") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), frozen(false) { }

        enum Warmonger
        {
            SPELL_BLOW_SNOW         = 47778,
            SPELL_COLD_CLEANSE      = 47795,
            SPELL_MUMMY_REMNANTS    = 47798,

            ACTION_MOVE_TO_MUMMY    = 1,
            ACTION_REACHED_MUMMY,
            ACTION_BURN,

            GO_MUMMY                = 188464,
            NPC_PACER_BUNNY         = 26591
        };

        void SpellHit(Unit* caster, const SpellInfo* spell) override
        {
            if (spell->Id == SPELL_BLOW_SNOW && !frozen)
            {
                frozen = true;
                me->CombatStop();
                me->GetMotionMaster()->MoveDistract(20000);
                DoCast(SPELL_COLD_CLEANSE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_NOT_SELECTABLE);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_TO_MUMMY), me->m_Events.CalculateTime(5000));
            }
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_MOVE_TO_MUMMY:
                    if (Creature* bunny = me->FindNearestCreature(NPC_PACER_BUNNY, 50.0f))
                    {
                        Talk(0);
                        me->GetMotionMaster()->MoveSplinePoint(bunny->GetPosition(), 0.0f, false, false, (Unit*)0, bunny->GetOrientation() + M_PI, false, true);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REACHED_MUMMY), me->m_Events.CalculateTime(me->GetSplineDuration() + 500));
                        bunny->DespawnOrUnsummon();
                    }
                    else
                        me->DespawnOrUnsummon();
                    break;
                case ACTION_REACHED_MUMMY:
                    me->SetStandState(UNIT_STAND_STATE_SLEEP);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BURN), me->m_Events.CalculateTime(me->GetSplineDuration() + 500));
                    break;
                case ACTION_BURN:
                    if (GameObject* mummy = me->FindNearestGameObject(GO_MUMMY, 50.0f))
                        mummy->SetLootState(GO_JUST_DEACTIVATED);

                    DoCast(SPELL_MUMMY_REMNANTS);
                    me->DespawnOrUnsummon(1000);
                    break;
            }
        }

        void JustRespawned() override
        {
            frozen = false;
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_NOT_SELECTABLE);
            me->SetStandState(UNIT_STAND_STATE_STAND);
        }

        void EnterEvadeMode() override
        {
            if (frozen)
                return;

            ScriptedAI::EnterEvadeMode();
        }

        bool frozen;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class npc_explosive_charges_bunny : public CreatureScript
{
public:
    npc_explosive_charges_bunny() : CreatureScript("npc_explosive_charges_bunny") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_DETONATE_CHARGES          = 52322,
            SPELL_KILL_CREDIT               = 52346,

            GO_SCOURGEWAGON                 = 190731
        };

        void IsSummonedBy(Unit* summoner) override
        {
            // Countdown
            me->m_Events.AddEvent(new DelayEventTalkTo(me, 0, summoner->GetGUID(), false), me->m_Events.CalculateTime(1000));
            me->m_Events.AddEvent(new DelayEventTalkTo(me, 1, summoner->GetGUID(), false), me->m_Events.CalculateTime(2000));
            me->m_Events.AddEvent(new DelayEventTalkTo(me, 2, summoner->GetGUID(), false), me->m_Events.CalculateTime(3000));
            me->m_Events.AddEvent(new DelayEventTalkTo(me, 3, summoner->GetGUID(), false), me->m_Events.CalculateTime(4000));
            me->m_Events.AddEvent(new DelayEventTalkTo(me, 4, summoner->GetGUID(), false), me->m_Events.CalculateTime(5000));

            // Explosion
            me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_DETONATE_CHARGES), me->m_Events.CalculateTime(6000));
        }

        void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == SPELL_DETONATE_CHARGES)
            {
                if (Creature* bunny = target->ToCreature())
                {
                    bunny->DespawnOrUnsummon(2000);
                    
                    if (GameObject* wagon = bunny->FindNearestGameObject(GO_SCOURGEWAGON, 10.0f))
                    {
                        wagon->SetRespawnTime(20);
                        wagon->UpdateObjectVisibility();
                    }
                }

                if (me->IsSummon())
                {
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        DoCast(summoner, SPELL_KILL_CREDIT);
                }

                me->DespawnOrUnsummon(2000);
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

enum FeedingDaGoolz
{
    NPC_DECAYING_GHOUL      = 28565,
    NPC_KC_BUNNY            = 28591,
    SPELL_KC                = 52030,

    ACTION_FEED             = -1,
    ACTION_KC               = -2,

    EVENT_REACHED_BOWL      = 1,
    EVENT_RESET_GHOUL
};

class npc_zuldrak_decaying_ghoul : public CreatureScript
{
public:
    npc_zuldrak_decaying_ghoul() : CreatureScript("npc_zuldrak_decaying_ghoul") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), justAte(false) { }

        enum
        {
            EVENT_FLESH_ROT         = 3,
            SPELL_FLESH_ROT         = 28913,
        };

        void SetGUID(ObjectGuid guid, int32 /*id*/) override
        {
            if (!justAte)
            {
                if (Creature* bunny = ObjectAccessor::GetCreature(*me, guid))
                {
                    justAte = true;
                    bunnyGuid = bunny->GetGUID();
                    me->GetMotionMaster()->MoveSplinePoint(bunny->GetNearPosition(1.0f, bunny->GetRelativeAngle(me)), 0.0f, false, false, bunny, 0.0f, false, true);
                    events.ScheduleEvent(EVENT_REACHED_BOWL, me->GetSplineDuration());
                }
            }
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_FLESH_ROT, 5000);
        }

        void Reset() override
        {
            events.CancelEvent(EVENT_FLESH_ROT);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim() && !justAte)
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_FLESH_ROT:
                        DoCastVictim(SPELL_FLESH_ROT);
                        events.ScheduleEvent(EVENT_FLESH_ROT, urand(12000, 18000));
                        break;
                    case EVENT_REACHED_BOWL:
                        if (Creature* bunny = ObjectAccessor::GetCreature(*me, bunnyGuid))
                            bunny->AI()->DoAction(ACTION_KC);

                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_EAT);
                        events.ScheduleEvent(EVENT_RESET, 15000);
                        break;
                    case EVENT_RESET:
                        if (!me->GetVictim())
                            EnterEvadeMode();

                        justAte = false;
                        bunnyGuid.Clear();
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

    private:
        EventMap events;
        bool justAte;
        ObjectGuid bunnyGuid;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class npc_ghoul_feeding_kc_bunny : public CreatureScript
{
public:
    npc_ghoul_feeding_kc_bunny() : CreatureScript("npc_ghoul_feeding_kc_bunny") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void IsSummonedBy(Unit* /*summoner*/) override
        {
            if (Creature* ghoul = me->FindNearestCreature(NPC_DECAYING_GHOUL, 10.0f))
                ghoul->AI()->SetGUID(me->GetGUID());
        }

        void DoAction(int32 action) override
        {
            if (action == ACTION_KC)
            {
                if (me->IsSummon())
                    if (Unit* owner = me->ToTempSummon()->GetSummoner())
                        DoCast(owner, SPELL_KC);

                me->DespawnOrUnsummon(2000);
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class spell_summon_harkoas_kitten : public SpellScriptLoader
{
public:
    spell_summon_harkoas_kitten() : SpellScriptLoader("spell_summon_harkoas_kitten") { }

private:
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void OverrideEffect(SpellEffIndex effIndex)
        {
            PreventHitDefaultEffect(effIndex);

            if (Player* caster = GetPlayerCaster())
            {
                caster->RemoveAllMinionsByEntry(28665);

                if (Creature* kitten = caster->SummonCreature(28665, caster->GetPosition()))
                    if (kitten->IsVehicle())
                        caster->EnterVehicle(kitten, 0);
            }
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::OverrideEffect, EFFECT_0, SPELL_EFFECT_SUMMON);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

class spell_blight_fog : public SpellScriptLoader
{
public:
    spell_blight_fog() : SpellScriptLoader("spell_blight_fog") { }

private:
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        class OutsidePlatformCheck
        {
        public:
            OutsidePlatformCheck() { }

            bool operator()(WorldObject* object) const
            {
                Player* target = object->ToPlayer();

                if (!target || target->GetDistance(6174.957f, -2018.1489f, 590.87f) < 30.0f)
                    return true;

                return false;
            }
        };

        void FilterTargets(WorldObjectList& targets)
        {
            targets.remove_if(OutsidePlatformCheck());
        }

        void Register() override
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

class spell_charm_drakuru_servant : public SpellScriptLoader
{
public:
    spell_charm_drakuru_servant() : SpellScriptLoader("spell_charm_drakuru_servant") { }

    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl);

        void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if (Creature* target = GetTarget()->ToCreature())
                target->UpdateEntry(28805);
        }

        void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if (Creature* target = GetTarget()->ToCreature())
                target->UpdateEntry(28802);
        }

        void Register() override
        {
            OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_MOD_CHARM, AURA_EFFECT_HANDLE_REAL);
            OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_MOD_CHARM, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_script_impl();
    }
};

class spell_scourge_disguise_instability : public SpellScriptLoader
{
public:
    spell_scourge_disguise_instability() : SpellScriptLoader("spell_scourge_disguise_instability") { }

    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl);

        enum
        {
            SPELL_SCOURGE_DISGUISE_EXPIRING     = 52010
        };

        void CalcPeriodic(AuraEffect const * /*aurEff*/, bool& isPeriodic, int32& amplitude)
        {
            isPeriodic = true;
            amplitude = 8 * IN_MILLISECONDS;
        }

        void HandleDummy(AuraEffect const* aurEff)
        {
            if (Unit* owner = GetOwner()->ToUnit())
            {
                if (urand(0, 9) == 0)
                {
                    owner->CastSpell(owner, SPELL_SCOURGE_DISGUISE_EXPIRING, true);
                    //owner->Talk("Scourge Disguise Failing! Hide quickly!", CHAT_MSG_RAID_BOSS_WHISPER, LANG_UNIVERSAL, 20.0f, owner);
                    owner->MonsterWhisper("Scourge Disguise Failing! Hide quickly!", owner->GetGUID(), true);
                    owner->RemoveAura(GetAura());
                }
            }
        }

        void Register() override
        {
            DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(aura_script_impl::CalcPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleDummy, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_script_impl();
    }
};

class npc_nass : public CreatureScript
{
public:
    npc_nass() : CreatureScript("npc_nass") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            QUEST_KICKIN_NASS               = 12630,

            SPELL_KICK_NASS                 = 51866,
            SPELL_NASS_SAY                  = 51867,
            SPELL_COLLECT_HAIR              = 51870,
            SPELL_NASS_KILL_CREDIT          = 51871,

            NPC_BUNNY                       = 28523,

            EVENT_MOVE_TO_BUNNY             = 1,
            EVENT_REACHED_BUNNY,
            EVENT_COLLECTED_SAMPLE,
            EVENT_RETURN
        };

        void InitializeAI() override
        {
            me->SetReactState(REACT_DEFENSIVE);
        }

        void SpellHit(Unit* caster, SpellInfo const* spellInfo) override
        {
            switch (spellInfo->Id)
            {
                case SPELL_KICK_NASS:
                    if (bunnyGUID.IsEmpty())
                    {
                        me->StopMoving();
                        me->SetReactState(REACT_PASSIVE);
                        me->HandleEmoteCommand(EMOTE_ONESHOT_WOUND_CRITICAL);
                        events.ScheduleEvent(EVENT_MOVE_TO_BUNNY, 1500);
                    }
                    break;
                case SPELL_NASS_SAY:
                    Talk(0);
                    break;
            }
        }

        void ExecuteEvent(uint32 eventId)
        {
            switch (eventId)
            {
                case EVENT_MOVE_TO_BUNNY:
                    if (Creature* bunny = me->FindNearestCreature(NPC_BUNNY, 20.0f))
                    {
                        bunnyGUID = bunny->GetGUID();
                        me->GetMotionMaster()->MoveSplinePoint(bunny->GetNearPosition(1.0f, bunny->GetRelativeAngle(me)), 0.0f, false, false, (Unit*)0, 0.0f, false, true);
                        events.ScheduleEvent(EVENT_REACHED_BUNNY, me->GetSplineDuration() + 300);
                    }
                    else
                        events.ScheduleEvent(EVENT_RETURN, 1000);
                    break;
                case EVENT_REACHED_BUNNY:
                    if (Creature* bunny = ObjectAccessor::GetCreature(*me, bunnyGUID))
                    {
                        DoCast(bunny, SPELL_COLLECT_HAIR);
                        events.ScheduleEvent(EVENT_COLLECTED_SAMPLE, 3200);
                    }
                    else
                        events.ScheduleEvent(EVENT_RETURN, 1000);
                    break;
                case EVENT_COLLECTED_SAMPLE:
                    DoCast(SPELL_NASS_KILL_CREDIT);
                    events.ScheduleEvent(EVENT_RETURN, 800);
                    break;
                case EVENT_RETURN:
                    me->SetReactState(REACT_DEFENSIVE);
                    DespawnCreature(bunnyGUID);
                    EnterEvadeMode();
                    CheckProgress();
                    break;
            }
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent(eventId);

            ScriptedAI::UpdateAI(diff);
        }

        void CheckProgress()
        {
            if (me->IsSummon())
                if (Unit* owner = me->ToTempSummon()->GetOwner())
                    if (owner->ToPlayer() && owner->ToPlayer()->GetQuestStatus(QUEST_KICKIN_NASS) == QUEST_STATE_COMPLETE)
                        me->DespawnOrUnsummon(5000);
        }

    private:
        EventMap events;
        ObjectGuid bunnyGUID;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

void AddSC_zuldrak()
{
    new npc_drakuru_shackles();
    new npc_captured_rageclaw();
    new npc_released_offspring_harkoa();
    new npc_crusade_recruit();
    new npc_betrayal_drakuru_base();
    new npc_betrayal_drakuru();
    new npc_betrayal_blightblood_troll();
    new npc_alchemist_finklestein();
    new npc_storm_cloud();
    new npc_ancient_drakkari();
    new npc_explosive_charges_bunny();
    new npc_zuldrak_decaying_ghoul();
    new npc_ghoul_feeding_kc_bunny();
    new npc_nass();

    new go_scourge_enclosure();
    new go_finklesteins_cauldron();

    new spell_summon_harkoas_kitten();
    new spell_random_ingredient_aura();
    new spell_random_ingredient();
    new spell_pot_check();
    new spell_fetch_ingredient_aura();
    new spell_blight_fog();
    new spell_charm_drakuru_servant();
    new spell_scourge_disguise_instability();
}

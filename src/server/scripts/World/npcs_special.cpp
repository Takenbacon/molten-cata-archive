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

/* ScriptData
SDName: Npcs_Special
SD%Complete: 100
SDComment: To be used for special NPCs that are located globally.
SDCategory: NPCs
EndScriptData
*/

/* ContentData
npc_air_force_bots       80%    support for misc (invisible) guard bots in areas where player allowed to fly. Summon guards after a preset time if tagged by spell
npc_lunaclaw_spirit      80%    support for quests 6001/6002 (Body and Heart)
npc_chicken_cluck       100%    support for quest 3861 (Cluck!)
npc_dancing_flames      100%    midsummer event NPC
npc_guardian            100%    guardianAI used to prevent players from accessing off-limits areas. Not in use by SD2
npc_garments_of_quests   80%    NPC's related to all Garments of-quests 5621, 5624, 5625, 5648, 565
npc_injured_patient     100%    patients for triage-quests (6622 and 6624)
npc_doctor              100%    Gustaf Vanhowzen and Gregory Victor, quest 6622 and 6624 (Triage)
npc_mount_vendor        100%    Regular mount vendors all over the world. Display gossip if player doesn't meet the requirements to buy
npc_rogue_trainer        80%    Scripted trainers, so they are able to offer item 17126 for class quest 6681
npc_sayge               100%    Darkmoon event fortune teller, buff player based on answers given
npc_snake_trap_serpents  80%    AI for snakes that summoned by Snake Trap
npc_shadowfiend         100%   restore 5% of owner's mana when shadowfiend die from damage
npc_locksmith            75%    list of keys needs to be confirmed
npc_firework            100%    NPC's summoned by rockets and rocket clusters, for making them cast visual
EndContentData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "ScriptedEscortAI.h"
#include "ObjectMgr.h"
#include "ScriptMgr.h"
#include "World.h"
#include "PassiveAI.h"
#include "GameEventMgr.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Cell.h"
#include "Pet.h"
#include "PetAI.h"
#include "ArraySize.h"
#include "SpellMgr.h"
#include "SpellAuraEffects.h"
#include "CombatAI.h"
#include "SpellScript.h"
#include "ObjectVisitors.hpp"
#include "GameObjectAI.h"

/*########
# npc_air_force_bots
#########*/

enum SpawnType
{
    SPAWNTYPE_TRIPWIRE_ROOFTOP,                             // no warning, summon Creature at smaller range
    SPAWNTYPE_ALARMBOT,                                     // cast guards mark and summon npc - if player shows up with that buff duration < 5 seconds attack
};

struct SpawnAssociation
{
    uint32 thisCreatureEntry;
    uint32 spawnedCreatureEntry;
    SpawnType spawnType;
};

enum AirFoceBots
{
    SPELL_GUARDS_MARK               = 38067,
    AURA_DURATION_TIME_LEFT         = 5000
};

float const RANGE_TRIPWIRE          = 15.0f;
float const RANGE_GUARDS_MARK       = 50.0f;

SpawnAssociation spawnAssociations[] =
{
    {2614,  15241, SPAWNTYPE_ALARMBOT},                     //Air Force Alarm Bot (Alliance)
    {2615,  15242, SPAWNTYPE_ALARMBOT},                     //Air Force Alarm Bot (Horde)
    {21974, 21976, SPAWNTYPE_ALARMBOT},                     //Air Force Alarm Bot (Area 52)
    {21993, 15242, SPAWNTYPE_ALARMBOT},                     //Air Force Guard Post (Horde - Bat Rider)
    {21996, 15241, SPAWNTYPE_ALARMBOT},                     //Air Force Guard Post (Alliance - Gryphon)
    {21997, 21976, SPAWNTYPE_ALARMBOT},                     //Air Force Guard Post (Goblin - Area 52 - Zeppelin)
    {21999, 15241, SPAWNTYPE_TRIPWIRE_ROOFTOP},             //Air Force Trip Wire - Rooftop (Alliance)
    {22001, 15242, SPAWNTYPE_TRIPWIRE_ROOFTOP},             //Air Force Trip Wire - Rooftop (Horde)
    {22002, 15242, SPAWNTYPE_TRIPWIRE_ROOFTOP},             //Air Force Trip Wire - Ground (Horde)
    {22003, 15241, SPAWNTYPE_TRIPWIRE_ROOFTOP},             //Air Force Trip Wire - Ground (Alliance)
    {22063, 21976, SPAWNTYPE_TRIPWIRE_ROOFTOP},             //Air Force Trip Wire - Rooftop (Goblin - Area 52)
    {22065, 22064, SPAWNTYPE_ALARMBOT},                     //Air Force Guard Post (Ethereal - Stormspire)
    {22066, 22067, SPAWNTYPE_ALARMBOT},                     //Air Force Guard Post (Scryer - Dragonhawk)
    {22068, 22064, SPAWNTYPE_TRIPWIRE_ROOFTOP},             //Air Force Trip Wire - Rooftop (Ethereal - Stormspire)
    {22069, 22064, SPAWNTYPE_ALARMBOT},                     //Air Force Alarm Bot (Stormspire)
    {22070, 22067, SPAWNTYPE_TRIPWIRE_ROOFTOP},             //Air Force Trip Wire - Rooftop (Scryer)
    {22071, 22067, SPAWNTYPE_ALARMBOT},                     //Air Force Alarm Bot (Scryer)
    {22078, 22077, SPAWNTYPE_ALARMBOT},                     //Air Force Alarm Bot (Aldor)
    {22079, 22077, SPAWNTYPE_ALARMBOT},                     //Air Force Guard Post (Aldor - Gryphon)
    {22080, 22077, SPAWNTYPE_TRIPWIRE_ROOFTOP},             //Air Force Trip Wire - Rooftop (Aldor)
    {22086, 22085, SPAWNTYPE_ALARMBOT},                     //Air Force Alarm Bot (Sporeggar)
    {22087, 22085, SPAWNTYPE_ALARMBOT},                     //Air Force Guard Post (Sporeggar - Spore Bat)
    {22088, 22085, SPAWNTYPE_TRIPWIRE_ROOFTOP},             //Air Force Trip Wire - Rooftop (Sporeggar)
    {22090, 22089, SPAWNTYPE_ALARMBOT},                     //Air Force Guard Post (Toshley's Station - Flying Machine)
    {22124, 22122, SPAWNTYPE_ALARMBOT},                     //Air Force Alarm Bot (Cenarion)
    {22125, 22122, SPAWNTYPE_ALARMBOT},                     //Air Force Guard Post (Cenarion - Stormcrow)
    {22126, 22122, SPAWNTYPE_ALARMBOT}                      //Air Force Trip Wire - Rooftop (Cenarion Expedition)
};

class npc_air_force_bots : public CreatureScript
{
public:
    npc_air_force_bots() : CreatureScript("npc_air_force_bots") { }

    struct npc_air_force_botsAI : public ScriptedAI
    {
        npc_air_force_botsAI(Creature* creature) : ScriptedAI(creature)
        {
            SpawnAssoc = NULL;
            SpawnedGUID.Clear();

            // find the correct spawnhandling
            static uint32 entryCount = TC_ARRAY_SIZE(spawnAssociations);

            for (uint8 i = 0; i < entryCount; ++i)
            {
                if (spawnAssociations[i].thisCreatureEntry == creature->GetEntry())
                {
                    SpawnAssoc = &spawnAssociations[i];
                    break;
                }
            }

            if (!SpawnAssoc)
                TC_LOG_ERROR("sql.sql", "TCSR: Creature template entry %u has ScriptName npc_air_force_bots, but it's not handled by that script", creature->GetEntry());
            else
            {
                CreatureTemplate const* spawnedTemplate = sObjectMgr->GetCreatureTemplate(SpawnAssoc->spawnedCreatureEntry);

                if (!spawnedTemplate)
                {
                    TC_LOG_ERROR("sql.sql", "TCSR: Creature template entry %u does not exist in DB, which is required by npc_air_force_bots", SpawnAssoc->spawnedCreatureEntry);
                    SpawnAssoc = NULL;
                    return;
                }
            }
        }

        SpawnAssociation* SpawnAssoc;
        ObjectGuid SpawnedGUID;

        void Reset() override { }

        Creature* SummonGuard()
        {
            Creature* summoned = me->SummonCreature(SpawnAssoc->spawnedCreatureEntry, 0.0f, 0.0f, 0.0f, 0.0f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 300000);

            if (summoned)
                SpawnedGUID = summoned->GetGUID();
            else
            {
                TC_LOG_ERROR("sql.sql", "TCSR: npc_air_force_bots: wasn't able to spawn Creature %u", SpawnAssoc->spawnedCreatureEntry);
                SpawnAssoc = NULL;
            }

            return summoned;
        }

        Creature* GetSummonedGuard()
        {
            Creature* creature = Unit::GetCreature(*me, SpawnedGUID);

            if (creature && creature->IsAlive())
                return creature;

            return NULL;
        }

        void MoveInLineOfSight(Unit* who) override
        {
            if (!SpawnAssoc)
                return;

            if (me->IsValidAttackTarget(who))
            {
                Player* playerTarget = who->ToPlayer();

                // airforce guards only spawn for players
                if (!playerTarget)
                    return;

                Creature* lastSpawnedGuard = SpawnedGUID == 0 ? NULL : GetSummonedGuard();

                // prevent calling Unit::GetUnit at next MoveInLineOfSight call - speedup
                if (!lastSpawnedGuard)
                    SpawnedGUID.Clear();

                switch (SpawnAssoc->spawnType)
                {
                    case SPAWNTYPE_ALARMBOT:
                    {
                        if (!who->IsWithinDistInMap(me, RANGE_GUARDS_MARK))
                            return;

                        Aura* markAura = who->GetAura(SPELL_GUARDS_MARK);
                        if (markAura)
                        {
                            // the target wasn't able to move out of our range within 25 seconds
                            if (!lastSpawnedGuard)
                            {
                                lastSpawnedGuard = SummonGuard();

                                if (!lastSpawnedGuard)
                                    return;
                            }

                            if (markAura->GetDuration() < AURA_DURATION_TIME_LEFT)
                                if (!lastSpawnedGuard->GetVictim())
                                    lastSpawnedGuard->AI()->AttackStart(who);
                        }
                        else
                        {
                            if (!lastSpawnedGuard)
                                lastSpawnedGuard = SummonGuard();

                            if (!lastSpawnedGuard)
                                return;

                            //lastSpawnedGuard->CastSpell(who, SPELL_GUARDS_MARK, true);
                        }
                        break;
                    }
                    case SPAWNTYPE_TRIPWIRE_ROOFTOP:
                    {
                        if (!who->IsWithinDistInMap(me, RANGE_TRIPWIRE))
                            return;

                        if (!lastSpawnedGuard)
                            lastSpawnedGuard = SummonGuard();

                        if (!lastSpawnedGuard)
                            return;

                        // ROOFTOP only triggers if the player is on the ground
                        if (!playerTarget->IsFlying() && !lastSpawnedGuard->GetVictim())
                            lastSpawnedGuard->AI()->AttackStart(who);

                        break;
                    }
                }
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_air_force_botsAI(creature);
    }
};

/*######
## npc_lunaclaw_spirit
######*/

enum LunaclawSpirit
{
    QUEST_BODY_HEART_A      = 6001,
    QUEST_BODY_HEART_H      = 6002,

    TEXT_ID_DEFAULT         = 4714,
    TEXT_ID_PROGRESS        = 4715
};

#define GOSSIP_ITEM_GRANT   "You have thought well, spirit. I ask you to grant me the strength of your body and the strength of your heart."

class npc_lunaclaw_spirit : public CreatureScript
{
public:
    npc_lunaclaw_spirit() : CreatureScript("npc_lunaclaw_spirit") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (player->GetQuestStatus(QUEST_BODY_HEART_A) == QUEST_STATUS_INCOMPLETE || player->GetQuestStatus(QUEST_BODY_HEART_H) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_GRANT, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        player->SEND_GOSSIP_MENU(TEXT_ID_DEFAULT, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        if (action == GOSSIP_ACTION_INFO_DEF + 1)
        {
            player->SEND_GOSSIP_MENU(TEXT_ID_PROGRESS, creature->GetGUID());
            player->AreaExploredOrEventHappens(player->GetTeam() == ALLIANCE ? QUEST_BODY_HEART_A : QUEST_BODY_HEART_H);
        }
        return true;
    }
};

/*########
# npc_chicken_cluck
#########*/

enum ChickenCluck
{
    EMOTE_HELLO_A       = 0,
    EMOTE_HELLO_H       = 1,
    EMOTE_CLUCK_TEXT    = 2,

    QUEST_CLUCK         = 3861,
    FACTION_FRIENDLY    = 35,
    FACTION_CHICKEN     = 31
};

class npc_chicken_cluck : public CreatureScript
{
public:
    npc_chicken_cluck() : CreatureScript("npc_chicken_cluck") { }

    struct npc_chicken_cluckAI : public ScriptedAI
    {
        npc_chicken_cluckAI(Creature* creature) : ScriptedAI(creature) { }

        uint32 ResetFlagTimer;

        void Reset() override
        {
            ResetFlagTimer = 120000;
            me->setFaction(FACTION_CHICKEN);
            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
        }

        void EnterCombat(Unit* /*who*/) override { }

        void UpdateAI(uint32 diff) override
        {
            // Reset flags after a certain time has passed so that the next player has to start the 'event' again
            if (me->HasFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER))
            {
                if (ResetFlagTimer <= diff)
                {
                    EnterEvadeMode();
                    return;
                }
                else
                    ResetFlagTimer -= diff;
            }

            if (UpdateVictim())
                DoMeleeAttackIfReady();
        }

        void ReceiveEmote(Player* player, uint32 emote) override
        {
            switch (emote)
            {
                case TEXT_EMOTE_CHICKEN:
                    if (player->GetQuestStatus(QUEST_CLUCK) == QUEST_STATUS_NONE && rand() % 30 == 1)
                    {
                        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
                        me->setFaction(FACTION_FRIENDLY);
                        Talk(player->GetTeam() == HORDE ? EMOTE_HELLO_H : EMOTE_HELLO_A);
                    }
                    break;
                case TEXT_EMOTE_CHEER:
                    if (player->GetQuestStatus(QUEST_CLUCK) == QUEST_STATUS_COMPLETE)
                    {
                        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
                        me->setFaction(FACTION_FRIENDLY);
                        Talk(EMOTE_CLUCK_TEXT);
                    }
                    break;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_chicken_cluckAI(creature);
    }

    bool OnQuestAccept(Player* /*player*/, Creature* creature, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_CLUCK)
            CAST_AI(npc_chicken_cluck::npc_chicken_cluckAI, creature->AI())->Reset();

        return true;
    }

    bool OnQuestComplete(Player* /*player*/, Creature* creature, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_CLUCK)
            CAST_AI(npc_chicken_cluck::npc_chicken_cluckAI, creature->AI())->Reset();

        return true;
    }
};

/*######
## npc_dancing_flames
######*/

enum DancingFlames
{
    SPELL_BRAZIER           = 45423,
    SPELL_SEDUCTION         = 47057,
    SPELL_FIERY_AURA        = 45427
};

class npc_dancing_flames : public CreatureScript
{
public:
    npc_dancing_flames() : CreatureScript("npc_dancing_flames") { }

    struct npc_dancing_flamesAI : public ScriptedAI
    {
        npc_dancing_flamesAI(Creature* creature) : ScriptedAI(creature) { }

        bool Active;
        uint32 CanIteract;

        void Reset() override
        {
            Active = true;
            CanIteract = 3500;
            DoCast(me, SPELL_BRAZIER, true);
            DoCast(me, SPELL_FIERY_AURA, false);
            float x, y, z;
            me->GetPosition(x, y, z);
            me->Relocate(x, y, z + 0.94f);
            me->SetDisableGravity(true);
            me->HandleEmoteCommand(EMOTE_ONESHOT_DANCE);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!Active)
            {
                if (CanIteract <= diff)
                {
                    Active = true;
                    CanIteract = 3500;
                    me->HandleEmoteCommand(EMOTE_ONESHOT_DANCE);
                }
                else
                    CanIteract -= diff;
            }
        }

        void EnterCombat(Unit* /*who*/) override { }

        void ReceiveEmote(Player* player, uint32 emote) override
        {
            if (me->IsWithinLOS(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ()) && me->IsWithinDistInMap(player, 30.0f))
            {
                me->SetInFront(player);
                Active = false;

                switch (emote)
                {
                    case TEXT_EMOTE_KISS:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_SHY);
                        break;
                    case TEXT_EMOTE_WAVE:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_WAVE);
                        break;
                    case TEXT_EMOTE_BOW:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_BOW);
                        break;
                    case TEXT_EMOTE_JOKE:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_LAUGH);
                        break;
                    case TEXT_EMOTE_DANCE:
                        if (!player->HasAura(SPELL_SEDUCTION))
                            DoCast(player, SPELL_SEDUCTION, true);
                        break;
                }
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_dancing_flamesAI(creature);
    }
};

/*######
## Triage quest
######*/

enum Doctor
{
    SAY_DOC             = 0,

    DOCTOR_ALLIANCE     = 12939,
    DOCTOR_HORDE        = 12920,
    ALLIANCE_COORDS     = 7,
    HORDE_COORDS        = 6
};

struct Location
{
    float x, y, z, o;
};

static Location AllianceCoords[]=
{
    {-3757.38f, -4533.05f, 14.16f, 3.62f},                      // Top-far-right bunk as seen from entrance
    {-3754.36f, -4539.13f, 14.16f, 5.13f},                      // Top-far-left bunk
    {-3749.54f, -4540.25f, 14.28f, 3.34f},                      // Far-right bunk
    {-3742.10f, -4536.85f, 14.28f, 3.64f},                      // Right bunk near entrance
    {-3755.89f, -4529.07f, 14.05f, 0.57f},                      // Far-left bunk
    {-3749.51f, -4527.08f, 14.07f, 5.26f},                      // Mid-left bunk
    {-3746.37f, -4525.35f, 14.16f, 5.22f},                      // Left bunk near entrance
};

//alliance run to where
#define A_RUNTOX -3742.96f
#define A_RUNTOY -4531.52f
#define A_RUNTOZ 11.91f

static Location HordeCoords[]=
{
    {-1013.75f, -3492.59f, 62.62f, 4.34f},                      // Left, Behind
    {-1017.72f, -3490.92f, 62.62f, 4.34f},                      // Right, Behind
    {-1015.77f, -3497.15f, 62.82f, 4.34f},                      // Left, Mid
    {-1019.51f, -3495.49f, 62.82f, 4.34f},                      // Right, Mid
    {-1017.25f, -3500.85f, 62.98f, 4.34f},                      // Left, front
    {-1020.95f, -3499.21f, 62.98f, 4.34f}                       // Right, Front
};

//horde run to where
#define H_RUNTOX -1016.44f
#define H_RUNTOY -3508.48f
#define H_RUNTOZ 62.96f

uint32 const AllianceSoldierId[3] =
{
    12938,                                                  // 12938 Injured Alliance Soldier
    12936,                                                  // 12936 Badly injured Alliance Soldier
    12937                                                   // 12937 Critically injured Alliance Soldier
};

uint32 const HordeSoldierId[3] =
{
    12923,                                                  //12923 Injured Soldier
    12924,                                                  //12924 Badly injured Soldier
    12925                                                   //12925 Critically injured Soldier
};

class npc_mage_orb : public CreatureScript
{
public:
    npc_mage_orb() : CreatureScript("npc_mage_orb") {}

    struct npc_mage_orbAI : public ScriptedAI
    {
        Position pos;

        npc_mage_orbAI(Creature* creature) : ScriptedAI(creature)
        {
            me->GetFirstCollisionPosition(pos, 60, 0.0f, me->GetObjectSize());
        }

        void Reset()
        {
            me->SetDisableGravity(false, true);
            me->SetHover(true);
            uint32 spellId = me->GetEntry() == 45322 ? 84717 : 82690;
            me->CastSpell(me, spellId, true);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
            me->SetReactState(REACT_PASSIVE);
            me->GetMotionMaster()->MovePoint(0, pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), false);
        }

        void OnDespawn() override
        {
            if (me->GetEntry() == 44214)
                if (Unit* owner = me->GetOwner())
                    if (AuraEffect* aurEff = owner->GetAuraEffect(SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, SPELLFAMILY_MAGE, 31, EFFECT_0))
                        if (roll_chance_i(aurEff->GetSpellInfo()->ProcChance))
                            me->CastSpell(me, 83619, true, NULL, NULL, owner->GetGUID());
        }

        void UpdateAI(uint32 diff) {}
        void EnterCombat(Unit* /*who*/) {}
        void AttackStart(Unit* /*who*/) {}
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_mage_orbAI(creature);
    }
};

/*######
## npc_doctor (handles both Gustaf Vanhowzen and Gregory Victor)
######*/
class npc_doctor : public CreatureScript
{
public:
    npc_doctor() : CreatureScript("npc_doctor") { }

    struct npc_doctorAI : public ScriptedAI
    {
        npc_doctorAI(Creature* creature) : ScriptedAI(creature) { }

        ObjectGuid PlayerGUID;

        uint32 SummonPatientTimer;
        uint32 SummonPatientCount;
        uint32 PatientDiedCount;
        uint32 PatientSavedCount;

        bool Event;

        GuidList Patients;
        std::vector<Location*> Coordinates;

        void Reset() override
        {
            PlayerGUID.Clear();

            SummonPatientTimer = 10000;
            SummonPatientCount = 0;
            PatientDiedCount = 0;
            PatientSavedCount = 0;

            Patients.clear();
            Coordinates.clear();

            Event = false;

            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        }

        void BeginEvent(Player* player)
        {
            PlayerGUID = player->GetGUID();

            SummonPatientTimer = 10000;
            SummonPatientCount = 0;
            PatientDiedCount = 0;
            PatientSavedCount = 0;

            switch (me->GetEntry())
            {
                case DOCTOR_ALLIANCE:
                    for (uint8 i = 0; i < ALLIANCE_COORDS; ++i)
                        Coordinates.push_back(&AllianceCoords[i]);
                    break;
                case DOCTOR_HORDE:
                    for (uint8 i = 0; i < HORDE_COORDS; ++i)
                        Coordinates.push_back(&HordeCoords[i]);
                    break;
            }

            Event = true;
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        }

        void PatientDied(Location* point)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, PlayerGUID);
            if (player && ((player->GetQuestStatus(6624) == QUEST_STATUS_INCOMPLETE) || (player->GetQuestStatus(6622) == QUEST_STATUS_INCOMPLETE)))
            {
                ++PatientDiedCount;

                if (PatientDiedCount > 5 && Event)
                {
                    if (player->GetQuestStatus(6624) == QUEST_STATUS_INCOMPLETE)
                        player->FailQuest(6624);
                    else if (player->GetQuestStatus(6622) == QUEST_STATUS_INCOMPLETE)
                        player->FailQuest(6622);

                    Reset();
                    return;
                }

                Coordinates.push_back(point);
            }
            else
                // If no player or player abandon quest in progress
                Reset();
        }

        void PatientSaved(Creature* /*soldier*/, Player* player, Location* point)
        {
            if (player && PlayerGUID == player->GetGUID())
            {
                if ((player->GetQuestStatus(6624) == QUEST_STATUS_INCOMPLETE) || (player->GetQuestStatus(6622) == QUEST_STATUS_INCOMPLETE))
                {
                    ++PatientSavedCount;

                    if (PatientSavedCount == 15)
                    {
                        if (!Patients.empty())
                        {
                            GuidList::const_iterator itr;
                            for (itr = Patients.begin(); itr != Patients.end(); ++itr)
                            {
                                if (Creature* patient = Unit::GetCreature((*me), *itr))
                                    patient->setDeathState(JUST_DIED);
                            }
                        }

                        if (player->GetQuestStatus(6624) == QUEST_STATUS_INCOMPLETE)
                            player->AreaExploredOrEventHappens(6624);
                        else if (player->GetQuestStatus(6622) == QUEST_STATUS_INCOMPLETE)
                            player->AreaExploredOrEventHappens(6622);

                        Reset();
                        return;
                    }

                    Coordinates.push_back(point);
                }
            }
        }

        void UpdateAI(uint32 diff) override;

        void EnterCombat(Unit* /*who*/) override { }
    };

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) override
    {
        if ((quest->GetQuestId() == 6624) || (quest->GetQuestId() == 6622))
            CAST_AI(npc_doctor::npc_doctorAI, creature->AI())->BeginEvent(player);

        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_doctorAI(creature);
    }
};

/*#####
## npc_injured_patient (handles all the patients, no matter Horde or Alliance)
#####*/

class npc_injured_patient : public CreatureScript
{
public:
    npc_injured_patient() : CreatureScript("npc_injured_patient") { }

    struct npc_injured_patientAI : public ScriptedAI
    {
        npc_injured_patientAI(Creature* creature) : ScriptedAI(creature) { }

        ObjectGuid DoctorGUID;
        Location* Coord;

        void Reset() override
        {
            DoctorGUID.Clear();
            Coord = NULL;

            //no select
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

            //no regen health
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IN_COMBAT);

            //to make them lay with face down
            me->SetUInt32Value(UNIT_FIELD_BYTES_1, UNIT_STAND_STATE_DEAD);

            uint32 mobId = me->GetEntry();

            switch (mobId)
            {                                                   //lower max health
                case 12923:
                case 12938:                                     //Injured Soldier
                    me->SetHealth(me->CountPctFromMaxHealth(75));
                    break;
                case 12924:
                case 12936:                                     //Badly injured Soldier
                    me->SetHealth(me->CountPctFromMaxHealth(50));
                    break;
                case 12925:
                case 12937:                                     //Critically injured Soldier
                    me->SetHealth(me->CountPctFromMaxHealth(25));
                    break;
            }
        }

        void EnterCombat(Unit* /*who*/) override { }

        void SpellHit(Unit* caster, SpellInfo const* spell) override
        {
            Player* player = caster->ToPlayer();
            if (!player || !me->IsAlive() || spell->Id != 20804)
                return;

            if (player->GetQuestStatus(6624) == QUEST_STATUS_INCOMPLETE || player->GetQuestStatus(6622) == QUEST_STATUS_INCOMPLETE)
                if (DoctorGUID)
                    if (Creature* doctor = Unit::GetCreature(*me, DoctorGUID))
                        CAST_AI(npc_doctor::npc_doctorAI, doctor->AI())->PatientSaved(me, player, Coord);

            //make not selectable
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

            //regen health
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IN_COMBAT);

            //stand up
            me->SetUInt32Value(UNIT_FIELD_BYTES_1, UNIT_STAND_STATE_STAND);

            Talk(SAY_DOC);

            uint32 mobId = me->GetEntry();
            me->SetWalk(false);

            switch (mobId)
            {
                case 12923:
                case 12924:
                case 12925:
                    me->GetMotionMaster()->MovePoint(0, H_RUNTOX, H_RUNTOY, H_RUNTOZ);
                    break;
                case 12936:
                case 12937:
                case 12938:
                    me->GetMotionMaster()->MovePoint(0, A_RUNTOX, A_RUNTOY, A_RUNTOZ);
                    break;
            }
        }

        void UpdateAI(uint32 /*diff*/) override
        {
            //lower HP on every world tick makes it a useful counter, not officlone though
            if (me->IsAlive() && me->GetHealth() > 6)
                me->ModifyHealth(-5);

            if (me->IsAlive() && me->GetHealth() <= 6)
            {
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IN_COMBAT);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                me->setDeathState(JUST_DIED);
                me->SetFlag(UNIT_DYNAMIC_FLAGS, 32);

                if (DoctorGUID)
                    if (Creature* doctor = Unit::GetCreature((*me), DoctorGUID))
                        CAST_AI(npc_doctor::npc_doctorAI, doctor->AI())->PatientDied(Coord);
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_injured_patientAI(creature);
    }
};

void npc_doctor::npc_doctorAI::UpdateAI(uint32 diff)
{
    if (Event && SummonPatientCount >= 20)
    {
        Reset();
        return;
    }

    if (Event)
    {
        if (SummonPatientTimer <= diff)
        {
            if (Coordinates.empty())
                return;

            std::vector<Location*>::iterator itr = Coordinates.begin();
            std::advance(itr, urand(0, Coordinates.size() - 1));
            uint32 patientEntry = 0;

            switch (me->GetEntry())
            {
                case DOCTOR_ALLIANCE:
                    patientEntry = AllianceSoldierId[rand() % 3];
                    break;
                case DOCTOR_HORDE:
                    patientEntry = HordeSoldierId[rand() % 3];
                    break;
                default:
                    TC_LOG_ERROR("scripts", "Invalid entry for Triage doctor. Please check your database");
                    return;
            }

            if (Location* point = *itr)
            {
                if (Creature* Patient = me->SummonCreature(patientEntry, point->x, point->y, point->z, point->o, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 5000))
                {
                    //303, this flag appear to be required for client side item->spell to work (TARGET_SINGLE_FRIEND)
                    Patient->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PVP_ATTACKABLE);

                    Patients.push_back(Patient->GetGUID());
                    CAST_AI(npc_injured_patient::npc_injured_patientAI, Patient->AI())->DoctorGUID = me->GetGUID();
                    CAST_AI(npc_injured_patient::npc_injured_patientAI, Patient->AI())->Coord = point;

                    Coordinates.erase(itr);
                }
            }
            SummonPatientTimer = 10000;
            ++SummonPatientCount;
        }
        else
            SummonPatientTimer -= diff;
    }
}

/*######
## npc_garments_of_quests
######*/

/// @todo get text for each NPC

enum Garments
{
    SPELL_LESSER_HEAL_R2    = 2052,
    SPELL_FORTITUDE_R1      = 1243,

    QUEST_MOON              = 5621,
    QUEST_LIGHT_1           = 5624,
    QUEST_LIGHT_2           = 5625,
    QUEST_SPIRIT            = 5648,
    QUEST_DARKNESS          = 5650,

    ENTRY_SHAYA             = 12429,
    ENTRY_ROBERTS           = 12423,
    ENTRY_DOLF              = 12427,
    ENTRY_KORJA             = 12430,
    ENTRY_DG_KEL            = 12428,

    // used by 12429, 12423, 12427, 12430, 12428, but signed for 12429
    SAY_THANKS              = 0,
    SAY_GOODBYE             = 1,
    SAY_HEALED              = 2,
};

class npc_garments_of_quests : public CreatureScript
{
public:
    npc_garments_of_quests() : CreatureScript("npc_garments_of_quests") { }

    struct npc_garments_of_questsAI : public npc_escortAI
    {
        npc_garments_of_questsAI(Creature* creature) : npc_escortAI(creature)
        {
            Reset();
        }

        ObjectGuid CasterGUID;

        bool IsHealed;
        bool CanRun;

        uint32 RunAwayTimer;

        void Reset() override
        {
            CasterGUID.Clear();

            IsHealed = false;
            CanRun = false;

            RunAwayTimer = 5000;

            me->SetStandState(UNIT_STAND_STATE_KNEEL);
            // expect database to have RegenHealth=0
            me->SetHealth(me->CountPctFromMaxHealth(70));
        }

        void EnterCombat(Unit* /*who*/) override { }

        void SpellHit(Unit* caster, SpellInfo const* spell) override
        {
            if (spell->Id == SPELL_LESSER_HEAL_R2 || spell->Id == SPELL_FORTITUDE_R1)
            {
                //not while in combat
                if (me->IsInCombat())
                    return;

                //nothing to be done now
                if (IsHealed && CanRun)
                    return;

                if (Player* player = caster->ToPlayer())
                {
                    switch (me->GetEntry())
                    {
                        case ENTRY_SHAYA:
                            if (player->GetQuestStatus(QUEST_MOON) == QUEST_STATUS_INCOMPLETE)
                            {
                                if (IsHealed && !CanRun && spell->Id == SPELL_FORTITUDE_R1)
                                {
                                    Talk(SAY_THANKS, caster->GetGUID());
                                    CanRun = true;
                                }
                                else if (!IsHealed && spell->Id == SPELL_LESSER_HEAL_R2)
                                {
                                    CasterGUID = caster->GetGUID();
                                    me->SetStandState(UNIT_STAND_STATE_STAND);
                                    Talk(SAY_HEALED, caster->GetGUID());
                                    IsHealed = true;
                                }
                            }
                            break;
                        case ENTRY_ROBERTS:
                            if (player->GetQuestStatus(QUEST_LIGHT_1) == QUEST_STATUS_INCOMPLETE)
                            {
                                if (IsHealed && !CanRun && spell->Id == SPELL_FORTITUDE_R1)
                                {
                                    Talk(SAY_THANKS, caster->GetGUID());
                                    CanRun = true;
                                }
                                else if (!IsHealed && spell->Id == SPELL_LESSER_HEAL_R2)
                                {
                                    CasterGUID = caster->GetGUID();
                                    me->SetStandState(UNIT_STAND_STATE_STAND);
                                    Talk(SAY_HEALED, caster->GetGUID());
                                    IsHealed = true;
                                }
                            }
                            break;
                        case ENTRY_DOLF:
                            if (player->GetQuestStatus(QUEST_LIGHT_2) == QUEST_STATUS_INCOMPLETE)
                            {
                                if (IsHealed && !CanRun && spell->Id == SPELL_FORTITUDE_R1)
                                {
                                    Talk(SAY_THANKS, caster->GetGUID());
                                    CanRun = true;
                                }
                                else if (!IsHealed && spell->Id == SPELL_LESSER_HEAL_R2)
                                {
                                    CasterGUID = caster->GetGUID();
                                    me->SetStandState(UNIT_STAND_STATE_STAND);
                                    Talk(SAY_HEALED, caster->GetGUID());
                                    IsHealed = true;
                                }
                            }
                            break;
                        case ENTRY_KORJA:
                            if (player->GetQuestStatus(QUEST_SPIRIT) == QUEST_STATUS_INCOMPLETE)
                            {
                                if (IsHealed && !CanRun && spell->Id == SPELL_FORTITUDE_R1)
                                {
                                    Talk(SAY_THANKS, caster->GetGUID());
                                    CanRun = true;
                                }
                                else if (!IsHealed && spell->Id == SPELL_LESSER_HEAL_R2)
                                {
                                    CasterGUID = caster->GetGUID();
                                    me->SetStandState(UNIT_STAND_STATE_STAND);
                                    Talk(SAY_HEALED, caster->GetGUID());
                                    IsHealed = true;
                                }
                            }
                            break;
                        case ENTRY_DG_KEL:
                            if (player->GetQuestStatus(QUEST_DARKNESS) == QUEST_STATUS_INCOMPLETE)
                            {
                                if (IsHealed && !CanRun && spell->Id == SPELL_FORTITUDE_R1)
                                {
                                    Talk(SAY_THANKS, caster->GetGUID());
                                    CanRun = true;
                                }
                                else if (!IsHealed && spell->Id == SPELL_LESSER_HEAL_R2)
                                {
                                    CasterGUID = caster->GetGUID();
                                    me->SetStandState(UNIT_STAND_STATE_STAND);
                                    Talk(SAY_HEALED, caster->GetGUID());
                                    IsHealed = true;
                                }
                            }
                            break;
                    }

                    // give quest credit, not expect any special quest objectives
                    if (CanRun)
                        player->TalkedToCreature(me->GetEntry(), me->GetGUID());
                }
            }
        }

        void WaypointReached(uint32 /*waypointId*/) override
        {
        }

        void UpdateAI(uint32 diff) override
        {
            if (CanRun && !me->IsInCombat())
            {
                if (RunAwayTimer <= diff)
                {
                    if (Unit* unit = Unit::GetUnit(*me, CasterGUID))
                    {
                        switch (me->GetEntry())
                        {
                            case ENTRY_SHAYA:
                                Talk(SAY_GOODBYE, unit->GetGUID());
                                break;
                            case ENTRY_ROBERTS:
                                Talk(SAY_GOODBYE, unit->GetGUID());
                                break;
                            case ENTRY_DOLF:
                                Talk(SAY_GOODBYE, unit->GetGUID());
                                break;
                            case ENTRY_KORJA:
                                Talk(SAY_GOODBYE, unit->GetGUID());
                                break;
                            case ENTRY_DG_KEL:
                                Talk(SAY_GOODBYE, unit->GetGUID());
                                break;
                        }

                        Start(false, true);
                    }
                    else
                        EnterEvadeMode();                       //something went wrong

                    RunAwayTimer = 30000;
                }
                else
                    RunAwayTimer -= diff;
            }

            npc_escortAI::UpdateAI(diff);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_garments_of_questsAI(creature);
    }
};

/*######
## npc_guardian
######*/

enum GuardianSpells
{
    SPELL_DEATHTOUCH            = 5
};

class npc_guardian : public CreatureScript
{
public:
    npc_guardian() : CreatureScript("npc_guardian") { }

    struct npc_guardianAI : public ScriptedAI
    {
        npc_guardianAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
        }

        void EnterCombat(Unit* /*who*/) override
        {
        }

        void UpdateAI(uint32 /*diff*/) override
        {
            if (!UpdateVictim())
                return;

            if (me->isAttackReady())
            {
                DoCastVictim(SPELL_DEATHTOUCH, true);
                me->resetAttackTimer();
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_guardianAI(creature);
    }
};

/*######
## npc_mount_vendor
######*/

class npc_mount_vendor : public CreatureScript
{
public:
    npc_mount_vendor() : CreatureScript("npc_mount_vendor") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        bool canBuy = false;
        uint32 vendor = creature->GetEntry();
        uint8 race = player->getRace();

        switch (vendor)
        {
            case 384:                                           //Katie Hunter
            case 1460:                                          //Unger Statforth
            case 2357:                                          //Merideth Carlson
            case 4885:                                          //Gregor MacVince
                if (player->GetReputationRank(72) != REP_EXALTED && race != RACE_HUMAN)
                    player->SEND_GOSSIP_MENU(5855, creature->GetGUID());
                else canBuy = true;
                break;
            case 1261:                                          //Veron Amberstill
                if (player->GetReputationRank(47) != REP_EXALTED && race != RACE_DWARF)
                    player->SEND_GOSSIP_MENU(5856, creature->GetGUID());
                else canBuy = true;
                break;
            case 3362:                                          //Ogunaro Wolfrunner
                if (player->GetReputationRank(76) != REP_EXALTED && race != RACE_ORC)
                    player->SEND_GOSSIP_MENU(5841, creature->GetGUID());
                else canBuy = true;
                break;
            case 3685:                                          //Harb Clawhoof
                if (player->GetReputationRank(81) != REP_EXALTED && race != RACE_TAUREN)
                    player->SEND_GOSSIP_MENU(5843, creature->GetGUID());
                else canBuy = true;
                break;
            case 4730:                                          //Lelanai
                if (player->GetReputationRank(69) != REP_EXALTED && race != RACE_NIGHTELF)
                    player->SEND_GOSSIP_MENU(5844, creature->GetGUID());
                else canBuy = true;
                break;
            case 4731:                                          //Zachariah Post
                if (player->GetReputationRank(68) != REP_EXALTED && race != RACE_UNDEAD_PLAYER)
                    player->SEND_GOSSIP_MENU(5840, creature->GetGUID());
                else canBuy = true;
                break;
            case 7952:                                          //Zjolnir
                if (player->GetReputationRank(530) != REP_EXALTED && race != RACE_TROLL)
                    player->SEND_GOSSIP_MENU(5842, creature->GetGUID());
                else canBuy = true;
                break;
            case 7955:                                          //Milli Featherwhistle
                if (player->GetReputationRank(54) != REP_EXALTED && race != RACE_GNOME)
                    player->SEND_GOSSIP_MENU(5857, creature->GetGUID());
                else canBuy = true;
                break;
            case 16264:                                         //Winaestra
                if (player->GetReputationRank(911) != REP_EXALTED && race != RACE_BLOODELF)
                    player->SEND_GOSSIP_MENU(10305, creature->GetGUID());
                else canBuy = true;
                break;
            case 17584:                                         //Torallius the Pack Handler
                if (player->GetReputationRank(930) != REP_EXALTED && race != RACE_DRAENEI)
                    player->SEND_GOSSIP_MENU(10239, creature->GetGUID());
                else canBuy = true;
                break;
            case 55285:                                         //Astrid Langstrump
                if (player->GetReputationRank(1134) != REP_EXALTED && race != RACE_WORGEN)
                    player->SEND_GOSSIP_MENU(13111, creature->GetGUID());
                else canBuy = true;
                break;
            case 48510:                                         //Kall Worthaton
                if (player->GetReputationRank(1133) != REP_EXALTED && race != RACE_GOBLIN)
                    player->SEND_GOSSIP_MENU(12439, creature->GetGUID());
                else canBuy = true;
                break;
        }

        if (canBuy)
        {
            if (creature->IsVendor())
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_VENDOR, GOSSIP_TEXT_BROWSE_GOODS, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_TRADE);
            player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
        }
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        if (action == GOSSIP_ACTION_TRADE)
            player->GetSession()->SendListInventory(creature->GetGUID());

        return true;
    }
};

/*######
## npc_rogue_trainer
######*/

#define GOSSIP_HELLO_ROGUE1 "I wish to unlearn my talents"
#define GOSSIP_HELLO_ROGUE2 "<Take the letter>"
#define GOSSIP_HELLO_ROGUE3 "Purchase a Dual Talent Specialization."

class npc_rogue_trainer : public CreatureScript
{
public:
    npc_rogue_trainer() : CreatureScript("npc_rogue_trainer") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (creature->IsTrainer())
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TRAINER, GOSSIP_TEXT_TRAIN, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_TRAIN);

        if (player->getClass() == CLASS_ROGUE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TRAINER, GOSSIP_HELLO_ROGUE1, GOSSIP_SENDER_MAIN, GOSSIP_OPTION_UNLEARNTALENTS);

        if (player->GetSpecsCount() == 1 && player->getLevel() >= sWorld->getIntConfig(CONFIG_MIN_DUALSPEC_LEVEL))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TRAINER, GOSSIP_HELLO_ROGUE3, GOSSIP_SENDER_MAIN, GOSSIP_OPTION_LEARNDUALSPEC);

        if (player->getClass() == CLASS_ROGUE && player->getLevel() >= 24 && !player->HasItemCount(17126) && !player->GetQuestRewardStatus(6681))
        {
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_HELLO_ROGUE2, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
            player->SEND_GOSSIP_MENU(5996, creature->GetGUID());
        } else
            player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());

        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF + 1:
                player->CLOSE_GOSSIP_MENU();
                player->CastSpell(player, 21100, false);
                break;
            case GOSSIP_ACTION_TRAIN:
                player->GetSession()->SendTrainerList(creature->GetGUID());
                break;
            case GOSSIP_OPTION_UNLEARNTALENTS:
                player->CLOSE_GOSSIP_MENU();
                player->SendTalentWipeConfirm(creature->GetGUID());
                break;
            case GOSSIP_OPTION_LEARNDUALSPEC:
                if (player->GetSpecsCount() == 1 && !(player->getLevel() < sWorld->getIntConfig(CONFIG_MIN_DUALSPEC_LEVEL)))
                {
                    if (!player->HasEnoughMoney(uint64(100000)))
                    {
                        player->SendBuyError(BUY_ERR_NOT_ENOUGHT_MONEY, 0, 0, 0);
                        player->PlayerTalkClass->SendCloseGossip();
                        break;
                    }
                    else
                    {
                        player->ModifyMoney(int64(-100000));

                        // Cast spells that teach dual spec
                        // Both are also ImplicitTarget self and must be cast by player
                        player->CastSpell(player, 63680, true, NULL, NULL, player->GetGUID());
                        player->CastSpell(player, 63624, true, NULL, NULL, player->GetGUID());

                        // Should show another Gossip text with "Congratulations..."
                        player->PlayerTalkClass->SendCloseGossip();
                    }
                }
                break;
        }
        return true;
    }
};

/*######
## npc_sayge
######*/

enum Sayge
{
    SPELL_DMG      = 23768, // dmg
    SPELL_RES      = 23769, // res
    SPELL_ARM      = 23767, // arm
    SPELL_SPI      = 23738, // spi
    SPELL_INT      = 23766, // int
    SPELL_STM      = 23737, // stm
    SPELL_STR      = 23735, // str
    SPELL_AGI      = 23736, // agi
    SPELL_FORTUNE  = 23765  // faire fortune
};

#define GOSSIP_HELLO_SAYGE          "Yes"
#define GOSSIP_SENDACTION_SAYGE1    "Slay the Man"
#define GOSSIP_SENDACTION_SAYGE2    "Turn him over to liege"
#define GOSSIP_SENDACTION_SAYGE3    "Confiscate the corn"
#define GOSSIP_SENDACTION_SAYGE4    "Let him go and have the corn"
#define GOSSIP_SENDACTION_SAYGE5    "Execute your friend painfully"
#define GOSSIP_SENDACTION_SAYGE6    "Execute your friend painlessly"
#define GOSSIP_SENDACTION_SAYGE7    "Let your friend go"
#define GOSSIP_SENDACTION_SAYGE8    "Confront the diplomat"
#define GOSSIP_SENDACTION_SAYGE9    "Show not so quiet defiance"
#define GOSSIP_SENDACTION_SAYGE10   "Remain quiet"
#define GOSSIP_SENDACTION_SAYGE11   "Speak against your brother openly"
#define GOSSIP_SENDACTION_SAYGE12   "Help your brother in"
#define GOSSIP_SENDACTION_SAYGE13   "Keep your brother out without letting him know"
#define GOSSIP_SENDACTION_SAYGE14   "Take credit, keep gold"
#define GOSSIP_SENDACTION_SAYGE15   "Take credit, share the gold"
#define GOSSIP_SENDACTION_SAYGE16   "Let the knight take credit"
#define GOSSIP_SENDACTION_SAYGE17   "Thanks"

class npc_sayge : public CreatureScript
{
public:
    npc_sayge() : CreatureScript("npc_sayge") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (player->HasSpellCooldown(SPELL_INT) ||
            player->HasSpellCooldown(SPELL_ARM) ||
            player->HasSpellCooldown(SPELL_DMG) ||
            player->HasSpellCooldown(SPELL_RES) ||
            player->HasSpellCooldown(SPELL_STR) ||
            player->HasSpellCooldown(SPELL_AGI) ||
            player->HasSpellCooldown(SPELL_STM) ||
            player->HasSpellCooldown(SPELL_SPI))
            player->SEND_GOSSIP_MENU(7393, creature->GetGUID());
        else
        {
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_HELLO_SAYGE, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
            player->SEND_GOSSIP_MENU(7339, creature->GetGUID());
        }

        return true;
    }

    void SendAction(Player* player, Creature* creature, uint32 action)
    {
        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF + 1:
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SENDACTION_SAYGE1,            GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SENDACTION_SAYGE2,            GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 3);
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SENDACTION_SAYGE3,            GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 4);
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SENDACTION_SAYGE4,            GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 5);
                player->SEND_GOSSIP_MENU(7340, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF + 2:
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SENDACTION_SAYGE5,            GOSSIP_SENDER_MAIN + 1, GOSSIP_ACTION_INFO_DEF);
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SENDACTION_SAYGE6,            GOSSIP_SENDER_MAIN + 2, GOSSIP_ACTION_INFO_DEF);
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SENDACTION_SAYGE7,            GOSSIP_SENDER_MAIN + 3, GOSSIP_ACTION_INFO_DEF);
                player->SEND_GOSSIP_MENU(7341, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF + 3:
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SENDACTION_SAYGE8,            GOSSIP_SENDER_MAIN + 4, GOSSIP_ACTION_INFO_DEF);
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SENDACTION_SAYGE9,            GOSSIP_SENDER_MAIN + 5, GOSSIP_ACTION_INFO_DEF);
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SENDACTION_SAYGE10,           GOSSIP_SENDER_MAIN + 2, GOSSIP_ACTION_INFO_DEF);
                player->SEND_GOSSIP_MENU(7361, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF + 4:
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SENDACTION_SAYGE11,           GOSSIP_SENDER_MAIN + 6, GOSSIP_ACTION_INFO_DEF);
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SENDACTION_SAYGE12,           GOSSIP_SENDER_MAIN + 7, GOSSIP_ACTION_INFO_DEF);
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SENDACTION_SAYGE13,           GOSSIP_SENDER_MAIN + 8, GOSSIP_ACTION_INFO_DEF);
                player->SEND_GOSSIP_MENU(7362, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF + 5:
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SENDACTION_SAYGE14,           GOSSIP_SENDER_MAIN + 5, GOSSIP_ACTION_INFO_DEF);
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SENDACTION_SAYGE15,           GOSSIP_SENDER_MAIN + 4, GOSSIP_ACTION_INFO_DEF);
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SENDACTION_SAYGE16,           GOSSIP_SENDER_MAIN + 3, GOSSIP_ACTION_INFO_DEF);
                player->SEND_GOSSIP_MENU(7363, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF:
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_SENDACTION_SAYGE17,           GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 6);
                player->SEND_GOSSIP_MENU(7364, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF + 6:
                creature->CastSpell(player, SPELL_FORTUNE, false);
                player->SEND_GOSSIP_MENU(7365, creature->GetGUID());
                break;
        }
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        switch (sender)
        {
            case GOSSIP_SENDER_MAIN:
                SendAction(player, creature, action);
                break;
            case GOSSIP_SENDER_MAIN + 1:
                creature->CastSpell(player, SPELL_DMG, false);
                player->AddSpellCooldown(SPELL_DMG, 0, 2 * HOUR * IN_MILLISECONDS);
                SendAction(player, creature, action);
                break;
            case GOSSIP_SENDER_MAIN + 2:
                creature->CastSpell(player, SPELL_RES, false);
                player->AddSpellCooldown(SPELL_RES, 0, 2 * HOUR * IN_MILLISECONDS);
                SendAction(player, creature, action);
                break;
            case GOSSIP_SENDER_MAIN + 3:
                creature->CastSpell(player, SPELL_ARM, false);
                player->AddSpellCooldown(SPELL_ARM, 0, 2 * HOUR * IN_MILLISECONDS);
                SendAction(player, creature, action);
                break;
            case GOSSIP_SENDER_MAIN + 4:
                creature->CastSpell(player, SPELL_SPI, false);
                player->AddSpellCooldown(SPELL_SPI, 0, 2 * HOUR * IN_MILLISECONDS);
                SendAction(player, creature, action);
                break;
            case GOSSIP_SENDER_MAIN + 5:
                creature->CastSpell(player, SPELL_INT, false);
                player->AddSpellCooldown(SPELL_INT, 0, 2 * HOUR * IN_MILLISECONDS);
                SendAction(player, creature, action);
                break;
            case GOSSIP_SENDER_MAIN + 6:
                creature->CastSpell(player, SPELL_STM, false);
                player->AddSpellCooldown(SPELL_STM, 0, 2 * HOUR * IN_MILLISECONDS);
                SendAction(player, creature, action);
                break;
            case GOSSIP_SENDER_MAIN + 7:
                creature->CastSpell(player, SPELL_STR, false);
                player->AddSpellCooldown(SPELL_STR, 0, 2 * HOUR * IN_MILLISECONDS);
                SendAction(player, creature, action);
                break;
            case GOSSIP_SENDER_MAIN + 8:
                creature->CastSpell(player, SPELL_AGI, false);
                player->AddSpellCooldown(SPELL_AGI, 0, 2 * HOUR * IN_MILLISECONDS);
                SendAction(player, creature, action);
                break;
        }
        return true;
    }
};

class npc_steam_tonk : public CreatureScript
{
public:
    npc_steam_tonk() : CreatureScript("npc_steam_tonk") { }

    struct npc_steam_tonkAI : public ScriptedAI
    {
        npc_steam_tonkAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
        void EnterCombat(Unit* /*who*/) override { }

        void OnPossess(bool apply)
        {
            if (apply)
            {
                // Initialize the action bar without the melee attack command
                me->InitCharmInfo();
                me->GetCharmInfo()->InitEmptyActionBar(false);

                me->SetReactState(REACT_PASSIVE);
            }
            else
                me->SetReactState(REACT_AGGRESSIVE);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_steam_tonkAI(creature);
    }
};

enum TonkMine
{
    SPELL_TONK_MINE_DETONATE    = 25099
};

class npc_tonk_mine : public CreatureScript
{
public:
    npc_tonk_mine() : CreatureScript("npc_tonk_mine") { }

    struct npc_tonk_mineAI : public ScriptedAI
    {
        npc_tonk_mineAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
        }

        uint32 ExplosionTimer;

        void Reset() override
        {
            ExplosionTimer = 3000;
        }

        void EnterCombat(Unit* /*who*/) override { }
        void AttackStart(Unit* /*who*/) override { }
        void MoveInLineOfSight(Unit* /*who*/) override { }

        void UpdateAI(uint32 diff) override
        {
            if (ExplosionTimer <= diff)
            {
                DoCast(me, SPELL_TONK_MINE_DETONATE, true);
                me->setDeathState(DEAD); // unsummon it
            }
            else
                ExplosionTimer -= diff;
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_tonk_mineAI(creature);
    }
};

/*####
## npc_snake_trap_serpents
####*/

enum SnakeTrapSerpents
{
    SPELL_MIND_NUMBING_POISON       = 25810,   // Viper
    SPELL_DEADLY_POISON             = 34655,   // Venomous Snake
    SPELL_CRIPPLING_POISON          = 30981,   // Viper

    NPC_VIPER                       = 19921
};

#define SAY_RANDOM_MOJO0    "Now that's what I call froggy-style!"
#define SAY_RANDOM_MOJO1    "Your lily pad or mine?"
#define SAY_RANDOM_MOJO2    "This won't take long, did it?"
#define SAY_RANDOM_MOJO3    "I thought you'd never ask!"
#define SAY_RANDOM_MOJO4    "I promise not to give you warts..."
#define SAY_RANDOM_MOJO5    "Feelin' a little froggy, are ya?"
#define SAY_RANDOM_MOJO6a   "Listen, "
#define SAY_RANDOM_MOJO6b   ", I know of a little swamp not too far from here...."
#define SAY_RANDOM_MOJO7    "There's just never enough Mojo to go around..."

class npc_mojo : public CreatureScript
{
public:
    npc_mojo() : CreatureScript("npc_mojo") { }

    struct npc_mojoAI : public ScriptedAI
    {
        npc_mojoAI(Creature* creature) : ScriptedAI(creature) {Reset();}
        uint32 hearts;
        ObjectGuid victimGUID;
        void Reset()
        {
            victimGUID.Clear();
            hearts = 15000;
            if (Unit* own = me->GetOwner())
                me->GetMotionMaster()->MoveFollow(own, 0, 0);
        }

        void EnterCombat(Unit* /*who*/){ }

        void UpdateAI(uint32 diff)
        {
            if (me->HasAura(20372))
            {
                if (hearts <= diff)
                {
                    me->RemoveAurasDueToSpell(20372);
                    hearts = 15000;
                } hearts -= diff;
            }
        }

        void ReceiveEmote(Player* player, uint32 emote)
        {
            me->HandleEmoteCommand(emote);
            Unit* owner = me->GetOwner();
            if (emote != TEXT_EMOTE_KISS || !owner || owner->GetTypeId() != TYPEID_PLAYER ||
                owner->ToPlayer()->GetTeam() != player->GetTeam())
            {
                return;
            }

            std::string whisp = "";
            switch (rand() % 8)
            {
                case 0:
                    whisp.append(SAY_RANDOM_MOJO0);
                    break;
                case 1:
                    whisp.append(SAY_RANDOM_MOJO1);
                    break;
                case 2:
                    whisp.append(SAY_RANDOM_MOJO2);
                    break;
                case 3:
                    whisp.append(SAY_RANDOM_MOJO3);
                    break;
                case 4:
                    whisp.append(SAY_RANDOM_MOJO4);
                    break;
                case 5:
                    whisp.append(SAY_RANDOM_MOJO5);
                    break;
                case 6:
                    whisp.append(SAY_RANDOM_MOJO6a);
                    whisp.append(player->GetName());
                    whisp.append(SAY_RANDOM_MOJO6b);
                    break;
                case 7:
                    whisp.append(SAY_RANDOM_MOJO7);
                    break;
            }

            me->MonsterWhisper(whisp.c_str(), player->GetGUID());
            if (victimGUID)
                if (Player* victim = ObjectAccessor::GetPlayer(*me, victimGUID))
                    victim->RemoveAura(43906); // remove polymorph frog thing
            me->AddAura(43906, player); // add polymorph frog thing
            victimGUID = player->GetGUID();
            DoCast(me, 20372, true); // tag.hearts
            me->GetMotionMaster()->MoveFollow(player, 0, 0);
            hearts = 15000;
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_mojoAI(creature);
    }
};

enum DarkIronGuzzler
{
    NPC_DARK_IRON_GUZZLER               = 23709,
    NPC_DARK_IRON_EVENT_GEN             = 23703,
    NPC_DARK_IRON_HERALD                = 24536,
    NPC_DARK_IRON_SPAWN_BUNNY           = 23894,
    NPC_BREWFEST_REVELER                = 24484,

    NPC_FESTIVE_KEG_1                   = 23702, // Thunderbrew Festive Keg
    NPC_FESTIVE_KEG_2                   = 23700, // Barleybrew Festive Keg
    NPC_FESTIVE_KEG_3                   = 23706, // Gordok Festive Keg
    NPC_FESTIVE_KEG_4                   = 24373, // T'chalis's Festive Keg
    NPC_FESTIVE_KEG_5                   = 24372, // Drohn's Festive Keg

    EVENT_START_DARK_IRON_EVENT         = 1,
    EVENT_SPAWN_DARK_IRON_BUNNIES,
    EVENT_RETREAT,

    SPELL_BREWFEST_TOAST                = 41586,
    SPELL_CREATE_SAMPLER                = 42518,
    SPELL_GO_TO_NEW_TARGET              = 42498,
    SPELL_ATTACK_KEG                    = 42393,
    SPELL_RETREAT                       = 42341,
    SPELL_DRINK                         = 42436,
    SPELL_PLAYERS_WON_A                 = 48145,
    SPELL_PLAYERS_WON_H                 = 49318,
    SPELL_MOLE_MACHINE_RETREAT_EFFECT   = 44210,
    SPELL_MOLE_MACHINE_SPAWN            = 43563,
    SPELL_MOLE_MACHINE_SPAWN_BIG        = 73071,
    
    ACTION_ATTACK_KEG                   = 1,
    ACTION_DARK_IRON_WON,
    ACTION_REVELER_RUN,
    ACTION_REVELER_RANDOM_EMOTE,
    ACTION_GUZZLER_DIED,

    SAY_RANDOM                          = 0,

    SAY_START                           = 0,
    SAY_RAND,
    SAY_RETREAT,
    SAY_WIN
};

uint32 AllianceKegs[3] =
{
    NPC_FESTIVE_KEG_1, NPC_FESTIVE_KEG_2, NPC_FESTIVE_KEG_3
};

uint32 HordeKegs[3] =
{
    NPC_FESTIVE_KEG_4, NPC_FESTIVE_KEG_5, NPC_FESTIVE_KEG_3
};

const Position RetreatPosAlliance = { -5152.3f, -603.529f, 398.356f, 0.0f };
const Position RetreatPosHorde = { 1197.63f, -4293.571f, 21.243f, 0.0f };

const Position KegPositionsA[3] =
{
    { -5159.85f, -632.055f, 397.179f, 1.46f },
    { -5186.53f, -599.753f, 397.176f, 0.02f },
    { -5146.28f, -576.265f, 397.176f, 0.09f }
};

const Position KegPositionsH[3] =
{
    { 1182.84f, -4273.27f, 21.2749f, 1.46f },
    { 1184.31f, -4314.62f, 21.3792f, 0.02f },
    { 1222.90f, -4296.74f, 21.2753f, 0.09f }
};

const Position SpawnBunnyPositionsA[60] =
{
    { -5168.79f, -597.261f, 398.101f, 3.85f },
    { -5154.99f, -589.220f, 397.346f, 3.85f },
    { -5168.34f, -585.515f, 397.688f, 3.85f },
    { -5160.86f, -606.370f, 398.063f, 3.85f },
    { -5163.08f, -592.054f, 398.022f, 3.85f },
    { -5160.24f, -579.148f, 397.180f, 3.85f },
    { -5172.88f, -576.900f, 397.339f, 3.85f },
    { -5180.10f, -583.465f, 397.775f, 3.85f },
    { -5176.84f, -592.674f, 397.622f, 3.85f },
    { -5172.06f, -606.161f, 397.352f, 3.85f },
    { -5162.50f, -614.447f, 397.741f, 3.85f },
    { -5153.05f, -618.085f, 398.125f, 3.85f },
    { -5148.92f, -607.028f, 398.537f, 3.85f },
    { -5155.28f, -598.890f, 398.092f, 3.85f },
    { -5146.97f, -591.708f, 397.372f, 3.85f },
    { -5136.80f, -598.046f, 397.426f, 3.85f },
    { -5162.12f, -599.126f, 398.169f, 3.85f },
    { -5155.22f, -611.064f, 398.384f, 5.58f },
    { -5172.68f, -617.705f, 397.190f, 0.80f },
    { -5165.55f, -602.531f, 397.959f, 2.48f },
    { -5162.54f, -596.897f, 398.152f, 5.58f },
    { -5171.02f, -590.153f, 397.964f, 0.80f },
    { -5177.63f, -600.892f, 397.344f, 2.48f },
    { -5175.10f, -585.409f, 397.801f, 5.58f },
    { -5160.90f, -585.973f, 397.494f, 0.80f },
    { -5149.72f, -598.186f, 398.000f, 2.48f },
    { -5140.41f, -606.157f, 398.110f, 0.80f },
    { -5148.44f, -613.181f, 398.464f, 3.85f },
    { -5139.43f, -612.224f, 398.017f, 5.58f },
    { -5160.22f, -622.226f, 397.487f, 2.53f },
    { -5165.48f, -608.644f, 397.621f, 3.85f },
    { -5154.42f, -605.168f, 398.364f, 1.23f },
    { -5156.09f, -594.039f, 397.730f, 0.32f },
    { -5151.52f, -593.310f, 397.529f, 0.32f },
    { -5143.66f, -603.026f, 398.192f, 0.80f },
    { -5142.34f, -595.296f, 397.526f, 3.32f },
    { -5154.10f, -582.890f, 397.179f, 6.32f },
    { -5166.12f, -578.236f, 397.194f, 4.12f },
    { -5182.11f, -589.290f, 397.433f, 3.21f },
    { -5173.67f, -598.698f, 397.764f, 5.21f },
    { -5170.57f, -612.272f, 397.254f, 1.12f },
    { -5157.81f, -615.534f, 398.061f, 3.21f },
    { -5170.45f, -619.995f, 397.201f, 5.03f },
    { -5178.76f, -596.961f, 397.377f, 1.75f },
    { -5156.98f, -580.003f, 397.177f, 0.12f },
    { -5179.38f, -586.717f, 397.709f, 4.49f },
    { -5165.36f, -587.727f, 397.835f, 1.67f },
    { -5153.73f, -615.453f, 398.279f, 0.85f },
    { -5152.15f, -595.603f, 397.770f, 4.91f },
    { -5162.17f, -574.909f, 397.177f, 5.91f },
    { -5168.06f, -574.334f, 397.179f, 4.72f },
    { -5175.60f, -580.338f, 397.672f, 1.99f },
    { -5173.89f, -589.037f, 397.868f, 2.61f },
    { -5174.16f, -610.400f, 397.190f, 1.88f },
    { -5168.59f, -608.303f, 397.421f, 3.79f },
    { -5139.81f, -601.143f, 397.845f, 5.16f },
    { -5148.49f, -602.523f, 398.322f, 5.16f },
    { -5150.64f, -587.595f, 397.217f, 5.83f },
    { -5164.38f, -582.486f, 397.347f, 5.68f },
    { -5170.38f, -581.177f, 397.410f, 1.41f }
};

const Position SpawnBunnyPositionsH[60] =
{
    { 1204.37f, -4279.81f, 21.1922f, 3.841230f },
    { 1198.54f, -4276.24f, 21.1922f, 0.617165f },
    { 1204.52f, -4282.65f, 21.1922f, 3.731270f },
    { 1195.59f, -4282.27f, 21.1928f, 0.428670f },
    { 1190.50f, -4279.52f, 21.1916f, 5.647640f },
    { 1186.50f, -4281.45f, 21.1916f, 0.526844f },
    { 1182.72f, -4285.52f, 21.1916f, 0.994156f },
    { 1198.15f, -4286.48f, 21.1970f, 3.531000f },
    { 1191.91f, -4286.18f, 21.1940f, 3.322870f },
    { 1188.62f, -4289.83f, 21.1958f, 4.457770f },
    { 1182.62f, -4292.68f, 21.1755f, 4.343880f },
    { 1185.53f, -4297.08f, 21.2927f, 0.456159f },
    { 1189.84f, -4296.02f, 21.3273f, 6.252400f },
    { 1194.04f, -4291.03f, 21.2161f, 1.284750f },
    { 1196.33f, -4295.06f, 21.2993f, 6.059970f },
    { 1200.13f, -4290.59f, 21.2003f, 0.797805f },
    { 1203.60f, -4287.35f, 21.1943f, 1.363290f },
    { 1199.90f, -4281.51f, 21.1974f, 3.805880f },
    { 1187.18f, -4285.77f, 21.1921f, 3.695920f },
    { 1185.34f, -4289.22f, 21.1921f, 4.528440f },
    { 1190.70f, -4293.48f, 21.2580f, 6.111020f },
    { 1200.36f, -4293.36f, 21.2189f, 0.322628f },
    { 1204.04f, -4291.89f, 21.1951f, 0.683911f },
    { 1207.19f, -4286.44f, 21.1920f, 1.359350f },
    { 1210.33f, -4284.73f, 21.1920f, 5.655480f },
    { 1212.97f, -4288.85f, 21.1920f, 4.257480f },
    { 1208.33f, -4291.20f, 21.1920f, 3.499570f },
    { 1206.46f, -4294.69f, 21.1925f, 4.630540f },
    { 1208.40f, -4297.30f, 21.1929f, 0.915605f },
    { 1213.24f, -4292.98f, 21.1929f, 0.518979f },
    { 1215.26f, -4296.66f, 21.1929f, 4.100400f },
    { 1212.44f, -4299.50f, 21.1929f, 3.664500f },
    { 1206.24f, -4300.01f, 21.1978f, 2.725950f },
    { 1199.34f, -4298.13f, 21.3770f, 3.020470f },
    { 1197.71f, -4300.08f, 21.4586f, 4.936840f },
    { 1203.39f, -4297.49f, 21.2196f, 2.003380f },
    { 1201.10f, -4301.55f, 21.3483f, 2.996910f },
    { 1196.24f, -4303.98f, 21.2509f, 2.663110f },
    { 1193.57f, -4298.09f, 21.4725f, 2.847680f },
    { 1189.90f, -4300.33f, 21.3319f, 3.970800f },
    { 1192.37f, -4303.41f, 21.2629f, 5.439500f },
    { 1207.39f, -4303.19f, 21.3475f, 0.350117f },
    { 1213.96f, -4302.97f, 21.1920f, 5.679050f },
    { 1214.59f, -4305.26f, 21.1920f, 4.477390f },
    { 1210.72f, -4304.51f, 21.3555f, 2.411790f },
    { 1209.12f, -4308.69f, 21.2430f, 2.714170f },
    { 1203.82f, -4303.28f, 21.2771f, 2.125120f },
    { 1204.53f, -4306.97f, 21.2342f, 3.625230f },
    { 1204.76f, -4310.99f, 21.2520f, 3.723410f },
    { 1201.80f, -4309.15f, 21.2576f, 2.223300f },
    { 1200.39f, -4305.57f, 21.2246f, 1.913070f },
    { 1197.17f, -4310.19f, 21.2920f, 3.373910f },
    { 1195.19f, -4307.90f, 21.2921f, 1.799180f },
    { 1192.68f, -4309.06f, 21.2945f, 2.078000f },
    { 1189.37f, -4304.97f, 21.2507f, 2.604220f },
    { 1185.69f, -4301.03f, 21.2623f, 2.223300f },
    { 1194.77f, -4300.84f, 21.3994f, 0.892044f },
    { 1197.76f, -4291.57f, 21.2130f, 1.194420f },
    { 1194.90f, -4285.23f, 21.1960f, 0.703549f },
    { 1201.07f, -4285.30f, 21.1986f, 6.134580f }
};

class DelayEventSummonGuzzler : public BasicEvent
{
public:
    DelayEventSummonGuzzler(Unit* me, uint8 index) : m_me(me), m_index(index) { }

    bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
    {
        Position pos = m_me->GetNearPosition(5.0f, m_index * M_PI_2);
        m_me->SummonCreature(NPC_DARK_IRON_GUZZLER, pos, TEMPSUMMON_TIMED_DESPAWN, 30000);
        return true;
    }

private:
    Unit* m_me;
    uint8 m_index;
};

class DelayEventMoleMachine : public BasicEvent
{
public:
    DelayEventMoleMachine(Unit* me) : m_me(me) { }

    bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
    {
        m_me->CastSpell(m_me, SPELL_MOLE_MACHINE_SPAWN, true);
        m_me->m_Events.AddEvent(new DelayEventCastSpell(m_me, SPELL_MOLE_MACHINE_RETREAT_EFFECT, m_me->GetGUID()), m_me->m_Events.CalculateTime(5000));
        for (uint8 i = 0; i < 4; i++)
            m_me->m_Events.AddEvent(new DelayEventSummonGuzzler(m_me, i), m_me->m_Events.CalculateTime(4000));
        return true;
    }

private:
    Unit* m_me;
    int32 m_action;
};

class npc_dark_iron_event_generator : public CreatureScript
{
public:
    npc_dark_iron_event_generator() : CreatureScript("npc_dark_iron_event_generator") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), deadGuzzlers(0), done(false) { }

        void InitializeAI() override
        {
            events.ScheduleEvent(EVENT_START_DARK_IRON_EVENT, 5000);
            events.ScheduleEvent(EVENT_RETREAT, 300000);
        }

        void HeraldTalk(uint8 id)
        {
            if (Creature* herald = me->FindNearestCreature(24536, 10.0f))
            {
                if (id < 2)
                {
                    if (herald->IsAIEnabled())
                        herald->AI()->Talk(0);
                }
                else
                {
                    std::string str = "";
                    switch (id)
                    {
                        case 2:
                            str = "RETREAT! We've taken a beating and had " + std::to_string(deadGuzzlers) + " casualties! We can't keep taking these losses! FALL BACK!!";
                            break;
                        case 3:
                            str = "We did it boys! Now back to the Grim Guzzler and we'll drink to the " + std::to_string(deadGuzzlers) + " that were injured!!";
                            break;
                    }

                    herald->Talk(str, CHAT_MSG_MONSTER_YELL, LANG_UNIVERSAL, 200.0f, herald);
                }
            }
        }

        void SpawnBunnies()
        {
            spawnBunnies.clear();
            spawnBunnies.resize(60);
            kegBunnies.clear();
            kegBunnies.resize(3);

            for (uint32 i = 0; i < 60; i++)
            {
                if (Creature* spawnBunny = me->SummonCreature(NPC_DARK_IRON_SPAWN_BUNNY, me->GetMapId() == 0 ? SpawnBunnyPositionsA[i] : SpawnBunnyPositionsH[i]))
                {
                    spawnBunny->m_Events.AddEvent(new DelayEventMoleMachine(spawnBunny), spawnBunny->m_Events.CalculateTime(urand(0, 280000)));
                    spawnBunnies[i] = spawnBunny->GetGUID();
                }
            }

            for (uint8 i = 0; i < 3; i++)
            {
                if (Creature* keg = me->SummonCreature(me->GetMapId() == 0 ? AllianceKegs[i] : HordeKegs[i], me->GetMapId() == 0 ? KegPositionsA[i] : KegPositionsH[i]))
                    kegBunnies[i] = keg->GetGUID();
            }

            if (me->GetMapId() == 0)
            {
                if (Creature* barleybrew = me->FindNearestCreature(23683, 100.0))
                    if (barleybrew->IsAIEnabled())
                        barleybrew->AI()->SetData(3, 3);

                if (Creature* thunderbrew = me->FindNearestCreature(23684, 100.0))
                    if (thunderbrew->IsAIEnabled())
                        thunderbrew->AI()->SetData(3, 3);

                if (Creature* gordok = me->FindNearestCreature(23685, 100.0))
                    if (gordok->IsAIEnabled())
                        gordok->AI()->SetData(3, 3);
            }
            else
            {
                if (Creature* tchali = me->FindNearestCreature(24493, 100.0))
                    if (tchali->IsAIEnabled())
                        tchali->AI()->SetData(3, 3);

                if (Creature* drohn = me->FindNearestCreature(24492, 100.0))
                    if (drohn->IsAIEnabled())
                        drohn->AI()->SetData(3, 3);

                if (Creature* gordok = me->FindNearestCreature(23685, 100.0))
                    if (gordok->IsAIEnabled())
                        gordok->AI()->SetData(3, 3);
            }
        }

        void MakeRevelersRun()
        {
            std::list<Creature*> revelers;
            me->GetCreatureListWithEntryInGrid(revelers, NPC_BREWFEST_REVELER, 200.0f);
            for (Creature* reveler : revelers)
            {
                if (reveler->IsAIEnabled())
                    reveler->AI()->DoAction(ACTION_REVELER_RUN);
            }
        }

        void MakeRevelersRespawn()
        {
            std::list<Creature*> revelers;
            me->GetCreatureListWithEntryInGrid(revelers, NPC_BREWFEST_REVELER, 200.0f);
            for (Creature* reveler : revelers)
                reveler->Respawn(true);
        }

        void DespawnEvent()
        {
            if (me->GetMapId() == 0)
            {
                if (Creature* barleybrew = me->FindNearestCreature(23683, 100.0))
                    if (barleybrew->IsAIEnabled())
                        barleybrew->AI()->SetData(4, 4);

                if (Creature* thunderbrew = me->FindNearestCreature(23684, 100.0))
                    if (thunderbrew->IsAIEnabled())
                        thunderbrew->AI()->SetData(4, 4);

                if (Creature* gordok = me->FindNearestCreature(23685, 100.0))
                    if (gordok->IsAIEnabled())
                        gordok->AI()->SetData(4, 4);
            }
            else
            {
                if (Creature* tchali = me->FindNearestCreature(24493, 100.0))
                    if (tchali->IsAIEnabled())
                        tchali->AI()->SetData(4, 4);

                if (Creature* drohn = me->FindNearestCreature(24492, 100.0))
                    if (drohn->IsAIEnabled())
                        drohn->AI()->SetData(4, 4);

                if (Creature* gordok = me->FindNearestCreature(23685, 100.0))
                    if (gordok->IsAIEnabled())
                        gordok->AI()->SetData(4, 4);
            }
            
            DespawnCreatureContainer(spawnBunnies);
            DespawnCreatureContainer(kegBunnies);
            MakeRevelersRespawn();
            DoCast(SPELL_RETREAT);
            DoCast(SPELL_MOLE_MACHINE_SPAWN_BIG);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_START_DARK_IRON_EVENT:
                        done = false;
                        MakeRevelersRun();
                        HeraldTalk(1);
                        events.ScheduleEvent(EVENT_SPAWN_DARK_IRON_BUNNIES, 10000);
                        events.ScheduleEvent(EVENT_START_DARK_IRON_EVENT, 1800000);
                        break;
                    case EVENT_SPAWN_DARK_IRON_BUNNIES:
                        SpawnBunnies();
                        break;
                    case EVENT_RETREAT:
                        DoCast(me->GetMapId() == 0 ? SPELL_PLAYERS_WON_A : SPELL_PLAYERS_WON_H);
                        HeraldTalk(2);
                        DespawnEvent();
                        break;
                }
            }
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_DARK_IRON_WON:
                    if (!done)
                    {
                        done = true;
                        HeraldTalk(3);
                        DespawnEvent();
                    }
                    break;
                case ACTION_GUZZLER_DIED:
                    deadGuzzlers++;
                    break;
            }
        }

    private:
        EventMap events;
        uint32 deadGuzzlers;
        GuidVector spawnBunnies;
        GuidVector kegBunnies;
        bool done;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class npc_dark_iron_guzzler : public CreatureScript
{
public:
    npc_dark_iron_guzzler() : CreatureScript("npc_dark_iron_guzzler") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature)
        {
            TalkTimer = urand(10000, 30000);
            faction = false;
        }

        void InitializeAI() override
        {
            faction = me->GetMapId() == 0; // Alliance: True, Horde: False
            me->SetWalk(true);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
            me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_GO_TO_NEW_TARGET, me->GetGUID()), me->m_Events.CalculateTime(1000));
            TalkTimer = (urand(1000, 220000));
        }

        void DarkIronWon()
        {
            if (Creature* eventGen = me->FindNearestCreature(NPC_DARK_IRON_EVENT_GEN, 200.0f))
                if (eventGen->IsAIEnabled())
                    eventGen->AI()->DoAction(ACTION_DARK_IRON_WON);
        }

        void AttackKeg()
        {
            uint8 keg = urand(0, 2);
            bool found = false;

            for (uint8 i = keg; i < keg + 3; i++)
            {
                if (Creature* keg = me->FindNearestCreature(faction ? AllianceKegs[i % 3] : HordeKegs[i % 3], 200.0f))
                {
                    found = true;
                    currentKeg = keg->GetEntry();
                    Position pos = keg->GetNearPosition(3.0f, keg->GetRelativeAngle(me));
                    me->GetMotionMaster()->MoveSplinePoint(pos);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ATTACK_KEG), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000), true, DEFAULT_BASIC_EVENT_ID);
                    break;
                }
            }

            if (!found)
            {
                DarkIronWon();
                return;
            }

            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ATTACK_KEG), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000), true, DEFAULT_BASIC_EVENT_ID);
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_ATTACK_KEG:
                    if (Creature* keg = me->FindNearestCreature(currentKeg, 10.0f))
                    {
                        DoCast(SPELL_ATTACK_KEG);
                        me->SetStandState(UNIT_STAND_STATE_SIT);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ATTACK_KEG), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                    }
                    else
                        DoCast(me, SPELL_GO_TO_NEW_TARGET);
                    break;
            }
        }

        void EnterEvadeMode() override { }

        // As you can see here we do not have to use a spellscript for this
        void SpellHit(Unit* caster, const SpellInfo* spell)
        {
            switch (spell->Id)
            {
                case SPELL_DRINK:
                    me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);

                    // Fake death - it's only visual!
                    me->StopMovingAndDisableMovementGenerators();
                    me->SetUInt32Value(UNIT_FIELD_BYTES_1, UNIT_STAND_STATE_DEAD);

                    // Time based on information from videos
                    me->DespawnOrUnsummon(7000);
                    break;
                case SPELL_RETREAT: // Retreat - run back
                    me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                    me->GetMotionMaster()->MoveSplinePoint(faction ? RetreatPosAlliance : RetreatPosHorde, 0.0f, false);
                    me->DespawnOrUnsummon(me->GetSplineDuration() + 1000);
                    break;
                case SPELL_GO_TO_NEW_TARGET:
                    AttackKeg();
                    break;
            }
        }

        void UpdateAI(uint32 diff)
        {
            if (TalkTimer <= diff)
            {
                me->AI()->Talk(SAY_RANDOM);
                TalkTimer = (urand(44000, 120000));
            }
            else
                TalkTimer -= diff;
        }

    private:
        bool faction;
        uint32 currentKeg;
        uint32 TalkTimer;
    };

    CreatureAI *GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_brewfest_reveler : public CreatureScript
{
public:
    npc_brewfest_reveler() : CreatureScript("npc_brewfest_reveler") { }

    struct npc_brewfest_revelerAI : public ScriptedAI
    {
        npc_brewfest_revelerAI(Creature* creature) : ScriptedAI(creature) { }

        void InitializeAI() override
        {
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REVELER_RANDOM_EMOTE), me->m_Events.CalculateTime(1000));
        }

        void ReceiveEmote(Player* player, uint32 emote) override
        {
            switch (emote)
            {
                case TEXT_EMOTE_DANCE:
                    me->CastSpell(player, SPELL_BREWFEST_TOAST);
                    break;
                case TEXT_EMOTE_WAVE:
                    me->CastSpell(player, SPELL_CREATE_SAMPLER);
                    break;
            }
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_REVELER_RUN:
                {
                    Position pos = me->GetNearPosition(60.0f, frand(0.0f, 6.28f));
                    me->GetMotionMaster()->MoveSplinePoint(pos, 0.0f, false);
                    me->DespawnOrUnsummon(me->GetSplineDuration());
                    me->m_Events.AddEvent(new DelayEventTalkTo(me, 0, me->GetGUID(), false), me->m_Events.CalculateTime(urand(1000, 5000)));
                    break;
                }
                case ACTION_REVELER_RANDOM_EMOTE:
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, RAND(EMOTE_ONESHOT_EAT_NO_SHEATHE, EMOTE_ONESHOT_TALK, EMOTE_ONESHOT_CHEER));
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REVELER_RANDOM_EMOTE), me->m_Events.CalculateTime(urand(10000, 20000)));
                    break;
            }
        }
    };
 
    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_brewfest_revelerAI(creature);
    }
};

enum
{
    EVENT_MOLE_MACHINE_EMERGE   = 1,
    EVENT_MOLE_MACHINE_GO,
    EVENT_MOLE_MACHINE_DESPAWN
};

class go_brewfest_mole_machine : public GameObjectScript
{
public:
    go_brewfest_mole_machine() : GameObjectScript("go_brewfest_mole_machine") { }

    struct go_script_impl : public GameObjectAI
    {
        go_script_impl(GameObject* gameObject) : GameObjectAI(gameObject) { }

        void InitializeAI() override
        {
            events.ScheduleEvent(EVENT_MOLE_MACHINE_EMERGE, 2000);
            events.ScheduleEvent(EVENT_MOLE_MACHINE_GO, 7000);
            events.ScheduleEvent(EVENT_MOLE_MACHINE_DESPAWN, 8000);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_MOLE_MACHINE_EMERGE:
                        go->SetGoState(GO_STATE_ACTIVE);
                        break;
                    case EVENT_MOLE_MACHINE_GO:
                        go->SetGoState(GO_STATE_READY);
                        break;
                    case EVENT_MOLE_MACHINE_DESPAWN:
                        go->Delete();
                        break;
                }
            }
        }

    private:
        EventMap events;
    };

private:
    GameObjectAI* GetAI(GameObject* go) const override
    {
        return new go_script_impl(go);
    }
};

class go_brewfest_super_brew_stein : public GameObjectScript
{
public:
    go_brewfest_super_brew_stein() : GameObjectScript("go_brewfest_super_brew_stein") { }

    struct go_script_impl : public GameObjectAI
    {
        go_script_impl(GameObject* gameObject) : GameObjectAI(gameObject), removed(false) { }
        
        void UpdateAI(uint32 diff) override
        {
            if (!removed)
            {
                if (Unit* owner = go->GetOwner())
                {
                    owner->RemoveGameObject(go, false);
                    go->SetOwnerGUID(ObjectGuid::Empty);
                }
                removed = true;
            }
        }

    private:
        bool removed;
    };

private:
    GameObjectAI* GetAI(GameObject* go) const override
    {
        return new go_script_impl(go);
    }
};

enum TrainingDummy
{
    NPC_ADVANCED_TARGET_DUMMY                  = 2674,
    NPC_TARGET_DUMMY                           = 2673
};

class npc_training_dummy : public CreatureScript
{
public:
    npc_training_dummy() : CreatureScript("npc_training_dummy") { }

    struct npc_training_dummyAI : ScriptedAI
    {
        npc_training_dummyAI(Creature* creature) : ScriptedAI(creature)
        {
            SetCombatMovement(false);
            entry = creature->GetEntry();
        }

        uint32 entry;
        uint32 resetTimer;
        uint32 despawnTimer;

        void Reset() override
        {
            me->SetControlled(true, UNIT_STATE_STUNNED);//disable rotate
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);//imune to knock aways like blast wave
            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_GRIP, true);
            resetTimer = 5000;
            despawnTimer = 15000;
        }

        void EnterEvadeMode() override
        {
            if (!_EnterEvadeMode())
                return;

            Reset();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            resetTimer = 5000;
        }

        void SpellHit(Unit* caster, const SpellInfo * spell)
        {
            if (spell->Id == 348 || spell->Id == 56641 || spell->Id == 2098 ||  spell->Id == 20271 ||
                spell->Id == 5143 || spell->Id == 73899 || spell->Id == 100)
                if (Player * pCaster = caster->ToPlayer())
                    pCaster->KilledMonsterCredit(44175);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (!me->HasUnitState(UNIT_STATE_STUNNED))
                me->SetControlled(true, UNIT_STATE_STUNNED);//disable rotate

            if (entry != NPC_ADVANCED_TARGET_DUMMY && entry != NPC_TARGET_DUMMY)
                return;
            else
            {
                if (despawnTimer <= diff)
                    me->DespawnOrUnsummon();
                else
                    despawnTimer -= diff;
            }
        }

        void MoveInLineOfSight(Unit* /*who*/) override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_training_dummyAI(creature);
    }
};

/*######
# npc_wormhole
######*/

#define GOSSIP_ENGINEERING1   "Borean Tundra"
#define GOSSIP_ENGINEERING2   "Howling Fjord"
#define GOSSIP_ENGINEERING3   "Sholazar Basin"
#define GOSSIP_ENGINEERING4   "Icecrown"
#define GOSSIP_ENGINEERING5   "Storm Peaks"
#define GOSSIP_ENGINEERING6   "Underground..."

enum WormholeSpells
{
    SPELL_BOREAN_TUNDRA         = 67834,
    SPELL_SHOLAZAR_BASIN        = 67835,
    SPELL_ICECROWN              = 67836,
    SPELL_STORM_PEAKS           = 67837,
    SPELL_HOWLING_FJORD         = 67838,
    SPELL_UNDERGROUND           = 68081,

    TEXT_WORMHOLE               = 907,

    DATA_SHOW_UNDERGROUND       = 1,
};

class npc_wormhole : public CreatureScript
{
    public:
        npc_wormhole() : CreatureScript("npc_wormhole") { }

        struct npc_wormholeAI : public PassiveAI
        {
            npc_wormholeAI(Creature* creature) : PassiveAI(creature) { }

            void InitializeAI() override
            {
                _showUnderground = urand(0, 100) == 0; // Guessed value, it is really rare though
            }

            uint32 GetData(uint32 type) const override
            {
                return (type == DATA_SHOW_UNDERGROUND && _showUnderground) ? 1 : 0;
            }

        private:
            bool _showUnderground;
        };

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            if (creature->IsSummon())
            {
                if (player == creature->ToTempSummon()->GetSummoner())
                {
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ENGINEERING1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ENGINEERING2, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ENGINEERING3, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 3);
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ENGINEERING4, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 4);
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ENGINEERING5, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 5);

                    if (creature->AI()->GetData(DATA_SHOW_UNDERGROUND))
                        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ENGINEERING6, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 6);

                    player->PlayerTalkClass->SendGossipMenu(TEXT_WORMHOLE, creature->GetGUID());
                }
            }

            return true;
        }

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
        {
            player->PlayerTalkClass->ClearMenus();

            switch (action)
            {
                case GOSSIP_ACTION_INFO_DEF + 1: // Borean Tundra
                    player->CLOSE_GOSSIP_MENU();
                    creature->CastSpell(player, SPELL_BOREAN_TUNDRA, false);
                    break;
                case GOSSIP_ACTION_INFO_DEF + 2: // Howling Fjord
                    player->CLOSE_GOSSIP_MENU();
                    creature->CastSpell(player, SPELL_HOWLING_FJORD, false);
                    break;
                case GOSSIP_ACTION_INFO_DEF + 3: // Sholazar Basin
                    player->CLOSE_GOSSIP_MENU();
                    creature->CastSpell(player, SPELL_SHOLAZAR_BASIN, false);
                    break;
                case GOSSIP_ACTION_INFO_DEF + 4: // Icecrown
                    player->CLOSE_GOSSIP_MENU();
                    creature->CastSpell(player, SPELL_ICECROWN, false);
                    break;
                case GOSSIP_ACTION_INFO_DEF + 5: // Storm peaks
                    player->CLOSE_GOSSIP_MENU();
                    creature->CastSpell(player, SPELL_STORM_PEAKS, false);
                    break;
                case GOSSIP_ACTION_INFO_DEF + 6: // Underground
                    player->CLOSE_GOSSIP_MENU();
                    creature->CastSpell(player, SPELL_UNDERGROUND, false);
                    break;
            }

            return true;
        }

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_wormholeAI(creature);
        }
};

/*######
## npc_pet_trainer
######*/

enum PetTrainer
{
    TEXT_ISHUNTER               = 5838,
    TEXT_NOTHUNTER              = 5839,
    TEXT_PETINFO                = 13474,
    TEXT_CONFIRM                = 7722
};

#define GOSSIP_PET1             "How do I train my pet?"
#define GOSSIP_PET2             "I wish to untrain my pet."
#define GOSSIP_PET_CONFIRM      "Yes, please do."

class npc_pet_trainer : public CreatureScript
{
public:
    npc_pet_trainer() : CreatureScript("npc_pet_trainer") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (player->getClass() == CLASS_HUNTER)
        {
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_PET1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
            if (player->GetPet() && player->GetPet()->getPetType() == HUNTER_PET)
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_PET2, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);

            player->PlayerTalkClass->SendGossipMenu(TEXT_ISHUNTER, creature->GetGUID());
            return true;
        }
        player->PlayerTalkClass->SendGossipMenu(TEXT_NOTHUNTER, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF + 1:
                player->PlayerTalkClass->SendGossipMenu(TEXT_PETINFO, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF + 2:
                {
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_PET_CONFIRM, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 3);
                    player->PlayerTalkClass->SendGossipMenu(TEXT_CONFIRM, creature->GetGUID());
                }
                break;
            case GOSSIP_ACTION_INFO_DEF + 3:
                {
                    player->ResetPetTalents();
                    player->CLOSE_GOSSIP_MENU();
                }
                break;
        }
        return true;
    }
};

/*######
## npc_locksmith
######*/

enum LockSmith
{
    QUEST_HOW_TO_BRAKE_IN_TO_THE_ARCATRAZ = 10704,
    QUEST_DARK_IRON_LEGACY                = 3802,
    QUEST_THE_KEY_TO_SCHOLOMANCE_A        = 5505,
    QUEST_THE_KEY_TO_SCHOLOMANCE_H        = 5511,
    QUEST_HOTTER_THAN_HELL_A              = 10758,
    QUEST_HOTTER_THAN_HELL_H              = 10764,
    QUEST_RETURN_TO_KHAGDAR               = 9837,
    QUEST_CONTAINMENT                     = 13159,
    QUEST_ETERNAL_VIGILANCE               = 11011,
    QUEST_KEY_TO_THE_FOCUSING_IRIS        = 13372,
    QUEST_HC_KEY_TO_THE_FOCUSING_IRIS     = 13375,

    ITEM_ARCATRAZ_KEY                     = 31084,
    ITEM_SHADOWFORGE_KEY                  = 11000,
    ITEM_SKELETON_KEY                     = 13704,
    ITEM_SHATTERED_HALLS_KEY              = 28395,
    ITEM_THE_MASTERS_KEY                  = 24490,
    ITEM_VIOLET_HOLD_KEY                  = 42482,
    ITEM_ESSENCE_INFUSED_MOONSTONE        = 32449,
    ITEM_KEY_TO_THE_FOCUSING_IRIS         = 44582,
    ITEM_HC_KEY_TO_THE_FOCUSING_IRIS      = 44581,

    SPELL_ARCATRAZ_KEY                    = 54881,
    SPELL_SHADOWFORGE_KEY                 = 54882,
    SPELL_SKELETON_KEY                    = 54883,
    SPELL_SHATTERED_HALLS_KEY             = 54884,
    SPELL_THE_MASTERS_KEY                 = 54885,
    SPELL_VIOLET_HOLD_KEY                 = 67253,
    SPELL_ESSENCE_INFUSED_MOONSTONE       = 40173,
};

#define GOSSIP_LOST_ARCATRAZ_KEY                "I've lost my key to the Arcatraz."
#define GOSSIP_LOST_SHADOWFORGE_KEY             "I've lost my key to the Blackrock Depths."
#define GOSSIP_LOST_SKELETON_KEY                "I've lost my key to the Scholomance."
#define GOSSIP_LOST_SHATTERED_HALLS_KEY         "I've lost my key to the Shattered Halls."
#define GOSSIP_LOST_THE_MASTERS_KEY             "I've lost my key to the Karazhan."
#define GOSSIP_LOST_VIOLET_HOLD_KEY             "I've lost my key to the Violet Hold."
#define GOSSIP_LOST_ESSENCE_INFUSED_MOONSTONE   "I've lost my Essence-Infused Moonstone."
#define GOSSIP_LOST_KEY_TO_THE_FOCUSING_IRIS    "I've lost my Key to the Focusing Iris."
#define GOSSIP_LOST_HC_KEY_TO_THE_FOCUSING_IRIS "I've lost my Heroic Key to the Focusing Iris."

class npc_locksmith : public CreatureScript
{
public:
    npc_locksmith() : CreatureScript("npc_locksmith") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        // Arcatraz Key
        if (player->GetQuestRewardStatus(QUEST_HOW_TO_BRAKE_IN_TO_THE_ARCATRAZ) && !player->HasItemCount(ITEM_ARCATRAZ_KEY, 1, true))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_LOST_ARCATRAZ_KEY, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        // Shadowforge Key
        if (player->GetQuestRewardStatus(QUEST_DARK_IRON_LEGACY) && !player->HasItemCount(ITEM_SHADOWFORGE_KEY, 1, true))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_LOST_SHADOWFORGE_KEY, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);

        // Skeleton Key
        if ((player->GetQuestRewardStatus(QUEST_THE_KEY_TO_SCHOLOMANCE_A) || player->GetQuestRewardStatus(QUEST_THE_KEY_TO_SCHOLOMANCE_H)) &&
            !player->HasItemCount(ITEM_SKELETON_KEY, 1, true))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_LOST_SKELETON_KEY, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 3);

        // Shatered Halls Key
        if ((player->GetQuestRewardStatus(QUEST_HOTTER_THAN_HELL_A) || player->GetQuestRewardStatus(QUEST_HOTTER_THAN_HELL_H)) &&
            !player->HasItemCount(ITEM_SHATTERED_HALLS_KEY, 1, true))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_LOST_SHATTERED_HALLS_KEY, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 4);

        // Master's Key
        if (player->GetQuestRewardStatus(QUEST_RETURN_TO_KHAGDAR) && !player->HasItemCount(ITEM_THE_MASTERS_KEY, 1, true))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_LOST_THE_MASTERS_KEY, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 5);

        // Violet Hold Key
        if (player->GetQuestRewardStatus(QUEST_CONTAINMENT) && !player->HasItemCount(ITEM_VIOLET_HOLD_KEY, 1, true))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_LOST_VIOLET_HOLD_KEY, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 6);

        // Essence-Infused Moonstone
        if (player->GetQuestRewardStatus(QUEST_ETERNAL_VIGILANCE) && !player->HasItemCount(ITEM_ESSENCE_INFUSED_MOONSTONE, 1, true))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_LOST_ESSENCE_INFUSED_MOONSTONE, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 7);

        // Key to the Focusing Iris
        if (player->GetQuestRewardStatus(QUEST_KEY_TO_THE_FOCUSING_IRIS) && !player->HasItemCount(ITEM_KEY_TO_THE_FOCUSING_IRIS, 1, true))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_LOST_KEY_TO_THE_FOCUSING_IRIS, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 8);

        // Heroic Key to the Focusing Iris
        if (player->GetQuestRewardStatus(QUEST_HC_KEY_TO_THE_FOCUSING_IRIS) && !player->HasItemCount(ITEM_HC_KEY_TO_THE_FOCUSING_IRIS, 1, true))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_LOST_HC_KEY_TO_THE_FOCUSING_IRIS, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 9);

        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());

        return true;
    }

    bool OnGossipSelect(Player* player, Creature* /*creature*/, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF + 1:
                player->CLOSE_GOSSIP_MENU();
                player->CastSpell(player, SPELL_ARCATRAZ_KEY, false);
                break;
            case GOSSIP_ACTION_INFO_DEF + 2:
                player->CLOSE_GOSSIP_MENU();
                player->CastSpell(player, SPELL_SHADOWFORGE_KEY, false);
                break;
            case GOSSIP_ACTION_INFO_DEF + 3:
                player->CLOSE_GOSSIP_MENU();
                player->CastSpell(player, SPELL_SKELETON_KEY, false);
                break;
            case GOSSIP_ACTION_INFO_DEF + 4:
                player->CLOSE_GOSSIP_MENU();
                player->CastSpell(player, SPELL_SHATTERED_HALLS_KEY, false);
                break;
            case GOSSIP_ACTION_INFO_DEF + 5:
                player->CLOSE_GOSSIP_MENU();
                player->CastSpell(player, SPELL_THE_MASTERS_KEY, false);
                break;
            case GOSSIP_ACTION_INFO_DEF + 6:
                player->CLOSE_GOSSIP_MENU();
                player->CastSpell(player, SPELL_VIOLET_HOLD_KEY, false);
                break;
            case GOSSIP_ACTION_INFO_DEF + 7:
                player->CLOSE_GOSSIP_MENU();
                player->CastSpell(player, SPELL_ESSENCE_INFUSED_MOONSTONE, false);
                break;
            case GOSSIP_ACTION_INFO_DEF + 8:
                player->CLOSE_GOSSIP_MENU();
                player->AddItem(ITEM_KEY_TO_THE_FOCUSING_IRIS, 1);
                break;
            case GOSSIP_ACTION_INFO_DEF + 9:
                player->CLOSE_GOSSIP_MENU();
                player->AddItem(ITEM_HC_KEY_TO_THE_FOCUSING_IRIS, 1);
                break;
        }
        return true;
    }
};

/*######
## npc_experience
######*/

#define EXP_COST                100000 //10 00 00 copper (10golds)
#define GOSSIP_TEXT_EXP         14736
#define GOSSIP_XP_OFF           "I no longer wish to gain experience."
#define GOSSIP_XP_ON            "I wish to start gaining experience again."

class npc_experience : public CreatureScript
{
public:
    npc_experience() : CreatureScript("npc_experience") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_XP_OFF, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_XP_ON, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
        player->PlayerTalkClass->SendGossipMenu(GOSSIP_TEXT_EXP, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* /*creature*/, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        bool noXPGain = player->HasFlag(PLAYER_FLAGS, PLAYER_FLAGS_NO_XP_GAIN);
        bool doSwitch = false;

        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF + 1://xp off
                {
                    if (!noXPGain)//does gain xp
                        doSwitch = true;//switch to don't gain xp
                }
                break;
            case GOSSIP_ACTION_INFO_DEF + 2://xp on
                {
                    if (noXPGain)//doesn't gain xp
                        doSwitch = true;//switch to gain xp
                }
                break;
        }
        if (doSwitch)
        {
            if (!player->HasEnoughMoney(uint64(EXP_COST)))
                player->SendBuyError(BUY_ERR_NOT_ENOUGHT_MONEY, 0, 0, 0);
            else if (noXPGain)
            {
                player->ModifyMoney(-int64(EXP_COST));
                player->RemoveFlag(PLAYER_FLAGS, PLAYER_FLAGS_NO_XP_GAIN);
            }
            else if (!noXPGain)
            {
                player->ModifyMoney(-EXP_COST);
                player->SetFlag(PLAYER_FLAGS, PLAYER_FLAGS_NO_XP_GAIN);
            }
        }
        player->PlayerTalkClass->SendCloseGossip();
        return true;
    }
};

enum Fireworks
{
    NPC_OMEN                = 15467,
    NPC_MINION_OF_OMEN      = 15466,
    NPC_FIREWORK_BLUE       = 15879,
    NPC_FIREWORK_GREEN      = 15880,
    NPC_FIREWORK_PURPLE     = 15881,
    NPC_FIREWORK_RED        = 15882,
    NPC_FIREWORK_YELLOW     = 15883,
    NPC_FIREWORK_WHITE      = 15884,
    NPC_FIREWORK_BIG_BLUE   = 15885,
    NPC_FIREWORK_BIG_GREEN  = 15886,
    NPC_FIREWORK_BIG_PURPLE = 15887,
    NPC_FIREWORK_BIG_RED    = 15888,
    NPC_FIREWORK_BIG_YELLOW = 15889,
    NPC_FIREWORK_BIG_WHITE  = 15890,

    NPC_CLUSTER_BLUE        = 15872,
    NPC_CLUSTER_RED         = 15873,
    NPC_CLUSTER_GREEN       = 15874,
    NPC_CLUSTER_PURPLE      = 15875,
    NPC_CLUSTER_WHITE       = 15876,
    NPC_CLUSTER_YELLOW      = 15877,
    NPC_CLUSTER_BIG_BLUE    = 15911,
    NPC_CLUSTER_BIG_GREEN   = 15912,
    NPC_CLUSTER_BIG_PURPLE  = 15913,
    NPC_CLUSTER_BIG_RED     = 15914,
    NPC_CLUSTER_BIG_WHITE   = 15915,
    NPC_CLUSTER_BIG_YELLOW  = 15916,
    NPC_CLUSTER_ELUNE       = 15918,

    GO_FIREWORK_LAUNCHER_1  = 180771,
    GO_FIREWORK_LAUNCHER_2  = 180868,
    GO_FIREWORK_LAUNCHER_3  = 180850,
    GO_CLUSTER_LAUNCHER_1   = 180772,
    GO_CLUSTER_LAUNCHER_2   = 180859,
    GO_CLUSTER_LAUNCHER_3   = 180869,
    GO_CLUSTER_LAUNCHER_4   = 180874,

    SPELL_ROCKET_BLUE       = 26344,
    SPELL_ROCKET_GREEN      = 26345,
    SPELL_ROCKET_PURPLE     = 26346,
    SPELL_ROCKET_RED        = 26347,
    SPELL_ROCKET_WHITE      = 26348,
    SPELL_ROCKET_YELLOW     = 26349,
    SPELL_ROCKET_BIG_BLUE   = 26351,
    SPELL_ROCKET_BIG_GREEN  = 26352,
    SPELL_ROCKET_BIG_PURPLE = 26353,
    SPELL_ROCKET_BIG_RED    = 26354,
    SPELL_ROCKET_BIG_WHITE  = 26355,
    SPELL_ROCKET_BIG_YELLOW = 26356,
    SPELL_LUNAR_FORTUNE     = 26522,

    ANIM_GO_LAUNCH_FIREWORK = 3,
    ZONE_MOONGLADE          = 493,
};

Position omenSummonPos = {7558.993f, -2839.999f, 450.0214f, 4.46f};

class npc_firework : public CreatureScript
{
public:
    npc_firework() : CreatureScript("npc_firework") { }

    struct npc_fireworkAI : public ScriptedAI
    {
        npc_fireworkAI(Creature* creature) : ScriptedAI(creature) { }

        bool isCluster()
        {
            switch (me->GetEntry())
            {
                case NPC_FIREWORK_BLUE:
                case NPC_FIREWORK_GREEN:
                case NPC_FIREWORK_PURPLE:
                case NPC_FIREWORK_RED:
                case NPC_FIREWORK_YELLOW:
                case NPC_FIREWORK_WHITE:
                case NPC_FIREWORK_BIG_BLUE:
                case NPC_FIREWORK_BIG_GREEN:
                case NPC_FIREWORK_BIG_PURPLE:
                case NPC_FIREWORK_BIG_RED:
                case NPC_FIREWORK_BIG_YELLOW:
                case NPC_FIREWORK_BIG_WHITE:
                    return false;
                case NPC_CLUSTER_BLUE:
                case NPC_CLUSTER_GREEN:
                case NPC_CLUSTER_PURPLE:
                case NPC_CLUSTER_RED:
                case NPC_CLUSTER_YELLOW:
                case NPC_CLUSTER_WHITE:
                case NPC_CLUSTER_BIG_BLUE:
                case NPC_CLUSTER_BIG_GREEN:
                case NPC_CLUSTER_BIG_PURPLE:
                case NPC_CLUSTER_BIG_RED:
                case NPC_CLUSTER_BIG_YELLOW:
                case NPC_CLUSTER_BIG_WHITE:
                case NPC_CLUSTER_ELUNE:
                default:
                    return true;
            }
        }

        GameObject* FindNearestLauncher()
        {
            GameObject* launcher = NULL;

            if (isCluster())
            {
                GameObject* launcher1 = GetClosestGameObjectWithEntry(me, GO_CLUSTER_LAUNCHER_1, 0.5f);
                GameObject* launcher2 = GetClosestGameObjectWithEntry(me, GO_CLUSTER_LAUNCHER_2, 0.5f);
                GameObject* launcher3 = GetClosestGameObjectWithEntry(me, GO_CLUSTER_LAUNCHER_3, 0.5f);
                GameObject* launcher4 = GetClosestGameObjectWithEntry(me, GO_CLUSTER_LAUNCHER_4, 0.5f);

                if (launcher1)
                    launcher = launcher1;
                else if (launcher2)
                    launcher = launcher2;
                else if (launcher3)
                    launcher = launcher3;
                else if (launcher4)
                    launcher = launcher4;
            }
            else
            {
                GameObject* launcher1 = GetClosestGameObjectWithEntry(me, GO_FIREWORK_LAUNCHER_1, 0.5f);
                GameObject* launcher2 = GetClosestGameObjectWithEntry(me, GO_FIREWORK_LAUNCHER_2, 0.5f);
                GameObject* launcher3 = GetClosestGameObjectWithEntry(me, GO_FIREWORK_LAUNCHER_3, 0.5f);

                if (launcher1)
                    launcher = launcher1;
                else if (launcher2)
                    launcher = launcher2;
                else if (launcher3)
                    launcher = launcher3;
            }

            return launcher;
        }

        uint32 GetFireworkSpell(uint32 entry)
        {
            switch (entry)
            {
                case NPC_FIREWORK_BLUE:
                    return SPELL_ROCKET_BLUE;
                case NPC_FIREWORK_GREEN:
                    return SPELL_ROCKET_GREEN;
                case NPC_FIREWORK_PURPLE:
                    return SPELL_ROCKET_PURPLE;
                case NPC_FIREWORK_RED:
                    return SPELL_ROCKET_RED;
                case NPC_FIREWORK_YELLOW:
                    return SPELL_ROCKET_YELLOW;
                case NPC_FIREWORK_WHITE:
                    return SPELL_ROCKET_WHITE;
                case NPC_FIREWORK_BIG_BLUE:
                    return SPELL_ROCKET_BIG_BLUE;
                case NPC_FIREWORK_BIG_GREEN:
                    return SPELL_ROCKET_BIG_GREEN;
                case NPC_FIREWORK_BIG_PURPLE:
                    return SPELL_ROCKET_BIG_PURPLE;
                case NPC_FIREWORK_BIG_RED:
                    return SPELL_ROCKET_BIG_RED;
                case NPC_FIREWORK_BIG_YELLOW:
                    return SPELL_ROCKET_BIG_YELLOW;
                case NPC_FIREWORK_BIG_WHITE:
                    return SPELL_ROCKET_BIG_WHITE;
                default:
                    return 0;
            }
        }

        uint32 GetFireworkGameObjectId()
        {
            uint32 spellId = 0;

            switch (me->GetEntry())
            {
                case NPC_CLUSTER_BLUE:
                    spellId = GetFireworkSpell(NPC_FIREWORK_BLUE);
                    break;
                case NPC_CLUSTER_GREEN:
                    spellId = GetFireworkSpell(NPC_FIREWORK_GREEN);
                    break;
                case NPC_CLUSTER_PURPLE:
                    spellId = GetFireworkSpell(NPC_FIREWORK_PURPLE);
                    break;
                case NPC_CLUSTER_RED:
                    spellId = GetFireworkSpell(NPC_FIREWORK_RED);
                    break;
                case NPC_CLUSTER_YELLOW:
                    spellId = GetFireworkSpell(NPC_FIREWORK_YELLOW);
                    break;
                case NPC_CLUSTER_WHITE:
                    spellId = GetFireworkSpell(NPC_FIREWORK_WHITE);
                    break;
                case NPC_CLUSTER_BIG_BLUE:
                    spellId = GetFireworkSpell(NPC_FIREWORK_BIG_BLUE);
                    break;
                case NPC_CLUSTER_BIG_GREEN:
                    spellId = GetFireworkSpell(NPC_FIREWORK_BIG_GREEN);
                    break;
                case NPC_CLUSTER_BIG_PURPLE:
                    spellId = GetFireworkSpell(NPC_FIREWORK_BIG_PURPLE);
                    break;
                case NPC_CLUSTER_BIG_RED:
                    spellId = GetFireworkSpell(NPC_FIREWORK_BIG_RED);
                    break;
                case NPC_CLUSTER_BIG_YELLOW:
                    spellId = GetFireworkSpell(NPC_FIREWORK_BIG_YELLOW);
                    break;
                case NPC_CLUSTER_BIG_WHITE:
                    spellId = GetFireworkSpell(NPC_FIREWORK_BIG_WHITE);
                    break;
                case NPC_CLUSTER_ELUNE:
                    spellId = GetFireworkSpell(urand(NPC_FIREWORK_BLUE, NPC_FIREWORK_WHITE));
                    break;
            }

            const SpellInfo* spellInfo = sSpellMgr->GetSpellInfo(spellId);

            if (spellInfo && spellInfo->Effects[0].Effect == SPELL_EFFECT_SUMMON_OBJECT_WILD)
                return spellInfo->Effects[0].MiscValue;

            return 0;
        }

        void Reset() override
        {
            if (GameObject* launcher = FindNearestLauncher())
            {
                launcher->SendCustomAnim(ANIM_GO_LAUNCH_FIREWORK);
                me->SetOrientation(launcher->GetOrientation() + M_PI/2);
            }
            else
                return;

            if (isCluster())
            {
                // Check if we are near Elune'ara lake south, if so try to summon Omen or a minion
                if (me->GetZoneId() == ZONE_MOONGLADE)
                {
                    if (!me->FindNearestCreature(NPC_OMEN, 100.0f, false) && me->GetDistance2d(omenSummonPos.GetPositionX(), omenSummonPos.GetPositionY()) <= 100.0f)
                    {
                        switch (urand(0, 9))
                        {
                            case 0:
                            case 1:
                            case 2:
                            case 3:
                                if (Creature* minion = me->SummonCreature(NPC_MINION_OF_OMEN, me->GetPositionX()+frand(-5.0f, 5.0f), me->GetPositionY()+frand(-5.0f, 5.0f), me->GetPositionZ(), 0.0f, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 20000))
                                    minion->AI()->AttackStart(me->SelectNearestPlayer(20.0f));
                                break;
                            case 9:
                                me->SummonCreature(NPC_OMEN, omenSummonPos);
                                break;
                        }
                    }
                }
                if (me->GetEntry() == NPC_CLUSTER_ELUNE)
                    DoCast(SPELL_LUNAR_FORTUNE);

                float displacement = 0.7f;
                for (uint8 i = 0; i < 4; i++)
                    me->SummonGameObject(GetFireworkGameObjectId(), me->GetPositionX() + (i%2 == 0 ? displacement : -displacement), me->GetPositionY() + (i > 1 ? displacement : -displacement), me->GetPositionZ() + 4.0f, me->GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f, 1);
            }
            else
                //me->CastSpell(me, GetFireworkSpell(me->GetEntry()), true);
                me->CastSpell(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), GetFireworkSpell(me->GetEntry()), true);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_fireworkAI(creature);
    }
};

/*#####
# npc_spring_rabbit
#####*/

enum rabbitSpells
{
    SPELL_SPRING_FLING          = 61875,
    SPELL_SPRING_RABBIT_JUMP    = 61724,
    SPELL_SPRING_RABBIT_WANDER  = 61726,
    SPELL_SUMMON_BABY_BUNNY     = 61727,
    SPELL_SPRING_RABBIT_IN_LOVE = 61728,
    NPC_SPRING_RABBIT           = 32791
};

class npc_spring_rabbit : public CreatureScript
{
public:
    npc_spring_rabbit() : CreatureScript("npc_spring_rabbit") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_spring_rabbitAI(creature);
    }

    struct npc_spring_rabbitAI : public ScriptedAI
    {
        npc_spring_rabbitAI(Creature* creature) : ScriptedAI(creature) { }

        bool inLove;
        uint32 jumpTimer;
        uint32 bunnyTimer;
        uint32 searchTimer;
        ObjectGuid rabbitGUID;

        void Reset() override
        {
            inLove = false;
            rabbitGUID.Clear();
            jumpTimer = urand(5000, 10000);
            bunnyTimer = urand(10000, 20000);
            searchTimer = urand(5000, 10000);
            if (Unit* owner = me->GetOwner())
                me->GetMotionMaster()->MoveFollow(owner, PET_FOLLOW_DIST, PET_FOLLOW_ANGLE);
        }

        void EnterCombat(Unit* /*who*/) override { }

        void DoAction(int32 /*param*/) override
        {
            inLove = true;
            if (Unit* owner = me->GetOwner())
                owner->CastSpell(owner, SPELL_SPRING_FLING, true);
        }

        void UpdateAI(uint32 diff) override
        {
            if (inLove)
            {
                if (jumpTimer <= diff)
                {
                    if (Unit* rabbit = Unit::GetUnit(*me, rabbitGUID))
                        DoCast(rabbit, SPELL_SPRING_RABBIT_JUMP);
                    jumpTimer = urand(5000, 10000);
                } else jumpTimer -= diff;

                if (bunnyTimer <= diff)
                {
                    DoCast(SPELL_SUMMON_BABY_BUNNY);
                    bunnyTimer = urand(20000, 40000);
                } else bunnyTimer -= diff;
            }
            else
            {
                if (searchTimer <= diff)
                {
                    if (Creature* rabbit = me->FindNearestCreature(NPC_SPRING_RABBIT, 10.0f))
                    {
                        if (rabbit == me || rabbit->HasAura(SPELL_SPRING_RABBIT_IN_LOVE))
                            return;

                        me->AddAura(SPELL_SPRING_RABBIT_IN_LOVE, me);
                        DoAction(1);
                        rabbit->AddAura(SPELL_SPRING_RABBIT_IN_LOVE, rabbit);
                        rabbit->AI()->DoAction(1);
                        rabbit->CastSpell(rabbit, SPELL_SPRING_RABBIT_JUMP, true);
                        rabbitGUID = rabbit->GetGUID();
                    }
                    searchTimer = urand(5000, 10000);
                } else searchTimer -= diff;
            }
        }
    };
};

/*######
## npc_generic_harpoon_cannon
######*/

class npc_generic_harpoon_cannon : public CreatureScript
{
public:
    npc_generic_harpoon_cannon() : CreatureScript("npc_generic_harpoon_cannon") { }

    struct npc_generic_harpoon_cannonAI : public ScriptedAI
    {
        npc_generic_harpoon_cannonAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            me->SetUnitMovementFlags(MOVEMENTFLAG_ROOT);
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_generic_harpoon_cannonAI(creature);
    }
};

class npc_ring_of_frost : public CreatureScript
{
public:
    npc_ring_of_frost() : CreatureScript("npc_ring_of_frost") { }

    struct npc_ring_of_frostAI : public ScriptedAI
    {
        npc_ring_of_frostAI(Creature* c) : ScriptedAI(c) { }

        void Reset() {}

        void InitializeAI()
        {
            ScriptedAI::InitializeAI();
            Unit* owner = me->GetOwner();
            if (!owner || owner->GetTypeId() != TYPEID_PLAYER)
                return;

            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_STUNNED);
        }

        void EnterEvadeMode() {}
        void UpdateAI(uint32 diff) {}
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_ring_of_frostAI(creature);
    }
};

/* Power Word Barrier */

class npc_power_word_barrier : public CreatureScript
{
public:
    npc_power_word_barrier() : CreatureScript("npc_power_word_barrier") { }

    struct npc_power_word_barrierAI : public ScriptedAI
    {
        npc_power_word_barrierAI(Creature* creature) : ScriptedAI(creature)
        {
            DoCast(me, 81781, false);
        }

        void InitializeAI()
        {
            ScriptedAI::InitializeAI();
            Unit* owner = me->GetOwner();
            if (!owner || owner->GetTypeId() != TYPEID_PLAYER)
                return;

            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        }

        void EnterEvadeMode() {}
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_power_word_barrierAI(creature);
    }
};

/* Hand of Gul'dan */

class npc_hand_of_guldan : public CreatureScript
{
    struct script_impl : public ScriptedAI
    {
        enum
        {
            HAND_OF_GULDAN_VISUAL = 85526,
            CURSE_OF_GULDAN       = 86000,

            AURA_OF_FOREBODING_TALENT_R1 = 89604,
            AURA_OF_FOREBODING_ROOT_R1   = 93974,
            AURA_OF_FOREBODING_STUN_R1   = 93975,
            AURA_OF_FOREBODING_ROOT_R2   = 93987,
            AURA_OF_FOREBODING_STUN_R2   = 93986,

            AURA_OF_FOREBODING_STUN_TIMER = 6000
        };

        uint32 m_stunSpellId;
        uint32 m_stunTimer;

        script_impl(Creature *creature)
            : ScriptedAI(creature)
            , m_stunTimer()
        {
            me->SetReactState(REACT_PASSIVE);
        }

        void IsSummonedBy(Unit *summoner)
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PVP_ATTACKABLE); // if not set spell 86000 doesn't work

            me->SetOwnerGUID(summoner->GetGUID());
            me->setFaction(summoner->getFaction());

            DoCast(me, HAND_OF_GULDAN_VISUAL, true);
            DoCast(me, CURSE_OF_GULDAN, true);

            Aura const * const aur = summoner->GetAuraOfRankedSpell(AURA_OF_FOREBODING_TALENT_R1);
            if (!aur)
                return;

            uint32 rootSpellId;

            if (aur->GetId() == AURA_OF_FOREBODING_TALENT_R1)
            {
                rootSpellId = AURA_OF_FOREBODING_ROOT_R1;
                m_stunSpellId = AURA_OF_FOREBODING_STUN_R1;
            }
            else
            {
                rootSpellId = AURA_OF_FOREBODING_ROOT_R2;
                m_stunSpellId = AURA_OF_FOREBODING_STUN_R2;
            }

            DoCast(me, rootSpellId, true);
            m_stunTimer = AURA_OF_FOREBODING_STUN_TIMER;
        }

        void UpdateAI(uint32 diff)
        {
            if (m_stunTimer == 0)
                return;

            if (m_stunTimer <= diff)
            {
                DoCast(me, m_stunSpellId, true);
                m_stunTimer = 0;
            }
            else
                m_stunTimer -= diff;
        }
    };

public:
    npc_hand_of_guldan()
        : CreatureScript("npc_hand_of_guldan")
    { }

    CreatureAI * GetAI(Creature *creature) const
    {
        return new script_impl(creature);
    }
};

class npc_shadowy_apparition : public CreatureScript
{
    struct script_impl : public ScriptedAI
    {
        enum
        {
            SHADOWY_APPARITION_SPAWN_EFFECT = 87213,
            SHADOWY_APPARITION_VISUAL       = 87427,
            SHADOWY_APPARITION_DAMAGE       = 87532,
            SHADOWY_APPARITION_DEATH_VISUAL = 87529,

            AI_PERIODIC_TIMER = 500
        };

        script_impl(Creature *creature)
            : ScriptedAI(creature)
            , m_damageSpell(sSpellMgr->GetSpellInfo(SHADOWY_APPARITION_DAMAGE))
            , m_timer()
        { }

        SpellInfo const *m_damageSpell;
        ObjectGuid m_targetGuid;
        uint32 m_timer;

        void Reset()
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            DoCast(me, SHADOWY_APPARITION_VISUAL, true);
        }

        void IsSummonedBy(Unit *summoner)
        {
            summoner->CastSpell(me, SHADOWY_APPARITION_SPAWN_EFFECT, true);
        }

        void AttackStart(Unit *target)
        {
            m_targetGuid = target->GetGUID();
            me->Attack(target, true);
            me->GetMotionMaster()->MoveChase(target);
        }

        void UpdateAI(uint32 diff)
        {
            if (m_targetGuid.IsEmpty())
                return;

            m_timer += diff;
            if (m_timer < AI_PERIODIC_TIMER)
                return;
            m_timer -= AI_PERIODIC_TIMER;

            Unit *victim = me->GetVictim();
            if (!victim)
            {
                // Unit::RemoveAllAttackers can cause loss of target
                if ((victim = ObjectAccessor::GetUnit(*me, m_targetGuid)))
                    AttackStart(victim); // try to reaquire victim
            }

            // still no target, target is dead or out of visility range
            if (!victim || !victim->IsAlive() || !victim->IsWithinDist2d(me, me->GetMap()->GetVisibilityRange()))
            { 
                m_targetGuid.Clear();
                AttackStop();
                me->ForcedDespawn();
                return;
            }

            // If victim is immuned to damage, we must wait till immunity is over
            if (!victim->IsInWorld()
                    || !victim->IsWithinMeleeRange(me)
                    || victim->IsImmunedToSpell(m_damageSpell)
                    || victim->IsImmunedToDamage(m_damageSpell))
            {
                return;
            }

            me->CastSpell(victim, SHADOWY_APPARITION_DAMAGE, true, NULL, NULL, me->GetCreatorGUID());
            me->CastSpell(me, SHADOWY_APPARITION_DEATH_VISUAL, true);

            // Item - Priest T13 Shadow 4P Bonus
            if (Player * const owner = me->GetCharmerOrOwnerPlayerOrPlayerItself())
                if (AuraEffect const * const eff = owner->GetAuraEffect(105844 , EFFECT_1))
                {
                    // Stack Shadow Orbs
                    for (int i = 0; i < eff->GetAmount(); ++i)
                        owner->CastSpell(owner, 77487 , true);
                }

            m_targetGuid.Clear();
            AttackStop();
            me->ForcedDespawn();
        }

        void MoveInLineOfSight(Unit *) { }
        void EnterEvadeMode() { }
    };

public:
    npc_shadowy_apparition()
        : CreatureScript("npc_shadowy_apparition")
    { }

    CreatureAI * GetAI(Creature *creature) const
    {
        return new script_impl(creature);
    }
};

class npc_dru_fungal_growth : public CreatureScript
{
    enum
    {
        SPELL_FUNGAL_GROWTH_VISUAL = 94339
    };

    struct ai_impl : public ScriptedAI
    {
        ai_impl(Creature *creature)
            : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        }

        void IsSummonedBy(Unit* /*summoner*/)
        {
            DoCast(me, SPELL_FUNGAL_GROWTH_VISUAL, true);
            me->CastSpell(*me, me->GetCreatureTemplate()->spells[0], true);
        }

        void UpdateAI(uint32) { }

        void EnterEvadeMode() { }
    };

public:
    npc_dru_fungal_growth()
        : CreatureScript("npc_dru_fungal_growth")
    { }

    CreatureAI * GetAI(Creature *creature) const
    {
        return new ai_impl(creature);
    }
};

class npc_dru_treant : public CreatureScript
{
    enum
    {
        SPELL_FUNGAL_GROWTH_R1        = 78788,
        SPELL_FUNGAL_GROWTH_SUMMON_R1 = 81289,
        SPELL_FUNGAL_GROWTH_SUMMON_R2 = 81283
    };

    struct ai_impl : public PetAI
    {
        ai_impl(Creature *creature)
            : PetAI(creature)
        { }

        void JustDied(Unit *u)
        {
            PetAI::JustDied(u);

            Unit *owner = me->GetOwner();
            if (!owner)
                return;

            if (Aura const * const aur = owner->GetAuraOfRankedSpell(SPELL_FUNGAL_GROWTH_R1))
            {
                uint32 fungalGrowthSpellId = (aur->GetId() == SPELL_FUNGAL_GROWTH_R1)
                        ? SPELL_FUNGAL_GROWTH_SUMMON_R1
                        : SPELL_FUNGAL_GROWTH_SUMMON_R2;
                owner->CastSpell(*me, fungalGrowthSpellId, true);
            }
        }
    };

public:
    npc_dru_treant()
        : CreatureScript("npc_dru_treant")
    { }

    CreatureAI * GetAI(Creature *creature) const
    {
        return new ai_impl(creature);
    }
};

class npc_dru_wild_mushroom : public CreatureScript
{
    enum
    {
        SPELL_MUSHROOM_CUSTOM       = 300000,
        SPELL_BIRTH_VISUAL          = 94081,
        SPELL_INVISIBLE             = 92661
    };

    struct npc_dru_wild_mushroomAI : public ScriptedAI
    {
        npc_dru_wild_mushroomAI(Creature* creature) : ScriptedAI(creature)
        {
            summonerGUID.Clear();
            me->SetReactState(REACT_PASSIVE);
            me->SetUInt32Value(OBJECT_FIELD_DATA, 116680);
            stealthTimer = 5000;
            stealthed = false;
        }

        void JustDied(Unit* /*killer*/)
        {
            RemoveAura();
        }

        void RemoveAura()
        {
            if(Unit* summoner = me->GetUnit(*me, summonerGUID))
                summoner->RemoveAurasByType(SPELL_AURA_DUMMY, me->GetGUID());
        }

        void IsSummonedBy(Unit* summoner)
        {
            summonerGUID = summoner->GetGUID();
            me->SetLevel(summoner->getLevel());
            me->SetMaxHealth(5);
            DoCast(me, SPELL_BIRTH_VISUAL, true);
        }

        void UpdateAI(uint32 diff)
        {
            if(stealthed)
                return;

            if(stealthTimer <= diff)
            {
                stealthed = true;
                DoCast(me, SPELL_INVISIBLE, true);
            }else stealthTimer -= diff;
        }

    private:
        ObjectGuid summonerGUID;
        uint32 stealthTimer;
        bool stealthed;
    };
public:
    npc_dru_wild_mushroom() : CreatureScript("npc_dru_wild_mushroom") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_dru_wild_mushroomAI(creature);
    }
};

class npc_pri_cauterizing_flame : public CreatureScript
{
    enum
    {
        SPELL_FLAME_VISUAL       = 102129,
        SPELL_FLAME_PERIODIC     = 99153
    };

    struct npc_pri_cauterizing_flameAI : public ScriptedAI
    {
        npc_pri_cauterizing_flameAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
        }

        void Reset()
        {
            DoCast(me, SPELL_FLAME_VISUAL, false);
            DoCast(me, SPELL_FLAME_PERIODIC, false);
        }

        void IsSummonedBy(Unit* summoner)
        {
            me->SetLevel(summoner->getLevel());
        }
    };
public:
    npc_pri_cauterizing_flame() : CreatureScript("npc_pri_cauterizing_flame") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_pri_cauterizing_flameAI(creature);
    }
};

class npc_dk_blood_parasite : public CreatureScript
{
    class npc_dk_blood_parasiteAI : public ScriptedAI
    {
        enum { BLOOD_GORGED_PASSIVE = 50453 };

    public:
        npc_dk_blood_parasiteAI(Creature* creature)
            : ScriptedAI(creature)
        { }

    private:
        void Reset()
        {
            DoCast(me, BLOOD_GORGED_PASSIVE, true);
        }
    };

public:
    npc_dk_blood_parasite()
        : CreatureScript("npc_dk_blood_parasite")
    { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_dk_blood_parasiteAI(creature);
    }
};

class npc_item_moonwell : public CreatureScript
{
    enum
    {
        SPELL_BLESSING_OF_MOONWELL = 100403
    };

    struct npc_item_moonwellAI : public ScriptedAI
    {
        npc_item_moonwellAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
        }

        void IsSummonedBy(Unit* summoner)
        {
            me->CastSpell(summoner, SPELL_BLESSING_OF_MOONWELL, true);
        }

        void EnterEvadeMode() { }
    };
public:
    npc_item_moonwell() : CreatureScript("npc_item_moonwell") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_item_moonwellAI(creature);
    }
};

class npc_item_tentacle_of_old_one : public CreatureScript
{
public:
    npc_item_tentacle_of_old_one() : CreatureScript("npc_item_tentacle_of_old_one") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new ai_impl(creature);
    }

    struct ai_impl : CasterAI
    {
        ai_impl(Creature* creature) : CasterAI(creature) { }

        void InitializeAI()
        {
            ASSERT(me->IsSummon());
            CasterAI::InitializeAI();
            me->SetObjectScale(2.f);
            me->SetReactState(REACT_DEFENSIVE);
            Reset();
        }

        void Reset() override
        {
            me->SetControlled(true, UNIT_STATE_ROOT);
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK_DEST, true);
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_PULL, true);
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_PULL_TOWARDS, true);
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_PULL_TOWARDS_DEST, true);
            me->SetMaxHealth(15000);
            me->SetFullHealth();
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim(false))
                return;

            Unit* owner = me->GetOwner();
            if (!owner)
                return;

            // Immune to damage target switch, demontrated here: https://www.youtube.com/watch?feature=player_detailpage&v=GzfE_IQiMIk#t=150
            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(52586);
            if (me->GetVictim()->IsImmunedToDamage(spellInfo))
            {
                Unit::AttackerSet const& attackers = owner->getAttackers();
                for (Unit::AttackerSet::const_iterator itr = attackers.begin(); itr != attackers.end(); itr++)
                {
                    if (me->GetDistance((*itr)) < 40.f && me->IsValidAttackTarget((*itr)) && me->GetVictim() != (*itr))
                        me->AI()->AttackStart((*itr));
                }
            }

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 spellId = events.ExecuteEvent())
            {
                DoCast(52586);
                int32 castTime = me->GetCurrentSpellCastTime(52586);
                events.ScheduleEvent(52586, castTime);
            }
        }
    };
};

class spell_tentacle_mindflay : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        void AfterCalculateAmount(AuraEffect const *aurEff, int32 &amount, bool &)
        {
            // 390 ilevel damage
            amount = 9881;

            Unit* caster = GetCaster();
            if (!caster)
                return;

            // 403 ilevel damage
            if (caster->GetEntry() == 57220)
                amount = 11155;
            // 416 ilevel damage
            else if (caster->GetEntry() == 58078)
                amount = 12591;

            Unit* owner = caster->GetOwner();
            if (!owner)
                return;

            // Dreadblade Mastery increases amount
            if (AuraEffect const * const mastery = owner->GetAuraEffect(77515, EFFECT_0))
                AddPct(amount, mastery->GetAmount());

            // Auras which increase all damage done
            std::list<AuraEffect*> const& mModDamagePercentDone = owner->GetAuraEffectsByType(SPELL_AURA_MOD_DAMAGE_PERCENT_DONE);
            for (std::list<AuraEffect*>::const_iterator i = mModDamagePercentDone.begin(); i != mModDamagePercentDone.end(); ++i)
            {
                if ((*i)->GetMiscValue() == 127 && (*i)->GetSpellInfo()->EquippedItemClass == -1) // Only all damage increasing aura
                    AddPct(amount, (*i)->GetAmount());
            }
        }

        void Register()
        {
            DoAfterEffectCalcAmount += AuraEffectCalcAmountFn(script_impl::AfterCalculateAmount, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
        }
    };

public:
    spell_tentacle_mindflay()
        : SpellScriptLoader("spell_tentacle_mindflay")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

class npc_guild_page : public CreatureScript
{
    struct npc_ai : public ScriptedAI
    {
        npc_ai(Creature* creature) : ScriptedAI(creature) { }

        void IsSummonedBy(Unit* summoner)
        {
            // This is required for proper guild banner display (Should be generic for pets?)
            if (const Player * player = summoner->ToPlayer())
                if (uint32 guildId = player->GetGuildId())
                {
                    me->SetUInt64Value(OBJECT_FIELD_DATA, ObjectGuid(HighGuid::Guild, guildId));
                    me->SetUInt16Value(OBJECT_FIELD_TYPE, 1, 1);
                }
        }
    };

public:
    npc_guild_page() : CreatureScript("npc_guild_page") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_ai(creature);
    }
};

struct SquireData
{
    uint32 optionId;
    uint8 iconId;
    std::string optionText;
    uint32 spellId;
    uint32 auraNot;
};

static const SquireData dataGeneric[3] =
{
    { GOSSIP_OPTION_BANKER, GOSSIP_ICON_MONEY_BAG, "Visit a bank.", 0, 0 },
    { GOSSIP_OPTION_VENDOR, GOSSIP_ICON_VENDOR, "Visit a trader.", 67377, 0 },
    { GOSSIP_OPTION_POSTMAN, GOSSIP_ICON_CHAT, "Visit a mailbox.", 67376, 0 }
};

static const SquireData dataAlliance[8] =
{
    { GOSSIP_OPTION_BANKER, GOSSIP_ICON_MONEY_BAG, "Visit a bank.", 67368, 0 },
    { GOSSIP_OPTION_VENDOR, GOSSIP_ICON_VENDOR, "Visit a trader.", 68851, 0 },
    { GOSSIP_OPTION_POSTMAN, GOSSIP_ICON_CHAT, "Visit a mailbox.", 68850, 0 },
    { GOSSIP_ACTION_INFO_DEF + 3, GOSSIP_ICON_CHAT, "Stormwind Champion's Pennant", 62594, 0 },
    { GOSSIP_ACTION_INFO_DEF + 4, GOSSIP_ICON_CHAT, "Ironforge Champion's Pennant", 63427, 0 },
    { GOSSIP_ACTION_INFO_DEF + 5, GOSSIP_ICON_CHAT, "Gnomeregan Champion's Pennant", 63396, 0 },
    { GOSSIP_ACTION_INFO_DEF + 6, GOSSIP_ICON_CHAT, "Exodar Champion's Pennant", 63423, 0 },
    { GOSSIP_ACTION_INFO_DEF + 7, GOSSIP_ICON_CHAT, "Darnassus Champion's Pennant", 63406, 0 }
};

static const SquireData dataHorde[8] =
{
    { GOSSIP_OPTION_BANKER, GOSSIP_ICON_MONEY_BAG, "Visit a bank.", 68849, 0 },
    { GOSSIP_OPTION_VENDOR, GOSSIP_ICON_VENDOR, "Visit a trader.", 67377, 0 },
    { GOSSIP_OPTION_POSTMAN, GOSSIP_ICON_CHAT, "Visit a mailbox.", 67376, 0 },
    { GOSSIP_ACTION_INFO_DEF + 3, GOSSIP_ICON_CHAT, "Orgrimmar Champion's Pennant", 63433, 0 },
    { GOSSIP_ACTION_INFO_DEF + 4, GOSSIP_ICON_CHAT, "Sen'jin Champion's Pennant", 63399, 0 },
    { GOSSIP_ACTION_INFO_DEF + 5, GOSSIP_ICON_CHAT, "Silvermoon Champion's Pennant", 63403, 0 },
    { GOSSIP_ACTION_INFO_DEF + 6, GOSSIP_ICON_CHAT, "Thunder Bluff Champion's Pennant", 63436, 0 },
    { GOSSIP_ACTION_INFO_DEF + 7, GOSSIP_ICON_CHAT, "Undercity Champion's Pennant", 63430, 0 }
};

class npc_argent_squire : public CreatureScript
{
    enum
    {
        SPELL_TIRED_ALLIANCE = 67401,
        SPELL_TIRED_HORDE = 68852,
        SPELL_MOUNTING_CHECK = 67039,
        SPELL_TIRED_PLAYER = 67334,
        NPC_SQUIRE = 33238,
        NPC_GRUNTLING = 33239,
        ACH_GIDDY_UP = 3736,
    };

    bool OnGossipHello(Player* player, Creature* creature)
    {
        bool alliance = (creature->GetEntry() == NPC_SQUIRE);
        const SquireData * data = alliance ? dataAlliance : dataHorde;

        bool hasCdAura = false;

        if (!player->HasAchieved(ACH_GIDDY_UP)
            || creature->HasAura(alliance ? SPELL_TIRED_ALLIANCE : SPELL_TIRED_HORDE))
            hasCdAura = true;
        else
        {
            for (int i = 0; i < 3; ++i)
                if (creature->HasAura(data[i].spellId))
                {
                    player->ADD_GOSSIP_ITEM(data[i].iconId, data[i].optionText, GOSSIP_SENDER_MAIN, data[i].optionId);
                    hasCdAura = true;
                    break;
                }
        }

        int i = hasCdAura ? 3 : 0;

        for (; i < 8; ++i)
        {
            if (i >= 3)
                if (creature->HasAura(data[i].spellId))
                    continue;

            player->ADD_GOSSIP_ITEM(data[i].iconId, data[i].optionText, GOSSIP_SENDER_MAIN, data[i].optionId);
        }

        player->SEND_GOSSIP_MENU(TEXT_ID_DEFAULT, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*uiSender*/, uint32 action)
    {
        const SquireData * data = (creature->GetEntry() == NPC_SQUIRE) ? dataAlliance : dataHorde;
        ObjectGuid guid = creature->GetGUID();

        player->PlayerTalkClass->ClearMenus();
        if (action < GOSSIP_ACTION_INFO_DEF)
        {
            int idx = 0;
            switch (action)
            {
                case GOSSIP_OPTION_BANKER:
                    player->GetSession()->SendShowBank(guid);
                    break;
                case GOSSIP_OPTION_VENDOR:
                    idx = 1;
                    player->GetSession()->SendListInventory(guid);
                    break;
                case GOSSIP_OPTION_POSTMAN:
                    idx = 2;
                    player->CLOSE_GOSSIP_MENU();
                    player->GetSession()->SendShowMail(guid);
                    player->GetSession()->SendMailListResult(guid);
                    break;
                default:
                    return true;
            }

            if (!creature->HasAura(data[idx].spellId))
            {
                creature->CastSpell(creature, data[idx].spellId, true);
                if (!player->HasAura(SPELL_TIRED_PLAYER))
                    player->CastSpell(player, SPELL_TIRED_PLAYER, true); // Apply cooldown
            }
            return true;
        }
        action -= GOSSIP_ACTION_INFO_DEF;

        if (action < 8)
            creature->CastSpell(creature, data[action].spellId, true);

        player->CLOSE_GOSSIP_MENU();

        return true;
    }

    struct npc_argent_squireAI : public ScriptedAI
    {
        npc_argent_squireAI(Creature* creature) : ScriptedAI(creature)
        {
            summonerGUID.Clear();
        }

        void Reset()
        {
            if (Unit* summoner = Unit::GetUnit(*me, summonerGUID))
            {
                if (Aura * aur = summoner->GetAura(SPELL_TIRED_PLAYER))
                {
                    const SpellInfo * spell = sSpellMgr->GetSpellInfo((me->GetEntry() == NPC_SQUIRE) ? SPELL_TIRED_ALLIANCE : SPELL_TIRED_HORDE);
                    if (!spell)
                        return;

                    if (Aura * petAura = Aura::TryCreate(spell, MAX_EFFECT_MASK, me, me))
                    {
                        petAura->ApplyForTargets();
                        petAura->SetDuration(aur->GetDuration());
                    }
                }
            }
        }

        void IsSummonedBy(Unit* summoner)
        {
            summonerGUID = summoner->GetGUID();
        }
    private:
        ObjectGuid summonerGUID;
    };


public:
    npc_argent_squire() : CreatureScript("npc_argent_squire") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_argent_squireAI(creature);
    }
};

class npc_hyjal_warden : public CreatureScript
{
public:
    npc_hyjal_warden() : CreatureScript("npc_hyjal_combat_guardians") { }

    struct npc_hyjal_wardenAI : public ScriptedAI
    {
        npc_hyjal_wardenAI(Creature* creature) : ScriptedAI(creature) { }

        void DamageDealt(Unit* victim, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spell*/, uint32* /*logDamage = nullptr*/) override
        {
            if (victim->GetTypeId() == TYPEID_UNIT && !victim->IsPet() && victim->GetHealthPct() < 70.f)
                damage = 0;
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (attacker->GetTypeId() == TYPEID_UNIT && !attacker->IsPet() && me->GetHealthPct() < 70.f)
                damage = 0;
        }

        void UpdateAI(uint32 /*diff*/) override
        {
            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_hyjal_wardenAI(creature);
    }
};

class npc_guardian_of_ancient_kings_ret : public CreatureScript
{

    struct npc_ai : public ScriptedAI
    {
        npc_ai(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
            targetCheckTimer = 1000;
            summonerGUID.Clear();
        }

        void IsSummonedBy(Unit* summoner)
        {
            summonerGUID = summoner->GetGUID();
            me->CastSpell(me, 86701, true);
        }

        void UpdateAI(uint32 diff)
        {
            if (targetCheckTimer <= diff)
            {
                if (Unit* summoner = Unit::GetUnit(*me, summonerGUID))
                {
                    // Recast aura as it might be lost due to evade
                    if (!me->HasAura(86701))
                        me->CastSpell(me, 86701, true);
                    Unit* victim = summoner->GetVictim();
                    Unit* myVictim = me->GetVictim();

                    if (!victim && myVictim)
                        EnterEvadeMode();
                    else if (victim && (victim != myVictim))
                    {
                        DoResetThreat();
                        SetGazeOn(victim);
                    }
                }
                targetCheckTimer = 1000;
            } else targetCheckTimer -= diff;

            if (!UpdateVictimWithGaze())
                return;

            DoMeleeAttackIfReady();
        }

    private:
        uint32 targetCheckTimer;
        ObjectGuid summonerGUID;
    };

public:
    npc_guardian_of_ancient_kings_ret() : CreatureScript("npc_guardian_of_ancient_kings_ret") {}

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_ai(creature);
    }
};

// Placeholder, how the fuck do i assign CasterAi?
class npc_doomguard : public CreatureScript
{
public:
    npc_doomguard() : CreatureScript("npc_doomguard") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new ai_impl(creature);
    }

    struct ai_impl : CasterAI
    {
        ai_impl(Creature* creature) : CasterAI(creature) { }
    };
};

void AddSC_npcs_special()
{
    new npc_air_force_bots();
    new npc_lunaclaw_spirit();
    new npc_chicken_cluck();
    new npc_dancing_flames();
    new npc_doctor();
    new npc_mage_orb();
    new npc_injured_patient();
    new npc_garments_of_quests();
    new npc_guardian();
    new npc_mount_vendor();
    new npc_rogue_trainer();
    new npc_sayge();
    new npc_steam_tonk();
    new npc_tonk_mine();
    new npc_brewfest_reveler();
    new npc_training_dummy();
    new npc_wormhole();
    new npc_pet_trainer();
    new npc_locksmith();
    new npc_experience();
    new npc_firework();
    new npc_spring_rabbit();
    new npc_generic_harpoon_cannon();
    new npc_ring_of_frost();
    new npc_power_word_barrier();
    new npc_hand_of_guldan();
    new npc_shadowy_apparition();
    new npc_dru_fungal_growth();
    new npc_dru_treant();
    new npc_dru_wild_mushroom();
    new npc_pri_cauterizing_flame();
    new npc_dk_blood_parasite();
    new npc_item_moonwell();
    new npc_item_tentacle_of_old_one();
    new spell_tentacle_mindflay();
    new npc_guild_page();
    new npc_argent_squire();
    new npc_hyjal_warden();
    new npc_guardian_of_ancient_kings_ret();
    new npc_doomguard();
}

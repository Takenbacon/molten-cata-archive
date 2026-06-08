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

#include "CreatureTextMgr.h"
#include "MoveSpline.h"
#include "MoveSplineInit.h"
#include "ScriptMgr.h"
#include "Transport.h"
#include "TransportMgr.h"
#include "Vehicle.h"
#include "icecrown_citadel.h"
#include "ObjectVisitors.hpp"

enum Texts
{
    // High Overlord Saurfang
    SAY_SAURFANG_INTRO_1                    = 0,
    SAY_SAURFANG_INTRO_2                    = 1,
    SAY_SAURFANG_INTRO_3                    = 2,
    SAY_SAURFANG_INTRO_4                    = 3,
    SAY_SAURFANG_INTRO_5                    = 4,
    SAY_SAURFANG_INTRO_6                    = 5,
    SAY_SAURFANG_INTRO_A                    = 6,
    SAY_SAURFANG_BOARD                      = 7,
    SAY_SAURFANG_ENTER_SKYBREAKER           = 8,
    SAY_SAURFANG_AXETHROWERS                = 9,
    SAY_SAURFANG_ROCKETEERS                 = 10,
    SAY_SAURFANG_MAGES                      = 11,
    SAY_SAURFANG_VICTORY                    = 12,
    SAY_SAURFANG_WIPE                       = 13,

    // Muradin Bronzebeard
    SAY_MURADIN_INTRO_1                     = 0,
    SAY_MURADIN_INTRO_2                     = 1,
    SAY_MURADIN_INTRO_3                     = 2,
    SAY_MURADIN_INTRO_4                     = 3,
    SAY_MURADIN_INTRO_5                     = 4,
    SAY_MURADIN_INTRO_6                     = 5,
    SAY_MURADIN_INTRO_7                     = 6,
    SAY_MURADIN_INTRO_H                     = 7,
    SAY_MURADIN_BOARD                       = 8,
    SAY_MURADIN_ENTER_ORGRIMMS_HAMMER       = 9,
    SAY_MURADIN_RIFLEMAN                    = 10,
    SAY_MURADIN_MORTAR                      = 11,
    SAY_MURADIN_SORCERERS                   = 12,
    SAY_MURADIN_VICTORY                     = 13,
    SAY_MURADIN_WIPE                        = 14,

    SAY_ZAFOD_ROCKET_PACK_ACTIVE            = 0,
    SAY_ZAFOD_ROCKET_PACK_DISABLED          = 1,

    SAY_OVERHEAT                            = 0,
};

enum Events
{
    // High Overlord Saurfang
    EVENT_INTRO_H_1                         = 1,
    EVENT_INTRO_H_2                         = 2,
    EVENT_INTRO_SUMMON_SKYBREAKER           = 3,
    EVENT_INTRO_H_3                         = 4,
    EVENT_INTRO_H_4                         = 5,
    EVENT_INTRO_H_5                         = 6,
    EVENT_INTRO_H_6                         = 7,

    // Muradin Bronzebeard
    EVENT_INTRO_A_1                         = 1,
    EVENT_INTRO_A_2                         = 2,
    EVENT_INTRO_SUMMON_ORGRIMS_HAMMER       = 3,
    EVENT_INTRO_A_3                         = 4,
    EVENT_INTRO_A_4                         = 5,
    EVENT_INTRO_A_5                         = 6,
    EVENT_INTRO_A_6                         = 7,
    EVENT_INTRO_A_7                         = 8,

    EVENT_KEEP_PLAYER_IN_COMBAT             = 9,
    EVENT_SUMMON_MAGE                       = 10,
    EVENT_ADDS                              = 11,
    EVENT_ADDS_BOARD_YELL                   = 12,
    EVENT_CHECK_RIFLEMAN                    = 13,
    EVENT_CHECK_MORTAR                      = 14,
    EVENT_CLEAVE                            = 15,

    EVENT_BLADESTORM                        = 16,
    EVENT_WOUNDING_STRIKE                   = 17,
};

enum Spells
{
    // Applied on friendly transport NPCs
    SPELL_FRIENDLY_BOSS_DAMAGE_MOD          = 70339,
    SPELL_CHECK_FOR_PLAYERS                 = 70332,
    SPELL_GUNSHIP_FALL_TELEPORT             = 67335,
    SPELL_TELEPORT_PLAYERS_ON_RESET_A       = 70446,
    SPELL_TELEPORT_PLAYERS_ON_RESET_H       = 71284,
    SPELL_TELEPORT_PLAYERS_ON_VICTORY       = 72340,
    SPELL_ACHIEVEMENT                       = 72959,
    SPELL_AWARD_REPUTATION_BOSS_KILL        = 73843,

    // Murading Bronzebeard
    // High Overlord Saurfang
    SPELL_BATTLE_FURY                       = 69637,
    SPELL_RENDING_THROW                     = 70309,
    SPELL_CLEAVE                            = 15284,
    SPELL_TASTE_OF_BLOOD                    = 69634,

    // Applied on enemy NPCs
    SPELL_MELEE_TARGETING_ON_SKYBREAKER     = 70219,
    SPELL_MELEE_TARGETING_ON_ORGRIMS_HAMMER = 70294,

    // Gunship Hull
    SPELL_EXPLOSION_WIPE                    = 72134,
    SPELL_EXPLOSION_VICTORY                 = 72137,

    // Hostile NPCs
    SPELL_TELEPORT_TO_ENEMY_SHIP            = 70104,
    SPELL_BATTLE_EXPERIENCE                 = 71201,
    SPELL_EXPERIENCED                       = 71188,
    SPELL_VETERAN                           = 71193,
    SPELL_ELITE                             = 71195,
    SPELL_ADDS_BERSERK                      = 72525,

    // Skybreaker Sorcerer
    // Kor'kron Battle-Mage
    SPELL_SHADOW_CHANNELING                 = 43897,
    SPELL_BELOW_ZERO                        = 69705,

    // Skybreaker Rifleman
    // Kor'kron Axethrower
    SPELL_SHOOT                             = 70162,
    SPELL_HURL_AXE                          = 70161,
    SPELL_BURNING_PITCH_A                   = 70403,
    SPELL_BURNING_PITCH_H                   = 70397,
    SPELL_BURNING_PITCH                     = 69660,

    // Skybreaker Mortar Soldier
    // Kor'kron Rocketeer
    SPELL_ROCKET_ARTILLERY_A                = 70609,
    SPELL_ROCKET_ARTILLERY_H                = 69678,
    SPELL_BURNING_PITCH_DAMAGE_A            = 70383,
    SPELL_BURNING_PITCH_DAMAGE_H            = 70374,

    // Skybreaker Marine
    // Kor'kron Reaver
    SPELL_DESPERATE_RESOLVE                 = 69647,

    // Skybreaker Sergeant
    // Kor'kron Sergeant
    SPELL_BLADESTORM                        = 69652,
    SPELL_WOUNDING_STRIKE                   = 69651,

    //
    SPELL_LOCK_PLAYERS_AND_TAP_CHEST        = 72347,
    SPELL_ON_SKYBREAKER_DECK                = 70120,
    SPELL_ON_ORGRIMS_HAMMER_DECK            = 70121,

    // Rocket Pack
    SPELL_ROCKET_PACK_DAMAGE                = 69193,
    SPELL_ROCKET_BURST                      = 69192,
    SPELL_ROCKET_PACK_USEABLE               = 70348,

    // Alliance Gunship Cannon
    // Horde Gunship Cannon
    SPELL_OVERHEAT                          = 69487,
    SPELL_EJECT_ALL_PASSENGERS_BELOW_ZERO   = 68576,
    SPELL_EJECT_ALL_PASSENGERS_WIPE         = 50630,

    SPELL_ROCKET_PACK                       = 68645,
};

enum MiscData
{
    ITEM_GOBLIN_ROCKET_PACK                 = 49278,

    PHASE_COMBAT                            = 0,
    PHASE_INTRO                             = 1,

    MUSIC_ENCOUNTER                         = 17289
};

enum EncounterActions
{
    ACTION_SPAWN_MAGE                       = 1,
    ACTION_SPAWN_ALL_ADDS                   = 2,
    ACTION_CLEAR_SLOT                       = 3,
    ACTION_SET_SLOT                         = 4,
    ACTION_SHIP_VISITS                      = 5
};

const Position OrgrimsHammerAddsSpawnPos = { 60.728395f, 0.f, 38.93467f, float(M_PI) };

const Position SkybreakerAddsSpawnPos = { 15.91131f, 0.f, 20.4628f, float(M_PI) };

// Horde encounter
const Position SkybreakerTeleportPortal  = { 6.666975f, 0.013001f, 20.87888f, 0.f };

const Position OrgrimsHammerTeleportExit = { 7.461699f, 0.158853f, 35.72989f, 0.f };

// Alliance encounter
const Position OrgrimsHammerTeleportPortal = { 47.550990f, -0.101778f, 37.61111f, 0.f };

const Position SkybreakerTeleportExit      = { -17.55738f, -0.090421f, 21.18366f, 0.f };

uint32 const MuradinExitPathSize = 10;
G3D::Vector3 const MuradinExitPath[MuradinExitPathSize] =
{
    { 8.130936f, -0.2699585f, 20.31728f },
    { 6.380936f, -0.2699585f, 20.31728f },
    { 3.507703f, 0.02986573f, 20.78463f },
    { -2.767633f, 3.743143f, 20.37663f },
    { -4.017633f, 4.493143f, 20.12663f },
    { -7.242224f, 6.856013f, 20.03468f },
    { -7.742224f, 8.606013f, 20.78468f },
    { -7.992224f, 9.856013f, 21.28468f },
    { -12.24222f, 23.10601f, 21.28468f },
    { -14.88477f, 25.20844f, 21.59985f },
};

uint32 const SaurfangExitPathSize = 13;
G3D::Vector3 const SaurfangExitPath[SaurfangExitPathSize] =
{
    { 30.43987f, 0.1475817f, 36.10674f },
    { 21.36141f, -3.056458f, 35.42970f },
    { 19.11141f, -3.806458f, 35.42970f },
    { 19.01736f, -3.299440f, 35.39428f },
    { 18.6747f, -5.862823f, 35.66611f },
    { 18.6747f, -7.862823f, 35.66611f },
    { 18.1747f, -17.36282f, 35.66611f },
    { 18.1747f, -22.61282f, 35.66611f },
    { 17.9247f, -24.36282f, 35.41611f },
    { 17.9247f, -26.61282f, 35.66611f },
    { 17.9247f, -27.86282f, 35.66611f },
    { 17.9247f, -29.36282f, 35.66611f },
    { 15.33203f, -30.42621f, 35.93796f }
};

enum PassengerSlots
{
    // Freezing the cannons
    SLOT_FREEZE_MAGE    = 0,

    // Channeling the portal, refilled with adds that board player's ship
    SLOT_MAGE_1         = 1,
    SLOT_MAGE_2         = 2,

    // Rifleman
    SLOT_RIFLEMAN_1     = 3,
    SLOT_RIFLEMAN_2     = 4,
    SLOT_RIFLEMAN_3     = 5,
    SLOT_RIFLEMAN_4     = 6,

    // Additional Rifleman on 25 man
    SLOT_RIFLEMAN_5     = 7,
    SLOT_RIFLEMAN_6     = 8,
    SLOT_RIFLEMAN_7     = 9,
    SLOT_RIFLEMAN_8     = 10,

    // Mortar
    SLOT_MORTAR_1       = 11,
    SLOT_MORTAR_2       = 12,

    // Additional spawns on 25 man
    SLOT_MORTAR_3       = 13,
    SLOT_MORTAR_4       = 14,

    // Marines
    SLOT_MARINE_1       = 15,
    SLOT_MARINE_2       = 16,

    // Additional spawns on 25 man
    SLOT_MARINE_3       = 17,
    SLOT_MARINE_4       = 18,

    // Sergeants
    SLOT_SERGEANT_1     = 19,

    // Additional spawns on 25 man
    SLOT_SERGEANT_2     = 20,

    MAX_SLOTS
};

struct SlotInfo
{
    uint32 Entry;
    Position TargetPosition;
    uint32 Cooldown;
};

SlotInfo const SkybreakerSlotInfo[MAX_SLOTS] =
{
    { NPC_SKYBREAKER_SORCERER, { -9.479858f, 0.05663967f, 20.77026f, 4.729842f }, 0 },

    { NPC_SKYBREAKER_SORCERER, { 6.385986f,  4.978760f, 20.55417f, 4.694936f }, 0 },
    { NPC_SKYBREAKER_SORCERER, { 6.579102f, -4.674561f, 20.55060f, 1.553343f }, 0 },

    { NPC_SKYBREAKER_RIFLEMAN, { -29.563900f, -17.95801f, 20.73837f, 4.747295f }, 20 },
    { NPC_SKYBREAKER_RIFLEMAN, { -18.017210f, -18.82056f, 20.79150f, 4.747295f }, 20 },
    { NPC_SKYBREAKER_RIFLEMAN, { -9.1193850f, -18.79102f, 20.58887f, 4.712389f }, 20 },
    { NPC_SKYBREAKER_RIFLEMAN, { -0.3364258f, -18.87183f, 20.56824f, 4.712389f }, 20 },

    { NPC_SKYBREAKER_RIFLEMAN, { -34.705810f, -17.67261f, 20.51523f, 4.729842f }, 20 },
    { NPC_SKYBREAKER_RIFLEMAN, { -23.562010f, -18.28564f, 20.67859f, 4.729842f }, 20 },
    { NPC_SKYBREAKER_RIFLEMAN, { -13.602780f, -18.74268f, 20.59622f, 4.712389f }, 20 },
    { NPC_SKYBREAKER_RIFLEMAN, { -4.3350220f, -18.84619f, 20.58234f, 4.712389f }, 20 },

    { NPC_SKYBREAKER_MORTAR_SOLDIER, { -31.70142f, 18.02783f, 20.77197f, 4.712389f }, 30 },
    { NPC_SKYBREAKER_MORTAR_SOLDIER, { -9.368652f, 18.75806f, 20.65335f, 4.712389f }, 30 },

    { NPC_SKYBREAKER_MORTAR_SOLDIER, { -20.40851f, 18.40381f, 20.50647f, 4.694936f }, 30 },
    { NPC_SKYBREAKER_MORTAR_SOLDIER, { 0.1585693f, 18.11523f, 20.41949f, 4.729842f }, 30 },

    { NPC_SKYBREAKER_MARINE, SkybreakerTeleportPortal, 0 },
    { NPC_SKYBREAKER_MARINE, SkybreakerTeleportPortal, 0 },

    { NPC_SKYBREAKER_MARINE, SkybreakerTeleportPortal, 0 },
    { NPC_SKYBREAKER_MARINE, SkybreakerTeleportPortal, 0 },

    { NPC_SKYBREAKER_SERGEANT, SkybreakerTeleportPortal, 0 },

    { NPC_SKYBREAKER_SERGEANT, SkybreakerTeleportPortal, 0 }
};

SlotInfo const OrgrimsHammerSlotInfo[MAX_SLOTS] =
{
    { NPC_KOR_KRON_BATTLE_MAGE, { 13.58548f, 0.3867192f, 34.99243f, 1.53589f }, 0 },

    { NPC_KOR_KRON_BATTLE_MAGE, { 47.29290f, -4.308941f, 37.55550f, 1.570796f }, 0 },
    { NPC_KOR_KRON_BATTLE_MAGE, { 47.34621f,  4.032004f, 37.70952f, 4.817109f }, 0 },

    { NPC_KOR_KRON_AXETHROWER, { -12.09280f, 27.65942f, 33.58557f, 1.53589f }, 20 },
    { NPC_KOR_KRON_AXETHROWER, { -3.170555f, 28.30652f, 34.21082f, 1.53589f }, 20 },
    { NPC_KOR_KRON_AXETHROWER, { 14.928040f, 26.18018f, 35.47803f, 1.53589f }, 20 },
    { NPC_KOR_KRON_AXETHROWER, { 24.703310f, 25.36584f, 35.97845f, 1.53589f }, 20 },

    { NPC_KOR_KRON_AXETHROWER, { -16.65302f, 27.59668f, 33.18726f, 1.53589f }, 20 },
    { NPC_KOR_KRON_AXETHROWER, { -8.084572f, 28.21448f, 33.93805f, 1.53589f }, 20 },
    { NPC_KOR_KRON_AXETHROWER, {  7.594765f, 27.41968f, 35.00775f, 1.53589f }, 20 },
    { NPC_KOR_KRON_AXETHROWER, { 20.763390f, 25.58215f, 35.75287f, 1.53589f }, 20 },

    { NPC_KOR_KRON_ROCKETEER, { -11.44849f, -25.71838f, 33.64343f, 1.518436f }, 30 },
    { NPC_KOR_KRON_ROCKETEER, {  12.30336f, -25.69653f, 35.32373f, 1.518436f }, 30 },

    { NPC_KOR_KRON_ROCKETEER, { -0.05931854f, -25.46399f, 34.50592f, 1.518436f }, 30 },
    { NPC_KOR_KRON_ROCKETEER, { 27.62149000f, -23.48108f, 36.12708f, 1.518436f }, 30 },

    { NPC_KOR_KRON_REAVER, OrgrimsHammerTeleportPortal, 0 },
    { NPC_KOR_KRON_REAVER, OrgrimsHammerTeleportPortal, 0 },

    { NPC_KOR_KRON_REAVER, OrgrimsHammerTeleportPortal, 0 },
    { NPC_KOR_KRON_REAVER, OrgrimsHammerTeleportPortal, 0 },

    { NPC_KOR_KRON_SERGEANT, OrgrimsHammerTeleportPortal, 0 },

    { NPC_KOR_KRON_SERGEANT, OrgrimsHammerTeleportPortal, 0 }
};

class PassengerController
{
    public:
        PassengerController()
        {
            ResetSlots(HORDE);
        }

        void SetTransport(Transport* transport) { m_transport = transport; }

        void ResetSlots(uint32 team)
        {
            m_transport = NULL;

            for (uint32 i = 0; i < MAX_SLOTS; ++i)
                m_controlledSlots[i].Clear();

            memset(m_respawnCooldowns, 0, sizeof(time_t)* MAX_SLOTS);
            m_spawnPoint = team == HORDE ? &OrgrimsHammerAddsSpawnPos : &SkybreakerAddsSpawnPos;
            m_slotInfo = team == HORDE ? OrgrimsHammerSlotInfo : SkybreakerSlotInfo;
        }

        bool SummonCreatures(PassengerSlots first, PassengerSlots last)
        {
            if (!m_transport)
                return false;

            bool summoned = false;
            time_t now = time(NULL);

            for (int32 i = first; i <= last; ++i)
            {
                if (m_respawnCooldowns[i] > now)
                    continue;

                if (m_controlledSlots[i])
                {
                    Creature* current = ObjectAccessor::GetCreature(*m_transport, m_controlledSlots[i]);

                    if (current && current->IsAlive())
                        continue;
                }

                if (TempSummon* passenger = m_transport->SummonPassenger(m_slotInfo[i].Entry, SelectSpawnPoint(), TEMPSUMMON_CORPSE_TIMED_DESPAWN, NULL, 15000))
                {
                    m_controlledSlots[i] = passenger->GetGUID();
                    m_respawnCooldowns[i] = time_t(0);
                    passenger->AI()->SetData(ACTION_SET_SLOT, i);
                    summoned = true;
                }
            }

            return summoned;
        }

        void ClearSlot(PassengerSlots slot)
        {
            m_controlledSlots[slot].Clear();
            m_respawnCooldowns[slot] = time(NULL) + m_slotInfo[slot].Cooldown;
        }

        bool SlotsNeedRefill(PassengerSlots first, PassengerSlots last) const
        {
            for (int32 i = first; i <= last; ++i)
                if (!m_controlledSlots[i])
                    return true;

            return false;
        }

    private:
        Position SelectSpawnPoint() const
        {
            Position newPos;
            float angle = frand(float(-M_PI) * 0.5f, float(M_PI) * 0.5f);
            newPos.m_positionX = m_spawnPoint->GetPositionX() + 2.f * std::cos(angle);
            newPos.m_positionY = m_spawnPoint->GetPositionY() + 2.f * std::sin(angle);
            newPos.m_positionZ = m_spawnPoint->GetPositionZ();
            newPos.SetOrientation(m_spawnPoint->GetOrientation());
            return newPos;
        }

        Transport* m_transport;
        ObjectGuid m_controlledSlots[MAX_SLOTS];
        time_t m_respawnCooldowns[MAX_SLOTS];
        const Position* m_spawnPoint;
        SlotInfo const* m_slotInfo;
};

class DelayedMovementEvent : public BasicEvent
{
    public:
        DelayedMovementEvent(Creature* owner, const Position& dest)
            : m_owner(owner)
            , m_dest(dest)
        { }

        bool Execute(uint64, uint32) override
        {
            if (!m_owner->IsAlive())
                return true;

            m_owner->GetMotionMaster()->MovePoint(EVENT_CHARGE_PREPATH, *m_owner, false);

            Movement::MoveSplineInit init(m_owner);
            init.DisableTransportPathTransformations();
            init.MoveTo(m_dest.GetPositionX(), m_dest.GetPositionY(), m_dest.GetPositionZ(), false);
            init.Launch();

            return true;
        }

    private:
        Creature* m_owner;
        const Position& m_dest;
};

class ResetEncounterEvent : public BasicEvent
{
    public:
        ResetEncounterEvent(Unit* caster, uint32 spellId, ObjectGuid otherTransport)
            : m_caster(caster)
            , m_spellId(spellId)
            , m_otherTransport(otherTransport)
        { }

        bool Execute(uint64, uint32) override
        {
            m_caster->CastSpell(m_caster, m_spellId, true);
            m_caster->GetTransport()->AddObjectToRemoveList();

            if (Transport* go = HashMapHolder<Transport>::Find(m_otherTransport))
                go->AddObjectToRemoveList();

            return true;
        }

    private:
        Unit* m_caster;
        uint32 m_spellId;
        ObjectGuid m_otherTransport;
};

class BattleExperienceEvent : public BasicEvent
{
    public:
        static uint32 const ExperiencedSpells[5];
        static uint32 const ExperiencedTimes[5];

        BattleExperienceEvent(Creature* creature)
            : m_creature(creature)
            , m_level(0)
        { }

        bool Execute(uint64 timer, uint32 /*diff*/) override
        {
            if (!m_creature->IsAlive())
                return true;

            m_creature->RemoveAurasDueToSpell(ExperiencedSpells[m_level]);
            ++m_level;

            m_creature->CastSpell(m_creature, ExperiencedSpells[m_level], TRIGGERED_FULL_MASK);

            if (m_level < (m_creature->GetMap()->IsHeroic() ? 4 : 3))
            {
                m_creature->m_Events.AddEvent(this, timer + ExperiencedTimes[m_level]);
                return false;
            }

            return true;
        }

    private:
        Creature* m_creature;
        int32 m_level;
};

const uint32 BattleExperienceEvent::ExperiencedSpells[5] = { 0, SPELL_EXPERIENCED, SPELL_VETERAN, SPELL_ELITE, SPELL_ADDS_BERSERK };
const uint32 BattleExperienceEvent::ExperiencedTimes[5] = { 100000, 70000, 60000, 90000, 0 };

struct gunship_npc_AI : public ScriptedAI
{
    gunship_npc_AI(Creature* creature)
        : ScriptedAI(creature)
        , m_instance(creature->GetInstanceScript())
        , m_slot(NULL)
        , m_index(uint32(-1))
    {
        m_burningPitchId = m_instance->GetOwnerTeam() == HORDE ? SPELL_BURNING_PITCH_A : SPELL_BURNING_PITCH_H;
        me->SetRegeneratingHealth(false);
    }

    InstanceScript* m_instance;
    SlotInfo const* m_slot;
    uint32 m_index;
    uint32 m_burningPitchId;

    void SetData(uint32 type, uint32 data) override
    {
        if (type == ACTION_SET_SLOT && data < MAX_SLOTS)
        {
            SetSlotInfo(data);

            me->SetReactState(REACT_PASSIVE);

            float x, y, z, o;
            m_slot->TargetPosition.GetPosition(x, y, z, o);

            me->SetTransportHomePosition(m_slot->TargetPosition);
            float hx = x, hy = y, hz = z, ho = o;
            me->GetTransport()->CalculatePassengerPosition(hx, hy, hz, &ho);
            me->SetHomePosition(hx, hy, hz, ho);

            me->GetMotionMaster()->MovePoint(EVENT_CHARGE_PREPATH, m_slot->TargetPosition, false);

            Movement::MoveSplineInit init(me);
            init.DisableTransportPathTransformations();
            init.MoveTo(x, y, z, false);
            init.Launch();
        }
    }

    void EnterEvadeMode() override
    {
        if (!me->IsAlive() || !me->IsInCombat())
            return;

        me->DeleteThreatList();
        me->CombatStop(true);
        me->GetMotionMaster()->MoveTargetedHome();
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (m_slot)
            if (Creature* captain = me->FindNearestCreature(m_instance->GetOwnerTeam() == HORDE ? NPC_IGB_MURADIN_BRONZEBEARD : NPC_IGB_HIGH_OVERLORD_SAURFANG, 200.f))
                captain->AI()->SetData(ACTION_CLEAR_SLOT, m_index);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == EVENT_CHARGE_PREPATH && m_slot)
        {
            me->SetFacingTo(m_slot->TargetPosition.GetOrientation());
            me->m_Events.AddEvent(new BattleExperienceEvent(me), me->m_Events.CalculateTime(BattleExperienceEvent::ExperiencedTimes[0]));
            DoCast(me, SPELL_BATTLE_EXPERIENCE, true);
            me->SetReactState(REACT_AGGRESSIVE);
            me->SetInCombatWithZone();
        }
    }

    bool CanAIAttack(Unit const* target) const override
    {
        return target->GetTransport() == me->GetTransport();
    }

    void SetSlotInfo(uint32 index)
    {
        m_index = index;
        m_slot = &((m_instance->GetOwnerTeam() == HORDE ? SkybreakerSlotInfo : OrgrimsHammerSlotInfo)[m_index]);
    }

    bool SelectVictim()
    {
        if (m_instance->GetBossState(DATA_ICECROWN_GUNSHIP_BATTLE) != IN_PROGRESS)
        {
            EnterEvadeMode();
            return false;
        }

        if (!me->HasReactState(REACT_PASSIVE))
        {
            if (Unit* victim = me->SelectVictim())
                AttackStart(victim);

            return me->GetVictim() != nullptr;
        }
        else if (me->getThreatManager().isThreatListEmpty())
        {
            EnterEvadeMode();
            return false;
        }

        return true;
    }

    void TriggerBurningPitch()
    {
        if (m_instance->GetBossState(DATA_ICECROWN_GUNSHIP_BATTLE) == IN_PROGRESS &&
            !me->HasUnitState(UNIT_STATE_CASTING) && !me->HasReactState(REACT_PASSIVE) &&
            !me->HasSpellCooldown(m_burningPitchId))
        {
            DoCastAOE(m_burningPitchId, true);
            me->AddCreatureSpellCooldown(m_burningPitchId, urand(3000, 4000));
        }
    }
};

class npc_gunship : public CreatureScript
{
    public:
        npc_gunship() : CreatureScript("npc_gunship") { }

    private:
        struct creature_script_impl : public NullCreatureAI
        {
            creature_script_impl(Creature* creature)
                : NullCreatureAI(creature)
                , instance(creature->GetInstanceScript())
                , summonedFirstMage(false)
                , died(false)
            {
                me->SetRegeneratingHealth(false);
            }

            InstanceScript* instance;
            std::map<ObjectGuid, uint32> shipVisits;
            bool summonedFirstMage;
            bool died;

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    JustDied(NULL);
                    damage = me->GetHealth() - 1;
                    return;
                }

                if (summonedFirstMage)
                    return;

                if (me->GetTransport()->GetEntry() != uint32(instance->GetOwnerTeam() == HORDE ? GO_THE_SKYBREAKER_H : GO_ORGRIMS_HAMMER_A))
                    return;

                if (!me->HealthBelowPctDamaged(90, damage))
                    return;

                summonedFirstMage = true;

                if (Creature* captain = me->FindNearestCreature(instance->GetOwnerTeam() == HORDE ? NPC_IGB_MURADIN_BRONZEBEARD : NPC_IGB_HIGH_OVERLORD_SAURFANG, 100.f))
                    captain->AI()->DoAction(ACTION_SPAWN_MAGE);
            }

            void JustDied(Unit* /*killer*/) override
            {
                if (died)
                    return;

                died = true;

                bool isVictory = me->GetTransport()->GetEntry() == GO_THE_SKYBREAKER_H || me->GetTransport()->GetEntry() == GO_ORGRIMS_HAMMER_A;
                InstanceScript* instance = me->GetInstanceScript();
                instance->SetBossState(DATA_ICECROWN_GUNSHIP_BATTLE, isVictory ? DONE : FAIL);

                if (Creature* creature = me->FindNearestCreature(me->GetEntry() == NPC_ORGRIMS_HAMMER ? NPC_THE_SKYBREAKER : NPC_ORGRIMS_HAMMER, 200.f))
                {
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, creature);
                    creature->RemoveAurasDueToSpell(SPELL_CHECK_FOR_PLAYERS);
                }

                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                me->RemoveAurasDueToSpell(SPELL_CHECK_FOR_PLAYERS);

                me->GetMap()->SetAreaOrZoneMusic(AREA_ICECROWN_CITADEL, 0);

                std::list<Creature*> creatures;
                GetCreatureListWithEntryInGrid(creatures, me, NPC_MARTYR_STALKER_IGB_SAURFANG, SIZE_OF_GRIDS);

                for (auto stalker : creatures)
                {
                    stalker->RemoveAllAurasOnEvade();
                    stalker->DeleteThreatList();
                    stalker->CombatStop(true);
                }

                uint32 explosionSpell = isVictory ? SPELL_EXPLOSION_VICTORY : SPELL_EXPLOSION_WIPE;
                creatures.clear();
                GetCreatureListWithEntryInGrid(creatures, me, NPC_GUNSHIP_HULL, 200.f);

                for (auto hull : creatures)
                {
                    if (hull->GetTransport() != me->GetTransport())
                        continue;

                    hull->CastSpell(hull, explosionSpell, TRIGGERED_FULL_MASK);
                }

                creatures.clear();
                GetCreatureListWithEntryInGrid(creatures, me, instance->GetOwnerTeam() == HORDE ? NPC_HORDE_GUNSHIP_CANNON : NPC_ALLIANCE_GUNSHIP_CANNON, 200.f);

                for (auto cannon : creatures)
                {
                    if (isVictory)
                    {
                        cannon->CastSpell(cannon, SPELL_EJECT_ALL_PASSENGERS_BELOW_ZERO, TRIGGERED_FULL_MASK);

                        WorldPacket data(SMSG_PLAYER_VEHICLE_DATA, cannon->GetPackGUID().size() + 4);
                        data << cannon->GetPackGUID();
                        data << uint32(0);
                        cannon->SendMessageToSet(&data, true);

                        cannon->RemoveVehicleKit();
                    }
                    else
                        cannon->CastSpell(cannon, SPELL_EJECT_ALL_PASSENGERS_WIPE, TRIGGERED_FULL_MASK);
                }

                uint32 creatureEntry = NPC_IGB_MURADIN_BRONZEBEARD;
                uint8 textId = isVictory ? SAY_MURADIN_VICTORY : SAY_MURADIN_WIPE;

                if (instance->GetOwnerTeam() == HORDE)
                {
                    creatureEntry = NPC_IGB_HIGH_OVERLORD_SAURFANG;
                    textId = isVictory ? SAY_SAURFANG_VICTORY : SAY_SAURFANG_WIPE;
                }

                if (Creature* creature = me->FindNearestCreature(creatureEntry, 100.f))
                    creature->AI()->Talk(textId);

                if (isVictory)
                {
                    if (Transport* otherTransport = HashMapHolder<Transport>::Find(instance->GetGuidData(DATA_ICECROWN_GUNSHIP_BATTLE)))
                        if (MOTransport* transport = otherTransport->ToMOTransport())
                            transport->EnableMovement(true);

                    if (Transport* myTransport = me->GetTransport())
                        if (MOTransport* transport = myTransport->ToMOTransport())
                            transport->EnableMovement(true);

                    if (Creature* ship = me->FindNearestCreature(instance->GetOwnerTeam() == HORDE ? NPC_ORGRIMS_HAMMER : NPC_THE_SKYBREAKER, 200.f))
                    {
                        ship->CastSpell(ship, SPELL_TELEPORT_PLAYERS_ON_VICTORY, TRIGGERED_FULL_MASK);
                        ship->CastSpell(ship, SPELL_ACHIEVEMENT, TRIGGERED_FULL_MASK);
                        ship->CastSpell(ship, SPELL_AWARD_REPUTATION_BOSS_KILL, TRIGGERED_FULL_MASK);
                    }

                    creatures.clear();
                    GetCreatureListWithEntryInGrid(creatures, me, NPC_SKYBREAKER_MARINE, 200.f);
                    GetCreatureListWithEntryInGrid(creatures, me, NPC_SKYBREAKER_SERGEANT, 200.f);
                    GetCreatureListWithEntryInGrid(creatures, me, NPC_KOR_KRON_REAVER, 200.f);
                    GetCreatureListWithEntryInGrid(creatures, me, NPC_KOR_KRON_SERGEANT, 200.f);
                    GuidSet creatureSet;
                    for (auto creature : creatures)
                        creatureSet.insert(creature->GetGUID());

                    DespawnCreatureContainer(creatureSet);
                }
                else
                {
                    uint32 teleportSpellId = instance->GetOwnerTeam() == HORDE ? SPELL_TELEPORT_PLAYERS_ON_RESET_H : SPELL_TELEPORT_PLAYERS_ON_RESET_A;

                    me->m_Events.AddEvent(new ResetEncounterEvent(me, teleportSpellId, me->GetInstanceScript()->GetGuidData(DATA_ENEMY_GUNSHIP)),
                        me->m_Events.CalculateTime(8000));
                }
            }

            void SetGUID(ObjectGuid guid, int32 id/* = 0*/) override
            {
                if (id != ACTION_SHIP_VISITS)
                    return;

                std::map<ObjectGuid, uint32>::iterator itr = shipVisits.find(guid);

                if (itr == shipVisits.end())
                    shipVisits[guid] = 1;
                else
                    ++itr->second;
            }

            uint32 GetData(uint32 id) const override
            {
                if (id != ACTION_SHIP_VISITS)
                    return 0;

                uint32 max = 0;

                for (auto itr : shipVisits)
                    max = std::max(max, itr.second);

                return max;
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            if (!creature->GetTransport())
                return NULL;

            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_gunship_high_overlord_saurfang : public CreatureScript
{
    public:
        npc_gunship_high_overlord_saurfang() : CreatureScript("npc_gunship_high_overlord_saurfang") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            {
                controller.ResetSlots(HORDE);
                controller.SetTransport(creature->GetTransport());
                me->SetRegeneratingHealth(false);
                me->SetCombatDistance(70.f);
                firstMageCooldown = time(NULL) + 60;
                axethrowersYellCooldown = time_t(0);
                rocketeersYellCooldown = time_t(0);
            }

            EventMap events;
            PassengerController controller;
            InstanceScript* instance;
            time_t firstMageCooldown;
            time_t axethrowersYellCooldown;
            time_t rocketeersYellCooldown;

            void InitializeAI() override
            {
                events.Reset();
                firstMageCooldown = time(NULL) + 60;
                axethrowersYellCooldown = time_t(0);
                rocketeersYellCooldown = time_t(0);
            }

            void EnterEvadeMode() override
            {
                if (!me->IsAlive())
                    return;

                me->DeleteThreatList();
                me->CombatStop(true);
                me->GetMotionMaster()->MoveTargetedHome();

                Reset();
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_ENEMY_GUNSHIP_TALK)
                {
                    if (Creature* muradin = me->FindNearestCreature(NPC_IGB_MURADIN_BRONZEBEARD, 100.f))
                        muradin->AI()->DoAction(ACTION_SPAWN_ALL_ADDS);

                    Talk(SAY_SAURFANG_INTRO_5);
                    events.ScheduleEvent(EVENT_INTRO_H_5, 4000);
                    events.ScheduleEvent(EVENT_INTRO_H_6, 11000);
                    events.ScheduleEvent(EVENT_KEEP_PLAYER_IN_COMBAT, 1);

                    instance->SetBossState(DATA_ICECROWN_GUNSHIP_BATTLE, IN_PROGRESS);

                    // Combat starts now
                    if (Creature* skybreaker = me->FindNearestCreature(NPC_THE_SKYBREAKER, 100.f))
                        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, skybreaker, 1);

                    if (Creature* orgrimsHammer = me->FindNearestCreature(NPC_ORGRIMS_HAMMER, 100.f))
                    {
                        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, orgrimsHammer, 2);
                        orgrimsHammer->CastSpell(orgrimsHammer, SPELL_CHECK_FOR_PLAYERS, TRIGGERED_FULL_MASK);
                    }

                    me->GetMap()->SetAreaOrZoneMusic(AREA_ICECROWN_CITADEL, MUSIC_ENCOUNTER);
                }
                else if (action == ACTION_SPAWN_MAGE)
                {
                    time_t now = time(NULL);

                    if (firstMageCooldown > now)
                        events.ScheduleEvent(EVENT_SUMMON_MAGE, (firstMageCooldown - now) * IN_MILLISECONDS);
                    else
                        events.ScheduleEvent(EVENT_SUMMON_MAGE, 1);
                }
                else if (action == ACTION_SPAWN_ALL_ADDS)
                {
                    events.ScheduleEvent(EVENT_ADDS, 12000);
                    events.ScheduleEvent(EVENT_CHECK_RIFLEMAN, 13000);
                    events.ScheduleEvent(EVENT_CHECK_MORTAR, 13000);

                    if (Is25ManRaid())
                        controller.SummonCreatures(SLOT_MAGE_1, SLOT_MORTAR_4);
                    else
                    {
                        controller.SummonCreatures(SLOT_MAGE_1, SLOT_MAGE_2);
                        controller.SummonCreatures(SLOT_MORTAR_1, SLOT_MORTAR_2);
                        controller.SummonCreatures(SLOT_RIFLEMAN_1, SLOT_RIFLEMAN_4);
                    }
                }
                else if (action == ACTION_EXIT_SHIP)
                {
                    Position pos;
                    pos.Relocate(SaurfangExitPath[SaurfangExitPathSize - 1].x, SaurfangExitPath[SaurfangExitPathSize - 1].y, SaurfangExitPath[SaurfangExitPathSize - 1].z);
                    me->GetMotionMaster()->MovePoint(EVENT_CHARGE_PREPATH, pos, false);

                    Movement::PointsArray path(SaurfangExitPath, SaurfangExitPath + SaurfangExitPathSize);

                    Movement::MoveSplineInit init(me);
                    init.DisableTransportPathTransformations();
                    init.MovebyPath(path, 0);
                    init.Launch();

                    me->DespawnOrUnsummon(18000);
                }
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == ACTION_CLEAR_SLOT)
                {
                    controller.ClearSlot(PassengerSlots(data));

                    if (data == SLOT_FREEZE_MAGE)
                        events.ScheduleEvent(EVENT_SUMMON_MAGE, urand(30000, 33500));
                }
            }

            void sGossipSelect(Player* /*player*/, uint32 /*sender*/, uint32 /*action*/) override
            {
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

                if (Transport* myTransport = me->GetTransport())
                    if (MOTransport* transport = myTransport->ToMOTransport())
                        transport->EnableMovement(true);

                events.SetPhase(PHASE_INTRO);
                events.ScheduleEvent(EVENT_INTRO_H_1, 5000, 0, PHASE_INTRO);
                events.ScheduleEvent(EVENT_INTRO_H_2, 16000, 0, PHASE_INTRO);
                events.ScheduleEvent(EVENT_INTRO_SUMMON_SKYBREAKER, 24600, 0, PHASE_INTRO);
                events.ScheduleEvent(EVENT_INTRO_H_3, 29600, 0, PHASE_INTRO);
                events.ScheduleEvent(EVENT_INTRO_H_4, 39200, 0, PHASE_INTRO);
            }

            bool CanAIAttack(Unit const* target) const override
            {
                return target->GetTransport() == me->GetTransport() && !target->HasAura(SPELL_ROCKET_PACK);
            }

            void EnterCombat(Unit* /*target*/) override
            {
                events.SetPhase(PHASE_COMBAT);
                DoCast(me, instance->GetOwnerTeam() == HORDE ? SPELL_FRIENDLY_BOSS_DAMAGE_MOD : SPELL_MELEE_TARGETING_ON_ORGRIMS_HAMMER, true);
                events.ScheduleEvent(EVENT_CLEAVE, urand(2000, 10000));
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->HealthBelowPctDamaged(65, damage) && !me->HasAura(SPELL_TASTE_OF_BLOOD))
                    DoCast(me, SPELL_TASTE_OF_BLOOD, true);

                if (damage >= me->GetHealth())
                    damage = me->GetHealth() - 1;
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim() && !events.IsInPhase(PHASE_INTRO) && instance->GetBossState(DATA_ICECROWN_GUNSHIP_BATTLE) != IN_PROGRESS)
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_INTRO_H_1:
                            Talk(SAY_SAURFANG_INTRO_1);
                            break;
                        case EVENT_INTRO_H_2:
                            Talk(SAY_SAURFANG_INTRO_2);
                            break;
                        case EVENT_INTRO_SUMMON_SKYBREAKER:
                            sTransportMgr->CreateMOTransport(GO_THE_SKYBREAKER_H, 0, me->GetMap());
                            break;
                        case EVENT_INTRO_H_3:
                            Talk(SAY_SAURFANG_INTRO_3);
                            break;
                        case EVENT_INTRO_H_4:
                            Talk(SAY_SAURFANG_INTRO_4);
                            break;
                        case EVENT_INTRO_H_5:
                            {
                                if (Creature* muradin = me->FindNearestCreature(NPC_IGB_MURADIN_BRONZEBEARD, 100.f))
                                    muradin->AI()->Talk(SAY_MURADIN_INTRO_H);
                            }
                            break;
                        case EVENT_INTRO_H_6:
                            Talk(SAY_SAURFANG_INTRO_6);
                            break;
                        case EVENT_KEEP_PLAYER_IN_COMBAT:
                            {
                                if (instance->GetBossState(DATA_ICECROWN_GUNSHIP_BATTLE) == IN_PROGRESS)
                                {
                                    instance->DoCastSpellOnPlayers(SPELL_LOCK_PLAYERS_AND_TAP_CHEST);
                                    events.ScheduleEvent(EVENT_KEEP_PLAYER_IN_COMBAT, urand(5000, 8000));
                                }
                            }
                            break;
                        case EVENT_SUMMON_MAGE:
                            Talk(SAY_SAURFANG_MAGES);
                            controller.SummonCreatures(SLOT_FREEZE_MAGE, SLOT_FREEZE_MAGE);
                            break;
                        case EVENT_ADDS:
                            {
                                Talk(SAY_SAURFANG_ENTER_SKYBREAKER);
                                controller.SummonCreatures(SLOT_MAGE_1, SLOT_MAGE_2);
                                controller.SummonCreatures(SLOT_MARINE_1, Is25ManRaid() ? SLOT_MARINE_4 : SLOT_MARINE_2);
                                controller.SummonCreatures(SLOT_SERGEANT_1, Is25ManRaid() ? SLOT_SERGEANT_2 : SLOT_SERGEANT_1);

                                if (Transport* orgrimsHammer = me->GetTransport())
                                    orgrimsHammer->SummonPassenger(NPC_TELEPORT_PORTAL, OrgrimsHammerTeleportPortal, TEMPSUMMON_TIMED_DESPAWN, NULL, 21000);

                                if (Transport* skybreaker = HashMapHolder<Transport>::Find(instance->GetGuidData(DATA_ICECROWN_GUNSHIP_BATTLE)))
                                    skybreaker->SummonPassenger(NPC_TELEPORT_EXIT, SkybreakerTeleportExit, TEMPSUMMON_TIMED_DESPAWN, NULL, 23000);

                                events.ScheduleEvent(EVENT_ADDS_BOARD_YELL, 6000);
                                events.ScheduleEvent(EVENT_ADDS, 60000);
                            }
                            break;
                        case EVENT_ADDS_BOARD_YELL:
                            {
                                if (Creature* muradin = me->FindNearestCreature(NPC_IGB_MURADIN_BRONZEBEARD, 200.f))
                                    muradin->AI()->Talk(SAY_MURADIN_BOARD);
                            }
                            break;
                        case EVENT_CHECK_RIFLEMAN:
                            {
                                if (controller.SummonCreatures(SLOT_RIFLEMAN_1, Is25ManRaid() ? SLOT_RIFLEMAN_8 : SLOT_RIFLEMAN_4))
                                {
                                    if (axethrowersYellCooldown < time(NULL))
                                    {
                                        Talk(SAY_SAURFANG_AXETHROWERS);
                                        axethrowersYellCooldown = time(NULL) + 5;
                                    }
                                }

                                events.ScheduleEvent(EVENT_CHECK_RIFLEMAN, 1000);
                            }
                            break;
                        case EVENT_CHECK_MORTAR:
                            {
                                if (controller.SummonCreatures(SLOT_MORTAR_1, Is25ManRaid() ? SLOT_MORTAR_4 : SLOT_MORTAR_2))
                                {
                                    if (rocketeersYellCooldown < time(NULL))
                                    {
                                        Talk(SAY_SAURFANG_ROCKETEERS);
                                        rocketeersYellCooldown = time(NULL) + 5;
                                    }
                                }

                                events.ScheduleEvent(EVENT_CHECK_MORTAR, 1000);
                            }
                            break;
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_CLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, urand(2000, 10000));
                            break;
                    }
                }

                if (me->IsWithinMeleeRange(me->GetVictim()))
                    DoMeleeAttackIfReady();
                else if (me->isAttackReady())
                {
                    DoCastVictim(SPELL_RENDING_THROW);
                    me->resetAttackTimer();
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_gunship_muradin_bronzebeard : public CreatureScript
{
    public:
        npc_gunship_muradin_bronzebeard() : CreatureScript("npc_gunship_muradin_bronzebeard") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            {
                controller.ResetSlots(ALLIANCE);
                controller.SetTransport(creature->GetTransport());
                me->SetRegeneratingHealth(false);
                me->SetCombatDistance(70.f);
                firstMageCooldown = time(NULL) + 60;
                riflemanYellCooldown = time_t(0);
                mortarYellCooldown = time_t(0);
            }

            EventMap events;
            PassengerController controller;
            InstanceScript* instance;
            time_t firstMageCooldown;
            time_t riflemanYellCooldown;
            time_t mortarYellCooldown;

            void InitializeAI() override
            {
                events.Reset();
                firstMageCooldown = time(NULL) + 60;
                riflemanYellCooldown = time_t(0);
                mortarYellCooldown = time_t(0);
            }

            void EnterEvadeMode() override
            {
                if (!me->IsAlive())
                    return;

                me->DeleteThreatList();
                me->CombatStop(true);
                me->GetMotionMaster()->MoveTargetedHome();

                Reset();
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_ENEMY_GUNSHIP_TALK)
                {
                    if (Creature* muradin = me->FindNearestCreature(NPC_IGB_HIGH_OVERLORD_SAURFANG, 100.f))
                        muradin->AI()->DoAction(ACTION_SPAWN_ALL_ADDS);

                    Talk(SAY_MURADIN_INTRO_6);
                    events.ScheduleEvent(EVENT_INTRO_A_6, 5000);
                    events.ScheduleEvent(EVENT_INTRO_A_7, 11000);
                    events.ScheduleEvent(EVENT_KEEP_PLAYER_IN_COMBAT, 1);

                    instance->SetBossState(DATA_ICECROWN_GUNSHIP_BATTLE, IN_PROGRESS);

                    // Combat starts now
                    if (Creature* orgrimsHammer = me->FindNearestCreature(NPC_ORGRIMS_HAMMER, 100.f))
                        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, orgrimsHammer, 1);

                    if (Creature* skybreaker = me->FindNearestCreature(NPC_THE_SKYBREAKER, 100.f))
                    {
                        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, skybreaker, 2);
                        skybreaker->CastSpell(skybreaker, SPELL_CHECK_FOR_PLAYERS, TRIGGERED_FULL_MASK);
                    }

                    me->GetMap()->SetAreaOrZoneMusic(AREA_ICECROWN_CITADEL, MUSIC_ENCOUNTER);
                }
                else if (action == ACTION_SPAWN_MAGE)
                {
                    time_t now = time(NULL);

                    if (firstMageCooldown > now)
                        events.ScheduleEvent(EVENT_SUMMON_MAGE, (firstMageCooldown - now) * IN_MILLISECONDS);
                    else
                        events.ScheduleEvent(EVENT_SUMMON_MAGE, 1);
                }
                else if (action == ACTION_SPAWN_ALL_ADDS)
                {
                    events.ScheduleEvent(EVENT_ADDS, 12000);
                    events.ScheduleEvent(EVENT_CHECK_RIFLEMAN, 13000);
                    events.ScheduleEvent(EVENT_CHECK_MORTAR, 13000);

                    if (Is25ManRaid())
                        controller.SummonCreatures(SLOT_MAGE_1, SLOT_MORTAR_4);
                    else
                    {
                        controller.SummonCreatures(SLOT_MAGE_1, SLOT_MAGE_2);
                        controller.SummonCreatures(SLOT_MORTAR_1, SLOT_MORTAR_2);
                        controller.SummonCreatures(SLOT_RIFLEMAN_1, SLOT_RIFLEMAN_4);
                    }
                }
                else if (action == ACTION_EXIT_SHIP)
                {
                    Position pos;
                    pos.Relocate(MuradinExitPath[MuradinExitPathSize - 1].x, MuradinExitPath[MuradinExitPathSize - 1].y, MuradinExitPath[MuradinExitPathSize - 1].z);
                    me->GetMotionMaster()->MovePoint(EVENT_CHARGE_PREPATH, pos, false);

                    Movement::PointsArray path(MuradinExitPath, MuradinExitPath + MuradinExitPathSize);

                    Movement::MoveSplineInit init(me);
                    init.DisableTransportPathTransformations();
                    init.MovebyPath(path, 0);
                    init.Launch();

                    me->DespawnOrUnsummon(18000);
                }
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == ACTION_CLEAR_SLOT)
                {
                    controller.ClearSlot(PassengerSlots(data));

                    if (data == SLOT_FREEZE_MAGE)
                        events.ScheduleEvent(EVENT_SUMMON_MAGE, urand(30000, 33500));
                }
            }

            void sGossipSelect(Player* /*player*/, uint32 /*sender*/, uint32 /*action*/) override
            {
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

                if (Transport* myTransport = me->GetTransport())
                    if (MOTransport* transport = myTransport->ToMOTransport())
                        transport->EnableMovement(true);

                events.SetPhase(PHASE_INTRO);
                events.ScheduleEvent(EVENT_INTRO_A_1, 5000);
                events.ScheduleEvent(EVENT_INTRO_A_2, 10000, 0, PHASE_INTRO);
                events.ScheduleEvent(EVENT_INTRO_SUMMON_ORGRIMS_HAMMER, 28000, 0, PHASE_INTRO);
                events.ScheduleEvent(EVENT_INTRO_A_3, 33000, 0, PHASE_INTRO);
                events.ScheduleEvent(EVENT_INTRO_A_4, 39000, 0, PHASE_INTRO);
                events.ScheduleEvent(EVENT_INTRO_A_5, 45000, 0, PHASE_INTRO);
            }

            bool CanAIAttack(Unit const* target) const override
            {
                return target->GetTransport() == me->GetTransport() && !target->HasAura(SPELL_ROCKET_PACK);
            }

            void EnterCombat(Unit* /*target*/) override
            {
                events.SetPhase(PHASE_COMBAT);
                DoCast(me, instance->GetOwnerTeam() == ALLIANCE ? SPELL_FRIENDLY_BOSS_DAMAGE_MOD : SPELL_MELEE_TARGETING_ON_SKYBREAKER, true);
                events.ScheduleEvent(EVENT_CLEAVE, urand(2000, 10000));
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->HealthBelowPctDamaged(65, damage) && me->HasAura(SPELL_TASTE_OF_BLOOD))
                    DoCast(me, SPELL_TASTE_OF_BLOOD, true);

                if (damage >= me->GetHealth())
                    damage = me->GetHealth() - 1;
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim() && !events.IsInPhase(PHASE_INTRO) && instance->GetBossState(DATA_ICECROWN_GUNSHIP_BATTLE) != IN_PROGRESS)
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_INTRO_A_1:
                            Talk(SAY_MURADIN_INTRO_1);
                            break;
                        case EVENT_INTRO_A_2:
                            Talk(SAY_MURADIN_INTRO_2);
                            break;
                        case EVENT_INTRO_SUMMON_ORGRIMS_HAMMER:
                            sTransportMgr->CreateMOTransport(GO_ORGRIMS_HAMMER_A, 0, me->GetMap());
                            break;
                        case EVENT_INTRO_A_3:
                            Talk(SAY_MURADIN_INTRO_3);
                            break;
                        case EVENT_INTRO_A_4:
                            Talk(SAY_MURADIN_INTRO_4);
                            break;
                        case EVENT_INTRO_A_5:
                            Talk(SAY_MURADIN_INTRO_5);
                            break;
                        case EVENT_INTRO_A_6:
                            {
                                if (Creature* saurfang = me->FindNearestCreature(NPC_IGB_HIGH_OVERLORD_SAURFANG, 100.f))
                                    saurfang->AI()->Talk(SAY_SAURFANG_INTRO_A);
                            }
                            break;
                        case EVENT_INTRO_A_7:
                            Talk(SAY_MURADIN_INTRO_7);
                            break;
                        case EVENT_KEEP_PLAYER_IN_COMBAT:
                            {
                                if (instance->GetBossState(DATA_ICECROWN_GUNSHIP_BATTLE) == IN_PROGRESS)
                                {
                                    instance->DoCastSpellOnPlayers(SPELL_LOCK_PLAYERS_AND_TAP_CHEST);
                                    events.ScheduleEvent(EVENT_KEEP_PLAYER_IN_COMBAT, urand(5000, 8000));
                                }
                            }
                            break;
                        case EVENT_SUMMON_MAGE:
                            Talk(SAY_MURADIN_SORCERERS);
                            controller.SummonCreatures(SLOT_FREEZE_MAGE, SLOT_FREEZE_MAGE);
                            break;
                        case EVENT_ADDS:
                            {
                                Talk(SAY_MURADIN_ENTER_ORGRIMMS_HAMMER);
                                controller.SummonCreatures(SLOT_MAGE_1, SLOT_MAGE_2);
                                controller.SummonCreatures(SLOT_MARINE_1, Is25ManRaid() ? SLOT_MARINE_4 : SLOT_MARINE_2);
                                controller.SummonCreatures(SLOT_SERGEANT_1, Is25ManRaid() ? SLOT_SERGEANT_2 : SLOT_SERGEANT_1);

                                if (Transport* skybreaker = me->GetTransport())
                                    skybreaker->SummonPassenger(NPC_TELEPORT_PORTAL, SkybreakerTeleportPortal, TEMPSUMMON_TIMED_DESPAWN, NULL, 21000);

                                if (Transport* orgrimsHammer = HashMapHolder<Transport>::Find(instance->GetGuidData(DATA_ICECROWN_GUNSHIP_BATTLE)))
                                    orgrimsHammer->SummonPassenger(NPC_TELEPORT_EXIT, OrgrimsHammerTeleportExit, TEMPSUMMON_TIMED_DESPAWN, NULL, 23000);

                                events.ScheduleEvent(EVENT_ADDS_BOARD_YELL, 6000);
                                events.ScheduleEvent(EVENT_ADDS, 60000);
                            }
                            break;
                        case EVENT_ADDS_BOARD_YELL:
                            {
                                if (Creature* saurfang = me->FindNearestCreature(NPC_IGB_HIGH_OVERLORD_SAURFANG, 200.f))
                                    saurfang->AI()->Talk(SAY_SAURFANG_BOARD);
                            }
                            break;
                        case EVENT_CHECK_RIFLEMAN:
                            {
                                if (controller.SummonCreatures(SLOT_RIFLEMAN_1, Is25ManRaid() ? SLOT_RIFLEMAN_8 : SLOT_RIFLEMAN_4))
                                {
                                    if (riflemanYellCooldown < time(NULL))
                                    {
                                        Talk(SAY_MURADIN_RIFLEMAN);
                                        riflemanYellCooldown = time(NULL) + 5;
                                    }
                                }

                                events.ScheduleEvent(EVENT_CHECK_RIFLEMAN, 1000);
                            }
                            break;
                        case EVENT_CHECK_MORTAR:
                            {
                                if (controller.SummonCreatures(SLOT_MORTAR_1, Is25ManRaid() ? SLOT_MORTAR_4 : SLOT_MORTAR_2))
                                {
                                    if (mortarYellCooldown < time(NULL))
                                    {
                                        Talk(SAY_MURADIN_MORTAR);
                                        mortarYellCooldown = time(NULL) + 5;
                                    }
                                }

                                events.ScheduleEvent(EVENT_CHECK_MORTAR, 1000);
                            }
                            break;
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_CLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, urand(2000, 10000));
                            break;
                    }
                }

                if (me->IsWithinMeleeRange(me->GetVictim()))
                    DoMeleeAttackIfReady();
                else if (me->isAttackReady())
                {
                    DoCastVictim(SPELL_RENDING_THROW);
                    me->resetAttackTimer();
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_gunship_zafod_boombox : public CreatureScript
{
    public:
        npc_gunship_zafod_boombox() : CreatureScript("npc_gunship_zafod_boombox") { }

    private:
        struct creature_script_impl : public gunship_npc_AI
        {
            creature_script_impl(Creature* creature) : gunship_npc_AI(creature) { }

            void Reset() override
            {
                me->SetReactState(REACT_PASSIVE);
            }

            void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
            {
                player->AddItem(ITEM_GOBLIN_ROCKET_PACK, 1);
                player->PlayerTalkClass->SendCloseGossip();
            }

            void UpdateAI(uint32 /*diff*/) override
            {
                UpdateVictim();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

struct npc_gunship_boarding_addAI : public gunship_npc_AI
{
    npc_gunship_boarding_addAI(Creature* creature) : gunship_npc_AI(creature)
    {
        me->SetCombatDistance(80.f);
        usedDesperateResolve = false;
    }

    bool usedDesperateResolve;

    void SetData(uint32 type, uint32 data) override
    {
        // detach from captain
        if (type == ACTION_SET_SLOT)
        {
            SetSlotInfo(data);

            me->SetReactState(REACT_PASSIVE);

            me->m_Events.AddEvent(new DelayedMovementEvent(me, m_slot->TargetPosition), me->m_Events.CalculateTime(3000 * (m_index - SLOT_MARINE_1)));

            if (Creature* captain = me->FindNearestCreature(m_instance->GetOwnerTeam() == HORDE ? NPC_IGB_MURADIN_BRONZEBEARD : NPC_IGB_HIGH_OVERLORD_SAURFANG, 200.f))
                captain->AI()->SetData(ACTION_CLEAR_SLOT, m_index);
        }
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == EVENT_CHARGE_PREPATH && m_slot)
        {
            Transport* enemyTransport = HashMapHolder<Transport>::Find(m_instance->GetGuidData(DATA_ICECROWN_GUNSHIP_BATTLE));
            Transport* myTransport = me->GetTransport();

            if (!myTransport || !enemyTransport)
                return;

            const Position& enemyTransportTelePos = m_instance->GetOwnerTeam() == HORDE ? OrgrimsHammerTeleportExit : SkybreakerTeleportExit;

            float x, y, z, o;
            enemyTransportTelePos.GetPosition(x, y, z, o);
            enemyTransport->CalculatePassengerPosition(x, y, z, &o);

            float angle = frand(0, float(M_PI) * 2.f);
            x += 2.f * std::cos(angle);
            y += 2.f * std::sin(angle);

            me->SetHomePosition(x, y, z, o);
            enemyTransport->CalculatePassengerOffset(x, y, z, &o);
            me->SetTransportHomePosition(x, y, z, o);

            me->ExitTransport();
            me->EnterTransport(enemyTransport);

            me->m_Events.AddEvent(new BattleExperienceEvent(me), me->m_Events.CalculateTime(BattleExperienceEvent::ExperiencedTimes[0]));
            DoCast(me, SPELL_BATTLE_EXPERIENCE, true);
            DoCast(me, SPELL_TELEPORT_TO_ENEMY_SHIP, true);
            DoCast(me, m_instance->GetOwnerTeam() == HORDE ? SPELL_MELEE_TARGETING_ON_ORGRIMS_HAMMER : SPELL_MELEE_TARGETING_ON_SKYBREAKER, true);
            me->AddCreatureSpellCooldown(m_burningPitchId, 3000);
            me->SetReactState(REACT_AGGRESSIVE);
            me->SetInCombatWithZone();
        }
    }

    bool CanAIAttack(Unit const* target) const override
    {
        return target->GetTransport() == me->GetTransport();
    }

    bool HasAttackablePlayerNearby()
    {
        std::list<Player*> players;
        Trinity::UnitAuraCheck check(true, m_instance->GetOwnerTeam() == HORDE ? SPELL_ON_ORGRIMS_HAMMER_DECK : SPELL_ON_SKYBREAKER_DECK);
        Trinity::PlayerListSearcher<Trinity::UnitAuraCheck> searcher(me, players, check);
        Trinity::VisitAllNearbyObjects(me, 200.f, searcher);

        players.remove_if([this](Player* player)
        {
            return !me->_IsTargetAcceptable(player) || !me->CanStartAttack(player, true);
        });

        return !players.empty();
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
    {
        if (usedDesperateResolve)
            return;

        if (!me->HealthBelowPctDamaged(25, damage))
            return;

        usedDesperateResolve = true;
        DoCast(me, SPELL_DESPERATE_RESOLVE, true);
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (!SelectVictim())
        {
            TriggerBurningPitch();
            return;
        }

        if (!HasAttackablePlayerNearby())
            TriggerBurningPitch();

        DoMeleeAttackIfReady();
    }
};

class npc_gunship_boarding_leader : public CreatureScript
{
    public:
        npc_gunship_boarding_leader() : CreatureScript("npc_gunship_boarding_leader") { }

    private:
        struct creature_script_impl : public npc_gunship_boarding_addAI
        {
            creature_script_impl(Creature* creature) : npc_gunship_boarding_addAI(creature) { }

            EventMap events;

            void EnterCombat(Unit* target) override
            {
                npc_gunship_boarding_addAI::EnterCombat(target);
                events.ScheduleEvent(EVENT_BLADESTORM, urand(13000, 18000));
                events.ScheduleEvent(EVENT_WOUNDING_STRIKE, urand(8000, 10000));
            }

            void JustDied(Unit* killer) override
            {
                events.Reset();
                npc_gunship_boarding_addAI::JustDied(killer);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!SelectVictim())
                {
                    TriggerBurningPitch();
                    return;
                }

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING) || me->HasAura(SPELL_BLADESTORM))
                    return;

                if (!HasAttackablePlayerNearby())
                    TriggerBurningPitch();

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BLADESTORM:
                            DoCastAOE(SPELL_BLADESTORM);
                            events.ScheduleEvent(EVENT_BLADESTORM, urand(25000, 30000));
                            break;
                        case EVENT_WOUNDING_STRIKE:
                            DoCastVictim(SPELL_WOUNDING_STRIKE);
                            events.ScheduleEvent(EVENT_WOUNDING_STRIKE, urand(9000, 13000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_gunship_boarding_add : public CreatureScript
{
    public:
        npc_gunship_boarding_add() : CreatureScript("npc_gunship_boarding_add") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<npc_gunship_boarding_addAI>(creature);
        }
};

class npc_gunship_gunner : public CreatureScript
{
    public:
        npc_gunship_gunner() : CreatureScript("npc_gunship_gunner") { }

    private:
        struct creature_script_impl : public gunship_npc_AI
        {
            creature_script_impl(Creature* creature) : gunship_npc_AI(creature) { }

            enum
            {
                EVENT_SHOOT = 1,
            };

            EventMap events;

            void InitializeAI()
            {
                Reset();
                me->SetCombatDistance(200.f);
            }

            void MovementInform(uint32 type, uint32 pointId) override
            {
                gunship_npc_AI::MovementInform(type, pointId);

                if (type == POINT_MOTION_TYPE && pointId == EVENT_CHARGE_PREPATH)
                {
                    me->SetControlled(true, UNIT_STATE_ROOT);
                    events.ScheduleEvent(EVENT_SHOOT, 0);
                }
            }

            bool CanAIAttack(Unit const* target) const override
            {
                return target->GetTransport() == me->GetTransport() || target->GetTypeId() == TYPEID_PLAYER;
            }

            void AttackStart(Unit* target) override
            {
                me->Attack(target, false);
            }

            void JustDied(Unit* killer) override
            {
                events.Reset();
                gunship_npc_AI::JustDied(killer);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!SelectVictim())
                {
                    TriggerBurningPitch();
                    return;
                }

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_SHOOT)
                {
                    DoCastVictim(me->GetEntry() == NPC_SKYBREAKER_RIFLEMAN ? SPELL_SHOOT : SPELL_HURL_AXE);
                    events.ScheduleEvent(EVENT_SHOOT, 2500);
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_gunship_rocketeer : public CreatureScript
{
    public:
        npc_gunship_rocketeer() : CreatureScript("npc_gunship_rocketeer") { }

    private:
        struct creature_script_impl : public gunship_npc_AI
        {
            creature_script_impl(Creature* creature) : gunship_npc_AI(creature)
            {
                creature->SetCombatDistance(200.f);
            }

            void MovementInform(uint32 type, uint32 pointId) override
            {
                gunship_npc_AI::MovementInform(type, pointId);

                if (type == POINT_MOTION_TYPE && pointId == EVENT_CHARGE_PREPATH)
                    me->SetControlled(true, UNIT_STATE_ROOT);
            }

            bool CanAIAttack(Unit const* target) const override
            {
                return target->GetTransport() == me->GetTransport() || target->GetTypeId() == TYPEID_PLAYER;
            }

            void UpdateAI(uint32 /*diff*/) override
            {
                if (!SelectVictim())
                    return;

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                uint32 spellId = me->GetEntry() == NPC_SKYBREAKER_MORTAR_SOLDIER ? SPELL_ROCKET_ARTILLERY_A : SPELL_ROCKET_ARTILLERY_H;
                if (me->HasSpellCooldown(spellId))
                    return;

                DoCastAOE(spellId, true);
                me->AddCreatureSpellCooldown(spellId, 9000);
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_gunship_mage : public CreatureScript
{
    public:
        npc_gunship_mage() : CreatureScript("npc_gunship_mage") { }

    private:
        struct creature_script_impl : public gunship_npc_AI
        {
            creature_script_impl(Creature* creature) : gunship_npc_AI(creature)
            {
                me->SetReactState(REACT_PASSIVE);
            }

            void EnterEvadeMode() override
            {
                ScriptedAI::EnterEvadeMode();
            }

            void MovementInform(uint32 type, uint32 pointId) override
            {
                if (type != POINT_MOTION_TYPE)
                    return;

                if (pointId == EVENT_CHARGE_PREPATH && m_slot)
                {
                    SlotInfo const* slots = m_instance->GetOwnerTeam() == HORDE ? SkybreakerSlotInfo : OrgrimsHammerSlotInfo;
                    me->SetFacingTo(slots[m_index].TargetPosition.GetOrientation());

                    switch (m_index)
                    {
                        case SLOT_FREEZE_MAGE:
                            DoCastAOE(SPELL_BELOW_ZERO);
                            break;
                        case SLOT_MAGE_1:
                        case SLOT_MAGE_2:
                            DoCastAOE(SPELL_SHADOW_CHANNELING);
                            break;
                    }

                    me->SetControlled(true, UNIT_STATE_ROOT);
                }
            }

            bool CanAIAttack(Unit const* /*target*/) const override
            {
                return true;
            }

            void UpdateAI(uint32 /*diff*/) override
            {
                UpdateVictim();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class spell_gunship_rocket_pack : public SpellScriptLoader
{
    public:
        spell_gunship_rocket_pack() : SpellScriptLoader("spell_gunship_rocket_pack") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandlePeriodic(AuraEffect const* /*aurEff*/)
            {
                if (GetTarget()->movespline->Finalized())
                    Remove(AURA_REMOVE_BY_EXPIRE);
            }

            void HandleRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                SpellInfo const* damageInfo = sSpellMgr->GetSpellInfo(SPELL_ROCKET_PACK_DAMAGE);
                GetTarget()->CastCustomSpell(SPELL_ROCKET_PACK_DAMAGE, SPELLVALUE_BASE_POINT0, 2 * (damageInfo->Effects[EFFECT_0].CalcValue() + aurEff->GetTickNumber() * aurEff->GetAmplitude()), NULL, TRIGGERED_FULL_MASK);
                GetTarget()->CastSpell(NULL, SPELL_ROCKET_BURST, TRIGGERED_FULL_MASK);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::HandleRemove, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_gunship_rocket_pack_useable : public SpellScriptLoader
{
    public:
        spell_gunship_rocket_pack_useable() : SpellScriptLoader("spell_gunship_rocket_pack_useable") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            bool Load() override
            {
                return GetOwner()->GetInstanceScript() != nullptr;
            }

            bool CheckAreaTarget(Unit* target)
            {
                return target->GetTypeId() == TYPEID_PLAYER && GetOwner()->GetInstanceScript()->GetBossState(DATA_ICECROWN_GUNSHIP_BATTLE) != DONE;
            }

            void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Creature* owner = GetOwner()->ToCreature())
                    if (Player* target = GetTarget()->ToPlayer())
                        if (target->HasItemCount(ITEM_GOBLIN_ROCKET_PACK, 1))
                            sCreatureTextMgr->SendChat(owner, SAY_ZAFOD_ROCKET_PACK_ACTIVE, target->GetGUID(), CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL, 0, TEAM_OTHER, false, target);
            }

            void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Creature* owner = GetOwner()->ToCreature())
                    if (Player* target = GetTarget()->ToPlayer())
                        if (target->HasItemCount(ITEM_GOBLIN_ROCKET_PACK, 1))
                            sCreatureTextMgr->SendChat(owner, SAY_ZAFOD_ROCKET_PACK_DISABLED, target->GetGUID(), CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL, 0, TEAM_OTHER, false, target);
            }

            void Register() override
            {
                DoCheckAreaTarget += AuraCheckAreaTargetFn(aura_script_impl::CheckAreaTarget);
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::HandleApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_gunship_on_gunship_deck : public SpellScriptLoader
{
    public:
        spell_gunship_on_gunship_deck() : SpellScriptLoader("spell_gunship_on_gunship_deck") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            bool CheckAreaTarget(Unit* unit)
            {
                return unit->GetTypeId() == TYPEID_PLAYER;
            }

            void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (InstanceScript* instance = GetOwner()->GetInstanceScript())
                    if (GetSpellInfo()->Id == uint32(instance->GetOwnerTeam() == HORDE ? SPELL_ON_SKYBREAKER_DECK : SPELL_ON_ORGRIMS_HAMMER_DECK))
                        if (Creature* gunship = GetOwner()->FindNearestCreature(instance->GetOwnerTeam() == HORDE ? NPC_ORGRIMS_HAMMER : NPC_THE_SKYBREAKER, 200.f))
                            gunship->AI()->SetGUID(GetTarget()->GetGUID(), ACTION_SHIP_VISITS);
            }

            void Register() override
            {
                DoCheckAreaTarget += AuraCheckAreaTargetFn(aura_script_impl::CheckAreaTarget);
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::HandleApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_gunship_heat_drain : public SpellScriptLoader
{
    public:
        spell_gunship_heat_drain() : SpellScriptLoader("spell_gunship_heat_drain") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandlePeriodicTick(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();
                GetTarget()->CastSpell(GetTarget(), GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, TriggerCastFlags(TRIGGERED_FULL_MASK & ~TRIGGERED_IGNORE_POWER_AND_REAGENT_COST));
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_gunship_cannon_blast : public SpellScriptLoader
{
    public:
        spell_gunship_cannon_blast() : SpellScriptLoader("spell_gunship_cannon_blast") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            bool Load() override
            {
                return GetCaster()->GetTypeId() == TYPEID_UNIT;
            }

            void CheckEnergy()
            {
                if (GetCaster()->GetPower(POWER_ENERGY) >= 100)
                {
                    GetCaster()->CastSpell(GetCaster(), SPELL_OVERHEAT, false);

                    if (Vehicle* vehicle = GetCaster()->GetVehicleKit())
                        if (Unit* passenger = vehicle->GetPassenger(0))
                            sCreatureTextMgr->SendChat(GetCaster()->ToCreature(), SAY_OVERHEAT, passenger->GetGUID());
                }
            }

            void Register() override
            {
                AfterHit += SpellHitFn(spell_script_impl::CheckEnergy);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_gunship_incinerating_blast : public SpellScriptLoader
{
    public:
        spell_gunship_incinerating_blast() : SpellScriptLoader("spell_gunship_incinerating_blast") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl()
            {
                _energyLeft = 0;
            }

        private:
            void StoreEnergy()
            {
                _energyLeft = GetCaster()->GetPower(POWER_ENERGY) - 10;
            }

            void RemoveEnergy()
            {
                GetCaster()->SetPower(POWER_ENERGY, 0);
            }

            void CalculateDamage(SpellEffIndex /*effIndex*/)
            {
                SetEffectValue(GetEffectValue() + _energyLeft * _energyLeft * 8);
            }

            void Register() override
            {
                OnCast += SpellCastFn(spell_script_impl::StoreEnergy);
                AfterCast += SpellCastFn(spell_script_impl::RemoveEnergy);
                OnEffectLaunchTarget += SpellEffectFn(spell_script_impl::CalculateDamage, EFFECT_1, SPELL_EFFECT_SCHOOL_DAMAGE);
            }

            uint32 _energyLeft;
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_gunship_overheat : public SpellScriptLoader
{
    public:
        spell_gunship_overheat() : SpellScriptLoader("spell_gunship_overheat") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            bool Load() override
            {
                if (GetAura()->GetType() != UNIT_AURA_TYPE)
                    return false;

                return GetUnitOwner()->IsVehicle();
            }

            void SendClientControl(uint8 value)
            {
                if (Vehicle* vehicle = GetUnitOwner()->GetVehicleKit())
                {
                    if (Unit* passenger = vehicle->GetPassenger(0))
                    {
                        if (Player* player = passenger->ToPlayer())
                        {
                            WorldPacket data(SMSG_CLIENT_CONTROL_UPDATE, GetUnitOwner()->GetPackGUID().size() + 1);
                            data << GetUnitOwner()->GetPackGUID();
                            data << uint8(value);
                            player->GetSession()->SendPacket(&data);
                        }
                    }
                }
            }

            void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                SendClientControl(0);
            }

            void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                SendClientControl(1);

                if (Unit* target = GetTarget())
                    target->SetPower(target->getPowerType(), 0);
            }

            void HandlePeriodicTick(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();
                GetTarget()->CastSpell(GetTarget(), GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, TriggerCastFlags(TRIGGERED_FULL_MASK & ~TRIGGERED_IGNORE_POWER_AND_REAGENT_COST));
            }

            void Register() override
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::HandleApply, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::HandleRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_gunship_below_zero : public SpellScriptLoader
{
    public:
        spell_gunship_below_zero() : SpellScriptLoader("spell_gunship_below_zero") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void RemovePassengers()
            {
                GetHitUnit()->CastSpell(GetHitUnit(), SPELL_EJECT_ALL_PASSENGERS_BELOW_ZERO, TRIGGERED_FULL_MASK);
            }

            void Register() override
            {
                BeforeHit += SpellHitFn(spell_script_impl::RemovePassengers);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    target->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
            }

            void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    target->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
            }

            void Register() override
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::HandleApply, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::HandleRemove, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_gunship_teleport_to_enemy_ship : public SpellScriptLoader
{
    public:
        spell_gunship_teleport_to_enemy_ship() : SpellScriptLoader("spell_gunship_teleport_to_enemy_ship") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void RelocateTransportOffset(SpellEffIndex /*effIndex*/)
            {
                WorldLocation const* dest = GetHitDest();
                Unit* target = GetHitUnit();

                if (!dest || !target || !target->GetTransport())
                    return;

                float x, y, z, o;
                dest->GetPosition(x, y, z, o);
                target->GetTransport()->CalculatePassengerOffset(x, y, z, &o);
                target->m_movementInfo.transport.pos.Relocate(x, y, z, o);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::RelocateTransportOffset, EFFECT_0, SPELL_EFFECT_TELEPORT_UNITS);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_gunship_burning_pitch_selector : public SpellScriptLoader
{
    public:
        spell_gunship_burning_pitch_selector() : SpellScriptLoader("spell_gunship_burning_pitch_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void FilterTargets(WorldObjectList& targets)
            {
                uint32 team = HORDE;
                if (InstanceScript* instance = GetCaster()->GetInstanceScript())
                    team = instance->GetOwnerTeam();

                targets.remove_if([team](WorldObject* target) -> bool
                {
                    if (Transport* transport = target->GetTransport())
                        return transport->GetEntry() != uint32(team == HORDE ? GO_ORGRIMS_HAMMER_H : GO_THE_SKYBREAKER_A);

                    return true;
                });

                if (!targets.empty())
                {
                    WorldObject* target = Trinity::Containers::SelectRandomContainerElement(targets);
                    targets.clear();
                    targets.push_back(target);
                }
            }

            void HandleDummy(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                GetCaster()->CastSpell(GetHitUnit(), uint32(GetEffectValue()), TRIGGERED_NONE);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_gunship_burning_pitch : public SpellScriptLoader
{
    public:
        spell_gunship_burning_pitch() : SpellScriptLoader("spell_gunship_burning_pitch") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleDummy(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                GetCaster()->CastCustomSpell(uint32(GetEffectValue()), SPELLVALUE_BASE_POINT0, 8000, NULL, TRIGGERED_FULL_MASK);
                GetHitUnit()->CastSpell(GetHitUnit(), SPELL_BURNING_PITCH, TRIGGERED_FULL_MASK);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_gunship_rocket_artillery : public SpellScriptLoader
{
    public:
        spell_gunship_rocket_artillery() : SpellScriptLoader("spell_gunship_rocket_artillery") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void SelectRandomTarget(WorldObjectList& targets)
            {
                if (!targets.empty())
                {
                    WorldObject* target = Trinity::Containers::SelectRandomContainerElement(targets);
                    targets.clear();
                    targets.push_back(target);
                }
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                GetCaster()->CastSpell(GetHitUnit(), uint32(GetEffectValue()), TRIGGERED_NONE);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::SelectRandomTarget, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_gunship_rocket_artillery_explosion : public SpellScriptLoader
{
    public:
        spell_gunship_rocket_artillery_explosion() : SpellScriptLoader("spell_gunship_rocket_artillery_explosion") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void DamageGunship(SpellEffIndex /*effIndex*/)
            {
                if (InstanceScript* instance = GetCaster()->GetInstanceScript())
                    GetCaster()->CastCustomSpell(instance->GetOwnerTeam() == HORDE ? SPELL_BURNING_PITCH_DAMAGE_A : SPELL_BURNING_PITCH_DAMAGE_H, SPELLVALUE_BASE_POINT0, 5000, NULL, TRIGGERED_FULL_MASK);
            }

            void HandleTriggerSpellLaunch(SpellEffIndex effIndex)
            {
                if (Unit* caster = GetCaster())
                {
                    WorldLocation* loc = GetHitDest();
                    caster->CastSpell(loc->GetPositionX(), loc->GetPositionY(), loc->GetPositionZ(), GetSpellInfo()->Effects[effIndex].TriggerSpell, true);
                }
            }

            void HandleTriggerSpellHit(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
            }

            void Register() override
            {
                OnEffectHit += SpellEffectFn(spell_script_impl::DamageGunship, EFFECT_0, SPELL_EFFECT_TRIGGER_MISSILE);
                OnEffectLaunch += SpellEffectFn(spell_script_impl::HandleTriggerSpellLaunch, EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
                OnEffectHit += SpellEffectFn(spell_script_impl::HandleTriggerSpellHit, EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_gunship_gunship_fall_teleport : public SpellScriptLoader
{
    public:
        spell_gunship_gunship_fall_teleport() : SpellScriptLoader("spell_gunship_gunship_fall_teleport") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            bool Load() override
            {
                return GetCaster()->GetInstanceScript() != nullptr;
            }

            void SelectTransport(WorldObject*& target)
            {
                if (InstanceScript* instance = target->GetInstanceScript())
                    target = HashMapHolder<Transport>::Find(instance->GetGuidData(DATA_ICECROWN_GUNSHIP_BATTLE));
            }

            void RelocateDest(SpellEffIndex /*effIndex*/)
            {
                if (GetCaster()->GetInstanceScript()->GetOwnerTeam() == HORDE)
                    GetHitDest()->RelocateOffset({ 0.f, 0.f, 36.f, 0.f });
                else
                    GetHitDest()->RelocateOffset({ 0.f, 0.f, 21.f, 0.f });
            }

            void Register() override
            {
                OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_script_impl::SelectTransport, EFFECT_0, TARGET_DEST_NEARBY_ENTRY);
                OnEffectLaunch += SpellEffectFn(spell_script_impl::RelocateDest, EFFECT_0, SPELL_EFFECT_TELEPORT_UNITS);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_gunship_check_for_players : public SpellScriptLoader
{
    public:
        spell_gunship_check_for_players() : SpellScriptLoader("spell_gunship_check_for_players") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl()
            {
                _playerCount = 0;
            }

        private:
            bool Load() override
            {
                return GetCaster()->GetTypeId() == TYPEID_UNIT;
            }

            void CountTargets(WorldObjectList& targets)
            {
                _playerCount = targets.size();
            }

            void TriggerWipe()
            {
                if (!_playerCount)
                    GetCaster()->ToCreature()->AI()->JustDied(NULL);
            }

            void TeleportPlayer(SpellEffIndex /*effIndex*/)
            {
                if (GetHitUnit()->GetPositionZ() < GetCaster()->GetPositionZ() - 10.f)
                    GetHitUnit()->CastSpell(GetHitUnit(), SPELL_GUNSHIP_FALL_TELEPORT, TRIGGERED_FULL_MASK);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::CountTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                AfterCast += SpellCastFn(spell_script_impl::TriggerWipe);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TeleportPlayer, EFFECT_0, SPELL_EFFECT_DUMMY);
            }

            uint32 _playerCount;
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_gunship_teleport_players_on_victory : public SpellScriptLoader
{
    public:
        spell_gunship_teleport_players_on_victory() : SpellScriptLoader("spell_gunship_teleport_players_on_victory") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            bool Load() override
            {
                return GetCaster()->GetInstanceScript() != nullptr;
            }

            void FilterTargets(WorldObjectList& targets)
            {
                InstanceScript* instance = GetCaster()->GetInstanceScript();
                targets.remove_if([instance](WorldObject* target) -> bool
                {
                    return target->GetTransGUID() != instance->GetGuidData(DATA_ENEMY_GUNSHIP);
                });
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_1, TARGET_UNIT_DEST_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class achievement_im_on_a_boat : public AchievementCriteriaScript
{
    public:
        achievement_im_on_a_boat() : AchievementCriteriaScript("achievement_im_on_a_boat") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            return target->GetAI() && target->GetAI()->GetData(ACTION_SHIP_VISITS) <= 2;
        }
};

void AddSC_boss_icecrown_gunship_battle()
{
    new npc_gunship();
    new npc_gunship_high_overlord_saurfang();
    new npc_gunship_muradin_bronzebeard();
    new npc_gunship_zafod_boombox();
    new npc_gunship_boarding_leader();
    new npc_gunship_boarding_add();
    new npc_gunship_gunner();
    new npc_gunship_rocketeer();
    new npc_gunship_mage();

    new spell_gunship_rocket_pack();
    new spell_gunship_rocket_pack_useable();
    new spell_gunship_on_gunship_deck();
    new spell_gunship_heat_drain();
    new spell_gunship_cannon_blast();
    new spell_gunship_incinerating_blast();
    new spell_gunship_overheat();
    new spell_gunship_below_zero();
    new spell_gunship_teleport_to_enemy_ship();
    new spell_gunship_burning_pitch_selector();
    new spell_gunship_burning_pitch();
    new spell_gunship_rocket_artillery();
    new spell_gunship_rocket_artillery_explosion();
    new spell_gunship_gunship_fall_teleport();
    new spell_gunship_check_for_players();
    new spell_gunship_teleport_players_on_victory();

    new achievement_im_on_a_boat();
}

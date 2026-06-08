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

#include "ScriptMgr.h"
#include "CreatureTextMgr.h"
#include "icecrown_citadel.h"
#include "ObjectVisitors.hpp"

enum Texts
{
    // The Lich King
    SAY_LK_INTRO_1                      = 0,
    SAY_LK_INTRO_2                      = 1,
    SAY_LK_INTRO_3                      = 2,
    SAY_LK_REMORSELESS_WINTER           = 4,
    SAY_LK_QUAKE                        = 5,
    SAY_LK_SUMMON_VALKYR                = 6,
    SAY_LK_HARVEST_SOUL                 = 7,
    SAY_LK_FROSTMOURNE_ESCAPE           = 8,    // not said on heroic
    SAY_LK_FROSTMOURNE_KILL             = 9,    // not said on heroic
    SAY_LK_KILL                         = 10,
    SAY_LK_BERSERK                      = 11,
    EMOTE_DEFILE_WARNING                = 12,
    EMOTE_NECROTIC_PLAGUE_WARNING       = 13,
    SAY_LK_OUTRO_1                      = 14,
    SAY_LK_OUTRO_2                      = 15,
    SAY_LK_OUTRO_3                      = 16,
    SAY_LK_OUTRO_4                      = 17,
    SAY_LK_OUTRO_5                      = 18,
    SAY_LK_OUTRO_6                      = 19,
    SAY_LK_OUTRO_7                      = 20,
    SAY_LK_OUTRO_8                      = 21,

    // Highlord Tirion Fordring
    SAY_TIRION_INTRO_1                  = 0,
    SAY_TIRION_INTRO_2                  = 1,
    SAY_TIRION_OUTRO_1                  = 2,
    SAY_TIRION_OUTRO_2                  = 3,

    // Terenas Menethil (outro)
    SAY_TERENAS_OUTRO_1                 = 0,
    SAY_TERENAS_OUTRO_2                 = 1,

    // Terenas Menethil (Frostmourne)
    SAY_TERENAS_INTRO_1                 = 0,
    SAY_TERENAS_INTRO_2                 = 1,
    SAY_TERENAS_INTRO_3                 = 2,
};

enum Spells
{
    // The Lich King
    SPELL_PLAGUE_AVOIDANCE              = 72846,    // raging spirits also get it
    SPELL_EMOTE_SIT_NO_SHEATH           = 73220,
    SPELL_BOSS_HITTIN_YA                = 73878,
    SPELL_EMOTE_SHOUT_NO_SHEATH         = 73213,
    SPELL_ICE_LOCK                      = 71614,

    // Phase 1
    SPELL_SUMMON_SHAMBLING_HORROR       = 70372,
    SPELL_RISEN_WITCH_DOCTOR_SPAWN      = 69639,
    SPELL_SUMMON_DRUDGE_GHOULS          = 70358,
    SPELL_INFEST                        = 70541,
    SPELL_NECROTIC_PLAGUE               = 70337,
    SPELL_NECROTIC_PLAGUE_JUMP          = 70338,
    SPELL_PLAGUE_SIPHON                 = 74074,
    SPELL_SHADOW_TRAP                   = 73539,
    SPELL_SHADOW_TRAP_AURA              = 73525,
    SPELL_SHADOW_TRAP_KNOCKBACK         = 73529,

    // Phase Transition
    SPELL_REMORSELESS_WINTER_1          = 68981,
    SPELL_REMORSELESS_WINTER_2          = 72259,
    SPELL_PAIN_AND_SUFFERING            = 72133,
    SPELL_SUMMON_ICE_SPHERE             = 69104,
    SPELL_ICE_SPHERE                    = 69090,
    SPELL_ICE_BURST_TARGET_SEARCH       = 69109,
    SPELL_ICE_PULSE                     = 69091,
    SPELL_ICE_BURST                     = 69108,
    SPELL_RAGING_SPIRIT                 = 69200,
    SPELL_RAGING_SPIRIT_VISUAL          = 69197,
    SPELL_RAGING_SPIRIT_VISUAL_CLONE    = 69198,
    SPELL_SOUL_SHRIEK                   = 69242,
    SPELL_QUAKE                         = 72262,

    // Phase 2
    SPELL_DEFILE                        = 72762,
    SPELL_DEFILE_AURA                   = 72743,
    SPELL_DEFILE_GROW                   = 72756,
    SPELL_SUMMON_VALKYR                 = 69037,
    SPELL_SUMMON_VALKYR_PERIODIC        = 74361,
    SPELL_HARVEST_SOUL_VALKYR           = 68985,    // Val'kyr Shadowguard vehicle aura
    SPELL_SOUL_REAPER                   = 69409,
    SPELL_SOUL_REAPER_BUFF              = 69410,
    SPELL_WINGS_OF_THE_DAMNED           = 74352,
    SPELL_VALKYR_TARGET_SEARCH          = 69030,
    SPELL_CHARGE                        = 74399,    // cast on selected target
    SPELL_VALKYR_CARRY                  = 74445,    // removes unselectable flag
    SPELL_LIFE_SIPHON                   = 73488,
    SPELL_LIFE_SIPHON_HEAL              = 73489,
    SPELL_EJECT_ALL_PASSENGERS          = 68576,

    // Phase 3
    SPELL_VILE_SPIRITS                  = 70498,
    SPELL_VILE_SPIRIT_MOVE_SEARCH       = 70501,
    SPELL_VILE_SPIRIT_DAMAGE_SEARCH     = 70502,
    SPELL_SPIRIT_BURST                  = 70503,
    SPELL_HARVEST_SOUL                  = 68980,
    SPELL_HARVEST_SOULS                 = 73654,    // Heroic version, weird because it has all 4 difficulties just like above spell
    SPELL_HARVEST_SOUL_VEHICLE          = 68984,
    SPELL_HARVEST_SOUL_VISUAL           = 71372,
    SPELL_HARVEST_SOUL_TELEPORT         = 72546,
    SPELL_HARVEST_SOULS_TELEPORT        = 73655,
    SPELL_HARVEST_SOUL_TELEPORT_BACK    = 72597,
    SPELL_IN_FROSTMOURNE_ROOM           = 74276,
    SPELL_KILL_FROSTMOURNE_PLAYERS      = 75127,
    SPELL_HARVESTED_SOUL                = 72679,
    SPELL_TRIGGER_VILE_SPIRIT_HEROIC    = 73582,    /// @todo Cast every 3 seconds during Frostmourne phase, targets a Wicked Spirit amd activates it

    // Frostmourne
    SPELL_LIGHTS_FAVOR                  = 69382,
    SPELL_RESTORE_SOUL                  = 72595,
    SPELL_RESTORE_SOULS                 = 73650,    // Heroic
    SPELL_DARK_HUNGER                   = 69383,    // Passive proc healing
    SPELL_DARK_HUNGER_HEAL              = 69384,
    SPELL_DESTROY_SOUL                  = 74086,    // Used when Terenas Menethil dies
    SPELL_SOUL_RIP                      = 69397,    // Deals increasing damage
    SPELL_SOUL_RIP_DAMAGE               = 69398,
    SPELL_TERENAS_LOSES_INSIDE          = 72572,
    SPELL_SUMMON_SPIRIT_BOMB_1          = 73581,    // (Heroic)
    SPELL_SUMMON_SPIRIT_BOMB_2          = 74299,    // (Heroic)
    SPELL_EXPLOSION                     = 73576,    // Spirit Bomb (Heroic)
    SPELL_HARVEST_SOUL_DAMAGE_AURA      = 73655,

    // Outro
    SPELL_FURY_OF_FROSTMOURNE           = 72350,
    SPELL_FURY_OF_FROSTMOURNE_NO_REZ    = 72351,
    SPELL_EMOTE_QUESTION_NO_SHEATH      = 73330,
    SPELL_RAISE_DEAD                    = 71769,
    SPELL_LIGHTS_BLESSING               = 71797,
    SPELL_JUMP                          = 71809,
    SPELL_JUMP_TRIGGERED                = 71811,
    SPELL_JUMP_2                        = 72431,
    SPELL_SUMMON_BROKEN_FROSTMOURNE     = 74081,    // visual
    SPELL_SUMMON_BROKEN_FROSTMOURNE_2   = 72406,    // animation
    SPELL_SUMMON_BROKEN_FROSTMOURNE_3   = 73017,    // real summoned
    SPELL_BROKEN_FROSTMOURNE            = 72398,
    SPELL_BROKEN_FROSTMOURNE_KNOCK      = 72405,
    SPELL_SOUL_BARRAGE                  = 72305,
    SPELL_SUMMON_TERENAS                = 72420,
    SPELL_MASS_RESURRECTION             = 72429,
    SPELL_MASS_RESURRECTION_REAL        = 72423,
    SPELL_PLAY_MOVIE                    = 73159,

    // Shambling Horror
    SPELL_SHOCKWAVE                     = 72149,
    SPELL_ENRAGE                        = 72143,
    SPELL_FRENZY                        = 28747,
};

#define NECROTIC_PLAGUE_LK   RAID_MODE<int32>(70337, 73912, 73913, 73914)

#define NECROTIC_PLAGUE_PLR  RAID_MODE<int32>(70338, 73785, 73786, 73787)

#define REMORSELESS_WINTER_1 RAID_MODE<uint32>(68981, 74270, 74271, 74272)

#define REMORSELESS_WINTER_2 RAID_MODE<uint32>(72259, 74273, 74274, 74275)

#define SUMMON_VALKYR        RAID_MODE<uint32>(69037, 74361, 69037, 74361)

#define HARVEST_SOUL         RAID_MODE<uint32>(68980, 74325, 74296, 74297)

enum Events
{
    // The Lich King
    // intro events
    EVENT_INTRO_MOVE_1                  = 1,
    EVENT_INTRO_MOVE_2                  = 2,
    EVENT_INTRO_MOVE_3                  = 3,
    EVENT_INTRO_TALK_1                  = 4,
    EVENT_EMOTE_CAST_SHOUT              = 5,
    EVENT_INTRO_EMOTE_1                 = 6,
    EVENT_INTRO_CHARGE                  = 7,
    EVENT_INTRO_CAST_FREEZE             = 8,
    EVENT_FINISH_INTRO                  = 9,

    // combat events
    EVENT_SUMMON_SHAMBLING_HORROR       = 10,
    EVENT_SUMMON_DRUDGE_GHOUL           = 11,
    EVENT_INFEST                        = 12,
    EVENT_NECROTIC_PLAGUE               = 13,
    EVENT_SHADOW_TRAP                   = 14,   // heroic only
    EVENT_SOUL_REAPER                   = 15,
    EVENT_DEFILE                        = 16,
    EVENT_HARVEST_SOUL                  = 17,   // normal mode only
    EVENT_PAIN_AND_SUFFERING            = 18,
    EVENT_SUMMON_ICE_SPHERE             = 19,
    EVENT_SUMMON_RAGING_SPIRIT          = 20,
    EVENT_QUAKE                         = 21,
    EVENT_SUMMON_VALKYR                 = 22,
    EVENT_GRAB_PLAYER                   = 23,
    EVENT_MOVE_TO_DROP_POS              = 24,
    EVENT_LIFE_SIPHON                   = 25,   // heroic only
    EVENT_START_ATTACK                  = 26,
    EVENT_QUAKE_2                       = 27,
    EVENT_VILE_SPIRITS                  = 28,
    EVENT_HARVEST_SOULS                 = 29,   // heroic only
    EVENT_BERSERK                       = 30,
    EVENT_SOUL_RIP                      = 31,
    EVENT_DESTROY_SOUL                  = 32,
    EVENT_FROSTMOURNE_TALK_1            = 33,
    EVENT_FROSTMOURNE_TALK_2            = 34,
    EVENT_FROSTMOURNE_TALK_3            = 35,
    EVENT_TELEPORT_BACK                 = 36,
    EVENT_FROSTMOURNE_HEROIC            = 37,
    EVENT_OUTRO_TALK_1                  = 38,
    EVENT_OUTRO_TALK_2                  = 39,
    EVENT_OUTRO_EMOTE_TALK              = 40,
    EVENT_OUTRO_TALK_3                  = 41,
    EVENT_OUTRO_MOVE_CENTER             = 42,
    EVENT_OUTRO_TALK_4                  = 43,
    EVENT_OUTRO_RAISE_DEAD              = 44,
    EVENT_OUTRO_TALK_5                  = 45,
    EVENT_OUTRO_BLESS                   = 46,
    EVENT_OUTRO_REMOVE_ICE              = 47,
    EVENT_OUTRO_MOVE_1                  = 48,
    EVENT_OUTRO_JUMP                    = 49,
    EVENT_OUTRO_TALK_6                  = 50,
    EVENT_OUTRO_KNOCK_BACK              = 51,
    EVENT_OUTRO_SOUL_BARRAGE            = 52,
    EVENT_OUTRO_SUMMON_TERENAS          = 53,
    EVENT_OUTRO_TERENAS_TALK_1          = 54,
    EVENT_OUTRO_TERENAS_TALK_2          = 55,
    EVENT_OUTRO_TALK_7                  = 56,
    EVENT_OUTRO_TALK_8                  = 57,

    // Shambling Horror
    EVENT_SHOCKWAVE                     = 58,
    EVENT_ENRAGE                        = 59,

    // Raging Spirit
    EVENT_SOUL_SHRIEK                   = 60,

    // Strangulate Vehicle (Harvest Soul)
    EVENT_TELEPORT                      = 61,
    EVENT_MOVE_TO_LICH_KING             = 62,
    EVENT_DESPAWN_SELF                  = 63,
};

enum EventGroups
{
    EVENT_GROUP_VILE_SPIRITS            = 2,
};

enum EncounterActions
{
    ACTION_INTRO_MOVE_1                 = -1,
    ACTION_INTRO_TALK_1                 = -2,
    ACTION_INTRO_EMOTE_1                = -3,
    ACTION_EMOTE_CAST_SHOUT             = -4,
    ACTION_INTRO_CAST_FREEZE            = -5,
    ACTION_FINISH_INTRO                 = -6,
    ACTION_CONTINUE_INTRO               = -7,
    ACTION_START_ATTACK                 = -8,
    ACTION_OUTRO                        = -9,
    ACTION_PLAY_MUSIC                   = -10,
    ACTION_BREAK_FROSTMOURNE            = -11,
    ACTION_SUMMON_TERENAS               = -12,
    ACTION_FINISH_OUTRO                 = -13,
    ACTION_TELEPORT_BACK                = -14,

    ACTION_AT_POINT_CENTER_1            = -15,
    ACTION_AT_POINT_CENTER_2            = -16,
    ACTION_AT_POINT_TIRION_INTRO        = -17,
    ACTION_AT_POINT_LK_INTRO_1          = -18,
    ACTION_AT_POINT_LK_INTRO_2          = -19,
    ACTION_AT_POINT_LK_INTRO_3          = -20,
    ACTION_AT_POINT_TIRION_CHARGE       = -21,
    ACTION_AT_POINT_DROP_PLAYER         = -22,
    ACTION_AT_POINT_LK_OUTRO_1          = -23,
    ACTION_AT_POINT_TIRION_OUTRO_1      = -24,
    ACTION_AT_POINT_OUTRO_JUMP          = -25,
    ACTION_AT_POINT_LK_OUTRO_2          = -26,
    ACTION_AT_POINT_GROUND              = -27,
    ACTION_AT_POINT_CHARGE              = -28, // globally used number for charge spell effects
    ACTION_BERSERK                      = -29,
    ACTION_EMERGED                      = -30,
};

enum MiscData
{
    LIGHT_SNOWSTORM                     = 2490,
    LIGHT_SOULSTORM                     = 2508,

    MUSIC_FROZEN_THRONE                 = 17457,
    MUSIC_SPECIAL                       = 17458,    // Summon Shambling Horror, Remorseless Winter, Quake, Summon Val'kyr Periodic, Harvest Soul, Vile Spirits
    MUSIC_FURY_OF_FROSTMOURNE           = 17459,
    MUSIC_FINAL                         = 17460,    // Raise Dead, Light's Blessing

    SOUND_PAIN                          = 17360,    // separate sound, not attached to any text

    EQUIP_ASHBRINGER_GLOWING            = 50442,
    EQUIP_BROKEN_FROSTMOURNE            = 50840,

    MOVIE_FALL_OF_THE_LICH_KING         = 16,
};

enum Misc
{
    DATA_PLAGUE_STACK                   = 70337,
    DATA_VILE                           = 45814622,
};

enum Phases
{
    PHASE_INTRO                         = 1,
    PHASE_ONE                           = 2,
    PHASE_TWO                           = 3,
    PHASE_THREE                         = 4,
    PHASE_TRANSITION                    = 5,
    PHASE_FROSTMOURNE                   = 6,    // only set on heroic mode when all players are sent into frostmourne
    PHASE_OUTRO                         = 7,
};

#define PHASE_TWO_THREE  (events.IsInPhase(PHASE_TWO) ? PHASE_TWO : PHASE_THREE)

const Position CenterPosition = { 503.6282f, -2124.655f, 840.8569f, 0.0f };

const Position TirionIntro = { 489.2970f, -2124.840f, 840.8569f, 0.0f };

const Position TirionCharge = { 482.9019f, -2124.479f, 840.8570f, 0.0f };

const Position LichKingIntro[3] =
{
    { 432.0851f, -2123.673f, 864.6582f, 0.0f },
    { 457.8351f, -2123.423f, 841.1582f, 0.0f },
    { 465.0730f, -2123.470f, 840.8569f, 0.0f },
};

const Position OutroPosition1 = { 493.6286f, -2124.569f, 840.8569f, 0.0f };

const Position OutroFlying = { 511.742f, -2124.64f, 845.3565f, 0.0f };

const Position TerenasSpawn = { 495.5542f, -2517.012f, 1050.000f, 4.6993f };

const Position TerenasSpawnHeroic = { 495.7080f, -2523.760f, 1050.000f, 0.0f };

const Position SpiritWardenSpawn = { 495.3406f, -2529.983f, 1050.000f, 1.5592f };

class HeightDifferenceCheck
{
    public:
        HeightDifferenceCheck(GameObject* go, float diff, bool reverse)
            : _baseObject(go)
            , _difference(diff)
            , _reverse(reverse)
        { }

        bool operator()(WorldObject* unit) const
        {
            return (unit->GetPositionZ() - _baseObject->GetPositionZ() > _difference) != _reverse;
        }

    private:
        GameObject* _baseObject;
        float _difference;
        bool _reverse;
};

class FrozenThroneResetWorker
{
    public:
        FrozenThroneResetWorker() { }

        bool operator()(GameObject* go)
        {
            switch (go->GetEntry())
            {
                case GO_ARTHAS_PLATFORM:
                    go->SetDestructibleState(GO_DESTRUCTIBLE_REBUILDING);
                    break;
                case GO_DOODAD_ICECROWN_THRONEFROSTYWIND01:
                    go->SetGoState(GO_STATE_ACTIVE);
                    break;
                case GO_DOODAD_ICECROWN_THRONEFROSTYEDGE01:
                    go->SetGoState(GO_STATE_READY);
                    break;
                case GO_DOODAD_ICESHARD_STANDING02:
                case GO_DOODAD_ICESHARD_STANDING01:
                case GO_DOODAD_ICESHARD_STANDING03:
                case GO_DOODAD_ICESHARD_STANDING04:
                    go->ResetDoorOrButton();
                    break;
            }

            return false;
        }
};

class VileSpiritActivateEvent : public BasicEvent
{
    public:
        explicit VileSpiritActivateEvent(Creature* owner)
            : m_owner(owner)
        { }

        bool Execute(uint64 /*time*/, uint32 /*diff*/)
        {
            m_owner->SetReactState(REACT_AGGRESSIVE);
            m_owner->CastSpell(m_owner, SPELL_VILE_SPIRIT_MOVE_SEARCH, true);
            m_owner->CastSpell((Unit*)NULL, SPELL_VILE_SPIRIT_DAMAGE_SEARCH, true);
            return true;
        }

    private:
        Creature* m_owner;
};

class TriggerWickedSpirit : public BasicEvent
{
    public:
        explicit TriggerWickedSpirit(Creature* owner)
            : m_owner(owner)
            , m_counter(13)
        { }

        bool Execute(uint64 /*time*/, uint32 /*diff*/)
        {
            m_owner->CastCustomSpell(SPELL_TRIGGER_VILE_SPIRIT_HEROIC, SPELLVALUE_MAX_TARGETS, 1, NULL, true);

            if (--m_counter)
            {
                m_owner->m_Events.AddEvent(this, m_owner->m_Events.CalculateTime(3000));
                return false;
            }

            return true;
        }

    private:
        Creature* m_owner;
        uint32 m_counter;
};

class boss_the_lich_king : public CreatureScript
{
    public:
        boss_the_lich_king() : CreatureScript("boss_the_lich_king") { }

    private:
        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_THE_LICH_KING) { }

            uint32 necroticPlagueStack;
            uint32 vileSpiritExplosions;

            void Reset() override
            {
                _Reset();
                necroticPlagueStack = 0;
                vileSpiritExplosions = 0;
                me->SetReactState(REACT_PASSIVE);
                events.SetPhase(PHASE_INTRO);
                SetEquipmentSlots(true);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            }

            void JustReachedHome() override
            {
                instance->SetBossState(DATA_THE_LICH_KING, NOT_STARTED);

                // Reset The Frozen Throne gameobjects
                FrozenThroneResetWorker reset;
                Trinity::GameObjectWorker<FrozenThroneResetWorker> worker(me, reset);
                Trinity::VisitAllNearbyObjects(me, 333.f, worker);

                // Restore Tirion's gossip only after The Lich King fully resets to prevent
                // restarting the encounter while LK still runs back to spawn point
                if (Creature* tirion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HIGHLORD_TIRION_FORDRING)))
                    tirion->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

                // Reset any light override
                me->GetMap()->SetAreaOrZoneOverrideLight(AREA_THE_FROZEN_THRONE, 0, 5000);
            }

            void EnterEvadeMode() override
            {
                instance->SetBossState(DATA_THE_LICH_KING, FAIL);

                if (Creature* tirion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HIGHLORD_TIRION_FORDRING)))
                    if (tirion->IsAIEnabled())
                        tirion->AI()->EnterEvadeMode();

                DoCastAOE(SPELL_KILL_FROSTMOURNE_PLAYERS);
                EntryCheckPredicate pred(NPC_STRANGULATE_VEHICLE);
                summons.DoAction(ACTION_TELEPORT_BACK, pred);

                BossAI::EnterEvadeMode();
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER && !me->IsInEvadeMode() && !events.IsInPhase(PHASE_OUTRO))
                    Talk(SAY_LK_KILL);
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_ENCOUNTER_START:
                        instance->SetBossState(DATA_THE_LICH_KING, IN_PROGRESS);
                        Talk(SAY_LK_INTRO_1);
                        me->GetMap()->SetAreaOrZoneMusic(AREA_THE_FROZEN_THRONE, MUSIC_FROZEN_THRONE);
                        // schedule talks
                        me->SetStandState(UNIT_STAND_STATE_STAND);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_MOVE_1), me->m_Events.CalculateTime(4000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_INTRO_MOVE_1:
                        me->SetSheath(SHEATH_STATE_MELEE);
                        me->RemoveAurasDueToSpell(SPELL_EMOTE_SIT_NO_SHEATH);
                        me->GetMotionMaster()->MoveSplinePoint(LichKingIntro[0]);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_LK_INTRO_1), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_AT_POINT_LK_INTRO_1:
                        me->GetMotionMaster()->MoveSplinePoint(LichKingIntro[1]);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_LK_INTRO_2), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_AT_POINT_LK_INTRO_2:
                        me->GetMotionMaster()->MoveSplinePoint(LichKingIntro[2]);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_LK_INTRO_3), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_AT_POINT_LK_INTRO_3:
                        {
                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HIGHLORD_TIRION_FORDRING)))
                                if (tirion->IsAIEnabled())
                                    tirion->AI()->DoAction(ACTION_CONTINUE_INTRO);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_TALK_1), me->m_Events.CalculateTime(9000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_INTRO_TALK_1:
                        Talk(SAY_LK_INTRO_2);
                        // for some reason blizz sends 2 emotes in row here so (we handle one in Talk)
                        me->HandleEmoteCommand(EMOTE_ONESHOT_TALK_NO_SHEATHE);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EMOTE_CAST_SHOUT), me->m_Events.CalculateTime(7000), true, DEFAULT_BASIC_EVENT_ID);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_EMOTE_1), me->m_Events.CalculateTime(13000), true, DEFAULT_BASIC_EVENT_ID);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EMOTE_CAST_SHOUT), me->m_Events.CalculateTime(18000), true, DEFAULT_BASIC_EVENT_ID);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_CAST_FREEZE), me->m_Events.CalculateTime(31000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_EMOTE_CAST_SHOUT:
                        DoCast(me, SPELL_EMOTE_SHOUT_NO_SHEATH, false);
                        break;
                    case ACTION_INTRO_EMOTE_1:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_POINT_NO_SHEATHE);
                        break;
                    case ACTION_INTRO_CAST_FREEZE:
                        Talk(SAY_LK_INTRO_3);
                        DoCastAOE(SPELL_ICE_LOCK, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINISH_INTRO), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_FINISH_INTRO:
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->SetInCombatWithZone();
                        break;
                    case ACTION_START_ATTACK:
                        events.ScheduleEvent(EVENT_START_ATTACK, 5000);
                        break;
                    case ACTION_PLAY_MUSIC:
                        me->GetMap()->SetAreaOrZoneMusic(AREA_THE_FROZEN_THRONE, MUSIC_FINAL);
                        break;
                    case ACTION_RESTORE_LIGHT:
                        me->GetMap()->SetAreaOrZoneOverrideLight(AREA_THE_FROZEN_THRONE, 0, 5000);
                        break;
                    case ACTION_BREAK_FROSTMOURNE:
                        me->CastSpell((Unit*)NULL, SPELL_SUMMON_BROKEN_FROSTMOURNE, TRIGGERED_IGNORE_CAST_IN_PROGRESS);
                        me->CastSpell((Unit*)NULL, SPELL_SUMMON_BROKEN_FROSTMOURNE_2, TRIGGERED_IGNORE_CAST_IN_PROGRESS);
                        SetEquipmentSlots(false, EQUIP_BROKEN_FROSTMOURNE);
                        events.ScheduleEvent(EVENT_OUTRO_TALK_6, 2500, 0, PHASE_OUTRO);
                        break;
                    case ACTION_FINISH_OUTRO:
                        events.ScheduleEvent(EVENT_OUTRO_TALK_7, 7000, 0, PHASE_OUTRO);
                        events.ScheduleEvent(EVENT_OUTRO_TALK_8, 17000, 0, PHASE_OUTRO);
                        break;
                    case ACTION_TELEPORT_BACK:
                        {
                            EntryCheckPredicate pred(NPC_STRANGULATE_VEHICLE);
                            summons.DoAction(ACTION_TELEPORT_BACK, pred);

                            if (!IsHeroic())
                                Talk(SAY_LK_FROSTMOURNE_ESCAPE);
                        }
                        break;
                    case ACTION_AT_POINT_CENTER_1:
                        me->SetFacingTo(0.0f);
                        Talk(SAY_LK_REMORSELESS_WINTER);
                        me->GetMap()->SetAreaOrZoneMusic(AREA_THE_FROZEN_THRONE, MUSIC_SPECIAL);
                        DoCast(me, SPELL_REMORSELESS_WINTER_1);
                        events.ScheduleEvent(EVENT_SUMMON_RAGING_SPIRIT, 3000, 0, PHASE_TRANSITION);
                        events.ScheduleEvent(EVENT_PAIN_AND_SUFFERING, 4000, 0, PHASE_TRANSITION);
                        events.ScheduleEvent(EVENT_SUMMON_ICE_SPHERE, 8000, 0, PHASE_TRANSITION);
                        events.ScheduleEvent(EVENT_QUAKE, 62500, 0, PHASE_TRANSITION);
                        events.ScheduleEvent(EVENT_INFEST, 70000, 0, PHASE_TWO);
                        events.ScheduleEvent(EVENT_SUMMON_VALKYR, 78000, 0, PHASE_TWO);
                        events.ScheduleEvent(EVENT_SOUL_REAPER, 94000, 0, PHASE_TWO);
                        events.ScheduleEvent(EVENT_DEFILE, 97000, 0, PHASE_TWO);
                        break;
                    case ACTION_AT_POINT_CENTER_2:
                        me->SetFacingTo(0.0f);
                        Talk(SAY_LK_REMORSELESS_WINTER);
                        me->GetMap()->SetAreaOrZoneMusic(AREA_THE_FROZEN_THRONE, MUSIC_SPECIAL);
                        DoCast(me, SPELL_REMORSELESS_WINTER_2);
                        summons.DespawnEntry(NPC_VALKYR_SHADOWGUARD);
                        events.ScheduleEvent(EVENT_QUAKE_2, 62500, 0, PHASE_TRANSITION);
                        events.ScheduleEvent(EVENT_PAIN_AND_SUFFERING, 6000, 0, PHASE_TRANSITION);
                        events.ScheduleEvent(EVENT_SUMMON_ICE_SPHERE, 8000, 0, PHASE_TRANSITION);
                        events.ScheduleEvent(EVENT_SUMMON_RAGING_SPIRIT, 5000, 0, PHASE_TRANSITION);
                        events.ScheduleEvent(EVENT_DEFILE, 95500, 0, PHASE_THREE);
                        events.ScheduleEvent(EVENT_SOUL_REAPER, 99500, 0, PHASE_THREE);
                        events.ScheduleEvent(EVENT_VILE_SPIRITS, 79500, EVENT_GROUP_VILE_SPIRITS, PHASE_THREE);
                        events.ScheduleEvent(IsHeroic() ? EVENT_HARVEST_SOULS : EVENT_HARVEST_SOUL, 73500, 0, PHASE_THREE);
                        break;
                    case ACTION_AT_POINT_LK_OUTRO_1:
                        events.ScheduleEvent(EVENT_OUTRO_TALK_4, 1, 0, PHASE_OUTRO);
                        events.ScheduleEvent(EVENT_OUTRO_RAISE_DEAD, 1000, 0, PHASE_OUTRO);
                        events.ScheduleEvent(EVENT_OUTRO_TALK_5, 29000, 0, PHASE_OUTRO);
                        break;
                    case ACTION_AT_POINT_LK_OUTRO_2:
                        {
                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HIGHLORD_TIRION_FORDRING)))
                                if (tirion->IsAIEnabled())
                                    tirion->AI()->Talk(SAY_TIRION_OUTRO_2);

                            if (Creature* frostmourne = me->FindNearestCreature(NPC_FROSTMOURNE_TRIGGER, 50.0f))
                                if (frostmourne->IsAIEnabled())
                                    frostmourne->AI()->DoAction(ACTION_SUMMON_TERENAS);
                        }
                        break;
                    case ACTION_BERSERK:
                        Talk(SAY_LK_BERSERK);
                        DoCast(me, SPELL_BERSERK2, true);
                        break;
                }
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_PLAGUE_STACK:
                        return necroticPlagueStack;
                    case DATA_VILE:
                        return vileSpiritExplosions;
                }

                return 0;
            }

            void SetData(uint32 type, uint32 value) override
            {
                switch (type)
                {
                    case DATA_PLAGUE_STACK:
                        necroticPlagueStack = std::max(value, necroticPlagueStack);
                        break;
                    case DATA_VILE:
                        vileSpiritExplosions += value;
                        break;
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_ICE_SPHERE:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                            {
                                summoned->SetReactState(REACT_PASSIVE);
                                summoned->CastSpell(summoned, SPELL_ICE_SPHERE, false);
                                summoned->CastSpell(summoned, SPELL_ICE_BURST_TARGET_SEARCH, false);
                                summoned->CastSpell(target, SPELL_ICE_PULSE, false);
                                summoned->ClearUnitState(UNIT_STATE_CASTING);
                                summoned->GetMotionMaster()->MoveFollow(target, 0.0f, 0.0f);
                            }
                            else
                                summoned->DespawnOrUnsummon();
                        }
                        break;
                    case NPC_FROSTMOURNE_TRIGGER:
                        summoned->CastSpell((Unit*)NULL, SPELL_BROKEN_FROSTMOURNE, true);
                        me->GetMap()->SetAreaOrZoneOverrideLight(AREA_THE_FROZEN_THRONE, LIGHT_SOULSTORM, 10000);
                        me->GetMap()->SetAreaOrZoneWeather(AREA_THE_FROZEN_THRONE, WEATHER_STATE_BLACKSNOW, 0.5f);
                        events.ScheduleEvent(EVENT_OUTRO_SOUL_BARRAGE, 5000, 0, PHASE_OUTRO);
                        return;
                    case NPC_VILE_SPIRIT:
                        {
                            summons.Summon(summoned);
                            summoned->SetReactState(REACT_PASSIVE);
                            summoned->SetSpeed(MOVE_FLIGHT, 0.5f);
                            summoned->GetMotionMaster()->MoveRandom(10.0f);

                            if (!events.IsInPhase(PHASE_FROSTMOURNE))
                                summoned->m_Events.AddEvent(new VileSpiritActivateEvent(summoned), summoned->m_Events.CalculateTime(30000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        return;
                    case NPC_STRANGULATE_VEHICLE:
                        summons.Summon(summoned);
                        return;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_VALKYR_SHADOWGUARD:
                    case NPC_SHAMBLING_HORROR:
                    case NPC_DRUDGE_GHOUL:
                        summoned->DespawnOrUnsummon(10000);
                        break;
                    case NPC_ICE_SPHERE:
                    case NPC_VILE_SPIRIT:
                    case NPC_RAGING_SPIRIT:
                        summoned->DespawnOrUnsummon();
                        break;
                }
            }

            void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
            {
                if (spell->Id == SPELL_HARVESTED_SOUL && me->IsInCombat() && !IsHeroic())
                    Talk(SAY_LK_FROSTMOURNE_KILL);
            }

            void SpellHitTarget(Unit* /*target*/, SpellInfo const* spell) override
            {
                if (spell->Id == REMORSELESS_WINTER_1 || spell->Id == REMORSELESS_WINTER_2)
                {
                    me->GetMap()->SetAreaOrZoneOverrideLight(AREA_THE_FROZEN_THRONE, LIGHT_SNOWSTORM, 5000);
                    me->GetMap()->SetAreaOrZoneWeather(AREA_THE_FROZEN_THRONE, WEATHER_STATE_LIGHT_SNOW, 0.5f);
                }
            }

            bool CanAIAttack(Unit const* target) const override
            {
                // Must not select targets in frostmourne room if everyone outside died
                return target->GetPositionZ() >= (CenterPosition.GetPositionZ() - 1.f) && !target->HasAura(SPELL_IN_FROSTMOURNE_ROOM);
            }

            void EnterCombat(Unit* target) override
            {
                _EnterCombat();
                events.SetPhase(PHASE_ONE);
                events.ScheduleEvent(EVENT_SUMMON_SHAMBLING_HORROR, 20000, 0, PHASE_ONE);
                events.ScheduleEvent(EVENT_SUMMON_DRUDGE_GHOUL, 10000, 0, PHASE_ONE);
                events.ScheduleEvent(EVENT_INFEST, 5000, 0, PHASE_ONE);
                events.ScheduleEvent(EVENT_NECROTIC_PLAGUE, urand(30000, 33000), 0, PHASE_ONE);

                if (IsHeroic())
                    events.ScheduleEvent(EVENT_SHADOW_TRAP, 15500, 0, PHASE_ONE);

                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BERSERK), me->m_Events.CalculateTime(900000), true, DEFAULT_BASIC_EVENT_ID);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (events.IsInPhase(PHASE_ONE) && !HealthAbovePct(70))
                {
                    summons.DespawnEntry(39137);
                    events.SetPhase(PHASE_TRANSITION);
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();
                    me->GetMotionMaster()->MoveSplinePoint(CenterPosition, 0.f, false);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_CENTER_1), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                    return;
                }

                if (events.IsInPhase(PHASE_TWO) && !HealthAbovePct(40))
                {
                    events.SetPhase(PHASE_TRANSITION);
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();
                    me->GetMotionMaster()->MoveSplinePoint(CenterPosition, 0.f, false);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_CENTER_2), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                    return;
                }

                if (events.IsInPhase(PHASE_THREE) && !HealthAbovePct(10))
                {
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();
                    events.Reset();
                    events.SetPhase(PHASE_OUTRO);
                    summons.DespawnAll();
                    me->GetMap()->SetAreaOrZoneMusic(AREA_THE_FROZEN_THRONE, MUSIC_FURY_OF_FROSTMOURNE);
                    me->InterruptNonMeleeSpells(true);
                    me->CastSpell((Unit*)NULL, SPELL_FURY_OF_FROSTMOURNE, TRIGGERED_NONE);
                    events.ScheduleEvent(EVENT_OUTRO_TALK_1, 2600, 0, PHASE_OUTRO);
                    events.ScheduleEvent(EVENT_OUTRO_EMOTE_TALK, 6600, 0, PHASE_OUTRO);
                    events.ScheduleEvent(EVENT_OUTRO_EMOTE_TALK, 17600, 0, PHASE_OUTRO);
                    events.ScheduleEvent(EVENT_OUTRO_EMOTE_TALK, 27600, 0, PHASE_OUTRO);
                    events.ScheduleEvent(EVENT_OUTRO_TALK_2, 34600, 0, PHASE_OUTRO);
                    events.ScheduleEvent(EVENT_OUTRO_TALK_3, 43600, 0, PHASE_OUTRO);
                    events.ScheduleEvent(EVENT_EMOTE_CAST_SHOUT, 54600, 0, PHASE_OUTRO);
                    events.ScheduleEvent(EVENT_OUTRO_EMOTE_TALK, 58600, 0, PHASE_OUTRO);
                    events.ScheduleEvent(EVENT_OUTRO_MOVE_CENTER, 69600, 0, PHASE_OUTRO);
                    return;
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                me->SetDisableGravity(false);
                me->GetMotionMaster()->MoveFall();
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_PLAY_MOVIE), me->m_Events.CalculateTime(10000));

                if (Creature* frostmourne = me->FindNearestCreature(NPC_FROSTMOURNE_TRIGGER, 50.0f))
                    frostmourne->DespawnOrUnsummon();

                if (Creature* terenas = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_TERENAS_MENETHIL)))
                    terenas->DespawnOrUnsummon();
            }

            void UpdateAI(uint32 diff) override
            {
                // check phase first to prevent updating victim and entering evade mode when not wanted
                if (!events.IsInPhase(PHASE_OUTRO))
                {
                    if (!events.IsInPhase(PHASE_FROSTMOURNE))
                    {
                        if (!UpdateVictim())
                            return;
                    }
                    else if (me->IsInCombat())
                    {
                        if (me->getThreatManager().getThreatList().empty())
                        {
                            EnterEvadeMode();
                            return;
                        }
                    }
                }

                events.Update(diff);

                // during Remorseless Winter phases The Lich King is channeling a spell, but we must continue casting other spells
                if (me->HasUnitState(UNIT_STATE_CASTING) && !(events.IsInPhase(PHASE_TRANSITION) || events.IsInPhase(PHASE_OUTRO) || events.IsInPhase(PHASE_FROSTMOURNE)))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SUMMON_SHAMBLING_HORROR:
                            DoCast(me, SPELL_SUMMON_SHAMBLING_HORROR);
                            me->GetMap()->SetAreaOrZoneMusic(AREA_THE_FROZEN_THRONE, MUSIC_SPECIAL);
                            events.ScheduleEvent(EVENT_SUMMON_SHAMBLING_HORROR, 60000, 0, PHASE_ONE);
                            break;
                        case EVENT_SUMMON_DRUDGE_GHOUL:
                            DoCast(me, SPELL_SUMMON_DRUDGE_GHOULS);
                            events.ScheduleEvent(EVENT_SUMMON_DRUDGE_GHOUL, 30000, 0, PHASE_ONE);
                            break;
                        case EVENT_INFEST:
                            DoCast(me, SPELL_INFEST);
                            events.ScheduleEvent(EVENT_INFEST, urand(21000, 24000), 0, events.IsInPhase(PHASE_ONE) ? PHASE_ONE : PHASE_TWO);
                            break;
                        case EVENT_NECROTIC_PLAGUE:
                            {
                                typedef DoublePredicateSelector<AuraPresenceSelector, AuraPresenceSelector> NecroticAuraChecker;
                                typedef DoublePredicateSelector<DefaultTargetSelector, NecroticAuraChecker> NecroticPlagueChecker;

                                AuraPresenceSelector plagueLKChecker(AuraPresenceSelector(-NECROTIC_PLAGUE_LK));
                                AuraPresenceSelector plaguePLRChecker(AuraPresenceSelector(-NECROTIC_PLAGUE_PLR));
                                DefaultTargetSelector defaultCheker(DefaultTargetSelector(me, 100.f, 0.f, true, -SPELL_PLAGUE_AVOIDANCE));

                                NecroticAuraChecker const auraChecker(plagueLKChecker, plaguePLRChecker);
                                NecroticPlagueChecker finalChecker(defaultCheker, auraChecker);

                                Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, finalChecker);

                                if (!target)
                                    if (Unit* victim = me->GetVictim())
                                        if (finalChecker(victim))
                                            target = victim;

                                if (target)
                                {
                                    Talk(EMOTE_NECROTIC_PLAGUE_WARNING, target->GetGUID(), true);
                                    DoCast(target, SPELL_NECROTIC_PLAGUE);
                                }

                                events.ScheduleEvent(EVENT_NECROTIC_PLAGUE, urand(30000, 33000), 0, PHASE_ONE);
                            }
                            break;
                        case EVENT_SHADOW_TRAP:
                            {
                                Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.f, true);

                                if (!target)
                                    target = me->GetVictim();

                                if (target)
                                    DoCast(target, SPELL_SHADOW_TRAP);

                                events.ScheduleEvent(EVENT_SHADOW_TRAP, 15500, 0, PHASE_ONE);
                            }
                            break;
                        case EVENT_SOUL_REAPER:
                            DoCastVictim(SPELL_SOUL_REAPER);
                            events.ScheduleEvent(EVENT_SOUL_REAPER, urand(33000, 35000), 0, PHASE_TWO_THREE);
                            break;
                        case EVENT_DEFILE:
                            {
                                Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.0f, true, -SPELL_HARVEST_SOUL_VALKYR);

                                if (!target)
                                    if (Unit* victim = me->GetVictim())
                                        if (!victim->HasAura(SPELL_HARVEST_SOUL_VALKYR))
                                            target = victim;

                                if (target)
                                {
                                    Talk(EMOTE_DEFILE_WARNING);
                                    DoCast(target, SPELL_DEFILE);
                                }

                                events.ScheduleEvent(EVENT_DEFILE, urand(32000, 35000), 0, PHASE_TWO_THREE);
                            }
                            break;
                        case EVENT_HARVEST_SOUL:
                            {
                                Talk(SAY_LK_HARVEST_SOUL);

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, SpellTargetSelector(me, SPELL_HARVEST_SOUL)))
                                    DoCast(target, SPELL_HARVEST_SOUL);

                                events.ScheduleEvent(EVENT_HARVEST_SOUL, 75000, 0, PHASE_THREE);
                            }
                            break;
                        case EVENT_PAIN_AND_SUFFERING:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                                    me->CastSpell(target, SPELL_PAIN_AND_SUFFERING, TRIGGERED_NONE);

                                events.ScheduleEvent(EVENT_PAIN_AND_SUFFERING, urand(1500, 4000), 0, PHASE_TRANSITION);
                            }
                            break;
                        case EVENT_SUMMON_ICE_SPHERE:
                            DoCastAOE(SPELL_SUMMON_ICE_SPHERE);
                            events.ScheduleEvent(EVENT_SUMMON_ICE_SPHERE, urand(7500, 8500), 0, PHASE_TRANSITION);
                            break;
                        case EVENT_SUMMON_RAGING_SPIRIT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                                    me->CastSpell(target, SPELL_RAGING_SPIRIT, TRIGGERED_NONE);

                                events.ScheduleEvent(EVENT_SUMMON_RAGING_SPIRIT, urand(22000, 23000), 0, PHASE_TRANSITION);
                            }
                            break;
                        case EVENT_QUAKE:
                            events.SetPhase(PHASE_TWO);
                            me->ClearUnitState(UNIT_STATE_CASTING);  // clear state to ensure check in DoCastAOE passes
                            DoCastAOE(SPELL_QUAKE);
                            me->GetMap()->SetAreaOrZoneMusic(AREA_THE_FROZEN_THRONE, MUSIC_SPECIAL);
                            Talk(SAY_LK_QUAKE);
                            break;
                        case EVENT_QUAKE_2:
                            events.SetPhase(PHASE_THREE);
                            me->ClearUnitState(UNIT_STATE_CASTING);  // clear state to ensure check in DoCastAOE passes
                            DoCastAOE(SPELL_QUAKE);
                            me->GetMap()->SetAreaOrZoneMusic(AREA_THE_FROZEN_THRONE, MUSIC_SPECIAL);
                            Talk(SAY_LK_QUAKE);
                            break;
                        case EVENT_SUMMON_VALKYR:
                            if (SelectTarget(SELECT_TARGET_RANDOM, 1, 0.0f, true))
                            {
                                me->GetMap()->SetAreaOrZoneMusic(AREA_THE_FROZEN_THRONE, MUSIC_SPECIAL);
                                Talk(SAY_LK_SUMMON_VALKYR);
                                DoCastAOE(SUMMON_VALKYR);
                            }
                            events.ScheduleEvent(EVENT_SUMMON_VALKYR, urand(45000, 50000), 0, PHASE_TWO);
                            break;
                        case EVENT_START_ATTACK:
                            {
                                me->SetReactState(REACT_AGGRESSIVE);

                                if (events.IsInPhase(PHASE_FROSTMOURNE))
                                    events.SetPhase(PHASE_THREE);
                            }
                            break;
                        case EVENT_VILE_SPIRITS:
                            me->GetMap()->SetAreaOrZoneMusic(AREA_THE_FROZEN_THRONE, MUSIC_SPECIAL);
                            DoCastAOE(SPELL_VILE_SPIRITS);
                            events.ScheduleEvent(EVENT_VILE_SPIRITS, 30000, EVENT_GROUP_VILE_SPIRITS, PHASE_THREE);
                            break;
                        case EVENT_HARVEST_SOULS:
                            Talk(SAY_LK_HARVEST_SOUL);
                            me->SetReactState(REACT_PASSIVE);
                            AttackStop();
                            DoCastAOE(SPELL_HARVEST_SOULS);
                            events.SetPhase(PHASE_FROSTMOURNE); // will stop running UpdateVictim (no evading)
                            events.ScheduleEvent(EVENT_HARVEST_SOULS, urand(100000, 110000), 0, PHASE_THREE);
                            events.DelayEvents(50000, EVENT_GROUP_VILE_SPIRITS);
                            events.RescheduleEvent(EVENT_DEFILE, 50000, 0, PHASE_THREE);
                            events.RescheduleEvent(EVENT_SOUL_REAPER, urand(57000, 62000), 0, PHASE_THREE);
                            events.ScheduleEvent(EVENT_START_ATTACK, 49000);
                            events.ScheduleEvent(EVENT_FROSTMOURNE_HEROIC, 6500);
                            break;
                        case EVENT_FROSTMOURNE_HEROIC:
                            {
                                if (TempSummon* terenas = me->GetMap()->SummonCreature(NPC_TERENAS_MENETHIL_FROSTMOURNE_H, TerenasSpawnHeroic, NULL, 50000))
                                {
                                    if (terenas->IsAIEnabled())
                                        terenas->AI()->DoAction(ACTION_FROSTMOURNE_INTRO);

                                    std::list<Creature*> triggers;
                                    GetCreatureListWithEntryInGrid(triggers, terenas, NPC_WORLD_TRIGGER_INFINITE_AOI, 100.0f);

                                    if (!triggers.empty())
                                    {
                                        triggers.sort(Trinity::ObjectDistanceOrderPred(terenas, true));
                                        Creature* spawner = triggers.front();
                                        spawner->CastSpell(spawner, SPELL_SUMMON_SPIRIT_BOMB_1, true);  // summons bombs randomly
                                        spawner->CastSpell(spawner, SPELL_SUMMON_SPIRIT_BOMB_2, true);  // summons bombs on players
                                        spawner->m_Events.AddEvent(new TriggerWickedSpirit(spawner), spawner->m_Events.CalculateTime(3000));
                                    }

                                    for (auto guid : summons)
                                    {
                                        Creature* summoned = ObjectAccessor::GetCreature(*me, guid);

                                        if (summoned && summoned->GetEntry() == NPC_VILE_SPIRIT)
                                        {
                                            summoned->GetMotionMaster()->MoveRandom(10.0f);
                                            summoned->SetReactState(REACT_PASSIVE);
                                            summoned->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                                            summoned->m_Events.AddEvent(new VileSpiritActivateEvent(summoned), summoned->m_Events.CalculateTime(50000), true, DEFAULT_BASIC_EVENT_ID);
                                        }
                                    }
                                }
                            }
                            break;
                        case EVENT_OUTRO_TALK_1:
                            Talk(SAY_LK_OUTRO_1);
                            DoCastAOE(SPELL_FURY_OF_FROSTMOURNE_NO_REZ, true);
                            break;
                        case EVENT_OUTRO_TALK_2:
                            Talk(SAY_LK_OUTRO_2);
                            DoCastAOE(SPELL_EMOTE_QUESTION_NO_SHEATH);
                            break;
                        case EVENT_OUTRO_EMOTE_TALK:
                            me->HandleEmoteCommand(EMOTE_ONESHOT_TALK_NO_SHEATHE);
                            break;
                        case EVENT_OUTRO_TALK_3:
                            {
                                if (Creature* tirion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HIGHLORD_TIRION_FORDRING)))
                                    me->SetFacingToObject(tirion);

                                Talk(SAY_LK_OUTRO_3);
                            }
                            break;
                        case EVENT_OUTRO_MOVE_CENTER:
                            me->GetMotionMaster()->MoveSplinePoint(CenterPosition);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_LK_OUTRO_1), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                            break;
                        case EVENT_OUTRO_TALK_4:
                            me->SetFacingTo(0.01745329f);
                            Talk(SAY_LK_OUTRO_4);
                            break;
                        case EVENT_OUTRO_RAISE_DEAD:
                            DoCastAOE(SPELL_RAISE_DEAD);
                            me->ClearUnitState(UNIT_STATE_CASTING);
                            me->GetMap()->SetAreaOrZoneMusic(AREA_THE_FROZEN_THRONE, MUSIC_FINAL);
                            break;
                        case EVENT_OUTRO_TALK_5:
                            {
                                Talk(SAY_LK_OUTRO_5);

                                if (Creature* tirion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HIGHLORD_TIRION_FORDRING)))
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->DoAction(ACTION_OUTRO);
                            }
                            break;
                        case EVENT_OUTRO_TALK_6:
                            {
                                Talk(SAY_LK_OUTRO_6);

                                if (Creature* tirion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HIGHLORD_TIRION_FORDRING)))
                                    tirion->SetFacingToObject(me);

                                me->CastSpell((Unit*)NULL, SPELL_SUMMON_BROKEN_FROSTMOURNE_3, TRIGGERED_IGNORE_CAST_IN_PROGRESS);
                                SetEquipmentSlots(false, EQUIP_UNEQUIP);
                            }
                            break;
                        case EVENT_OUTRO_SOUL_BARRAGE:
                            me->CastSpell((Unit*)NULL, SPELL_SOUL_BARRAGE, TRIGGERED_IGNORE_CAST_IN_PROGRESS);
                            sCreatureTextMgr->SendSound(me, SOUND_PAIN, CHAT_MSG_MONSTER_YELL, ObjectGuid::Empty, TEXT_RANGE_NORMAL, TEAM_OTHER, false);
                            // set flight
                            me->SetDisableGravity(true);
                            me->GetMotionMaster()->MoveSplinePoint(OutroFlying);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_LK_OUTRO_2), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                            break;
                        case EVENT_OUTRO_TALK_7:
                            Talk(SAY_LK_OUTRO_7);
                            break;
                        case EVENT_OUTRO_TALK_8:
                            Talk(SAY_LK_OUTRO_8);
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

class npc_the_lich_king_tirion_fordring : public CreatureScript
{
    public:
        npc_the_lich_king_tirion_fordring() : CreatureScript("npc_the_lich_king_tirion_fordring") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature),
                instance(creature->GetInstanceScript())
            { }

            EventMap events;
            InstanceScript* instance;

            void Reset() override
            {
                events.Reset();
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);

                if (instance->GetBossState(DATA_THE_LICH_KING) == DONE)
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            }

            void sGossipSelect(Player* /*player*/, uint32 sender, uint32 action) override
            {
                if (me->GetCreatureTemplate()->GossipMenuId == sender && !action)
                {
                    events.SetPhase(PHASE_INTRO);
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    me->StopMovingAndDisableMovementGenerators();
                    me->GetMotionMaster()->MoveSplinePoint(TirionIntro);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_TIRION_INTRO), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                }
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_CONTINUE_INTRO:
                        Talk(SAY_TIRION_INTRO_1);
                        events.ScheduleEvent(EVENT_INTRO_TALK_1, 34000, 0, PHASE_INTRO);
                        break;
                    case ACTION_OUTRO:
                        events.SetPhase(PHASE_OUTRO);
                        events.ScheduleEvent(EVENT_OUTRO_TALK_1, 7000, 0, PHASE_OUTRO);
                        events.ScheduleEvent(EVENT_OUTRO_BLESS, 18000, 0, PHASE_OUTRO);
                        events.ScheduleEvent(EVENT_OUTRO_REMOVE_ICE, 23000, 0, PHASE_OUTRO);
                        events.ScheduleEvent(EVENT_OUTRO_MOVE_1, 25000, 0, PHASE_OUTRO);
                        break;
                    case ACTION_AT_POINT_TIRION_INTRO:
                        {
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY2H);

                            if (Creature* theLichKing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_THE_LICH_KING)))
                                if (theLichKing->IsAIEnabled())
                                    theLichKing->AI()->DoAction(ACTION_ENCOUNTER_START);
                        }
                        break;
                    case ACTION_AT_POINT_TIRION_OUTRO_1:
                        events.ScheduleEvent(EVENT_OUTRO_JUMP, 1, 0, PHASE_OUTRO);
                        break;
                }
            }

            void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
            {
                if (spell->Id == SPELL_ICE_LOCK)
                    me->SetFacingTo(3.085098f);
                else if (spell->Id == SPELL_BROKEN_FROSTMOURNE_KNOCK)
                    SetEquipmentSlots(true);    // remove glow on ashbringer
            }

            bool CanAIAttack(Unit const* target) const override
            {
                return target->GetEntry() == NPC_THE_LICH_KING;
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_INTRO_TALK_1:
                            Talk(SAY_TIRION_INTRO_2);
                            events.ScheduleEvent(EVENT_INTRO_EMOTE_1, 2000, 0, PHASE_INTRO);
                            events.ScheduleEvent(EVENT_INTRO_CHARGE, 5000, 0, PHASE_INTRO);
                            break;
                        case EVENT_INTRO_EMOTE_1:
                            me->HandleEmoteCommand(EMOTE_ONESHOT_POINT_NO_SHEATHE);
                            break;
                        case EVENT_INTRO_CHARGE:
                            me->GetMotionMaster()->MoveSplinePoint(TirionCharge, 0.f, false);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_TIRION_CHARGE), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                            break;
                        case EVENT_OUTRO_TALK_1:
                            Talk(SAY_TIRION_OUTRO_1);
                            break;
                        case EVENT_OUTRO_BLESS:
                            DoCast(me, SPELL_LIGHTS_BLESSING);
                            break;
                        case EVENT_OUTRO_REMOVE_ICE:
                            {
                                SetEquipmentSlots(false, EQUIP_ASHBRINGER_GLOWING);
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                me->RemoveAurasDueToSpell(SPELL_ICE_LOCK);
                                me->SetReactState(REACT_AGGRESSIVE);

                                if (Creature* lichKing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_THE_LICH_KING)))
                                {
                                    me->SetFacingToObject(lichKing);

                                    if (lichKing->IsAIEnabled())
                                        lichKing->AI()->DoAction(ACTION_PLAY_MUSIC);
                                }
                            }
                            break;
                        case EVENT_OUTRO_MOVE_1:
                            me->GetMotionMaster()->MoveSplinePoint(OutroPosition1);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_TIRION_OUTRO_1), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                            break;
                        case EVENT_OUTRO_JUMP:
                            DoCastAOE(SPELL_JUMP);
                            break;
                    }
                }

                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_the_lich_king_terenas_menethil : public CreatureScript
{
    public:
        npc_the_lich_king_terenas_menethil() : CreatureScript("npc_the_lich_king_terenas_menethil") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            EventMap events;
            InstanceScript* instance;

            void EnterEvadeMode() override
            {
                me->DeleteThreatList();
                me->CombatStop(false);
            }

            bool CanAIAttack(Unit const* target) const override
            {
                return target->GetEntry() == NPC_THE_LICH_KING;
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_FROSTMOURNE_INTRO:
                        {
                            if (!IsHeroic())
                                me->SetHealth(me->GetMaxHealth() / 2);

                            DoCast(me, SPELL_LIGHTS_FAVOR);
                            events.Reset();
                            events.ScheduleEvent(EVENT_FROSTMOURNE_TALK_1, 2000, PHASE_FROSTMOURNE);
                            events.ScheduleEvent(EVENT_FROSTMOURNE_TALK_2, 11000, PHASE_FROSTMOURNE);

                            if (!IsHeroic())
                            {
                                events.ScheduleEvent(EVENT_DESTROY_SOUL, 60000, PHASE_FROSTMOURNE);
                                events.ScheduleEvent(EVENT_FROSTMOURNE_TALK_3, 25000);
                            }
                        }
                        break;
                    case ACTION_TELEPORT_BACK:
                        me->CastSpell((Unit*)NULL, SPELL_RESTORE_SOUL, TRIGGERED_NONE);
                        me->DespawnOrUnsummon(3000);
                        break;
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* logDamage) override
            {
                if (damage >= me->GetHealth())
                {
                    damage = me->GetHealth() - 1;

                    if (logDamage)
                        *logDamage = damage;

                    if (!me->HasAura(SPELL_TERENAS_LOSES_INSIDE) && !IsHeroic())
                    {
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                        DoCast(SPELL_TERENAS_LOSES_INSIDE);
                        events.ScheduleEvent(EVENT_TELEPORT_BACK, 1000);

                        if (Creature* warden = me->FindNearestCreature(NPC_SPIRIT_WARDEN, 20.0f))
                        {
                            warden->CastSpell((Unit*)NULL, SPELL_DESTROY_SOUL, TRIGGERED_NONE);
                            warden->DespawnOrUnsummon(2000);
                        }

                        me->DespawnOrUnsummon(2000);
                    }
                }
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                events.Reset();
                events.SetPhase(PHASE_OUTRO);

                if (Creature* lichKing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_THE_LICH_KING)))
                    me->SetFacingToObject(lichKing);

                events.ScheduleEvent(EVENT_OUTRO_TERENAS_TALK_1, 2000, 0, PHASE_OUTRO);
                events.ScheduleEvent(EVENT_OUTRO_TERENAS_TALK_2, 14000, 0, PHASE_OUTRO);
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FROSTMOURNE_TALK_1:
                            {
                                Talk(SAY_TERENAS_INTRO_1);

                                if (IsHeroic())
                                    DoCastAOE(SPELL_RESTORE_SOULS);
                            }
                            break;
                        case EVENT_FROSTMOURNE_TALK_2:
                            Talk(SAY_TERENAS_INTRO_2);
                            break;
                        case EVENT_FROSTMOURNE_TALK_3:
                            Talk(SAY_TERENAS_INTRO_3);
                            break;
                        case EVENT_OUTRO_TERENAS_TALK_1:
                            Talk(SAY_TERENAS_OUTRO_1);
                            break;
                        case EVENT_OUTRO_TERENAS_TALK_2:
                            {
                                Talk(SAY_TERENAS_OUTRO_2);
                                DoCastAOE(SPELL_MASS_RESURRECTION);

                                if (Creature* lichKing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_THE_LICH_KING)))
                                {
                                    lichKing->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);

                                    if (lichKing->IsAIEnabled())
                                        lichKing->AI()->DoAction(ACTION_FINISH_OUTRO);

                                    if (Creature* tirion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_HIGHLORD_TIRION_FORDRING)))
                                        if (tirion->IsAIEnabled())
                                            tirion->AI()->AttackStart(lichKing);

                                    if (Creature* terenas = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_TERENAS_MENETHIL)))
                                        if (terenas->IsAIEnabled())
                                            terenas->AI()->AttackStart(lichKing);
                                }
                            }
                            break;
                        case EVENT_DESTROY_SOUL:
                            {
                                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

                                if (Creature* warden = me->FindNearestCreature(NPC_SPIRIT_WARDEN, 20.0f))
                                    warden->CastSpell((Unit*)NULL, SPELL_DESTROY_SOUL, TRIGGERED_NONE);

                                DoCast(SPELL_TERENAS_LOSES_INSIDE);
                                events.ScheduleEvent(EVENT_TELEPORT_BACK, 1000);
                            }
                            break;
                        case EVENT_TELEPORT_BACK:
                            {
                                if (Creature* lichKing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_THE_LICH_KING)))
                                    if (lichKing->IsAIEnabled())
                                        lichKing->AI()->DoAction(ACTION_TELEPORT_BACK);
                            }
                            break;
                    }
                }

                if (UpdateVictim())
                    DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_the_lich_king_shambling_horror : public CreatureScript
{
    public:
        npc_the_lich_king_shambling_horror() :  CreatureScript("npc_the_lich_king_shambling_horror") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            bool frenzied;

            void InitializeAI()
            {
                SetImmuneToPullPushEffects(true);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_PASSIVE);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EMERGED), me->m_Events.CalculateTime(5500));
                Reset();
            }

            void Reset() override
            {
                events.Reset();
                frenzied = false;
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_EMERGED)
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetReactState(REACT_AGGRESSIVE);
                }
            }

            bool CanAIAttack(Unit const* target) const override
            {
                // Must not select targets in frostmourne room if everyone outside died
                return target->GetPositionZ() >= (CenterPosition.GetPositionZ() - 1.f) && !target->HasAura(SPELL_IN_FROSTMOURNE_ROOM);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_SHOCKWAVE, urand(20000, 25000));
                events.ScheduleEvent(EVENT_ENRAGE, urand(11000, 14000));
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!frenzied && IsHeroic() && me->HealthBelowPctDamaged(20, damage))
                {
                    frenzied = true;
                    DoCast(me, SPELL_FRENZY, true);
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
                        case EVENT_SHOCKWAVE:
                            DoCast(me, SPELL_SHOCKWAVE);
                            events.ScheduleEvent(EVENT_SHOCKWAVE, urand(20000, 25000));
                            break;
                        case EVENT_ENRAGE:
                            DoCast(me, SPELL_ENRAGE);
                            events.ScheduleEvent(EVENT_ENRAGE, urand(20000, 25000));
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

class npc_the_lich_king_drudge_ghoul : public CreatureScript
{
    public:
        npc_the_lich_king_drudge_ghoul() :  CreatureScript("npc_the_lich_king_drudge_ghoul") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void InitializeAI()
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_PASSIVE);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EMERGED), me->m_Events.CalculateTime(4500));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_EMERGED)
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetReactState(REACT_AGGRESSIVE);
                }
            }

            bool CanAIAttack(Unit const* target) const override
            {
                // Must not select targets in frostmourne room if everyone outside died
                return target->GetPositionZ() >= (CenterPosition.GetPositionZ() - 1.f) && !target->HasAura(SPELL_IN_FROSTMOURNE_ROOM);
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_the_lich_king_raging_spirit : public CreatureScript
{
    public:
        npc_the_lich_king_raging_spirit() : CreatureScript("npc_the_lich_king_raging_spirit") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            EventMap events;
            InstanceScript* instance;

            void InitializeAI()
            {
                SetImmuneToPullPushEffects(true);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EMERGED), me->m_Events.CalculateTime(5000));
                Reset();
            }

            void Reset() override
            {
                events.Reset();
                DoCast(me, SPELL_BOSS_HITTIN_YA, true);
                DoCast(me, SPELL_PLAGUE_AVOIDANCE, true);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_EMERGED)
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetReactState(REACT_AGGRESSIVE);
                    DoCast(me, SPELL_RAGING_SPIRIT_VISUAL, true);

                    if (TempSummon* summoned = me->ToTempSummon())
                        if (Unit* summoner = summoned->GetSummoner())
                            summoner->CastSpell(me, SPELL_RAGING_SPIRIT_VISUAL_CLONE, true);
                }
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                // player is the spellcaster so register summoned manually
                if (Creature* lichKing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_THE_LICH_KING)))
                    if (lichKing->IsAIEnabled())
                        lichKing->AI()->JustSummoned(me);
            }

            bool CanAIAttack(Unit const* target) const override
            {
                // Must not select targets in frostmourne room if everyone outside died
                return target->GetPositionZ() >= (CenterPosition.GetPositionZ() - 1.f) && !target->HasAura(SPELL_IN_FROSTMOURNE_ROOM);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_SOUL_SHRIEK, urand(12000, 15000));
            }

            void JustDied(Unit* /*killer*/) override
            {
                if (Creature* lichKing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_THE_LICH_KING)))
                    if (lichKing->IsAIEnabled())
                        lichKing->AI()->SummonedCreatureDespawn(me);

                me->DespawnOrUnsummon();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_SOUL_SHRIEK)
                {
                    DoCastAOE(SPELL_SOUL_SHRIEK);
                    events.ScheduleEvent(EVENT_SOUL_SHRIEK, urand(12000, 15000));
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_the_lich_king_valkyr_shadowguard : public CreatureScript
{
    public:
        npc_the_lich_king_valkyr_shadowguard() : CreatureScript("npc_the_lich_king_valkyr_shadowguard") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , dropped(false)
            { }

            EventMap events;
            Position dropPoint;
            ObjectGuid grabbedPlayer;
            InstanceScript* instance;
            bool dropped;

            void Reset() override
            {
                events.Reset();
                me->SetReactState(REACT_PASSIVE);
                DoCast(me, SPELL_WINGS_OF_THE_DAMNED, false);
                me->SetSpeed(MOVE_FLIGHT, 0.642857f, true);
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                events.Reset();
                events.ScheduleEvent(EVENT_GRAB_PLAYER, 2500);
            }

            void JustReachedHome() override
            {
                // schedule siphon life event (heroic only)
                me->SetInCombatWithZone();
                events.Reset();
                events.ScheduleEvent(EVENT_LIFE_SIPHON, 2000);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_AT_POINT_DROP_PLAYER:
                        DoCastAOE(SPELL_EJECT_ALL_PASSENGERS);
                        me->DespawnOrUnsummon(1000);
                        break;
                    case ACTION_AT_POINT_CHARGE:
                        {
                            if (Player* target = ObjectAccessor::GetPlayer(*me, grabbedPlayer))
                            {
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

                                if (GameObject* platform = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_ARTHAS_PLATFORM)))
                                {
                                    std::list<Creature*> triggers;
                                    GetCreatureListWithEntryInGrid(triggers, me, NPC_WORLD_TRIGGER, 150.0f);
                                    triggers.remove_if(HeightDifferenceCheck(platform, 5.0f, true));

                                    if (triggers.empty())
                                        return;

                                    triggers.sort(Trinity::ObjectDistanceOrderPred(me));
                                    DoCast(target, SPELL_VALKYR_CARRY);
                                    dropPoint.Relocate(triggers.front());
                                    dropPoint.SetPositionZ(dropPoint.GetPositionZ() - me->GetFloatValue(UNIT_FIELD_HOVERHEIGHT));
                                    events.ScheduleEvent(EVENT_MOVE_TO_DROP_POS, 1500);
                                }
                            }
                            else
                                me->DespawnOrUnsummon();
                        }
                        break;
                }
            }

            void SetGUID(ObjectGuid guid, int32 /* = 0*/) override
            {
                grabbedPlayer = guid;
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!IsHeroic())
                    return;

                if (!me->HasAuraType(SPELL_AURA_CONTROL_VEHICLE))
                    return;

                if (me->HealthBelowPctDamaged(50, damage))
                {
                    events.Reset();
                    DoCastAOE(SPELL_EJECT_ALL_PASSENGERS);
                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MoveTargetedHome();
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
                        case EVENT_GRAB_PLAYER:
                            {
                                if (!grabbedPlayer)
                                {
                                    DoCastAOE(SPELL_VALKYR_TARGET_SEARCH);
                                    events.ScheduleEvent(EVENT_GRAB_PLAYER, 2000);
                                }
                            }
                            break;
                        case EVENT_MOVE_TO_DROP_POS:
                            if (!dropped && me->GetDistance(dropPoint) < 1.0f)
                            {
                                dropped = true;
                                DoAction(ACTION_AT_POINT_DROP_PLAYER);
                                return;
                            }

                            if (!me->HasUnitState(UNIT_STATE_STUNNED))
                                me->GetMotionMaster()->MoveSplinePoint(dropPoint, 0.0f, true, true);

                            events.ScheduleEvent(EVENT_MOVE_TO_DROP_POS, 250);
                            break;
                        case EVENT_LIFE_SIPHON:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1))
                                    DoCast(target, SPELL_LIFE_SIPHON);

                                events.ScheduleEvent(EVENT_LIFE_SIPHON, 2500);
                            }
                            break;
                    }
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_the_lich_king_strangulate_vehicle : public CreatureScript
{
    public:
        npc_the_lich_king_strangulate_vehicle() : CreatureScript("npc_the_lich_king_strangulate_vehicle") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            EventMap events;
            InstanceScript* instance;

            void IsSummonedBy(Unit* summoner) override
            {
                me->SetFacingToObject(summoner);
                DoCast(summoner, SPELL_HARVEST_SOUL_VEHICLE);

                events.Reset();
                events.ScheduleEvent(EVENT_MOVE_TO_LICH_KING, 2000);
                events.ScheduleEvent(EVENT_TELEPORT, 6000);

                // this will let us easily access all creatures of this entry on heroic mode when its time to teleport back
                if (Creature* lichKing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_THE_LICH_KING)))
                    if (lichKing->IsAIEnabled())
                        lichKing->AI()->JustSummoned(me);
            }

            void DoAction(int32 action) override
            {
                if (action != ACTION_TELEPORT_BACK)
                    return;

                if (TempSummon* summ = me->ToTempSummon())
                {
                    if (Unit* summoner = summ->GetSummoner())
                    {
                        DoCast(summoner, SPELL_HARVEST_SOUL_TELEPORT_BACK);
                        summoner->RemoveAurasDueToSpell(SPELL_HARVEST_SOUL_DAMAGE_AURA);
                    }
                }

                if (Creature* lichKing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_THE_LICH_KING)))
                    if (lichKing->IsAIEnabled())
                        lichKing->AI()->SummonedCreatureDespawn(me);
            }

            void UpdateAI(uint32 diff) override
            {
                UpdateVictim();

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_TELEPORT:
                            {
                                me->GetMotionMaster()->Clear(false);
                                me->GetMotionMaster()->MoveIdle();

                                if (TempSummon* summ = me->ToTempSummon())
                                {
                                    if (Unit* summoner = summ->GetSummoner())
                                    {
                                        summoner->CastSpell((Unit*)NULL, SPELL_HARVEST_SOUL_VISUAL, true);
                                        summoner->ExitVehicle(summoner);

                                        if (!IsHeroic())
                                            summoner->CastSpell(summoner, SPELL_HARVEST_SOUL_TELEPORT, true);
                                        else
                                        {
                                            summoner->CastSpell(summoner, SPELL_HARVEST_SOULS_TELEPORT, true);
                                            summoner->RemoveAurasDueToSpell(HARVEST_SOUL, ObjectGuid::Empty, 0, AURA_REMOVE_BY_EXPIRE);
                                        }
                                    }
                                }

                                events.ScheduleEvent(EVENT_DESPAWN_SELF, 65000);
                            }
                            break;
                        case EVENT_MOVE_TO_LICH_KING:
                            {
                                if (Creature* lichKing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_THE_LICH_KING)))
                                {
                                    if (me->GetExactDist(lichKing) > 10.0f)
                                    {
                                        Position pos = lichKing->GetNearPosition(float(rand_norm()) * 5.0f + 7.5f, lichKing->GetAngle(me));
                                        me->GetMotionMaster()->MovePoint(0, pos);
                                    }
                                }
                            }
                            break;
                        case EVENT_DESPAWN_SELF:
                            {
                                if (Creature* lichKing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_THE_LICH_KING)))
                                    if (lichKing->IsAIEnabled())
                                        lichKing->AI()->SummonedCreatureDespawn(me);

                                me->DespawnOrUnsummon(1);
                            }
                            break;
                    }
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_the_lich_king_spirit_warden : public CreatureScript
{
    public:
        npc_the_lich_king_spirit_warden() : CreatureScript("npc_the_lich_king_spirit_warden") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            EventMap events;
            InstanceScript* instance;

            void Reset() override
            {
                events.Reset();
                DoCast(SPELL_DARK_HUNGER);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_SOUL_RIP, urand(12000, 15000));
            }

            void JustDied(Unit* /*killer*/) override
            {
                if (Creature* terenas = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_TERENAS_MENETHIL)))
                    if (terenas->IsAIEnabled())
                        terenas->AI()->DoAction(ACTION_TELEPORT_BACK);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_SOUL_RIP)
                {
                    DoCastVictim(SPELL_SOUL_RIP);
                    events.ScheduleEvent(EVENT_SOUL_RIP, urand(23000, 27000));
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_the_lich_king_spirit_bomb : public CreatureScript
{
    public:
        npc_the_lich_king_spirit_bomb() : CreatureScript("npc_the_lich_king_spirit_bomb") { }

    private:
        struct creature_script_impl : public CreatureAI
        {
            creature_script_impl(Creature* creature) : CreatureAI(creature) { }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                float x, y, z;
                me->GetPosition(x, y, z);
                z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, z);
                me->GetMotionMaster()->MoveSplinePoint(x, y, z, 5.f, false);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_GROUND), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_AT_POINT_GROUND)
                {
                    me->RemoveAllAurasOnEvade();
                    DoCastAOE(SPELL_EXPLOSION);
                    me->DespawnOrUnsummon(1000);
                }
            }

            void UpdateAI(uint32 /*diff*/) override { }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class npc_the_lich_king_broken_frostmourne : public CreatureScript
{
    public:
        npc_the_lich_king_broken_frostmourne() : CreatureScript("npc_the_lich_king_broken_frostmourne") { }

    private:
        struct creature_script_impl : public CreatureAI
        {
            creature_script_impl(Creature* creature) : CreatureAI(creature) { }

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                events.SetPhase(PHASE_OUTRO);
                events.ScheduleEvent(EVENT_OUTRO_KNOCK_BACK, 3000, 0, PHASE_OUTRO);
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_SUMMON_TERENAS)
                    events.ScheduleEvent(EVENT_OUTRO_SUMMON_TERENAS, 6000, 0, PHASE_OUTRO);
            }

            void EnterEvadeMode() override
            {
            }

            void UpdateAI(uint32 diff) override
            {
                UpdateVictim();

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_OUTRO_KNOCK_BACK:
                            DoCastAOE(SPELL_BROKEN_FROSTMOURNE_KNOCK);
                            break;
                        case EVENT_OUTRO_SUMMON_TERENAS:
                            DoCastAOE(SPELL_SUMMON_TERENAS);
                            break;
                    }
                }

                // no melee attacks
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }
};

class spell_the_lich_king_infest : public SpellScriptLoader
{
    public:
        spell_the_lich_king_infest() :  SpellScriptLoader("spell_the_lich_king_infest") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnPeriodic(AuraEffect const* /*aurEff*/)
            {
                if (GetUnitOwner()->HealthAbovePct(90))
                {
                    PreventDefaultAction();
                    Remove(AURA_REMOVE_BY_ENEMY_SPELL);
                }
            }

            void OnUpdate(AuraEffect* aurEff)
            {
                // multiply, starting from 2nd tick
                if (aurEff->GetTickNumber() == 1)
                    return;

                aurEff->SetAmount(int32(aurEff->GetAmount() * 1.15f));
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
                OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(aura_script_impl::OnUpdate, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_the_lich_king_necrotic_plague : public SpellScriptLoader
{
    public:
        spell_the_lich_king_necrotic_plague() :  SpellScriptLoader("spell_the_lich_king_necrotic_plague") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                switch (GetTargetApplication()->GetRemoveMode())
                {
                    case AURA_REMOVE_BY_ENEMY_SPELL:
                    case AURA_REMOVE_BY_EXPIRE:
                    case AURA_REMOVE_BY_DEATH:
                        break;
                    default:
                        return;
                }

                CustomSpellValues values;
                //values.AddSpellMod(SPELLVALUE_AURA_STACK, 2);
                values.AddSpellMod(SPELLVALUE_MAX_TARGETS, 1);
                GetTarget()->CastCustomSpell(SPELL_NECROTIC_PLAGUE_JUMP, values, NULL, TRIGGERED_FULL_MASK, NULL, NULL, GetCasterGUID());

                if (Unit* caster = GetCaster())
                    caster->CastSpell(caster, SPELL_PLAGUE_SIPHON, true);
            }

            void Register() override
            {
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_the_lich_king_necrotic_plague_jump : public SpellScriptLoader
{
    public:
        spell_the_lich_king_necrotic_plague_jump() :  SpellScriptLoader("spell_the_lich_king_necrotic_plague_jump") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl()
            {
                _hadAura = false;
            }

        private:
            void SelectTarget(std::list<Unit*>& targets)
            {
                targets.sort(Trinity::ObjectDistanceOrderPred(GetCaster()));
                if (targets.size() < 2)
                    return;

                targets.resize(1);
            }

            void CheckAura()
            {
                if (GetHitUnit()->HasAura(GetSpellInfo()->Id))
                    _hadAura = true;
            }

            void AddMissingStack()
            {
                if (GetHitAura() && !_hadAura && GetSpellValue()->EffectBasePoints[EFFECT_1] != AURA_REMOVE_BY_ENEMY_SPELL)
                    GetHitAura()->ModStackAmount(1);
            }

            void Register() override
            {
                BeforeHit += SpellHitFn(spell_script_impl::CheckAura);
                OnHit += SpellHitFn(spell_script_impl::AddMissingStack);
            }

            bool _hadAura;
        };

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

        public:
            aura_script_impl()
            {
                _lastAmount = 0;
            }

        private:
            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* caster = GetCaster())
                    if (caster->GetAI())
                        caster->GetAI()->SetData(DATA_PLAGUE_STACK, GetStackAmount());
            }

            void OnRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                _lastAmount = aurEff->GetAmount();

                switch (GetTargetApplication()->GetRemoveMode())
                {
                    case AURA_REMOVE_BY_EXPIRE:
                    case AURA_REMOVE_BY_DEATH:
                        break;
                    default:
                        return;
                }

                CustomSpellValues values;
                values.AddSpellMod(SPELLVALUE_AURA_STACK, GetStackAmount());
                GetTarget()->CastCustomSpell(SPELL_NECROTIC_PLAGUE_JUMP, values, NULL, TRIGGERED_FULL_MASK, NULL, NULL, GetCasterGUID());
                if (Unit* caster = GetCaster())
                    caster->CastSpell(caster, SPELL_PLAGUE_SIPHON, true);
            }

            void OnDispel(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                _lastAmount = aurEff->GetAmount();
            }

            void AfterDispel(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                // this means the stack increased so don't process as if dispelled
                if (aurEff->GetAmount() > _lastAmount)
                    return;

                CustomSpellValues values;
                values.AddSpellMod(SPELLVALUE_AURA_STACK, GetStackAmount());
                values.AddSpellMod(SPELLVALUE_BASE_POINT1, AURA_REMOVE_BY_ENEMY_SPELL); // add as marker (spell has no effect 1)
                GetTarget()->CastCustomSpell(SPELL_NECROTIC_PLAGUE_JUMP, values, NULL, TRIGGERED_FULL_MASK, NULL, NULL, GetCasterGUID());

                if (Unit* caster = GetCaster())
                    caster->CastSpell(caster, SPELL_PLAGUE_SIPHON, true);

                Remove(AURA_REMOVE_BY_ENEMY_SPELL);
            }

            void Register() override
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnDispel, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAPPLY);
                AfterEffectApply += AuraEffectRemoveFn(aura_script_impl::AfterDispel, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAPPLY);
            }

            int32 _lastAmount;
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_the_lich_king_shadow_trap_visual : public SpellScriptLoader
{
    public:
        spell_the_lich_king_shadow_trap_visual() : SpellScriptLoader("spell_the_lich_king_shadow_trap_visual") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
                    GetTarget()->CastSpell(GetTarget(), SPELL_SHADOW_TRAP_AURA, TRIGGERED_NONE);
            }

            void Register() override
            {
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_the_lich_king_shadow_trap_periodic : public SpellScriptLoader
{
    public:
        spell_the_lich_king_shadow_trap_periodic() : SpellScriptLoader("spell_the_lich_king_shadow_trap_periodic") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void CheckTargetCount(WorldObjectList& targets)
            {
                if (targets.empty())
                    return;

                GetCaster()->CastSpell((Unit*)NULL, SPELL_SHADOW_TRAP_KNOCKBACK, true);

                if (Aura* aura = GetCaster()->GetAura(SPELL_SHADOW_TRAP_AURA))
                    aura->SetDuration(0);

                if (GetCaster()->GetTypeId() == TYPEID_UNIT)
                    GetCaster()->ToCreature()->DespawnOrUnsummon(3000);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::CheckTargetCount, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_the_lich_king_quake : public SpellScriptLoader
{
    public:
        spell_the_lich_king_quake() : SpellScriptLoader("spell_the_lich_king_quake") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            bool Load() override
            {
                return GetCaster()->GetInstanceScript() != NULL;
            }

            void FilterTargets(WorldObjectList& targets)
            {
                if (GameObject* platform = ObjectAccessor::GetGameObject(*GetCaster(), GetCaster()->GetInstanceScript()->GetGuidData(DATA_ARTHAS_PLATFORM)))
                    targets.remove_if(HeightDifferenceCheck(platform, 5.0f, false));
            }

            void HandleSendEvent(SpellEffIndex /*effIndex*/)
            {
                if (GetCaster()->IsAIEnabled())
                    GetCaster()->GetAI()->DoAction(ACTION_START_ATTACK);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHit += SpellEffectFn(spell_script_impl::HandleSendEvent, EFFECT_1, SPELL_EFFECT_SEND_EVENT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_the_lich_king_ice_burst_target_search : public SpellScriptLoader
{
    public:
        spell_the_lich_king_ice_burst_target_search() : SpellScriptLoader("spell_the_lich_king_ice_burst_target_search") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void CheckTargetCount(WorldObjectList& unitList)
            {
                if (unitList.empty())
                    return;

                // if there is at least one affected target cast the explosion
                GetCaster()->CastSpell(GetCaster(), SPELL_ICE_BURST, true);

                if (GetCaster()->GetTypeId() == TYPEID_UNIT)
                {
                    GetCaster()->ToCreature()->SetReactState(REACT_PASSIVE);
                    GetCaster()->AttackStop();
                    GetCaster()->ToCreature()->DespawnOrUnsummon(500);
                }
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::CheckTargetCount, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_the_lich_king_raging_spirit : public SpellScriptLoader
{
    public:
        spell_the_lich_king_raging_spirit() : SpellScriptLoader("spell_the_lich_king_raging_spirit") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                GetHitUnit()->CastSpell(GetHitUnit(), uint32(GetEffectValue()), true);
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

class spell_the_lich_king_defile : public SpellScriptLoader
{
    public:
        spell_the_lich_king_defile() : SpellScriptLoader("spell_the_lich_king_defile") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            class ExactDistanceCheck
            {
                public:
                    ExactDistanceCheck(Unit* source, float dist) : _source(source), _dist(dist) { }

                    bool operator()(WorldObject* unit)
                    {
                        return _source->GetExactDist2d(unit) > _dist;
                    }

                private:
                    Unit* _source;
                    float _dist;
            };

            void CorrectRange(WorldObjectList& targets)
            {
                targets.remove_if(ExactDistanceCheck(GetCaster(), 10.0f * GetCaster()->GetObjectScale()));
                targets.remove_if(Trinity::UnitAuraCheck(true, SPELL_HARVEST_SOUL_VALKYR));
            }

            void ChangeDamageAndGrow()
            {
                SetHitDamage(int32(GetHitDamage() * GetCaster()->GetObjectScale()));
                GetHitUnit()->CastSpell(GetCaster(), SPELL_DEFILE_GROW, true);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::CorrectRange, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::CorrectRange, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
                OnHit += SpellHitFn(spell_script_impl::ChangeDamageAndGrow);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_the_lich_king_summon_into_air : public SpellScriptLoader
{
    public:
        spell_the_lich_king_summon_into_air() : SpellScriptLoader("spell_the_lich_king_summon_into_air") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellEffIndex effIndex)
            {
                static const Position offset = {0.0f, 0.0f, 15.0f, 0.0f};
                WorldLocation* dest = const_cast<WorldLocation*>(GetExplTargetDest());
                dest->RelocateOffset(offset);
                GetHitDest()->RelocateOffset(offset);

                // spirit bombs get higher
                if (GetSpellInfo()->Effects[effIndex].MiscValue == NPC_SPIRIT_BOMB)
                {
                    dest->RelocateOffset(offset);
                    GetHitDest()->RelocateOffset(offset);
                }
            }

            void Register() override
            {
                OnEffectHit += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_the_lich_king_soul_reaper : public SpellScriptLoader
{
    public:
        spell_the_lich_king_soul_reaper() :  SpellScriptLoader("spell_the_lich_king_soul_reaper") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnPeriodic(AuraEffect const* /*aurEff*/)
            {
                if (Unit* caster = GetCaster())
                    GetTarget()->CastSpell(caster, SPELL_SOUL_REAPER_BUFF, true);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::OnPeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DAMAGE);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_the_lich_king_valkyr_target_search : public SpellScriptLoader
{
    public:
        spell_the_lich_king_valkyr_target_search() : SpellScriptLoader("spell_the_lich_king_valkyr_target_search") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl()
            {
                target = nullptr;
            }

        private:
            void SelectTarget(WorldObjectList& targets)
            {
                if (targets.empty())
                    return;

                targets.remove_if(Trinity::UnitAuraCheck(true, GetSpellInfo()->Id));
                targets.remove_if(Trinity::UnitAuraCheck(true, SPELL_HARVEST_SOUL_VALKYR));

                if (InstanceScript* instance = GetCaster()->GetInstanceScript())
                    if (Creature* lichKing = ObjectAccessor::GetCreature(*GetCaster(), instance->GetGuidData(DATA_THE_LICH_KING)))
                        if (Spell* currentLKSpell = lichKing->GetCurrentSpell(CURRENT_GENERIC_SPELL))
                            if (currentLKSpell->GetSpellInfo()->Id == SPELL_DEFILE && currentLKSpell->m_targets.GetUnitTarget())
                                targets.remove(currentLKSpell->m_targets.GetUnitTarget());

                if (targets.empty())
                    return;

                target = Trinity::Containers::SelectRandomContainerElement(targets);
                targets.clear();
                targets.push_back(target);
                GetCaster()->GetAI()->SetGUID(target->GetGUID());
            }

            void ReplaceTarget(WorldObjectList& targets)
            {
                targets.clear();

                if (target)
                    targets.push_back(target);
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    caster->CastSpell(target, SPELL_CHARGE, true);
                    caster->m_Events.AddEvent(new DelayEventDoAction(caster, ACTION_AT_POINT_CHARGE), caster->m_Events.CalculateTime(caster->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                }
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::SelectTarget, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::ReplaceTarget, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }

            WorldObject* target;
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_the_lich_king_cast_back_to_caster : public SpellScriptLoader
{
    public:
        spell_the_lich_king_cast_back_to_caster() :  SpellScriptLoader("spell_the_lich_king_cast_back_to_caster") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                GetHitUnit()->CastSpell(GetCaster(), uint32(GetEffectValue()), true);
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

class spell_the_lich_king_life_siphon : public SpellScriptLoader
{
    public:
        spell_the_lich_king_life_siphon() : SpellScriptLoader("spell_the_lich_king_life_siphon") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void TriggerHeal()
            {
                GetHitUnit()->CastCustomSpell(SPELL_LIFE_SIPHON_HEAL, SPELLVALUE_BASE_POINT0, GetHitDamage() * 10, GetCaster(), true);
            }

            void Register() override
            {
                AfterHit += SpellHitFn(spell_script_impl::TriggerHeal);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_the_lich_king_vile_spirits : public SpellScriptLoader
{
    public:
        spell_the_lich_king_vile_spirits() : SpellScriptLoader("spell_the_lich_king_vile_spirits") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

        public:
            aura_script_impl()
            {
                _is25Man = false;
            }

        private:
            bool Load() override
            {
                _is25Man = GetUnitOwner()->GetMap()->Is25ManRaid();
                return true;
            }

            void OnPeriodic(AuraEffect const* aurEff)
            {
                if (_is25Man || ((aurEff->GetTickNumber() - 1) % 5))
                    GetTarget()->CastSpell((Unit*)NULL, GetSpellInfo()->Effects[aurEff->GetEffIndex()].TriggerSpell, true, NULL, aurEff, GetCasterGUID());
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }

            bool _is25Man;
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_the_lich_king_vile_spirits_visual : public SpellScriptLoader
{
    public:
        spell_the_lich_king_vile_spirits_visual() : SpellScriptLoader("spell_the_lich_king_vile_spirits_visual") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                Position offset = {0.0f, 0.0f, 15.0f, 0.0f};
                const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
            }

            void Register() override
            {
                OnEffectLaunch += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_the_lich_king_vile_spirit_move_target_search : public SpellScriptLoader
{
    public:
        spell_the_lich_king_vile_spirit_move_target_search() : SpellScriptLoader("spell_the_lich_king_vile_spirit_move_target_search") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl()
            {
                target = nullptr;
            }

        private:
            bool Load() override
            {
                return GetCaster()->GetTypeId() == TYPEID_UNIT;
            }

            void SelectTarget(WorldObjectList& targets)
            {
                if (targets.empty())
                    return;

                target = Trinity::Containers::SelectRandomContainerElement(targets);
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                // for this spell, all units are in target map, however it should select one to attack
                if (GetHitUnit() != target)
                    return;

                if (GetCaster()->IsAIEnabled())
                    GetCaster()->GetAI()->AttackStart(GetHitUnit());

                GetCaster()->AddThreat(GetHitUnit(), 100000.0f);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::SelectTarget, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }

            WorldObject* target;
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_the_lich_king_vile_spirit_damage_target_search : public SpellScriptLoader
{
    public:
        spell_the_lich_king_vile_spirit_damage_target_search() : SpellScriptLoader("spell_the_lich_king_vile_spirit_damage_target_search") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            bool Load() override
            {
                return GetCaster()->GetTypeId() == TYPEID_UNIT;
            }

            void CheckTargetCount(WorldObjectList& targets)
            {
                if (targets.empty())
                    return;

                // this spell has SPELL_AURA_BLOCK_SPELL_FAMILY so every next cast of this
                // searcher spell will be blocked
                if (TempSummon* summoned = GetCaster()->ToTempSummon())
                    if (Unit* summoner = summoned->GetSummoner())
                        summoner->GetAI()->SetData(DATA_VILE, 1);

                GetCaster()->CastSpell((Unit*)NULL, SPELL_SPIRIT_BURST, true);
                GetCaster()->ToCreature()->DespawnOrUnsummon(3000);
                GetCaster()->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::CheckTargetCount, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_the_lich_king_harvest_soul : public SpellScriptLoader
{
    public:
        spell_the_lich_king_harvest_soul() : SpellScriptLoader("spell_the_lich_king_harvest_soul") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            bool Load() override
            {
                return GetOwner()->GetInstanceScript() != NULL;
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                // m_originalCaster to allow stacking from different casters, meh
                if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_DEATH)
                    GetTarget()->CastSpell((Unit*)NULL, SPELL_HARVESTED_SOUL, true, NULL, NULL, GetTarget()->GetInstanceScript()->GetGuidData(DATA_THE_LICH_KING));
            }

            void Register() override
            {
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_the_lich_king_lights_favor : public SpellScriptLoader
{
    public:
        spell_the_lich_king_lights_favor() : SpellScriptLoader("spell_the_lich_king_lights_favor") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnPeriodic(AuraEffect const* /*aurEff*/)
            {
                if (Unit* caster = GetCaster())
                    if (AuraEffect* effect = GetAura()->GetEffect(EFFECT_1))
                        effect->RecalculateAmount(caster);
            }

            void CalculateBonus(AuraEffect const* /*aurEff*/, int32& amount, bool& canBeRecalculated)
            {
                canBeRecalculated = true;
                amount = 0;

                if (Unit* caster = GetCaster())
                    amount = int32(caster->GetHealthPct());
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_HEAL);
                DoEffectCalcAmount += AuraEffectCalcAmountFn(aura_script_impl::CalculateBonus, EFFECT_1, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_the_lich_king_soul_rip : public SpellScriptLoader
{
    public:
        spell_the_lich_king_soul_rip() : SpellScriptLoader("spell_the_lich_king_soul_rip") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnPeriodic(AuraEffect const* aurEff)
            {
                PreventDefaultAction();

                // shouldn't be needed, this is channeled
                if (Unit* caster = GetCaster())
                    caster->CastCustomSpell(SPELL_SOUL_RIP_DAMAGE, SPELLVALUE_BASE_POINT0, 5000 * aurEff->GetTickNumber(), GetTarget(), true, NULL, aurEff, GetCasterGUID());
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_the_lich_king_restore_soul : public SpellScriptLoader
{
    public:
        spell_the_lich_king_restore_soul() : SpellScriptLoader("spell_the_lich_king_restore_soul") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl()
            {
                instance = nullptr;
            }

        private:
            bool Load() override
            {
                instance = GetCaster()->GetInstanceScript();
                return instance != NULL;
            }

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                if (Creature* lichKing = ObjectAccessor::GetCreature(*GetCaster(), instance->GetGuidData(DATA_THE_LICH_KING)))
                    if (lichKing->IsAIEnabled())
                        lichKing->AI()->DoAction(ACTION_TELEPORT_BACK);

                if (Creature* spawner = GetCaster()->FindNearestCreature(NPC_WORLD_TRIGGER_INFINITE_AOI, 50.0f))
                    spawner->RemoveAllAurasOnEvade();

                std::list<Creature*> spirits;
                GetCaster()->GetCreatureListWithEntryInGrid(spirits, NPC_WICKED_SPIRIT, 200.0f);

                for (std::list<Creature*>::iterator itr = spirits.begin(); itr != spirits.end(); ++itr)
                {
                    (*itr)->m_Events.KillAllEvents(true);
                    (*itr)->SetReactState(REACT_PASSIVE);

                    if ((*itr)->IsAIEnabled())
                        (*itr)->AI()->EnterEvadeMode();
                }
            }

            void RemoveAura()
            {
                if (Unit* target = GetHitUnit())
                    target->RemoveAurasDueToSpell(target->GetMap()->IsHeroic() ? SPELL_HARVEST_SOULS_TELEPORT : SPELL_HARVEST_SOUL_TELEPORT);
            }

            void Register() override
            {
                OnEffectHit += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_APPLY_AURA);
                BeforeHit += SpellHitFn(spell_script_impl::RemoveAura);
            }

            InstanceScript* instance;
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_the_lich_king_dark_hunger : public SpellScriptLoader
{
    public:
        spell_the_lich_king_dark_hunger() : SpellScriptLoader("spell_the_lich_king_dark_hunger") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandleProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                int32 heal = int32(eventInfo.GetDamageInfo()->GetDamage() / 2);
                GetTarget()->CastCustomSpell(SPELL_DARK_HUNGER_HEAL, SPELLVALUE_BASE_POINT0, heal, GetTarget(), true, NULL, aurEff);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(aura_script_impl::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_the_lich_king_in_frostmourne_room : public SpellScriptLoader
{
    public:
        spell_the_lich_king_in_frostmourne_room() : SpellScriptLoader("spell_the_lich_king_in_frostmourne_room") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            bool Load() override
            {
                return GetOwner()->GetInstanceScript() != NULL;
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                // m_originalCaster to allow stacking from different casters, meh
                if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_DEATH)
                    GetTarget()->CastSpell((Unit*)NULL, SPELL_HARVESTED_SOUL, true, NULL, NULL, GetTarget()->GetInstanceScript()->GetGuidData(DATA_THE_LICH_KING));
            }

            void Register() override
            {
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_the_lich_king_summon_spirit_bomb : public SpellScriptLoader
{
    public:
        spell_the_lich_king_summon_spirit_bomb() : SpellScriptLoader("spell_the_lich_king_summon_spirit_bomb") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                GetHitUnit()->CastSpell((Unit*)NULL, uint32(GetEffectValue()), true);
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

class spell_the_lich_king_trigger_vile_spirit : public SpellScriptLoader
{
    public:
        spell_the_lich_king_trigger_vile_spirit() : SpellScriptLoader("spell_the_lich_king_trigger_vile_spirit") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ActivateSpirit()
            {
                if (Creature* target = GetHitCreature())
                    VileSpiritActivateEvent(target).Execute(0, 0);
            }

            void Register() override
            {
                OnHit += SpellHitFn(spell_script_impl::ActivateSpirit);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_the_lich_king_jump : public SpellScriptLoader
{
    public:
        spell_the_lich_king_jump() : SpellScriptLoader("spell_the_lich_king_jump") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                GetHitUnit()->RemoveAurasDueToSpell(SPELL_RAISE_DEAD);
                GetHitUnit()->CastSpell((Unit*)NULL, SPELL_JUMP_2, true);

                if (Creature* creature = GetHitCreature())
                    if (creature->IsAIEnabled())
                        creature->AI()->DoAction(ACTION_BREAK_FROSTMOURNE);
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

class spell_the_lich_king_jump_remove_aura : public SpellScriptLoader
{
    public:
        spell_the_lich_king_jump_remove_aura() : SpellScriptLoader("spell_the_lich_king_jump_remove_aura") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                GetHitUnit()->RemoveAurasDueToSpell(uint32(GetEffectValue()));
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

class spell_the_lich_king_play_movie : public SpellScriptLoader
{
    public:
        spell_the_lich_king_play_movie() : SpellScriptLoader("spell_the_lich_king_play_movie") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Player* player = GetHitPlayer())
                    player->SendMovieStart(MOVIE_FALL_OF_THE_LICH_KING);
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

class achievement_been_waiting_long_time : public AchievementCriteriaScript
{
    public:
        achievement_been_waiting_long_time() : AchievementCriteriaScript("achievement_been_waiting_long_time") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            return target && target->GetAI()->GetData(DATA_PLAGUE_STACK) >= 30;
        }
};

class achievement_neck_deep_in_vile : public AchievementCriteriaScript
{
    public:
        achievement_neck_deep_in_vile() : AchievementCriteriaScript("achievement_neck_deep_in_vile") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            return target && !target->GetAI()->GetData(DATA_VILE);
        }
};

void AddSC_boss_the_lich_king()
{
    new boss_the_lich_king();
    new npc_the_lich_king_tirion_fordring();
    new npc_the_lich_king_terenas_menethil();
    new npc_the_lich_king_shambling_horror();
    new npc_the_lich_king_drudge_ghoul();
    new npc_the_lich_king_raging_spirit();
    new npc_the_lich_king_valkyr_shadowguard();
    new npc_the_lich_king_strangulate_vehicle();
    new npc_the_lich_king_spirit_warden();
    new npc_the_lich_king_spirit_bomb();
    new npc_the_lich_king_broken_frostmourne();

    new spell_the_lich_king_infest();
    new spell_the_lich_king_necrotic_plague();
    new spell_the_lich_king_necrotic_plague_jump();
    new spell_the_lich_king_shadow_trap_visual();
    new spell_the_lich_king_shadow_trap_periodic();
    new spell_the_lich_king_quake();
    new spell_the_lich_king_ice_burst_target_search();
    new spell_the_lich_king_raging_spirit();
    new spell_the_lich_king_defile();
    new spell_the_lich_king_summon_into_air();
    new spell_the_lich_king_soul_reaper();
    new spell_the_lich_king_valkyr_target_search();
    new spell_the_lich_king_cast_back_to_caster();
    new spell_the_lich_king_life_siphon();
    new spell_the_lich_king_vile_spirits();
    new spell_the_lich_king_vile_spirits_visual();
    new spell_the_lich_king_vile_spirit_move_target_search();
    new spell_the_lich_king_vile_spirit_damage_target_search();
    new spell_the_lich_king_harvest_soul();
    new spell_the_lich_king_lights_favor();
    new spell_the_lich_king_soul_rip();
    new spell_the_lich_king_restore_soul();
    new spell_the_lich_king_dark_hunger();
    new spell_the_lich_king_in_frostmourne_room();
    new spell_the_lich_king_summon_spirit_bomb();
    new spell_the_lich_king_trigger_vile_spirit();
    new spell_the_lich_king_jump();
    new spell_the_lich_king_jump_remove_aura();
    new spell_trigger_spell_from_caster("spell_the_lich_king_mass_resurrection", SPELL_MASS_RESURRECTION_REAL);
    new spell_the_lich_king_play_movie();

    new achievement_been_waiting_long_time();
    new achievement_neck_deep_in_vile();
}

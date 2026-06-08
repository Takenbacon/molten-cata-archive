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

/* ScriptData
SDName: boss_illidan_stormrage
SD%Complete: 90
SDComment: Somewhat of a workaround for Parasitic Shadowfiend, unable to summon GOs for Cage Trap.
SDCategory: Black Temple
EndScriptData */

#include "black_temple.h"
#include "MoveSplineInit.h"
#include "MoveSpline.h"

// Other defines
#define CENTER_X            676.740f
#define CENTER_Y            305.297f
#define CENTER_Z            353.192f

enum Say
{
    // Akama
    TALK_BEWARE                     = 0,
    TALK_LEAVE                      = 1,
    TALK_END,
    TALK_COMBAT,
    // Illidan
    TALK_AKAMA_LEAVE                = 0,
    TALK_SLAY                       = 1,
    TALK_PHASE_2                    = 2,
    TALK_SUMMON_FLAMES              = 3,
    TALK_EYE_BLAST                  = 4,
    TALK_PHASE_4                    = 5,
    TALK_ENRAGE                     = 6,
    TALK_SPELL                      = 7,
    TALK_DUPLICITY                  = 8,
    TALK_BOLD                       = 9,
    TALK_AGGRO                      = 10,
    TALK_PHASE_5                    = 11,
    TALK_MAIEV                      = 12,
    TALK_SOFTENRAGE                 = 13,
    TALK_DEATH                      = 14,
    // Maiev Shadowsong
    SAY_MAIEV_SHADOWSONG_TAUNT      = 0,
    TALK_MAIEV_1,
    TALK_MAIEV_2,
    TALK_MAIEV_3,
    TALK_MAIEV_4,
    // Flame of Azzinoth
    EMOTE_AZZINOTH_GAZE             = 0
};

enum Spells
// Normal Form
{
    SPELL_SHEAR                     =   41032, // 41032 is bugged, cannot be block/dodge/parry// Reduces Max. Health by 60% for 7 seconds. Can stack 19 times. 1.5f second cast
    SPELL_FLAME_CRASH               =   40832,
    SPELL_DRAW_SOUL                 =   40904,
    SPELL_PARASITIC_SHADOWFIEND     =   41917,
    SPELL_PARASITIC_SHADOWFIEND2    =   41914,
    SPELL_SUMMON_PARASITICS         =   41915,
    SPELL_AGONIZING_FLAMES          =   40932,
    SPELL_ENRAGE                    =   40683,
// Flying (Phase 2)
    SPELL_THROW_GLAIVE              =   39635,
    SPELL_THROW_GLAIVE2             =   39849, // Animation for the spell above
    SPELL_GLAIVE_RETURNS            =   39873,
    SPELL_SUMMON_GLAIVE             =   41466,
    SPELL_FIREBALL                  =   40598,
    SPELL_DARK_BARRAGE              =   40585,
// Demon Form
    SPELL_DEMON_TRANSFORM_1         =   40511,
    SPELL_DEMON_TRANSFORM_2         =   40398,
    SPELL_DEMON_TRANSFORM_3         =   40510,
    SPELL_DEMON_FORM                =   40506,
    SPELL_SHADOW_BLAST              =   41078,
    SPELL_FLAME_BURST               =   41126,
    SPELL_FLAME_BURST_EFFECT        =   41131, // The actual damage. Have each player cast it on itself (workaround)
// Other Illidan spells
    SPELL_KNEEL                     =   39656, // Before beginning encounter, this is how he appears (talking to skully).
    SPELL_SHADOW_PRISON             =   40647,
    SPELL_DEATH                     =   41220,
    SPELL_BERSERK                   =   45078,
    SPELL_DUAL_WIELD                =   42459,
    SPELL_SUMMON_MAIEV              =   40403,
// Phase Normal spells
    SPELL_FLAME_CRASH_EFFECT        =   40836,
    SPELL_SUMMON_SHADOWDEMON        =   41117,
    SPELL_SHADOWFIEND_PASSIVE       =   41913,
    SPELL_SHADOW_DEMON_PASSIVE      =   41079,
    SPELL_CONSUME_SOUL              =   41080,
    SPELL_PARALYZE                  =   41083,
    SPELL_PURPLE_BEAM               =   39123,
    SPELL_FRENZY                    =   44779,
    SPELL_TELEPORT_MAIEV            =   41221,
// Phase Flight spells
    SPELL_SUMMON_FLAME              =   39855,
    SPELL_AZZINOTH_CHANNEL          =   39857, // Glaives cast it on Flames. Not sure if this is the right spell.
    SPELL_EYE_BLAST_TRIGGER         =   40017,
    SPELL_EYE_BLAST                 =   39908,
    SPELL_BLAZE_EFFECT              =   40610,
    SPELL_BLAZE_SUMMON              =   40637,
    SPELL_DEMON_FIRE                =   40029,
    SPELL_FLAME_BLAST               =   40631,
    SPELL_CHARGE                    =   41581,  
    SPELL_UNCAGED_WRATH             =   39869,
// Akama spells
    SPELL_AKAMA_DOOR_CHANNEL        =   41268,
    SPELL_DEATHSWORN_DOOR_CHANNEL   =   41269,
    SPELL_AKAMA_DOOR_FAIL           =   41271, // Not sure where this is really used...
    SPELL_HEALING_POTION            =   40535,
    SPELL_CHAIN_LIGHTNING           =   40536,
// Maiev spells
    SPELL_CAGE_TRAP_DUMMY           =   40761, // Put this in DB for cage trap GO.
    SPELL_CAGED                     =   40695,
    SPELL_CAGE_TRAP_SUMMON          =   40694, // Summons a Cage Trap GO (bugged) on the ground along with a Cage Trap Disturb Trigger mob (working)
    SPELL_CAGE_TRAP_BEAM            =   40713,
    SPELL_TELEPORT_VISUAL           =   41232,
    SPELL_SHADOW_STRIKE             =   40685,
    SPELL_THROW_DAGGER              =   41152,
    SPELL_FAN_BLADES                =   51723  // bugged visual
};

enum Misc
{
    EQUIP_ID_MAIN_HAND              = 32837,
    EQUIP_ID_OFF_HAND               = 32838,
    EQUIP_ID_MAIN_HAND_MAIEV        = 44850,

    MODEL_INVISIBLE                 = 11686,
    MODEL_ILLIDAN                   = 21135,
    MODEL_BLADE                     = 21431
};

/**** Creature Summon and Recognition IDs ****/
enum CreatureEntry
{
    NPC_BLADE_OF_AZZINOTH               = 22996,
    NPC_FLAME_OF_AZZINOTH               = 22997,
    NPC_SHADOW_DEMON                    = 23375,
    NPC_DEMON_FIRE                      = 23069,
    NPC_FLAME_CRASH                     = 23336,
    NPC_GLAIVE_TARGET                   = 23448,
    NPC_ILLIDAN_DOOR_TRIGGER            = 23412,
    NPC_SPIRIT_OF_OLUM                  = 23411,
    NPC_SPIRIT_OF_UDALO                 = 23410,
    NPC_ILLIDARI_ELITE                  = 23226,
    NPC_PARASITIC_SHADOWFIEND           = 23498,
    NPC_CAGE_TRAP_TRIGGER               = 23292,
    NPC_EYE_BLAST_TRIGGER               = 23070,
};

enum Actions : int32
{
    ACTION_AKAMA_LEAVE,
    ACTION_FLAME_DIED,
    ACTION_END_FIGHT
};

/*** Phase Names ***/
enum PhaseIllidan
{
    PHASE_1,
    PHASE_2_INTERMISSION,
    PHASE_2,
    PHASE_3,
    PHASE_4_INTERMISSION,
    PHASE_4,
    PHASE_4_END_INTERMISSION,
    PHASE_5,
    PHASE_MAIEV_INTERMISSION,
    PHASE_DEATH
}; // Maiev uses the same phase

enum PhaseAkama
{
    PHASE_AKAMA_NULL                =   0,
    PHASE_CHANNEL                   =   1,
    PHASE_WALK                      =   2,
    PHASE_TALK                      =   3,
    PHASE_FIGHT_ILLIDAN             =   4,
    PHASE_FIGHT_MINIONS             =   5,
    PHASE_RETURN                    =   6
};

enum EventIllidan
{
    EVENT_NULL                      =   0,
    EVENT_BERSERK                   =   1,
    // normal phase
    EVENT_TAUNT                     =   2,
    EVENT_SHEAR                     =   3,
    EVENT_FLAME_CRASH               =   4,
    EVENT_PARASITIC_SHADOWFIEND     =   5,
    EVENT_PARASITE_CHECK            =   6,
    EVENT_DRAW_SOUL                 =   7,
    EVENT_AGONIZING_FLAMES          =   8,
    EVENT_TRANSFORM_NORMAL          =   9,
    EVENT_ENRAGE                    =   10,
    EVENT_SUMMON_MAIEV,
    // flight phase
    EVENT_FIREBALL,
    EVENT_DARK_BARRAGE,
    EVENT_EYE_BLAST,
    EVENT_MOVE_POINT,
    EVENT_SET_FACING,
    EVENT_TOSS_BLADES,
    EVENT_RETRIEVE_BLADES,
    EVENT_LAND,
    EVENT_PHASE_3,
    EVENT_PHASE_4,
    EVENT_PHASE_SWITCH,
    EVENT_SOFT_ENRAGE,
    EVENT_CHECK_FLAMES,
    // demon phase
    EVENT_SHADOW_BLAST,
    EVENT_FLAME_BURST,
    EVENT_SHADOWDEMON,
    EVENT_TRANSFORM_DEMON,
};

enum EventMaiev
{
    EVENT_MAIEV_NULL                =   0,
    EVENT_MAIEV_STEALTH             =   1,
    EVENT_MAIEV_TAUNT               =   2,
    EVENT_MAIEV_SHADOW_STRIKE       =   3,
    EVENT_MAIEV_THROW_DAGGER        =   4,
    EVENT_MAIEV_TRAP                =   5,
    EVENT_MAIEV_TALK
};

enum EventAkama : uint32
{
    EVENT_NONE,
    EVENT_STAIR_EVENT,
    EVENT_MINION_EVENT,
    EVENT_START_EVENT,
    EVENT_FIGHT_EVENT,
    EVENT_CHECK_ILLIDAN_EVENT,
    EVENT_SUMMON_MINIONS
};

/* ################## TO DO CONVERT THIS UGLINESS TO CREATURE TEXT ##################

SET @AKAMA   := 23089;
SET @ILLIDAN := 22917;
SET @MAIEV   := 23197;
DELETE FROM `creature_text` WHERE `entry`=@AKAMA AND `groupid` IN (2,3,4);
DELETE FROM `creature_text` WHERE `entry`=@ILLIDAN AND `groupid` IN (8,9,10,11,12,13,14);
DELETE FROM `creature_text` WHERE `entry`=@MAIEV AND `groupid` IN (1,2,3,4);
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(@ILLIDAN,8,0, "Akama... your duplicity is hardly surprising. I should have slaughtered you and your malformed brethren long ago.",14,0,100,0,0,11463, 'Illidan SAY_XXXXXXXXXXX'),
(@AKAMA,2,0, "We've come to end your reign, Illidan. My people and all of Outland shall be free!",14,0,100,25,0,11389, 'Akama SAY_XXXXXXXXXXX'),
(@ILLIDAN,9,0, "Boldly said. But I remain unconvinced.",14,0,100,396,0,11464, 'Illidan SAY_XXXXXXXXXXX'),
(@AKAMA,3,0, "The time has come! The moment is at hand!",14,0,100,22,0,11380, 'Akama SAY_XXXXXXXXXXX'),
(@ILLIDAN,10,0, "You are not prepared!",14,0,100,406,0,11466, 'Illidan SAY_XXXXXXXXXXX'),
(@ILLIDAN,11,0, "Is this it, mortals? Is this all the fury you can muster?",14,0,100,0,0,11476, 'Illidan SAY_XXXXXXXXXXX'),
(@MAIEV,1,0, "Their fury pales before mine, Illidan. We have some unsettled business between us.",14,0,100,5,0,11491, 'Maiev Shadowsong SAY_XXXXXXXXXXX'),
(@ILLIDAN,12,0, "Maiev... How is this even possible?",14,0,100,1,0,11477, 'Illidan SAY_XXXXXXXXXXX'),
(@MAIEV,2,0, "My long hunt is finally over. Today, Justice will be done!",14,0,100,15,0,11492, 'Maiev Shadowsong SAY_XXXXXXXXXXX'),
(@ILLIDAN,13,0, "Feel the hatred of ten thousand years!",14,0,100,396,0,11470, 'Illidan SAY_XXXXXXXXXXX'),
(@MAIEV,3,0, "It is finished. You are beaten.",14,0,100,0,0,11496, 'Maiev Shadowsong SAY_XXXXXXXXXXX'),
(@ILLIDAN,14,0, "You have won... Maiev. But the huntress... is nothing without the hunt. You... are nothing... without me.",14,0,100,65,0,11478, 'Illidan SAY_XXXXXXXXXXX'),
(@MAIEV,4,0, "He is right. I feel nothing... I am nothing... Farewell, champions.",14,0,100,0,0,11497, 'Maiev Shadowsong SAY_XXXXXXXXXXX'),
(@AKAMA,4,0, "The Light will fill these dismal halls once again. I swear it.",14,0,100,0,0,11387, 'Akama SAY_XXXXXXXXXXX');

*/

static const Position aEyeBeamPos[4][2] =
{
    {
        { 656.3f, 300.2f, 354.2f },
        { 704.1f, 267.2f, 353.f },
    },
    {
        { 657.1f, 260.0f, 353.f },
        { 696.6f, 307.2f, 354.2f },
    },
    {
        { 696.6f, 307.2f, 354.2f },
        { 651.6f, 345.7f, 353.f },
    },
    {
        { 649.6f, 309.1f, 353.9f },
        { 706.05f, 342.2f, 353.f }
    }
};

static const Position aGlaivePos[2] =
{
    { 676.22f, 325.23f, 354.31f },
    { 678.05f, 285.22f, 354.32f }
};

static const Position aIllidanFlightPos = { 697.45f, 305.92f, 354.5f, 3.12f };
static const Position aAkamaWp[28] =
{
    { 543.2f, 283.4f, 271.4f },
    { 575.4f, 306.2f, 272.2f },
    { 654.7f, 305.6f, 271.7f, 6.28f }, // Start
    { 679.7f, 359.3f, 271.7f },
    { 692.6f, 373.6f, 271.7f },
    { 698.5f, 377.3f, 271.83f },
    { 705.2f, 377.0f, 274.5f },
    { 716.4f, 373.6f, 278.8f },
    { 727.7f, 364.9f, 287.2f },
    { 738.8f, 349.0f, 298.7f },
    { 744.6f, 334.9f, 307.85f },
    { 747.6f, 318.5f, 311.85f },
    { 754.81f, 304.2f, 312.15f, 6.275f },  // Channel
    { 769.9f, 300.04f, 312.3f },
    { 775.77f, 298.32f, 316.7f },
    { 796.11f, 292.3f, 319.8f },
    { 797.78f, 281.75f, 325.8f },
    { 795.38f, 261.47f, 341.5f },
    { 783.5f, 247.5f, 341.6f },
    { 765.33f, 238.6f, 353.7f },
    { 740.4f, 242.85f, 353.07f, 1.33f }, // pre illidan
    { 742.14f, 299.f, 353.f, 2.97f }, // start illidan
    { 742.94f, 343.3f, 353.f },
    { 762.2f, 367.95f, 353.4f },
    { 775.7f, 368.65f, 347.95f },
    { 789.0f, 360.12f, 341.4f },
    { 792.8f, 338.7f, 335.2f },
    { 787.6f, 304.82f, 320.75f } // fight minions
};

static const std::pair<uint32, Position> spiritPosPair[2] =
{
    { NPC_SPIRIT_OF_UDALO, { 752.1f, 310.31f, 312.1f, 6.28f } },
    { NPC_SPIRIT_OF_OLUM, { 751.91f, 298.32f, 312.1f, 6.28f } }
};

struct Animation // For the demon transformation
{
    uint32 aura, unaura, timer, size, displayid, phase;
    bool equip;
};

static const Animation DemonTransformation[10]=
{
    {SPELL_DEMON_TRANSFORM_1, 0, 1000, 0, 0, 6, true},
    {SPELL_DEMON_TRANSFORM_2, SPELL_DEMON_TRANSFORM_1, 4000, 0, 0, 6, true},
    {0, 0, 3000, 1073741824, 21322, 6, false}, // stunned, cannot cast demon form
    {SPELL_DEMON_TRANSFORM_3, SPELL_DEMON_TRANSFORM_2, 3500, 0, 0, 6, false},
    {SPELL_DEMON_FORM, SPELL_DEMON_TRANSFORM_3, 0, 0, 0, 4, false},
    {SPELL_DEMON_TRANSFORM_1, 0, 1000, 0, 0, 6, false},
    {SPELL_DEMON_TRANSFORM_2, SPELL_DEMON_TRANSFORM_1, 4000, 0, 0, 6, false},
    {0, SPELL_DEMON_FORM, 3000, 1069547520, 21135, 6, false},
    {SPELL_DEMON_TRANSFORM_3, SPELL_DEMON_TRANSFORM_2, 3500, 0, 0, 6, true},
    {0, SPELL_DEMON_TRANSFORM_3, 0, 0, 0, 8, true}
};

static const uint32 m_glaiveSpells[2] = { SPELL_THROW_GLAIVE, SPELL_THROW_GLAIVE2 };
static const std::string akamaSay[7] = 
{
    { "This door is all that stands between us and the Betrayer. Stand aside, friends." },
    { "I cannot do this alone..." },
    { "You are not alone, Akama." },
    { "Your people will always be with you!" },
    { "I thank you for your aid, brothers. Our people will be redeemed!" },
    { "Be wary, friends. The Betrayer meditates in the court just beyond." },
    { "Let us finish what we've started. I will lead you to Illidan's abode once you've recovered your strength." }
};

class AggroEvent : public BasicEvent
{
public:
    AggroEvent(Creature* creature) : me(creature) { }

private:
    bool Execute(uint64 /*time*/, uint32 /*diff*/)
    {
        me->SetReactState(REACT_AGGRESSIVE);
        
        if (me->AI())
            me->AI()->DoZoneInCombat(me);
        return true;
    }

    Creature* me;
};

class boss_illidan_stormrage : public CreatureScript
{
public:
    boss_illidan_stormrage() : CreatureScript("boss_illidan_stormrage") {}

    class ai_impl : public BossAI
    {
    public:
        ai_impl(Creature* pCreature) : BossAI(pCreature, DATA_ILLIDAN_STORMRAGE), m_uiPhase(1), m_uiPrevPhase(1), m_bAkamaSent(false), m_bInitial(true), m_bMaievSummoned(false), m_uiEnrageTimer(0), m_uiShadowFiendCounter(0) {}

        void Reset() override
        {
            _Reset();

            DoCast(me, SPELL_DUAL_WIELD, true);
            me->AddAura(SPELL_KNEEL, me);
            me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, 0);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->SetDisableGravity(false);
            me->SetWalk(true);
  
            me->SetReactState(REACT_PASSIVE);

            m_lBladesList.clear();

            m_uiPhase = PHASE_1;
            m_uiPrevPhase = PHASE_1;
            m_uiFlamesDead = 0;
            m_bAkamaSent = false;
            m_bMaievSummoned = false;
            m_uiEnrageTimer = 20 * MINUTE * IN_MILLISECONDS;
            m_uiThreatTimer = 1000;
            m_uiShadowFiendCounter = 0;
            m_killerGuid.Clear();

            if (!m_bInitial)
            {
                if (Creature* pAkama = GetAkama())
                    pAkama->DespawnOrUnsummon();

                me->SummonCreature(NPC_AKAMA, aAkamaWp[20]);
            }
            else
                m_bInitial = false;

            if (Creature* pMaiev = GetMaiev())
                pMaiev->DespawnOrUnsummon();

            SetEquipmentSlots(false, EQUIP_UNEQUIP, EQUIP_UNEQUIP, EQUIP_NO_CHANGE);
            SetCombatMovement(true);
        }

        void EnterCombat(Unit*) override
        {
            _EnterCombat();

            SetPhase(PHASE_1);
        }

        void SetGUID(ObjectGuid guid, int32) override
        {
            m_killerGuid = guid;
        }

        void JustSummoned(Creature* pSummoned) override
        {
            if (pSummoned->GetEntry() != NPC_MAIEV_SHADOWSONG && pSummoned->GetEntry() != NPC_AKAMA)
                summons.Summon(pSummoned);

            if (pSummoned->GetEntry() == NPC_PARASITIC_SHADOWFIEND && ++m_uiShadowFiendCounter > 100)
                pSummoned->DespawnOrUnsummon();
        }

        void SummonedCreatureDespawn(Creature* pSummoned) override
        {
            if (pSummoned->GetEntry() == NPC_PARASITIC_SHADOWFIEND && m_uiShadowFiendCounter)
                --m_uiShadowFiendCounter;

            summons.Despawn(pSummoned);
        }

        void SpellHit(Unit* /*caster*/, const SpellInfo* spell) override
        {
            if (spell->Id == SPELL_GLAIVE_RETURNS) // Re-equip our warblades!
            {
                if (!me->GetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID))
                    SetEquipmentSlots(false, EQUIP_ID_MAIN_HAND, EQUIP_NO_CHANGE, EQUIP_NO_CHANGE);
                else
                    SetEquipmentSlots(false, EQUIP_NO_CHANGE, EQUIP_ID_OFF_HAND, EQUIP_NO_CHANGE);
                me->SetByteValue(UNIT_FIELD_BYTES_2, 0, SHEATH_STATE_MELEE);
            }
        }

        void CheckThreat()
        {
            m_uiThreatTimer = 2000;

            ThreatContainer::StorageType const& tList = me->getThreatManager().getThreatList();
            for (HostileReference* pRef : tList)
            {
                if (Unit* pUnit = ObjectAccessor::GetUnit(*me, pRef->getUnitGuid()))
                {
                    if (pUnit->GetTypeId() == TYPEID_PLAYER)
                        return;
                }
            }

            me->RemoveAllAurasOnEvade();
            EnterEvadeMode();
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (me->HealthBelowPct(2) && !me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE))
            {
                if (attacker->GetGUID() != m_killerGuid)
                {
                    damage = 0;

                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);

                    me->AddAura(SPELL_DEMON_TRANSFORM_2, me);
                    events.Reset();

                    if (Creature* pMaiev = GetMaiev())
                    {
                        pMaiev->RemoveAllAurasOnEvade();
                        pMaiev->SetFullHealth();
                        DoCast(pMaiev, SPELL_TELEPORT_MAIEV, true);
                        pMaiev->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                        pMaiev->AI()->DoAction(ACTION_AKAMA_LEAVE);
                    }
                }
                return;
            }
            else if (!me->HasUnitState(UNIT_STATE_CASTING))
            {
                switch (m_uiPhase)
                {
                case PHASE_1:
                    if (me->HealthBelowPctDamaged(65, damage))
                    {
                        Talk(TALK_PHASE_2);
                        me->SetReactState(REACT_PASSIVE);
                        AttackStop();
                        me->GetMotionMaster()->MoveIdle();
                        me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_HOVER);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                        me->SetWalk(false);
                        me->SetDisableGravity(true);
                        me->HandleEmoteCommand(EMOTE_ONESHOT_LIFTOFF);

                        SetPhase(PHASE_2_INTERMISSION);
                    }
                    else if (!m_bAkamaSent)
                    {
                        if (me->HealthBelowPctDamaged(90, damage))
                        {
                            m_bAkamaSent = true;
                            Talk(TALK_AKAMA_LEAVE);

                            if (Creature* pAkama = GetAkama())
                                if (pAkama->IsAIEnabled())
                                    pAkama->AI()->DoAction(ACTION_AKAMA_LEAVE);
                        }
                    }
                    break;
                case PHASE_3:
                case PHASE_4:
                    if (me->HealthBelowPctDamaged(31, damage) && !m_bMaievSummoned)
                    {
                        m_bMaievSummoned = true;
                        SetPhase(PHASE_MAIEV_INTERMISSION);
                        return;
                    }
                    break;
                }
            }
        }

        void DoAction(int32 iAction) override
        {
            if (iAction == ACTION_FLAME_DIED)
            {
                ++m_uiFlamesDead;

                if (m_uiFlamesDead >= 2)
                {
                    events.ScheduleEvent(EVENT_RETRIEVE_BLADES, 5000);
                    events.CancelEvent(EVENT_EYE_BLAST);
                }
            }
        }

        void SpellHitTarget(Unit*, const SpellInfo* spell) override
        {
            switch (spell->Id)
            {
            case SPELL_SHEAR:
                Talk(TALK_SPELL);
                break;
            }
        }

        void SetPhase(uint32 phase)
        {
            events.Reset();
                                                                         // previous phase
            if (phase != PHASE_1 && phase != PHASE_MAIEV_INTERMISSION && m_uiPhase != PHASE_MAIEV_INTERMISSION)
                DoResetThreat();

            switch (phase)
            {
            case PHASE_1:
                events.ScheduleEvent(EVENT_FLAME_CRASH, 20000 + rand32() % 5000);
                events.ScheduleEvent(EVENT_SHEAR, 12000 + rand32() % 4000);
                events.ScheduleEvent(EVENT_DRAW_SOUL, 30000 + rand32() % 10000);
                events.ScheduleEvent(EVENT_PARASITIC_SHADOWFIEND, 30000);
                break;
            case PHASE_2_INTERMISSION:
                events.ScheduleEvent(EVENT_MOVE_POINT, 1500);
                break;
            case PHASE_2:
                events.ScheduleEvent(EVENT_FIREBALL, 8000);
                events.ScheduleEvent(EVENT_EYE_BLAST, 24000);
                events.ScheduleEvent(EVENT_DARK_BARRAGE, 12000);
                events.ScheduleEvent(EVENT_CHECK_FLAMES, 500);
                break;
            case PHASE_3:
                if (m_uiPhase == PHASE_2)
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                    me->SetReactState(REACT_AGGRESSIVE);
                }

                SetCombatMovement(true);

                if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 0, 0, true))
                {
                    me->AddThreat(pTarget, 3000.f);
                    AttackStart(pTarget);
                    me->GetMotionMaster()->MoveChase(pTarget);
                }

                events.ScheduleEvent(EVENT_FLAME_CRASH, 20000 + rand32() % 5000);
                events.ScheduleEvent(EVENT_SHEAR, 12000 + rand32() % 4000);
                events.ScheduleEvent(EVENT_DRAW_SOUL, 30000 + rand32() % 10000);
                events.ScheduleEvent(EVENT_PARASITIC_SHADOWFIEND, 30000);
                events.ScheduleEvent(EVENT_AGONIZING_FLAMES, 12000 + rand32() % 6000);
                events.ScheduleEvent(EVENT_PHASE_4, 40000 + rand32() % 15000);
                break;
            case PHASE_4_INTERMISSION:
                SetCombatMovement(false);
                me->GetMotionMaster()->Clear();
                Talk(TALK_PHASE_4);
                DoCast(SPELL_DEMON_TRANSFORM_1);
                break;
            case PHASE_4:
                events.ScheduleEvent(EVENT_FLAME_BURST, 6000);
                events.ScheduleEvent(EVENT_SHADOW_BLAST, 1200);
                events.ScheduleEvent(EVENT_SHADOWDEMON, 30000 + rand32() % 10000);
                events.ScheduleEvent(EVENT_PHASE_SWITCH, 60000);
                break;
            case PHASE_4_END_INTERMISSION:
                break;
            case PHASE_MAIEV_INTERMISSION:
                DoCast(SPELL_SHADOW_PRISON);
                Talk(TALK_PHASE_5);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                events.ScheduleEvent(EVENT_SUMMON_MAIEV, 7000);
                AttackStop();
                me->SetReactState(REACT_PASSIVE);
                break;
            case PHASE_5:
                SetCombatMovement(true);

                if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 0, 0, true))
                {
                    AttackStart(pTarget);
                    me->GetMotionMaster()->MoveChase(pTarget);
                }

                events.ScheduleEvent(EVENT_FLAME_CRASH, 20000 + rand32() % 5000);
                events.ScheduleEvent(EVENT_SHEAR, 12000 + rand32() % 4000);
                events.ScheduleEvent(EVENT_DRAW_SOUL, 30000 + rand32() % 10000);
                events.ScheduleEvent(EVENT_PARASITIC_SHADOWFIEND, 30000);
                events.ScheduleEvent(EVENT_AGONIZING_FLAMES, 12000 + rand32() % 6000);
                events.ScheduleEvent(EVENT_PHASE_4, 40000 + rand32() % 15000);
                events.ScheduleEvent(EVENT_SOFT_ENRAGE, 35000);
                break;
            }

            m_uiPrevPhase = m_uiPhase;
            m_uiPhase = phase;
        }

        void CheckFlames()
        {
            events.ScheduleEvent(EVENT_CHECK_FLAMES, 1000);

            ThreatContainer::StorageType const& tList = me->getThreatManager().getThreatList();
            for (auto pRef : tList)
            {
                if (Unit* pUnit = ObjectAccessor::GetUnit(*me, pRef->getUnitGuid()))
                {
                    if (pUnit->GetTypeId() != TYPEID_PLAYER)
                        continue;

                    float fDist_1, fDist_2 = 0.0f;

                    fDist_1 = pUnit->GetExactDist2d(&aGlaivePos[0]);
                    fDist_2 = pUnit->GetExactDist2d(&aGlaivePos[1]);

                    if ((fDist_1 > 26.f) && (fDist_2 > 26.f))
                    {
                        std::list<Creature*> m_lFlames;
                        GetCreatureListWithEntryInGrid(m_lFlames, me, NPC_FLAME_OF_AZZINOTH, 150.f);

                        for (Creature* pCreature : m_lFlames)
                        {
                            if (pCreature->HasAura(SPELL_UNCAGED_WRATH) || !pCreature->IsAlive())
                                continue;

                            pCreature->CastSpell(pUnit, SPELL_CHARGE, true);
                            pCreature->CastSpell(pCreature, SPELL_UNCAGED_WRATH, true);
                            return;
                        }
                    }
                }
            }
        }

        void AddToGlaiveList(ObjectGuid guid)
        {
            m_lBladesList.push_back(guid);
        }

        void CastEyeBlast()
        {
            Talk(TALK_EYE_BLAST);

            uint8 startOffset = 0 + rand() % 3;
            uint8 startPoint = urand(0, 1);

            if (Creature* Trigger = me->SummonCreature(NPC_EYE_BLAST_TRIGGER, aEyeBeamPos[startOffset][startPoint], TEMPSUMMON_TIMED_DESPAWN, 28000))
            {
                Trigger->SetSpeed(MOVE_WALK, 0.8f);
                Trigger->SetWalk(true);
                Trigger->AddAura(SPELL_EYE_BLAST_TRIGGER, Trigger);
                Trigger->GetMotionMaster()->MoveSplinePoint(aEyeBeamPos[startOffset][startPoint ? 0 : 1]);
                Trigger->DespawnOrUnsummon(Trigger->GetSplineDuration() + 2500);

                me->SetTarget(Trigger->GetGUID());
                DoCast(Trigger, SPELL_EYE_BLAST);
            }

            events.ScheduleEvent(EVENT_EYE_BLAST, 28000 + 28000);
        }

        void TossGlaives()
        {
            std::list<Creature*> m_lGlaives;
            GetCreatureListWithEntryInGrid(m_lGlaives, me, NPC_GLAIVE_TARGET, 80.f);

            uint8 spell = 0;
            for (Creature* glaive : m_lGlaives)
            {
                DoCast(glaive, m_glaiveSpells[spell], true);

                if (spell < 1)
                    ++spell;
            }

            SetEquipmentSlots(false, EQUIP_UNEQUIP, EQUIP_UNEQUIP, EQUIP_NO_CHANGE);
        }

        void ReturnGlaives()
        {
            std::list<Creature*> m_lGlaives;
            GetCreatureListWithEntryInGrid(m_lGlaives, me, NPC_GLAIVE_TARGET, 80.f);

            for (Creature* glaive : m_lGlaives)
                glaive->CastSpell(me, SPELL_GLAIVE_RETURNS, true);

            m_lGlaives.clear();
            
            for (ObjectGuid guid : m_lBladesList)
            {
                if (Creature* pCreature = ObjectAccessor::GetCreature(*me, guid))
                    pCreature->DespawnOrUnsummon(500);
            }

            m_lBladesList.clear();
            
            events.CancelEvent(EVENT_DARK_BARRAGE);
            events.CancelEvent(EVENT_FIREBALL);

            events.ScheduleEvent(EVENT_LAND, 3500);
        }

        void Land()
        {
            me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, 0);
            me->SetDisableGravity(false);
            me->SetWalk(true);
            me->SendMovementUpdate();
            me->HandleEmoteCommand(EMOTE_ONESHOT_LAND);
            me->SetReactState(REACT_AGGRESSIVE);

            events.ScheduleEvent(EVENT_PHASE_3, 2500);
        }

        void GetPhaseAndSet() 
        {
            if (m_uiPhase == PHASE_4)
            {
                DoCast(SPELL_DEMON_TRANSFORM_1);
                SetPhase(PHASE_4_END_INTERMISSION);
            }
            else
                SetPhase(HealthBelowPct(31) ? PHASE_5 : PHASE_3); 
        }

        void MovementInform(uint32 uiType, uint32 uiPointId) override
        {
            if (uiType != POINT_MOTION_TYPE)
                return;

            switch (uiPointId)
            {
            case 1:
                events.ScheduleEvent(EVENT_SET_FACING, 2750);
                break;
            }
        }

        void UpdateAI(uint32 uiDiff) override
        {
            if (!UpdateVictim())
                return;

            if (!me->HasAura(SPELL_BERSERK))
            {
                if (m_uiEnrageTimer <= uiDiff)
                    DoCast(me, SPELL_BERSERK, true);
                else
                    m_uiEnrageTimer -= uiDiff;
            }

            if (m_uiThreatTimer <= uiDiff)
                CheckThreat();
            else
                m_uiThreatTimer -= uiDiff;

            events.Update(uiDiff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_FLAME_CRASH:
                    DoCastVictim(SPELL_FLAME_CRASH);
                    events.ScheduleEvent(EVENT_FLAME_CRASH, 20000 + rand32() % 8000);
                    break;
                case EVENT_SHEAR:
                    DoCastVictim(SPELL_SHEAR);
                    events.ScheduleEvent(EVENT_SHEAR, 17000 + rand32() % 6000);
                    break;
                case EVENT_DRAW_SOUL:
                    DoCastVictim(SPELL_DRAW_SOUL);
                    events.ScheduleEvent(EVENT_DRAW_SOUL, events.GetTimeUntilEvent(EVENT_FLAME_CRASH) + 4000);
                    break;
                case EVENT_PARASITIC_SHADOWFIEND:
                    if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 0, 0, true))
                        DoCast(pTarget, SPELL_PARASITIC_SHADOWFIEND);
                    events.ScheduleEvent(EVENT_PARASITIC_SHADOWFIEND, 28000 + rand32() % 7000);
                    Talk(TALK_SPELL);
                    break;
                case EVENT_MOVE_POINT:
                    me->GetMotionMaster()->MovePoint(1, aIllidanFlightPos);
                    break;
                case EVENT_SET_FACING:
                    me->SetFacingTo(aIllidanFlightPos.GetOrientation());
                    events.ScheduleEvent(EVENT_TOSS_BLADES, 1500);
                    Talk(TALK_SUMMON_FLAMES);
                    break;
                case EVENT_TOSS_BLADES:
                    TossGlaives();
                    SetPhase(PHASE_2);
                    break;
                case EVENT_FIREBALL:
                    if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 0, 0, true))
                        DoCast(pTarget, SPELL_FIREBALL);
                    events.ScheduleEvent(EVENT_FIREBALL, 2500);
                    break;
                case EVENT_DARK_BARRAGE:
                    if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 0, 0, true))
                        DoCast(pTarget, SPELL_DARK_BARRAGE);
                    events.ScheduleEvent(EVENT_DARK_BARRAGE, 35000 + rand32() % 10000);
                    break;
                case EVENT_SHADOW_BLAST:
                    DoCastVictim(SPELL_SHADOW_BLAST);
                    events.ScheduleEvent(EVENT_SHADOW_BLAST, 2500);
                    break;
                case EVENT_FLAME_BURST:
                    DoCast(SPELL_FLAME_BURST);
                    events.ScheduleEvent(EVENT_FLAME_BURST, 20000);
                    break;
                case EVENT_AGONIZING_FLAMES:
                    if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 0, 0, true))
                        DoCast(pTarget, SPELL_AGONIZING_FLAMES);
                    events.ScheduleEvent(EVENT_AGONIZING_FLAMES, 20000 + rand32() % 10000);
                    break;
                case EVENT_SHADOWDEMON:
                    DoCast(SPELL_SUMMON_SHADOWDEMON);
                    break;
                case EVENT_EYE_BLAST:
                    events.DelayEvents(28000);
                    CastEyeBlast();
                    break;
                case EVENT_RETRIEVE_BLADES:
                    ReturnGlaives();
                    break;
                case EVENT_LAND:
                    Land();
                    break;
                case EVENT_PHASE_3:
                    SetPhase(PHASE_3);
                    break;
                case EVENT_PHASE_4:
                    SetPhase(PHASE_4_INTERMISSION);
                    break;
                case EVENT_PHASE_SWITCH:
                    GetPhaseAndSet();
                    break;
                case EVENT_SOFT_ENRAGE:
                    DoCast(SPELL_FRENZY);
                    Talk(TALK_SOFTENRAGE);
                    break;
                case EVENT_SUMMON_MAIEV:
                    DoCast(SPELL_SUMMON_MAIEV);
                    break;
                case EVENT_CHECK_FLAMES:
                    CheckFlames();
                    break;
                }
            }

            DoMeleeAttackIfReady();
        }

        uint8 GetPhase() const { return m_uiPhase; }
        void SetPhasePrevious() { SetPhase(m_uiPrevPhase); }

    private:
        uint8 m_uiPhase;
        uint8 m_uiPrevPhase;
        uint8 m_uiFlamesDead;
        uint32 m_uiEnrageTimer;
        uint32 m_uiThreatTimer;
        uint16 m_uiShadowFiendCounter;

        bool m_bAkamaSent;
        bool m_bInitial;
        bool m_bMaievSummoned;

        GuidList m_lBladesList;

        Creature* GetAkama() const { return GetClosestCreatureWithEntry(me, NPC_AKAMA, 300.f); }
        Creature* GetMaiev() const { return ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_MAIEV_SHADOWSONG)); }

        ObjectGuid m_killerGuid;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<ai_impl>(creature);
    }
};

class npc_akama_illidan : public CreatureScript
{
public:
    npc_akama_illidan() : CreatureScript("npc_akama_illidan") {}

    class ai_impl : public ScriptedAI
    {
    public:
        ai_impl(Creature* pCreature) : ScriptedAI(pCreature), eventCount(0), instance(me->GetInstanceScript()), summons(me)
        {
        }

        void InitializeAI() override
        {
            ASSERT(instance);

            me->setActive(true);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
        }

        void JustSummoned(Creature* pSummoned) override
        {
            summons.Summon(pSummoned);
        }

        void SummonedCreatureDespawn(Creature* pSummoned) override
        {
            summons.Despawn(pSummoned);
        }

        void EnterEvadeMode() override
        {

        }

        void DoAction(int32 iAction) override
        {
            if (iAction == 1)
            {
                events.ScheduleEvent(EVENT_START_EVENT, 1000);
                me->GetMotionMaster()->MoveSplinePath(4);
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            }
            else if (iAction == ACTION_AKAMA_LEAVE)
            {
                events.ScheduleEvent(EVENT_MINION_EVENT, 6000);
                eventCount = 0;
            }
            else if (iAction == 2)
            {
                events.Reset();
                summons.DespawnAll();
                me->GetMotionMaster()->Clear();

                Movement::MoveSplineInit init(me);

                init.SetVelocity(6.f);
                init.SetWalk(false);
                init.SetSmooth();
                
                for (int i = 22; i < 28; ++i)
                {
                    G3D::Vector3 vector(aAkamaWp[i].GetPositionX(), aAkamaWp[i].GetPositionY(), aAkamaWp[i].GetPositionZ());
                    init.Path().insert(std::begin(init.Path()), vector);
                }

                if (Creature* pIllidan = GetIllidan())
                {
                    float angle = me->GetAngle(pIllidan);
                    float x = pIllidan->GetPositionX() - 7.f * cos(angle);
                    float y = pIllidan->GetPositionY() - 7.f * sin(angle);
                    float z = me->GetMap()->GetHeight(x, y, pIllidan->GetPositionZ());

                    G3D::Vector3 vector(x, y, z);
                    init.Path().insert(std::begin(init.Path()), vector);
                }

                init.Launch();

                events.ScheduleEvent(914, me->GetSplineDuration() + 1250);
            }
        }

        void MovementInform(uint32 uiType, uint32 uiPointId) override
        {
            if (uiPointId == 64)
            {
                eventCount = 0;
                events.ScheduleEvent(EVENT_FIGHT_EVENT, 500);
            }
        }

        void UpdateAI(uint32 uiDiff) override
        {
            events.Update(uiDiff);

            if (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent(eventId);

            if (!UpdateVictim())
                return;

            if (HealthBelowPct(20))
                DoCast(SPELL_HEALING_POTION);

            DoMeleeAttackIfReady();
        }

    private:
        EventMap events;
        uint8 eventCount;
        InstanceScript* instance;
        ObjectGuid spiritGuid[2];
        SummonList summons;

        Creature* GetUdalo() const { return ObjectAccessor::GetCreature(*me, spiritGuid[0]); }
        Creature* GetOlum() const { return ObjectAccessor::GetCreature(*me, spiritGuid[1]); }
        Creature* GetIllidan() const { return ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_ILLIDAN_STORMRAGE)); }

        void sGossipHello(Player* pPlayer) override
        {
            if (instance->GetData(DATA_ILLIDAN_INTRO) == DONE)
            {
                pPlayer->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "We're ready to face Illidan.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
                pPlayer->SEND_GOSSIP_MENU(22990, me->GetGUID());
            }
            else
            {
                pPlayer->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'm ready, Akama.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
                pPlayer->SEND_GOSSIP_MENU(10960, me->GetGUID());
            }
        }

        void sGossipSelect(Player* player, uint32 /*sender*/, uint32 action) override
        {
            if (instance->GetData(DATA_ILLIDAN_INTRO) == DONE)
            {
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MovePoint(64, aAkamaWp[21]);
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            }
            else
            {
                eventCount = 0;
                StartWaypoints(true);
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            }

            player->PlayerTalkClass->ClearMenus();
            player->CLOSE_GOSSIP_MENU();
        }

        void StartWaypoints(bool stairs)
        {
            if (stairs)
            {
                events.ScheduleEvent(EVENT_STAIR_EVENT, 1000);
                me->GetMotionMaster()->MoveSplinePath(1, false, false, 7.5f);
            }
            else
                me->GetMotionMaster()->MoveSplinePath(2, false, false, 7.5f);
        }

        void ExecuteEvent(uint32 eventId)
        {
            if (eventId == EVENT_STAIR_EVENT)
            {
                switch (eventCount)
                {
                case 0:
                    events.ScheduleEvent(eventId, me->GetSplineDuration());
                    break;
                case 1:
                    me->SetFacingTo(6.28f);
                    events.ScheduleEvent(eventId, 4000);
                    break;
                case 2:
                    me->MonsterSay(akamaSay[0].c_str(), LANG_UNIVERSAL, ObjectGuid::Empty);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                    events.ScheduleEvent(eventId, 6000);
                    break;
                case 3:
                    DoCast(SPELL_AKAMA_DOOR_FAIL);
                    events.ScheduleEvent(eventId, 10000);
                    break;
                case 4:
                    me->MonsterSay(akamaSay[1].c_str(), LANG_UNIVERSAL, ObjectGuid::Empty);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_NO);
                    events.ScheduleEvent(eventId, 5000);
                    break;
                case 5:
                    for (int i = 0; i < 2; ++i)
                    {
                        if (Creature* pCreature = me->SummonCreature(spiritPosPair[i].first, spiritPosPair[i].second, TEMPSUMMON_TIMED_DESPAWN, 40000))
                        {
                            pCreature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                            spiritGuid[i] = pCreature->GetGUID();
                        }
                    }
                    events.ScheduleEvent(eventId, 3000);
                    break;
                case 6:
                {
                    if (Creature* pUdalo = GetUdalo())
                        pUdalo->MonsterSay(akamaSay[2].c_str(), LANG_UNIVERSAL, ObjectGuid::Empty);

                    events.ScheduleEvent(eventId, 4000);
                    break;
                }
                case 7:
                {
                    if (Creature* pOlum = GetOlum())
                        pOlum->MonsterSay(akamaSay[3].c_str(), LANG_UNIVERSAL, ObjectGuid::Empty);

                    events.ScheduleEvent(eventId, 6000);
                    break;
                }
                case 8:
                {
                    if (Creature* pOlum = GetOlum())
                        pOlum->CastSpell(NULL, SPELL_AKAMA_DOOR_CHANNEL);

                    if (Creature* pUdalo = GetUdalo())
                        pUdalo->CastSpell(NULL, SPELL_AKAMA_DOOR_CHANNEL);

                    DoCast(SPELL_AKAMA_DOOR_CHANNEL);

                    events.ScheduleEvent(eventId, 13000);
                }
                break;
                case 9:
                    instance->SetData(DATA_ILLIDAN_INTRO, DONE);
                    instance->HandleGameObject(instance->GetGuidData(GO_ILLIDAN_GATE), true);
                    events.ScheduleEvent(eventId, 6000);
                    break;
                case 10:
                    me->MonsterSay(akamaSay[4].c_str(), LANG_UNIVERSAL, ObjectGuid::Empty);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_SALUTE_NO_SHEATH);
                    events.ScheduleEvent(eventId, 4000);
                    break;
                case 11:
                    StartWaypoints(false);
                    events.ScheduleEvent(eventId, 1000);
                    break;
                case 12:
                    events.ScheduleEvent(eventId, me->GetSplineDuration());
                    break;
                case 13:
                    me->SetFacingTo(4.83f);
                    Talk(TALK_BEWARE);
                    me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    break;
                }
            }
            else if (eventId == EVENT_START_EVENT)
            {
                switch (eventCount)
                {
                case 0:
                    events.ScheduleEvent(eventId, me->GetSplineDuration());
                    break;
                case 1:
                    me->MonsterSay(akamaSay[6].c_str(), LANG_UNIVERSAL, ObjectGuid::Empty);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                    me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    break;
                }
            }
            else if (eventId == EVENT_FIGHT_EVENT)
            {
                if (Creature* pIllidan = GetIllidan())
                {
                    switch (eventCount)
                    {
                    case 0:
                        pIllidan->SetTarget(me->GetGUID());
                        me->SetTarget(pIllidan->GetGUID());
                        events.ScheduleEvent(eventId, 1000);
                        instance->SetBossState(DATA_ILLIDAN_STORMRAGE, IN_PROGRESS);
                        break;
                    case 1:
                        pIllidan->RemoveAura(SPELL_KNEEL);
                        events.ScheduleEvent(eventId, 1000);
                        break;
                    case 2:
                        pIllidan->AI()->Talk(TALK_DUPLICITY);
                        events.ScheduleEvent(eventId, 13500);
                        break;
                    case 3:
                        Talk(TALK_END);
                        events.ScheduleEvent(eventId, 3000);
                        break;
                    case 4:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_NO);
                        events.ScheduleEvent(eventId, 4000);
                        break;
                    case 5:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_SALUTE);
                        events.ScheduleEvent(eventId, 5000);
                        break;
                    case 6:
                        pIllidan->AI()->Talk(TALK_BOLD);
                        events.ScheduleEvent(eventId, 8000);
                        break;
                    case 7:
                        Talk(TALK_COMBAT);
                        events.ScheduleEvent(eventId, 2000);
                        break;
                    case 8:
                        me->HandleEmoteCommand(EMOTE_STATE_READY2H);
                        events.ScheduleEvent(eventId, 3000);
                        break;
                    case 9:
                        ((BossAI*)pIllidan->AI())->SetEquipmentSlots(false, EQUIP_ID_MAIN_HAND, EQUIP_ID_OFF_HAND, EQUIP_NO_CHANGE);
                        pIllidan->SetSheath(SHEATH_STATE_MELEE);
                        pIllidan->AI()->Talk(TALK_AGGRO);
                        pIllidan->HandleEmoteCommand(EMOTE_ONESHOT_BATTLE_ROAR);
                        events.ScheduleEvent(eventId, 3000);
                        break;
                    case 10:
                        pIllidan->SetReactState(REACT_AGGRESSIVE);
                        pIllidan->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                        DoZoneInCombat(pIllidan);
                        pIllidan->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                        AttackStart(pIllidan);
                        events.ScheduleEvent(EVENT_CHECK_ILLIDAN_EVENT, 1000);
                        break;
                    }
                }
            }
            else if (eventId == EVENT_MINION_EVENT)
            {
                switch (eventCount)
                {
                case 0:
                    Talk(TALK_LEAVE);
                    events.ScheduleEvent(eventId, 4000);
                    break;
                case 1:
                    me->GetMotionMaster()->Clear();
                    me->AttackStop();
                    me->SetReactState(REACT_PASSIVE);
                    me->GetMotionMaster()->MoveSplinePath(3, false, false, 9.4f);
                    events.ScheduleEvent(eventId, me->GetSplineDuration() + 1000);

                    if (Creature* pIllidan = GetIllidan())
                    {
                        if (pIllidan->IsInCombat())
                        {
                            if (pIllidan->getThreatManager().getThreat(me) > 0.0f)
                                pIllidan->getHostileRefManager().deleteReference(me);
                        }
                    }
                    break;
                case 2:
                    events.ScheduleEvent(EVENT_SUMMON_MINIONS, 5000);
                    SetCombatMovement(false);
                    me->SetReactState(REACT_AGGRESSIVE);
                    events.ScheduleEvent(EVENT_CHECK_ILLIDAN_EVENT, 1000);
                    break;
                }
            }
            else if (eventId == EVENT_SUMMON_MINIONS)
            {
                Position pos = me->GetRandomPoint(*me, 10.f);

                if (Creature* pCreature = me->SummonCreature(NPC_ILLIDARI_ELITE, *me, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                {
                    AttackStart(pCreature);

                    if (pCreature->AI())
                        pCreature->AI()->AttackStart(me);

                }

                events.ScheduleEvent(eventId, 20000 + rand32() % 6000);
            }
            else if (eventId == 914)
                Talk(4);

            if (eventId == EVENT_CHECK_ILLIDAN_EVENT)
            {
                if (Creature* pIllidan = GetIllidan())
                {
                    if (pIllidan->IsInCombat())
                    {
                        bool inThreatList = pIllidan->getThreatManager().getThreat(me) > 0.0f;
                        uint8 tListSize = 0;

                        ThreatContainer::StorageType const& ThreatList = pIllidan->getThreatManager().getThreatList();
                        
                        if (inThreatList && ThreatList.size() == 1)
                        {
                            pIllidan->RemoveAllAurasOnEvade();

                            if (pIllidan->IsAIEnabled())
                                pIllidan->AI()->EnterEvadeMode();
                        }
                    }
                }

                events.ScheduleEvent(eventId, 1000);
            }
            else
                ++eventCount;
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<ai_impl>(creature);
    }
};

class npc_flame_of_azzinoth : public CreatureScript
{
public:
    npc_flame_of_azzinoth() : CreatureScript("npc_flame_of_azzinoth") { }

    struct flame_of_azzinothAI : public ScriptedAI
    {
        flame_of_azzinothAI(Creature* creature) : ScriptedAI(creature)
        {
        }

        void InitializeAI() override
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetRegeneratingHealth(false);

            events.ScheduleEvent(1, 2500);

            FlameBlastTimer = 15000;

            if (Creature* pBlade = GetClosestCreatureWithEntry(me, NPC_BLADE_OF_AZZINOTH, 25.f))
            {
                pBlade->CastSpell(me, SPELL_AZZINOTH_CHANNEL);

                if (Creature* pIllidan = ObjectAccessor::GetCreature(*me, me->GetInstanceScript()->GetGuidData(NPC_ILLIDAN_STORMRAGE)))
                    CAST_AI(boss_illidan_stormrage::ai_impl, pIllidan->AI())->AddToGlaiveList(pBlade->GetGUID());
            }
        }

        void JustDied(Unit*) override
        {
            if (Creature* pIllidan = ObjectAccessor::GetCreature(*me, me->GetInstanceScript()->GetGuidData(NPC_ILLIDAN_STORMRAGE)))
                pIllidan->AI()->DoAction(ACTION_FLAME_DIED);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            DoZoneInCombat();
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case 1:
                    me->SetReactState(REACT_AGGRESSIVE);
                    DoZoneInCombat(me);
                    break;
                }
            }

            if (!UpdateVictim())
                return;

            if (FlameBlastTimer <= diff)
            {
                DoCastVictim(SPELL_BLAZE_SUMMON, true); // appear at victim
                DoCastVictim(SPELL_FLAME_BLAST);
                FlameBlastTimer = 10000;
            }
            else
                FlameBlastTimer -= diff;

            DoMeleeAttackIfReady();
        }

    private:
        uint32 FlameBlastTimer;
        uint32 CheckTimer;
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new flame_of_azzinothAI(creature);
    }
};

class npc_parasitic_shadowfiend : public CreatureScript
{
public:
    npc_parasitic_shadowfiend() : CreatureScript("npc_parasitic_shadowfiend") {}

    class ai_impl : public ScriptedAI
    {
    public:
        ai_impl(Creature* pCreature) : ScriptedAI(pCreature), instance(me->GetInstanceScript()) {}

        void InitializeAI() override
        {
            if (!instance)
            {
                me->DespawnOrUnsummon();
                return;
            }

            me->SetReactState(REACT_PASSIVE);
            me->SetRegeneratingHealth(false);
            events.ScheduleEvent(1, 2500);

            if (Creature* pIllidan = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_ILLIDAN_STORMRAGE)))
                pIllidan->AI()->JustSummoned(me);
        }

        void UpdateAI(uint32 uiDiff) override
        {
            events.Update(uiDiff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case 1:
                    me->SetReactState(REACT_AGGRESSIVE);
                    DoZoneInCombat(me);

                    if (Creature* pIllidan = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_ILLIDAN_STORMRAGE)))
                    {
                        if (!pIllidan->IsInCombat())
                        {
                            me->DespawnOrUnsummon();
                            return;
                        }

                        if (pIllidan->IsAIEnabled())
                            if (Unit* pTarget = pIllidan->AI()->SelectTarget(SELECT_TARGET_RANDOM, 0, 0, true))
                                me->AddThreat(pTarget, 900000.0f);
                    }
                    break;
                }
            }

            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }

    private:
        EventMap events;
        InstanceScript* instance;
    };

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return new ai_impl(pCreature);
    }
};

class boss_maiev_shadowsong : public CreatureScript
{
public:
    boss_maiev_shadowsong() : CreatureScript("boss_maiev_shadowsong") {}

    class ai_impl : public ScriptedAI
    {
    public:
        ai_impl(Creature* pCreature) : ScriptedAI(pCreature), eventCount(0) {}

        void IsSummonedBy(Unit* pSummoner) override
        {
            m_illidanGuid = pSummoner->GetGUID();
            me->SetTarget(m_illidanGuid);
            pSummoner->SetTarget(me->GetGUID());
            events.ScheduleEvent(EVENT_MAIEV_TALK, 500);
        }

        void UpdateAI(uint32 uiDiff) override
        {
            events.Update(uiDiff);

            if (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent(eventId);

            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (me->HasAura(40409))
                damage = 0;
            else
            if (me->HealthBelowPctDamaged(5, damage))
            {
                me->RemoveAllAurasOnEvade();
                me->CastSpell(me, 40409, true);
                damage = 0;
            }
        }

        void EnterEvadeMode() override
        {

        }

        void EnterCombat(Unit*) override
        {
            events.ScheduleEvent(EVENT_MAIEV_SHADOW_STRIKE, 10000);
            events.ScheduleEvent(EVENT_MAIEV_THROW_DAGGER, 16000 + rand32() % 6000);
            events.ScheduleEvent(EVENT_MAIEV_STEALTH, 12000 + rand32() % 20000);
        }

        void DoAction(int32 iAction) override
        {
            if (iAction == ACTION_AKAMA_LEAVE)
            {
                AttackStop();
                
                me->GetMotionMaster()->Clear();
                events.Reset();
                events.ScheduleEvent(EVENT_MAIEV_TALK, 1500);
                eventCount = 4;
            }
        }

    private:
        ObjectGuid m_illidanGuid;
        Creature* GetIllidan() const { return ObjectAccessor::GetCreature(*me, m_illidanGuid); }
        EventMap events;
        uint8 eventCount;

        void SendAkama()
        {
            if (Creature* pAkama = GetClosestCreatureWithEntry(me, NPC_AKAMA, 300.f))
            {
                pAkama->CombatStop(true);
                pAkama->DeleteThreatList();
                pAkama->AI()->DoAction(2);
            }
        }

        void ExecuteEvent(uint32 id)
        {
            if (id == EVENT_MAIEV_TALK)
            {
                switch (eventCount)
                {
                case 0:
                    Talk(TALK_MAIEV_1);
                    events.ScheduleEvent(id, 9000);
                    break;
                case 1:
                    if (Creature* illidan = GetIllidan())
                        illidan->AI()->Talk(TALK_MAIEV);
                    events.ScheduleEvent(id, 6000);
                    break;
                case 2:
                    Talk(TALK_MAIEV_2);
                    events.ScheduleEvent(id, 8000);
                    break;
                case 3:
                    if (Creature* illidan = GetIllidan())
                    {
                        illidan->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
                        illidan->SetReactState(REACT_AGGRESSIVE);

                        if (boss_illidan_stormrage::ai_impl* pAI = dynamic_cast<boss_illidan_stormrage::ai_impl*>(illidan->AI()))
                            pAI->SetPhasePrevious();

                        AttackStart(illidan);
                        DoCast(illidan, SPELL_THROW_DAGGER);
                    }
                    break;
                case 4:
                    Talk(TALK_MAIEV_3);
                    events.ScheduleEvent(id, 6000);
                    if (Creature* illidan = GetIllidan())
                        me->SetTarget(illidan->GetGUID());
                    break;
                case 5:
                    if (Creature* illidan = GetIllidan())
                        illidan->AI()->Talk(TALK_DEATH);
                    events.ScheduleEvent(id, 20000);
                    break;
                case 6:
                    if (Creature* illidan = GetIllidan())
                    {
                        illidan->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                        
                        if (Unit* pTarget = illidan->AI()->SelectTarget(SELECT_TARGET_RANDOM, 0))
                        {
                            illidan->AI()->SetGUID(pTarget->GetGUID());
                            pTarget->DealDamage(illidan, illidan->GetHealth());
                        }
                    }
                    SendAkama();
                    events.ScheduleEvent(id, 5000);
                    break;
                case 7:
                    Talk(TALK_MAIEV_4);
                    events.ScheduleEvent(id, 7500);
                    break;
                case 8:
                    Talk(5);
                    DoCast(26638);
                    me->DespawnOrUnsummon(2500);
                    break;
                }

                ++eventCount;
            }
            else
            {
                switch (id)
                {
                case EVENT_MAIEV_SHADOW_STRIKE:
                    DoCastVictim(SPELL_SHADOW_STRIKE);
                    events.ScheduleEvent(EVENT_MAIEV_SHADOW_STRIKE, 24000 + rand32() % 12000);
                    Talk(SAY_MAIEV_SHADOWSONG_TAUNT);
                    break;
                case EVENT_MAIEV_THROW_DAGGER:
                    DoCastVictim(SPELL_THROW_DAGGER);
                    events.ScheduleEvent(EVENT_MAIEV_THROW_DAGGER, 12000 + rand32() % 12000);
                    if (roll_chance_i(33))
                        Talk(SAY_MAIEV_SHADOWSONG_TAUNT);
                    break;
                case EVENT_MAIEV_STEALTH:
                    DoCast(me, SPELL_FAN_BLADES, true);
                    events.ScheduleEvent(EVENT_MAIEV_STEALTH, 30000 + rand32() % 10000);
                    if (roll_chance_i(33))
                        Talk(SAY_MAIEV_SHADOWSONG_TAUNT);
                    break;
                }
            }
        }
    };

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return GetInstanceAI<ai_impl>(pCreature);
    }
};

class spell_throw_glaive : public SpellScriptLoader
{
public:
    spell_throw_glaive() : SpellScriptLoader("spell_throw_glaive") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void HandleEffectLaunch(SpellEffIndex)
        {
            if (GetSpellInfo()->Id == SPELL_THROW_GLAIVE2)
                GetCaster()->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 0, uint32(EQUIP_UNEQUIP));
            else
                GetCaster()->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 0, uint32(EQUIP_UNEQUIP));
        }

        void HandleEffectHitTarget(SpellEffIndex)
        {
            if (Unit* pUnit = GetHitUnit())
                pUnit->CastSpell(pUnit, SPELL_SUMMON_GLAIVE, true, 0, 0, GetCaster()->GetGUID());
        }

        void Register()
        {
            OnEffectLaunch += SpellEffectFn(spell_impl::HandleEffectLaunch, EFFECT_0, SPELL_EFFECT_DUMMY);
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleEffectHitTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

class spell_glaive_channel : public SpellScriptLoader
{
public:
    spell_glaive_channel() : SpellScriptLoader("spell_glaive_channel") {}

    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl);

        void HandleOnPeriodic(AuraEffect const*)
        {
            Unit* pCaster = GetCaster();
            Unit* pOwner = GetUnitOwner();

            if (pCaster && pOwner)
            {
                if (pOwner->GetExactDist2d(pCaster) > 28.f)
                {
                    SetDuration(1);
                    pOwner->CastSpell(pOwner, SPELL_UNCAGED_WRATH, true);
                }
            }
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_impl::HandleOnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_impl();
    }
};

class spell_demon_transform_1 : public SpellScriptLoader
{
public:
    spell_demon_transform_1() : SpellScriptLoader("spell_demon_transform_1") {}

    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl);

        void HandleOnPeriodic(AuraEffect const*)
        {
            if (Unit* pUnit = GetUnitOwner())
                pUnit->AddAura(SPELL_DEMON_TRANSFORM_2, pUnit);

            Remove();
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_impl::HandleOnPeriodic, EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_impl();
    }
};

class spell_demon_transform_2 : public SpellScriptLoader
{
public:
    spell_demon_transform_2() : SpellScriptLoader("spell_demon_transform_2") {}

    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl);

        uint8 m_ticks;

        bool Load() override
        {
            m_ticks = 0;
            return true;
        }

        void HandleOnApply(AuraEffect const*, AuraEffectHandleModes)
        {
            if (Unit* pOwner = GetUnitOwner())
            {
                if (pOwner->GetHealthPct() < 2.f)
                    SetDuration(60000);
            }
        }

        void HandleOnPeriodic(AuraEffect const*)
        {
            ++m_ticks;

            if (Unit* pOwner = GetUnitOwner())
            {
                if (pOwner->GetHealthPct() < 2.f)
                    return;

                switch (m_ticks)
                {
                case 2:
                    if (Aura* pAura = pOwner->GetAura(SPELL_DEMON_FORM))
                        pAura->Remove();
                    else
                        pOwner->AddAura(SPELL_DEMON_FORM, pOwner);
                    break;
                case 3:
                    if (Aura* pAura = pOwner->AddAura(SPELL_DEMON_TRANSFORM_3, pOwner))
                        pAura->SetDuration(4500);

                    Remove();
                    break;
                default:
                    break;
                }
            }
        }

        void Register()
        {
            OnEffectApply += AuraEffectApplyFn(aura_impl::HandleOnApply, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_impl::HandleOnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_impl();
    }
};

class spell_demon_transform_3 : public SpellScriptLoader
{
public:
    spell_demon_transform_3() : SpellScriptLoader("spell_demon_transform_3") {}

    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl);

        void HandleOnRemove(AuraEffect const*, AuraEffectHandleModes)
        {
            if (Creature* pOwner = GetOwner()->ToCreature())
            {
                if (boss_illidan_stormrage::ai_impl* pAI = dynamic_cast<boss_illidan_stormrage::ai_impl*>(pOwner->AI()))
                {
                    if (pAI->GetPhase() != PHASE_4_INTERMISSION)
                        pAI->GetPhaseAndSet();
                    else
                        pAI->SetPhase(PHASE_4);
                }
            }
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(aura_impl::HandleOnRemove, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_impl();
    }
};

class spell_demon_form : public SpellScriptLoader
{
public:
    spell_demon_form() : SpellScriptLoader("spell_demon_form") {}

    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl);

        void HandleOnApply(AuraEffect const*, AuraEffectHandleModes)
        {
            if (Creature* pOwner = GetOwner()->ToCreature())
            {
                if (pOwner->AI())
                    ((BossAI*)pOwner->AI())->SetEquipmentSlots(false, EQUIP_UNEQUIP, EQUIP_UNEQUIP, EQUIP_NO_CHANGE);
            }     
        }

        void HandleOnRemove(AuraEffect const*, AuraEffectHandleModes)
        {
            if (Creature* pOwner = GetOwner()->ToCreature())
            {
                if (pOwner->AI())
                    ((BossAI*)pOwner->AI())->SetEquipmentSlots(true);
            }
        }

        void HandlePeriodic(AuraEffect const*)
        {
            if (GetUnitOwner()->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC))
                PreventDefaultAction();
        }

        void Register()
        {
            OnEffectApply += AuraEffectApplyFn(aura_impl::HandleOnApply, EFFECT_0, SPELL_AURA_TRANSFORM, AURA_EFFECT_HANDLE_REAL);
            OnEffectRemove += AuraEffectApplyFn(aura_impl::HandleOnRemove, EFFECT_0, SPELL_AURA_TRANSFORM, AURA_EFFECT_HANDLE_REAL);
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_impl::HandlePeriodic, EFFECT_2, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_impl();
    }
};

class spell_maiev_down : public SpellScriptLoader
{
public:
    spell_maiev_down() : SpellScriptLoader("spell_maiev_down") {}

    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl);

        void HandleOnApply(AuraEffect const*, AuraEffectHandleModes)
        {
            if (Unit* pOwner = GetUnitOwner())
                pOwner->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
        }

        void HandleOnRemove(AuraEffect const*, AuraEffectHandleModes)
        {
            if (Unit* pOwner = GetUnitOwner())
            {
                pOwner->SetFullHealth();
                pOwner->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }
        }

        void Register() override
        {
            OnEffectApply += AuraEffectApplyFn(aura_impl::HandleOnApply, EFFECT_1, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
            OnEffectRemove += AuraEffectRemoveFn(aura_impl::HandleOnRemove, EFFECT_1, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_impl();
    }
};

//class npc_cage_trap_trigger : public CreatureScript
//{
//public:
//    npc_cage_trap_trigger() : CreatureScript("npc_cage_trap_trigger") { }
//
//    struct cage_trap_triggerAI : public ScriptedAI
//    {
//        cage_trap_triggerAI(Creature* creature) : ScriptedAI(creature)
//        {
//            Initialize();
//        }
//
//        void Initialize()
//        {
//            IllidanGUID.Clear();
//
//            Active = false;
//            SummonedBeams = false;
//
//            DespawnTimer = 0;
//        }
//
//        void Reset() override
//        {
//            Initialize();
//
//            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
//        }
//
//        void EnterCombat(Unit* /*who*/) override { }
//
//        void MoveInLineOfSight(Unit* who) override
//
//        {
//            if (!Active)
//                return;
//
//            if (who && (who->GetTypeId() != TYPEID_PLAYER))
//            {
//                if (who->GetEntry() == ILLIDAN_STORMRAGE) // Check if who is Illidan
//                {
//                    if (!IllidanGUID && me->IsWithinDistInMap(who, 3) && (!who->HasAura(SPELL_CAGED)))
//                    {
//                        IllidanGUID = who->GetGUID();
//                        who->CastSpell(who, SPELL_CAGED, true);
//                        DespawnTimer = 5000;
//                        if (who->HasAura(SPELL_ENRAGE))
//                            who->RemoveAurasDueToSpell(SPELL_ENRAGE); // Dispel his enrage
//                        // if (GameObject* CageTrap = instance->instance->GetGameObject(instance->GetGuidData(CageTrapGUID)))
//
//                        //    CageTrap->SetLootState(GO_JUST_DEACTIVATED);
//                    }
//                }
//            }
//        }
//
//        void UpdateAI(uint32 diff) override
//        {
//            if (DespawnTimer)
//            {
//                if (DespawnTimer <= diff)
//                    me->DealDamage(me, me->GetHealth(), NULL, DIRECT_DAMAGE, SPELL_SCHOOL_MASK_NORMAL, NULL, false);
//                else DespawnTimer -= diff;
//            }
//
//                // if (IllidanGUID && !SummonedBeams)
//                // {
//                //    if (Unit* Illidan = ObjectAccessor::GetUnit(*me, IllidanGUID)
//                //    {
//                //        /// @todo Find proper spells and properly apply 'caged' Illidan effect
//                //    }
//                // }
//        }
//
//    public:
//        bool Active;
//    private:
//        ObjectGuid IllidanGUID;
//        uint32 DespawnTimer;
//        bool SummonedBeams;
//    };
//
//    CreatureAI* GetAI(Creature* creature) const override
//    {
//        return new cage_trap_triggerAI(creature);
//    }
//};

/*
class gameobject_cage_trap : public GameObjectScript
{
public:
    gameobject_cage_trap() : GameObjectScript("gameobject_cage_trap") { }

    bool OnGossipHello(Player* player, GameObject* go) override
    {
        float x, y, z;
        player->GetPosition(x, y, z);

        // Grid search for nearest live Creature of entry 23304 within 10 yards
        if (Creature* pTrigger = go->FindNearestCreature(23304, 10.0f))
            ENSURE_AI(npc_cage_trap_trigger::cage_trap_triggerAI, pTrigger->AI())->Active = true;
        go->SetGoState(GO_STATE_ACTIVE);
        return true;
    }
};
*/
class npc_shadow_demon : public CreatureScript
{
public:
    npc_shadow_demon() : CreatureScript("npc_shadow_demon") { }

    class ai_impl : public ScriptedAI
    {
    public:
        ai_impl(Creature* pCreature) : ScriptedAI(pCreature), instance(me->GetInstanceScript()) {}

        void InitializeAI() override
        {
            if (!instance)
            {
                me->DespawnOrUnsummon();
                return;
            }

            me->SetReactState(REACT_DEFENSIVE);
            me->SetRegeneratingHealth(false);
            events.ScheduleEvent(1, 2500);
        }

        void CheckDistToTarget()
        {
            if (Unit* pTarget = GetTarget())
            {
                me->GetMotionMaster()->MoveChase(pTarget);

                if (me->GetExactDist2d(pTarget) < 5.1f)
                {
                    me->CastSpell(pTarget, SPELL_CONSUME_SOUL, true);
                    me->SetReactState(REACT_PASSIVE);
                    events.ScheduleEvent(1, 2500);
                    targetGuid.Clear();
                    return;
                }
            }
            events.ScheduleEvent(2, 500);
        }

        void UpdateAI(uint32 uiDiff) override
        {
            events.Update(uiDiff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case 1:
                    me->SetReactState(REACT_AGGRESSIVE);
                    DoZoneInCombat(me);

                    if (Creature* pIllidan = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_ILLIDAN_STORMRAGE)))
                    {
                        if (pIllidan->IsAIEnabled())
                            if (Unit* pTarget = pIllidan->AI()->SelectTarget(SELECT_TARGET_RANDOM, 0, 0, true))
                            {
                                me->AddThreat(pTarget, 900000.0f);
                                DoCast(pTarget, SPELL_PARALYZE, true);
                                me->GetMotionMaster()->MoveChase(pTarget);
                                targetGuid = pTarget->GetGUID();
                                events.ScheduleEvent(2, 500);
                            }
                    }
                    break;
                case 2:
                    CheckDistToTarget();
                    break;
                }
            }
        }

    private:
        EventMap events;
        InstanceScript* instance;
        ObjectGuid targetGuid;

        Unit* GetTarget() const { return ObjectAccessor::GetUnit(*me, targetGuid); }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new ai_impl(creature);
    }
};

class npc_blade_of_azzinoth : public CreatureScript
{
public:
    npc_blade_of_azzinoth() : CreatureScript("npc_blade_of_azzinoth") { }

    class blade_of_azzinothAI : public ScriptedAI
    {
    public:
        blade_of_azzinothAI(Creature* creature) : ScriptedAI(creature), instance(me->GetInstanceScript()) { }

        void IsSummonedBy(Unit* pSummoner) override
        {
            events.ScheduleEvent(EVENT_FLAME_CRASH, 2500);

            m_illidanGuid = instance->GetGuidData(NPC_ILLIDAN_STORMRAGE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            me->SetReactState(REACT_PASSIVE);
        }

        void UpdateAI(uint32 uiDiff) override
        {
            events.Update(uiDiff);

            switch (events.ExecuteEvent())
            {
            case EVENT_FLAME_CRASH:
                me->CastSpell(me, SPELL_SUMMON_FLAME, true, 0, 0, m_illidanGuid);
                break;
            }
        }

    private:
        EventMap events;
        ObjectGuid m_illidanGuid;
        InstanceScript* instance;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new blade_of_azzinothAI(creature);
    }
};

void AddSC_boss_illidan()
{
    new boss_illidan_stormrage();
    new npc_akama_illidan();
    new boss_maiev_shadowsong();
    new npc_flame_of_azzinoth();
    new npc_blade_of_azzinoth();
    //new gameobject_cage_trap();
    //new npc_cage_trap_trigger();
    new npc_shadow_demon();
    new npc_parasitic_shadowfiend();

    new spell_throw_glaive();
    //new spell_glaive_channel();
    new spell_demon_transform_1();
    new spell_demon_transform_2();
    new spell_demon_transform_3();
    new spell_demon_form();
    new spell_maiev_down();
}

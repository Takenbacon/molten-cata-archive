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

#include "SmartAI.h"
#include "ScriptedEscortAI.h"
#include "icecrown_citadel.h"
#include "ObjectVisitors.hpp"

enum Texts
{
    // Highlord Tirion Fordring (at Light's Hammer)
    SAY_TIRION_INTRO_1              = 0,
    SAY_TIRION_INTRO_2              = 1,
    SAY_TIRION_INTRO_3              = 2,
    SAY_TIRION_INTRO_4              = 3,
    SAY_TIRION_INTRO_H_5            = 4,
    SAY_TIRION_INTRO_A_5            = 5,

    // The Lich King (at Light's Hammer)
    SAY_LK_INTRO_1                  = 0,
    SAY_LK_INTRO_2                  = 1,
    SAY_LK_INTRO_3                  = 2,
    SAY_LK_INTRO_4                  = 3,
    SAY_LK_INTRO_5                  = 4,

    // Highlord Bolvar Fordragon (at Light's Hammer)
    SAY_BOLVAR_INTRO_1              = 0,

    // High Overlord Saurfang (at Light's Hammer)
    SAY_SAURFANG_INTRO_1            = 15,
    SAY_SAURFANG_INTRO_2            = 16,
    SAY_SAURFANG_INTRO_3            = 17,
    SAY_SAURFANG_INTRO_4            = 18,

    // Muradin Bronzebeard (at Light's Hammer)
    SAY_MURADIN_INTRO_1             = 13,
    SAY_MURADIN_INTRO_2             = 14,
    SAY_MURADIN_INTRO_3             = 15,

    // Deathbound Ward
    SAY_TRAP_ACTIVATE               = 0,

    // Rotting Frost Giant
    EMOTE_DEATH_PLAGUE_WARNING      = 0,

    // Sister Svalna
    SAY_SVALNA_KILL_CAPTAIN         = 1, // happens when she kills a captain
    SAY_SVALNA_KILL                 = 4,
    SAY_SVALNA_CAPTAIN_DEATH        = 5, // happens when a captain resurrected by her dies
    SAY_SVALNA_DEATH                = 6,
    EMOTE_SVALNA_IMPALE             = 7,
    EMOTE_SVALNA_BROKEN_SHIELD      = 8,

    SAY_CROK_INTRO_1                = 0, // Ready your arms, my Argent Brothers. The Vrykul will protect the Frost Queen with their lives.
    SAY_ARNATH_INTRO_2              = 5, // Even dying here beats spending another day collecting reagents for that madman, Finklestein.
    SAY_CROK_INTRO_3                = 1, // Enough idle banter! Our champions have arrived - support them as we push our way through the hall!
    SAY_SVALNA_EVENT_START          = 0, // You may have once fought beside me, Crok, but now you are nothing more than a traitor. Come, your second death approaches!
    SAY_CROK_COMBAT_WP_0            = 2, // Draw them back to us, and we'll assist you.
    SAY_CROK_COMBAT_WP_1            = 3, // Quickly, push on!
    SAY_CROK_FINAL_WP               = 4, // Her reinforcements will arrive shortly, we must bring her down quickly!
    SAY_SVALNA_RESURRECT_CAPTAINS   = 2, // Foolish Crok. You brought my reinforcements with you. Arise, Argent Champions, and serve the Lich King in death!
    SAY_CROK_COMBAT_SVALNA          = 5, // I'll draw her attacks. Return our brothers to their graves, then help me bring her down!
    SAY_SVALNA_AGGRO                = 3, // Come, Scourgebane. I'll show the master which of us is truly worthy of the title of "Champion"!
    SAY_CAPTAIN_DEATH               = 0,
    SAY_CAPTAIN_RESURRECTED         = 1,
    SAY_CAPTAIN_KILL                = 2,
    SAY_CAPTAIN_SECOND_DEATH        = 3,
    SAY_CAPTAIN_SURVIVE_TALK        = 4,
    SAY_CROK_WEAKENING_GAUNTLET     = 6,
    SAY_CROK_WEAKENING_SVALNA       = 7,
    SAY_CROK_DEATH                  = 8,
};

enum Spells
{
    // Rotting Frost Giant
    SPELL_DEATH_PLAGUE              = 72879,
    SPELL_DEATH_PLAGUE_AURA         = 72865,
    SPELL_RECENTLY_INFECTED         = 72884,
    SPELL_DEATH_PLAGUE_KILL         = 72867,
    SPELL_STOMP                     = 64652,
    SPELL_ARCTIC_BREATH             = 72848,

    // Frost Freeze Trap
    SPELL_COLDFLAME_JETS            = 70460,

    // Alchemist Adrianna
    SPELL_HARVEST_BLIGHT_SPECIMEN   = 72155,
    SPELL_HARVEST_BLIGHT_SPECIMEN25 = 72162,

    // Crok Scourgebane
    SPELL_ICEBOUND_ARMOR            = 70714,
    SPELL_SCOURGE_STRIKE            = 71488,
    SPELL_DEATH_STRIKE              = 71489,

    // Sister Svalna
    SPELL_CARESS_OF_DEATH           = 70078,
    SPELL_IMPALING_SPEAR_KILL       = 70196,
    SPELL_REVIVE_CHAMPION           = 70053,
    SPELL_UNDEATH                   = 70089,
    SPELL_IMPALING_SPEAR            = 71443,
    SPELL_AETHER_SHIELD             = 71463,
    SPELL_HURL_SPEAR                = 71466,

    // Captain Arnath
    SPELL_DOMINATE_MIND             = 14515,
    SPELL_FLASH_HEAL_NORMAL         = 71595,
    SPELL_POWER_WORD_SHIELD_NORMAL  = 71548,
    SPELL_SMITE_NORMAL              = 71546,
    SPELL_FLASH_HEAL_UNDEAD         = 71782,
    SPELL_POWER_WORD_SHIELD_UNDEAD  = 71780,
    SPELL_SMITE_UNDEAD              = 71778,

    // Captain Brandon
    SPELL_CRUSADER_STRIKE           = 71549,
    SPELL_DIVINE_SHIELD             = 71550,
    SPELL_JUDGEMENT_OF_COMMAND      = 71551,
    SPELL_HAMMER_OF_BETRAYAL        = 71784,

    // Captain Grondel
    SPELL_CHARGE                    = 71553,
    SPELL_MORTAL_STRIKE             = 71552,
    SPELL_SUNDER_ARMOR              = 71554,
    SPELL_CONFLAGRATION             = 71785,

    // Captain Rupert
    SPELL_FEL_IRON_BOMB_NORMAL      = 71592,
    SPELL_MACHINE_GUN_NORMAL        = 71594,
    SPELL_ROCKET_LAUNCH_NORMAL      = 71590,
    SPELL_FEL_IRON_BOMB_UNDEAD      = 71787,
    SPELL_MACHINE_GUN_UNDEAD        = 71788,
    SPELL_ROCKET_LAUNCH_UNDEAD      = 71786,

    // Invisible Stalker (Float, Uninteractible, LargeAOI)
    SPELL_SOUL_MISSILE              = 72585,
};

// Helper defines
// Captain Arnath
#define SPELL_FLASH_HEAL        (IsUndead ? SPELL_FLASH_HEAL_UNDEAD : SPELL_FLASH_HEAL_NORMAL)
#define SPELL_POWER_WORD_SHIELD (IsUndead ? SPELL_POWER_WORD_SHIELD_UNDEAD : SPELL_POWER_WORD_SHIELD_NORMAL)
#define SPELL_SMITE             (IsUndead ? SPELL_SMITE_UNDEAD : SPELL_SMITE_NORMAL)

// Captain Rupert
#define SPELL_FEL_IRON_BOMB     (IsUndead ? SPELL_FEL_IRON_BOMB_UNDEAD : SPELL_FEL_IRON_BOMB_NORMAL)
#define SPELL_MACHINE_GUN       (IsUndead ? SPELL_MACHINE_GUN_UNDEAD : SPELL_MACHINE_GUN_NORMAL)
#define SPELL_ROCKET_LAUNCH     (IsUndead ? SPELL_ROCKET_LAUNCH_UNDEAD : SPELL_ROCKET_LAUNCH_NORMAL)

enum EventTypes
{
    // Highlord Tirion Fordring (at Light's Hammer)
    // The Lich King (at Light's Hammer)
    // Highlord Bolvar Fordragon (at Light's Hammer)
    // High Overlord Saurfang (at Light's Hammer)
    // Muradin Bronzebeard (at Light's Hammer)
    EVENT_TIRION_INTRO_2                = 1,
    EVENT_TIRION_INTRO_3                = 2,
    EVENT_TIRION_INTRO_4                = 3,
    EVENT_TIRION_INTRO_5                = 4,
    EVENT_LK_INTRO_1                    = 5,
    EVENT_TIRION_INTRO_6                = 6,
    EVENT_LK_INTRO_2                    = 7,
    EVENT_LK_INTRO_3                    = 8,
    EVENT_LK_INTRO_4                    = 9,
    EVENT_BOLVAR_INTRO_1                = 10,
    EVENT_LK_INTRO_5                    = 11,
    EVENT_SAURFANG_INTRO_1              = 12,
    EVENT_TIRION_INTRO_H_7              = 13,
    EVENT_SAURFANG_INTRO_2              = 14,
    EVENT_SAURFANG_INTRO_3              = 15,
    EVENT_SAURFANG_INTRO_4              = 16,
    EVENT_SAURFANG_RUN                  = 17,
    EVENT_MURADIN_INTRO_1               = 18,
    EVENT_MURADIN_INTRO_2               = 19,
    EVENT_MURADIN_INTRO_3               = 20,
    EVENT_TIRION_INTRO_A_7              = 21,
    EVENT_MURADIN_INTRO_4               = 22,
    EVENT_MURADIN_INTRO_5               = 23,
    EVENT_MURADIN_RUN                   = 24,

    // Rotting Frost Giant
    EVENT_DEATH_PLAGUE                  = 25,
    EVENT_STOMP                         = 26,
    EVENT_ARCTIC_BREATH                 = 27,

    // Frost Freeze Trap
    EVENT_ACTIVATE_TRAP                 = 28,

    // Crok Scourgebane
    EVENT_SCOURGE_STRIKE                = 29,
    EVENT_DEATH_STRIKE                  = 30,
    EVENT_HEALTH_CHECK                  = 31,
    EVENT_CROK_INTRO_3                  = 32,
    EVENT_START_PATHING                 = 33,

    // Sister Svalna
    EVENT_ARNATH_INTRO_2                = 34,
    EVENT_SVALNA_START                  = 35,
    EVENT_SVALNA_RESURRECT              = 36,
    EVENT_SVALNA_COMBAT                 = 37,
    EVENT_IMPALING_SPEAR                = 38,
    EVENT_AETHER_SHIELD                 = 39,

    // Captain Arnath
    EVENT_ARNATH_FLASH_HEAL             = 40,
    EVENT_ARNATH_PW_SHIELD              = 41,
    EVENT_ARNATH_SMITE                  = 42,
    EVENT_ARNATH_DOMINATE_MIND          = 43,

    // Captain Brandon
    EVENT_BRANDON_CRUSADER_STRIKE       = 44,
    EVENT_BRANDON_DIVINE_SHIELD         = 45,
    EVENT_BRANDON_JUDGEMENT_OF_COMMAND  = 46,
    EVENT_BRANDON_HAMMER_OF_BETRAYAL    = 47,

    // Captain Grondel
    EVENT_GRONDEL_CHARGE_CHECK          = 48,
    EVENT_GRONDEL_MORTAL_STRIKE         = 49,
    EVENT_GRONDEL_SUNDER_ARMOR          = 50,
    EVENT_GRONDEL_CONFLAGRATION         = 51,

    // Captain Rupert
    EVENT_RUPERT_FEL_IRON_BOMB          = 52,
    EVENT_RUPERT_MACHINE_GUN            = 53,
    EVENT_RUPERT_ROCKET_LAUNCH          = 54,

    // Invisible Stalker (Float, Uninteractible, LargeAOI)
    EVENT_SOUL_MISSILE                  = 55,
};

enum DataTypesICC
{
    DATA_DAMNED_KILLS       = 1,
};

enum Actions
{
    // Sister Svalna
    ACTION_KILL_CAPTAIN         = 1,
    ACTION_START_GAUNTLET       = 2,
    ACTION_RESURRECT_CAPTAINS   = 3,
    ACTION_CAPTAIN_DIES         = 4,
    ACTION_RESET_EVENT          = 5,
};

enum EventIds
{
    EVENT_AWAKEN_WARD_1 = 22900,
    EVENT_AWAKEN_WARD_2 = 22907,
    EVENT_AWAKEN_WARD_3 = 22908,
    EVENT_AWAKEN_WARD_4 = 22909,
};

enum MovementPoints
{
    POINT_LAND  = 1,
};

class FrostwingVrykulSearcher
{
    public:
        FrostwingVrykulSearcher(Creature const* source, float range) : _source(source), _range(range) { }

        bool operator()(Unit* unit)
        {
            if (!unit->IsAlive())
                return false;

            switch (unit->GetEntry())
            {
                case NPC_YMIRJAR_BATTLE_MAIDEN:
                case NPC_YMIRJAR_DEATHBRINGER:
                case NPC_YMIRJAR_FROSTBINDER:
                case NPC_YMIRJAR_HUNTRESS:
                case NPC_YMIRJAR_WARLORD:
                    break;
                default:
                    return false;
            }

            if (!unit->IsWithinDist(_source, _range, false))
                return false;

            return true;
        }

    private:
        Creature const* _source;
        float _range;
};

class FrostwingGauntletRespawner
{
    public:
        void operator()(Creature* creature)
        {
            switch (creature->GetOriginalEntry())
            {
                case NPC_YMIRJAR_BATTLE_MAIDEN:
                case NPC_YMIRJAR_DEATHBRINGER:
                case NPC_YMIRJAR_FROSTBINDER:
                case NPC_YMIRJAR_HUNTRESS:
                case NPC_YMIRJAR_WARLORD:
                    break;
                case NPC_CROK_SCOURGEBANE:
                case NPC_CAPTAIN_ARNATH:
                case NPC_CAPTAIN_BRANDON:
                case NPC_CAPTAIN_GRONDEL:
                case NPC_CAPTAIN_RUPERT:
                    creature->AI()->DoAction(ACTION_RESET_EVENT);
                    break;
                case NPC_SISTER_SVALNA:
                    creature->AI()->DoAction(ACTION_RESET_EVENT);
                    // return, this creature is never dead if event is reset
                    return;
                default:
                    return;
            }

            uint32 corpseDelay = creature->GetCorpseDelay();
            uint32 respawnDelay = creature->GetRespawnDelay();
            creature->SetCorpseDelay(1);
            creature->SetRespawnDelay(2);

            if (CreatureData const* data = creature->GetCreatureData())
                creature->SetPosition(data->posX, data->posY, data->posZ, data->orientation);
            creature->DespawnOrUnsummon();

            creature->SetCorpseDelay(corpseDelay);
            creature->SetRespawnDelay(respawnDelay);
        }
};

class CaptainSurviveTalk : public BasicEvent
{
    public:
        explicit CaptainSurviveTalk(Creature const& owner) : _owner(owner) { }

        bool Execute(uint64 /*currTime*/, uint32 /*diff*/)
        {
            _owner.AI()->Talk(SAY_CAPTAIN_SURVIVE_TALK);
            return true;
        }

    private:
        Creature const& _owner;
};

// at Light's Hammer
class npc_highlord_tirion_fordring_lh : public CreatureScript
{
    public:
        npc_highlord_tirion_fordring_lh() : CreatureScript("npc_highlord_tirion_fordring_lh") { }

        struct npc_highlord_tirion_fordringAI : public ScriptedAI
        {
            npc_highlord_tirion_fordringAI(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
            {
                Initialize();
            }

            void Initialize()
            {
                _theLichKing.Clear();
                _bolvarFordragon.Clear();
                _factionNPC.Clear();
                _damnedKills = 0;
            }

            void Reset() override
            {
                _events.Reset();
                Initialize();
            }

            // IMPORTANT NOTE: This is triggered from per-GUID scripts
            // of The Damned SAI
            void SetData(uint32 type, uint32 data) override
            {
                if (type == DATA_DAMNED_KILLS && data == 1)
                {
                    if (++_damnedKills == 2)
                    {
                        if (Creature* theLichKing = me->FindNearestCreature(NPC_THE_LICH_KING_LH, 150.0f))
                        {
                            if (Creature* bolvarFordragon = me->FindNearestCreature(NPC_HIGHLORD_BOLVAR_FORDRAGON_LH, 150.0f))
                            {
                                if (Creature* factionNPC = me->FindNearestCreature(_instance->GetOwnerTeam() == HORDE ? NPC_SE_HIGH_OVERLORD_SAURFANG : NPC_SE_MURADIN_BRONZEBEARD, 50.0f))
                                {
                                    me->setActive(true);
                                    _theLichKing = theLichKing->GetGUID();
                                    theLichKing->setActive(true);
                                    _bolvarFordragon = bolvarFordragon->GetGUID();
                                    bolvarFordragon->setActive(true);
                                    _factionNPC = factionNPC->GetGUID();
                                    factionNPC->setActive(true);
                                }
                            }
                        }

                        if (!_bolvarFordragon || !_theLichKing || !_factionNPC)
                            return;

                        Talk(SAY_TIRION_INTRO_1);
                        _events.ScheduleEvent(EVENT_TIRION_INTRO_2, 4000);
                        _events.ScheduleEvent(EVENT_TIRION_INTRO_3, 14000);
                        _events.ScheduleEvent(EVENT_TIRION_INTRO_4, 18000);
                        _events.ScheduleEvent(EVENT_TIRION_INTRO_5, 31000);
                        _events.ScheduleEvent(EVENT_LK_INTRO_1, 35000);
                        _events.ScheduleEvent(EVENT_TIRION_INTRO_6, 51000);
                        _events.ScheduleEvent(EVENT_LK_INTRO_2, 58000);
                        _events.ScheduleEvent(EVENT_LK_INTRO_3, 74000);
                        _events.ScheduleEvent(EVENT_LK_INTRO_4, 86000);
                        _events.ScheduleEvent(EVENT_BOLVAR_INTRO_1, 100000);
                        _events.ScheduleEvent(EVENT_LK_INTRO_5, 108000);

                        if (_instance->GetOwnerTeam() == HORDE)
                        {
                            _events.ScheduleEvent(EVENT_SAURFANG_INTRO_1, 120000);
                            _events.ScheduleEvent(EVENT_TIRION_INTRO_H_7, 129000);
                            _events.ScheduleEvent(EVENT_SAURFANG_INTRO_2, 139000);
                            _events.ScheduleEvent(EVENT_SAURFANG_INTRO_3, 150000);
                            _events.ScheduleEvent(EVENT_SAURFANG_INTRO_4, 162000);
                            _events.ScheduleEvent(EVENT_SAURFANG_RUN, 170000);
                        }
                        else
                        {
                            _events.ScheduleEvent(EVENT_MURADIN_INTRO_1, 120000);
                            _events.ScheduleEvent(EVENT_MURADIN_INTRO_2, 124000);
                            _events.ScheduleEvent(EVENT_MURADIN_INTRO_3, 127000);
                            _events.ScheduleEvent(EVENT_TIRION_INTRO_A_7, 136000);
                            _events.ScheduleEvent(EVENT_MURADIN_INTRO_4, 144000);
                            _events.ScheduleEvent(EVENT_MURADIN_INTRO_5, 151000);
                            _events.ScheduleEvent(EVENT_MURADIN_RUN, 157000);
                        }
                    }
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (_damnedKills != 2)
                    return;

                _events.Update(diff);

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_TIRION_INTRO_2:
                            me->HandleEmoteCommand(EMOTE_ONESHOT_EXCLAMATION);
                            break;
                        case EVENT_TIRION_INTRO_3:
                            Talk(SAY_TIRION_INTRO_2);
                            break;
                        case EVENT_TIRION_INTRO_4:
                            me->HandleEmoteCommand(EMOTE_ONESHOT_EXCLAMATION);
                            break;
                        case EVENT_TIRION_INTRO_5:
                            Talk(SAY_TIRION_INTRO_3);
                            break;
                        case EVENT_LK_INTRO_1:
                            me->HandleEmoteCommand(EMOTE_ONESHOT_POINT_NO_SHEATHE);
                            if (Creature* theLichKing = ObjectAccessor::GetCreature(*me, _theLichKing))
                                theLichKing->AI()->Talk(SAY_LK_INTRO_1);
                            break;
                        case EVENT_TIRION_INTRO_6:
                            Talk(SAY_TIRION_INTRO_4);
                            break;
                        case EVENT_LK_INTRO_2:
                            if (Creature* theLichKing = ObjectAccessor::GetCreature(*me, _theLichKing))
                                theLichKing->AI()->Talk(SAY_LK_INTRO_2);
                            break;
                        case EVENT_LK_INTRO_3:
                            if (Creature* theLichKing = ObjectAccessor::GetCreature(*me, _theLichKing))
                                theLichKing->AI()->Talk(SAY_LK_INTRO_3);
                            break;
                        case EVENT_LK_INTRO_4:
                            if (Creature* theLichKing = ObjectAccessor::GetCreature(*me, _theLichKing))
                                theLichKing->AI()->Talk(SAY_LK_INTRO_4);
                            break;
                        case EVENT_BOLVAR_INTRO_1:
                            if (Creature* bolvarFordragon = ObjectAccessor::GetCreature(*me, _bolvarFordragon))
                            {
                                bolvarFordragon->AI()->Talk(SAY_BOLVAR_INTRO_1);
                                bolvarFordragon->setActive(false);
                            }
                            break;
                        case EVENT_LK_INTRO_5:
                            if (Creature* theLichKing = ObjectAccessor::GetCreature(*me, _theLichKing))
                            {
                                theLichKing->AI()->Talk(SAY_LK_INTRO_5);
                                theLichKing->setActive(false);
                            }
                            break;
                        case EVENT_SAURFANG_INTRO_1:
                            if (Creature* saurfang = ObjectAccessor::GetCreature(*me, _factionNPC))
                                saurfang->AI()->Talk(SAY_SAURFANG_INTRO_1);
                            break;
                        case EVENT_TIRION_INTRO_H_7:
                            Talk(SAY_TIRION_INTRO_H_5);
                            break;
                        case EVENT_SAURFANG_INTRO_2:
                            if (Creature* saurfang = ObjectAccessor::GetCreature(*me, _factionNPC))
                                saurfang->AI()->Talk(SAY_SAURFANG_INTRO_2);
                            break;
                        case EVENT_SAURFANG_INTRO_3:
                            if (Creature* saurfang = ObjectAccessor::GetCreature(*me, _factionNPC))
                                saurfang->AI()->Talk(SAY_SAURFANG_INTRO_3);
                            break;
                        case EVENT_SAURFANG_INTRO_4:
                            if (Creature* saurfang = ObjectAccessor::GetCreature(*me, _factionNPC))
                                saurfang->AI()->Talk(SAY_SAURFANG_INTRO_4);
                            break;
                        case EVENT_MURADIN_RUN:
                        case EVENT_SAURFANG_RUN:
                            //if (Creature* factionNPC = ObjectAccessor::GetCreature(*me, _factionNPC))
                                // factionNPC->GetMotionMaster()->MovePath(factionNPC->GetSpawnId()*10, false);
                                // To be changed to splines.
                            me->setActive(false);
                            _damnedKills = 3;
                            break;
                        case EVENT_MURADIN_INTRO_1:
                            if (Creature* muradin = ObjectAccessor::GetCreature(*me, _factionNPC))
                                muradin->AI()->Talk(SAY_MURADIN_INTRO_1);
                            break;
                        case EVENT_MURADIN_INTRO_2:
                            if (Creature* muradin = ObjectAccessor::GetCreature(*me, _factionNPC))
                                muradin->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                            break;
                        case EVENT_MURADIN_INTRO_3:
                            if (Creature* muradin = ObjectAccessor::GetCreature(*me, _factionNPC))
                                muradin->HandleEmoteCommand(EMOTE_ONESHOT_EXCLAMATION);
                            break;
                        case EVENT_TIRION_INTRO_A_7:
                            Talk(SAY_TIRION_INTRO_A_5);
                            break;
                        case EVENT_MURADIN_INTRO_4:
                            if (Creature* muradin = ObjectAccessor::GetCreature(*me, _factionNPC))
                                muradin->AI()->Talk(SAY_MURADIN_INTRO_2);
                            break;
                        case EVENT_MURADIN_INTRO_5:
                            if (Creature* muradin = ObjectAccessor::GetCreature(*me, _factionNPC))
                                muradin->AI()->Talk(SAY_MURADIN_INTRO_3);
                            break;
                        default:
                            break;
                    }
                }
            }

        private:
            EventMap _events;
            InstanceScript* const _instance;
            ObjectGuid _theLichKing;
            ObjectGuid _bolvarFordragon;
            ObjectGuid _factionNPC;
            uint16 _damnedKills;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<npc_highlord_tirion_fordringAI>(creature);
        }
};

class npc_rotting_frost_giant : public CreatureScript
{
    public:
        npc_rotting_frost_giant() : CreatureScript("npc_rotting_frost_giant") { }

        struct npc_rotting_frost_giantAI : public ScriptedAI
        {
            npc_rotting_frost_giantAI(Creature* creature) : ScriptedAI(creature)
            {
            }

            void Reset() override
            {
                _events.Reset();
                _events.ScheduleEvent(EVENT_DEATH_PLAGUE, 15000);
                _events.ScheduleEvent(EVENT_STOMP, urand(5000, 8000));
                _events.ScheduleEvent(EVENT_ARCTIC_BREATH, urand(10000, 15000));
            }

            void JustDied(Unit* /*killer*/) override
            {
                _events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                _events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_DEATH_PLAGUE:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.0f, true))
                            {
                                Talk(EMOTE_DEATH_PLAGUE_WARNING, target);
                                DoCast(target, SPELL_DEATH_PLAGUE);
                            }
                            _events.ScheduleEvent(EVENT_DEATH_PLAGUE, 15000);
                            break;
                        case EVENT_STOMP:
                            DoCastVictim(SPELL_STOMP);
                            _events.ScheduleEvent(EVENT_STOMP, urand(15000, 18000));
                            break;
                        case EVENT_ARCTIC_BREATH:
                            DoCastVictim(SPELL_ARCTIC_BREATH);
                            _events.ScheduleEvent(EVENT_ARCTIC_BREATH, urand(26000, 33000));
                            break;
                        default:
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }

        private:
            EventMap _events;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<npc_rotting_frost_giantAI>(creature);
        }
};

class npc_frost_freeze_trap : public CreatureScript
{
    public:
        npc_frost_freeze_trap() : CreatureScript("npc_frost_freeze_trap") { }

        struct npc_frost_freeze_trapAI: public ScriptedAI
        {
            npc_frost_freeze_trapAI(Creature* creature) : ScriptedAI(creature)
            {
                SetCombatMovement(false);
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case 1000:
                    case 11000:
                        _events.ScheduleEvent(EVENT_ACTIVATE_TRAP, uint32(action));
                        break;
                    default:
                        break;
                }
            }

            void UpdateAI(uint32 diff) override
            {
                _events.Update(diff);

                if (_events.ExecuteEvent() == EVENT_ACTIVATE_TRAP)
                {
                    DoCast(me, SPELL_COLDFLAME_JETS);
                    _events.ScheduleEvent(EVENT_ACTIVATE_TRAP, 22000);
                }
            }

        private:
            EventMap _events;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<npc_frost_freeze_trapAI>(creature);
        }
};

class npc_alchemist_adrianna : public CreatureScript
{
    public:
        npc_alchemist_adrianna() : CreatureScript("npc_alchemist_adrianna") { }

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            if (!creature->FindCurrentSpellBySpellId(SPELL_HARVEST_BLIGHT_SPECIMEN) && !creature->FindCurrentSpellBySpellId(SPELL_HARVEST_BLIGHT_SPECIMEN25))
                if (player->HasAura(SPELL_ORANGE_BLIGHT_RESIDUE) && player->HasAura(SPELL_GREEN_BLIGHT_RESIDUE))
                    creature->CastSpell(creature, SPELL_HARVEST_BLIGHT_SPECIMEN, false);
            return false;
        }
};

class boss_sister_svalna : public CreatureScript
{
    public:
        boss_sister_svalna() : CreatureScript("boss_sister_svalna") { }

        struct boss_sister_svalnaAI : public BossAI
        {
            boss_sister_svalnaAI(Creature* creature) : BossAI(creature, DATA_SISTER_SVALNA),
                _isEventInProgress(false)
            {
            }

            void InitializeAI() override
            {
                if (!me->isDead())
                    Reset();

                me->SetReactState(REACT_PASSIVE);
            }

            void Reset() override
            {
                _Reset();
                me->SetReactState(REACT_DEFENSIVE);
                _isEventInProgress = false;
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_SVALNA_DEATH);

                uint64 delay = 1;
                for (uint32 i = 0; i < 4; ++i)
                {
                    if (Creature* crusader = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_CAPTAIN_ARNATH + i)))
                    {
                        if (crusader->IsAlive() && crusader->GetEntry() == crusader->GetCreatureData()->id)
                        {
                            crusader->m_Events.AddEvent(new CaptainSurviveTalk(*crusader), crusader->m_Events.CalculateTime(delay));
                            delay += 6000;
                        }
                    }
                }
            }

            void EnterCombat(Unit* /*attacker*/) override
            {
                _EnterCombat();
                if (Creature* crok = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_CROK_SCOURGEBANE)))
                    crok->AI()->Talk(SAY_CROK_COMBAT_SVALNA);
                events.ScheduleEvent(EVENT_SVALNA_COMBAT, 9000);
                events.ScheduleEvent(EVENT_IMPALING_SPEAR, urand(40000, 50000));
                events.ScheduleEvent(EVENT_AETHER_SHIELD, urand(100000, 110000));
            }

            void KilledUnit(Unit* victim) override
            {
                switch (victim->GetTypeId())
                {
                    case TYPEID_PLAYER:
                        Talk(SAY_SVALNA_KILL);
                        break;
                    case TYPEID_UNIT:
                        switch (victim->GetEntry())
                        {
                            case NPC_CAPTAIN_ARNATH:
                            case NPC_CAPTAIN_BRANDON:
                            case NPC_CAPTAIN_GRONDEL:
                            case NPC_CAPTAIN_RUPERT:
                                Talk(SAY_SVALNA_KILL_CAPTAIN);
                                break;
                            default:
                                break;
                        }
                        break;
                    default:
                        break;
                }
            }

            void JustReachedHome() override
            {
                me->SetReactState(REACT_PASSIVE);
                me->SetDisableGravity(false);
                me->SetHover(false);
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_KILL_CAPTAIN:
                        me->CastCustomSpell(SPELL_CARESS_OF_DEATH, SPELLVALUE_MAX_TARGETS, 1, me, true);
                        break;
                    case ACTION_START_GAUNTLET:
                        me->setActive(true);
                        _isEventInProgress = true;
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                        events.ScheduleEvent(EVENT_SVALNA_START, 25000);
                        break;
                    case ACTION_RESURRECT_CAPTAINS:
                        events.ScheduleEvent(EVENT_SVALNA_RESURRECT, 7000);
                        break;
                    case ACTION_CAPTAIN_DIES:
                        Talk(SAY_SVALNA_CAPTAIN_DEATH);
                        break;
                    case ACTION_RESET_EVENT:
                        me->setActive(false);
                        Reset();
                        break;
                    default:
                        break;
                }
            }

            void SpellHit(Unit* caster, SpellInfo const* spell) override
            {
                if (spell->Id == SPELL_HURL_SPEAR && me->HasAura(SPELL_AETHER_SHIELD))
                {
                    me->RemoveAurasDueToSpell(SPELL_AETHER_SHIELD);
                    Talk(EMOTE_SVALNA_BROKEN_SHIELD, caster);
                }
            }

            void MovementInform(uint32 type, uint32 id) override
            {
                if (type != EFFECT_MOTION_TYPE || id != POINT_LAND)
                    return;

                _isEventInProgress = false;
                me->setActive(false);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                me->SetDisableGravity(false);
                me->SetHover(false);
            }

            void SpellHitTarget(Unit* target, SpellInfo const* spell) override
            {
                switch (spell->Id)
                {
                    case SPELL_IMPALING_SPEAR_KILL:
                        me->Kill(target);
                        break;
                    case SPELL_IMPALING_SPEAR:
                        if (TempSummon* summon = target->SummonCreature(NPC_IMPALING_SPEAR, *target))
                        {
                            Talk(EMOTE_SVALNA_IMPALE, target);
                            summon->CastCustomSpell(VEHICLE_SPELL_RIDE_HARDCODED, SPELLVALUE_BASE_POINT0, 1, target, false);
                            summon->SetFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_UNK1 | UNIT_FLAG2_ALLOW_ENEMY_INTERACT);
                        }
                        break;
                    default:
                        break;
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim() && !_isEventInProgress)
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SVALNA_START:
                            Talk(SAY_SVALNA_EVENT_START);
                            break;
                        case EVENT_SVALNA_RESURRECT:
                            Talk(SAY_SVALNA_RESURRECT_CAPTAINS);
                            me->CastSpell(me, SPELL_REVIVE_CHAMPION, false);
                            break;
                        case EVENT_SVALNA_COMBAT:
                            me->SetReactState(REACT_DEFENSIVE);
                            Talk(SAY_SVALNA_AGGRO);
                            break;
                        case EVENT_IMPALING_SPEAR:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.0f, true, -SPELL_IMPALING_SPEAR))
                            {
                                DoCast(me, SPELL_AETHER_SHIELD);
                                DoCast(target, SPELL_IMPALING_SPEAR);
                            }
                            events.ScheduleEvent(EVENT_IMPALING_SPEAR, urand(20000, 25000));
                            break;
                        default:
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }

        private:
            bool _isEventInProgress;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<boss_sister_svalnaAI>(creature);
        }
};

class npc_crok_scourgebane : public CreatureScript
{
    public:
        npc_crok_scourgebane() : CreatureScript("npc_crok_scourgebane") { }

        struct npc_crok_scourgebaneAI : public npc_escortAI
        {
            npc_crok_scourgebaneAI(Creature* creature) : npc_escortAI(creature),
                _instance(creature->GetInstanceScript()), _respawnTime(creature->GetRespawnDelay()),
                _corpseDelay(creature->GetCorpseDelay())
            {
                Initialize();
                SetDespawnAtEnd(false);
                SetDespawnAtFar(false);
                _isEventActive = false;
                _isEventDone = _instance->GetBossState(DATA_SISTER_SVALNA) == DONE;
                _currentWPid = 0;
            }

            void Initialize()
            {
                _didUnderTenPercentText = false;
                _wipeCheckTimer = 1000;
            }

            void Reset() override
            {
                _events.Reset();
                _events.ScheduleEvent(EVENT_SCOURGE_STRIKE, urand(7500, 12500));
                _events.ScheduleEvent(EVENT_DEATH_STRIKE, urand(25000, 30000));
                me->SetReactState(REACT_DEFENSIVE);
                Initialize();
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_START_GAUNTLET)
                {
                    if (_isEventDone || !me->IsAlive())
                        return;

                    _isEventActive = true;
                    _isEventDone = true;
                    // Load Grid with Sister Svalna
                    me->GetMap()->LoadGrid(4356.71f, 2484.33f);
                    if (Creature* svalna = ObjectAccessor::GetCreature(*me, _instance->GetGuidData(DATA_SISTER_SVALNA)))
                        svalna->AI()->DoAction(ACTION_START_GAUNTLET);
                    Talk(SAY_CROK_INTRO_1);
                    _events.ScheduleEvent(EVENT_ARNATH_INTRO_2, 7000);
                    _events.ScheduleEvent(EVENT_CROK_INTRO_3, 14000);
                    _events.ScheduleEvent(EVENT_START_PATHING, 37000);
                    me->setActive(true);
                    for (uint32 i = 0; i < 4; ++i)
                        if (Creature* crusader = ObjectAccessor::GetCreature(*me, _instance->GetGuidData(DATA_CAPTAIN_ARNATH + i)))
                            crusader->AI()->DoAction(ACTION_START_GAUNTLET);
                }
                else if (action == ACTION_RESET_EVENT)
                {
                    _isEventActive = false;
                    _isEventDone = _instance->GetBossState(DATA_SISTER_SVALNA) == DONE;
                    me->setActive(false);
                    _aliveTrash.clear();
                    _currentWPid = 0;
                }
            }

            void SetGUID(ObjectGuid guid, int32 type/* = 0*/) override
            {
                if (type == ACTION_VRYKUL_DEATH)
                {
                    _aliveTrash.erase(guid);
                    if (_aliveTrash.empty())
                    {
                        SetEscortPaused(false);
                        if (_currentWPid == 4 && _isEventActive)
                        {
                            _isEventActive = false;
                            me->setActive(false);
                            Talk(SAY_CROK_FINAL_WP);
                            if (Creature* svalna = ObjectAccessor::GetCreature(*me, _instance->GetGuidData(DATA_SISTER_SVALNA)))
                                svalna->AI()->DoAction(ACTION_RESURRECT_CAPTAINS);
                        }
                    }
                }
            }

            void WaypointReached(uint32 waypointId) override
            {
                switch (waypointId)
                {
                    // pause pathing until trash pack is cleared
                    case 0:
                        Talk(SAY_CROK_COMBAT_WP_0);
                        if (!_aliveTrash.empty())
                            SetEscortPaused(true);
                        break;
                    case 1:
                        Talk(SAY_CROK_COMBAT_WP_1);
                        if (!_aliveTrash.empty())
                            SetEscortPaused(true);
                        break;
                    case 4:
                        if (_aliveTrash.empty() && _isEventActive)
                        {
                            _isEventActive = false;
                            me->setActive(false);
                            Talk(SAY_CROK_FINAL_WP);
                            if (Creature* svalna = ObjectAccessor::GetCreature(*me, _instance->GetGuidData(DATA_SISTER_SVALNA)))
                                svalna->AI()->DoAction(ACTION_RESURRECT_CAPTAINS);
                        }
                        break;
                    default:
                        break;
                }
            }

            void WaypointStart(uint32 waypointId) override
            {
                _currentWPid = waypointId;
                switch (waypointId)
                {
                    case 0:
                    case 1:
                    case 4:
                    {
                        // get spawns by home position
                        float minY = 2600.0f;
                        float maxY = 2650.0f;
                        if (waypointId == 1)
                        {
                            minY -= 50.0f;
                            maxY -= 50.0f;
                            // at waypoints 1 and 2 she kills one captain
                            if (Creature* svalna = ObjectAccessor::GetCreature(*me, _instance->GetGuidData(DATA_SISTER_SVALNA)))
                                svalna->AI()->DoAction(ACTION_KILL_CAPTAIN);
                        }
                        else if (waypointId == 4)
                        {
                            minY -= 100.0f;
                            maxY -= 100.0f;
                        }

                        // get all nearby vrykul
                        std::list<Creature*> temp;
                        FrostwingVrykulSearcher check(me, 80.0f);
                        Trinity::CreatureListSearcher<FrostwingVrykulSearcher> searcher(me, temp, check);
                        Trinity::VisitAllNearbyObjects(me, 80.f, searcher);

                        _aliveTrash.clear();
                        for (std::list<Creature*>::iterator itr = temp.begin(); itr != temp.end(); ++itr)
                            if ((*itr)->GetHomePosition().GetPositionY() < maxY && (*itr)->GetHomePosition().GetPositionY() > minY)
                                _aliveTrash.insert((*itr)->GetGUID());
                        break;
                    }
                    // at waypoints 1 and 2 she kills one captain
                    case 2:
                        if (Creature* svalna = ObjectAccessor::GetCreature(*me, _instance->GetGuidData(DATA_SISTER_SVALNA)))
                            svalna->AI()->DoAction(ACTION_KILL_CAPTAIN);
                        break;
                    default:
                        break;
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                // check wipe
                if (!_wipeCheckTimer)
                {
                    _wipeCheckTimer = 1000;
                    Player* player = NULL;
                    Trinity::AnyPlayerInObjectRangeCheck check(me, 60.0f);
                    Trinity::PlayerSearcher<Trinity::AnyPlayerInObjectRangeCheck> searcher(me, player, check);
                    Trinity::VisitAllNearbyObjects(me, 60.f, searcher);
                    // wipe
                    if (!player)
                    {
                        damage *= 100;
                        if (damage >= me->GetHealth())
                        {
                            FrostwingGauntletRespawner respawner;
                            Trinity::CreatureWorker<FrostwingGauntletRespawner> worker(me, respawner);
                            Trinity::VisitAllNearbyObjects(me, 333.0f, worker);
                            Talk(SAY_CROK_DEATH);
                        }
                        return;
                    }
                }

                if (HealthBelowPct(10))
                {
                    if (!_didUnderTenPercentText)
                    {
                        _didUnderTenPercentText = true;
                        if (_isEventActive)
                            Talk(SAY_CROK_WEAKENING_GAUNTLET);
                        else
                            Talk(SAY_CROK_WEAKENING_SVALNA);
                    }

                    damage = 0;
                    DoCast(me, SPELL_ICEBOUND_ARMOR);
                    _events.ScheduleEvent(EVENT_HEALTH_CHECK, 1000);
                }
            }

            void UpdateEscortAI(uint32 diff) override
            {
                if (_wipeCheckTimer <= diff)
                    _wipeCheckTimer = 0;
                else
                    _wipeCheckTimer -= diff;

                if (!UpdateVictim() && !_isEventActive)
                    return;

                _events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ARNATH_INTRO_2:
                            if (Creature* arnath = ObjectAccessor::GetCreature(*me, _instance->GetGuidData(DATA_CAPTAIN_ARNATH)))
                                arnath->AI()->Talk(SAY_ARNATH_INTRO_2);
                            break;
                        case EVENT_CROK_INTRO_3:
                            Talk(SAY_CROK_INTRO_3);
                            break;
                        case EVENT_START_PATHING:
                            Start(true, true);
                            break;
                        case EVENT_SCOURGE_STRIKE:
                            DoCastVictim(SPELL_SCOURGE_STRIKE);
                            _events.ScheduleEvent(EVENT_SCOURGE_STRIKE, urand(10000, 14000));
                            break;
                        case EVENT_DEATH_STRIKE:
                            if (HealthBelowPct(20))
                                DoCastVictim(SPELL_DEATH_STRIKE);
                            _events.ScheduleEvent(EVENT_DEATH_STRIKE, urand(5000, 10000));
                            break;
                        case EVENT_HEALTH_CHECK:
                            if (HealthAbovePct(15))
                            {
                                me->RemoveAurasDueToSpell(SPELL_ICEBOUND_ARMOR);
                                _didUnderTenPercentText = false;
                            }
                            else
                            {
                                me->DealHeal(me, me->CountPctFromMaxHealth(5));
                                _events.ScheduleEvent(EVENT_HEALTH_CHECK, 1000);
                            }
                            break;
                        default:
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }

            bool CanAIAttack(Unit const* target) const override
            {
                // do not see targets inside Frostwing Halls when we are not there
                return (me->GetPositionY() > 2660.0f) == (target->GetPositionY() > 2660.0f);
            }

        private:
            EventMap _events;
            GuidSet _aliveTrash;
            InstanceScript* _instance;
            uint32 _currentWPid;
            uint32 _wipeCheckTimer;
            uint32 const _respawnTime;
            uint32 const _corpseDelay;
            bool _isEventActive;
            bool _isEventDone;
            bool _didUnderTenPercentText;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<npc_crok_scourgebaneAI>(creature);
        }
};

struct npc_argent_captainAI : public ScriptedAI
{
    public:
        npc_argent_captainAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()), _firstDeath(true)
        {
            FollowAngle = PET_FOLLOW_ANGLE;
            FollowDist = PET_FOLLOW_DIST;
            IsUndead = false;
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (_firstDeath)
            {
                _firstDeath = false;
                Talk(SAY_CAPTAIN_DEATH);
            }
            else
                Talk(SAY_CAPTAIN_SECOND_DEATH);
        }

        void KilledUnit(Unit* victim) override
        {
            if (victim->GetTypeId() == TYPEID_PLAYER)
                Talk(SAY_CAPTAIN_KILL);
        }

        void DoAction(int32 action) override
        {
            if (action == ACTION_START_GAUNTLET)
            {
                if (Creature* crok = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_CROK_SCOURGEBANE)))
                {
                    me->SetReactState(REACT_DEFENSIVE);
                    FollowAngle = me->GetAngle(crok) + me->GetOrientation();
                    FollowDist = me->GetDistance2d(crok);
                    me->GetMotionMaster()->MoveFollow(crok, FollowDist, FollowAngle, MOTION_SLOT_IDLE);
                }

                me->setActive(true);
            }
            else if (action == ACTION_RESET_EVENT)
            {
                _firstDeath = true;
            }
        }

        void EnterCombat(Unit* /*target*/) override
        {
            me->SetHomePosition(*me);
            if (IsUndead)
                DoZoneInCombat();
        }

        bool CanAIAttack(Unit const* target) const override
        {
            // do not see targets inside Frostwing Halls when we are not there
            return (me->GetPositionY() > 2660.0f) == (target->GetPositionY() > 2660.0f);
        }

        void EnterEvadeMode() override
        {
            // not yet following
            if (me->GetMotionMaster()->GetMotionSlotType(MOTION_SLOT_IDLE) != CHASE_MOTION_TYPE || IsUndead)
            {
                ScriptedAI::EnterEvadeMode();
                return;
            }

            if (!_EnterEvadeMode())
                return;

            if (!me->GetVehicle())
            {
                me->GetMotionMaster()->Clear(false);
                if (Creature* crok = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_CROK_SCOURGEBANE)))
                    me->GetMotionMaster()->MoveFollow(crok, FollowDist, FollowAngle, MOTION_SLOT_IDLE);
            }

            Reset();
        }

        void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
        {
            if (spell->Id == SPELL_REVIVE_CHAMPION && !IsUndead)
            {
                IsUndead = true;
                me->setDeathState(JUST_RESPAWNED);
                uint32 newEntry = 0;
                switch (me->GetEntry())
                {
                    case NPC_CAPTAIN_ARNATH:
                        newEntry = NPC_CAPTAIN_ARNATH_UNDEAD;
                        break;
                    case NPC_CAPTAIN_BRANDON:
                        newEntry = NPC_CAPTAIN_BRANDON_UNDEAD;
                        break;
                    case NPC_CAPTAIN_GRONDEL:
                        newEntry = NPC_CAPTAIN_GRONDEL_UNDEAD;
                        break;
                    case NPC_CAPTAIN_RUPERT:
                        newEntry = NPC_CAPTAIN_RUPERT_UNDEAD;
                        break;
                    default:
                        return;
                }

                Talk(SAY_CAPTAIN_RESURRECTED);
                me->UpdateEntry(newEntry, ALLIANCE, me->GetCreatureData());
                DoCast(me, SPELL_UNDEATH, true);
            }
        }

    protected:
        EventMap events;
        InstanceScript* instance;
        float FollowAngle;
        float FollowDist;
        bool IsUndead;

    private:
        bool _firstDeath;
};

class npc_captain_arnath : public CreatureScript
{
    public:
        npc_captain_arnath() : CreatureScript("npc_captain_arnath") { }

        struct npc_captain_arnathAI : public npc_argent_captainAI
        {
            npc_captain_arnathAI(Creature* creature) : npc_argent_captainAI(creature)
            {
            }

            void Reset() override
            {
                events.Reset();
                events.ScheduleEvent(EVENT_ARNATH_FLASH_HEAL, urand(4000, 7000));
                events.ScheduleEvent(EVENT_ARNATH_PW_SHIELD, urand(8000, 14000));
                events.ScheduleEvent(EVENT_ARNATH_SMITE, urand(3000, 6000));
                if (Is25ManRaid() && IsUndead)
                    events.ScheduleEvent(EVENT_ARNATH_DOMINATE_MIND, urand(22000, 27000));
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
                        case EVENT_ARNATH_FLASH_HEAL:
                            if (Creature* target = FindFriendlyCreature())
                                DoCast(target, SPELL_FLASH_HEAL);
                            events.ScheduleEvent(EVENT_ARNATH_FLASH_HEAL, urand(6000, 9000));
                            break;
                        case EVENT_ARNATH_PW_SHIELD:
                        {
                            std::list<Creature*> targets = DoFindFriendlyMissingBuff(40.0f, SPELL_POWER_WORD_SHIELD);
                            DoCast(Trinity::Containers::SelectRandomContainerElement(targets), SPELL_POWER_WORD_SHIELD);
                            events.ScheduleEvent(EVENT_ARNATH_PW_SHIELD, urand(15000, 20000));
                            break;
                        }
                        case EVENT_ARNATH_SMITE:
                            DoCastVictim(SPELL_SMITE);
                            events.ScheduleEvent(EVENT_ARNATH_SMITE, urand(4000, 7000));
                            break;
                        case EVENT_ARNATH_DOMINATE_MIND:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.0f, true))
                                DoCast(target, SPELL_DOMINATE_MIND);
                            events.ScheduleEvent(EVENT_ARNATH_DOMINATE_MIND, urand(28000, 37000));
                            break;
                        default:
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }

        private:
            Creature* FindFriendlyCreature() const
            {
                Creature* target = NULL;
                Trinity::MostHPMissingInRange u_check(me, 60.0f, 0, 0);
                Trinity::CreatureLastSearcher<Trinity::MostHPMissingInRange> searcher(me, target, u_check);
                Trinity::VisitAllNearbyObjects(me, 60.f, searcher);
                return target;
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<npc_captain_arnathAI>(creature);
        }
};

class npc_captain_brandon : public CreatureScript
{
    public:
        npc_captain_brandon() : CreatureScript("npc_captain_brandon") { }

        struct npc_captain_brandonAI : public npc_argent_captainAI
        {
            npc_captain_brandonAI(Creature* creature) : npc_argent_captainAI(creature)
            {
            }

            void Reset() override
            {
                events.Reset();
                events.ScheduleEvent(EVENT_BRANDON_CRUSADER_STRIKE, urand(6000, 10000));
                events.ScheduleEvent(EVENT_BRANDON_DIVINE_SHIELD, 500);
                events.ScheduleEvent(EVENT_BRANDON_JUDGEMENT_OF_COMMAND, urand(8000, 13000));
                if (IsUndead)
                    events.ScheduleEvent(EVENT_BRANDON_HAMMER_OF_BETRAYAL, urand(25000, 30000));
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
                        case EVENT_BRANDON_CRUSADER_STRIKE:
                            DoCastVictim(SPELL_CRUSADER_STRIKE);
                            events.ScheduleEvent(EVENT_BRANDON_CRUSADER_STRIKE, urand(6000, 12000));
                            break;
                        case EVENT_BRANDON_DIVINE_SHIELD:
                            if (HealthBelowPct(20))
                                DoCast(me, SPELL_DIVINE_SHIELD);
                            events.ScheduleEvent(EVENT_BRANDON_DIVINE_SHIELD, 500);
                            break;
                        case EVENT_BRANDON_JUDGEMENT_OF_COMMAND:
                            DoCastVictim(SPELL_JUDGEMENT_OF_COMMAND);
                            events.ScheduleEvent(EVENT_BRANDON_JUDGEMENT_OF_COMMAND, urand(8000, 13000));
                            break;
                        case EVENT_BRANDON_HAMMER_OF_BETRAYAL:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.0f, true))
                                DoCast(target, SPELL_HAMMER_OF_BETRAYAL);
                            events.ScheduleEvent(EVENT_BRANDON_HAMMER_OF_BETRAYAL, urand(45000, 60000));
                            break;
                        default:
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<npc_captain_brandonAI>(creature);
        }
};

class npc_captain_grondel : public CreatureScript
{
    public:
        npc_captain_grondel() : CreatureScript("npc_captain_grondel") { }

        struct npc_captain_grondelAI : public npc_argent_captainAI
        {
            npc_captain_grondelAI(Creature* creature) : npc_argent_captainAI(creature)
            {
            }

            void Reset() override
            {
                events.Reset();
                events.ScheduleEvent(EVENT_GRONDEL_CHARGE_CHECK, 500);
                events.ScheduleEvent(EVENT_GRONDEL_MORTAL_STRIKE, urand(8000, 14000));
                events.ScheduleEvent(EVENT_GRONDEL_SUNDER_ARMOR, urand(3000, 12000));
                if (IsUndead)
                    events.ScheduleEvent(EVENT_GRONDEL_CONFLAGRATION, urand(12000, 17000));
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
                        case EVENT_GRONDEL_CHARGE_CHECK:
                            DoCastVictim(SPELL_CHARGE);
                            events.ScheduleEvent(EVENT_GRONDEL_CHARGE_CHECK, 500);
                            break;
                        case EVENT_GRONDEL_MORTAL_STRIKE:
                            DoCastVictim(SPELL_MORTAL_STRIKE);
                            events.ScheduleEvent(EVENT_GRONDEL_MORTAL_STRIKE, urand(10000, 15000));
                            break;
                        case EVENT_GRONDEL_SUNDER_ARMOR:
                            DoCastVictim(SPELL_SUNDER_ARMOR);
                            events.ScheduleEvent(EVENT_GRONDEL_SUNDER_ARMOR, urand(5000, 17000));
                            break;
                        case EVENT_GRONDEL_CONFLAGRATION:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                                DoCast(target, SPELL_CONFLAGRATION);
                            events.ScheduleEvent(EVENT_GRONDEL_CONFLAGRATION, urand(10000, 15000));
                            break;
                        default:
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<npc_captain_grondelAI>(creature);
        }
};

class npc_captain_rupert : public CreatureScript
{
    public:
        npc_captain_rupert() : CreatureScript("npc_captain_rupert") { }

        struct npc_captain_rupertAI : public npc_argent_captainAI
        {
            npc_captain_rupertAI(Creature* creature) : npc_argent_captainAI(creature)
            {
            }

            void Reset() override
            {
                events.Reset();
                events.ScheduleEvent(EVENT_RUPERT_FEL_IRON_BOMB, urand(15000, 20000));
                events.ScheduleEvent(EVENT_RUPERT_MACHINE_GUN, urand(25000, 30000));
                events.ScheduleEvent(EVENT_RUPERT_ROCKET_LAUNCH, urand(10000, 15000));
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
                        case EVENT_RUPERT_FEL_IRON_BOMB:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                DoCast(target, SPELL_FEL_IRON_BOMB);
                            events.ScheduleEvent(EVENT_RUPERT_FEL_IRON_BOMB, urand(15000, 20000));
                            break;
                        case EVENT_RUPERT_MACHINE_GUN:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1))
                                DoCast(target, SPELL_MACHINE_GUN);
                            events.ScheduleEvent(EVENT_RUPERT_MACHINE_GUN, urand(25000, 30000));
                            break;
                        case EVENT_RUPERT_ROCKET_LAUNCH:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1))
                                DoCast(target, SPELL_ROCKET_LAUNCH);
                            events.ScheduleEvent(EVENT_RUPERT_ROCKET_LAUNCH, urand(10000, 15000));
                            break;
                        default:
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<npc_captain_rupertAI>(creature);
        }
};

class npc_frostwing_vrykul : public CreatureScript
{
    public:
        npc_frostwing_vrykul() : CreatureScript("npc_frostwing_vrykul") { }

        struct npc_frostwing_vrykulAI : public SmartAI
        {
            npc_frostwing_vrykulAI(Creature* creature) : SmartAI(creature)
            {
            }

            bool CanAIAttack(Unit const* target) const override
            {
                // do not see targets inside Frostwing Halls when we are not there
                return (me->GetPositionY() > 2660.0f) == (target->GetPositionY() > 2660.0f) && SmartAI::CanAIAttack(target);
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_frostwing_vrykulAI(creature);
        }
};

class npc_impaling_spear : public CreatureScript
{
    public:
        npc_impaling_spear() : CreatureScript("npc_impaling_spear") { }

        struct npc_impaling_spearAI : public CreatureAI
        {
            npc_impaling_spearAI(Creature* creature) : CreatureAI(creature)
            {
                Initialize();
            }

            void Initialize()
            {
                _vehicleCheckTimer = 500;
            }

            void Reset() override
            {
                me->SetReactState(REACT_PASSIVE);
                Initialize();
            }

            void UpdateAI(uint32 diff) override
            {
                if (_vehicleCheckTimer <= diff)
                {
                    _vehicleCheckTimer = 500;
                    if (!me->GetVehicle())
                        me->DespawnOrUnsummon(100);
                }
                else
                    _vehicleCheckTimer -= diff;
            }

            uint32 _vehicleCheckTimer;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_impaling_spearAI(creature);
        }
};

class npc_arthas_teleport_visual : public CreatureScript
{
    public:
        npc_arthas_teleport_visual() : CreatureScript("npc_arthas_teleport_visual") { }

        struct npc_arthas_teleport_visualAI : public NullCreatureAI
        {
            npc_arthas_teleport_visualAI(Creature* creature) : NullCreatureAI(creature), _instance(creature->GetInstanceScript())
            {
            }

            void Reset() override
            {
                _events.Reset();
                if (_instance->GetBossState(DATA_PROFESSOR_PUTRICIDE) == DONE &&
                    _instance->GetBossState(DATA_BLOOD_QUEEN_LANA_THEL) == DONE &&
                    _instance->GetBossState(DATA_SINDRAGOSA) == DONE)
                    _events.ScheduleEvent(EVENT_SOUL_MISSILE, urand(1000, 6000));
            }

            void UpdateAI(uint32 diff) override
            {
                if (_events.Empty())
                    return;

                _events.Update(diff);

                if (_events.ExecuteEvent() == EVENT_SOUL_MISSILE)
                {
                    DoCastAOE(SPELL_SOUL_MISSILE);
                    _events.ScheduleEvent(EVENT_SOUL_MISSILE, urand(5000, 7000));
                }
            }

        private:
            InstanceScript* _instance;
            EventMap _events;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            // Distance from the center of the spire
            if (creature->GetExactDist2d(4357.052f, 2769.421f) < 100.0f && creature->GetHomePosition().GetPositionZ() < 315.0f)
                return GetIcecrownCitadelAI<npc_arthas_teleport_visualAI>(creature);

            // Default to no script
            return NULL;
        }
};

class spell_icc_stoneform : public SpellScriptLoader
{
    public:
        spell_icc_stoneform() : SpellScriptLoader("spell_icc_stoneform") { }

        class spell_icc_stoneform_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_icc_stoneform_AuraScript);

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Creature* target = GetTarget()->ToCreature())
                {
                    target->SetReactState(REACT_PASSIVE);
                    target->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC);
                    target->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_CUSTOM_SPELL_02);
                }
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Creature* target = GetTarget()->ToCreature())
                {
                    target->SetReactState(REACT_AGGRESSIVE);
                    target->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC);
                    target->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                }
            }

            void Register() override
            {
                OnEffectApply += AuraEffectApplyFn(spell_icc_stoneform_AuraScript::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectRemoveFn(spell_icc_stoneform_AuraScript::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_icc_stoneform_AuraScript();
        }
};

class spell_icc_sprit_alarm : public SpellScriptLoader
{
    public:
        spell_icc_sprit_alarm() : SpellScriptLoader("spell_icc_sprit_alarm") { }

        class spell_icc_sprit_alarm_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_icc_sprit_alarm_SpellScript);

            void HandleEvent(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                uint32 trapId = 0;
                switch (GetSpellInfo()->Effects[effIndex].MiscValue)
                {
                    case EVENT_AWAKEN_WARD_1:
                        trapId = GO_SPIRIT_ALARM_1;
                        break;
                    case EVENT_AWAKEN_WARD_2:
                        trapId = GO_SPIRIT_ALARM_2;
                        break;
                    case EVENT_AWAKEN_WARD_3:
                        trapId = GO_SPIRIT_ALARM_3;
                        break;
                    case EVENT_AWAKEN_WARD_4:
                        trapId = GO_SPIRIT_ALARM_4;
                        break;
                    default:
                        return;
                }

                if (GameObject* trap = GetCaster()->FindNearestGameObject(trapId, 5.0f))
                    trap->SetRespawnTime(trap->GetGOInfo()->GetAutoCloseTime());

                std::list<Creature*> wards;
                GetCaster()->GetCreatureListWithEntryInGrid(wards, NPC_DEATHBOUND_WARD, 150.0f);
                wards.sort(Trinity::ObjectDistanceOrderPred(GetCaster()));
                for (std::list<Creature*>::iterator itr = wards.begin(); itr != wards.end(); ++itr)
                {
                    if ((*itr)->IsAlive() && (*itr)->HasAura(SPELL_STONEFORM))
                    {
                        (*itr)->AI()->Talk(SAY_TRAP_ACTIVATE);
                        (*itr)->RemoveAurasDueToSpell(SPELL_STONEFORM);
                        if (Unit* target = (*itr)->SelectNearestTarget(150.0f))
                            (*itr)->AI()->AttackStart(target);
                        break;
                    }
                }
            }

            void Register() override
            {
                OnEffectHit += SpellEffectFn(spell_icc_sprit_alarm_SpellScript::HandleEvent, EFFECT_2, SPELL_EFFECT_SEND_EVENT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_icc_sprit_alarm_SpellScript();
        }
};

class DeathPlagueTargetSelector
{
    public:
        explicit DeathPlagueTargetSelector(Unit* caster) : _caster(caster) { }

        bool operator()(WorldObject* object) const
        {
            if (object == _caster)
                return true;

            if (object->GetTypeId() != TYPEID_PLAYER)
                return true;

            if (object->ToUnit()->HasAura(SPELL_RECENTLY_INFECTED) || object->ToUnit()->HasAura(SPELL_DEATH_PLAGUE_AURA))
                return true;

            return false;
        }

    private:
        Unit* _caster;
};

class spell_frost_giant_death_plague : public SpellScriptLoader
{
    public:
        spell_frost_giant_death_plague() : SpellScriptLoader("spell_frost_giant_death_plague") { }

        class spell_frost_giant_death_plague_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_frost_giant_death_plague_SpellScript);

        public:
            spell_frost_giant_death_plague_SpellScript()
            {
                _failed = false;
            }

        private:
            // First effect
            void CountTargets(WorldObjectList& targets)
            {
                targets.remove(GetCaster());
                _failed = targets.empty();
            }

            // Second effect
            void FilterTargets(WorldObjectList& targets)
            {
                // Select valid targets for jump
                targets.remove_if(DeathPlagueTargetSelector(GetCaster()));
                if (!targets.empty())
                {
                    WorldObject* target = Trinity::Containers::SelectRandomContainerElement(targets);
                    targets.clear();
                    targets.push_back(target);
                }

                targets.push_back(GetCaster());
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                if (GetHitUnit() != GetCaster())
                    GetCaster()->CastSpell(GetHitUnit(), SPELL_DEATH_PLAGUE_AURA, true);
                else if (_failed)
                    GetCaster()->CastSpell(GetCaster(), SPELL_DEATH_PLAGUE_KILL, true);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_frost_giant_death_plague_SpellScript::CountTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_frost_giant_death_plague_SpellScript::FilterTargets, EFFECT_1, TARGET_UNIT_SRC_AREA_ALLY);
                OnEffectHitTarget += SpellEffectFn(spell_frost_giant_death_plague_SpellScript::HandleScript, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            }

            bool _failed;
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_frost_giant_death_plague_SpellScript();
        }
};

class spell_icc_harvest_blight_specimen : public SpellScriptLoader
{
    public:
        spell_icc_harvest_blight_specimen() : SpellScriptLoader("spell_icc_harvest_blight_specimen") { }

        class spell_icc_harvest_blight_specimen_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_icc_harvest_blight_specimen_SpellScript);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                GetHitUnit()->RemoveAurasDueToSpell(uint32(GetEffectValue()));
            }

            void HandleQuestComplete(SpellEffIndex /*effIndex*/)
            {
                GetHitUnit()->RemoveAurasDueToSpell(uint32(GetEffectValue()));
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_icc_harvest_blight_specimen_SpellScript::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
                OnEffectHitTarget += SpellEffectFn(spell_icc_harvest_blight_specimen_SpellScript::HandleQuestComplete, EFFECT_1, SPELL_EFFECT_QUEST_COMPLETE);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_icc_harvest_blight_specimen_SpellScript();
        }
};

class AliveCheck
{
    public:
        bool operator()(WorldObject* object) const
        {
            if (Unit* unit = object->ToUnit())
                return unit->IsAlive();
            return true;
        }
};

class spell_svalna_revive_champion : public SpellScriptLoader
{
    public:
        spell_svalna_revive_champion() : SpellScriptLoader("spell_svalna_revive_champion") { }

        class spell_svalna_revive_champion_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_svalna_revive_champion_SpellScript);

            void RemoveAliveTarget(WorldObjectList& targets)
            {
                targets.remove_if(AliveCheck());
                Trinity::Containers::RandomResizeList(targets, 2);
            }

            void Land(SpellEffIndex /*effIndex*/)
            {
                Creature* caster = GetCaster()->ToCreature();
                if (!caster)
                    return;

                Position pos = caster->GetNearPosition(5.0f, 0.0f);
                //pos.m_positionZ = caster->GetBaseMap()->GetHeight(caster->GetPhaseMask(), pos.GetPositionX(), pos.GetPositionY(), caster->GetPositionZ(), true, 50.0f);
                //pos.m_positionZ += 0.05f;
                caster->SetHomePosition(pos);
                caster->GetMotionMaster()->MoveLand(POINT_LAND, pos);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_svalna_revive_champion_SpellScript::RemoveAliveTarget, EFFECT_0, TARGET_UNIT_DEST_AREA_ENTRY);
                OnEffectHit += SpellEffectFn(spell_svalna_revive_champion_SpellScript::Land, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_svalna_revive_champion_SpellScript();
        }
};

class spell_svalna_remove_spear : public SpellScriptLoader
{
    public:
        spell_svalna_remove_spear() : SpellScriptLoader("spell_svalna_remove_spear") { }

        class spell_svalna_remove_spear_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_svalna_remove_spear_SpellScript);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                if (Creature* target = GetHitCreature())
                {
                    if (Unit* vehicle = target->GetVehicleBase())
                        vehicle->RemoveAurasDueToSpell(SPELL_IMPALING_SPEAR);
                    target->DespawnOrUnsummon(1);
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_svalna_remove_spear_SpellScript::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_svalna_remove_spear_SpellScript();
        }
};

class spell_icc_frozen_orb : public SpellScriptLoader
{
public:
    spell_icc_frozen_orb() : SpellScriptLoader("spell_icc_frozen_orb") { }

    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl);

        void HandleEffectPeriodic(AuraEffect const* /*aurEff*/)
        {
            PreventDefaultAction();

            if (Unit* owner = GetUnitOwner())
            {
                Position HitPosition = owner->GetRandomNearPosition(20.0f);
                
                if (Creature* creature = owner->ToCreature())
                    if (Unit* target = creature->AI()->SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                        HitPosition = target->GetPosition();

                owner->CastSpell(HitPosition, 71285, true);
            }
        }

    public:
        void Register() override
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_script_impl();
    }
};

class spell_icc_twisted_winds : public SpellScriptLoader
{
public:
    spell_icc_twisted_winds() : SpellScriptLoader("spell_icc_twisted_winds") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleScript(SpellEffIndex effIndex)
        {
            Creature* target = GetHitCreature();
            Creature* caster = GetCaster()->GetTypeId() == TYPEID_UNIT ? GetCaster()->ToCreature() : nullptr;

            if (!target || !caster)
                return;

            Unit* targetVictim = target->GetVictim();
            Unit* casterVictim = caster->GetVictim();

            if (!targetVictim || !casterVictim)
                return;

            // Copy target's location,
            Position targetPos = target->GetPosition();

            // Switch places.
            target->NearTeleportTo(caster->GetPosition());
            caster->NearTeleportTo(targetPos);

            // Take a copy of target's ThreatList.
            auto targetThreatList = target->getThreatManager().getThreatList();

            // Reset target's ThreatList.
            for (auto& i : target->getThreatManager().getThreatList())
                i->setThreat(0);

            // Copy over caster's ThreatList to Target's, and reset caster's.
            for (auto& i : caster->getThreatManager().getThreatList())
            {
                target->AddThreat(i->getTarget(), i->getThreat());
                i->setThreat(0);
            }

            // Copy target's ThreatList to caster's.
            for (auto& i : targetThreatList)
                caster->AddThreat(i->getTarget(), i->getThreat());

            target->AI()->AttackStart(casterVictim);
            caster->AI()->AttackStart(targetVictim);
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

// 72585 - Soul Missile
class spell_icc_soul_missile : public SpellScriptLoader
{
    public:
        spell_icc_soul_missile() : SpellScriptLoader("spell_icc_soul_missile") { }

        class spell_icc_soul_missile_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_icc_soul_missile_SpellScript);

            void RelocateDest(SpellDestination& dest)
            {
                static Position const offset = { 0.0f, 0.0f, 200.0f, 0.0f };
                dest.RelocateOffset(offset);
            }

            void Register() override
            {
                OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_icc_soul_missile_SpellScript::RelocateDest, EFFECT_0, TARGET_DEST_CASTER);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_icc_soul_missile_SpellScript();
        }
};

class at_icc_saurfang_portal : public AreaTriggerScript
{
    public:
        at_icc_saurfang_portal() : AreaTriggerScript("at_icc_saurfang_portal") { }

        bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/) override
        {
            InstanceScript* instance = player->GetInstanceScript();
            if (!instance || instance->GetBossState(DATA_DEATHBRINGER_SAURFANG) != DONE)
                return true;

            player->TeleportTo(631, 4126.35f, 2769.23f, 350.963f, 0.0f);

            if (instance->GetData(DATA_COLDFLAME_JETS) == NOT_STARTED)
            {
                // Process relocation now, to preload the grid and initialize traps
                player->GetMap()->PlayerRelocation(player, 4126.35f, 2769.23f, 350.963f, 0.0f);

                instance->SetData(DATA_COLDFLAME_JETS, IN_PROGRESS);
                std::list<Creature*> traps;
                GetCreatureListWithEntryInGrid(traps, player, NPC_FROST_FREEZE_TRAP, 120.0f);
                traps.sort(Trinity::ObjectDistanceOrderPred(player));
                bool instant = false;
                for (std::list<Creature*>::iterator itr = traps.begin(); itr != traps.end(); ++itr)
                {
                    (*itr)->AI()->DoAction(instant ? 1000 : 11000);
                    instant = !instant;
                }
            }

            return true;
        }
};

class at_icc_shutdown_traps : public AreaTriggerScript
{
    public:
        at_icc_shutdown_traps() : AreaTriggerScript("at_icc_shutdown_traps") { }

        bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/) override
        {
            if (InstanceScript* instance = player->GetInstanceScript())
                instance->SetData(DATA_UPPERSPIRE_TELE_ACT, DONE);

            return true;
        }
};

class at_icc_start_blood_quickening : public AreaTriggerScript
{
    public:
        at_icc_start_blood_quickening() : AreaTriggerScript("at_icc_start_blood_quickening") { }

        bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/) override
        {
            if (InstanceScript* instance = player->GetInstanceScript())
                if (instance->GetData(DATA_BLOOD_QUICKENING_STATE) == NOT_STARTED)
                    instance->SetData(DATA_BLOOD_QUICKENING_STATE, IN_PROGRESS);
            return true;
        }
};

class at_icc_start_frostwing_gauntlet : public AreaTriggerScript
{
    public:
        at_icc_start_frostwing_gauntlet() : AreaTriggerScript("at_icc_start_frostwing_gauntlet") { }

        bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/) override
        {
            if (InstanceScript* instance = player->GetInstanceScript())
                if (Creature* crok = ObjectAccessor::GetCreature(*player, instance->GetGuidData(DATA_CROK_SCOURGEBANE)))
                    crok->AI()->DoAction(ACTION_START_GAUNTLET);
            return true;
        }
};

class npc_stinky_icc : public CreatureScript
{
    public:
        npc_stinky_icc() : CreatureScript("npc_stinky_icc") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_DECIMATE              = 6,
                EVENT_MORTAL_WOUND          = 7,

                SPELL_MORTAL_WOUND          = 71127,
                SPELL_DECIMATE              = 71123,
                SPELL_PLAGUE_STENCH         = 71805,
            };

            EventMap events;

            void Reset() override
            {
                events.Reset();
                events.ScheduleEvent(EVENT_DECIMATE, urand(20000, 25000));
                events.ScheduleEvent(EVENT_MORTAL_WOUND, urand(3000, 7000));
            }

            void EnterCombat(Unit* /*target*/) override
            {
                DoCast(me, SPELL_PLAGUE_STENCH);
            }

            void JustDied(Unit* /*killer*/) override
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* festergut = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_FESTERGUT)))
                        if (festergut->IsAlive() && festergut->IsAIEnabled())
                            festergut->AI()->DoAction(ACTION_PET_DIED);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_DECIMATE:
                            DoCastVictim(SPELL_DECIMATE);
                            events.ScheduleEvent(EVENT_DECIMATE, urand(20000, 25000));
                            break;
                        case EVENT_MORTAL_WOUND:
                            DoCastVictim(SPELL_MORTAL_WOUND);
                            events.ScheduleEvent(EVENT_MORTAL_WOUND, urand(10000, 12500));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_precious_icc : public CreatureScript
{
    public:
        npc_precious_icc() : CreatureScript("npc_precious_icc") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , summons(me)
            { }

            enum
            {
                EVENT_DECIMATE                  = 5,
                EVENT_MORTAL_WOUND              = 6,
                EVENT_SUMMON_ZOMBIES            = 7,

                SPELL_MORTAL_WOUND              = 71127,
                SPELL_DECIMATE                  = 71123,
                SPELL_AWAKEN_PLAGUED_ZOMBIES    = 71159,

                EMOTE_PRECIOUS_ZOMBIES          = 0,
            };

            EventMap events;
            SummonList summons;

            void Reset() override
            {
                events.Reset();
                summons.DespawnAll();
            }

            void JustSummoned(Creature* summon) override
            {
                summons.Summon(summon);

                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                    summon->AI()->AttackStart(target);
            }

            void SummonedCreatureDespawn(Creature* summon) override
            {
                summons.Despawn(summon);
            }

            void EnterCombat(Unit* who) override
            {
                events.ScheduleEvent(EVENT_DECIMATE, urand(20000, 25000));
                events.ScheduleEvent(EVENT_MORTAL_WOUND, urand(3000, 7000));
                events.ScheduleEvent(EVENT_SUMMON_ZOMBIES, urand(20000, 22000));
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
                summons.DespawnAll();

                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* rotface = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ROTFACE)))
                        if (rotface->IsAlive() && rotface->IsAIEnabled())
                            rotface->AI()->DoAction(ACTION_PET_DIED);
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
                        case EVENT_DECIMATE:
                            DoCastVictim(SPELL_DECIMATE);
                            events.ScheduleEvent(EVENT_DECIMATE, urand(20000, 25000));
                            break;
                        case EVENT_MORTAL_WOUND:
                            DoCastVictim(SPELL_MORTAL_WOUND);
                            events.ScheduleEvent(EVENT_MORTAL_WOUND, urand(10000, 12500));
                            break;
                        case EVENT_SUMMON_ZOMBIES:
                            {
                                Talk(EMOTE_PRECIOUS_ZOMBIES);

                                for (uint32 i = 0; i < 11; ++i)
                                    DoCast(me, SPELL_AWAKEN_PLAGUED_ZOMBIES, false);

                                events.ScheduleEvent(EVENT_SUMMON_ZOMBIES, urand(20000, 22000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

// Stinky and Precious spell, it's here because its used for both (Festergut and Rotface "pets")
class spell_stinky_precious_decimate : public SpellScriptLoader
{
    public:
        spell_stinky_precious_decimate() : SpellScriptLoader("spell_stinky_precious_decimate") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                if (GetHitUnit()->GetHealthPct() > float(GetEffectValue()))
                {
                    uint32 newHealth = GetHitUnit()->GetMaxHealth() * uint32(GetEffectValue()) / 100;
                    GetHitUnit()->SetHealth(newHealth);
                }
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

#define GOSSIP_SENDER_ICC_PORT 631

class go_icecrown_citadel_teleport : public GameObjectScript
{
    public:
        go_icecrown_citadel_teleport() : GameObjectScript("go_icecrown_citadel_teleport") { }

        bool OnGossipHello(Player* player, GameObject* go) override
        {
            if (InstanceScript* instance = go->GetInstanceScript())
            {
                if (instance->GetBossState(DATA_LORD_MARROWGAR) == DONE)
                {
                    if (go->GetEntry() != GO_SCOURGE_TRANSPORTER_LIGHTSHAMMER)
                        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Teleport to Light's Hammer.", GOSSIP_SENDER_ICC_PORT, LIGHT_S_HAMMER_TELEPORT);
                    if (go->GetEntry() != GO_SCOURGE_TRANSPORTER_ORATORY)
                        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Teleport to the Oratory of the Damned.", GOSSIP_SENDER_ICC_PORT, ORATORY_OF_THE_DAMNED_TELEPORT);
                }
                if (instance->GetBossState(DATA_LADY_DEATHWHISPER) == DONE && go->GetEntry() != GO_SCOURGE_TRANSPORTER_RAMPART)
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Teleport to the Rampart of Skulls.", GOSSIP_SENDER_ICC_PORT, RAMPART_OF_SKULLS_TELEPORT);
                if (instance->GetBossState(DATA_ICECROWN_GUNSHIP_BATTLE) == DONE && go->GetEntry() != GO_SCOURGE_TRANSPORTER_DEATHBRINGER)
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Teleport to the Deathbringer's Rise.", GOSSIP_SENDER_ICC_PORT, DEATHBRINGER_S_RISE_TELEPORT);
                if (instance->GetData(DATA_UPPERSPIRE_TELE_ACT) == DONE && go->GetEntry() != GO_SCOURGE_TRANSPORTER_UPPERSPIRE)
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Teleport to the Upper Spire.", GOSSIP_SENDER_ICC_PORT, UPPER_SPIRE_TELEPORT);
                /// @todo Gauntlet event before Sindragosa
                if (instance->GetBossState(DATA_VALITHRIA_DREAMWALKER) == DONE && go->GetEntry() != GO_SCOURGE_TRANSPORTER_SINDRAGOSA)
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Teleport to Sindragosa's Lair", GOSSIP_SENDER_ICC_PORT, SINDRAGOSA_S_LAIR_TELEPORT);
            }

            player->SEND_GOSSIP_MENU(player->GetGossipTextId(go), go->GetGUID());
            return true;
        }

        bool OnGossipSelect(Player* player, GameObject* /*go*/, uint32 sender, uint32 action) override
        {
            player->PlayerTalkClass->ClearMenus();
            player->CLOSE_GOSSIP_MENU();
            SpellInfo const* spell = sSpellMgr->GetSpellInfo(action);
            if (!spell)
                return false;

            if (player->IsInCombat())
            {
                Spell::SendCastResult(player, spell, 0, SPELL_FAILED_AFFECTING_COMBAT);
                return true;
            }

            if (sender == GOSSIP_SENDER_ICC_PORT)
                player->CastSpell(player, spell, true);

            return true;
        }
};

class at_frozen_throne_teleport : public AreaTriggerScript
{
    public:
        at_frozen_throne_teleport() : AreaTriggerScript("at_frozen_throne_teleport") { }

        bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/) override
        {
            if (player->IsInCombat())
            {
                if (SpellInfo const* spell = sSpellMgr->GetSpellInfo(FROZEN_THRONE_TELEPORT))
                    Spell::SendCastResult(player, spell, 0, SPELL_FAILED_AFFECTING_COMBAT);
                return true;
            }

            if (InstanceScript* instance = player->GetInstanceScript())
                if (instance->GetBossState(DATA_PROFESSOR_PUTRICIDE) == DONE &&
                    instance->GetBossState(DATA_BLOOD_QUEEN_LANA_THEL) == DONE &&
                    instance->GetBossState(DATA_SINDRAGOSA) == DONE &&
                    instance->GetBossState(DATA_THE_LICH_KING) != IN_PROGRESS)
                    player->CastSpell(player, FROZEN_THRONE_TELEPORT, true);

            return true;
        }
};

class npc_icecrown_citadel_king : public CreatureScript
{
    public:
        npc_icecrown_citadel_king() : CreatureScript("npc_icecrown_citadel_king") { }

    private:
        bool OnGossipHello(Player* player, Creature* creature) override
        {
            if (InstanceScript* instance = creature->GetInstanceScript())
            {
                if (!instance->GetData(DATA_KING_BUFF))
                {
                    player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
                    return true;
                }
            }

            return false;
        }

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
        {
            if (action == 10)
                if (InstanceScript* instance = creature->GetInstanceScript())
                    if (instance->GetData(DATA_KING_BUFF))
                        instance->SetData(DATA_KING_BUFF, 0);

            return false;
        }
};

class DelayEventLaugh : public BasicEvent
{
public:
    DelayEventLaugh(Creature* me) : m_me(me) { }

    bool Execute(uint64 /*currTime*/, uint32 /*diff*/)
    {
        m_me->HandleEmoteCommand(EMOTE_ONESHOT_LAUGH);
        return true;
    }

private:
    Creature* m_me;
};

class npc_icc_darkfallen : public CreatureScript
{
public:
    npc_icc_darkfallen() : CreatureScript("npc_icc_darkfallen") { }

private:
    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetIcecrownCitadelAI<creature_script_impl>(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            NPC_DARKFALLEN_ARCHMAGE         = 37664,
            NPC_DARKFALLEN_ADVISOR          = 37571,
            NPC_DARKFALLEN_BLOOD_KNIGHT     = 37595,
            NPC_DARKFALLEN_NOBLE            = 37663,
            NPC_DARKFALLEN_TACTICIAN        = 37666,

            GO_EMPOWERING_BLOOD_ORB         = 201741,

            ACTION_RANDOM_TALK              = -1,

            // ARCHMAGE
            SPELL_SIPHON_ESSENCE            = 70299,
            SPELL_EMPOWERED_BLOOD           = 70304,

            SPELL_FIREBALL                  = 70409,
            SPELL_BLAST_WAVE                = 70407,
            SPELL_POLYMORPH_SPIDER          = 70410,
            SPELL_POLYMORPH_SPIDER_ALLY     = 72106,
            SPELL_AMPLIFY_MAGIC             = 70408,

            EVENT_SIPHON_ESSENCE            = 1,
            EVENT_FIREBALL,
            EVENT_BLAST_WAVE,
            EVENT_POLYMORPH_SPIDER,
            EVENT_AMPLIFY_MAGIC,

            ACTION_POLYMORPH_ALLY           = -2,

            // ADVISOR
            SPELL_LICH_SLAP                 = 72057,
            SPELL_SHROUD_OF_SPELL_WARDING   = 72066,

            EVENT_LICH_SLAP                 = 6,
            EVENT_SHROUD,

            // BLOOD KNIGHT
            SPELL_BLOOD_MIRROR_PLAYER       = 70445,
            SPELL_BLOOD_MIRROR_AURA         = 70451,
            SPELL_UNHOLY_STRIKE             = 70437,

            EVENT_BLOOD_MIRROR              = 8,
            EVENT_UNHOLY_STRIKE,

            // NOBLE
            SPELL_SHADOW_BOLT               = 72960,
            SPELL_CHAINS_OF_SHADOW          = 70645,

            EVENT_SHADOW_BOLT               = 10,
            EVENT_CHAINS_OF_SHADOW,

            // TACTICIAN

            SPELL_BLOOD_SAP                 = 70432,
            // SPELL_UNHOLY_STRIKE

            EVENT_BLOOD_SAP                 = 12
            // EVENT_UNHOLY_STRIKE
        };

        void InitializeAI() override
        { 
            if (me->GetEntry() == NPC_DARKFALLEN_ARCHMAGE)
            {
                if (GameObject* orb = me->FindNearestGameObject(GO_EMPOWERING_BLOOD_ORB, 30.0f))
                    orb->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
            }

            if (!me->isDead()) 
                Reset();
        }

        void Reset() override
        {
            events.Reset();

            if (me->GetEntry() == NPC_DARKFALLEN_ARCHMAGE)
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_POLYMORPH_ALLY), me->m_Events.CalculateTime(urand(20000, 40000)), 0, DEFAULT_BASIC_EVENT_ID);

            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RANDOM_TALK), me->m_Events.CalculateTime(urand(15000, 20000)), 0, DEFAULT_BASIC_EVENT_ID);
        }

        void GetAllFriendlies(std::list<Creature*> & creatures)
        {
            Trinity::AllFriendlyCreaturesInGrid creature_check(me, true);
            Trinity::CreatureListSearcher<Trinity::AllFriendlyCreaturesInGrid> creature_searcher(me, creatures, creature_check);
            Trinity::VisitAllNearbyObjects(me, 30.f, creature_searcher);
        }

        void DoAction(int32 action) override
        {
            if (action == ACTION_POLYMORPH_ALLY)
            {
                std::list<Creature*> friends;
                GetAllFriendlies(friends);

                if (friends.empty())
                    return;

                friends.remove_if([](Creature* npc) -> bool
                {
                    if (npc->GetEntry() == NPC_DARKFALLEN_ARCHMAGE
                        || npc->GetEntry() == NPC_DARKFALLEN_ADVISOR
                        || npc->GetEntry() == NPC_DARKFALLEN_BLOOD_KNIGHT
                        || npc->GetEntry() == NPC_DARKFALLEN_NOBLE
                        || npc->GetEntry() == NPC_DARKFALLEN_TACTICIAN)
                            return false;

                    return false;
                });

                friends.remove(me);

                // MUST be checked before calling SelectRandomContainerElement!
                if (friends.empty())
                    return;

                if (Creature* spiderToBe = Trinity::Containers::SelectRandomContainerElement(friends))
                {
                    DoCast(spiderToBe, SPELL_POLYMORPH_SPIDER_ALLY);

                    for (auto& friendly : friends)
                        if (friendly != spiderToBe)
                            friendly->m_Events.AddEvent(new DelayEventLaugh(friendly), friendly->m_Events.CalculateTime(2000), 0, DEFAULT_BASIC_EVENT_ID);

                    me->m_Events.AddEvent(new DelayEventLaugh(me), me->m_Events.CalculateTime(2000), 0, DEFAULT_BASIC_EVENT_ID);
                }

                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_POLYMORPH_ALLY), me->m_Events.CalculateTime(30000), 0, DEFAULT_BASIC_EVENT_ID);
            }
            else if (action == ACTION_RANDOM_TALK)
            {
                me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RANDOM_TALK), me->m_Events.CalculateTime(urand(15000, 20000)), 0, DEFAULT_BASIC_EVENT_ID);
            }
        }

        void EnterCombat(Unit* who) override
        {
            me->CallForHelp(30.0f);
            me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);

            switch (me->GetEntry())
            {
                case NPC_DARKFALLEN_ARCHMAGE:
                    if (GameObject* orb = me->FindNearestGameObject(GO_EMPOWERING_BLOOD_ORB, 30.0f))
                    {
                        if (!orb->IsInvisibleDueToDespawn())
                        {
                            DoCast(SPELL_SIPHON_ESSENCE);
                            events.ScheduleEvent(EVENT_SIPHON_ESSENCE, 15100);
                        }
                    }
                    events.ScheduleEvent(EVENT_FIREBALL, 20000);
                    events.ScheduleEvent(EVENT_POLYMORPH_SPIDER, 25000);
                    events.ScheduleEvent(EVENT_AMPLIFY_MAGIC, 16000);
                    events.ScheduleEvent(EVENT_BLAST_WAVE, 30000);
                    break;
                case NPC_DARKFALLEN_ADVISOR:
                    events.ScheduleEvent(EVENT_LICH_SLAP, 10000);
                    events.ScheduleEvent(EVENT_SHROUD, 5000);
                    break;
                case NPC_DARKFALLEN_BLOOD_KNIGHT:
                    events.ScheduleEvent(EVENT_BLOOD_MIRROR, 5000);
                    events.ScheduleEvent(EVENT_UNHOLY_STRIKE, urand(3000, 9000));
                    break;
                case NPC_DARKFALLEN_NOBLE:
                    events.ScheduleEvent(EVENT_SHADOW_BOLT, 5000);
                    events.ScheduleEvent(EVENT_CHAINS_OF_SHADOW, urand(15000, 25000));
                    break;
                case NPC_DARKFALLEN_TACTICIAN:
                    events.ScheduleEvent(EVENT_BLOOD_SAP, 10000);
                    events.ScheduleEvent(EVENT_UNHOLY_STRIKE, urand(3000, 9000));
                    break;
            }
        }

        void ExecuteEvent(uint32 eventId)
        {
            switch (eventId)
            {
                // ARCHMAGE
                case EVENT_SIPHON_ESSENCE:
                    if (GameObject* orb = me->FindNearestGameObject(GO_EMPOWERING_BLOOD_ORB, 30.0f))
                    {
                        if (!orb->IsInvisibleDueToDespawn())
                        {
                            if (Creature* stalker = orb->FindNearestCreature(38463, 10.0f))
                                stalker->DespawnOrUnsummon();

                            orb->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_IN_USE);
                            orb->SetLootState(GO_ACTIVATED, me);
                            orb->SetGoState(GO_STATE_ACTIVE);

                            DoCast(SPELL_EMPOWERED_BLOOD);
                        }
                    }
                    break;
                case EVENT_FIREBALL:
                    DoCastVictim(SPELL_FIREBALL);
                    events.ScheduleEvent(EVENT_FIREBALL, urand(5000, 9000));
                    break;
                case EVENT_POLYMORPH_SPIDER:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 1, 30.0f, true), SPELL_POLYMORPH_SPIDER);
                    events.ScheduleEvent(EVENT_POLYMORPH_SPIDER, urand(10000, 20000));
                    break;
                case EVENT_AMPLIFY_MAGIC:
                    DoCastVictim(SPELL_AMPLIFY_MAGIC);
                    events.ScheduleEvent(EVENT_AMPLIFY_MAGIC, urand(20000, 40000));
                    break;
                case EVENT_BLAST_WAVE:
                    DoCast(SPELL_BLAST_WAVE);
                    events.ScheduleEvent(EVENT_BLAST_WAVE, urand(15000, 20000));
                    break;
                // ADVISOR
                case EVENT_LICH_SLAP:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 5.0f, true), SPELL_LICH_SLAP);
                    events.ScheduleEvent(EVENT_LICH_SLAP, 15000);
                    break;
                case EVENT_SHROUD:
                    DoCast(DoSelectLowestHpFriendly(40.0f), SPELL_SHROUD_OF_SPELL_WARDING);
                    events.ScheduleEvent(EVENT_SHROUD, 10000);
                    break;
                // BLOOD KNIGHT
                case EVENT_BLOOD_MIRROR:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                    {
                        DoCast(target, SPELL_BLOOD_MIRROR_AURA);
                        target->CastSpell(me, SPELL_BLOOD_MIRROR_PLAYER);
                    }
                    events.ScheduleEvent(EVENT_BLOOD_MIRROR, 30000);
                    break;
                case EVENT_UNHOLY_STRIKE:
                    DoCastVictim(SPELL_UNHOLY_STRIKE);
                    events.ScheduleEvent(EVENT_UNHOLY_STRIKE, urand(9000, 15000));
                    break;
                // NOBLE
                case EVENT_SHADOW_BOLT:
                    DoCastVictim(SPELL_SHADOW_BOLT);
                    events.ScheduleEvent(EVENT_SHADOW_BOLT, 8000);
                    break;
                case EVENT_CHAINS_OF_SHADOW:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 1, 30.0f, true), SPELL_CHAINS_OF_SHADOW);
                    events.ScheduleEvent(EVENT_CHAINS_OF_SHADOW, 25000);
                    break;
                // TACTICIAN
                case EVENT_BLOOD_SAP:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 15.0f, true), SPELL_BLOOD_SAP);
                    events.ScheduleEvent(EVENT_BLOOD_SAP, 15000);
                    break;
            }
        }

        void JustDied(Unit* /*who*/) override
        {
            if (me->GetEntry() == NPC_DARKFALLEN_ARCHMAGE)
            {
                if (GameObject* orb = me->FindNearestGameObject(GO_EMPOWERING_BLOOD_ORB, 30.0f))
                    orb->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
            }

            me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent(eventId);

            DoMeleeAttackIfReady();
        }

    private:
        EventMap events;
    };
};

class go_icc_empowering_blood_orb : public GameObjectScript
{
public:
    go_icc_empowering_blood_orb() : GameObjectScript("go_icc_empowering_blood_orb") { }

    bool OnGossipHello(Player* player, GameObject* go) override
    {
        if (Creature* stalker = go->FindNearestCreature(38463, 10.0f))
            stalker->DespawnOrUnsummon();

        go->SetGoState(GO_STATE_ACTIVE);
        return false;
    }
};

class at_sindragosas_ward : public AreaTriggerScript
{
public:
    at_sindragosas_ward() : AreaTriggerScript("at_sindragosas_ward") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/) override
    {
        if (player->IsGameMaster())
            return false;

        if (InstanceScript* instance = player->GetInstanceScript())
            instance->DoAction(ACTION_START_SINDRAGOSAS_WARD_EVENT);

        return true;
    }
};

class npc_flesh_eating_insect : public CreatureScript
{
public:
    npc_flesh_eating_insect() : CreatureScript("npc_flesh_eating_insect") { }

private:
    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetIcecrownCitadelAI<creature_script_impl>(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), biteTimer(3000), combatTimer(0) { }

        enum
        {
            SPELL_FLESH_EATING_BITE     = 72967
        };

        void EnterCombat(Unit* who) override
        {
            biteTimer = 3000;
        }

        void InitializeAI() override
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);

            if (me->IsSummon())
                combatTimer = 5000;
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
            {
                if (combatTimer)
                {
                    if (combatTimer <= diff)
                    {
                        combatTimer = 0;
                        DoZoneInCombat();
                    }
                    else
                        combatTimer -= diff;
                }

                return;
            }

            if (biteTimer <= diff)
            {
                DoCastVictim(SPELL_FLESH_EATING_BITE);
                biteTimer = urand(5000, 9000);
            }
            else
                biteTimer -= diff;

            DoMeleeAttackIfReady();
        }

    private:
        uint32 combatTimer;
        uint32 biteTimer;
    };
};

class spell_shattered_bones : public SpellScriptLoader
{
public:
    spell_shattered_bones() : SpellScriptLoader("spell_shattered_bones") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleDummy(SpellEffIndex effIndex)
        {
            uint8 k = urand(4, 5);

            for (uint8 i = 0; i < k; i++)
                GetCaster()->CastSpell((Unit*)0, 70963, true);
        }

        void Register() override
        {
            OnEffectHit += SpellEffectFn(spell_script_impl::HandleDummy, EFFECT_1, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

class go_inconspicuous_lever : public GameObjectScript
{
public:
    go_inconspicuous_lever() : GameObjectScript("go_inconspicuous_lever") { }

    bool OnGossipHello(Player* player, GameObject* go) override
    {
        if (InstanceScript* instance = player->GetInstanceScript())
        {
            instance->SetData(DATA_COLDFLAME_JETS, DONE);

            std::list<Creature*> traps;
            GetCreatureListWithEntryInGrid(traps, player, NPC_FROST_FREEZE_TRAP, 120.0f);
            for (auto& creature : traps)
                creature->DespawnOrUnsummon();
        }

        return false;
    }
};

class spell_glacial_strike : public SpellScriptLoader
{
public:
    spell_glacial_strike() : SpellScriptLoader("spell_glacial_strike") { }

    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl);

        void HandleEffectCalcPeriodic(AuraEffect const * /*aurEff*/, bool& /*isPeriodic*/, int32& amplitude)
        {
            amplitude = 300;
        }

        void HandleEffectPeriodic(AuraEffect const* aurEff)
        {
            if (aurEff && (aurEff->GetTickNumber() % 10))
                PreventDefaultAction();

            if (Unit* target = GetTarget())
            {
                if (target->GetHealthPct() == 100)
                {
                    PreventDefaultAction();
                    target->RemoveAura(GetAura());
                }
            }
        }

    public:
        void Register() override
        {
            DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(aura_script_impl::HandleEffectCalcPeriodic, EFFECT_2, SPELL_AURA_PERIODIC_DAMAGE_PERCENT);
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleEffectPeriodic, EFFECT_2, SPELL_AURA_PERIODIC_DAMAGE_PERCENT);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_script_impl();
    }
};


enum RampartOfSkulls
{
    TARGET_SELF                     = 1,
    TARGET_VICTIM                   = 2,
    TARGET_FRIEND                   = 3,
    TARGET_RANDOM                   = 4,
    TARGET_SITUATIONAL              = 5,

    MAX_SPELLS                      = 5,

    SPELL_SUMMON_BATTLE_STANDARD_A  = 69810,
    SPELL_SUMMON_BATTLE_STANDARD_H  = 69811,

    // Kor'kron Vanquisher
    // Skybreaker Vindicator
    SPELL_AVENGERS_SHIELD           = 69927,
    SPELL_CONSECRATION              = 69930,
    SPELL_HOLY_WRATH                = 69934,

    // Kor'kron Invoker
    // Skybreaker Sorcerer
    SPELL_FROSTFIRE_BOLT            = 69869,
    SPELL_BLINK                     = 69904,

    // Kor'kron Primalist
    // Skybreaker Hierophant
    SPELL_REJUVENATION              = 69898,
    SPELL_REGROWTH                  = 69882,
    SPELL_HEALING_TOUCH             = 69899,
    SPELL_WRATH                     = 69968,

    // Kor'kron Defender
    // Skybreaker Protector
    SPELL_THUNDERCLAP               = 69965,
    SPELL_DEVASTATE                 = 69902,
    SPELL_SHIELD_SLAM               = 69903,
    SPELL_SPELL_REFLECT             = 69901,
    SPELL_DEF_SUNDER_ARMOR          = 57807,

    // Kor'kron Stalker
    // Skybreaker Assassin
    SPELL_FAN_OF_KNIVES             = 69921,
    SPELL_SINISTER_STRIKE           = 69920,

    // Kor'kron Necrolyte
    // Skybreaker Summoner
    SPELL_CURSE_OF_DOOM             = 69969,
    SPELL_INCINERATE                = 69973,
    SPELL_SHADOW_BOLT               = 69972,

    // Kor'kron Oracle
    // Skybreaker Luminary
    SPELL_EARTH_SHIELD              = 69926,
    SPELL_HEALING_WAVE              = 69958,
    SPELL_CHAIN_HEAL                = 69923,
    SPELL_LIGHTNING_BOLT            = 69970,

    // Kor'kron Templar
    // Skybreaker Vicar
    SPELL_GREATER_HEAL              = 69963,
    SPELL_PAIN_SUPPRESSION          = 69910,
    SPELL_TEMPLAR_SMITE             = 69967,

    // Kor'kron Sniper
    // Skybreaker Marksman
    SPELL_ARCANE_SHOT               = 69989,
    SPELL_EXPLOSIVE_SHOT            = 69975,
    SPELL_SHOOT                     = 69974,

    // Kor'kron Reaver
    // Skybreaker Dreadblade
    SPELL_BLOOD_PLAGUE              = 69911,
    SPELL_FROST_FEVER               = 69917,
    SPELL_ICY_TOUCH                 = 69916,
    SPELL_PLAGUE_STRIKE             = 69912,

    ACTION_PLANT_BATTLE_STANDARD_1  = -1,
    ACTION_PLANT_BATTLE_STANDARD_2  = -2,
    ACTION_PLANT_BATTLE_STANDARD_3  = -3,

    ACTION_LOOK_FOR_TARGETS         = -10
};

struct RampartOfSkullsBattleSpellData
{
    uint32 SpellId;
    uint32 InitialMin;
    uint32 InitialMax;
    uint32 RepeatMin;
    uint32 RepeatMax;
    uint8 TargetType;
};

struct RampartOfSkullsNPCSpells
{
    RampartOfSkullsBattleSpellData Spell[MAX_SPELLS];
};

struct RampartOfSkullsNPCSpellData
{
    Classes _class;
    RampartOfSkullsNPCSpells Spells;
} RampartOfSkullsData[10] =
{
    {
        CLASS_PALADIN, { { 
            { SPELL_AVENGERS_SHIELD,    12000,  12000,  16000,  20000,  TARGET_VICTIM },
            { SPELL_CONSECRATION,       6000,   6000,   16000,  18000,  TARGET_SELF },
            { SPELL_HOLY_WRATH,         4000,   4000,   16000,  20000,  TARGET_SELF },
            { 0,                        0,      0,      0,      0,      TARGET_NONE },
            { 0,                        0,      0,      0,      0,      TARGET_NONE } } }
    },
    {
        CLASS_MAGE, { { 
            { SPELL_FROSTFIRE_BOLT,     0,      0,      3000,   4000,   TARGET_VICTIM },
            { SPELL_BLINK,              0,      0,      30000,  30000,  TARGET_SITUATIONAL },
            { 0,                        0,      0,      0,      0,      TARGET_NONE },
            { 0,                        0,      0,      0,      0,      TARGET_NONE },
            { 0,                        0,      0,      0,      0,      TARGET_NONE } } }
    },
    {
        CLASS_DRUID, { { 
            { SPELL_REJUVENATION,       0,      0,      3000,   5000,   TARGET_FRIEND },
            { SPELL_REGROWTH,           7000,   7000,   18000,  24000,  TARGET_FRIEND },
            { SPELL_HEALING_TOUCH,      25000,  25000,  10000,  15000,  TARGET_FRIEND },
            { SPELL_WRATH,              0,      500,    3000,   5000,   TARGET_FRIEND },
            { 0,                        0,      0,      0,      0,      TARGET_NONE } } }
    },
    {
        CLASS_WARRIOR, { { 
            { SPELL_THUNDERCLAP,        4000,   4000,   8000,   10000,  TARGET_SELF },
            { SPELL_DEVASTATE,          7000,   7000,   21000,  23000,  TARGET_VICTIM },
            { SPELL_SHIELD_SLAM,        16000,  16000,  30000,  30000,  TARGET_VICTIM },
            { SPELL_SPELL_REFLECT,      5000,   5000,   17000,  26000,  TARGET_SELF },
            { SPELL_DEF_SUNDER_ARMOR,   7000,   7000,   44000,  45000,  TARGET_VICTIM } } }
    },
    {
        CLASS_ROGUE, { { 
            { SPELL_FAN_OF_KNIVES,      10000,  10000,  20000,  30000,  TARGET_SELF },
            { SPELL_SINISTER_STRIKE,    0,      0,      4000,   5000,   TARGET_VICTIM },
            { 0,                        0,      0,      0,      0,      TARGET_NONE },
            { 0,                        0,      0,      0,      0,      TARGET_NONE },
            { 0,                        0,      0,      0,      0,      TARGET_NONE } } }
    },
    {
        CLASS_WARLOCK, { { 
            { SPELL_CURSE_OF_DOOM,      3000,   3000,   2000,   6000,   TARGET_RANDOM },
            { SPELL_SHADOW_BOLT,        3000,   3000,   6000,   10000,  TARGET_VICTIM },
            { SPELL_INCINERATE,         10000,  10000,  10000,  15000,  TARGET_VICTIM },
            { 0,                        0,      0,      0,      0,      TARGET_NONE },
            { 0,                        0,      0,      0,      0,      TARGET_NONE } } }
    },
    {
        CLASS_SHAMAN, { { 
            { SPELL_EARTH_SHIELD,       1000,   1500,   20000,  25000,  TARGET_FRIEND },
            { SPELL_HEALING_WAVE,       3000,   3000,   6000,   7000,   TARGET_FRIEND },
            { SPELL_CHAIN_HEAL,         4000,   6000,   6000,   7000,   TARGET_FRIEND },
            { SPELL_LIGHTNING_BOLT,     7000,   8000,   7000,   8000,   TARGET_VICTIM },
            { 0,                        0,      0,      0,      0,      TARGET_NONE } } }
    },
    {
        CLASS_PRIEST, { {
            { SPELL_GREATER_HEAL,       7000,   7000,   5000,   10000,  TARGET_FRIEND },
            { SPELL_TEMPLAR_SMITE,      0,      0,      7000,   8000,   TARGET_VICTIM },
            { SPELL_PAIN_SUPPRESSION,   25000,  30000,  25000,  30000,  TARGET_FRIEND },
            { 0,                        0,      0,      0,      0,      TARGET_NONE },
            { 0,                        0,      0,      0,      0,      TARGET_NONE } } }
    },
    {
        CLASS_HUNTER,{ {
            { SPELL_ARCANE_SHOT,        3000,   3000,   10000,  14000,  TARGET_VICTIM },
            { SPELL_EXPLOSIVE_SHOT,     6000,   6000,   7000,   14000,  TARGET_VICTIM },
            { SPELL_SHOOT,              0,      0,      3000,   4000,   TARGET_VICTIM },
            { 0,                        0,      0,      0,      0,      TARGET_NONE },
            { 0,                        0,      0,      0,      0,      TARGET_NONE } } }
    },
    {
        CLASS_DEATH_KNIGHT,{ {
            { SPELL_BLOOD_PLAGUE,       3000,   3000,   6000,   6000,   TARGET_VICTIM },
            { SPELL_FROST_FEVER,        0,      0,      5000,   6000,   TARGET_VICTIM },
            { SPELL_ICY_TOUCH,          0,      500,    5000,   6000,   TARGET_VICTIM },
            { SPELL_PLAGUE_STRIKE,      4000,   5000,   6000,   6000,   TARGET_VICTIM },
            { 0,                        0,      0,      0,      0,      TARGET_NONE } } }
    }
};

Position const BattleStandardPosition[2] =
{
    { -556.9909f, 2183.3959f, 199.9104f, 0.0f },
    { -556.2806f, 2238.9465f, 199.9695f, 0.0f }
};

class npc_rampart_of_skulls_trash : public CreatureScript
{
public:
    npc_rampart_of_skulls_trash() : CreatureScript("npc_rampart_of_skulls_trash") { }

private:
    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetIcecrownCitadelAI<creature_script_impl>(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), blinkCD(false), m_class(CLASS_NONE), caster(false), role(0) { }

        void InitializeAI() override
        {
            switch (me->GetEntry())
            {
                case NPC_KORKRON_VANQUISHER:
                case NPC_SKYBREAKER_VINDICATOR:
                    m_class = CLASS_PALADIN;
                    break;
                case NPC_KORKRON_INVOKER:
                case NPC_SKYBREAKER_SORCERER_:
                    m_class = CLASS_MAGE;
                    caster = true;
                    break;
                case NPC_KORKRON_PRIMALIST:
                case NPC_SKYBREAKER_HIEROPHANT:
                    m_class = CLASS_DRUID;
                    caster = true;
                    break;
                case NPC_KORKRON_DEFENDER:
                case NPC_SKYBREAKER_PROTECTOR:
                    m_class = CLASS_WARRIOR;
                    break;
                case NPC_KORKRON_STALKER:
                case NPC_SKYBREAKER_ASSASSIN:
                    m_class = CLASS_ROGUE;
                    break;
                case NPC_KORKRON_NECROLYTE:
                case NPC_SKYBREAKER_SUMMONER:
                    m_class = CLASS_WARLOCK;
                    caster = true;
                    break;
                case NPC_KORKRON_ORACLE:
                case NPC_SKYBREAKER_LUMINARY:
                    m_class = CLASS_SHAMAN;
                    caster = true;
                    break;
                case NPC_KORKRON_TEMPLAR:
                case NPC_SKYBREAKER_VICAR:
                    caster = true;
                    m_class = CLASS_PRIEST;
                    break;
                case NPC_KORKRON_SNIPER:
                case NPC_SKYBREAKER_MARKSMAN:
                    caster = true;
                    m_class = CLASS_HUNTER;
                    break;
                case NPC_KORKRON_REAVER:
                case NPC_SKYBREAKER_DREADBLADE:
                    m_class = CLASS_DEATH_KNIGHT;
                    break;
            }

            for (uint8 i = 0; i < 10; i++)
                if (m_class == RampartOfSkullsData[i]._class)
                    spells = RampartOfSkullsData[i].Spells;

            if (caster)
                SetCombatMovement(false);

            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_LOOK_FOR_TARGETS), me->m_Events.CalculateTime(1000));
        }

        void EnterCombat(Unit* who) override
        {
            me->CallForHelp(40.0f);

            for (uint8 i = 0; i < MAX_SPELLS; i++)
            {
                if (spells.Spell[i].SpellId == 0)
                    break;

                events.ScheduleEvent(i + 1, urand(spells.Spell[i].InitialMin, spells.Spell[i].InitialMax));
            }
        }

        void ExecuteEvent(uint32 eventId)
        {
            uint8 index = eventId - 1;
            Unit* target = nullptr;

            switch (spells.Spell[index].TargetType)
            {
                case TARGET_SELF:
                    target = me;
                    break;
                case TARGET_VICTIM:
                    target = me->GetVictim();
                    break;
                case TARGET_FRIEND:
                    target = DoSelectLowestHpFriendly(40.0f, 1000);
                    break;
                case TARGET_RANDOM:
                    SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true);
                    break;
                case TARGET_SITUATIONAL:
                    blinkCD = false;
                    break;
            }

            if (target)
                DoCast(target, spells.Spell[index].SpellId);

            events.ScheduleEvent(eventId, urand(spells.Spell[index].RepeatMin, spells.Spell[index].RepeatMax));
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (caster)
            {
                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (m_class == CLASS_MAGE && !blinkCD && SelectTarget(SELECT_TARGET_NEAREST, 0, 5.0f, true))
                {
                    DoCast(SPELL_BLINK);
                    blinkCD = true;
                }

                if ((me->getPowerType() == POWER_MANA && me->GetPower(POWER_MANA) < (me->GetMaxPower(POWER_MANA) / 10))
                    || !me->IsWithinDist(me->GetVictim(), 30.0f)
                    || me->HasAuraType(SPELL_AURA_MOD_SILENCE))
                    SetCombatMovement(true);
                else
                    SetCombatMovement(false);
            }

            if (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent(eventId);

            DoMeleeAttackIfReady();
        }

        void SetData(uint32 type, uint32 data) override
        {
            role = data;
        }

        void JustReachedHome() override
        {
            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H);

            switch (role)
            {
                case 1: // First group leader
                    me->m_Events.AddEvent(new DelayEventTalkTo(me, 0, ObjectGuid::Empty, false), me->m_Events.CalculateTime(2000));
                    break;
                case 2: // Second group leader
                    me->m_Events.AddEvent(new DelayEventTalkTo(me, 0, ObjectGuid::Empty, false), me->m_Events.CalculateTime(2000));
                    me->m_Events.AddEvent(new DelayEventTalkTo(me, 1, ObjectGuid::Empty, false), me->m_Events.CalculateTime(7000));
                    me->m_Events.AddEvent(new DelayEventTalkTo(me, 2, ObjectGuid::Empty, false), me->m_Events.CalculateTime(11000));
                    break;
                case 3: // Mage that plants the battle standard
                    if (!me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC))
                    {
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PLANT_BATTLE_STANDARD_1), me->m_Events.CalculateTime(6000));
                    }
                    break;
            }
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_LOOK_FOR_TARGETS:
                    if (!me->IsInCombat())
                    {
                        if (Unit* target = me->SelectNearestTarget(60.0f))
                            AttackStart(target);
                    }

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_LOOK_FOR_TARGETS), me->m_Events.CalculateTime(2000));
                    break;
                case ACTION_PLANT_BATTLE_STANDARD_1:
                    me->GetMotionMaster()->MoveSplinePoint(BattleStandardPosition[me->GetEntry() == NPC_KORKRON_INVOKER ? 0 : 1], 0.0f, false);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PLANT_BATTLE_STANDARD_2), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000));
                    break;
                case ACTION_PLANT_BATTLE_STANDARD_2:
                    DoCast(me->GetEntry() == NPC_KORKRON_INVOKER ? SPELL_SUMMON_BATTLE_STANDARD_H : SPELL_SUMMON_BATTLE_STANDARD_A);
                    Talk(0);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PLANT_BATTLE_STANDARD_3), me->m_Events.CalculateTime(1000));
                    break;
                case ACTION_PLANT_BATTLE_STANDARD_3:
                    me->GetMotionMaster()->MoveTargetedHome();
                    break;
            }
        }

        void DamageDealt(Unit* victim, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto*/ = NULL, uint32* logDamage = nullptr) override
        {
            if (victim->GetTypeId() == TYPEID_UNIT)
                damage /= 2;
        }

    private:
        EventMap events;
        RampartOfSkullsNPCSpells spells;
        Classes m_class;
        bool blinkCD;
        bool caster;
        bool defender;
        uint8 role;
    };
};

class at_gunship_frostwyrm : public AreaTriggerScript
{
public:
    at_gunship_frostwyrm() : AreaTriggerScript("at_gunship_frostwyrm") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* areaTrigger) override
    {
        if (player->IsGameMaster())
            return false;

        if (InstanceScript* instance = player->GetInstanceScript())
        {
            switch (areaTrigger->id)
            {
                case 5628:
                case 5629:
                    if (instance->GetOwnerTeam() == HORDE)
                        return true;
                    break;
                case 5630:
                case 5631:
                    if (instance->GetOwnerTeam() == ALLIANCE)
                        return true;
                    break;
            }

            instance->DoAction(ACTION_SPAWN_GUNSHIP_FROSTWYRM);
        }

        return true;
    }
};

class at_putricides_door : public AreaTriggerScript
{
public:
    at_putricides_door() : AreaTriggerScript("at_putricides_door") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/) override
    {
        if (player->IsGameMaster() || player->isDead())
            return false;

        if (InstanceScript* instance = player->GetInstanceScript())
            instance->DoAction(ACTION_START_INSECTS_EVENT);

        return true;
    }
};

void AddSC_icecrown_citadel()
{
    new npc_highlord_tirion_fordring_lh();
    new npc_rotting_frost_giant();
    new npc_frost_freeze_trap();
    new npc_alchemist_adrianna();
    new boss_sister_svalna();
    new npc_crok_scourgebane();
    new npc_captain_arnath();
    new npc_captain_brandon();
    new npc_captain_grondel();
    new npc_captain_rupert();
    new npc_frostwing_vrykul();
    new npc_impaling_spear();
    new npc_arthas_teleport_visual();
    new npc_stinky_icc();
    new npc_precious_icc();
    new npc_icecrown_citadel_king();
    new npc_icc_darkfallen();
    new npc_flesh_eating_insect();
    new npc_rampart_of_skulls_trash();

    new go_icecrown_citadel_teleport();
    new go_icc_empowering_blood_orb();
    new go_inconspicuous_lever();

    new spell_icc_stoneform();
    new spell_icc_sprit_alarm();
    new spell_frost_giant_death_plague();
    new spell_icc_harvest_blight_specimen();
    new spell_trigger_spell_from_caster("spell_svalna_caress_of_death", SPELL_IMPALING_SPEAR_KILL);
    new spell_svalna_revive_champion();
    new spell_svalna_remove_spear();
    new spell_icc_soul_missile();
    new spell_stinky_precious_decimate();
    new spell_icc_frozen_orb();
    new spell_icc_twisted_winds();
    new spell_shattered_bones();
    new spell_glacial_strike();

    new at_icc_saurfang_portal();
    new at_icc_shutdown_traps();
    new at_icc_start_blood_quickening();
    new at_icc_start_frostwing_gauntlet();
    new at_frozen_throne_teleport();
    new at_sindragosas_ward();
    new at_gunship_frostwyrm();
    new at_putricides_door();
}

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

#ifndef DEF_NAXXRAMAS_H
#define DEF_NAXXRAMAS_H

#define NaxxramasScriptName "instance_naxxramas"

#define DataHeader "NAX"

uint32 const EncounterCount     = 15;

enum Encounter
{
    BOSS_ANUBREKHAN,
    BOSS_FAERLINA,
    BOSS_MAEXXNA,
    BOSS_NOTH,
    BOSS_HEIGAN,
    BOSS_LOATHEB,
    BOSS_PATCHWERK,
    BOSS_GROBBULUS,
    BOSS_GLUTH,
    BOSS_THADDIUS,
    BOSS_RAZUVIOUS,
    BOSS_GOTHIK,
    BOSS_HORSEMEN,
    BOSS_SAPPHIRON,
    BOSS_KELTHUZAD,
};

enum Action
{
    ACTION_START_ENCOUNTER = -1,
};

enum Data
{
    DATA_GOTHIK_GATE,

    DATA_HORSEMEN,
    DATA_ABOMINATION_KILLED,

    DATA_NAXX_PORTAL_ARACHNID,
    DATA_NAXX_PORTAL_CONSTRUCT,
    DATA_NAXX_PORTAL_PLAGUE,
    DATA_NAXX_PORTAL_MILITARY
};

enum Data64
{
    DATA_ANUB,
    DATA_FAERLINA,
    DATA_THANE,
    DATA_LADY,
    DATA_BARON,
    DATA_SIR,
    DATA_THADDIUS,
    DATA_HEIGAN,
    DATA_FEUGEN,
    DATA_STALAGG,
    DATA_KELTHUZAD,
    DATA_KELTHUZAD_PORTAL01,
    DATA_KELTHUZAD_PORTAL02,
    DATA_KELTHUZAD_PORTAL03,
    DATA_KELTHUZAD_PORTAL04,
    DATA_KELTHUZAD_TRIGGER,
    DATA_LICH_KING
};

enum CreaturesIds
{
    NPC_ANUBREKHAN              = 15956,
    NPC_FAERLINA                = 15953,
    NPC_THANE                   = 16064,
    NPC_LADY                    = 16065,
    NPC_BARON                   = 30549,
    NPC_SIR                     = 16063,
    NPC_THADDIUS                = 15928,
    NPC_HEIGAN                  = 15936,
    NPC_FEUGEN                  = 15930,
    NPC_STALAGG                 = 15929,
    NPC_SAPPHIRON               = 15989,
    NPC_KEL_THUZAD              = 15990,
    NPC_CRYPT_GUARD             = 16573,
    NPC_NAXXRAMAS_FOLLOWER      = 16505,
    NPC_FOLLOWER_WORSHIPPER     = 16506,
    NPC_DK_UNDERSTUDY           = 16803,
    NPC_BIGGLESWORTH            = 16998,
    NPC_LICH_KING               = 16980,
    NPC_OLD_WORLD_TRIGGER       = 15384,
    NPC_PATCHWERK               = 16028,
    NPC_GROBBULUS               = 15931,
    NPC_LOATHEB                 = 16011,
    NPC_ZOMBIE_CHOW             = 16360,
    NPC_PLAGUED_WARRIOR         = 16984,
    NPC_PLAGUED_CHAMPION        = 16983,
    NPC_PLAGUED_GUARDIAN        = 16981,
    NPC_WEB_WRAP                = 16486,
    NPC_SPIDERLING              = 17055,
    NPC_GLUTH                   = 15932,
    NPC_ROTTING_MAGGOT          = 16057,
    NPC_DISEASED_MAGGOT         = 16056,
    NPC_WASTE                   = 16427,    // Soldiers of the Frozen Wastes
    NPC_ABOMINATION             = 16428,    // Unstoppable Abominations
    NPC_WEAVER                  = 16429,    // Soul Weavers
    NPC_ICECROWN                = 16441,    // Guardians of Icecrown
    NPC_GOTHIK                  = 16060,
    NPC_MAEXXNA                 = 15952,
    NPC_NOTH                    = 15954,
    NPC_RAZUVIOUS               = 16061,
};

enum GameObjectsIds
{
    GO_HORSEMEN_CHEST_HERO      = 193426,
    GO_HORSEMEN_CHEST           = 181366,
    GO_GOTHIK_GATE              = 181170,
    GO_KELTHUZAD_PORTAL01       = 181402,
    GO_KELTHUZAD_PORTAL02       = 181403,
    GO_KELTHUZAD_PORTAL03       = 181404,
    GO_KELTHUZAD_PORTAL04       = 181405,
    GO_KELTHUZAD_TRIGGER        = 181444,
    GO_ROOM_ANUBREKHAN          = 181126,
    GO_PASSAGE_ANUBREKHAN       = 181195,
    GO_PASSAGE_FAERLINA         = 194022,
    GO_ROOM_MAEXXNA             = 181209,
    GO_ROOM_NOTH                = 181200,
    GO_PASSAGE_NOTH             = 181201,
    GO_ROOM_HEIGAN              = 181202,
    GO_PASSAGE_HEIGAN           = 181203,
    GO_ROOM_LOATHEB             = 181241,
    GO_ROOM_GROBBULUS           = 181123,
    GO_PASSAGE_GLUTH            = 181120,
    GO_ROOM_THADDIUS            = 181121,
    GO_ROOM_GOTHIK              = 181124,
    GO_PASSAGE_GOTHIK           = 181125,
    GO_ROOM_HORSEMEN            = 181119,
    GO_PASSAGE_SAPPHIRON        = 181225,
    GO_ROOM_KELTHUZAD           = 181228,
    GO_ARAC_EYE_RAMP            = 181212,
    GO_PLAG_EYE_RAMP            = 181211,
    GO_MILI_EYE_RAMP            = 181210,
    GO_CONS_EYE_RAMP            = 181213,
    GO_ARAC_EYE_RAMP_BOSS       = 181233,
    GO_PLAG_EYE_RAMP_BOSS       = 181231,
    GO_MILI_EYE_RAMP_BOSS       = 181230,
    GO_CONS_EYE_RAMP_BOSS       = 181232,
    GO_CONS_NOX_TESLA_FEUGEN    = 181477,
    GO_CONS_NOX_TESLA_STALAGG   = 181478,
    GO_BIRTH                    = 181356,

    // Teleporting pads spawned by the end of every quarter.
    GO_NAXX_PORTAL_ARACHNID     = 181575,
    GO_NAXX_PORTAL_CONSTRUCT    = 181576,
    GO_NAXX_PORTAL_PLAGUE       = 181577,
    GO_NAXX_PORTAL_MILITARY     = 181578
};

enum InstanceEvents
{
    // Dialogue that happens after Gothik's death.
    EVENT_DIALOGUE_GOTHIK_KORTHAZZ = 1,
    EVENT_DIALOGUE_GOTHIK_ZELIEK,
    EVENT_DIALOGUE_GOTHIK_BLAUMEUX,
    EVENT_DIALOGUE_GOTHIK_RIVENDARE,
    EVENT_DIALOGUE_GOTHIK_BLAUMEUX2,
    EVENT_DIALOGUE_GOTHIK_ZELIEK2,
    EVENT_DIALOGUE_GOTHIK_KORTHAZZ2,
    EVENT_DIALOGUE_GOTHIK_RIVENDARE2,

    // Dialogue that happens after each wing.
    EVENT_KELTHUZAD_WING_TAUNT,

    // Dialogue that happens after Sapphiron's death.
    EVENT_DIALOGUE_SAPPHIRON_KELTHUZAD,
    EVENT_DIALOGUE_SAPPHIRON_LICHKING,
    EVENT_DIALOGUE_SAPPHIRON_KELTHUZAD2,
    EVENT_DIALOGUE_SAPPHIRON_LICHKING2,
    EVENT_DIALOGUE_SAPPHIRON_KELTHUZAD3,
    EVENT_DIALOGUE_SAPPHIRON_KELTHUZAD4
};

enum InstanceTexts
{
    // The Four Horsemen
    SAY_DIALOGUE_GOTHIK_HORSEMAN      = 5,
    SAY_DIALOGUE_GOTHIK_HORSEMAN2     = 6,

    // Kel'Thuzad
    SAY_DIALOGUE_SAPPHIRON_KELTHUZAD  = 0,
    SAY_DIALOGUE_SAPPHIRON_KELTHUZAD2 = 2,
    SAY_DIALOGUE_SAPPHIRON_KELTHUZAD3 = 4,
    SAY_DIALOGUE_SAPPHIRON_KELTHUZAD4 = 20,

    SAY_KELTHUZAD_CAT_DIED            = 5,
    SAY_KELTHUZAD_FIRST_WING_TAUNT    = 16,

    // Lich King
    SAY_DIALOGUE_SAPPHIRON_LICH_KING  = 1,
    SAY_DIALOGUE_SAPPHIRON_LICH_KING2 = 2
};

template<class AI, class T, typename... Arguments>
AI* GetNaxxramasAI(T* obj, Arguments&... args)
{
    if (InstanceMap* instance = obj->GetMap()->ToInstanceMap())
        if (instance->GetInstanceScript())
            if (instance->GetScriptId() == sObjectMgr->GetScriptId(NaxxramasScriptName))
                return new AI(obj, args...);
    return NULL;
}

#endif

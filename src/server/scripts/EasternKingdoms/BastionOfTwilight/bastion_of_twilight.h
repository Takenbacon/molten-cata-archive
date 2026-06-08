#ifndef DEF_BASTION_TWILIGHT_H
#define DEF_BASTION_TWILIGHT_H

enum sharedSpells
{
    SPELL_BERSERK           = 26662
};

enum eData
{
    DATA_HALFUS,
    DATA_VALIONA,
    DATA_ASCENDANT_COUNCIL,
    DATA_CHOGALL,
    DATA_SINESTRA,
    TOTAL_ENCOUNTERS
};

enum eMisc
{
    // Valiona
    DATA_RESET              = 0,
    DATA_ACCUMULATE,
    // Ascendant Council
    DATA_AC_PHASE_2         = 0,
    DATA_AC_PHASE_2_PASSIVE,
    DATA_AC_PHASE_3,

    DATA_DOUBLE_DRAGON      = 0,
    DATA_FELUDIUS           = 0,
    DATA_IGNACIOUS,
    DATA_ARION,
    DATA_TERRASTRA,
    MAX_ASCENDANTS,
    DATA_AC_CONTROLLER,
    DATA_ELEMENTARY,
    DATA_SUMMON_SINESTRA
};

enum eCreatures
{
    NPC_VALIONA             = 45992,
    NPC_THERALION           = 45993,
    NPC_FELUDIUS            = 43687,
    NPC_IGNACIOUS           = 43686,
    NPC_ARION               = 43688,
    NPC_TERRASTRA           = 43689,
    NPC_AC_CONTROLLER       = 43691,
    NPC_MONSTROSITY         = 43735,
    NPC_CHOGALL             = 43324,
    NPC_SINESTRA            = 45213
};

enum eGameObjects
{
    GO_HALFUS_ENTRANCE      = 205222,
    GO_HALFUS_EXIT          = 205223,
    GO_COUNCIL_ENTRANCE     = 205226,
    GO_COUNCIL_EXIT         = 205227,
    GO_VALIONA_ENTRANCE     = 205224,
    GO_VALIONA_EXIT         = 205225,
    GO_CHOGALL_ENTRANCE     = 205228,
    GO_CHOGALL_TRAPDOOR     = 205898,
    GO_SINESTRA_FIREWALL    = 207679
};

enum eAchievementCriterias
{
    ACH_DOUBLE_DRAGON       = 16015,
    ACH_DOUBLE_DRAGON_2     = 15672,
    ACH_ELEMENTARY          = 15471,
};

#endif
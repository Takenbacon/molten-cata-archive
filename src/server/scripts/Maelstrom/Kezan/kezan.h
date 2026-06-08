#ifndef DEF_KEZAN_H
#define DEF_KEZAN_H

#include "Vehicle.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedFollowerAI.h"
#include "CreatureTextMgr.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "ObjectVisitors.hpp"

enum Quests
{
    // Kezan
    QUEST_TROUBLE_IN_THE_MINES                  = 14075,
    QUEST_TAKING_CARE_OF_BUSINESS               = 14138,
    QUEST_KAJA_COLA                             = 25473,
    QUEST_MEGS_IN_MARKETING                     = 28349,
    QUEST_DO_IT_YOURSELF                        = 14070,
    QUEST_GOOD_HELP_IS_HARD_TO_FIND             = 14069,
    QUEST_ROLLING_WITH_MY_HOMIES                = 14071,
    QUEST_THE_REPLACEMENTS                      = 24488,
    QUEST_NECESSARY_ROUGHNESS                   = 24502,
    QUEST_FOURTH_AND_GOAL                       = 28414,
    QUEST_OFF_TO_THE_BANK_FEMALE                = 26711,
    QUEST_OFF_TO_THE_BANK_MALE                  = 26712,
    QUEST_THE_NEW_YOU_FEMALE                    = 14110,
    QUEST_THE_NEW_YOU_MALE                      = 14109,
    QUEST_LIFE_OF_THE_PARTY_MALE                = 14113,
    QUEST_LIFE_OF_THE_PARTY_FEMALE              = 14153,
    QUEST_PIRATE_PARTY_CRASHERS                 = 14115,
    QUEST_THE_UNINVITED_GUEST                   = 14116,
    QUEST_A_BAZILLION_MACAROONS                 = 14120,
    QUEST_ROBBING_HOODS                         = 14121,
    QUEST_THE_GREAT_BANK_HEIST                  = 14122,
    QUEST_WALTZ_RIGHT_IN                        = 14123,
    QUEST_LIBERATE_THE_KAJAMITE                 = 14124,
    QUEST_STEADY_SHOT                           = 14007,
    QUEST_ARCANE_MISSILES                       = 14008,
    QUEST_FLASH_HEAL                            = 14009,
    QUEST_EVISCERATE                            = 14010,
    QUEST_PRIMAL_STRIKE                         = 14011,
    QUEST_IMMOLATE                              = 14012,
    QUEST_CHARGE                                = 14013,
    QUEST_447                                   = 14125,
    QUEST_LIFE_SAVINGS                          = 14126,
    QUEST_DONT_GO_INTO_THE_LIGHT                = 14239,
    // Lost Isles
    QUEST_MORALE_BOOST                          = 25122,
    QUEST_MONKEY_BUSINESS                       = 14019,
    QUEST_ITS_OUR_PROBLEM_NOW                   = 14473,
    QUEST_ZOMBIES_VS_BOOSTER_ROCKET_BOOTS       = 24942,
    QUEST_ROCKET_BOOT_BOOST                     = 24952,
    QUEST_THE_ULTIMATE_FOOTBOOMB_UNIFORM        = 25201,
    QUEST_GOBLIN_ESCAPE_PODS                    = 14001,
    QUEST_GET_OUR_STUFF_BACK                    = 14014,
    QUEST_ENEMY_OF_MY_ENEMY                     = 14234,
    QUEST_CAPTURING_THE_UNKNOWN                 = 14031,
    QUEST_MINER_TROUBLES                        = 14021,
    QUEST_VICIOUS_VALE                          = 14235,
    QUEST_FORWARD_MOVEMENT                      = 14237,
    QUEST_INFRARED_INFRADEAD                    = 14238,
    QUEST_TO_THE_CLIFFS                         = 14240,
    QUEST_PRECIOUS_CARGO                        = 14242,
    QUEST_MEET_ME_UP_TOP                        = 14326,
    QUEST_WERCHIEFS_REVENGE                     = 14243,
    QUEST_UP_UP_AND_AWAY                        = 14244,
    QUEST_ITS_A_TOWN_A_BOX                      = 14245,
    QUEST_HOBART_NEEDS_YOU                      = 27139,
    QUEST_THREE_LITTLE_PYGMIES                  = 24945,
    QUEST_THE_BIGGEST_EGG_EVER                  = 24744,
    QUEST_CHILDREN_OF_TURTLE_GOD                = 24954,
    QUEST_VOLCANOTH                             = 24958,
    QUEST_ESCAPE_VELOCITY                       = 25214,
    QUEST_CLUSTER_CLUCK                         = 24671,
    QUEST_TRADING_UP                            = 24741,
    QUEST_A_GOBLIN_IN_SHARKS_CLOTHING           = 24817,
    QUEST_ROCKN_POWER                           = 24946,
    QUEST_KAJACOLA_GIVES_YOU_IDEAS              = 25110,
    QUEST_SHREDDER_SHUTTDOWN                    = 25200,
    QUEST_THE_SLAVE_PITS                        = 25213,
    QUEST_WILD_MINE_CART_RIDE                   = 25184,
    QUEST_BILGEWATER_CARTEL_REPRESENT           = 24858,
    QUEST_IRRESISTIBLE_POOL_PONY                = 24864,
    QUEST_SURRENDER_OR_ELSE                     = 24868,
    QUEST_GET_BACK_TO_TOWN                      = 24897,
    QUEST_WEED_WHACKER                          = 14236,
    QUEST_NAGA_HIDE                             = 24859,
    QUEST_OOMLOT_VILLAGE                        = 24924,
    QUEST_FREE_THE_CAPTIVES                     = 24925,
    QUEST_OOMLOT_DEALT_WITH                     = 24937,
    QUEST_TOWN_IN_A_BOX_UNDER_ATTACK            = 24901,
    QUEST_MINE_DISPOSAL_THE_GOBLIN_WAY          = 25058,
    QUEST_THE_PRIDE_OF_KEZAN                    = 25066,
    QUEST_WHATS_KIND_OF_NAME_CANDY              = 25244,
    QUEST_FINAL_CONFRONTATION                   = 25251,
    QUEST_VICTORY                               = 25265,
    QUEST_WARCHIEFS_EMISSARY                    = 25266,
    QUEST_WARCHIEF_WANTS_YOU                    = 25098,
    QUEST_ZOMBIES_VS_SUPER_BOOSTER_ROCKET_BOOTS = 24942,
    QUEST_OLD_FRIENDS                           = 25023,
    QUEST_THE_HEADS_OF_SI_7                     = 25093,
    QUEST_LETS_RIDE                             = 25100,
    QUEST_THE_GALLYWIX_LABOR_MINE               = 25109,
    QUEST_LIGHT_AT_THE_END_OF_TUNNEL            = 25125,
    QUEST_THROW_IT_ON_THE_GROUND                = 25123,
    QUEST_GOOD_BYE_SWEET_OIL                    = 25207,
    QUEST_MESSAGE_FOR_GARROSH                   = 25267,
};

enum Spells
{
    SPELL_QUEST_INVISIBILITY_DETECTION_1        = 49416,
    SPELL_QUEST_INVISIBILITY_DETECTION_2        = 60922,
    SPELL_QUEST_INVISIBILITY_DETECTION_3        = 49417,
    SPELL_QUEST_INVISIBILITY_DETECTION_4        = 80818,
    SPELL_QUEST_INVISIBILITY_DETECTION_5        = 94566,
    SPELL_QUEST_INVISIBILITY_DETECTION_6        = 81010,
    SPELL_QUEST_INVISIBILITY_DETECTION_7        = 81019,
    SPELL_QUEST_INVISIBILITY_DETECTION_8        = 81080,
    PHASE_QUEST_ZONE_SPECIFIC_1                 = 59073,
    PHASE_QUEST_ZONE_SPECIFIC_2                 = 59074,
    PHASE_QUEST_ZONE_SPECIFIC_3                 = 59087,
    PHASE_QUEST_ZONE_SPECIFIC_4                 = 67789,
    PHASE_QUEST_ZONE_SPECIFIC_5                 = 68480,
    PHASE_QUEST_ZONE_SPECIFIC_6                 = 68481,
    PHASE_QUEST_ZONE_SPECIFIC_7                 = 68482,
    PHASE_QUEST_ZONE_SPECIFIC_8                 = 68483,
    // Life of the Part spells
    SPELL_AWESOME_PARTY_ENSEMBLE                = 66908,
    SPELL_LOTP_OUTFIT_SECONDARY                 = 66985,
    SPELL_LOTP_OUTFIT_FEMALE                    = 66927,
    SPELL_LOTP_OUTFIT_MALE                      = 66928,
    SPELL_LOTP_PAPARAZZI                        = 66929,

    SPELL_KEYS_TO_THE_HOT_ROD                   = 91551,

    // Lost Isles
    SPELL_PHASE_01                              = 67851,
    SPELL_PHASE_02                              = 67852,
    SPELL_PHASE_03                              = 67853,
    SPELL_PHASE_04                              = 67854,
    SPELL_PHASE_05                              = 68750,
    SPELL_PHASE_06                              = 72157,
    SPELL_PHASE_07                              = 72676,
    SPELL_PHASE_08                              = 73065,
    SPELL_PHASE_09                              = 73756,
    SPELL_PHASE_10                              = 74025,
};

enum Shared
{
    ACTION_QUEST_PROGRESS                       = -1,

    NPC_HOT_ROD                                 = 34840,
    NPC_HOMIE_ACE                               = 34957,
    NPC_HOMIE_GOOBER                            = 34958,
    NPC_HOMIE_IZZY                              = 34959,
    NPC_HOTROD_KILL_CREDIT                      = 48323,
    NPC_KEZAN_CITIZEN                           = 35063,

    HOMIE_TYPE_ID_IZZY                          = 0,
    HOMIE_TYPE_ID_ACE                           = 1,
    HOMIE_TYPE_ID_GOOBER                        = 2,

    HOMIE_SEAT_ID_IZZY                          = 3,
    HOMIE_SEAT_ID_ACE                           = 1,
    HOMIE_SEAT_ID_GOOBER                        = 2,

    ITEM_NEW_OUTFIT                             = 47046,
    ITEM_COOL_SHADES                            = 47047,
    ITEM_SHINY_BLING                            = 47045,

    MOOK_EVENT_ID                               = 1067435,
};

enum MarkMask
{
    MARK_MASK_BRUNO     = 1 << 2,
    MARK_MASK_FRANKIE   = 1 << 3,
    MARK_MASK_JACK      = 1 << 1,
    MARK_MASK_SUDSY     = 1 << 0,

    MARK_MASK_GAPPY     = 1 << 2,
    MARK_MASK_SZABO     = 1 << 3,
    MARK_MASK_MISSA     = 1 << 0,

    MARK_MASK_FULL      = MARK_MASK_BRUNO | MARK_MASK_FRANKIE | MARK_MASK_JACK | MARK_MASK_SUDSY,
};

static const uint32 SummonHomieSpellEntry[3]=
{
    66646,
    66644,
    66645,
};

enum HomiesMask
{
    HOMIES_NULL         = 0x0,
    HOMIE_TYPE_IZZY     = 0x1,
    HOMIE_TYPE_ACE      = 0x2,
    HOMIE_TYPE_GOBBER   = 0x4,
    HOMIE_TYPE_HOT_ROD  = 0x8,
    HOMIES_NOT_ALLOWED  = 0x10,
    HOMIES_FULL         = HOMIE_TYPE_ACE | HOMIE_TYPE_GOBBER | HOMIE_TYPE_IZZY,
};

const uint8 HomiesType[3]=
{
    HOMIE_TYPE_IZZY,
    HOMIE_TYPE_ACE,
    HOMIE_TYPE_GOBBER,
};

const uint32 Homies[3] =
{
    NPC_HOMIE_IZZY,
    NPC_HOMIE_ACE,
    NPC_HOMIE_GOOBER,
};

const uint8 HomiesSeatId[3] =
{
    HOMIE_SEAT_ID_IZZY,
    HOMIE_SEAT_ID_ACE,
    HOMIE_SEAT_ID_GOOBER,
};

const uint64 HomiesDetectSpellsEntry[3] =
{
    SPELL_QUEST_INVISIBILITY_DETECTION_1,
    SPELL_QUEST_INVISIBILITY_DETECTION_2,
    SPELL_QUEST_INVISIBILITY_DETECTION_3,
};

const uint32 QuestMoraleBoostSummonSpellEntry[4] =
{
    73601,
    73609,
    73611,
    73603,
};

namespace Kezan
{
    inline uint8 GetHomiesStatus(Player* player)
    {
        switch (player->getGender())
        {
            case GENDER_MALE:
                {
                    auto questStatus = player->GetQuestStatus(QUEST_LIFE_OF_THE_PARTY_MALE);
                    switch (questStatus)
                    {
                        case QUEST_STATUS_INCOMPLETE:
                        case QUEST_STATUS_COMPLETE:
                        case QUEST_STATUS_REWARDED:
                            return HOMIES_NOT_ALLOWED;
                        default:
                            break;
                    }
            }
                break;
            case GENDER_FEMALE:
                {
                    auto questStatus = player->GetQuestStatus(QUEST_LIFE_OF_THE_PARTY_FEMALE);
                    switch (questStatus)
                    {
                        case QUEST_STATUS_INCOMPLETE:
                        case QUEST_STATUS_COMPLETE:
                        case QUEST_STATUS_REWARDED:
                            return HOMIES_NOT_ALLOWED;
                        default:
                            break;
                    }
                }
                break;
        }

        if (player->IsQuestRewarded(QUEST_ROLLING_WITH_MY_HOMIES))
            return HOMIES_FULL;

        QuestStatusMap::iterator itr = player->getQuestStatusMap().find(QUEST_ROLLING_WITH_MY_HOMIES);

        if (itr == player->getQuestStatusMap().end())
            return HOMIES_NOT_ALLOWED;

        uint8 homiesMask = HOMIES_NULL;
        QuestStatusData& questStatus = itr->second;

        if (questStatus.Status == QUEST_STATUS_COMPLETE)
            return HOMIES_FULL;

        if (questStatus.Status == QUEST_STATUS_INCOMPLETE)
            for (uint8 index = 0; index < 3; ++index)
                if (questStatus.CreatureOrGOCount[index + 1] > 0)
                    homiesMask |= HomiesType[index];

        return homiesMask;
    }

    inline Creature* GetHomie(Player* player, uint32 entry, float dist)
    {
        if (Creature* homie = player->SelectSummonedCreature(entry))
            if (player->GetExactDist2d(homie) <= dist)
                return homie;

        return NULL;
    }

    inline void DespawnHomiesForPlayer(Player* player)
    {
        for (uint8 i = 0; i < 3; ++i)
            player->DespawnAllSummonsWithEntry(Homies[i]);
    }

    class PersonalPlayerUpdateMookEvent : public BasicEvent
    {
        public:
            PersonalPlayerUpdateMookEvent(Player* player)
                : m_player(player)
            { }

        private:
            bool Execute(uint64 /*time*/, uint32 /*diff*/)
            {
                if (m_player->GetAreaId() != 4768)
                    return true;

                if (m_player->IsInCombat())
                {
                    m_player->m_Events.AddEvent(new PersonalPlayerUpdateMookEvent(m_player), m_player->m_Events.CalculateTime(1000), true, MOOK_EVENT_ID);
                    return true;
                }

                if (m_player->GetQuestStatus(14123) == QUEST_STATUS_INCOMPLETE || m_player->GetQuestStatus(14123) == QUEST_STATUS_COMPLETE)
                {
                    if (!m_player->HasAura(67435))
                    {
                        m_player->CastSpell(m_player, 67435, false);

                        if (m_player->IsVehicle())
                        {
                            float x, y, z, o;
                            m_player->GetPosition(x, y, z, o);

                            if (Creature* mook = m_player->SummonCreature(48925, x, y, z, o))
                                mook->EnterVehicle(m_player, 0);
                        }
                    }
                }

                return true;
            }

            Player* m_player;
    };
};

#endif

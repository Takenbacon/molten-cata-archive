#include "kezan.h"

class zone_kezan : public WorldMapScript
{
    public:
        zone_kezan() : WorldMapScript("zone_kezan", 648) { }

    private:
        class InitAfterLoadEvent : public BasicEvent
        {
            public:
                InitAfterLoadEvent(Player* player)
                    : m_player(player)
                { }

            private:
                bool Execute(uint64 /*time*/, uint32 /*diff*/)
                {
                    if (m_player->GetZoneId() == 4737)
                    {
                        uint32 phaseAuraEntry = 0;
                        uint32 invisDetectAuraEntry = 0;

                        if (m_player->GetQuestStatus(QUEST_THE_REPLACEMENTS) == QUEST_STATUS_REWARDED
                            && ((m_player->getGender() == GENDER_FEMALE && m_player->GetQuestStatus(QUEST_LIFE_OF_THE_PARTY_FEMALE) == QUEST_STATUS_NONE)
                            || (m_player->getGender() == GENDER_MALE && m_player->GetQuestStatus(QUEST_LIFE_OF_THE_PARTY_MALE) == QUEST_STATUS_NONE)))
                        {
                            invisDetectAuraEntry = SPELL_QUEST_INVISIBILITY_DETECTION_4;
                        }
                        else if ((m_player->getGender() == GENDER_FEMALE && (m_player->GetQuestStatus(QUEST_LIFE_OF_THE_PARTY_FEMALE) == QUEST_STATUS_INCOMPLETE
                            || m_player->GetQuestStatus(QUEST_LIFE_OF_THE_PARTY_FEMALE) == QUEST_STATUS_COMPLETE))
                            || (m_player->getGender() == GENDER_MALE && (m_player->GetQuestStatus(QUEST_LIFE_OF_THE_PARTY_MALE) == QUEST_STATUS_INCOMPLETE
                            || m_player->GetQuestStatus(QUEST_LIFE_OF_THE_PARTY_MALE) == QUEST_STATUS_COMPLETE)))
                        {
                            phaseAuraEntry = PHASE_QUEST_ZONE_SPECIFIC_1;
                            m_player->CastSpell(m_player, 66908, false);
                        }
                        else if (((m_player->getGender() == GENDER_FEMALE && (m_player->GetQuestStatus(QUEST_LIFE_OF_THE_PARTY_FEMALE) == QUEST_STATUS_REWARDED))
                            || (m_player->getGender() == GENDER_MALE && (m_player->GetQuestStatus(QUEST_LIFE_OF_THE_PARTY_MALE) == QUEST_STATUS_REWARDED)))
                            && m_player->GetQuestStatus(QUEST_PIRATE_PARTY_CRASHERS) != QUEST_STATUS_REWARDED)
                        {
                            phaseAuraEntry = PHASE_QUEST_ZONE_SPECIFIC_2;
                        }
                        else if (m_player->GetQuestStatus(QUEST_PIRATE_PARTY_CRASHERS) == QUEST_STATUS_REWARDED
                            && m_player->GetQuestStatus(QUEST_THE_UNINVITED_GUEST) != QUEST_STATUS_REWARDED)
                        {
                            phaseAuraEntry = PHASE_QUEST_ZONE_SPECIFIC_3;
                        }
                        else if (m_player->GetQuestStatus(QUEST_THE_UNINVITED_GUEST) == QUEST_STATUS_REWARDED
                            && m_player->GetQuestStatus(QUEST_A_BAZILLION_MACAROONS) != QUEST_STATUS_REWARDED)
                        {
                            invisDetectAuraEntry = SPELL_QUEST_INVISIBILITY_DETECTION_5;
                            phaseAuraEntry = PHASE_QUEST_ZONE_SPECIFIC_4;
                        }
                        else if (m_player->GetQuestStatus(QUEST_A_BAZILLION_MACAROONS) == QUEST_STATUS_REWARDED
                            && !(m_player->GetQuestStatus(QUEST_THE_GREAT_BANK_HEIST) == QUEST_STATUS_REWARDED
                            && m_player->GetQuestStatus(QUEST_ROBBING_HOODS) == QUEST_STATUS_REWARDED
                            && m_player->GetQuestStatus(QUEST_WALTZ_RIGHT_IN) == QUEST_STATUS_REWARDED
                            && m_player->GetQuestStatus(QUEST_LIBERATE_THE_KAJAMITE) == QUEST_STATUS_REWARDED))
                        {
                            invisDetectAuraEntry = SPELL_QUEST_INVISIBILITY_DETECTION_5;
                            phaseAuraEntry = PHASE_QUEST_ZONE_SPECIFIC_5;
                        }
                        else if ((m_player->GetQuestStatus(QUEST_THE_GREAT_BANK_HEIST) == QUEST_STATUS_REWARDED
                            && m_player->GetQuestStatus(QUEST_ROBBING_HOODS) == QUEST_STATUS_REWARDED
                            && m_player->GetQuestStatus(QUEST_WALTZ_RIGHT_IN) == QUEST_STATUS_REWARDED
                            && m_player->GetQuestStatus(QUEST_LIBERATE_THE_KAJAMITE) == QUEST_STATUS_REWARDED)
                            && m_player->GetQuestStatus(QUEST_447) != QUEST_STATUS_REWARDED)
                        {
                            invisDetectAuraEntry = SPELL_QUEST_INVISIBILITY_DETECTION_5;
                            phaseAuraEntry = PHASE_QUEST_ZONE_SPECIFIC_6;
                        }
                        else if (m_player->GetQuestStatus(QUEST_447) == QUEST_STATUS_REWARDED
                            && m_player->GetQuestStatus(QUEST_LIFE_SAVINGS) != QUEST_STATUS_REWARDED)
                        {
                            if (m_player->GetQuestStatus(QUEST_LIFE_SAVINGS) == QUEST_STATUS_COMPLETE)
                                phaseAuraEntry = PHASE_QUEST_ZONE_SPECIFIC_8;
                            else
                            {
                                invisDetectAuraEntry = SPELL_QUEST_INVISIBILITY_DETECTION_5;
                                phaseAuraEntry = PHASE_QUEST_ZONE_SPECIFIC_7;
                            }
                        }

                        m_player->RemoveAurasByType(SPELL_AURA_PHASE, ObjectGuid::Empty, phaseAuraEntry);
                        m_player->RemoveAurasByType(SPELL_AURA_MOD_INVISIBILITY_DETECT, ObjectGuid::Empty, invisDetectAuraEntry);

                        if (phaseAuraEntry && !m_player->HasAura(phaseAuraEntry))
                            m_player->CastSpell(m_player, phaseAuraEntry, true);

                        if (invisDetectAuraEntry && !m_player->HasAura(invisDetectAuraEntry))
                            m_player->CastSpell(m_player, invisDetectAuraEntry, true);

                        PhaseShiftSet phaseIds;
                        PhaseShiftSet terrainswaps;
                        PhaseShiftSet worldMapAreaIds;

                        phaseIds.insert(378);
                        m_player->GetSession()->SendSetPhaseShift(phaseIds, terrainswaps, worldMapAreaIds);

                        if (m_player->IsAlive())
                        {
                            if (m_player->HasAura(66392))
                                m_player->CastSpell(m_player, 66393, false);

                            const uint8 homiesMask = Kezan::GetHomiesStatus(m_player);

                            if (homiesMask != HOMIES_NOT_ALLOWED)
                            {
                                for (uint8 index = 0; index < 3; ++index)
                                {
                                    if (homiesMask & HomiesType[index])
                                        m_player->CastSpell(m_player, SummonHomieSpellEntry[index], false);
                                    else
                                        m_player->CastSpell(m_player, HomiesDetectSpellsEntry[index], false);
                                }
                            }
                        }
                    }

                    if (m_player->GetQuestStatus(QUEST_LIFE_SAVINGS) == QUEST_STATUS_REWARDED
                        && m_player->GetQuestStatus(QUEST_DONT_GO_INTO_THE_LIGHT) != QUEST_STATUS_REWARDED)
                    {
                        auto const quest = sObjectMgr->GetQuestTemplate(QUEST_DONT_GO_INTO_THE_LIGHT);
                        if (quest && m_player->GetQuestStatus(quest->GetQuestId()) == QUEST_STATUS_NONE)
                            m_player->AddQuest(quest, NULL);

                        m_player->RemoveAura(94656);
                        m_player->RemoveAurasByType(SPELL_AURA_PHASE);
                        m_player->RemoveAurasByType(SPELL_AURA_MOD_INVISIBILITY_DETECT);
                        m_player->CastSpell(m_player, 74100, false);
                        m_player->CastSpell(m_player, 69010, false);
                        m_player->CastSpell(m_player, 69283, false);
                        m_player->CastSpell((Unit*)NULL, 69043, false);
                        m_player->CastSpell((Unit*)NULL, 69018, false);
                        m_player->SaveToDB();
                    }
                    else if (m_player->GetQuestStatus(QUEST_DONT_GO_INTO_THE_LIGHT) == QUEST_STATUS_REWARDED
                        && m_player->GetQuestStatus(QUEST_TO_THE_CLIFFS) == QUEST_STATUS_NONE)
                    {
                        m_player->RemoveAura(69010);
                        m_player->CastSpell(m_player, SPELL_PHASE_02, true);
                    }

                    if (m_player->IsQuestRewarded(QUEST_KAJACOLA_GIVES_YOU_IDEAS))
                    {
                        if (m_player->IsQuestRewarded(QUEST_MORALE_BOOST))
                            return true;

                        m_player->CastSpell((Unit*)NULL, QuestMoraleBoostSummonSpellEntry[3], false);

                        QuestStatusMap::iterator itr = m_player->getQuestStatusMap().find(QUEST_MORALE_BOOST);

                        if (itr == m_player->getQuestStatusMap().end())
                            return true;

                        QuestStatusData& questStatus = itr->second;

                        for (uint8 index = 0; index < 3; ++index)
                            if (questStatus.CreatureOrGOCount[index] > 0)
                                m_player->CastSpell((Unit*)NULL, QuestMoraleBoostSummonSpellEntry[index], false);
                    }

                    return true;
                }

                Player* m_player;
        };

        void OnPlayerRessurect(Map* /*map*/, Player* player)
        {
            player->m_Events.AddEvent(new InitAfterLoadEvent(player), player->m_Events.CalculateTime(250));
        }

        void OnPlayerEnterMap(Map* /*map*/, Player* player)
        {
            player->m_Events.AddEvent(new InitAfterLoadEvent(player), player->m_Events.CalculateTime(250));
        }

        void OnPlayerEnterArea(Map* /*map*/, Player* player, uint32 oldArea, uint32 newArea)
        {
            if (oldArea == newArea)
                return;

            if (oldArea == 4773 || oldArea == 4771)
                player->RemoveByteFlag(PLAYER_FIELD_BYTES2, 3, MARK_MASK_FULL);

            if (newArea == 4773)
            {
                if ((player->GetQuestStatus(QUEST_THE_NEW_YOU_FEMALE) == QUEST_STATUS_INCOMPLETE ||
                    player->GetQuestStatus(QUEST_THE_NEW_YOU_MALE) == QUEST_STATUS_INCOMPLETE))
                {
                    static const uint8 MarkMask[3]=
                    {
                        MARK_MASK_GAPPY,
                        MARK_MASK_SZABO,
                        MARK_MASK_MISSA,
                    };

                    uint8 markMask = 0;

                    if (!player->HasItemCount(ITEM_COOL_SHADES, 1))
                        markMask |= MARK_MASK_MISSA;

                    if (!player->HasItemCount(ITEM_SHINY_BLING, 1))
                        markMask |= MARK_MASK_GAPPY;

                    if (!player->HasItemCount(ITEM_NEW_OUTFIT, 1))
                        markMask |= MARK_MASK_SZABO;

                    player->SetByteFlag(PLAYER_FIELD_BYTES2, 3, markMask);
                }
            }

            if (newArea == 4771)
            {
                if (player->IsQuestRewarded(QUEST_DO_IT_YOURSELF))
                    return;

                QuestStatusMap::iterator itr = player->getQuestStatusMap().find(QUEST_DO_IT_YOURSELF);

                if (itr == player->getQuestStatusMap().end())
                    return;

                QuestStatusData& questStatus = itr->second;

                if (questStatus.Status == QUEST_STATUS_COMPLETE)
                    return;

                if (questStatus.Status == QUEST_STATUS_INCOMPLETE)
                {
                    static const uint8 MarkMask[4]=
                    {
                        MARK_MASK_BRUNO,
                        MARK_MASK_FRANKIE,
                        MARK_MASK_JACK,
                        MARK_MASK_SUDSY,
                    };

                    uint8 markMask = 0;

                    for (uint8 index = 0; index < 4; ++index)
                        if (questStatus.CreatureOrGOCount[index] == 0)
                            markMask |= MarkMask[index];

                    player->SetByteFlag(PLAYER_FIELD_BYTES2, 3, markMask);
                }
            }

            if (newArea == 4768)
            {
                if (player->GetQuestStatus(14123) == QUEST_STATUS_INCOMPLETE || player->GetQuestStatus(14123) == QUEST_STATUS_COMPLETE)
                {
                    if (!player->HasAura(67435))
                    {
                        player->CastSpell(player, 67435, false);

                        if (player->IsVehicle())
                        {
                            float x, y, z, o;
                            player->GetPosition(x, y, z, o);

                            if (Creature* mook = player->SummonCreature(48925, x, y, z, o))
                                mook->EnterVehicle(player, 0);
                        }
                    }
                }
            }

            if (oldArea == 4768)
            {
                player->RemoveAura(67435);
                player->m_Events.DeleteEventId(MOOK_EVENT_ID);
            }
        }
};

void AddSC_zone_kezan()
{
    new zone_kezan();
}

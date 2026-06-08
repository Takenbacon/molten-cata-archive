/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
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
#include "InstanceScript.h"
#include "Player.h"
#include "Battleground.h"

class achievement_check_instance : public AchievementCriteriaScript
{
    public:
        achievement_check_instance() : AchievementCriteriaScript("achievement_check_instance") { }

        bool OnCheck(uint32 criteriaId, uint64 miscValue, Player* player, Unit* target)
        {
            if (!player->IsInWorld())
                return false;

            if (Map* map = player->GetMap())
                if (map->IsDungeon())
                    if (InstanceScript* instance = ((InstanceMap*)map)->GetInstanceScript())
                        return instance->CheckAchievementCriteriaMeet(criteriaId, player, target, uint32(miscValue));

            return false;
        }
};

class achievement_check_battleground : public AchievementCriteriaScript
{
    public:
        achievement_check_battleground() : AchievementCriteriaScript("achievement_check_battleground") { }

        bool OnCheck(uint32 criteriaId, uint64 miscValue, Player* player, Unit* target)
        {
            if (Battleground* battleground = player->GetBattleground())
                return battleground->CheckAchievementCriteriaMeet(criteriaId, player, target, uint32(miscValue));

            return false;
        }
};

class achievement_bg_check_disadvantage : public AchievementCriteriaScript
{
    public:
        achievement_bg_check_disadvantage() : AchievementCriteriaScript("achievement_bg_check_disadvantage") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* player, Unit* /*target*/)
        {
            if (Battleground const* battleground = player->GetBattleground())
                return battleground->GetTeamDisadvantage(player->GetTeam());

            return false;
        }
};

class achievement_bg_control_all_nodes : public AchievementCriteriaScript
{
    public:
        achievement_bg_control_all_nodes() : AchievementCriteriaScript("achievement_bg_control_all_nodes") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* player, Unit* /*target*/)
        {
            if (Battleground const* battleground = player->GetBattleground())
                return battleground->IsAllNodesControlledByTeam(player->GetTeam());

            return false;
        }
};

class achievement_bg_score_less_than_100 : public AchievementCriteriaScript
{
    public:
        achievement_bg_score_less_than_100() : AchievementCriteriaScript("achievement_bg_score_less_than_100") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* player, Unit* /*target*/)
        {
            if (Battleground const* battleground = player->GetBattleground())
            {
                uint32 score1 = battleground->GetTeamScore(player->GetTeamId());
                uint32 score2 = battleground->GetTeamScore(player->GetTeamId() == TEAM_ALLIANCE ? TEAM_HORDE : TEAM_ALLIANCE);
                uint32 diff = score1 > score2 ? score1 - score2 : score2 - score1;
                return diff <= 100;
            }

            return false;
        }
};

class achievement_bg_score_less_than_50 : public AchievementCriteriaScript
{
    public:
        achievement_bg_score_less_than_50() : AchievementCriteriaScript("achievement_bg_score_less_than_50") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* player, Unit* /*target*/)
        {
            if (Battleground const* battleground = player->GetBattleground())
            {
                uint32 score1 = battleground->GetTeamScore(player->GetTeamId());
                uint32 score2 = battleground->GetTeamScore(player->GetTeamId() == TEAM_ALLIANCE ? TEAM_HORDE : TEAM_ALLIANCE);
                uint32 diff = score1 > score2 ? score1 - score2 : score2 - score1;
                return diff <= 50;
            }

            return false;
        }
};

class achievement_bg_perfect_score : public AchievementCriteriaScript
{
    public:
        achievement_bg_perfect_score() : AchievementCriteriaScript("achievement_bg_perfect_score")
        {
        }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* player, Unit* /*target*/)
        {
            if (Battleground const* battleground = player->GetBattleground())
                return 0 == battleground->GetTeamScore(player->GetTeamId() == TEAM_ALLIANCE ? TEAM_HORDE : TEAM_ALLIANCE);

            return false;
        }
};

class achievement_flirt_with_disaster_perf_check : public AchievementCriteriaScript
{
    enum FlirtWithDisaster
    {
        AURA_PERFUME_FOREVER           = 70235,
        AURA_PERFUME_ENCHANTRESS       = 70234,
        AURA_PERFUME_VICTORY           = 70233,
    };

    public:
        achievement_flirt_with_disaster_perf_check() : AchievementCriteriaScript("achievement_flirt_with_disaster_perf_check") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* player, Unit* /*target*/)
        {
            if (!player)
                return false;

            if (player->HasAura(AURA_PERFUME_FOREVER) || player->HasAura(AURA_PERFUME_ENCHANTRESS) || player->HasAura(AURA_PERFUME_VICTORY))
                return true;

            return false;
        }
};

class achievement_school_of_hard_knocks : public AchievementCriteriaScript
{
    public:
        achievement_school_of_hard_knocks() : AchievementCriteriaScript("achievement_school_of_hard_knocks") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* player, Unit* /*target*/)
        {
            static uint32 const orphanEntries[6] = {14305, 14444, 22818, 22817, 33533, 33532};
            uint32 currentPet = player->GetCritterGUID().GetEntry();
            for (uint8 i = 0; i < 6; ++i)
                if (currentPet == orphanEntries[i])
                    return true;

            return false;
        }
};

class achievement_tilted : public AchievementCriteriaScript
{
    enum ArgentTournamentAreas
    {
        AREA_ARGENT_TOURNAMENT_FIELDS  = 4658,
        AREA_RING_OF_ASPIRANTS         = 4670,
        AREA_RING_OF_ARGENT_VALIANTS   = 4671,
        AREA_RING_OF_ALLIANCE_VALIANTS = 4672,
        AREA_RING_OF_HORDE_VALIANTS    = 4673,
        AREA_RING_OF_CHAMPIONS         = 4669,
    };

    public:
        achievement_tilted() : AchievementCriteriaScript("achievement_tilted") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* player, Unit* /*target*/)
        {
            if (!player)
                return false;

            bool checkArea = player->GetAreaId() == AREA_ARGENT_TOURNAMENT_FIELDS ||
                                player->GetAreaId() == AREA_RING_OF_ASPIRANTS ||
                                player->GetAreaId() == AREA_RING_OF_ARGENT_VALIANTS ||
                                player->GetAreaId() == AREA_RING_OF_ALLIANCE_VALIANTS ||
                                player->GetAreaId() == AREA_RING_OF_HORDE_VALIANTS ||
                                player->GetAreaId() == AREA_RING_OF_CHAMPIONS;

            return checkArea && player->duel && player->duel->isMounted;
        }
};

class achievement_killed_exp_or_honor_target : public AchievementCriteriaScript
{
    public:
        achievement_killed_exp_or_honor_target() : AchievementCriteriaScript("achievement_killed_exp_or_honor_target") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* player, Unit* target)
        {
            return target && player->isHonorOrXPTarget(target);
        }
};

void AddSC_achievement_scripts()
{
    new achievement_check_battleground();
    new achievement_check_instance();

    new achievement_bg_control_all_nodes();
    new achievement_bg_perfect_score();
    new achievement_bg_score_less_than_50();
    new achievement_bg_score_less_than_100();

    new achievement_flirt_with_disaster_perf_check();
    new achievement_school_of_hard_knocks();
    new achievement_tilted();
    new achievement_killed_exp_or_honor_target();
}

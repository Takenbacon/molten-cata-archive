#include "GenericArena.hpp"
#include "ArenaTeam.h"
#include "ArenaTeamMgr.h"
#include "Log.h"
#include "DatabaseEnv.h"
#include "World.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "BattlegroundMgr.h"

#include <numeric>

#include <cmath>
#include <ctime>

namespace Trinity {

void GenericArena::UpdateArenaWorldState()
{
    if (GetStatus() != STATUS_WAIT_JOIN) {
        UpdateWorldState(0xe10, GetAlivePlayersCountByTeam(HORDE));
        UpdateWorldState(0xe11, GetAlivePlayersCountByTeam(ALLIANCE));
    }
}

void GenericArena::AddPlayer(Player* player)
{
    Battleground::AddPlayer(player);
    m_playerScores[player->GetGUID()] =
        new Trinity::ArenaScore(player->GetBGTeam(), player->GetActiveTalentTree());
}

void GenericArena::RemovePlayer(Player* /*player*/, ObjectGuid /*guid*/, uint32 /*team*/)
{
    if (GetStatus() == STATUS_WAIT_LEAVE)
        return;

    UpdateArenaWorldState();
    CheckArenaWinConditions();
}

void GenericArena::HandleKillPlayer(Player* player, Player* killer)
{
    if (GetStatus() != STATUS_IN_PROGRESS)
        return;

    if (!killer)
    {
        TC_LOG_ERROR("bg.battleground", "Killer player not found");
        return;
    }

    Battleground::HandleKillPlayer(player, killer);

    UpdateArenaWorldState();
    CheckArenaWinConditions();
}

void GenericArena::AwardParticipants(uint32 winner)
{
    ArenaTeam *winnerTeam = NULL;
    ArenaTeam *loserTeam = NULL;

    if (winner != WINNER_NONE) {
        winnerTeam = sArenaTeamMgr->GetArenaTeamById(GetArenaTeamIdForTeam(winner));
        loserTeam = sArenaTeamMgr->GetArenaTeamById(GetArenaTeamIdForTeam(GetOtherTeam(winner)));
    }

    if (winnerTeam && loserTeam && winnerTeam != loserTeam) {
        handleMatchEnd(winner, *winnerTeam, *loserTeam);
    } else {
        SetArenaTeamRatingChangeForTeam(ALLIANCE, 0);
        SetArenaTeamRatingChangeForTeam(HORDE, 0);
    }

    WorldPacket pvpLogData;
    sBattlegroundMgr->BuildPvpLogDataPacket(&pvpLogData, this);

    BattlegroundQueueTypeId bgQueueTypeId = BattlegroundMgr::BGQueueTypeId(GetTypeID(), GetArenaType());

    uint32 const aliveWinners = GetAlivePlayersCountByTeam(winner);

    for (auto itr = m_Players.cbegin(); itr != m_Players.cend(); ++itr) {
        Player * const player = _GetPlayer(itr, "EndBattleground");
        if (!player)
            continue;

        uint32 const team = itr->second.Team;

        // should remove spirit of redemption
        if (player->HasAuraType(SPELL_AURA_SPIRIT_OF_REDEMPTION))
            player->RemoveAurasByType(SPELL_AURA_MOD_SHAPESHIFT);

        // Last standing - Rated 5v5 arena & be solely alive player
        if (aliveWinners == 1 && team == winner && isArena() && GetArenaType() == ARENA_TYPE_5v5 && player->IsAlive())
            player->CastSpell(player, SPELL_THE_LAST_STANDING, true);

        if (!player->IsAlive()) {
            player->ResurrectPlayer(1.0f);
            player->SpawnCorpseBones();
        }

        player->ResetAllPowers();
        player->CombatStopWithPets(true);

        BlockMovement(player);
        WorldPacket data;
        sBattlegroundMgr->BuildBattlegroundStatusPacket(&data, this, player, player->GetBattlegroundQueueIndex(bgQueueTypeId),
                                                        STATUS_IN_PROGRESS, player->GetBattlegroundQueueJoinTime(GetTypeID()),
                                                        GetElapsedTime(), GetArenaType());

        player->SendDirectMessage(&data);
    }

    for (Map::PlayerList::const_iterator itr = GetBgMap()->GetPlayers().begin(); itr != GetBgMap()->GetPlayers().end(); ++itr)
        if (Player* player = itr->GetSource())
            player->GetSession()->SendPacket(&pvpLogData);
}

int32 GenericArena::computeActualMmrFor(ArenaTeam const &team) const
{
    int32 mmr = 0;
    int32 joinedCount = 0;

    for (auto const &member : team.GetMembers()) {
        if (hasScoreDataFor(member.Guid)) {
            mmr += member.MatchMakerRating;
            ++joinedCount;
        }
    }

    if (joinedCount)
        mmr /= joinedCount;

    return mmr;
}

void GenericArena::handleMatchEnd(uint32 winner, ArenaTeam &winnerTeam, ArenaTeam &loserTeam)
{
    uint32 const winnerTeamRating = winnerTeam.GetRating();
    uint32 const loserTeamRating = loserTeam.GetRating();

    // We have to compute actual MMR for players who joined arena game
    auto const winnerTeamMmr = computeActualMmrFor(winnerTeam);
    auto const loserTeamMmr = computeActualMmrFor(loserTeam);

    RatingChangeData winnerChange;
    RatingChangeData loserChange;

    {
        auto const f = [this](int32 sum, ArenaTeamMember const &m) {
            return sum + (hasScoreDataFor(m.Guid) ? m.MatchMakerRating : 0);
        };

        auto const loserTeamBegin = loserTeam.GetMembers().cbegin();
        auto const loserTeamEnd = loserTeam.GetMembers().cend();

        auto const loserTotalMmr = std::accumulate(loserTeamBegin, loserTeamEnd, 0, f);

        if ((m_Events & BG_STARTING_EVENT_4) != 0) {
            auto const winnerTeamBegin = winnerTeam.GetMembers().cbegin();
            auto const winnerTeamEnd = winnerTeam.GetMembers().cend();

            auto const winnerTotalMmr = std::accumulate(winnerTeamBegin, winnerTeamEnd, 0, f);

            auto const teamPair = std::make_pair(winnerTeamMmr, loserTeamMmr);
            auto const totalPair = std::make_pair(winnerTotalMmr, loserTotalMmr);

            winnerChange = winnerTeam.WonMatch(*this, teamPair, totalPair);
            loserChange = loserTeam.LostMatch(*this, teamPair, totalPair);
        } else if (loserTeamMmr != 0) {
            // BG ended just after preparation stage is over, it means that either
            // one team did not join at all, or they joined and left. There is no
            // loss for not joining.
            auto const teamPair = std::make_pair(loserTeamMmr, loserTeamMmr);
            auto const totalPair = std::make_pair(loserTotalMmr, loserTotalMmr);

            loserChange = loserTeam.LostMatch(*this, teamPair, totalPair);
        }
    }

    TC_LOG_DEBUG("bg.arena", "--- Winner rating: %u, Loser rating: %u, Winner MMR: %u, Loser MMR: %u, Winner change: %d, Loser change: %d ---",
                 winnerTeamRating, loserTeamRating, winnerTeamMmr, loserTeamMmr, winnerChange.teamRating, loserChange.teamRating);

    SetArenaTeamRatingChangeForTeam(winner, winnerChange.teamRating);
    SetArenaTeamRatingChangeForTeam(GetOtherTeam(winner), loserChange.teamRating);

    SQLTransaction trans = CharacterDatabase.BeginTransaction();

    uint32 const gameId = sArenaTeamMgr->GenerateArenaGameId();

    auto stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_ARENA_GAME_SUMMARY);

    stmt->setUInt32(0, gameId);
    stmt->setUInt32(1, GetMapId());
    stmt->setUInt32(2, static_cast<uint32>(GetStartTimestamp()));
    stmt->setUInt32(3, static_cast<uint32>(std::time(NULL)));
    stmt->setUInt32(4, winnerTeam.GetId());
    stmt->setString(5, winnerTeam.GetName());
    stmt->setUInt32(6, winnerTeamRating);
    stmt->setInt32(7, winnerChange.teamRating);
    stmt->setUInt32(8, loserTeam.GetId());
    stmt->setString(9, loserTeam.GetName());
    stmt->setUInt32(10, loserTeamRating);
    stmt->setInt32(11, loserChange.teamRating);

    trans->Append(stmt);

    for (auto const &kvPair : getPlayerScores()) {
        auto const bsc = static_cast<Trinity::ArenaScore const *>(kvPair.second); 
        Player* plr = _GetPlayer(kvPair.first, false, "InsertGameDetail");

        stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_ARENA_GAME_DETAIL);

        stmt->setUInt32(0, gameId);
        stmt->setUInt32(1, kvPair.first.GetCounter());
        stmt->setUInt32(2, bsc->BgTeam);
        stmt->setUInt8(3, bsc->BgTeam == winner ? 1 : 2);
        stmt->setUInt32(4, plr ? plr->GetArenaPersonalRating(ArenaTeam::GetSlotByType(GetArenaType())) : 0);
        stmt->setInt32(5, bsc->personalChange);
        stmt->setUInt32(6, bsc->BgTeam == winner ? winnerTeamMmr : loserTeamMmr);
        stmt->setInt32(7, bsc->matchmakingChange);
        stmt->setUInt32(8, bsc->DamageDone);
        stmt->setUInt32(9, bsc->HealingDone);
        stmt->setUInt32(10, bsc->KillingBlows);
        stmt->setUInt32(11, bsc->Deaths);
        stmt->setUInt8(12, GetArenaType());

        trans->Append(stmt);
    }

    CharacterDatabase.CommitTransaction(trans);

    // save the stat changes
    winnerTeam.SaveToDB();
    loserTeam.SaveToDB();

    // send updated arena team stats to players, this way all arena team members
    // will get notified, not only the ones who participated in this match
    winnerTeam.NotifyStatsChanged();
    loserTeam.NotifyStatsChanged();
}

} // namespace Trinity

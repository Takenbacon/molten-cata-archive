#ifndef TC_GAME_GENERIC_ARENA_HPP
#define TC_GAME_GENERIC_ARENA_HPP

#include "Battleground.h"

class ArenaTeam;

namespace Trinity {

struct ArenaScore final : public BattlegroundScore
{
    ArenaScore(uint32 bgTeam, uint32 talentTree)
        : BattlegroundScore(bgTeam, talentTree)
        , personalChange(0)
        , matchmakingChange(0)
    { }

    int32 personalChange;
    int32 matchmakingChange;
};

class GenericArena : public Battleground
{
public:
    virtual void UpdateArenaWorldState();

private:
    void AddPlayer(Player* player) override;

    void RemovePlayer(Player* player, ObjectGuid guid, uint32 team) override;

    void HandleKillPlayer(Player* player, Player* killer) override;

    void AwardParticipants(uint32 winner) override;

    int32 computeActualMmrFor(ArenaTeam const &team) const;

    void handleMatchEnd(uint32 winner, ArenaTeam &winnerTeam, ArenaTeam &loserTeam);
};

} // namespace Trinity

#endif // TC_GAME_GENERIC_ARENA_HPP

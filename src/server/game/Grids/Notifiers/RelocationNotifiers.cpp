#include "RelocationNotifiers.hpp"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "Player.h"
#include "CellVisitors.hpp"

namespace Trinity {

void CreatureRelocationNotifier::Visit(PlayerMapType &m)
{
    for (auto &player : m)
    {
        if (!player->m_seer->isNeedNotify(NOTIFY_VISIBILITY_CHANGED))
            player->UpdateVisibilityOf(me_);

        if (me_->shouldCallMoveInLineOfSight(player))
            unitToMe_.push_back(player);
    }
}

void CreatureRelocationNotifier::Visit(CreatureMapType &m)
{
    for (auto &c : m)
    {
        if (me_->shouldCallMoveInLineOfSight(c))
            unitToMe_.push_back(c);

        if (!c->isNeedNotify(NOTIFY_VISIBILITY_CHANGED) && c->shouldCallMoveInLineOfSight(me_))
            meToCreature_.push_back(c);
    }
}

void CreatureRelocationNotifier::processCollected()
{
    if (!unitToMe_.empty()) {
        for (auto &u : unitToMe_)
            me_->AI()->MoveInLineOfSight_Safe(u);
        unitToMe_.clear();
    }

    if (!meToCreature_.empty()) {
        for (auto &c : meToCreature_)
            c->AI()->MoveInLineOfSight_Safe(me_);
        meToCreature_.clear();
    }
}

void DelayedUnitRelocation::operator()(Map &map, Cell &cell, CellCoord const &pair, float radius)
{
    creatures_.clear();
    players_.clear();

    map.Visit(cell, Trinity::makeGridVisitor(*this));
    map.Visit(cell, Trinity::makeWorldVisitor(*this));

    for (auto &creature : creatures_)
    {
        if (!creature->HasDisabledRelocationNotifier())
        {
            creatureNotifier_.setCreature(*creature);

            Trinity::VisitCell(cell, pair, Trinity::makeWorldVisitor(creatureNotifier_), map, *creature, radius);
            Trinity::VisitCell(cell, pair, Trinity::makeGridVisitor(creatureNotifier_), map, *creature, radius);

            creatureNotifier_.processCollected();
        }
        else // Update only visibility
        {
            Trinity::VisibleChangesNotifier notifier(*creature);
            Trinity::VisitCell(cell, pair, Trinity::makeWorldVisitor(notifier), map, *creature, radius);
            Trinity::VisitCell(cell, pair, Trinity::makeGridVisitor(notifier), map, *creature, radius);
        }
    }

    for (auto &p : players_)
    {
        auto &player = p.first;
        auto &data = p.second;

        Cell cell2(data.coord);
        PlayerRelocationNotifier relocate(*player);

        Trinity::VisitCell(cell2, data.coord, Trinity::makeWorldVisitor(relocate), map, *data.viewPoint, radius);
        Trinity::VisitCell(cell2, data.coord, Trinity::makeGridVisitor(relocate), map, *data.viewPoint, radius);

        relocate.SendToSelf();
    }
}

void DelayedUnitRelocation::Visit(CreatureMapType &m)
{
    for (auto &creature : m)
        if (creature->isNeedNotify(NOTIFY_VISIBILITY_CHANGED))
            creatures_.emplace_back(creature);
}

void DelayedUnitRelocation::Visit(PlayerMapType &m)
{
    for (auto &player : m)
    {
        WorldObject const* viewPoint = player->m_seer;

        if (!viewPoint->isNeedNotify(NOTIFY_VISIBILITY_CHANGED))
            continue;

        if (player != viewPoint && !viewPoint->IsPositionValid())
            continue;

        CellCoord pair2(Trinity::ComputeCellCoord(viewPoint->GetPositionX(), viewPoint->GetPositionY()));

        players_.emplace_back(player, PlayerData(viewPoint, pair2));
    }
}

} // namespace Trinity

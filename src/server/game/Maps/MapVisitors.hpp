#ifndef TRINITY_GAME_MAP_VISITORS_HPP
#define TRINITY_GAME_MAP_VISITORS_HPP

#include "CellVisitors.hpp"

namespace Trinity {

// should be used with Searcher notifiers, tries to search world if nothing found in grid
template <typename Notifier>
void VisitFirstFoundObjectsInMap(Map *map, float x, float y, float radius, Notifier &notifier)
{
    CellCoord p(Trinity::ComputeCellCoord(x, y));
    Cell cell(p);
    cell.SetNoCreate();

    Trinity::VisitCell(cell, p, Trinity::makeWorldVisitor(notifier), *map, radius, x, y);

    if (!notifier.i_object)
        Trinity::VisitCell(cell, p, Trinity::makeGridVisitor(notifier), *map, radius, x, y);
}

template <typename Notifier>
void VisitWorldObjectsInMap(Map *map, float x, float y, float radius, Notifier &notifier)
{
    CellCoord p(Trinity::ComputeCellCoord(x, y));
    Cell cell(p);
    cell.SetNoCreate();

    Trinity::VisitCell(cell, p, Trinity::makeWorldVisitor(notifier), *map, radius, x, y);
}

template <typename Notifier>
void VisitGridObjectsInMap(Map *map, float x, float y, float radius, Notifier &notifier)
{
    CellCoord p(Trinity::ComputeCellCoord(x, y));
    Cell cell(p);
    cell.SetNoCreate();

    Trinity::VisitCell(cell, p, Trinity::makeGridVisitor(notifier), *map, radius, x, y);
}

template <typename Notifier>
void VisitAllObjectsInMap(Map *map, float x, float y, float radius, Notifier &notifier)
{
    CellCoord p(Trinity::ComputeCellCoord(x, y));
    Cell cell(p);
    cell.SetNoCreate();

    Trinity::VisitCell(cell, p, Trinity::makeWorldVisitor(notifier), *map, radius, x, y);
    Trinity::VisitCell(cell, p, Trinity::makeGridVisitor(notifier), *map, radius, x, y);
}

} // namespace Trinity

#endif // TRINITY_GAME_MAP_VISITORS_HPP

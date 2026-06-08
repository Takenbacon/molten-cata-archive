#ifndef TRINITY_GAME_CELL_VISITORS_HPP
#define TRINITY_GAME_CELL_VISITORS_HPP

#include "Cell.h"
#include "Map.h"
#include "Object.h"

#include <cmath>

namespace Trinity {

template <typename Visitor>
void VisitCircle(Cell const &cell, Visitor &visitor, Map& map,
                 CellCoord const& begin_cell, CellCoord const& end_cell,
                 CellCoord const &standing_cell)
{
    //here is an algorithm for 'filling' circum-squared octagon
    uint32 x_shift = (uint32)ceilf((end_cell.x_coord - begin_cell.x_coord) * 0.3f - 0.5f);
    //lets calculate x_start/x_end coords for central strip...
    const uint32 x_start = begin_cell.x_coord + x_shift;
    const uint32 x_end = end_cell.x_coord - x_shift;

    //visit central strip with constant width...
    for (uint32 x = x_start; x <= x_end; ++x)
    {
        for (uint32 y = begin_cell.y_coord; y <= end_cell.y_coord; ++y)
        {
            CellCoord cellCoord(x, y);
            if (cellCoord != standing_cell)
            {
                Cell r_zone(cellCoord);
                r_zone.data.Part.nocreate = cell.data.Part.nocreate;
                map.Visit(r_zone, visitor);
            }
        }
    }

    //if x_shift == 0 then we have too small cell area, which were already
    //visited at previous step, so just return from procedure...
    if (x_shift == 0)
        return;

    uint32 y_start = end_cell.y_coord;
    uint32 y_end = begin_cell.y_coord;

    //now we are visiting borders of an octagon...
    for (uint32 step = 1; step <= (x_start - begin_cell.x_coord); ++step)
    {
        //each step reduces strip height by 2 cells...
        y_end += 1;
        y_start -= 1;
        for (uint32 y = y_start; y >= y_end; --y)
        {
            //we visit cells symmetrically from both sides, heading from center to sides and from up to bottom
            //e.g. filling 2 trapezoids after filling central cell strip...
            CellCoord cellCoord_left(x_start - step, y);
            if (cellCoord_left != standing_cell)
            {
                Cell r_zone_left(cellCoord_left);
                r_zone_left.data.Part.nocreate = cell.data.Part.nocreate;
                map.Visit(r_zone_left, visitor);
            }

            //right trapezoid cell visit
            CellCoord cellCoord_right(x_end + step, y);
            if (cellCoord_right != standing_cell)
            {
                Cell r_zone_right(cellCoord_right);
                r_zone_right.data.Part.nocreate = cell.data.Part.nocreate;
                map.Visit(r_zone_right, visitor);
            }
        }
    }
}

template <typename Visitor>
void VisitCell(Cell const &cell, CellCoord const &pair, Visitor &&visitor, Map &map,
               float radius, float x_off, float y_off)
{
        if (!pair.IsCoordValid())
        return;

    //ALWAYS visit standing cell first!!! Since we deal with small radiuses
    //it is very essential to call visitor for standing cell firstly...
    map.Visit(cell, std::forward<Visitor>(visitor));

    //no jokes here... Actually placing ASSERT() here was good idea, but
    //we had some problems with DynamicObjects, which pass radius = 0.0f (DB issue?)
    //maybe it is better to just return when radius <= 0.0f?
    if (radius <= 0.0f)
        return;

    //lets limit the upper value for search radius
    if (radius > SIZE_OF_GRIDS)
        radius = SIZE_OF_GRIDS;

    //lets calculate object coord offsets from cell borders.
    CellArea area = Cell::CalculateCellArea(x_off, y_off, radius);
    //if radius fits inside standing cell
    if (!area)
        return;

    //visit all cells, found in CalculateCellArea()
    //if radius is known to reach cell area more than 4x4 then we should call optimized VisitCircle
    //currently this technique works with MAX_NUMBER_OF_CELLS 16 and higher, with lower values
    //there are nothing to optimize because SIZE_OF_GRID_CELL is too big...
    if ((area.high_bound.x_coord > (area.low_bound.x_coord + 4)) && (area.high_bound.y_coord > (area.low_bound.y_coord + 4)))
        return VisitCircle(cell, visitor, map, area.low_bound, area.high_bound, pair);

    // loop the cell range
    for (uint32 x = area.low_bound.x_coord; x <= area.high_bound.x_coord; ++x)
    {
        for (uint32 y = area.low_bound.y_coord; y <= area.high_bound.y_coord; ++y)
        {
            CellCoord cellCoord(x, y);
            //lets skip standing cell since we already visited it
            if (cellCoord != pair)
            {
                Cell r_zone(cellCoord);
                r_zone.data.Part.nocreate = cell.data.Part.nocreate;
                map.Visit(r_zone, std::forward<Visitor>(visitor));
            }
        }
    }
}

template <typename Visitor>
void VisitCell(Cell const &cell, CellCoord const &pair, Visitor &&visitor, Map &map,
               WorldObject const &obj, float radius)
{
    //we should increase search radius by object's radius, otherwise
    //we could have problems with huge creatures, which won't attack nearest players etc
    VisitCell(cell, pair, std::forward<Visitor>(visitor), map, radius + obj.GetObjectSize(), obj.GetPositionX(), obj.GetPositionY());
}

} // namespace Trinity

#endif // TRINITY_GAME_CELL_VISITORS_HPP

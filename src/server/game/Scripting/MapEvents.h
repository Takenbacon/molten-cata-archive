#include "Map.h"
#include "WorldPacket.h"

namespace Trinity
{
    template <typename Iterator>
    WorldPacket buildMapObjectEvents(int32 parameter, Iterator first, Iterator last)
    {
        std::size_t const size = std::distance(first, last);
        WorldPacket data(SMSG_MAP_OBJ_EVENTS, 4 + 4 + 1 * size);
        data << int32(parameter);
        data << uint32(size);
        for (Iterator i = first; i != last; ++i)
            data << uint8(*i);
        return data;
    }

    template <typename Iterator>
    inline void SendMapObjectEvents(Map* map, int32 parameter, Iterator first, Iterator last)
    {
        WorldPacket data = buildMapObjectEvents(parameter, first, last);
        map->SendToPlayers(&data);
    }

    template <typename Iterator>
    inline void SendMapObjectEvents(Player* player, int32 parameter, Iterator first, Iterator last)
    {
        WorldPacket data = buildMapObjectEvents(parameter, first, last);
        player->GetSession()->SendPacket(&data);
    }
}

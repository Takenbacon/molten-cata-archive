#include "Formulas.h"
#include "World.h"
#include "Player.h"
#include "Creature.h"

namespace Trinity {
namespace XP {

uint32 Gain(Player* player, Unit* u)
{
    Creature* creature = u->ToCreature();
    uint32 gain = 0;

    if (!creature || (!creature->IsTotem() && !creature->IsPet() && creature->GetCreatureTemplate()->type != CREATURE_TYPE_CRITTER &&
        !(creature->GetCreatureTemplate()->flags_extra & CREATURE_FLAG_EXTRA_NO_XP_AT_KILL)))
    {
        float xpMod = 1.0f;

        gain = BaseGain(player->getLevel(), u->getLevel(), GetContentLevelsForMapAndZone(u->GetMapId(), u->GetZoneId(), player->getLevel()));

        if (gain && creature)
        {
            if (creature->isElite())
            {
                // Elites in instances have a 2.75x XP bonus instead of the regular 2x world bonus.
                if (u->GetMap() && u->GetMap()->IsDungeon())
                    xpMod *= 2.75f;
                else
                    xpMod *= 2.0f;
            }

            xpMod *= creature->GetCreatureTemplate()->ModExperience;
        }

        xpMod *= sWorld->getRate(RATE_XP_KILL);
        gain = uint32(gain * xpMod);
    }

    return gain;
}

} // namespace Trinity::XP
} // namespace Trinity


# Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
#
# This file is free software; as a special exception the author gives
# unlimited permission to copy and/or distribute it, with or without
# modifications, as long as this notice is preserved.
#
# This program is distributed in the hope that it will be useful, but
# WITHOUT ANY WARRANTY, to the extent permitted by law; without even the
# implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

set(scripts_STAT_SRCS
  ${scripts_STAT_SRCS}
  Custom/npc_beastmaster.cpp
  Custom/npc_teleporter_at.cpp
  Custom/npc_teleporter.h
  Custom/npc_arenaspectate.cpp
  Custom/NewYear2013/new_year_events.cpp
  Custom/NewYear2013/new_year_events.h
  Custom/NewYear2013/instance_ny_emerald_dream.cpp
  Custom/boss_bad_santa.cpp
  Custom/molten_anniversary.cpp
  )

message("  -> Prepared: Custom")

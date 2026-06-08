/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2006-2009 ScriptDev2 <https://scriptdev2.svn.sourceforge.net/>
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

#ifndef DEF_SUNKEN_TEMPLE_H
#define DEF_SUNKEN_TEMPLE_H

#define DataHeader "ST"

enum Data
{
    TROLLBOSS1_DEATH            = 1,
    TROLLBOSS2_DEATH,
    TROLLBOSS3_DEATH,
    TROLLBOSS4_DEATH,
    TROLLBOSS5_DEATH,
    TROLLBOSS6_DEATH,
    JAMMALAN_DEATH,
    MORPHAZ_DEATH,
    HAZZAS_DEATH,
    ERANIKUS_DEATH,
    ATALALARION_DEATH,          // Optional

    EVENT_STATE                 = 1,
    REHEARSE_STATE,
    DATA_FORCEFIELD,
    DATA_ERANIKUS,
    DATA_HAKKAR_EVENT
};

#endif


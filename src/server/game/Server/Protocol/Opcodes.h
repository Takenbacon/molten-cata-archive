/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2005-2009 MaNGOS <http://getmangos.com/>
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

/// \addtogroup u2w
/// @{
/// \file

#ifndef _OPCODES_H
#define _OPCODES_H

#include "OpcodesEnum.h"
#include "Define.h"

enum OpcodeMask
{
    COMPRESSED_OPCODE_MASK = 0x8000
};

/// Player state
enum SessionStatus
{
    STATUS_AUTHED = 0,                                      // Player authenticated (_player == NULL, m_playerRecentlyLogout = false or will be reset before handler call, m_GUID have garbage)
    STATUS_LOGGEDIN,                                        // Player in game (_player != NULL, m_GUID == _player->GetGUID(), inWorld())
    STATUS_TRANSFER,                                        // Player transferring to another map (_player != NULL, m_GUID == _player->GetGUID(), !inWorld())
    STATUS_LOGGEDIN_OR_RECENTLY_LOGGOUT,                    // _player != NULL or _player == NULL && m_playerRecentlyLogout && m_playerLogout, m_GUID store last _player guid)
    STATUS_NEVER,                                           // Opcode not accepted from client (deprecated or server side only)
    STATUS_UNHANDLED                                        // Opcode not handled yet
};

enum PacketProcessing
{
    PROCESS_INPLACE = 0,                                    //process packet whenever we receive it - mostly for non-handled or non-implemented packets
    PROCESS_THREADUNSAFE,                                   //packet is not thread-safe - process it in World::UpdateSessions()
    PROCESS_THREADSAFE                                      //packet is thread-safe - process it in Map::Update()
};

class WorldPacket;
class WorldSession;

struct OpcodeHandler
{
    typedef void(WorldSession::*CallbackFn)(WorldPacket& recvPacket);

    OpcodeHandler() :
        Name(), Status(STATUS_UNHANDLED), ProcessingPlace(PROCESS_INPLACE),
        Handler()
    { }

    OpcodeHandler(char const* _name, SessionStatus _status,
                  PacketProcessing _processing, CallbackFn _handler) :
        Name(_name), Status(_status), ProcessingPlace(_processing),
        Handler(_handler)
    { }

    char const* Name;
    SessionStatus Status;
    PacketProcessing ProcessingPlace;
    CallbackFn Handler;
};

class OpcodeTable
{
    public:
        OpcodeTable()
            : _internalTable()
        { }

        ~OpcodeTable()
        {
            for (uint16 i = 0; i < NUM_OPCODE_HANDLERS; ++i)
                delete _internalTable[i];
        }

        void Initialize();

        OpcodeHandler const* operator[](uint32 index) const
        {
            return _internalTable[index];
        }

    private:
        template<bool isInValidRange, bool isNonZero>
        void ValidateAndSetOpcode(uint16 opcode, char const* name,
                                  SessionStatus status, PacketProcessing processing,
                                  OpcodeHandler::CallbackFn handler);

        // Prevent copying this structure
        OpcodeTable(OpcodeTable const&);
        OpcodeTable& operator=(OpcodeTable const&);

        OpcodeHandler* _internalTable[NUM_OPCODE_HANDLERS];
};

extern OpcodeTable opcodeTable;

void InitOpcodes();

#endif
/// @}

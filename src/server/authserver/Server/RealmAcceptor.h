/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2005-2010 MaNGOS <http://getmangos.com/>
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

#ifndef __REALMACCEPTOR_H__
#define __REALMACCEPTOR_H__

#include "RealmSocket.h"

#include <ace/Acceptor.h>
#include <ace/SOCK_Acceptor.h>

class RealmAcceptor : public ACE_Acceptor<RealmSocket, ACE_SOCK_Acceptor>
{
public:
    virtual ~RealmAcceptor();

private:
    virtual int make_svc_handler(RealmSocket* &sh);

    virtual int handle_timeout(const ACE_Time_Value& /*current_time*/, const void* /*act = 0*/);

    virtual int handle_accept_error();
};

#endif

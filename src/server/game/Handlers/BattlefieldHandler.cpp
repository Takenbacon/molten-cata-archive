/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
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

#include "Common.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "WorldPacket.h"
#include "WorldSession.h"
#include "Object.h"

#include "Battlefield.h"
#include "BattlefieldMgr.h"
#include "Opcodes.h"
#include "Player.h"

//This send to player windows for invite player to join the war
//Param1:(guid) the guid of Bf
//Param2:(ZoneId) the zone where the battle is (4197 for wg)
//Param3:(time) Time in second that the player have for accept
void WorldSession::SendBfInvitePlayerToWar(ObjectGuid queueId, uint32 areaId, uint32 pTime)
{
    WorldPacket data(SMSG_BATTLEFIELD_MGR_ENTRY_INVITE, 1 + 8 + 4 + 4);
    data.WriteBit(queueId.bit(5));
    data.WriteBit(queueId.bit(3));
    data.WriteBit(queueId.bit(7));
    data.WriteBit(queueId.bit(2));
    data.WriteBit(queueId.bit(4));
    data.WriteBit(queueId.bit(6));
    data.WriteBit(queueId.bit(1));
    data.WriteBit(queueId.bit(0));

    data.WriteByteSeq(queueId.bit(6));
    data << uint32(areaId);
    data.WriteByteSeq(queueId.bit(1));
    data.WriteByteSeq(queueId.bit(3));
    data.WriteByteSeq(queueId.bit(4));
    data.WriteByteSeq(queueId.bit(2));
    data.WriteByteSeq(queueId.bit(0));
    data << uint32(time(nullptr) + pTime /*ExpireTime*/);
    data.WriteByteSeq(queueId.bit(7));
    data.WriteByteSeq(queueId.bit(5));

    SendPacket(&data);
}

//This send invitation to player to join the queue
void WorldSession::SendBfInvitePlayerToQueue(ObjectGuid queueId)
{
    const uint8 battleState = BATTLEFIELD_WARMUP;

    WorldPacket data(SMSG_BATTLEFIELD_MGR_QUEUE_INVITE, 1 + 8 + 1 + 1);
    data.WriteBit(!false /*InstanceID*/);
    data.WriteBit(!battleState);
    data.WriteBit(!false /*MaxLevel*/);
    data.WriteBit(queueId.bit(0));
    data.WriteBit(!false /*MapID*/);
    data.WriteBit(queueId.bit(2));
    data.WriteBit(queueId.bit(6));
    data.WriteBit(queueId.bit(3));
    data.WriteBit(!false /*Timeout*/);
    data.WriteBit(false);
    data.WriteBit(queueId.bit(1));
    data.WriteBit(queueId.bit(5));
    data.WriteBit(queueId.bit(4));
    data.WriteBit(!false /*MinLevel*/);
    data.WriteBit(queueId.bit(7));
    data.FlushBits();

    data.WriteByteSeq(queueId.bit(2));

    /*if (hasMaxLevel)
        data << uint32(0);*/

    data.WriteByteSeq(queueId.bit(3));
    data.WriteByteSeq(queueId.bit(6));

    if (battleState)
        data << uint8(battleState);

    data.WriteByteSeq(queueId.bit(5));
    data.WriteByteSeq(queueId.bit(0));

    /*if (hasInstanceID)
        data << uint32(0);*/

    /*if (hasMinLevel)
        data << uint32(0);*/

    /*if (hasMapID)
        data << uint32(0);*/

    data.WriteByteSeq(queueId.bit(4));

    /*if (hasTimeout)
        data << uint32(0);*/

    data.WriteByteSeq(queueId.bit(1));
    data.WriteByteSeq(queueId.bit(7));

    SendPacket(&data);
}

//This send packet for inform player that he join queue
//Param1:(guid) the guid of Bf
//Param2:(ZoneId) the zone where the battle is (4197 for wg)
//Param3:(CanQueue) if able to queue
//Param4:(Full) on log in is full
void WorldSession::SendBfQueueInviteResponse(ObjectGuid queueId, uint32 areaId, bool result, bool loggingIn)
{
    WorldPacket data(SMSG_BATTLEFIELD_MGR_QUEUE_REQUEST_RESPONSE, 1 + 8 + 1 + 1 + 1);
    data.WriteBit(queueId.bit(1));
    data.WriteBit(queueId.bit(6));
    data.WriteBit(queueId.bit(5));
    data.WriteBit(queueId.bit(7));
    data.WriteBit(loggingIn);
    data.WriteBit(queueId.bit(0));
    data.WriteBit(!false /*FailedPlayerGUID*/);
    data.WriteBit(queueId.bit(4));

    /*if (hasFailedPlayerGuid)
    {
        data.WriteBit(failedPlayerGuid.bit(7));
        data.WriteBit(failedPlayerGuid.bit(3));
        data.WriteBit(failedPlayerGuid.bit(0));
        data.WriteBit(failedPlayerGuid.bit(4));
        data.WriteBit(failedPlayerGuid.bit(2));
        data.WriteBit(failedPlayerGuid.bit(6));
        data.WriteBit(failedPlayerGuid.bit(1));
        data.WriteBit(failedPlayerGuid.bit(5));
    }*/

    data.WriteBit(queueId.bit(3));
    data.WriteBit(queueId.bit(2));
    data.FlushBits();

    /*if (hasFailedPlayerGuid)
    {
        data.WriteByteSeq(failedPlayerGuid.bit(2));
        data.WriteByteSeq(failedPlayerGuid.bit(5));
        data.WriteByteSeq(failedPlayerGuid.bit(3));
        data.WriteByteSeq(failedPlayerGuid.bit(0));
        data.WriteByteSeq(failedPlayerGuid.bit(4));
        data.WriteByteSeq(failedPlayerGuid.bit(6));
        data.WriteByteSeq(failedPlayerGuid.bit(1));
        data.WriteByteSeq(failedPlayerGuid.bit(7));
    }*/

    data << uint8(result);
    data.WriteByteSeq(queueId.bit(1));
    data.WriteByteSeq(queueId.bit(3));
    data.WriteByteSeq(queueId.bit(6));
    data.WriteByteSeq(queueId.bit(7));
    data.WriteByteSeq(queueId.bit(0));
    data << uint8(BATTLEFIELD_WARMUP);
    data.WriteByteSeq(queueId.bit(2));
    data.WriteByteSeq(queueId.bit(4));
    data.WriteByteSeq(queueId.bit(5));
    data << uint32(areaId);

    SendPacket(&data);
}

//This is call when player accept to join war
void WorldSession::SendBfEntered(ObjectGuid queueId)
{
    WorldPacket data(SMSG_BATTLEFIELD_MGR_ENTERING, 1 + 8 + 1);
    data.WriteBit(0 /*Relocated*/);
    data.WriteBit(_player->isAFK() /*ClearedAFK*/);
    data.WriteBit(queueId.bit(1));
    data.WriteBit(queueId.bit(4));
    data.WriteBit(queueId.bit(5));
    data.WriteBit(queueId.bit(0));
    data.WriteBit(queueId.bit(3));
    data.WriteBit(0 /*OnOffense*/);
    data.WriteBit(queueId.bit(6));
    data.WriteBit(queueId.bit(7));
    data.WriteBit(queueId.bit(2));
    data.FlushBits();

    data.WriteByteSeq(queueId.bit(5));
    data.WriteByteSeq(queueId.bit(3));
    data.WriteByteSeq(queueId.bit(0));
    data.WriteByteSeq(queueId.bit(4));
    data.WriteByteSeq(queueId.bit(1));
    data.WriteByteSeq(queueId.bit(7));
    data.WriteByteSeq(queueId.bit(2));
    data.WriteByteSeq(queueId.bit(6));

    SendPacket(&data);
}

void WorldSession::SendBfLeaveMessage(ObjectGuid queueId, BFLeaveReason reason)
{
    const uint8 battleState = BATTLEFIELD_IN_PROGRESS;

    WorldPacket data(SMSG_BATTLEFIELD_MGR_EJECTED, 1 + 8 + 1 + 1 + 1);
    data.WriteBit(queueId.bit(2));
    data.WriteBit(queueId.bit(5));
    data.WriteBit(queueId.bit(1));
    data.WriteBit(queueId.bit(0));
    data.WriteBit(queueId.bit(3));
    data.WriteBit(queueId.bit(6));
    data.WriteBit(!battleState);
    data.WriteBit(queueId.bit(7));
    data.WriteBit(queueId.bit(4));
    data.FlushBits();

    if (battleState)
        data << uint8(battleState);

    data.WriteByteSeq(queueId.bit(1));
    data.WriteByteSeq(queueId.bit(7));
    data.WriteByteSeq(queueId.bit(4));
    data.WriteByteSeq(queueId.bit(2));
    data.WriteByteSeq(queueId.bit(3));
    data << uint8(reason);
    data.WriteByteSeq(queueId.bit(6));
    data.WriteByteSeq(queueId.bit(0));
    data.WriteByteSeq(queueId.bit(5));

    SendPacket(&data);
}

void WorldSession::HandleBfQueueRequest(WorldPacket& recvData)
{
    ObjectGuid guid;

    guid.bit(0, recvData.ReadBit());
    guid.bit(3, recvData.ReadBit());
    guid.bit(7, recvData.ReadBit());
    guid.bit(4, recvData.ReadBit());
    guid.bit(6, recvData.ReadBit());
    guid.bit(2, recvData.ReadBit());
    guid.bit(1, recvData.ReadBit());
    guid.bit(5, recvData.ReadBit());

    recvData.ReadByteSeq(guid.bit(6));
    recvData.ReadByteSeq(guid.bit(3));
    recvData.ReadByteSeq(guid.bit(2));
    recvData.ReadByteSeq(guid.bit(4));
    recvData.ReadByteSeq(guid.bit(7));
    recvData.ReadByteSeq(guid.bit(1));
    recvData.ReadByteSeq(guid.bit(5));
    recvData.ReadByteSeq(guid.bit(0));

    Battlefield* bf = sBattlefieldMgr->GetBattlefieldByBattlefieldGUID(guid);
    if (!bf)
        return;

    bf->PlayerAcceptInviteToQueue(_player);
}

//Send by client when he click on accept for queue
void WorldSession::HandleBfQueueInviteResponse(WorldPacket& recvData)
{
    bool accepted;
    ObjectGuid queueId;

    queueId.bit(2, recvData.ReadBit());
    queueId.bit(0, recvData.ReadBit());
    queueId.bit(4, recvData.ReadBit());
    queueId.bit(3, recvData.ReadBit());
    queueId.bit(5, recvData.ReadBit());
    queueId.bit(7, recvData.ReadBit());
    accepted = recvData.ReadBit();
    queueId.bit(1, recvData.ReadBit());
    queueId.bit(6, recvData.ReadBit());

    recvData.ReadByteSeq(queueId.bit(1));
    recvData.ReadByteSeq(queueId.bit(3));
    recvData.ReadByteSeq(queueId.bit(2));
    recvData.ReadByteSeq(queueId.bit(4));
    recvData.ReadByteSeq(queueId.bit(6));
    recvData.ReadByteSeq(queueId.bit(7));
    recvData.ReadByteSeq(queueId.bit(0));
    recvData.ReadByteSeq(queueId.bit(5));

    Battlefield* bf = sBattlefieldMgr->GetBattlefieldByBattlefieldGUID(queueId);
    if (!bf)
        return;

    if (accepted)
        bf->PlayerAcceptInviteToQueue(_player);
    else
        bf->AskToLeaveQueue(_player);
}

//Send by client on clicking in accept or refuse of invitation windows for join game
void WorldSession::HandleBfEntryInviteResponse(WorldPacket& recvData)
{
    bool accepted;
    ObjectGuid queueId;

    queueId.bit(6, recvData.ReadBit());
    queueId.bit(1, recvData.ReadBit());
    accepted = recvData.ReadBit();
    queueId.bit(5, recvData.ReadBit());
    queueId.bit(3, recvData.ReadBit());
    queueId.bit(2, recvData.ReadBit());
    queueId.bit(0, recvData.ReadBit());
    queueId.bit(7, recvData.ReadBit());
    queueId.bit(4, recvData.ReadBit());

    recvData.ReadByteSeq(queueId.bit(0));
    recvData.ReadByteSeq(queueId.bit(3));
    recvData.ReadByteSeq(queueId.bit(4));
    recvData.ReadByteSeq(queueId.bit(2));
    recvData.ReadByteSeq(queueId.bit(1));
    recvData.ReadByteSeq(queueId.bit(6));
    recvData.ReadByteSeq(queueId.bit(7));
    recvData.ReadByteSeq(queueId.bit(5));

    Battlefield* bf = sBattlefieldMgr->GetBattlefieldByBattlefieldGUID(queueId);
    if (!bf)
        return;

    if (accepted)
        bf->PlayerAcceptInviteToWar(_player);
    else
        if (_player->GetZoneId() == bf->GetZoneId())
            bf->KickPlayerFromBattlefield(_player->GetGUID(), false);
}

void WorldSession::HandleBfExitRequest(WorldPacket& recvData)
{
    ObjectGuid queueId;
    queueId.bit(2, recvData.ReadBit());
    queueId.bit(0, recvData.ReadBit());
    queueId.bit(3, recvData.ReadBit());
    queueId.bit(7, recvData.ReadBit());
    queueId.bit(4, recvData.ReadBit());
    queueId.bit(5, recvData.ReadBit());
    queueId.bit(6, recvData.ReadBit());
    queueId.bit(1, recvData.ReadBit());

    recvData.ReadByteSeq(queueId.bit(5));
    recvData.ReadByteSeq(queueId.bit(2));
    recvData.ReadByteSeq(queueId.bit(0));
    recvData.ReadByteSeq(queueId.bit(1));
    recvData.ReadByteSeq(queueId.bit(4));
    recvData.ReadByteSeq(queueId.bit(3));
    recvData.ReadByteSeq(queueId.bit(7));
    recvData.ReadByteSeq(queueId.bit(6));

    if (Battlefield* bf = sBattlefieldMgr->GetBattlefieldByBattlefieldGUID(queueId))
        bf->AskToLeaveQueue(_player);
}

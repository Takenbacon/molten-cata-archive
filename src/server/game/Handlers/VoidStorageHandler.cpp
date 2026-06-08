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
#include "WorldPacket.h"
#include "WorldSession.h"
#include "World.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Log.h"
#include "Opcodes.h"
#include "Player.h"
#include <list>
#include <vector>
#include <utility>

void WorldSession::SendVoidStorageTransferResult(VoidTransferError result)
{
    WorldPacket data(SMSG_VOID_TRANSFER_RESULT, 4);
    data << uint32(result);
    SendPacket(&data);
}

void WorldSession::HandleVoidStorageUnlock(WorldPacket& recvData)
{
    TC_LOG_DEBUG("network", "WORLD: Received CMSG_VOID_STORAGE_UNLOCK");
    Player* player = GetPlayer();

    ObjectGuid npcGuid;
    npcGuid.bit(4, recvData.ReadBit());
    npcGuid.bit(5, recvData.ReadBit());
    npcGuid.bit(3, recvData.ReadBit());
    npcGuid.bit(0, recvData.ReadBit());
    npcGuid.bit(2, recvData.ReadBit());
    npcGuid.bit(1, recvData.ReadBit());
    npcGuid.bit(7, recvData.ReadBit());
    npcGuid.bit(6, recvData.ReadBit());

    recvData.ReadByteSeq(npcGuid.bit(7));
    recvData.ReadByteSeq(npcGuid.bit(1));
    recvData.ReadByteSeq(npcGuid.bit(2));
    recvData.ReadByteSeq(npcGuid.bit(3));
    recvData.ReadByteSeq(npcGuid.bit(5));
    recvData.ReadByteSeq(npcGuid.bit(0));
    recvData.ReadByteSeq(npcGuid.bit(6));
    recvData.ReadByteSeq(npcGuid.bit(4));

    Creature* unit = player->GetNPCIfCanInteractWith(npcGuid, UNIT_NPC_FLAG_VAULTKEEPER);
    if (!unit)
    {
        TC_LOG_DEBUG("network", "WORLD: HandleVoidStorageUnlock - Unit (GUID: %u) not found or player can't interact with it.", npcGuid.GetCounter());
        return;
    }

    if (player->IsVoidStorageUnlocked())
    {
        TC_LOG_DEBUG("network", "WORLD: HandleVoidStorageUnlock - Player (GUID: %u, name: %s) tried to unlock void storage a 2nd time.", player->GetGUID().GetCounter(), player->GetName().c_str());
        return;
    }

    player->ModifyMoney(-int64(VOID_STORAGE_UNLOCK));
    player->UnlockVoidStorage();
}

void WorldSession::HandleVoidStorageQuery(WorldPacket& recvData)
{
    TC_LOG_DEBUG("network", "WORLD: Received CMSG_VOID_STORAGE_QUERY");
    Player* player = GetPlayer();

    ObjectGuid npcGuid;
    npcGuid.bit(4, recvData.ReadBit());
    npcGuid.bit(0, recvData.ReadBit());
    npcGuid.bit(5, recvData.ReadBit());
    npcGuid.bit(7, recvData.ReadBit());
    npcGuid.bit(6, recvData.ReadBit());
    npcGuid.bit(3, recvData.ReadBit());
    npcGuid.bit(1, recvData.ReadBit());
    npcGuid.bit(2, recvData.ReadBit());

    recvData.ReadByteSeq(npcGuid.bit(5));
    recvData.ReadByteSeq(npcGuid.bit(6));
    recvData.ReadByteSeq(npcGuid.bit(3));
    recvData.ReadByteSeq(npcGuid.bit(7));
    recvData.ReadByteSeq(npcGuid.bit(1));
    recvData.ReadByteSeq(npcGuid.bit(0));
    recvData.ReadByteSeq(npcGuid.bit(4));
    recvData.ReadByteSeq(npcGuid.bit(2));

    Creature* unit = player->GetNPCIfCanInteractWith(npcGuid, UNIT_NPC_FLAG_VAULTKEEPER);
    if (!unit)
    {
        TC_LOG_DEBUG("network", "WORLD: HandleVoidStorageQuery - Unit (GUID: %u) not found or player can't interact with it.", npcGuid.GetCounter());
        return;
    }

    if (!player->IsVoidStorageUnlocked())
    {
        TC_LOG_DEBUG("network", "WORLD: HandleVoidStorageQuery - Player (GUID: %u, name: %s) queried void storage without unlocking it.", player->GetGUID().GetCounter(), player->GetName().c_str());
        return;
    }

    uint8 count = 0;
    for (uint8 i = 0; i < VOID_STORAGE_MAX_SLOT; ++i)
        if (player->GetVoidStorageItem(i))
            ++count;

    WorldPacket data(SMSG_VOID_STORAGE_CONTENTS, 2 * count + (14 + 4 + 4 + 4 + 4) * count);

    data.WriteBits(count, 8);

    ByteBuffer itemData((14 + 4 + 4 + 4 + 4) * count);

    for (uint8 i = 0; i < VOID_STORAGE_MAX_SLOT; ++i)
    {
        VoidStorageItem* item = player->GetVoidStorageItem(i);
        if (!item)
            continue;

        ObjectGuid itemGuid(item->ItemId);
        ObjectGuid creatorGuid = item->fullCreatorGuid();

        data.WriteBit(creatorGuid.bit(3));
        data.WriteBit(itemGuid.bit(5));
        data.WriteBit(creatorGuid.bit(6));
        data.WriteBit(creatorGuid.bit(1));
        data.WriteBit(itemGuid.bit(1));
        data.WriteBit(itemGuid.bit(3));
        data.WriteBit(itemGuid.bit(6));
        data.WriteBit(creatorGuid.bit(5));
        data.WriteBit(creatorGuid.bit(2));
        data.WriteBit(itemGuid.bit(2));
        data.WriteBit(creatorGuid.bit(4));
        data.WriteBit(itemGuid.bit(0));
        data.WriteBit(itemGuid.bit(4));
        data.WriteBit(itemGuid.bit(7));
        data.WriteBit(creatorGuid.bit(0));
        data.WriteBit(creatorGuid.bit(7));

        itemData.WriteByteSeq(creatorGuid.bit(3));

        itemData << uint32(item->SuffixFactor);

        itemData.WriteByteSeq(creatorGuid.bit(4));

        itemData << uint32(i);

        itemData.WriteByteSeq(itemGuid.bit(0));
        itemData.WriteByteSeq(itemGuid.bit(6));
        itemData.WriteByteSeq(creatorGuid.bit(0));
        itemData.WriteByteSeq(creatorGuid.bit(1));

        itemData << uint32(item->RandomPropertyId);

        itemData.WriteByteSeq(itemGuid.bit(4));
        itemData.WriteByteSeq(itemGuid.bit(5));
        itemData.WriteByteSeq(itemGuid.bit(2));
        itemData.WriteByteSeq(creatorGuid.bit(2));
        itemData.WriteByteSeq(creatorGuid.bit(6));
        itemData.WriteByteSeq(itemGuid.bit(1));
        itemData.WriteByteSeq(itemGuid.bit(3));
        itemData.WriteByteSeq(creatorGuid.bit(5));
        itemData.WriteByteSeq(creatorGuid.bit(7));

        itemData << uint32(item->Entry);

        itemData.WriteByteSeq(itemGuid.bit(7));
    }

    data.FlushBits();
    data.append(itemData);

    SendPacket(&data);
}

void WorldSession::HandleVoidStorageTransfer(WorldPacket& recvData)
{
    TC_LOG_DEBUG("network", "WORLD: Received CMSG_VOID_STORAGE_TRANSFER");
    Player* player = GetPlayer();

    // Read everything

    ObjectGuid npcGuid;
    npcGuid.bit(1, recvData.ReadBit());

    uint32 countDeposit = recvData.ReadBits(26);

    if (countDeposit > 9)
    {
        TC_LOG_DEBUG("network", "WORLD: HandleVoidStorageTransfer - Player (GUID: %u, name: %s) wants to deposit more than 9 items (%u).", player->GetGUID().GetCounter(), player->GetName().c_str(), countDeposit);
        return;
    }

    std::vector<ObjectGuid> depositGuids(countDeposit);
    for (uint32 i = 0; i < countDeposit; ++i)
    {
        depositGuids[i].bit(4, recvData.ReadBit());
        depositGuids[i].bit(6, recvData.ReadBit());
        depositGuids[i].bit(7, recvData.ReadBit());
        depositGuids[i].bit(0, recvData.ReadBit());
        depositGuids[i].bit(1, recvData.ReadBit());
        depositGuids[i].bit(5, recvData.ReadBit());
        depositGuids[i].bit(3, recvData.ReadBit());
        depositGuids[i].bit(2, recvData.ReadBit());
    }

    npcGuid.bit(2, recvData.ReadBit());
    npcGuid.bit(0, recvData.ReadBit());
    npcGuid.bit(3, recvData.ReadBit());
    npcGuid.bit(5, recvData.ReadBit());
    npcGuid.bit(6, recvData.ReadBit());
    npcGuid.bit(4, recvData.ReadBit());

    uint32 countWithdraw = recvData.ReadBits(26);

    if (countWithdraw > 9)
    {
        TC_LOG_DEBUG("network", "WORLD: HandleVoidStorageTransfer - Player (GUID: %u, name: %s) wants to withdraw more than 9 items (%u).", player->GetGUID().GetCounter(), player->GetName().c_str(), countWithdraw);
        return;
    }

    std::vector<ObjectGuid> withdrawGuids(countWithdraw);
    for (uint32 i = 0; i < countWithdraw; ++i)
    {
        withdrawGuids[i].bit(4, recvData.ReadBit());
        withdrawGuids[i].bit(7, recvData.ReadBit());
        withdrawGuids[i].bit(1, recvData.ReadBit());
        withdrawGuids[i].bit(0, recvData.ReadBit());
        withdrawGuids[i].bit(2, recvData.ReadBit());
        withdrawGuids[i].bit(3, recvData.ReadBit());
        withdrawGuids[i].bit(5, recvData.ReadBit());
        withdrawGuids[i].bit(6, recvData.ReadBit());
    }

    npcGuid.bit(7, recvData.ReadBit());

    for (uint32 i = 0; i < countDeposit; ++i)
    {
        recvData.ReadByteSeq(depositGuids[i].bit(6));
        recvData.ReadByteSeq(depositGuids[i].bit(1));
        recvData.ReadByteSeq(depositGuids[i].bit(0));
        recvData.ReadByteSeq(depositGuids[i].bit(2));
        recvData.ReadByteSeq(depositGuids[i].bit(4));
        recvData.ReadByteSeq(depositGuids[i].bit(5));
        recvData.ReadByteSeq(depositGuids[i].bit(3));
        recvData.ReadByteSeq(depositGuids[i].bit(7));
    }

    recvData.ReadByteSeq(npcGuid.bit(5));
    recvData.ReadByteSeq(npcGuid.bit(6));

    for (uint32 i = 0; i < countWithdraw; ++i)
    {
        recvData.ReadByteSeq(withdrawGuids[i].bit(3));
        recvData.ReadByteSeq(withdrawGuids[i].bit(0));
        recvData.ReadByteSeq(withdrawGuids[i].bit(1));
        recvData.ReadByteSeq(withdrawGuids[i].bit(6));
        recvData.ReadByteSeq(withdrawGuids[i].bit(2));
        recvData.ReadByteSeq(withdrawGuids[i].bit(7));
        recvData.ReadByteSeq(withdrawGuids[i].bit(5));
        recvData.ReadByteSeq(withdrawGuids[i].bit(4));
    }

    recvData.ReadByteSeq(npcGuid.bit(1));
    recvData.ReadByteSeq(npcGuid.bit(4));
    recvData.ReadByteSeq(npcGuid.bit(7));
    recvData.ReadByteSeq(npcGuid.bit(3));
    recvData.ReadByteSeq(npcGuid.bit(2));
    recvData.ReadByteSeq(npcGuid.bit(0));

    Creature* unit = player->GetNPCIfCanInteractWith(npcGuid, UNIT_NPC_FLAG_VAULTKEEPER);
    if (!unit)
    {
        TC_LOG_DEBUG("network", "WORLD: HandleVoidStorageTransfer - Unit (GUID: %u) not found or player can't interact with it.", npcGuid.GetCounter());
        return;
    }

    if (!player->IsVoidStorageUnlocked())
    {
        TC_LOG_DEBUG("network", "WORLD: HandleVoidStorageTransfer - Player (GUID: %u, name: %s) queried void storage without unlocking it.",
                       player->GetGUID().GetCounter(), player->GetName().c_str());
        return;
    }

    if (depositGuids.size() > player->GetNumOfVoidStorageFreeSlots())
    {
        SendVoidStorageTransferResult(VOID_TRANSFER_ERROR_FULL);
        return;
    }

    uint32 freeBagSlots = 0;
    if (withdrawGuids.size() != 0)
    {
        // make this a Player function
        for (uint8 i = INVENTORY_SLOT_BAG_START; i < INVENTORY_SLOT_BAG_END; i++)
            if (Bag* bag = player->GetBagByPos(i))
                freeBagSlots += bag->GetFreeSlots();
        for (uint8 i = INVENTORY_SLOT_ITEM_START; i < INVENTORY_SLOT_ITEM_END; i++)
            if (!player->GetItemByPos(INVENTORY_SLOT_BAG_0, i))
                ++freeBagSlots;
    }

    if (withdrawGuids.size() > freeBagSlots)
    {
        SendVoidStorageTransferResult(VOID_TRANSFER_ERROR_INVENTORY_FULL);
        return;
    }

    if (!player->HasEnoughMoney(uint64(depositGuids.size() * VOID_STORAGE_STORE_ITEM)))
    {
        SendVoidStorageTransferResult(VOID_TRANSFER_ERROR_NOT_ENOUGH_MONEY);
        return;
    }

    std::pair<VoidStorageItem, uint8> depositItems[VOID_STORAGE_MAX_DEPOSIT];
    uint8 depositCount = 0;
    for (std::vector<ObjectGuid>::iterator itr = depositGuids.begin(); itr != depositGuids.end(); ++itr)
    {
        Item* item = player->GetItemByGuid(*itr);
        if (!item)
        {
            TC_LOG_DEBUG("network", "WORLD: HandleVoidStorageTransfer - Player (GUID: %u, name: %s) wants to deposit an invalid item (item guid: %" PRIu64 ").",
                           player->GetGUID().GetCounter(), player->GetName().c_str(), uint64(*itr));
            continue;
        }

        VoidStorageItem itemVS(sObjectMgr->GenerateVoidStorageItemId(), item->GetEntry(),
                               item->GetUInt64Value(ITEM_FIELD_CREATOR), item->GetItemRandomPropertyId(),
                               item->GetItemSuffixFactor());

        uint8 slot = player->AddVoidStorageItem(itemVS);

        depositItems[depositCount++] = std::make_pair(itemVS, slot);

        player->DestroyItem(item->GetBagSlot(), item->GetSlot(), true);
    }

    int64 cost = depositCount * VOID_STORAGE_STORE_ITEM;

    player->ModifyMoney(-cost);

    VoidStorageItem withdrawItems[VOID_STORAGE_MAX_WITHDRAW];
    uint8 withdrawCount = 0;
    for (std::vector<ObjectGuid>::iterator itr = withdrawGuids.begin(); itr != withdrawGuids.end(); ++itr)
    {
        uint8 slot;
        VoidStorageItem* itemVS = player->GetVoidStorageItem(*itr, slot);
        if (!itemVS)
        {
            TC_LOG_DEBUG("network", "WORLD: HandleVoidStorageTransfer - Player (GUID: %u, name: %s) tried to withdraw an invalid item (guid: %" PRIu64 ")",
                           player->GetGUID().GetCounter(), player->GetName().c_str(), uint64(*itr));
            continue;
        }

        ItemPosCountVec dest;
        InventoryResult msg = player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, itemVS->Entry, 1);
        if (msg != EQUIP_ERR_OK)
        {
            SendVoidStorageTransferResult(VOID_TRANSFER_ERROR_INVENTORY_FULL);
            TC_LOG_DEBUG("network", "WORLD: HandleVoidStorageTransfer - Player (GUID: %u, name: %s) couldn't withdraw item id %" PRIu64 " because inventory was full.",
                           player->GetGUID().GetCounter(), player->GetName().c_str(), uint64(*itr));
            return;
        }

        Item* item = Item::CreateItem(itemVS->Entry, 1, player);
        if (itemVS->RandomPropertyId != 0)
            item->SetItemRandomProperties(itemVS->RandomPropertyId);

        item = player->StoreNewItem(item, dest, true);
        item->SetUInt64Value(ITEM_FIELD_CREATOR, itemVS->fullCreatorGuid());
        item->SetBinding(true);

        player->SendNewItem(item, 1, false, false, false);

        withdrawItems[withdrawCount++] = *itemVS;

        player->DeleteVoidStorageItem(slot);
    }

    WorldPacket data(SMSG_VOID_STORAGE_TRANSFER_CHANGES, ((5 + 5 + (7 + 7) * depositCount +
        7 * withdrawCount) / 8) + 7 * withdrawCount + (7 + 7 + 4 * 4) * depositCount);

    data.WriteBits(depositCount, 5);
    data.WriteBits(withdrawCount, 5);

    for (uint8 i = 0; i < depositCount; ++i)
    {
        ObjectGuid itemGuid(depositItems[i].first.ItemId);
        ObjectGuid creatorGuid = depositItems[i].first.fullCreatorGuid();
        data.WriteBit(creatorGuid.bit(7));
        data.WriteBit(itemGuid.bit(7));
        data.WriteBit(itemGuid.bit(4));
        data.WriteBit(creatorGuid.bit(6));
        data.WriteBit(creatorGuid.bit(5));
        data.WriteBit(itemGuid.bit(3));
        data.WriteBit(itemGuid.bit(5));
        data.WriteBit(creatorGuid.bit(4));
        data.WriteBit(creatorGuid.bit(2));
        data.WriteBit(creatorGuid.bit(0));
        data.WriteBit(creatorGuid.bit(3));
        data.WriteBit(creatorGuid.bit(1));
        data.WriteBit(itemGuid.bit(2));
        data.WriteBit(itemGuid.bit(0));
        data.WriteBit(itemGuid.bit(1));
        data.WriteBit(itemGuid.bit(6));
    }

    for (uint8 i = 0; i < withdrawCount; ++i)
    {
        ObjectGuid itemGuid(withdrawItems[i].ItemId);
        data.WriteBit(itemGuid.bit(1));
        data.WriteBit(itemGuid.bit(7));
        data.WriteBit(itemGuid.bit(3));
        data.WriteBit(itemGuid.bit(5));
        data.WriteBit(itemGuid.bit(6));
        data.WriteBit(itemGuid.bit(2));
        data.WriteBit(itemGuid.bit(4));
        data.WriteBit(itemGuid.bit(0));
    }

    data.FlushBits();

    for (uint8 i = 0; i < withdrawCount; ++i)
    {
        ObjectGuid itemGuid(withdrawItems[i].ItemId);
        data.WriteByteSeq(itemGuid.bit(3));
        data.WriteByteSeq(itemGuid.bit(1));
        data.WriteByteSeq(itemGuid.bit(0));
        data.WriteByteSeq(itemGuid.bit(2));
        data.WriteByteSeq(itemGuid.bit(7));
        data.WriteByteSeq(itemGuid.bit(5));
        data.WriteByteSeq(itemGuid.bit(6));
        data.WriteByteSeq(itemGuid.bit(4));
    }

    for (uint8 i = 0; i < depositCount; ++i)
    {
        ObjectGuid itemGuid(depositItems[i].first.ItemId);
        ObjectGuid creatorGuid = depositItems[i].first.fullCreatorGuid();

        data << uint32(depositItems[i].first.SuffixFactor);

        data.WriteByteSeq(itemGuid.bit(6));
        data.WriteByteSeq(itemGuid.bit(4));
        data.WriteByteSeq(creatorGuid.bit(4));
        data.WriteByteSeq(itemGuid.bit(2));
        data.WriteByteSeq(creatorGuid.bit(1));
        data.WriteByteSeq(creatorGuid.bit(3));
        data.WriteByteSeq(itemGuid.bit(3));
        data.WriteByteSeq(creatorGuid.bit(0));
        data.WriteByteSeq(itemGuid.bit(0));
        data.WriteByteSeq(creatorGuid.bit(6));
        data.WriteByteSeq(itemGuid.bit(5));
        data.WriteByteSeq(creatorGuid.bit(5));
        data.WriteByteSeq(creatorGuid.bit(7));

        data << uint32(depositItems[i].first.Entry);

        data.WriteByteSeq(itemGuid.bit(1));

        data << uint32(depositItems[i].second); // slot

        data.WriteByteSeq(creatorGuid.bit(2));
        data.WriteByteSeq(itemGuid.bit(7));

        data << uint32(depositItems[i].first.RandomPropertyId);
    }

    SendPacket(&data);

    SendVoidStorageTransferResult(VOID_TRANSFER_ERROR_NO_ERROR);
}

void WorldSession::HandleVoidSwapItem(WorldPacket& recvData)
{
    TC_LOG_DEBUG("network", "WORLD: Received CMSG_VOID_SWAP_ITEM");

    Player* player = GetPlayer();
    uint32 newSlot;
    ObjectGuid npcGuid;
    ObjectGuid itemGuid;

    recvData >> newSlot;

    npcGuid.bit(2, recvData.ReadBit());
    npcGuid.bit(4, recvData.ReadBit());
    npcGuid.bit(0, recvData.ReadBit());
    itemGuid.bit(2, recvData.ReadBit());
    itemGuid.bit(6, recvData.ReadBit());
    itemGuid.bit(5, recvData.ReadBit());
    npcGuid.bit(1, recvData.ReadBit());
    npcGuid.bit(7, recvData.ReadBit());
    itemGuid.bit(3, recvData.ReadBit());
    itemGuid.bit(7, recvData.ReadBit());
    itemGuid.bit(0, recvData.ReadBit());
    npcGuid.bit(6, recvData.ReadBit());
    npcGuid.bit(5, recvData.ReadBit());
    npcGuid.bit(3, recvData.ReadBit());
    itemGuid.bit(1, recvData.ReadBit());
    itemGuid.bit(4, recvData.ReadBit());

    recvData.ReadByteSeq(npcGuid.bit(1));
    recvData.ReadByteSeq(itemGuid.bit(3));
    recvData.ReadByteSeq(itemGuid.bit(2));
    recvData.ReadByteSeq(itemGuid.bit(4));
    recvData.ReadByteSeq(npcGuid.bit(3));
    recvData.ReadByteSeq(npcGuid.bit(0));
    recvData.ReadByteSeq(itemGuid.bit(6));
    recvData.ReadByteSeq(itemGuid.bit(1));
    recvData.ReadByteSeq(npcGuid.bit(5));
    recvData.ReadByteSeq(itemGuid.bit(5));
    recvData.ReadByteSeq(npcGuid.bit(6));
    recvData.ReadByteSeq(itemGuid.bit(0));
    recvData.ReadByteSeq(npcGuid.bit(2));
    recvData.ReadByteSeq(npcGuid.bit(7));
    recvData.ReadByteSeq(npcGuid.bit(4));
    recvData.ReadByteSeq(itemGuid.bit(7));

    Creature* unit = player->GetNPCIfCanInteractWith(npcGuid, UNIT_NPC_FLAG_VAULTKEEPER);
    if (!unit)
    {
        TC_LOG_DEBUG("network", "WORLD: HandleVoidSwapItem - Unit (GUID: %u) not found or player can't interact with it.", npcGuid.GetCounter());
        return;
    }

    if (!player->IsVoidStorageUnlocked())
    {
        TC_LOG_DEBUG("network", "WORLD: HandleVoidSwapItem - Player (GUID: %u, name: %s) queried void storage without unlocking it.", player->GetGUID().GetCounter(), player->GetName().c_str());
        return;
    }

    uint8 oldSlot;
    if (!player->GetVoidStorageItem(itemGuid, oldSlot))
    {
        TC_LOG_DEBUG("network", "WORLD: HandleVoidSwapItem - Player (GUID: %u, name: %s) requested swapping an invalid item (slot: %u, itemid: %" PRIu64 ").", player->GetGUID().GetCounter(), player->GetName().c_str(), newSlot, uint64(itemGuid));
        return;
    }

    bool usedSrcSlot = player->GetVoidStorageItem(oldSlot) != NULL; // should be always true
    bool usedDestSlot = false;

    ObjectGuid itemGuidDest;
    if (VoidStorageItem* item = player->GetVoidStorageItem(newSlot))
    {
        usedDestSlot = true;
        itemGuidDest = ObjectGuid(item->ItemId);
    }

    if (!player->SwapVoidStorageItem(oldSlot, newSlot))
    {
        SendVoidStorageTransferResult(VOID_TRANSFER_ERROR_INTERNAL_ERROR_1);
        return;
    }

    WorldPacket data(SMSG_VOID_ITEM_SWAP_RESPONSE, 1 + (usedSrcSlot + usedDestSlot) * (1 + 7 + 4));

    data.WriteBit(!usedDestSlot);
    data.WriteBit(!usedSrcSlot);

    if (usedSrcSlot)
    {
        data.WriteBit(itemGuid.bit(5));
        data.WriteBit(itemGuid.bit(2));
        data.WriteBit(itemGuid.bit(1));
        data.WriteBit(itemGuid.bit(4));
        data.WriteBit(itemGuid.bit(0));
        data.WriteBit(itemGuid.bit(6));
        data.WriteBit(itemGuid.bit(7));
        data.WriteBit(itemGuid.bit(3));
    }

    data.WriteBit(!usedDestSlot); // unk

    if (usedDestSlot)
    {
        data.WriteBit(itemGuidDest.bit(7));
        data.WriteBit(itemGuidDest.bit(3));
        data.WriteBit(itemGuidDest.bit(4));
        data.WriteBit(itemGuidDest.bit(0));
        data.WriteBit(itemGuidDest.bit(5));
        data.WriteBit(itemGuidDest.bit(1));
        data.WriteBit(itemGuidDest.bit(2));
        data.WriteBit(itemGuidDest.bit(6));
    }

    data.WriteBit(!usedSrcSlot); // unk

    data.FlushBits();

    if (usedDestSlot)
    {
        data.WriteByteSeq(itemGuidDest.bit(4));
        data.WriteByteSeq(itemGuidDest.bit(6));
        data.WriteByteSeq(itemGuidDest.bit(5));
        data.WriteByteSeq(itemGuidDest.bit(2));
        data.WriteByteSeq(itemGuidDest.bit(3));
        data.WriteByteSeq(itemGuidDest.bit(1));
        data.WriteByteSeq(itemGuidDest.bit(7));
        data.WriteByteSeq(itemGuidDest.bit(0));
    }

    if (usedSrcSlot)
    {
        data.WriteByteSeq(itemGuid.bit(6));
        data.WriteByteSeq(itemGuid.bit(3));
        data.WriteByteSeq(itemGuid.bit(5));
        data.WriteByteSeq(itemGuid.bit(0));
        data.WriteByteSeq(itemGuid.bit(1));
        data.WriteByteSeq(itemGuid.bit(2));
        data.WriteByteSeq(itemGuid.bit(4));
        data.WriteByteSeq(itemGuid.bit(7));
    }

    if (usedDestSlot)
        data << uint32(oldSlot);

    if (usedSrcSlot)
        data << uint32(newSlot);

    SendPacket(&data);
}

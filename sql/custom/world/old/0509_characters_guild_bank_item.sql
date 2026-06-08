ALTER TABLE `guild_bank_item`
  DROP PRIMARY KEY,
  DROP INDEX `idx_item_guid`,
  ADD PRIMARY KEY (`item_guid`),
  ADD INDEX `idx_guildid` (`guildid`);

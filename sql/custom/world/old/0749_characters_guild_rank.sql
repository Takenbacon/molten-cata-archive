-- Create new column
ALTER TABLE `guild_rank` ADD COLUMN `order` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0' AFTER `BankMoneyPerDay`;

-- Update column with current rank id
UPDATE `guild_rank` SET `order` = `rid`;
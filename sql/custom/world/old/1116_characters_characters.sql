ALTER TABLE `characters`
ADD COLUMN `is_merged` SMALLINT(6) NOT NULL DEFAULT 1 AFTER `deleteDate`;

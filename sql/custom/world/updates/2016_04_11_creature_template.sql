ALTER TABLE `creature_template`
    ADD COLUMN `leash_range` FLOAT UNSIGNED NOT NULL DEFAULT '0' AFTER `flags_extra`;
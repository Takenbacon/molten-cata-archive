ALTER TABLE `reputation_reward_rate` ADD `quest_repeatable_rate` FLOAT NOT NULL DEFAULT '1' AFTER `quest_weekly_rate`;

UPDATE `instance_template` SET `script`='instance_vault_of_archavon' WHERE `map`=624;

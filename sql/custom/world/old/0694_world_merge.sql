-- This file needs review by DB dev Added all sqls needed for scripts pressent in merge

UPDATE `creature_template` SET `ScriptName`="boss_king_dred" WHERE `entry`=27483;

UPDATE `instance_template` SET `script`="instance_drak_tharon_keep" WHERE `map`=600;
UPDATE `instance_template` SET `script`='instance_the_stockade' WHERE `map`=34;
UPDATE `instance_template` SET `script`='instance_ragefire_chasm' WHERE `map`=389;
UPDATE `instance_template` SET `script`='instance_the_underbog' WHERE `map`=546;
UPDATE `instance_template` SET `script`='instance_the_slave_pens' WHERE `map`=547;
UPDATE `instance_template` SET `script`='instance_maraudon' WHERE `map`=349;
UPDATE `instance_template` SET `script`='instance_dire_maul' WHERE `map`=429;
UPDATE `instance_template` SET `script`='instance_auchenai_crypts' WHERE `map`=558;
UPDATE `instance_template` SET `script`='instance_mana_tombs' WHERE `map`=557;

DELETE FROM `spell_script_names` WHERE `spell_id` IN (33923, 38796, 33666, 38795, 39365);
INSERT INTO `spell_script_names`(`spell_id`, `ScriptName`) VALUES
(33923, 'spell_murmur_sonic_boom'),
(38796, 'spell_murmur_sonic_boom'),
(33666, 'spell_murmur_sonic_boom_effect'),
(38795, 'spell_murmur_sonic_boom_effect'),
(39365, 'spell_murmur_thundering_storm');

DELETE FROM `creature_ai_scripts` WHERE `id`=1879605;

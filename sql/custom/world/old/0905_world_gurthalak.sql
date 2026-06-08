UPDATE `creature_template` SET `spell1`='52586', `ScriptName`='npc_item_tentacle_of_old_one' WHERE `entry` IN('58077', '57220', '58078');

DELETE FROM `spell_script_names` WHERE `spell_id` = '52586';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('52586', 'spell_tentacle_mindflay');

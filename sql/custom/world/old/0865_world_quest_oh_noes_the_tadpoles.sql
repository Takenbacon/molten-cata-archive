-- [c++ and SQL] [WotLK Port] [11108] Quests - Oh Noes, The Tadpoles! scripted
UPDATE `gameobject_template` SET `ScriptName` = "" WHERE `entry` = 187373;
DELETE FROM `spell_script_names` WHERE `spell_id` = 45279;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(45279, "spell_dummy_oh_noes_tadpoles");
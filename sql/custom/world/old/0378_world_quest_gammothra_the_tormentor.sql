-- [SQL] Quests - Gammothra the Tormentor scripted
UPDATE `creature_template` SET `minlevel`=71,`maxlevel`=71,`faction_A`=14,`faction_H`=14,`exp`=2 WHERE `entry`=25790;
UPDATE `creature_template` SET `AIName`='SmartAI',`ScriptName`='' WHERE `entry`=25789;
DELETE FROM `smart_scripts` WHERE `entryorguid`=25789 AND `source_type`=0;
DELETE FROM `creature_ai_scripts` WHERE `creature_id`=25789;
INSERT INTO `smart_scripts`(`entryorguid`,`event_type`,`event_param1`,`action_type`,`action_param1`,`target_type`,`comment`) VALUES
(25789,8,46012,36,25790,1,"Nepenthe-Gammothra the Tormentor - On spell hit - Update entry to Weakened Gammothra");
DELETE FROM `creature_loot_template` WHERE `item` = 34980 AND `entry` = 25789;
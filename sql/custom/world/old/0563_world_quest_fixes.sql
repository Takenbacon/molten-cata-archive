-- (9808) Diggin' For Worms
DELETE FROM `fishing_loot_template` WHERE `item` = '58787';
INSERT INTO `fishing_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('1519', '58787', '-20');

-- (9963) The Taste Test
UPDATE `creature_template` SET `ScriptName`='npc_jungle_punch_target' WHERE `entry` IN(27986, 28047, 28568);

-- (10755) Dull Carving Knife respawn time reduced
UPDATE `gameobject` SET `spawntimesecs`='120' WHERE (`id`='190208');

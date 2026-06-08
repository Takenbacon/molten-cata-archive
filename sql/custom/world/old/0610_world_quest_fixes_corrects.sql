-- (11581) Greymist Refugees will count toward Sweeping Clean the Ruins quest
UPDATE `creature_template` SET `KillCredit1`='34344' WHERE (`entry`='34339');

-- (11587) Ursius
DELETE FROM `creature` WHERE `id` = '10806';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`) VALUES ('513', '10806', '1', '1', '1', '26323', '0', '7120.52', '-4662.22', '638.687', '1.43117', '300', '0', '0', '4906', '0', '0');

-- [Implex's report] Fixed respawn time of gameobject for Hatching a Plan quest
UPDATE `gameobject` SET `spawntimesecs`='120' WHERE (`id`='188133');
UPDATE `gameobject` SET `spawntimesecs`='120' WHERE (`id`='192933');
UPDATE `gameobject` SET `spawntimesecs`='120' WHERE (`id`='192932');
UPDATE `fishing_loot_template` SET `ChanceOrQuestChance`='-40' WHERE (`entry`='223') AND (`item`='69964');
UPDATE `fishing_loot_template` SET `ChanceOrQuestChance`='-40' WHERE (`entry`='223') AND (`item`='69967');
UPDATE `fishing_loot_template` SET `ChanceOrQuestChance`='-42' WHERE (`entry`='814') AND (`item`='58951');

-- [Implex's report] 11) Unable to get Spirit Bends while doing quest http://cata.openwow.com/quest=28522
UPDATE `conditions` SET `ConditionValue1`='28522' WHERE (`SourceTypeOrReferenceId`='1') AND (`SourceEntry`='21383') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='8') AND (`ConditionTarget`='0') AND (`ConditionValue1`='8464') AND (`ConditionValue2`='0') AND (`ConditionValue3`='0');

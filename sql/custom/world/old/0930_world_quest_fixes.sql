-- What Came First, the Drake or the Egg?
DELETE FROM `creature_loot_template` WHERE (`entry`='20021') AND (`item`='30743');
DELETE FROM `creature_loot_template` WHERE (`entry`='20021') AND (`item`='30782');
DELETE FROM `creature_loot_template` WHERE (`entry`='20021') AND (`item`='30783');

-- Gambling Debt, Jack Likes His Drink, Dead Man's Debt
UPDATE `quest_template` SET `RequiredRaces`='0' WHERE `Id` IN('11464', '11466', '11467');

-- Winterhoof Brave quest-line requirements
UPDATE `quest_template` SET `PrevQuestId`='11256', `NextQuestId`='11261' WHERE `ExclusiveGroup` = '-11257';

-- Bloodgem Crystals
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='23' WHERE (`entry`='18855') AND (`item`='28452');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='1') AND (`SourceGroup`='18855') AND (`SourceEntry`='28452');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('1', '18855', '28452', '9', '10204', 'Raufen - Drop Bloodgem Shard only on quest');

-- Belmara's Tome, Cohlien's Cap, Luminrath's Mantle, Dathric's Blade
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='100' WHERE (`entry`='19543') AND (`item`='29233');
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='100' WHERE (`entry`='19544') AND (`item`='29235');
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='100' WHERE (`entry`='19545') AND (`item`='29236');
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='100' WHERE (`entry`='19546') AND (`item`='29234');

-- Grulloc Has Two Skulls
UPDATE `quest_template` SET `PrevQuestId`='10983' WHERE `ExclusiveGroup` = '-10995';

-- Ogre Heaven
UPDATE `quest_template` SET `PrevQuestId`='11000' WHERE (`Id`='11009');

-- Exorcising the Trees, Spirit Calling
DELETE FROM `disables` WHERE (`sourceType`='1') AND `entry` IN('10830', '10853');

-- Silkwing Cocoons
UPDATE `quest_template` SET `SpecialFlags`='0' WHERE (`Id`='10617');

-- Coward Delivery... Under 30 Minutes or it's Free
UPDATE `quest_template` SET `SourceSpellId`='45975' WHERE (`Id`='11711');

-- A Lesson in Fear
DELETE FROM `smart_scripts` WHERE (`entryorguid`='24161') AND (`source_type`='0') AND (`id`='2') AND (`link`='0');
DELETE FROM `smart_scripts` WHERE (`source_type`='0') AND (`id`='1') AND (`link`='0') AND `entryorguid` IN('24162', '24016');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('24161', '2', '8', '43178', '33', '24166', '7', 'Raufen - On Spell Hit - Give KC'),
('24016', '1', '8', '43178', '33', '24165', '7', 'Raufen - On Spell Hit - Give KC'),
('24162', '1', '8', '43178', '33', '24167', '7', 'Raufen - On Spell Hit - Give KC');

UPDATE `conditions` SET `ElseGroup`='0' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='43178') AND (`SourceId`='0') AND (`ElseGroup`='108');
UPDATE `conditions` SET `ElseGroup`='1' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='43178') AND (`SourceId`='0') AND (`ElseGroup`='109');
UPDATE `conditions` SET `ElseGroup`='2' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='43178') AND (`SourceId`='0') AND (`ElseGroup`='110');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='43178') AND (`SourceId`='0') AND (`ConditionTypeOrReference`='36');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
('17', '0', '43178', '0', '0', '36', '1', '0', '0', '0', '1', '0', '0', '', 'Raufen - Require dead target'),
('17', '0', '43178', '0', '1', '36', '1', '0', '0', '0', '1', '0', '0', '', 'Raufen - Require dead target'),
('17', '0', '43178', '0', '2', '36', '1', '0', '0', '0', '1', '0', '0', '', 'Raufen - Require dead target');

-- Rare Earth
UPDATE `gameobject_template` SET `flags`='4', `data0`='1802', `data1`='25621' WHERE `entry` IN('191844', '191845');

DELETE FROM `gameobject_loot_template` WHERE `item` = '41614';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES ('25621', '41614', '-100', '1', '0', '1', '1');

UPDATE `gameobject` SET `spawntimesecs`='180' WHERE `id`  IN('191844', '191845');

-- Lieutenant Paval Reethe, Return to Sage Palerunner, Return to Vestia
DELETE FROM `gameobject_queststarter` WHERE `id` IN('21042', '203134');
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES
('21042', '27260'),
('21042', '27263'),
('203134', '25645'),
('203134', '26401');

-- Hazewood Bush for Vial of Visions
UPDATE `gameobject` SET `spawntimesecs`='180' WHERE (`id`='188600');

-- Overseer's Orders
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='100' WHERE (`entry`='32863') AND (`item`='44979');

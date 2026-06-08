-- [Bug 3533] Quests - Lifting the Veil scripted
SET @ENTRY_RHEA := 46654;
SET @ENTRY_NYXONDRA := 46658;
SET @GO_EGG := 206321;
SET @QUEST := 27770;
UPDATE `creature_template` SET `gossip_menu_id` = '12148', `mindmg` = '550', `maxdmg` = '950', `attackpower` = '36', `dmg_multiplier` = '7', `baseattacktime` = '2000', `unit_flags` = '32768', `AIName` = 'SmartAI' WHERE `entry` = @ENTRY_RHEA;
UPDATE `creature_template` SET `faction_A` = '103', `faction_H` = '103', `mindmg` = '66', `maxdmg` = '99', `attackpower` = '25', `baseattacktime` = '2000', `unit_flags` = '559104', `spell1` = '8873', `AIName` = 'SmartAI' WHERE `entry` = @ENTRY_NYXONDRA;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@ENTRY_RHEA, @ENTRY_NYXONDRA);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@ENTRY_RHEA, '0', '0', '1', '19', '0', '100', '0', @QUEST, '0', '0', '0', '33', @ENTRY_NYXONDRA, '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Rhea - On Quest Accept - KC"),
(@ENTRY_RHEA, '0', '1', '2', '61', '0', '100', '0', '0', '0', '0', '0', '12', @ENTRY_NYXONDRA, '3', '300000', '0', '0', '0', '8', '0', '0', '0', '-7014.23', '-3922.77', '263.972', '5.37791', "Nepenthe-Rhea - On Quest Accept - Summon Nyxondra"),
(@ENTRY_RHEA, '0', '2', '3', '61', '0', '100', '0', '0', '0', '0', '0', '50', @GO_EGG, '300000', '0', '0', '0', '0', '8', '0', '0', '0', '-7015.33', '-3921.41', '263.889', '0', "Nepenthe-Rhea - On Quest Accept - Summon Nyxondra's Egg"),
(@ENTRY_RHEA, '0', '3', '4', '61', '0', '100', '0', '0', '0', '0', '0', '50', @GO_EGG, '300000', '0', '0', '0', '0', '8', '0', '0', '0', '-7014.79', '-3927.26', '263.889', '0', "Nepenthe-Rhea - On Quest Accept - Summon Nyxondra's Egg"),
(@ENTRY_RHEA, '0', '4', '5', '61', '0', '100', '0', '0', '0', '0', '0', '50', @GO_EGG, '300000', '0', '0', '0', '0', '8', '0', '0', '0', '-7015.36', '-3923.74', '263.889', '0', "Nepenthe-Rhea - On Quest Accept - Summon Nyxondra's Egg"),
(@ENTRY_RHEA, '0', '5', '6', '61', '0', '100', '0', '0', '0', '0', '0', '50', @GO_EGG, '300000', '0', '0', '0', '0', '8', '0', '0', '0', '-7014.44', '-3922.8', '263.889', '0', "Nepenthe-Rhea - On Quest Accept - Summon Nyxondra's Egg"),
(@ENTRY_RHEA, '0', '6', '7', '61', '0', '100', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Rhea - On Quest Accept - Say Line 0"),
(@ENTRY_RHEA, '0', '7', '0', '61', '0', '100', '0', '0', '0', '0', '0', '1', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Rhea - On Quest Accept - Say Emote 1"),
(@ENTRY_NYXONDRA, '0', '0', '0', '54', '0', '100', '0', '0', '0', '0', '0', '42', '0', '5', '0', '0', '0', '0', '2', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Nyxondra - Just Summoned - Set Invincibility HP Level"),
(@ENTRY_NYXONDRA, '0', '1', '0', '1', '0', '100', '0', '6000', '7000', '15000', '16000', '11', '8873', '0', '0', '0', '0', '0', '2', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Nyxondra - IC - Cast Flame Breath"),
(@ENTRY_NYXONDRA, '0', '2', '3', '2', '0', '100', '0', '1', '5', '120000', '120000', '1', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Nyxondra - On Submission - Say Line 0"),
(@ENTRY_NYXONDRA, '0', '3', '0', '61', '0', '100', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Nyxondra - On Submission - Say Line 0");
DELETE FROM `creature_text` WHERE `entry` IN (@ENTRY_RHEA, @ENTRY_NYXONDRA);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@ENTRY_RHEA, '0', '0', "I will now remove the fog from your eyes. Behold, our captive.", '12', '0', '100', '0', '0', '0', "Rhea"),
(@ENTRY_RHEA, '1', '0', "To the south, Nyxondra appears beneath a glowing red bubble!", '16', '0', '100', '0', '0', '0', "Rhea"),
(@ENTRY_NYXONDRA, '0', '0', "My kin won't forget what you've done! We will rage, mortals!", '14', '0', '100', '0', '0', '0', "Nyxondra");
DELETE FROM `creature_template_aura` WHERE `entry`=@ENTRY_NYXONDRA;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@ENTRY_NYXONDRA, '87169'); -- Nyxondra's Prison
DELETE FROM `creature_template_emote` WHERE `entry`=@ENTRY_NYXONDRA;
INSERT INTO `creature_template_emote` (`entry`, `emote`) VALUES
(@ENTRY_NYXONDRA, '13'); -- todo - make it sleep
UPDATE `quest_template` SET `RequestItemsText` = 'You are certainly impatient, $N.' WHERE `Id` = '27770';
DELETE FROM `creature` WHERE `guid` = '8179' AND `id` = '2725';

-- Quests - Third Sample: Implanted Eggs fixed
DELETE FROM `gameobject_loot_template` WHERE `item` = '62393';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `mincountOrRef`, `maxcount`) VALUES
('206321','62393','-100','1','1');
UPDATE `gameobject_template` SET `data0` = '93' WHERE `entry` = '206321';
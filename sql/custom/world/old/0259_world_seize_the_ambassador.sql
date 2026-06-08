-- Exploits - Sturdy Manacles will only be usable on Ambassador Slaghammer
-- Quests - Seize the Ambassador scripted
SET @ENTRY_SLAGHAMMER := 42146;
SET @ENTRY_SLAGHAMMER_ARRESTED := 42153;
SET @SPELL_MANACLES := 78628;
SET @SPELL_COSMETIC_CHAINS := 45631;
SET @SPELL_KC := 78642;
DELETE FROM `spell_target_position` WHERE `id` = @SPELL_MANACLES;
INSERT INTO `spell_target_position` (`id`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(@SPELL_MANACLES, '0', '-4797.24', '-1003.05', '510.895', '0');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '17' AND `SourceEntry` = @SPELL_MANACLES;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
('17', '0', @SPELL_MANACLES, '0', '0', '31', '1', '3', @ENTRY_SLAGHAMMER, '0', '0', '0', '', "Sturdy Manacles target Ambassador Slaghammer");
UPDATE `creature` SET `spawntimesecs` = '90' WHERE `id` = @ENTRY_SLAGHAMMER;
UPDATE `creature_template` SET `minlevel` = '10', `maxlevel` = '10', `faction_A` = '734', `faction_H` = '734', `mindmg` = '10', `maxdmg` = '15', `attackpower` = '4', `baseattacktime` = '2000', `AIName` = 'SmartAI' WHERE `entry` IN (@ENTRY_SLAGHAMMER, @ENTRY_SLAGHAMMER_ARRESTED);
UPDATE `creature_model_info` SET `modelid_other_gender` = '0' WHERE `modelid` = '8826';
DELETE FROM `creature_template_aura` WHERE `entry` = @ENTRY_SLAGHAMMER_ARRESTED;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@ENTRY_SLAGHAMMER_ARRESTED, @SPELL_COSMETIC_CHAINS);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@ENTRY_SLAGHAMMER, @ENTRY_SLAGHAMMER_ARRESTED) AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@ENTRY_SLAGHAMMER, '0', '0', '0', '8', '0', '100', '0', @SPELL_MANACLES, '0', '0', '0', '41', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Ambassador Slaghammer - On Spellhit Despawn"),
(@ENTRY_SLAGHAMMER_ARRESTED, '0', '0', '0', '1', '0', '100', '0', '3000', '3000', '320000', '320000', '1', '0', '0', '0', '0', '0', '0', '23', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Ambassador Slaghammer Arrested - OOC Say Line 0"),
/*(@ENTRY_SLAGHAMMER_ARRESTED, '0', '0', '0', '1', '0', '100', '0', '6000', '6000', '320000', '320000', '29', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Ambassador Slaghammer Arrested - OOC Follow player"),
(@ENTRY_SLAGHAMMER_ARRESTED, '0', '0', '0', '1', '0', '100', '0', '3000', '3000', '320000', '320000', '1', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Ambassador Slaghammer Arrested - On waypoint a set data 1 Ironforge Guard 1"),
(@ENTRY_SLAGHAMMER_ARRESTED, '0', '0', '0', '1', '0', '100', '0', '3000', '3000', '320000', '320000', '1', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Ambassador Slaghammer Arrested - On waypoint b set data 2 Ironforge Guard 2"),
(@ENTRY_SLAGHAMMER_ARRESTED, '0', '0', '0', '1', '0', '100', '0', '3000', '3000', '320000', '320000', '1', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Ambassador Slaghammer Arrested - On waypoint c set data 3 Moira Thaurissan"),
(@ENTRY_SLAGHAMMER_ARRESTED, '0', '0', '0', '1', '0', '100', '0', '3000', '3000', '320000', '320000', '1', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Ambassador Slaghammer Arrested - On data set 1 Say Line 1"),
(@ENTRY_SLAGHAMMER_ARRESTED, '0', '0', '0', '1', '0', '100', '0', '3000', '3000', '320000', '320000', '1', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Ambassador Slaghammer Arrested - On waypoint d set data 4 Ironforge Guard 2"),
(@ENTRY_SLAGHAMMER_ARRESTED, '0', '0', '0', '1', '0', '100', '0', '3000', '3000', '320000', '320000', '1', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Ambassador Slaghammer Arrested - Ironforge Guard 2 go to point"),
(@ENTRY_SLAGHAMMER_ARRESTED, '0', '0', '0', '1', '0', '100', '0', '3000', '3000', '320000', '320000', '1', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Ambassador Slaghammer Arrested - Ironforge Guard 2 say Line 1"),
(@ENTRY_SLAGHAMMER_ARRESTED, '0', '0', '0', '1', '0', '100', '0', '3000', '3000', '320000', '320000', '1', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Ambassador Slaghammer Arrested - Ironforge Guard 2 go home"),
(@ENTRY_SLAGHAMMER_ARRESTED, '0', '0', '0', '1', '0', '100', '0', '3000', '3000', '320000', '320000', '1', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Ambassador Slaghammer Arrested - Follow Ironforge Guard 2"),
(@ENTRY_SLAGHAMMER_ARRESTED, '0', '0', '0', '1', '0', '100', '0', '3000', '3000', '320000', '320000', '1', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Ambassador Slaghammer Arrested - Delayed despawn"),*/
(@ENTRY_SLAGHAMMER_ARRESTED, '0', '1', '0', '1', '0', '100', '0', '6000', '6000', '320000', '320000', '11', @SPELL_KC, '0', '0', '0', '0', '0', '23', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Ambassador Slaghammer Arrested - Quest complete");
DELETE FROM `creature_text` WHERE `entry` = @ENTRY_SLAGHAMMER_ARRESTED;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(@ENTRY_SLAGHAMMER_ARRESTED, '0', '0', "I go willingly, $c. My purpose in my master's plan is fulfilled.", '12', '0', '100', '0', '0', '0', 'Ambassador Slaghammer Arrested'),
(@ENTRY_SLAGHAMMER_ARRESTED, '1', '0', "Do as you will with me. I am not afraid. That halfbreed runt will never be my emperor! Long live Twilight's Hammer!", '12', '0', '100', '0', '0', '0', 'Ambassador Slaghammer Arrested');

/*TODO
When you use the quest item on Ambassador Slaghammer:

Ambassador Slaghammer says: I go willingly, mage. My purpose in my master's plan is fulfilled.

When you bring him to the High Seat:

Ironforge Guard says: Glad to see that Dark Iron scum is finally getting what he deserves!
Ironforge Guard says: Quiet! Moira's in a foul mood and if she hears you, she'll have your head...

After Ambassador Slaghammer walks in:

Moira Thaurissan says: If we were in Shadowforge City, I would have you tossed into the Ring of Law for your transgressions, Ambassador. The darkest dungeons of Ironforge will have to do for now.
Ambassador Slaghammer says: Do as you will with me. I am not afraid. That halfbreed runt will never be my emperor! Long live Twilight's Hammer!

A guard then walks over from the side:

Ironforge Guard says: I'll escort you to your new 'accomodations', Your Excellency.

And escorts him off to the side before despawning.*/
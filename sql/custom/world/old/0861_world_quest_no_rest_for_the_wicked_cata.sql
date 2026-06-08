-- [SQL] [12972] Quests - No Rest For The Wicked scripted
SET @NPC_ALUMETH_SUMMON_BUNNY := 32347;
SET @NPC_ALUMETH := 32300;
SET @GO_ALUMETH_SOULSTONE := 300241;
SET @SPELL_ALUMETHS_REMAINS := 60831;
SET @SPELL_PING_ALUMETH_SUMMON_BUNNY := 60834;
UPDATE `creature_template` SET `AIName` = "SmartAI", `unit_flags` = 4, `flags_extra` = 128 WHERE `entry` = @NPC_ALUMETH_SUMMON_BUNNY;
UPDATE `creature_template` SET `AIName` = "SmartAI", `faction_A` = 21, `faction_H` = 21, `unit_flags` = 768 WHERE `entry` = @NPC_ALUMETH;
DELETE FROM `creature` WHERE `id` = @NPC_ALUMETH;
UPDATE `creature` SET `spawndist` = 0, `MovementType` = 0, `modelid` = 11686 WHERE `id` = @NPC_ALUMETH_SUMMON_BUNNY;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (@NPC_ALUMETH_SUMMON_BUNNY, @NPC_ALUMETH);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_ALUMETH_SUMMON_BUNNY, @NPC_ALUMETH) AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_ALUMETH*100 AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@NPC_ALUMETH_SUMMON_BUNNY, 0, 0, 0, 8, 0, 100, 0, @SPELL_PING_ALUMETH_SUMMON_BUNNY, 0, 90000, 90000, 12, @NPC_ALUMETH, 1, 160000, 0, 0, 0, 8, 0, 0, 0, 8219.157, 2187.093, 499.8201, 3.106686, "Nepenthe-Alumeth Summon Bunny - On Spellhit - Summon Alumeth the Ascended"),
(@NPC_ALUMETH, 0, 0, 0, 1, 0, 100, 1, 1000, 1000, 120000, 120000, 80, @NPC_ALUMETH*100, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Alumeth the Ascended - On Spawn - Run Script"),
(@NPC_ALUMETH*100, 9, 0, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Alumeth the Ascended - On Script - Say Line 0"),
(@NPC_ALUMETH*100, 9, 1, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Alumeth the Ascended - On Script - Say Line 1"),
(@NPC_ALUMETH*100, 9, 2, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Alumeth the Ascended - On Script - Say Line 2"),
(@NPC_ALUMETH*100, 9, 3, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Alumeth the Ascended - On Script - Say Line 3"),
(@NPC_ALUMETH*100, 9, 4, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Alumeth the Ascended - On Script - Say Line 4"),
(@NPC_ALUMETH*100, 9, 5, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Alumeth the Ascended - On Script - Say Line 5"),
(@NPC_ALUMETH*100, 9, 6, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 19, 768, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Alumeth the Ascended - On Script - Remove Unattackable Flag"),
(@NPC_ALUMETH*100, 9, 7, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 49, 0, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Alumeth the Ascended - On Script - Attack Start"),
(@NPC_ALUMETH, 0, 1, 0, 0, 0, 100, 0, 8000, 9000, 8000, 9000, 11, 60472, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Alumeth the Ascended - IC - Cast Mind Flay"),
(@NPC_ALUMETH, 0, 2, 0, 0, 0, 100, 0, 8000, 10000, 8000, 10000, 11, 34322, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Alumeth the Ascended - IC - Cast Psychic Scream"),
(@NPC_ALUMETH, 0, 3, 0, 0, 0, 100, 0, 9000, 12000, 9000, 12000, 11, 37978, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Alumeth the Ascended - IC - Cast Renew"),
(@NPC_ALUMETH, 0, 4, 0, 0, 0, 100, 0, 7000, 10000, 7000, 10000, 11, 34942, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Alumeth the Ascended - IC - Cast Shadow Word: Pain"),
(@NPC_ALUMETH, 0, 5, 0, 5, 0, 100, 0, 20000, 20000, 1, 0, 1, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Alumeth the Ascended - On Player Kill - Say Line 6"),
(@NPC_ALUMETH, 0, 6, 0, 6, 0, 100, 0, 0, 0, 0, 0, 1, 7, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Alumeth the Ascended - On Death - Say Line 7");
DELETE FROM `creature_text` WHERE `entry` = @NPC_ALUMETH;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_ALUMETH, 0, 0, "Too soon... too sooon....", 12, 0, 100, 0, 0, 0, "Alumeth the Ascended"),
(@NPC_ALUMETH, 1, 0, "Who dares awaken me before the quickening?!", 12, 0, 100, 0, 0, 0, "Alumeth the Ascended"),
(@NPC_ALUMETH, 2, 0, "I shall not be stopped!", 12, 0, 100, 0, 0, 0, "Alumeth the Ascended"),
(@NPC_ALUMETH, 3, 0, "Put down your arms fools... you are too late!", 12, 0, 100, 0, 0, 0, "Alumeth the Ascended"),
(@NPC_ALUMETH, 4, 0, "You should not have interfered...", 12, 0, 100, 0, 0, 0, "Alumeth the Ascended"),
(@NPC_ALUMETH, 5, 0, "You are no match for me!", 12, 0, 100, 0, 0, 0, "Alumeth the Ascended"),
(@NPC_ALUMETH, 6, 0, "Come, join my minions. Serve me as I serve the Lich King!", 12, 0, 100, 0, 0, 0, "Alumeth the Ascended"),
(@NPC_ALUMETH, 7, 0, "My destiny is to serve the Lich King!", 12, 0, 100, 0, 0, 0, "Alumeth the Ascended");
UPDATE `gameobject_template` SET `data1` = 25, `WDBVerified` = 1 WHERE `entry` = @GO_ALUMETH_SOULSTONE;
UPDATE `gameobject_template` SET `flags` = 4 WHERE `entry` BETWEEN 193943 AND 193946;
DELETE FROM `gameobject` WHERE `id` BETWEEN 193943 AND 193946 OR `id` = @GO_ALUMETH_SOULSTONE;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(62573, 193943, 571, 1, 1, 8172.78, 2277.67, 499.737, 3.12412, 0, 0, 0, 1, 120, 100, 1),
(151759, 193944, 571, 1, 1, 8145.19, 2131.56, 499.737, 1.5708, 0, 0, 0, 1, 120, 100, 1),
(61126, 193945, 571, 1, 1, 8182.36, 2130.85, 499.737, -1.58825, 0, 0, 0, 1, 120, 100, 1),
(61142, 193946, 571, 1, 1, 8216.51, 2120.83, 499.737, 1.53589, 0, 0, 0, 1, 120, 100, 1),
(99717, @GO_ALUMETH_SOULSTONE, 571, 1, 1, 8229.51, 2186.97, 505.276, 3.08487, 0, 0, 0.999598, 0.0283578, 25, 0, 1);
DELETE FROM `conditions` WHERE `SourceEntry` IN (@SPELL_ALUMETHS_REMAINS, @SPELL_PING_ALUMETH_SUMMON_BUNNY, @SPELL_ALUMETHS_REMAINS) AND `SourceTypeOrReferenceId` IN (13, 17);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(17, 0, @SPELL_ALUMETHS_REMAINS, 0, 0, 29, 0, @NPC_ALUMETH, 40, 0, 1, 0, "", "Alumeth's Remains can be used only if he is not near caster in 40 yards"),
(13, 1, @SPELL_ALUMETHS_REMAINS, 0, 0, 31, 0, 3, @NPC_ALUMETH_SUMMON_BUNNY, 0, 0, 0, "", "Alumeth's Remains can hit only summoning bunny"),
(13, 1, @SPELL_PING_ALUMETH_SUMMON_BUNNY, 0, 0, 31, 0, 3, @NPC_ALUMETH_SUMMON_BUNNY, 0, 0, 0, "", "Ping Alumeth Summon Bunny can hit only SummonBunny");
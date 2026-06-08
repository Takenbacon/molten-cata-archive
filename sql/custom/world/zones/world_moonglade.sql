-- As Hyjal Burns
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `ScriptName` = "npc_aronus", `VehicleId` = 726, `unit_flags` = 33554432 + 32768 WHERE `entry` = 39128;
UPDATE `creature_template` SET `npcflag` = 0 WHERE `entry` = 39140;
UPDATE `creature_template` SET `unit_flags` = 32768, `InhabitType` = 4 WHERE `entry` = 39867;

DELETE FROM `creature_template_bytes` WHERE `entry` = 39867;
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`)VALUES
(39867, 0, 50331648);

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 39140;
INSERT INTO `npc_spellclick_spells` VALUES
(39140, 73518, 1, 0, -1);

UPDATE `gameobject_template` SET `flags` = 16 WHERE `entry` = 202516;
DELETE FROM `gameobject` WHERE `id` = 202516;

DELETE FROM `spell_target_position` WHERE `id` = 73519;
INSERT INTO `spell_target_position` VALUES
(73519, 0, 1, 4692, -3190, 1100, 0, 0);

DELETE FROM `creature_text` WHERE `entry` IN (39128, 38806);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(39128, 0, 0, "No... it can't be. Our forward outpost has been obliterated!", 12, 0, 100, 0, 0, 20950, ''),
(39128, 1, 0, "Is it too late? I feel Deathwing's presence nearby!", 12, 0, 100, 0, 0, 20951, ''),
(39128, 2, 0, "The Firelord has risen! We must send word to the others. Let us hurry!", 12, 0, 100, 0, 0, 20952, ''),
(38806, 0, 0, "BY FIRE BE PURGED!!!!", 14, 0, 100, 0, 0, 23335, '');

DELETE FROM `waypoint_spline_data` WHERE `c_entry` = 39128;
INSERT INTO `waypoint_spline_data` VALUES
(39128, 1, 1, 7772.387, -2466.134, 500.5336),
(39128, 1, 2, 7747.400, -2509.035, 500.9175),
(39128, 2, 1, 4631.768, -3206.595, 1066.634),
(39128, 2, 2, 4608.449, -3278.080, 1066.634),
(39128, 3, 1, 4674.389, -3213.078, 1105.225),
(39128, 3, 2, 4595.177, -3160.993, 1105.225),
(39128, 3, 3, 4444.997, -3120.368, 1105.225),
(39128, 3, 4, 4356.268, -3140.339, 1079.978),
(39128, 3, 5, 4210.395, -3086.316, 1075.616),
(39128, 3, 6, 4159.675, -3025.274, 1042.256),
(39128, 3, 7, 4112.436, -3039.601, 1015.922),
(39128, 3, 8, 4065.911, -3053.733, 997.0886),
(39128, 4, 1, 4212.104, -3126.182, 1087.835),
(39128, 4, 2, 4482.061, -3015.623, 1187.483),
(39128, 4, 3, 4882.237, -3406.547, 1771.693),
(39128, 4, 4, 5114.466, -3483.545, 1755.137),
(39128, 4, 5, 5211.074, -3609.153, 1755.137),
(39128, 4, 6, 5512.352, -3793.356, 1689.859),
(39128, 4, 7, 5546.801, -3691.300, 1626.610),
(39128, 4, 8, 5536.043, -3629.820, 1570.572),
(39128, 5, 1, 5538.076, -3635.629, 1579.333),
(39128, 5, 2, 5550.722, -3665.443, 1595.752);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 18) AND `SourceEntry` = 73518;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(18, 39140, 73518, 0, 28, 25316, 0, 0, 0, '', "Aronus Spell Click Condition"),
(13, 1, 73518, 0, 31, 3, 39140, 0, 0, '', "Hyjal Intro Flight Target Condition");
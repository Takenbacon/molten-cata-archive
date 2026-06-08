-- Quests - The Farmers' Militia scripted
SET @ENTRY_MINUTEMAN := 44944;
SET @ENTRY_GARGOYLE := 44955;
SET @CGUID := 1126;
UPDATE `creature_template` SET `faction_A` = '2202', `faction_H` = '2202', `mindmg` = '49', `maxdmg` = '72', `attackpower` = '18', `dmg_multiplier` = '1.1', `baseattacktime` = '2000', `unit_class` = '2', `unit_flags` = '559104', `spell1` = '85681', `equipment_id` = @ENTRY_MINUTEMAN, `AIName` = 'SmartAI' WHERE `entry` = @ENTRY_MINUTEMAN;
UPDATE `creature_template` SET `flags_extra` = '2', `unit_flags` = `unit_flags`|'2' WHERE `entry` IN ('44452', '44462', '46004', '44466', '47866');
REPLACE INTO `creature_equip_template` (`entry`, `itemEntry1`, `itemEntry2`, `itemEntry3`) VALUES
(@ENTRY_MINUTEMAN,'3367','0','0');
UPDATE `creature_template` SET `faction_A` = '68', `faction_H` = '68', `mindmg` = '52', `maxdmg` = '78', `attackpower` = '19', `baseattacktime` = '2000', `unit_flags` = '524288', `AIName` = 'SmartAI' WHERE `entry` = '44955';
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@ENTRY_MINUTEMAN, @ENTRY_GARGOYLE);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@ENTRY_MINUTEMAN, '0', '0', '0', '0', '0', '100', '0', '6000', '7000', '15000', '16000', '11', '85681', '0', '0', '0', '0', '0', '2', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Provincial Minuteman - IC - Cast Boot Toss"),
(@ENTRY_GARGOYLE, '0', '0', '0', '1', '0', '100', '0', '20000', '20000', '0', '0', '41', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Ebon Gargoyle - OOC - Despawn");
DELETE FROM `creature` WHERE `id` = @ENTRY_MINUTEMAN;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`) VALUES
(@CGUID+0, @ENTRY_MINUTEMAN,'0','1','1','34197','0','1486.91','-1656.71','68.9119','0.223606','160','5','0','1524','1236','1'),
(@CGUID+1,@ENTRY_MINUTEMAN,'0','1','1','34196','0','1455','-1719.71','69.2286','3.69375','160','8','0','1524','1236','1'),
(@CGUID+2,@ENTRY_MINUTEMAN,'0','1','1','34197','0','1423.26','-1627.76','68.4884','5.58505','160','3','0','1524','1236','1'),
(@CGUID+3,@ENTRY_MINUTEMAN,'0','1','1','34195','0','1435.02','-1719.18','69.3693','1.09956','160','8','0','1524','1236','1'),
(@CGUID+4,@ENTRY_MINUTEMAN,'0','1','1','34195','0','1490.16','-1722.32','69.4371','1.97222','160','5','0','1524','1236','1'),
(@CGUID+5,@ENTRY_MINUTEMAN,'0','1','1','34196','0','1463.25','-1660.78','69.5095','6.03826','160','8','0','1524','1236','1'),
(@CGUID+6,@ENTRY_MINUTEMAN,'0','1','1','34195','0','1473.05','-1659.86','69.1962','0.223606','160','8','0','1524','1236','1'),
(@CGUID+7,@ENTRY_MINUTEMAN,'0','1','1','34198','0','1472.09','-1660.06','69.0831','0.225432','160','8','0','1524','1236','1'),
(@CGUID+8,@ENTRY_MINUTEMAN,'0','1','1','34196','0','1468.64','-1708.13','69.7967','5.2125','160','5','0','1524','1236','1'),
(@CGUID+9,@ENTRY_MINUTEMAN,'0','1','1','34197','0','1481.17','-1657.07','68.9119','3.55208','160','5','0','1524','1236','1'),
(@CGUID+10,@ENTRY_MINUTEMAN,'0','1','1','34196','0','1481.42','-1657.79','68.9119','3.39383','160','5','0','1524','1236','1'),
(@CGUID+11,@ENTRY_MINUTEMAN,'0','1','1','34198','0','1471.62','-1687.19','68.8854','4.90039','160','5','0','1524','1236','1'),
(@CGUID+12,@ENTRY_MINUTEMAN,'0','1','1','34196','0','1472.63','-1659.03','69.0087','0.160758','160','5','0','1524','1236','1'),
(@CGUID+13,@ENTRY_MINUTEMAN,'0','1','1','34198','0','1472','-1659.53','69.0369','0.113387','160','5','0','1524','1236','1');
UPDATE `smart_scripts` SET `action_param1`='37111', `event_param2`='10', `event_param3`='30000', `target_type` = 18, `target_param1` = 12 WHERE (`entryorguid`='37111') AND (`source_type`='0') AND (`id`='0') AND (`link`='1');
UPDATE `smart_scripts` SET `action_param1`='37110', `event_param2`='10', `event_param3`='30000', `target_type` = 18, `target_param1` = 12 WHERE (`entryorguid`='37110') AND (`source_type`='0') AND (`id`='0') AND (`link`='1');
UPDATE `smart_scripts` SET `action_param1`='37109', `event_param2`='10', `event_param3`='30000', `target_type` = 18, `target_param1` = 12 WHERE (`entryorguid`='37109') AND (`source_type`='0') AND (`id`='0') AND (`link`='1');

UPDATE creature_template SET faction = 190 WHERE entry = 706;

UPDATE `creature_template` SET `type_flags`='0', npcflag = 0 WHERE (`entry`='808');

UPDATE `creature_template` SET `VehicleId` = 581, InhabitType = 4, speed_run = 7, speed_walk = 7 WHERE entry = 37198;

SET @GUID = 3719800;
DELETE FROM waypoints WHERE entry = @GUID;
INSERT INTO `waypoints` (`entry`,`pointid`,`position_x`,`position_y`,`position_z`,`point_comment`) VALUES
(@GUID, 1, -6247.328, 299.5365, 390.266 , ""),
(@GUID, 2, -6250.934, 283.5417, 393.46  , ""),
(@GUID, 3, -6253.335, 252.7066, 403.0702, ""),
(@GUID, 4, -6257.292, 217.4167, 424.3807, ""),
(@GUID, 5, -6224.200, 159.9861, 447.0882, ""),
(@GUID, 6, -6133.597, 164.3177, 491.0316, ""),
(@GUID, 7, -6084.236, 183.3750, 508.5401, ""),
(@GUID, 8, -6020.382, 179.5052, 521.5396, ""),
(@GUID, 9, -5973.592, 161.7396, 521.5396, ""),
(@GUID, 10, -5953.665, 151.6111, 514.5687, ""),
(@GUID, 11, -5911.031, 146.4462, 482.1806, ""),
(@GUID, 12, -5886.389, 124.1250, 445.6252, ""),
(@GUID, 13, -5852.080, 55.80903, 406.7922, ""),
(@GUID, 14, -5880.707, 12.59028, 406.7922, ""),
(@GUID, 15, -5927.887, -74.02257, 406.7922, ""),
(@GUID, 16, -5988.436, -152.0174, 425.6251, ""),
(@GUID, 17, -6015.274, -279.4670, 449.528 , ""),
(@GUID, 18, -5936.465, -454.1875, 449.528 , ""),
(@GUID, 19, -5862.575, -468.0504, 444.3899, ""),
(@GUID, 20, -5783.508, -458.6042, 432.5026, ""),
(@GUID, 21, -5652.707, -463.4427, 415.0308, ""),
(@GUID, 22, -5603.897, -466.3438, 409.8931, ""),
(@GUID, 23, -5566.957, -472.5642, 399.0056, "");

-- Milo's Gyro SAI
SET @ENTRY := 37198;
UPDATE `creature_template` SET `AIName`="SmartAI" WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,1,0,100,1,2000,2000,0,0,53,0,@ENTRY*100+00,0,0,1000,0,0,0,0,0,0,0,0,0,"Milo's Gyro - Out of Combat - Start Waypoint (No Repeat)");

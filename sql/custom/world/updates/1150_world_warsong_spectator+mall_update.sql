INSERT INTO `creature_template` VALUES (80012, 0, 0, 0, 0, 0, 28761, 0, 0, 0, 'Arena Spectator', 'Warmane', NULL, 1, 85, 85, 0, 0, 35, 35, 1, 1, 1.14286, 1, 3, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 3, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 'npc_arenaspectate', 1);

UPDATE `creature_template` SET `scale`=1, `dynamicflags`=8 WHERE  `entry`=80012;
UPDATE `creature_template` SET `dynamicflags`=8 WHERE  `entry`=54441;
UPDATE `creature_template` SET `dynamicflags`=8 WHERE  `entry`=54471;

INSERT INTO `game_event_creature` VALUES 
(133, 330768),
(133, 329277),
(133, 330798),
(133, 330799),
(133, 330765),
(133, 330771),
(133, 330795),
(133, 330794);

INSERT INTO `game_event_gameobject` VALUES 
(133, 68264),
(133, 68208),
(133, 68229),
(133, 108143);


INSERT INTO `creature` VALUES 
(330768, 26765, 0, 1, 3969, 0, 0, -8995.716, 496.153, 96.817, 5.475, 300, 0, 0, 77490, 0, 0, 0, 0, 0, 0),
(329277, 54441, 0, 1, 3969, 0, 1, -8995.716, 496.153, 100.737, 5.475, 300, 0, 0, 232470, 29091, 0, 0, 0, 0, 0),
(330798, 26765, 0, 1, 3969, 0, 0, -8982.066, 489.703, 96.743, 2.237, 300, 0, 0, 77490, 0, 0, 0, 0, 0, 0),
(330799, 80012, 0, 1, 3969, 0, 0, -8982.066, 489.703, 100.600, 2.233, 300, 0, 0, 6141, 0, 0, 0, 0, 0, 0),
(330765, 26765, 1, 1, 3969, 0, 0, 1563.996, -4392.162, 16.477, 5.346, 300, 0, 0, 77490, 0, 0, 0, 0, 0, 0),
(330771, 80012, 1, 1, 3969, 0, 0, 1563.996, -4392.162, 20.327, 5.542, 300, 0, 0, 6141, 0, 0, 0, 0, 0, 0),
(330795, 26765, 1, 1, 3969, 0, 0, 1562.685, -4407.923, 16.932, 1.654, 300, 0, 0, 77490, 0, 0, 0, 0, 0, 0),
(330794, 54471, 1, 1, 3969, 0, 1, 1562.685, -4407.923, 20.586, 1.654, 300, 0, 0, 232470, 29091, 0, 0, 0, 0, 0);

INSERT INTO `gameobject` VALUES 
(68264, 188215, 0, 1, 65535, -8990.280, 500.177, 97.624, 2.233, 0, 0, 0.898612, 0.438743, 300, 0, 1, 0),
(68208, 188215, 0, 1, 65535, -8976.590, 494.160, 97.364, 5.371, 0, 0, 0.440509, -0.897748, 300, 0, 1, 0),
(68229, 188215, 1, 1, 65535, 1567.960, -4389.240, 17.288, 5.035, 0, 0, 0, 0, 300, 0, 0, 0),
(108143, 188215, 1, 1, 3969, 1562.685, -4407.923, 16.932, 1.654, 0, 0, 0.736026, 0.676953, 300, 0, 1, 0);


UPDATE `playercreateinfo_custom` SET `map`=0, `zone`=1519, `position_x`=-9035.61, `position_y`=455.989, `position_z`=93.0564, `orientation`=0.693925 WHERE `race`=1;
UPDATE `playercreateinfo_custom` SET `map`=0, `zone`=1519, `position_x`=-9035.61, `position_y`=455.989, `position_z`=93.0564, `orientation`=0.693925 WHERE `race`=3;
UPDATE `playercreateinfo_custom` SET `map`=0, `zone`=1519, `position_x`=-9035.61, `position_y`=455.989, `position_z`=93.0564, `orientation`=0.693925 WHERE `race`=4;
UPDATE `playercreateinfo_custom` SET `map`=0, `zone`=1519, `position_x`=-9035.61, `position_y`=455.989, `position_z`=93.0564, `orientation`=0.693925 WHERE `race`=7;
UPDATE `playercreateinfo_custom` SET `map`=0, `zone`=1519, `position_x`=-9035.61, `position_y`=455.989, `position_z`=93.0564, `orientation`=0.693925 WHERE `race`=11;
UPDATE `playercreateinfo_custom` SET `map`=0, `zone`=1519, `position_x`=-9035.61, `position_y`=455.989, `position_z`=93.0564, `orientation`=0.693925 WHERE `race`=22;

UPDATE `playercreateinfo_custom` SET `map`=1, `zone`=1637, `position_x`=1495.75, `position_y`=-4415.83, `position_z`=23.8265, `orientation`=0.200116 WHERE  `race`=2;
UPDATE `playercreateinfo_custom` SET `map`=1, `zone`=1637, `position_x`=1495.75, `position_y`=-4415.83, `position_z`=23.8265, `orientation`=0.200116 WHERE  `race`=5;
UPDATE `playercreateinfo_custom` SET `map`=1, `zone`=1637, `position_x`=1495.75, `position_y`=-4415.83, `position_z`=23.8265, `orientation`=0.200116 WHERE  `race`=6;
UPDATE `playercreateinfo_custom` SET `map`=1, `zone`=1637, `position_x`=1495.75, `position_y`=-4415.83, `position_z`=23.8265, `orientation`=0.200116 WHERE  `race`=8;
UPDATE `playercreateinfo_custom` SET `map`=1, `zone`=1637, `position_x`=1495.75, `position_y`=-4415.83, `position_z`=23.8265, `orientation`=0.200116 WHERE  `race`=9;
UPDATE `playercreateinfo_custom` SET `map`=1, `zone`=1637, `position_x`=1495.75, `position_y`=-4415.83, `position_z`=23.8265, `orientation`=0.200116 WHERE  `race`=11;
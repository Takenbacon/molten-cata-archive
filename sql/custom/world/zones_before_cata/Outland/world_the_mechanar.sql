/*---------------------------------------------------------------------------------------------------------------*/
/*                                                THE MECHANAR                                                   */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM creature_aura WHERE guid IN (SELECT guid FROM creature WHERE map = 554);
DELETE FROM creature_bytes WHERE guid IN (SELECT guid FROM creature WHERE map = 554);
DELETE FROM creature_emote WHERE guid IN (SELECT guid FROM creature WHERE map = 554);
DELETE FROM linked_respawn WHERE guid IN (SELECT guid FROM creature WHERE map = 554) AND linkType IN (0,1);
DELETE FROM creature_formations WHERE memberGUID IN (SELECT guid FROM creature WHERE map = 554);
DELETE FROM creature_path WHERE guid IN (SELECT guid FROM creature WHERE map = 554);
DELETE FROM waypoint_data WHERE id IN (SELECT guid FROM creature WHERE map = 554);
DELETE FROM creature WHERE map = 554;

SET @CGUID = (SELECT MAX(guid)  FROM `creature`);
SET @OGUID = (SELECT MAX(guid)  FROM `gameobject`);

INSERT INTO creature (guid, id, map, spawnMask, modelid, equipment_id, position_x, position_y, position_z, orientation, spawntimesecs, spawndist, currentwaypoint, curhealth, curmana, MovementType) VALUES
(@CGUID+1,19220, 554, 3, 0, 0, 139.207, 149.236, 25.5793, 4.76997, 86400, 0, 0, 100351, 33090, 0), 
(@CGUID+2,19219, 554, 3, 0, 0, 206.975, -12.0358, -2.19211, 1.10628, 86400, 20, 0, 121770, 0, 1), 
(@CGUID+3,20988, 554, 3, 0, 0, 130.744, -38.2621, 0.00001, 4.65141, 7200, 3, 0, 16227, 3080, 1), 
(@CGUID+4,19716, 554, 3, 0, 0, 138.912, -41.8794, 0.00001, 4.65141, 7200, 3, 0, 10142, 0, 1), 
(@CGUID+5,19716, 554, 3, 0, 0, 132.993, -42.6401, 0.00001, 4.59799, 7200, 3, 0, 10142, 0, 1), 
(@CGUID+6,20988, 554, 3, 0, 0, 132.399, 41.4444, 0.00001, 1.62857, 7200, 3, 0, 16227, 3080, 1), 
(@CGUID+7,19712, 554, 3, 0, 0, 132.006, 36.8268, 0.00001, 0.61209, 7200, 0, 0, 20958, 0, 2), 
(@CGUID+8,19716, 554, 3, 0, 0, 139.966, 50.3827, 0.00001, 1.00968, 7200, 0, 0, 10142, 0, 0), 
(@CGUID+9,19716, 554, 3, 0, 0, 152.571, 53.3062, 0.00001, 2.69436, 7200, 0, 0, 10142, 0, 0), 
(@CGUID+10,19716, 554, 3, 0, 0, 179.208, 36.3088, 0.00001, 0.21026, 7200, 0, 0, 10142, 0, 2), 
(@CGUID+11,19168, 554, 3, 0, 0, 226.314, 45.1041, 0.00001, 3.11896, 7200, 0, 0, 21636, 3080, 0), 
(@CGUID+12,19716, 554, 3, 0, 0, 192.674, 35.6178, 0.00001, 4.91706, 7200, 0, 0, 10142, 0, 0), 
(@CGUID+13,19716, 554, 3, 0, 0, 185.762, 35.8138, 0.00001, 4.74819, 7200, 0, 0, 10142, 0, 0), 
(@CGUID+14,19168, 554, 3, 0, 0, 226.281, 60.3805, 0.00001, 3.32709, 7200, 0, 0, 21636, 3080, 0), 
(@CGUID+15,19735, 554, 3, 0, 0, 226.701, 52.9194, 0.00001, 3.16593, 7200, 0, 0, 110000, 0, 2), 
(@CGUID+16,20059, 554, 3, 0, 0, 169.067, 92.3241, 0.67091, 3.19417, 7200, 0, 0, 14670, 7196, 0), 
(@CGUID+17,19510, 554, 3, 0, 0, 165.517, 85.5301, 1.73902, 3.16089, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+18,20990, 554, 3, 0, 0, 165.481, 78.1553, 1.74208, 3.23786, 7200, 0, 0, 16227, 15400, 0), 
(@CGUID+19,19166, 554, 3, 0, 0, 178.871, 71.3351, 0.00001, 6.13394, 7200, 0, 0, 38000, 0, 2), 
(@CGUID+20,19167, 554, 3, 0, 0, 119.302, 86.1098, 14.9333, 3.23967, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+21,20990, 554, 3, 0, 0, 119.445, 69.1921, 14.9252, 3.25201, 7200, 0, 0, 16227, 15400, 0), 
(@CGUID+22,20988, 554, 3, 0, 0, 106.744, 66.3604, 14.9197, 4.90259, 7200, 0, 0, 16227, 3080, 2), 
(@CGUID+23,19713, 554, 3, 0, 0, 109.545, 58.5934, 14.9387, 5.19407, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+24,19713, 554, 3, 0, 0, 112.756, 46.0594, 14.9258, 1.08247, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+25,19167, 554, 3, 0, 0, 77.8471, 64.1162, 14.9247, 3.25415, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+26,20990, 554, 3, 0, 0, 77.7226, 55.4591, 14.9247, 3.23271, 7200, 0, 0, 16227, 15400, 0), 
(@CGUID+27,20990, 554, 3, 0, 0, 37.2688, 55.0091, 0.16307, 2.63186, 7200, 0, 0, 16227, 15400, 0), 
(@CGUID+28,19167, 554, 3, 0, 0, 37.1703, 64.2859, 0.16209, 4.09117, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+29,19166, 554, 3, 0, 0, 71.5091, 59.9855, 14.6598, 3.16594, 7200, 0, 0, 38000, 0, 2), 
(@CGUID+30,19510, 554, 3, 0, 0, 29.6086, 40.4358, 0.01299, 4.74371, 7200, 0, 0, 20958, 0, 2), 
(@CGUID+31,20059, 554, 3, 0, 0, 27.6075, 42.5228, 0.00703, 4.77098, 7200, 0, 0, 14670, 7196, 2), 
(@CGUID+32,20990, 554, 3, 0, 0, 26.3614, 45.0425, 0.02181, 4.73826, 7200, 0, 0, 16227, 15400, 2), 
(@CGUID+33,20990, 554, 3, 0, 0, 30.4846, -36.9161, 0.01195, 1.58682, 7200, 0, 0, 16227, 15400, 2), 
(@CGUID+34,20059, 554, 3, 0, 0, 28.0712, -39.2305, 0.00585, 1.58136, 7200, 0, 0, 14670, 7196, 2), 
(@CGUID+35,19166, 554, 3, 0, 0, 42.6034, -26.0403, 0.00615, 3.05186, 7200, 0, 0, 38000, 0, 2), 
(@CGUID+36,19167, 554, 3, 0, 0, 26.6553, -42.0932, 0.03778, 1.61924, 7200, 0, 0, 20958, 0, 2), 
(@CGUID+37,19166, 554, 3, 0, 0, 41.7497, 30.7951, 0.00001, 3.40851, 7200, 0, 0, 38000, 0, 2), 
(@CGUID+38,19166, 554, 3, 0, 0, 30.1571, 2.99646, 0.00001, 3.32241, 7200, 0, 0, 38000, 0, 0), 
(@CGUID+39,20988, 554, 3, 0, 0, 137.894, -35.2607, 0.00001, 4.96556, 7200, 3, 0, 16227, 3080, 1), 
(@CGUID+40,19716, 554, 3, 0, 0, 134.503, 45.0332, 0.01171, 1.34583, 7200, 0, 0, 10142, 0, 0), 
(@CGUID+41,19716, 554, 3, 0, 0, 180.176, 34.4384, 0.00001, 4.32015, 7200, 0, 0, 10142, 0, 0), 
(@CGUID+42,19713, 554, 3, 0, 0, 165.657, -19.9886, 0.00661, 5.90674, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+43,19713, 554, 3, 0, 0, 174.294, -17.2342, 0.00655, 4.11996, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+44,19716, 554, 3, 0, 0, 169.563, -11.3101, 0.00457, 4.42141, 7200, 3, 0, 10142, 0, 1), 
(@CGUID+45,19716, 554, 3, 0, 0, 162.531, -15.9953, 0.00126, 5.28533, 7200, 3, 0, 10142, 0, 1), 
(@CGUID+46,19716, 554, 3, 0, 0, 108.248, 51.3544, 14.9385, 0.71333, 7200, 3, 0, 10142, 0, 1), 
(@CGUID+47,19716, 554, 3, 0, 0, 206.375, -90.4669, 0.00214, 6.07342, 7200, 3, 0, 10142, 0, 1), 
(@CGUID+48,19716, 554, 3, 0, 0, 225.204, -101.922, 0.00001, 2.84677, 7200, 0, 0, 10142, 0, 2), 
(@CGUID+49,19712, 554, 3, 0, 0, 216.103, -95.5481, 0.00057, 0.34315, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+50,19712, 554, 3, 0, 0, 214.749, -83.2338, 0.00181, 5.67208, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+51,19712, 554, 3, 0, 0, 228.388, -51.9791, 0.00088, 6.24934, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+52,19712, 554, 3, 0, 0, 223.777, -63.1491, 0.00143, 5.02413, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+53,20988, 554, 3, 0, 0, 229.604, -57.5869, 0.00661, 5.99802, 7200, 0, 0, 16227, 3080, 2), 
(@CGUID+54,20990, 554, 3, 0, 0, 168.851, -87.0757, 0.73751, 3.10463, 7200, 0, 0, 16227, 15400, 0), 
(@CGUID+55,20059, 554, 3, 0, 0, 169.253, -68.1491, 0.58347, 3.15568, 7200, 0, 0, 14670, 7196, 0), 
(@CGUID+56,19510, 554, 3, 0, 0, 165.707, -73.7111, 1.68296, 3.20281, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+57,19167, 554, 3, 0, 0, 120.647, -65.5974, 14.9243, 3.26096, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+58,20990, 554, 3, 0, 0, 120.305, -82.2617, 14.9268, 3.21152, 7200, 0, 0, 16227, 15400, 0), 
(@CGUID+59,19716, 554, 3, 0, 0, 99.9068, -77.9499, 14.9281, 4.01031, 7200, 0, 0, 10142, 0, 0), 
(@CGUID+60,19716, 554, 3, 0, 0, 92.3219, -79.1905, 14.8791, 5.08431, 7200, 0, 0, 10142, 0, 0), 
(@CGUID+61,19231, 554, 3, 0, 0, 106.649, -78.9916, 14.9273, 2.53881, 7200, 0, 0, 20958, 0, 2), 
(@CGUID+62,19712, 554, 3, 0, 0, 109.554, -55.2814, 14.9257, 0.90411, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+63,19712, 554, 3, 0, 0, 108.421, -42.7753, 14.9257, 5.15312, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+64,20988, 554, 3, 0, 0, 101.323, -75.2274, 14.9266, 1.37537, 7200, 0, 0, 16227, 3080, 2), 
(@CGUID+65,20990, 554, 3, 0, 0, 77.8064, -60.8421, 14.9142, 3.59021, 7200, 0, 0, 16227, 15400, 0), 
(@CGUID+66,19167, 554, 3, 0, 0, 77.8345, -52.1167, 14.9245, 3.53052, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+67,20990, 554, 3, 0, 0, 37.5165, -60.7933, 0.16113, 2.60611, 7200, 0, 0, 16227, 15400, 0), 
(@CGUID+68,19167, 554, 3, 0, 0, 37.3085, -51.9247, 0.16113, 4.00946, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+69,19166, 554, 3, 0, 0, 73.8829, -56.1585, 14.9247, 3.09698, 7200, 0, 0, 38000, 0, 2), 
(@CGUID+70,19221, 554, 3, 0, 0, 325.558, 12.5866, 27.8366, 3.05075, 86400, 0, 0, 97400, 33090, 0), 
(@CGUID+71,19510, 554, 3, 0, 0, 309.494, 20.3345, 25.3862, 2.78304, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+72,19510, 554, 3, 0, 0, 309.229, 10.1985, 25.3862, 3.03751, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+73,19168, 554, 3, 0, 0, 309.354, 15.0816, 25.3862, 3.02808, 7200, 0, 0, 21636, 3080, 0), 
(@CGUID+74,19168, 554, 3, 0, 0, 309.314, 5.33931, 25.3901, 3.35643, 7200, 0, 0, 21636, 3080, 0), 
(@CGUID+75,19168, 554, 3, 0, 0, 272.111, -24.6958, 26.3284, 0.11045, 7200, 0, 0, 21636, 3080, 0), 
(@CGUID+76,19168, 554, 3, 0, 0, 271.995, -21.1185, 26.3284, 6.15017, 7200, 0, 0, 21636, 3080, 0), 
(@CGUID+77,19510, 554, 3, 0, 0, 274.214, -17.8464, 26.3284, 0.00265, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+78,19510, 554, 3, 0, 0, 274.174, -28.6551, 26.3284, 0.07333, 7200, 0, 0, 20958, 0, 0), 
(@CGUID+79,19218, 554, 3, 0, 0, 85.5399, 20.4781, 14.9222, 0.57593, 86400, 0, 0, 92250, 0, 0), 
(@CGUID+80,19710, 554, 3, 0, 0, 198.032, -77.8937, 0.00521, 3.16603, 86400, 0, 0, 121770, 0, 2), 
(@CGUID+81,19735, 554, 3, 0, 0, 296.484, -14.2144, 25.3862, 4.70731, 7200, 5, 0, 110000, 0, 1), 
(@CGUID+82,19735, 554, 3, 0, 0, 290.657, 29.1585, 25.3871, 1.65286, 7200, 0, 0, 110000, 0, 0);

-- Linking
INSERT INTO linked_respawn (guid, linkedGuid, linkType) VALUES
(@CGUID+3, @CGUID+39, 0),
(@CGUID+4, @CGUID+39, 0),
(@CGUID+5, @CGUID+39, 0),
(@CGUID+6, @CGUID+7, 0),
(@CGUID+8, @CGUID+7, 0),
(@CGUID+9, @CGUID+7, 0),
(@CGUID+11, @CGUID+14, 0),
(@CGUID+12, @CGUID+10, 0),
(@CGUID+13, @CGUID+10, 0),
(@CGUID+40, @CGUID+7, 0),
(@CGUID+41, @CGUID+10, 0),
(@CGUID+17, @CGUID+16, 0),
(@CGUID+18, @CGUID+16, 0),
(@CGUID+21, @CGUID+20, 0),
(@CGUID+23, @CGUID+22, 0),
(@CGUID+24, @CGUID+22, 0),
(@CGUID+26, @CGUID+25, 0),
(@CGUID+27, @CGUID+28, 0),
(@CGUID+32, @CGUID+31, 0),
(@CGUID+30, @CGUID+31, 0),
(@CGUID+36, @CGUID+34, 0),
(@CGUID+33, @CGUID+34, 0),
(@CGUID+43, @CGUID+42, 0),
(@CGUID+44, @CGUID+42, 0),
(@CGUID+45, @CGUID+42, 0),
(@CGUID+46, @CGUID+22, 0),
(@CGUID+47, @CGUID+48, 0),
(@CGUID+49, @CGUID+48, 0),
(@CGUID+50, @CGUID+48, 0),
(@CGUID+51, @CGUID+53, 0),
(@CGUID+52, @CGUID+53, 0),
(@CGUID+54, @CGUID+55, 0),
(@CGUID+56, @CGUID+55, 0),
(@CGUID+58, @CGUID+57, 0),
(@CGUID+59, @CGUID+61, 0),
(@CGUID+60, @CGUID+61, 0),
(@CGUID+62, @CGUID+64, 0),
(@CGUID+63, @CGUID+64, 0),
(@CGUID+65, @CGUID+66, 0),
(@CGUID+67, @CGUID+68, 0),
(@CGUID+71, @CGUID+70, 0),
(@CGUID+72, @CGUID+70, 0),
(@CGUID+73, @CGUID+70, 0),
(@CGUID+74, @CGUID+70, 0),
(@CGUID+75, @CGUID+76, 0),
(@CGUID+77, @CGUID+76, 0),
(@CGUID+78, @CGUID+76, 0);

-- Additions
INSERT INTO creature_emote VALUES
(@CGUID+23, 173),
(@CGUID+24, 173),
(@CGUID+8, 173),
(@CGUID+9, 173),
(@CGUID+12, 173),
(@CGUID+13, 173),
(@CGUID+41, 173),
(@CGUID+42, 173),
(@CGUID+43, 173),
(@CGUID+49, 173),
(@CGUID+50, 173),
(@CGUID+51, 173),
(@CGUID+52, 173),
(@CGUID+59, 173),
(@CGUID+60, 173),
(@CGUID+62, 173),
(@CGUID+63, 173),
(@CGUID+81, 333);

-- Movement
INSERT INTO waypoint_data (id, point, position_x, position_y, position_z, delay, orientation) VALUES
(@CGUID+7, 1, 132.376, 37.0021, 0.00469, 0, 0.38825),
(@CGUID+7, 2, 141.535, 40.0789, 0.00658, 0, 0.79666),
(@CGUID+7, 3, 144.876, 46.0949, 0.00698, 0, 0.86734),
(@CGUID+7, 4, 158.507, 47.8321, 0.00205, 0, 0.10472),
(@CGUID+7, 5, 161.268, 54.0632, 0.00263, 0, 1.17444),
(@CGUID+7, 6, 158.507, 47.8321, 0.00205, 0, 3.21255),
(@CGUID+7, 7, 144.876, 46.0949, 0.00698, 0, 3.24789),
(@CGUID+7, 8, 141.535, 40.0789, 0.00659, 0, 3.34999),
(@CGUID+10, 1, 175.819, 38.4198, -0.00595, 0, 0.39025),
(@CGUID+10, 2, 186.714, 41.8901, -0.00595, 0, 0.12301),
(@CGUID+10, 3, 193.509, 40.7774, -0.00595, 0, 0.12845),
(@CGUID+10, 4, 198.091, 37.5787, -0.00528, 0, 5.27172),
(@CGUID+10, 5, 193.509, 40.7774, -0.00595, 0, 3.09189),
(@CGUID+10, 6, 186.714, 41.8901, -0.00595, 0, 3.22825),
(@CGUID+15, 1, 233.733, 52.4821, 0.02998, 0, 3.19181),
(@CGUID+15, 2, 204.624, 52.0781, -0.00591, 0, 3.19573),
(@CGUID+19, 1, 188.791, 63.9988, -0.00647, 0, 6.22666),
(@CGUID+19, 2, 187.176, 47.3121, -0.00647, 0, 4.82494),
(@CGUID+19, 3, 165.382, 49.7582, -0.00509, 0, 2.27785),
(@CGUID+19, 4, 187.176, 47.3121, -0.00647, 0, 3.08506),
(@CGUID+19, 5, 188.791, 63.9988, -0.00647, 0, 0),
(@CGUID+19, 6, 170.684, 81.5279, 0.13649, 0, 3.13415),
(@CGUID+19, 7, 118.022, 78.8193, 14.9335, 0, 3.11233),
(@CGUID+19, 8, 170.684, 81.5279, 0.13649, 0, 6.24848),
(@CGUID+22, 1, 110.284, 68.7533, 14.9197, 0, 4.19118),
(@CGUID+22, 2, 102.695, 58.5832, 14.9328, 0, 4.32208),
(@CGUID+22, 3, 101.672, 46.8421, 14.9251, 0, 4.62206),
(@CGUID+22, 4, 112.123, 40.3053, 14.9251, 0, 0.25873),
(@CGUID+22, 5, 101.672, 46.8421, 14.9251, 0, 2.07497),
(@CGUID+22, 6, 102.695, 58.5832, 14.9328, 0, 1.37138),
(@CGUID+29, 1, 30.4162, 58.4199, 0.16307, 0, 6.23954),
(@CGUID+29, 2, 31.7099, 38.8803, 0.01291, 0, 4.77433),
(@CGUID+29, 3, 30.4162, 58.4199, 0.16307, 0, 1.60977),
(@CGUID+29, 4, 38.7957, 59.5171, 0.20493, 0, 0.01911),
(@CGUID+29, 5, 76.9487, 59.6132, 14.9247, 0, 6.21701),
(@CGUID+29, 6, 38.7957, 59.5171, 0.20493, 0, 3.16027),
(@CGUID+30, 1, 29.5769, 28.0501, 0.00443, 0, 3.07189),
(@CGUID+30, 2, 24.1547, 17.9578, 0.00038, 0, 0),
(@CGUID+30, 3, 22.8484, 17.8282, 0.00001, 7200000, 3.12098),
(@CGUID+31, 1, 28.0732, 30.3574, 0.00593, 0, 4.63239),
(@CGUID+31, 2, 22.0886, 20.4455, 0.00001, 7200000, 3.16522),
(@CGUID+32, 1, 26.4941, 32.7292, 0.00855, 0, 4.52619),
(@CGUID+32, 2, 19.8652, 22.6951, 0.00001, 0, 0),
(@CGUID+32, 3, 21.6923, 23.3016, 0.00001, 7200000, 3.53351),
(@CGUID+33, 1, 31.3596, -26.5407, 0.00306, 0, 1.64681),
(@CGUID+33, 2, 25.4607, -16.6622, 0.00001, 0, 0),
(@CGUID+33, 3, 23.9305, -15.7426, 0.00001, 7200000, 2.72171),
(@CGUID+34, 1, 28.5965, -29.0261, 0.00655, 0, 3.10307),
(@CGUID+34, 2, 23.1498, -18.2314, 0.00001, 7200000, 3.14125),
(@CGUID+35, 1, 35.1623, -23.3603, 0.00177, 0, 2.79268),
(@CGUID+35, 2, 28.8774, -18.1105, 0.00021, 0, 1.85413),
(@CGUID+35, 3, 26.4571, -5.95166, 0.00021, 10000, 3.29856),
(@CGUID+35, 4, 29.3448, -15.8121, 0.00021, 0, 5.14032),
(@CGUID+35, 5, 35.2131, -23.5478, 0.00144, 0, 5.40578),
(@CGUID+35, 6, 43.6227, -26.8693, 0.00834, 10000, 2.78256),
(@CGUID+36, 1, 26.1708, -30.6076, 0.01005, 0, 3.10925),
(@CGUID+36, 2, 21.0849, -20.8276, 0.00109, 0, 0),
(@CGUID+36, 3, 22.8265, -21.4583, 0.00001, 7200000, 3.18561),
(@CGUID+37, 1, 32.4546, 25.9534, 0.00424, 0, 3.70697),
(@CGUID+37, 2, 27.0937, 17.3191, 0.00003, 0, 4.54341),
(@CGUID+37, 3, 24.2983, 7.87998, 0.00003, 10000, 2.96083),
(@CGUID+37, 4, 28.6911, 21.6824, 0.00003, 0, 1.38611),
(@CGUID+37, 5, 41.3475, 29.5639, 0.00644, 10000, 3.30592),
(@CGUID+48, 1, 221.656, -104.929, 0.00118, 2000, 2.90131),
(@CGUID+48, 2, 211.455, -101.875, 0.00118, 0, 2.91767),
(@CGUID+48, 3, 201.463, -94.4342, 0.00118, 0, 2.73223),
(@CGUID+48, 4, 200.957, -86.7362, 0.00259, 0, 1.72867),
(@CGUID+48, 5, 208.199, -82.9341, 0.00259, 0, 1.22143),
(@CGUID+48, 6, 214.196, -75.1525, 0.00113, 2000, 0.43603),
(@CGUID+48, 7, 208.199, -82.9341, 0.00259, 0, 5.17821),
(@CGUID+48, 8, 200.957, -86.7362, 0.00259, 0, 5.70725),
(@CGUID+48, 9, 201.463, -94.4342, 0.00118, 0, 5.38001),
(@CGUID+48, 10, 211.455, -101.875, 0.00118, 0, 5.95601),
(@CGUID+53, 1, 222.732, -55.2261, 0.00058, 0, 2.86585),
(@CGUID+53, 2, 216.309, -57.2225, 0.00058, 0, 3.43134),
(@CGUID+53, 3, 211.887, -63.2451, 0.00058, 0, 4.36596),
(@CGUID+53, 4, 216.309, -57.2225, 0.00058, 0, 0.40833),
(@CGUID+53, 5, 222.732, -55.2261, 0.00058, 0, 0.10988),
(@CGUID+53, 6, 230.471, -57.6616, 0.00910, 0, 5.95325),
(@CGUID+61, 1, 107.815, -81.3347, 14.9275, 0, 2.52791),
(@CGUID+61, 2, 105.099, -74.9612, 14.9271, 0, 2.66425),
(@CGUID+61, 3, 97.4537, -71.1741, 14.9267, 0, 4.12051),
(@CGUID+61, 4, 90.6137, -74.4681, 14.9261, 0, 4.32777),
(@CGUID+61, 5, 97.4537, -71.1741, 14.9267, 0, 1.14799),
(@CGUID+61, 6, 105.099, -74.9612, 14.9271, 0, 4.50231),
(@CGUID+64, 1, 101.446, -74.8908, 14.9266, 0, 1.06619),
(@CGUID+64, 2, 104.251, -60.3576, 14.9257, 0, 1.70432),
(@CGUID+64, 3, 100.228, -48.9652, 14.9257, 0, 2.34246),
(@CGUID+64, 4, 103.136, -38.1142, 14.9257, 0, 1.60069),
(@CGUID+64, 5, 115.734, -31.9488, 14.9257, 0, 0.32442),
(@CGUID+64, 6, 103.136, -38.1142, 14.9257, 0, 6.13851),
(@CGUID+64, 7, 100.228, -48.9652, 14.9257, 0, 4.77497),
(@CGUID+64, 8, 104.251, -60.3576, 14.9257, 0, 5.87671),
(@CGUID+69, 1, 73.8829, -56.1585, 14.9247, 0, 3.09698),
(@CGUID+69, 2, 39.1442, -56.0753, 0.33974, 0, 3.12447),
(@CGUID+69, 3, 30.8228, -54.5647, 0.16306, 0, 2.71999),
(@CGUID+69, 4, 31.5691, -35.0726, 0.01292, 0, 1.56311),
(@CGUID+69, 5, 30.8228, -54.5647, 0.16306, 0, 4.65442),
(@CGUID+69, 6, 39.7998, -56.1314, 0.59162, 0, 0.00093),
(@CGUID+80, 1, 182.796, -77.6761, 0.00607, 0, 3.08889),
(@CGUID+80, 2, 167.371, -78.6268, 1.19047, 0, 3.15463),
(@CGUID+80, 3, 119.491, -73.8538, 14.9259, 0, 3.07936),
(@CGUID+80, 4, 167.371, -78.6268, 1.19047, 0, 0.06277);

INSERT INTO creature_path VALUES
(@CGUID+7, @CGUID+7),
(@CGUID+10, @CGUID+10),
(@CGUID+15, @CGUID+15),
(@CGUID+19, @CGUID+19),
(@CGUID+22, @CGUID+22),
(@CGUID+29, @CGUID+29),
(@CGUID+30, @CGUID+30),
(@CGUID+31, @CGUID+31),
(@CGUID+32, @CGUID+32),
(@CGUID+33, @CGUID+33),
(@CGUID+34, @CGUID+34),
(@CGUID+35, @CGUID+35),
(@CGUID+36, @CGUID+36),
(@CGUID+37, @CGUID+37),
(@CGUID+48, @CGUID+48),
(@CGUID+53, @CGUID+53),
(@CGUID+61, @CGUID+61),
(@CGUID+64, @CGUID+64),
(@CGUID+69, @CGUID+69),
(@CGUID+80, @CGUID+80);

-- Models
UPDATE creature_template SET modelid1 = 17773, modelid2 = 17774, modelid3 = 17775, modelid4 = 17776 WHERE entry IN (19510, 21522);
UPDATE creature_template SET modelid1 = 17916, modelid2 = 17917, modelid3 = 17918, modelid4 = 0 WHERE entry IN (19168, 20059, 21541, 21539);
UPDATE creature_template SET modelid1 = 17773, modelid2 = 0, modelid3 = 0, modelid4 = 0 WHERE entry IN (19167, 21524);

-- Equipment
UPDATE creature SET equipment_id = 1 WHERE `id` IN (19167, 19220, 19221, 19510, 20059, 20990, 21522, 21523, 21524, 21536, 21537, 21541);
DELETE FROM creature_equip_template WHERE CreatureID IN (19167, 19220, 19221, 19510, 20059, 20990, 21522, 21523, 21524, 21536, 21537, 21541);
INSERT INTO creature_equip_template (CreatureID, ID, ItemID1, ItemID2, ItemID3) VALUES
(19167, 1, 1722, 0, 0),
(21524, 1, 1722, 0, 0),
(19220, 1, 25154, 20911, 0),
(21537, 1, 25154, 20911, 0),
(19221, 1, 15217, 19142, 0),
(21536, 1, 15217, 19142, 0),
(19510, 1, 25154, 20911, 0),
(21522, 1, 25154, 20911, 0),
(20059, 1, 22959, 0, 0),
(21541, 1, 22959, 0, 0),
(20990, 1, 22959, 0, 0),
(21523, 1, 22959, 0, 0);

-- Creature Template
UPDATE `creature_template` SET `speed_walk` = 1, `speed_run` = 1.14286 WHERE `entry` IN (19166,19167,19168,19218,19219,19220,19221,19231,19510,19710,19712,19713,19716,19735,20059,20988,20990,21522,21523,21524,21525,21526,21527,21528,21531,21532,21533,21536,21537,21539,21540,21541,21542,21543);
UPDATE creature_template SET mechanic_immune_mask = 109215231 WHERE entry IN (20481, 21538);

-- Gameobjects
DELETE FROM gameobject WHERE id IN (183788, 184449, 184465, 184849, 185015, 185018);
INSERT INTO gameobject (guid, id, map, spawnMask, position_x, position_y, position_z, orientation, rotation0, rotation1, rotation2, rotation3, spawntimesecs, animprogress, state) VALUES
(@OGUID+1, 185015, 554, 3, 163.803, -27.5609, 1.00905, 1.56732, 0, 0, 0.70587, 0.70833, 120, 100, 1),
(@OGUID+2, 185015, 554, 3, 155.502, -29.6993, 1.00905, 2.05821, 0, 0, 0.85683, 0.51559, 120, 100, 1),
(@OGUID+3, 185015, 554, 3, 148.314, -35.3889, 1.00902, 2.49721, 0, 0, 0.94854, 0.31664, 120, 100, 1),
(@OGUID+4, 185015, 554, 3, 145.319, -44.4616, 1.00907, 2.61502, 0, 0, 0.96554, 0.26025, 120, 100, 1),
(@OGUID+5, 185018, 554, 3, 163.803, -27.5609, 1.00905, 1.56732, 0, 0, 0.70587, 0.70833, 120, 100, 1),
(@OGUID+6, 185018, 554, 3, 155.502, -29.6993, 1.00905, 2.05821, 0, 0, 0.85683, 0.51559, 120, 100, 1),
(@OGUID+7, 185018, 554, 3, 148.314, -35.3889, 1.00902, 2.49721, 0, 0, 0.94854, 0.31664, 120, 100, 1),
(@OGUID+8, 185018, 554, 3, 145.319, -44.4616, 1.00907, 2.61502, 0, 0, 0.96554, 0.26025, 120, 100, 1),
(@OGUID+9, 183788, 554, 3, 0, 0, 0, 3.14159, 0, 0, 1, 0, 25, 0, 1),
(@OGUID+10, 184449, 554, 3, 236.421, 52.3301, 1.65001, 0, 0, 0, 0, 1, 25, 100, 1), -- id should be changed to 184632 / needs script changes
(@OGUID+11, 184449, 554, 3, 267.901, 52.3301, 27.0305, 0, 0, 0, 0, 1, 25, 100, 1),
(@OGUID+12, 184449, 554, 3, 242.809, 52.3301, 1.60001, 0, 0, 0, 0, 1, 25, 100, 1), -- id should be changed to 184322 / needs script changes
(@OGUID+13, 184849, 554, 2,  225.442, 83.4075, 0.002621, 4.74591, 0, 0, 0, 0, 43200, 100, 1), -- Heroic
(@OGUID+14, 184465, 554, 1,  225.442, 83.4075, 0.002621, 4.74591, 0, 0, 0, 0, 43200, 100, 1); -- Normal

UPDATE gameobject_template SET size = 1.02 WHERE entry = 184449;

/*---------------------------------------------------------------------------------------------------------------*/
/*                                                    SOME FIX                                                   */
/*---------------------------------------------------------------------------------------------------------------*/

/* Sunseeker Netherbinder (npcID: 20059) will now use its abilities */
DELETE FROM `smart_scripts` WHERE (`entryorguid`=20059 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(20059, 0, 0, 0, 9, 0, 100, 2, 0, 8, 13600, 14500, 11, 35261, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Sunseeker Netherbinder - Cast Arcane Nova on Close (Normal)"),
(20059, 0, 1, 0, 9, 0, 100, 4, 0, 8, 13600, 14500, 11, 38936, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Sunseeker Netherbinder - Cast Arcane Nova on Close (Heroic)"),
(20059, 0, 2, 0, 0, 0, 100, 6, 6000, 12000, 12000, 17000, 11, 17201, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Sunseeker Netherbinder - Cast Dispel Magic (Heroic)"),
(20059, 0, 3, 4, 0, 0, 100, 6, 13000, 18000, 35000, 50000, 11, 35251, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Sunseeker Netherbinder - Summon Arcane Servant1 (Both)"),
(20059, 0, 4, 0, 61, 0, 100, 6, 0, 0, 0, 0, 11, 35251, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Sunseeker Netherbinder - Summon Arcane Servant2 (Both)"),
(20059, 0, 5, 0, 0, 0, 100, 2, 5000, 9000, 15000, 22000, 11, 35243, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Sunseeker Netherbinder - Cast Starfire (Normal)"),
(20059, 0, 6, 0, 0, 0, 100, 4, 5000, 9000, 15000, 22000, 11, 38935, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Sunseeker Netherbinder - Cast Starfire (Heroic)");

/* Arcane Servant (npcID: 20478) will now use its abilities */
UPDATE `creature_template` SET `unit_flags` = 32768, `AIName` = 'SmartAI' WHERE `entry` = 20478;
DELETE FROM `smart_scripts` WHERE (`entryorguid`=20478 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(20478, 0, 0, 0, 0, 0, 100, 6, 9000, 11000, 11000, 17000, 11, 35255, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Arcane Servant - Cast Arcane Volley (Both)"),
(20478, 0, 1, 0, 9, 0, 100, 6, 0, 8, 12000, 15000, 11, 22271, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Arcane Servant - Cast Arcane Explosion (Both)");

/* Bloodwarder Physician (npcID: 20990) will now use its abilities */
DELETE FROM `smart_scripts` WHERE (`entryorguid`=20990 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(20990, 0, 0, 0, 0, 0, 100, 6, 9000, 14000, 12000, 16000, 11, 36333, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Physician - Cast Anesthetic (Both)"),
(20990, 0, 1, 0, 9, 0, 100, 2, 0, 20, 8000, 13000, 11, 36340, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Physician - Cast Holy Shock on Close (Normal)"),
(20990, 0, 2, 0, 9, 0, 100, 4, 0, 20, 8000, 13000, 11, 38921, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Physician - Cast Holy Shock on Close (Heroic)"),
(20990, 0, 3, 0, 14, 0, 100, 2, 3000, 15, 10000, 16000, 11, 36348, 64, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Physician - Cast Bandage on Friendlies (Normal)"),
(20990, 0, 4, 0, 14, 0, 100, 4, 3000, 15, 10000, 16000, 11, 38919, 64, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Physician - Cast Bandage on Friendlies (Heroic)");

/* Bloodwarder Slayer (npcID: 19167) will now use its abilities */
DELETE FROM `smart_scripts` WHERE (`entryorguid`=19167 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(19167, 0, 0, 0, 9, 0, 100, 6, 0, 5, 14000, 17000, 11, 15708, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Slayer - Cast Mortal Strike on Close"),
(19167, 0, 1, 0, 0, 0, 100, 6, 9000, 12000, 18000, 22000, 11, 35189, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Slayer - Cast Solar Strike"),
(19167, 0, 2, 0, 0, 0, 100, 6, 7000, 8000, 12000, 19000, 11, 13736, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Slayer - Cast Whirlwind"),
(19167, 0, 3, 0, 0, 0, 100, 7, 1, 1, 0, 0, 75, 35192, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Slayer - Cast Melt Armor Proc"),
(19167, 0, 4, 0, 0, 0, 100, 7, 2, 2, 0, 0, 11, 46744, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Slayer - Cast Chilling Touch"),
(19167, 0, 5, 0, 1, 0, 100, 7, 1, 1, 0, 0, 28, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Slayer - Remove all auras OOC");

/* Bloodwarder Centurion (npcID: 19510) will now use its abilities */
DELETE FROM `smart_scripts` WHERE (`entryorguid`=19510 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(19510, 0, 0, 0, 9, 0, 100, 6, 0, 5, 8000, 13000, 11, 35178, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Centurion - Cast Shield Bash on Close"),
(19510, 0, 1, 0, 0, 0, 100, 6, 11000, 17000, 19000, 24000, 11, 35183, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Centurion - Cast Unstable Affliction");

/* Mechanar Tinkerer (npcID: 19716) will now use its abilities */
DELETE FROM `smart_scripts` WHERE (`entryorguid`=19716 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(19716, 0, 0, 0, 9, 0, 100, 2, 0, 20, 7000, 11000, 11, 35057, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Mechanar Tinkerer - Cast Netherbomb on Close"),
(19716, 0, 1, 0, 9, 0, 100, 4, 0, 20, 7000, 11000, 11, 38925, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Mechanar Tinkerer - Cast Netherbomb on Close"),
(19716, 0, 2, 0, 2, 0, 100, 7, 0, 50, 0, 0, 11, 35058, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mechanar Tinkerer - Cast Nether Explosion at 50% HP"),
(19716, 0, 3, 0, 2, 0, 100, 6, 0, 20, 11000, 16000, 11, 35062, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Mechanar Tinkerer - Cast Maniacal Charge at 20% HP");

/* Mechanar Crusher (npcID: 19231) will now use its abilities */
DELETE FROM `smart_scripts` WHERE (`entryorguid`=19231 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(19231, 0, 0, 0, 9, 0, 100, 6, 0, 5, 9000, 15000, 11, 35055, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Mechanar Crusher - Cast The Claw on Close (Both)"),
(19231, 0, 1, 0, 0, 0, 100, 2, 5000, 9000, 15000, 18000, 11, 35056, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Mechanar Crusher - Cast Glob of Machine Fluid (Normal)"),
(19231, 0, 2, 0, 0, 0, 100, 4, 5000, 9000, 15000, 18000, 11, 38923, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Mechanar Crusher - Cast Glob of Machine Fluid (Heroic)");

/* Mechanar Wrecker (npcID: 19713) will now use its abilities */
DELETE FROM `smart_scripts` WHERE (`entryorguid`=19713 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(19713, 0, 0, 0, 9, 0, 100, 6, 0, 5, 11000, 15000, 11, 35049, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Mechanar Wrecker - Cast Pound on Close (Both)"),
(19713, 0, 1, 0, 0, 0, 100, 2, 5000, 9000, 15000, 18000, 11, 35056, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Mechanar Wrecker - Cast Glob of Machine Fluid (Normal)"),
(19713, 0, 2, 0, 0, 0, 100, 4, 5000, 9000, 15000, 18000, 11, 38923, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Mechanar Wrecker - Cast Glob of Machine Fluid (Heroic)");

/* Mechanar Driller (npcID: 19712) will now use its abilities */
DELETE FROM `smart_scripts` WHERE (`entryorguid`=19712 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(19712, 0, 0, 0, 9, 0, 100, 6, 0, 5, 9000, 15000, 11, 35047, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Mechanar Driller - Cast Drill Armor on Close (Both)"),
(19712, 0, 1, 0, 0, 0, 100, 2, 5000, 9000, 15000, 18000, 11, 35056, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Mechanar Driller - Cast Glob of Machine Fluid (Normal)"),
(19712, 0, 2, 0, 0, 0, 100, 4, 5000, 9000, 15000, 18000, 11, 38923, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Mechanar Driller - Cast Glob of Machine Fluid (Heroic)");

/* Gatewatcher Gyro-Kill (npcID: 19218) will now use its abilities */
UPDATE `creature_template` SET `unit_flags` = 32768, `AIName` = 'SmartAI', `ScriptName` = '' WHERE `entry` = 19218;
DELETE FROM `smart_scripts` WHERE (`entryorguid`=19218 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(19218, 0, 0, 0, 4, 0, 100, 7, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gatewatcher Gyro-Kill - Say Text on Aggro"),
(19218, 0, 1, 0, 9, 0, 100, 6, 0, 15, 13000, 17000, 11, 35311, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Gatewatcher Gyro-Kill - Cast Stream of Machine Fluid on Close (Both)"),
(19218, 0, 2, 3, 0, 0, 100, 2, 20000, 30000, 20000, 30000, 11, 35318, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Gatewatcher Gyro-Kill - Cast Saw Blade (Normal)"),
(19218, 0, 3, 0, 61, 0, 100, 2, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gatewatcher Gyro-Kill - Say Text on Cast Saw Blade"),
(19218, 0, 4, 5, 0, 0, 100, 4, 20000, 30000, 20000, 30000, 11, 39192, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Gatewatcher Gyro-Kill - Cast Saw Blade (Heroic)"),
(19218, 0, 5, 0, 61, 0, 100, 4, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gatewatcher Gyro-Kill - Say Text on Cast Saw Blade"),
(19218, 0, 6, 0, 0, 0, 100, 2, 15000, 25000, 30000, 45000, 11, 35322, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gatewatcher Gyro-Kill - Cast Shadow Power (Normal)"),
(19218, 0, 7, 0, 0, 0, 100, 4, 15000, 25000, 30000, 45000, 11, 39193, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gatewatcher Gyro-Kill - Cast Shadow Power (Heroic)"),
(19218, 0, 8, 0, 5, 0, 100, 6, 5000, 5000, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gatewatcher Gyro-Kill - Say Text on Player Kill"),
(19218, 0, 9, 10, 6, 0, 100, 7, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gatewatcher Gyro-Kill - Say Text on Death"),
(19218, 0, 10, 0, 61, 0, 100, 6, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 0, 15, 184322, 500, 0, 0, 0, 0, 0, "Gatewatcher Gyro-Kill - Open Door on Death");

/* Gatewatcher Gyro-Kill (npcIDs: 19218, 19710) will now drop correctly */
UPDATE `creature_template` SET `lootid` = 19218, `pickpocketloot` = 19218 WHERE `entry` = 21525;
UPDATE `creature_template` SET `lootid` = 19710, `pickpocketloot` = 19710 WHERE `entry` = 21526;

/* Doors (objectIDs: 184322, 184449, 184632) will now be not targetable */
UPDATE `gameobject_template` SET `flags` = 48 WHERE `entry` IN (184322, 184449, 184632);

/* Reputation on Mechanar fixed */
DELETE FROM creature_onkill_reputation WHERE creature_id IN (19166,19167,19168,19218,19219,19220,19221,19231,19510,19710,19712,19713,19716,19735,20059,20988,20990,21522,21523,21524,21525,21526,21527,21528,21531,21532,21533,21536,21537,21539,21540,21541,21542,21543);
INSERT INTO creature_onkill_reputation VALUES
-- Normal
(19166,935,0,4,0,10,0,0,0,0),
(19167,935,0,4,0,10,0,0,0,0),
(19168,935,0,4,0,10,0,0,0,0),
(19218,935,0,4,0,60,0,0,0,0),
(19219,935,0,4,0,120,0,0,0,0),
(19220,935,0,4,0,120,0,0,0,0),
(19221,935,0,4,0,120,0,0,0,0),
(19231,935,0,4,0,10,0,0,0,0),
(19510,935,0,4,0,10,0,0,0,0),
(19710,935,0,4,0,60,0,0,0,0),
(19712,935,0,4,0,10,0,0,0,0),
(19713,935,0,4,0,10,0,0,0,0),
(19716,935,0,4,0,6,0,0,0,0),
(19735,935,0,4,0,10,0,0,0,0),
(20059,935,0,4,0,10,0,0,0,0),
(20988,935,0,4,0,10,0,0,0,0),
(20990,935,0,4,0,10,0,0,0,0),
-- Heroic
(21543,935,0,7,0,15,0,0,0,0),
(21524,935,0,7,0,15,0,0,0,0),
(21539,935,0,7,0,15,0,0,0,0),
(21525,935,0,7,0,125,0,0,0,0),
(21533,935,0,7,0,250,0,0,0,0),
(21537,935,0,7,0,250,0,0,0,0),
(21536,935,0,7,0,250,0,0,0,0),
(21527,935,0,7,0,15,0,0,0,0),
(21522,935,0,7,0,15,0,0,0,0),
(21526,935,0,7,0,125,0,0,0,0),
(21528,935,0,7,0,15,0,0,0,0),
(21532,935,0,7,0,15,0,0,0,0),
(21531,935,0,7,0,8,0,0,0,0),
(21542,935,0,7,0,15,0,0,0,0),
(21541,935,0,7,0,15,0,0,0,0),
(21540,935,0,7,0,15,0,0,0,0),
(21523,935,0,7,0,15,0,0,0,0);


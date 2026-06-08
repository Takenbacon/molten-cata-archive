UPDATE instance_template SET script = 'instance_throne_of_the_tides' WHERE map = 643;
DELETE FROM gameobject WHERE map = 643;
DELETE FROM creature WHERE map = 643;
SET @CGUID = (SELECT MAX(`guid`) FROM `creature`) +1;
SET @OGUID = (SELECT MAX(`guid`) FROM `gameobject`) +1;

DELETE FROM `gameobject` WHERE `guid` BETWEEN @OGUID+0 AND @OGUID+15;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(@OGUID+0, 207896, 643, 2, 1, -650.7415, 807.3992, 256.5582, 0, 0, 0, 1, 0, 86400, 255, 1), -- Doodad_InstanceNewPortal_Purple_Skull01
(@OGUID+1, 207895, 643, 1, 1, -650.7415, 807.3992, 256.5582, 0, 0, 0, 1, 0, 86400, 255, 1), -- Doodad_InstanceNewPortal_Purple01
(@OGUID+2, 207998, 643, 3, 1, -319.7966, 857.6629, 271.2394, 1.570796, 0, 0, 1, 0, 86400, 255, 1), -- Doodad_WG_Invisible_Door02
(@OGUID+3, 207997, 643, 3, 1, -315.5558, 758.4044, 275.6646, 4.71239, 0, 0, 1, 0, 86400, 255, 1), -- Doodad_WG_Invisible_Door01
(@OGUID+4, 208301, 643, 3, 1, -311.465, 932.8975, 247.9267, 4.71239, 0, 0, 1, 0, 86400, 255, 1), -- Doodad_Abyssal_Leviathan_Tentacle_fromBelow01
(@OGUID+5, 208302, 643, 3, 1, -309.7529, 685.5665, 286.1978, 1.570796, 0, 0, 1, 0, 86400, 255, 1), -- Doodad_Abyssal_Leviathan_Tentacle01
(@OGUID+6, 207209, 643, 3, 1, -215.2937, 806.2046, 253.7109, 3.141593, 0, 0, 1, 0, 86400, 0, 1), -- Jellyfish Elevator
(@OGUID+7, 204341, 643, 3, 1, -211.6087, 981.8606, 229.7631, 3.141593, 0, 0, 1, 0, 86400, 0, 1), -- Doodad_Abyssal_Maw_Door_04
(@OGUID+8, 204340, 643, 3, 1, -211.5925, 637.4172, 286.1444, 3.141593, 0, 0, 1, 0, 86400, 0, 1), -- Doodad_Abyssal_Maw_Door_03
(@OGUID+9, 204338, 643, 3, 1, -9.41391, 802.3706, 807.5527, 3.141593, 0, 0, 1, 0, 86400, 0, 1), -- Doodad_Abyssal_Maw_Door_01
(@OGUID+10, 204339, 643, 3, 1, 108.324, 802.3706, 807.5527, 3.141593, 0, 0, 1, 0, 86400, 0, 1), -- Doodad_Abyssal_Maw_Door_02
(@OGUID+11, 207406, 643, 3, 1, -297.9132, 795.2726, 261.6193, 2.44346, 0, 0, 0, 1, 86400, 255, 1), -- Strange Fountain
(@OGUID+12, 205542, 643, 3, 1, 54.11389, 802.0451, 805.761, 3.188875, 0, 0, 1, 0, 86400, 255, 1), -- Doodad_Abyssal_Coral_Chunk_Ceiling01_Break01
(@OGUID+13, 203199, 643, 3, 1, 118.4531, 798.9879, 809.069, 2.809975, 0, 0, 0, 1, 86400, 255, 0), -- Throne of Tides Defense System
(@OGUID+14, 205216, 643, 1, 1, -157.986, 982.238, 229.131, 2.984498, 0, 0, 0, 1, -86400, 255, 1), -- Neptulon's Cache
(@OGUID+15, 207973, 643, 2, 1, -157.986, 982.238, 229.131, 2.984498, 0, 0, 0, 1, -86400, 255, 1); -- Neptulon's Cache

DELETE FROM `creature` WHERE `guid` BETWEEN @CGUID+0 AND @CGUID+289;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `MovementType`) VALUES
(@CGUID+0, 18721, 643, 3, 1, -147.439, 981.911, 230.3853, 0, 86400, 0, 0), -- World Trigger (Friendly + Invis Man)
(@CGUID+1, 21252, 643, 3, 1, -309.347, 719.599, 276.0583, 1.53589, 86400, 0, 0), -- World Trigger (Not Immune PC)
(@CGUID+2, 21252, 643, 3, 1, -310.635, 922.342, 238.8223, 4.677482, 86400, 0, 0), -- World Trigger (Not Immune PC)
(@CGUID+3, 22515, 643, 3, 1, -586.0226, 808.3559, 245.4128, 0, 86400, 0, 0), -- World Trigger
(@CGUID+4, 22515, 643, 3, 1, -603.6129, 827.2743, 245.388, 0, 86400, 0, 0), -- World Trigger
(@CGUID+5, 22515, 643, 3, 1, -609.2257, 790.7344, 245.3671, 0, 86400, 0, 0), -- World Trigger
(@CGUID+6, 22515, 643, 3, 1, -580.9375, 826.7518, 245.4122, 0, 86400, 0, 0), -- World Trigger
(@CGUID+7, 22515, 643, 3, 1, -581.4739, 784.1632, 245.3917, 0, 86400, 0, 0), -- World Trigger
(@CGUID+8, 22515, 643, 3, 1, -548.1771, 807.5104, 246.4562, 0, 86400, 0, 0), -- World Trigger
(@CGUID+9, 22515, 643, 3, 1, -625.9271, 810.1198, 246.8475, 0, 86400, 0, 0), -- World Trigger
(@CGUID+10, 22515, 643, 3, 1, -524.0555, 805.6702, 256.9915, 0, 86400, 0, 0), -- World Trigger
(@CGUID+11, 22515, 643, 3, 1, -500.5903, 804.8386, 257.168, 0, 86400, 0, 0), -- World Trigger
(@CGUID+12, 22515, 643, 3, 1, -479.9549, 803.1893, 253.4132, 0, 86400, 0, 0), -- World Trigger
(@CGUID+13, 22515, 643, 3, 1, -457.8351, 802.7327, 249.7082, 0, 86400, 0, 0), -- World Trigger
(@CGUID+14, 22515, 643, 3, 1, -432.3368, 802.3281, 248.7223, 0, 86400, 0, 0), -- World Trigger
(@CGUID+15, 22515, 643, 3, 1, -399.1267, 806.4028, 248.1572, 0, 86400, 0, 0), -- World Trigger
(@CGUID+16, 22515, 643, 3, 1, -361.9618, 808.1545, 257.7555, 0, 86400, 0, 0), -- World Trigger
(@CGUID+17, 22515, 643, 3, 1, -342.7049, 809.5555, 259.3411, 0, 86400, 0, 0), -- World Trigger
(@CGUID+18, 22515, 643, 3, 1, -317.2448, 809.434, 261.2558, 0, 86400, 0, 0), -- World Trigger
(@CGUID+19, 22515, 643, 3, 1, -311.526, 782.5868, 261.0339, 0, 86400, 0, 0), -- World Trigger
(@CGUID+20, 22515, 643, 3, 1, -295.1181, 808.9722, 260.9349, 0, 86400, 0, 0), -- World Trigger
(@CGUID+21, 22515, 643, 3, 1, -310.0642, 832.566, 259.9967, 0, 86400, 0, 0), -- World Trigger
(@CGUID+22, 22515, 643, 3, 1, -272.7153, 807.8299, 258.9762, 0, 86400, 0, 0), -- World Trigger
(@CGUID+23, 22515, 643, 3, 1, -256.5955, 808.0364, 259.165, 0, 86400, 0, 0), -- World Trigger
(@CGUID+24, 22515, 643, 3, 1, -178.8802, 801.9913, 797.0841, 0, 86400, 0, 0), -- World Trigger
(@CGUID+25, 22515, 643, 3, 1, -153.5156, 803.0816, 796.5791, 0, 86400, 0, 0), -- World Trigger
(@CGUID+26, 22515, 643, 3, 1, -128.7379, 802.4809, 796.9691, 0, 86400, 0, 0), -- World Trigger
(@CGUID+27, 22515, 643, 3, 1, -103.4774, 802.0746, 796.6592, 0, 86400, 0, 0), -- World Trigger
(@CGUID+28, 22515, 643, 3, 1, -81.20834, 801.6094, 797.083, 0, 86400, 0, 0), -- World Trigger
(@CGUID+29, 22515, 643, 3, 1, -54.44445, 803.0816, 797.1558, 0, 86400, 0, 0), -- World Trigger
(@CGUID+30, 22515, 643, 3, 1, -25.61806, 802.1458, 805.629, 0, 86400, 0, 0), -- World Trigger
(@CGUID+31, 22515, 643, 3, 1, 8.27257, 802.8143, 807.0149, 0, 86400, 0, 0), -- World Trigger
(@CGUID+32, 22515, 643, 3, 1, 60.61632, 781.7604, 806.4003, 0, 86400, 0, 0), -- World Trigger
(@CGUID+33, 22515, 643, 3, 1, 52.02951, 753.0799, 806.193, 0, 86400, 0, 0), -- World Trigger
(@CGUID+34, 22515, 643, 3, 1, 37.33333, 779.8646, 806.4003, 0, 86400, 0, 0), -- World Trigger
(@CGUID+35, 22515, 643, 3, 1, 38.71181, 801.5816, 805.5076, 0, 86400, 0, 0), -- World Trigger
(@CGUID+36, 22515, 643, 3, 1, 52.17708, 854.7934, 806.0573, 0, 86400, 0, 0), -- World Trigger
(@CGUID+37, 22515, 643, 3, 1, 65.63021, 820.4844, 806.4003, 0, 86400, 0, 0), -- World Trigger
(@CGUID+38, 22515, 643, 3, 1, 36.8507, 825.9358, 806.4003, 0, 86400, 0, 0), -- World Trigger
(@CGUID+39, 22515, 643, 3, 1, 84.90799, 801.6302, 806.4003, 0, 86400, 0, 0), -- World Trigger
(@CGUID+40, 22515, 643, 3, 1, 128.2726, 802.2448, 808.4679, 0, 86400, 0, 0), -- World Trigger
(@CGUID+41, 22515, 643, 3, 1, 148.4271, 757.5121, 807.6461, 0, 86400, 0, 0), -- World Trigger
(@CGUID+42, 22515, 643, 3, 1, 145.1441, 845.1511, 807.6957, 0, 86400, 0, 0), -- World Trigger
(@CGUID+43, 22515, 643, 3, 1, 168.658, 802.467, 808.0177, 0, 86400, 0, 0), -- World Trigger
(@CGUID+44, 22515, 643, 3, 1, 193.908, 774.3281, 807.8459, 0, 86400, 0, 0), -- World Trigger
(@CGUID+45, 22515, 643, 3, 1, 223.1389, 802.7222, 808.0499, 0, 86400, 0, 0), -- World Trigger
(@CGUID+46, 22515, 643, 3, 1, 196.4497, 802.3195, 807.7212, 0, 86400, 0, 0), -- World Trigger
(@CGUID+47, 22515, 643, 3, 1, 190.8542, 830.8698, 807.873, 0, 86400, 0, 0), -- World Trigger
(@CGUID+48, 22515, 643, 3, 1, 236.5851, 757.8958, 807.5884, 0, 86400, 0, 0), -- World Trigger
(@CGUID+49, 22515, 643, 3, 1, 231.8177, 843.3507, 807.885, 0, 86400, 0, 0), -- World Trigger
(@CGUID+50, 22515, 643, 3, 1, -307.75, 956.075, 253.9413, 5.707227, 86400, 0, 0), -- World Trigger
(@CGUID+51, 22515, 643, 3, 1, -280.476, 986.049, 251.8123, 5.078908, 86400, 0, 0), -- World Trigger
(@CGUID+52, 22515, 643, 3, 1, -297.8, 973.512, 252.4223, 5.707227, 86400, 0, 0), -- World Trigger
(@CGUID+53, 22517, 643, 3, 1, -312.4514, 957.0226, 243.4756, 5.393067, 86400, 0, 0), -- World Trigger (Large AOI)
(@CGUID+54, 22517, 643, 3, 1, -293.375, 981.314, 242.2833, 4.502949, 86400, 0, 0), -- World Trigger (Large AOI)
(@CGUID+55, 22517, 643, 3, 1, -300.8594, 974.8472, 246.7041, 5.427974, 86400, 0, 0), -- World Trigger (Large AOI)
(@CGUID+56, 36171, 643, 3, 1, -318.366, 888.009, 253.0233, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+57, 36171, 643, 3, 1, -320.656, 719.738, 281.1503, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+58, 36171, 643, 3, 1, -317.957, 928.161, 248.3153, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+59, 36171, 643, 3, 1, -300.109, 887.832, 251.6793, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+60, 36171, 643, 3, 1, -301.368, 723.863, 281.7914, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+61, 36171, 643, 3, 1, -285.714, 799.069, 263.7803, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+62, 36171, 643, 3, 1, -285.38, 818.372, 263.7803, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+63, 36171, 643, 3, 1, -253.316, 801.79, 263.7803, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+64, 36171, 643, 3, 1, -252.236, 813.972, 263.7803, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+65, 36171, 643, 3, 1, -249.599, 805.063, 295.1404, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+66, 36171, 643, 3, 1, -249.599, 805.063, 384.9963, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+67, 36171, 643, 3, 1, -219.151, 835.866, 295.1404, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+68, 36171, 643, 3, 1, -219.061, 774.641, 295.1404, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+69, 36171, 643, 3, 1, -219.151, 835.866, 384.9963, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+70, 36171, 643, 3, 1, -219.061, 774.641, 384.9963, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+71, 36171, 643, 3, 1, -188.321, 805.252, 295.1404, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+72, 36171, 643, 3, 1, -249.599, 805.063, 476.5523, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+73, 36171, 643, 3, 1, -188.321, 805.252, 384.9963, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+74, 36171, 643, 3, 1, -219.151, 835.866, 476.5523, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+75, 36171, 643, 3, 1, -219.061, 774.641, 476.5523, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+76, 36171, 643, 3, 1, -168.722, 966.649, 306.3033, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+77, 36171, 643, 3, 1, -168.613, 980.859, 310.3224, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+78, 36171, 643, 3, 1, -157.358, 954.346, 302.8073, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+79, 36171, 643, 3, 1, -171.681, 998.184, 304.9164, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+80, 36171, 643, 3, 1, -188.321, 805.252, 476.5523, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+81, 36171, 643, 3, 1, -154.003, 964.913, 310.2063, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+82, 36171, 643, 3, 1, -146.424, 955.934, 306.0653, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+83, 36171, 643, 3, 1, -159.903, 996.75, 310.6373, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+84, 36171, 643, 3, 1, -152.712, 982.807, 313.7444, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+85, 36171, 643, 3, 1, -134.991, 940.849, 293.6703, 0.03490658, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+86, 36171, 643, 3, 1, -143.552, 963.455, 310.5244, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+87, 36171, 643, 3, 1, -144.283, 983.316, 230.4773, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+88, 36171, 643, 3, 1, -146.576, 987.587, 314.3933, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+89, 36171, 643, 3, 1, -153.927, 1012.31, 304.4124, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+90, 36171, 643, 3, 1, -146.606, 1002.71, 310.8013, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+91, 36171, 643, 3, 1, -118.108, 954.753, 298.8474, 5.794493, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+92, 36171, 643, 3, 1, -120.719, 998.616, 306.1423, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+93, 36171, 643, 3, 1, -105.349, 1015.8, 285.8954, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+94, 36171, 643, 3, 1, 51.1059, 802.1563, 846.4826, 0, 86400, 0, 0), -- World Trigger (Infinite AOI)
(@CGUID+95, 39616, 643, 3, 1, -411.3646, 778.8055, 262.9503, 1.553343, 86400, 0, 0), -- Naz'jar Invader
(@CGUID+96, 39616, 643, 3, 1, -421.6042, 839.7882, 263.3889, 4.729842, 86400, 0, 0), -- Naz'jar Invader
(@CGUID+97, 39616, 643, 3, 1, 33.43056, 801.8403, 806.4003, 3.228859, 86400, 0, 0), -- Naz'jar Invader
(@CGUID+98, 39616, 643, 3, 1, 33.64236, 797.8368, 806.4003, 3.228859, 86400, 0, 0), -- Naz'jar Invader
(@CGUID+99, 39616, 643, 3, 1, 33.52778, 806.1667, 806.4003, 3.228859, 86400, 0, 0), -- Naz'jar Invader
(@CGUID+100, 39616, 643, 3, 1, 119.2568, 798.9795, 808.2721, 2.551815, 86400, 0, 0), -- Naz'jar Invader
(@CGUID+101, 39616, 643, 3, 1, 115.2176, 801.9673, 808.2831, 3.288332, 86400, 0, 0), -- Naz'jar Invader
(@CGUID+102, 39959, 643, 3, 1, -20.19097, 802.0608, 807.5371, 3.141593, 86400, 0, 0), -- Lady Naz'jar -- Ulthok gauntlet
(@CGUID+103, 39960, 643, 3, 1, -29.20486, 799.5851, 803.6364, 3.141593, 86400, 0, 0), -- Deep Murloc Drudge
(@CGUID+104, 39960, 643, 3, 1, -30.29688, 794.8941, 803.2464, 3.106686, 86400, 0, 0), -- Deep Murloc Drudge
(@CGUID+105, 39960, 643, 3, 1, -32.35243, 798.1597, 801.7277, 3.124139, 86400, 0, 0), -- Deep Murloc Drudge
(@CGUID+106, 39960, 643, 3, 1, -29.51736, 810.2552, 803.2809, 3.193953, 86400, 0, 0), -- Deep Murloc Drudge
(@CGUID+107, 39960, 643, 3, 1, -27.95139, 805.7361, 804.0556, 3.159046, 86400, 0, 0), -- Deep Murloc Drudge
(@CGUID+108, 39960, 643, 3, 1, -31.125, 807.9219, 802.3655, 3.176499, 86400, 0, 0), -- Deep Murloc Drudge
(@CGUID+109, 39960, 643, 3, 1, -34.05556, 810.4774, 801.454, 3.193953, 86400, 0, 0), -- Deep Murloc Drudge
(@CGUID+110, 39960, 643, 3, 1, -25.83854, 796.2708, 805.673, 3.124139, 86400, 0, 0), -- Deep Murloc Drudge
(@CGUID+111, 39960, 643, 3, 1, -25.75174, 799.0087, 805.7594, 3.141593, 86400, 0, 0), -- Deep Murloc Drudge
(@CGUID+112, 39960, 643, 3, 1, -25.79167, 809.467, 805.1479, 3.176499, 86400, 0, 0), -- Deep Murloc Drudge
(@CGUID+113, 40577, 643, 3, 1, -309.972, 810.5327, 260.9942, 3.843446, 86400, 0, 0), -- Naz'jar Sentinel
(@CGUID+114, 40577, 643, 3, 1, 128.2076, 794.8452, 808.3515, 2.66818, 86400, 0, 0), -- Naz'jar Sentinel
(@CGUID+115, 40579, 643, 3, 1, 54.49269, 768.1158, 806.3275, 1.381383, 86400, 0, 0), -- Deep Murloc Hunter
(@CGUID+116, 40579, 643, 3, 1, 50.81648, 768.2577, 806.3407, 1.603071, 86400, 0, 0), -- Deep Murloc Hunter
(@CGUID+117, 40579, 643, 3, 1, 52.91259, 765.3823, 806.3428, 1.521097, 86400, 0, 0), -- Deep Murloc Hunter
(@CGUID+118, 40579, 643, 3, 1, 52.08202, 770.1469, 806.317, 1.447938, 86400, 0, 0), -- Deep Murloc Hunter
(@CGUID+119, 40584, 643, 3, 1, -103.8837, 832.8108, 808.739, 4.572762, 86400, 0, 0), -- Naz'jar Invader
(@CGUID+120, 40584, 643, 3, 1, -135.5764, 831.9948, 808.1715, 4.39823, 86400, 0, 0), -- Naz'jar Invader
(@CGUID+121, 40584, 643, 3, 1, -135.0625, 772.4739, 810.089, 1.448623, 86400, 0, 0), -- Naz'jar Invader
(@CGUID+122, 40586, 643, 3, 1, 191.8125, 802.4305, 807.7212, 3.036873, 86400, 0, 0), -- Lady Naz'jar
-- (@CGUID+123, 40633, 643, 3, 1, 245.5326, 802.2247, 827.077, 3.147335, 86400, 0, 0), -- Naz'jar Honor Guard
(@CGUID+124, 40634, 643, 3, 1, 36.03993, 794.0677, 806.4003, 3.228859, 86400, 0, 0), -- Naz'jar Tempest Witch
(@CGUID+125, 40634, 643, 3, 1, 36.59722, 810.2656, 806.4003, 3.228859, 86400, 0, 0), -- Naz'jar Tempest Witch
(@CGUID+126, 40634, 643, 3, 1, 118.8399, 807.681, 808.2661, 3.300266, 86400, 0, 0), -- Naz'jar Tempest Witch
(@CGUID+128, 40765, 643, 3, 1, 52.17551, 802.6645, 886.1565, 6.198466, 86400, 0, 0), -- Commander Ulthok
(@CGUID+129, 40792, 643, 3, 1, -146.8663, 981.5313, 230.4787, 2.949606, 86400, 0, 0), -- Neptulon
(@CGUID+130, 40825, 643, 3, 1, -164.4549, 636.033, 286.4521, 3.106686, 86400, 0, 0), -- Erunak Stonespeaker
(@CGUID+131, 40925, 643, 3, 1, -309.653, 911.481, 239.8431, 4.692072, 86400, 0, 0), -- Tainted Sentry
(@CGUID+132, 40925, 643, 3, 1, -281.6202, 967.345, 236.7192, 0.5975762, 86400, 0, 0), -- Tainted Sentry
(@CGUID+133, 40925, 643, 3, 1, -228.2951, 977.4132, 231.7018, 3.124139, 86400, 0, 0), -- Tainted Sentry
(@CGUID+134, 40925, 643, 3, 1, -228.2483, 985.9496, 231.6591, 3.071779, 86400, 0, 0), -- Tainted Sentry
(@CGUID+135, 40935, 643, 3, 1, -308.55, 781.698, 260.8929, 1.551982, 86400, 0, 0), -- Gilgoblin Hunter
(@CGUID+136, 40935, 643, 3, 1, -308.396, 736.365, 274.4771, 1.51582, 86400, 0, 0), -- Gilgoblin Hunter
(@CGUID+137, 40935, 643, 3, 1, -312.5597, 781.1208, 261.0979, 1.554883, 86400, 0, 0), -- Gilgoblin Hunter
(@CGUID+138, 40935, 643, 3, 1, -305.4005, 736.2001, 274.541, 1.530632, 86400, 0, 0), -- Gilgoblin Hunter
(@CGUID+139, 40935, 643, 3, 1, -311.3914, 736.5298, 274.4133, 1.537705, 86400, 0, 0), -- Gilgoblin Hunter
(@CGUID+140, 40935, 643, 3, 1, -314.3869, 736.6947, 274.4437, 1.538617, 86400, 0, 0), -- Gilgoblin Hunter
(@CGUID+141, 40935, 643, 3, 1, -302.4391, 672.0989, 279.9454, 0.9424778, 86400, 0, 0), -- Gilgoblin Hunter
(@CGUID+142, 40935, 643, 3, 1, -254.9913, 641.8264, 285.6591, 2.897247, 86400, 0, 0), -- Gilgoblin Hunter
(@CGUID+143, 40935, 643, 3, 1, -252.4879, 646.2882, 285.6189, 3.193953, 86400, 0, 0), -- Gilgoblin Hunter
(@CGUID+144, 40935, 643, 3, 1, -256.1823, 637.0452, 285.7028, 2.530727, 86400, 0, 0), -- Gilgoblin Hunter
(@CGUID+145, 40936, 643, 3, 1, -294.703, 676.158, 280.9214, 3.804818, 86400, 0, 0), -- Faceless Watcher
(@CGUID+146, 40936, 643, 3, 1, -277.727, 651.707, 283.615, 2.740768, 86400, 0, 0), -- Faceless Watcher
(@CGUID+147, 40936, 643, 3, 1, -224.618, 634.016, 287.2314, 2.879793, 86400, 0, 0), -- Faceless Watcher
(@CGUID+148, 40936, 643, 3, 1, -224.863, 642.969, 287.3143, 3.490659, 86400, 0, 0), -- Faceless Watcher
(@CGUID+149, 40943, 643, 3, 1, -317.3824, 736.8595, 274.0358, 1.541071, 86400, 0, 0), -- Gilgoblin Aquamage
(@CGUID+150, 40943, 643, 3, 1, -302.4051, 736.0353, 274.7777, 1.527969, 86400, 0, 0), -- Gilgoblin Aquamage
(@CGUID+151, 40943, 643, 3, 1, -302.1425, 672.6169, 279.9678, 0.9424778, 86400, 0, 0), -- Gilgoblin Aquamage
(@CGUID+152, 40943, 643, 3, 1, -249.1537, 640.908, 288.9556, 2.949227, 86400, 0, 0), -- Gilgoblin Aquamage
(@CGUID+153, 40943, 643, 3, 1, -252.1979, 638.9879, 285.7877, 0.715585, 86400, 0, 0), -- Gilgoblin Aquamage
(@CGUID+154, 40943, 643, 3, 1, -251.5156, 643.8108, 285.8642, 5.270895, 86400, 0, 0), -- Gilgoblin Aquamage
(@CGUID+155, 40943, 643, 3, 1, -246.6615, 643.033, 286.2367, 3.735005, 86400, 0, 0), -- Gilgoblin Aquamage
(@CGUID+156, 40943, 643, 3, 1, -246.9601, 638.0521, 286.1168, 2.373648, 86400, 0, 0), -- Gilgoblin Aquamage
(@CGUID+157, 41096, 643, 3, 1, -409.0035, 839.2552, 262.0498, 4.34587, 86400, 0, 0), -- Naz'jar Spiritmender
(@CGUID+158, 41096, 643, 3, 1, -396.9653, 779.9288, 265.7069, 1.55391, 86400, 0, 0), -- Naz'jar Spiritmender
(@CGUID+159, 41096, 643, 3, 1, 114.5411, 806.8801, 808.2986, 3.281413, 86400, 0, 0), -- Naz'jar Spiritmender
(@CGUID+160, 41096, 643, 3, 1, 123.4074, 804.2207, 808.3248, 3.017606, 86400, 0, 0), -- Naz'jar Spiritmender
(@CGUID+161, 41139, 643, 3, 1, -103.3125, 775.8559, 810.9689, 1.448623, 86400, 0, 0), -- Naz'jar Spiritmender
(@CGUID+162, 41139, 643, 3, 1, -68.9392, 798.405, 796.894, 3.298672, 86400, 0, 0), -- Naz'jar Spiritmender
(@CGUID+163, 41139, 643, 3, 1, -68.0035, 805.835, 796.846, 3.211406, 86400, 0, 0), -- Naz'jar Spiritmender
-- (@CGUID+164, 44404, 643, 3, 1, 191.3464, 749.5135, 829.2922, 1.532863, 86400, 0, 0), -- Naz'jar Tempest Witch
-- (@CGUID+165, 44404, 643, 3, 1, 191.8492, 855.9581, 829.4203, 4.705678, 86400, 0, 0), -- Naz'jar Tempest Witch
-- (@CGUID+166, 44566, 643, 3, 1, -64.0677, 845.455, 310.6913, 2.181662, 86400, 0, 0), -- Ozumat - Neptulon Encounter
(@CGUID+167, 44581, 643, 3, 1, -111.391, 933.094, 273.8753, 5.480334, 86400, 0, 0), -- Ozumat Vehicle
(@CGUID+168, 44656, 643, 3, 1, -103.066, 910.313, 263.1674, 2.164208, 86400, 0, 0), -- Ozumat Add Spawner
(@CGUID+169, 44656, 643, 3, 1, -65.9722, 1031.8, 257.2863, 3.926991, 86400, 0, 0), -- Ozumat Add Spawner
-- (@CGUID+170, 44752, 643, 3, 1, -168.227, 963.314, 306.5663, 0.4886922, 86400, 0, 0), -- Faceless Sapper
-- (@CGUID+171, 44752, 643, 3, 1, -125.307, 1004.49, 306.7143, 3.892084, 86400, 0, 0), -- Faceless Sapper
-- (@CGUID+172, 44752, 643, 3, 1, -166.064, 1005.38, 307.2493, 5.393067, 86400, 0, 0), -- Faceless Sapper
(@CGUID+173, 44864, 643, 3, 1, -153.333, 982.807, 229.5483, 2.792527, 86400, 0, 0), -- Ozumat Combat Trigger
(@CGUID+174, 45030, 643, 3, 1, -74.125, 852.818, 340.5083, 3.5, 86400, 0, 0), -- Ozumat Vehicle, Big
(@CGUID+175, 45620, 643, 3, 1, -406.3862, 769.1049, 261.0743, 3.051136, 86400, 0, 0), -- Naz'jar Soldier
(@CGUID+176, 45620, 643, 3, 1, -422.2592, 830.3921, 261.99, 3.494632, 86400, 0, 0), -- Naz'jar Soldier
(@CGUID+177, 45620, 643, 3, 1, -405.0441, 838.0869, 260.6042, 3.051394, 86400, 0, 0), -- Naz'jar Soldier
(@CGUID+178, 45620, 643, 3, 1, -383.7779, 771.3408, 267.534, 1.45662, 86400, 0, 0), -- Naz'jar Soldier
(@CGUID+179, 45621, 643, 3, 1, -438.3985, 769.5925, 270.3275, 6.070516, 86400, 0, 0), -- Elemental Guard
(@CGUID+180, 45621, 643, 3, 1, -425.698, 829.125, 261.8723, 0.5934119, 86400, 0, 0), -- Elemental Guard
(@CGUID+181, 45621, 643, 3, 1, -409.4748, 769.3851, 260.9753, 6.192729, 86400, 0, 0), -- Elemental Guard
(@CGUID+182, 45621, 643, 3, 1, -408.1309, 838.3661, 260.5045, 6.192995, 86400, 0, 0), -- Elemental Guard
(@CGUID+183, 45621, 643, 3, 1, -441.082, 770.172, 271.5993, 3.473205, 86400, 0, 0), -- Elemental Guard
(@CGUID+184, 45621, 643, 3, 1, -386.7222, 769.1556, 267.5049, 0.6384589, 86400, 0, 0), -- Elemental Guard
(@CGUID+185, 45621, 643, 3, 1, -399.1443, 768.0246, 272.3182, 6.240455, 86400, 0, 0), -- Elemental Guard
(@CGUID+186, 45672, 643, 3, 1, -444.782, 768.9152, 271.5147, 0.7623245, 86400, 0, 0), -- Naz'jar Soldier
(@CGUID+187, 45672, 643, 3, 1, -442.3525, 770.6597, 270.8595, 0.213638, 86400, 0, 0), -- Naz'jar Soldier
(@CGUID+188, 45672, 643, 3, 1, -374.4124, 767.4321, 271.2375, 6.227764, 86400, 0, 0), -- Naz'jar Soldier
(@CGUID+189, 45672, 643, 3, 1, -388.5253, 766.9364, 267.8785, 0.07386602, 86400, 0, 0), -- Naz'jar Soldier
(@CGUID+190, 45672, 643, 3, 1, -378.5621, 767.4927, 270.2175, 0.01812722, 86400, 0, 0), -- Naz'jar Soldier
(@CGUID+191, 45672, 643, 3, 1, -393.4019, 766.5881, 266.9287, 0.06523659, 86400, 0, 0), -- Naz'jar Soldier
(@CGUID+192, 45672, 643, 3, 1, -386.3588, 767.0944, 268.3529, 0.07098394, 86400, 0, 0), -- Naz'jar Soldier
(@CGUID+193, 45672, 643, 3, 1, -402.4066, 766.2921, 265.8636, 6.266971, 86400, 0, 0), -- Naz'jar Soldier
(@CGUID+194, 45672, 643, 3, 1, -362.9419, 765.6232, 274.5611, 6.055465, 86400, 0, 0), -- Naz'jar Soldier
(@CGUID+195, 45672, 643, 3, 1, -359.0598, 764.6697, 275.8528, 6.032681, 86400, 0, 0), -- Naz'jar Soldier
(@CGUID+196, 45672, 643, 3, 1, -355.5537, 763.7807, 277.0328, 6.04871, 86400, 0, 0), -- Naz'jar Soldier
(@CGUID+197, 48983, 643, 3, 1, 115.4983, 802.7986, 808.3495, 6.230825, 86400, 0, 0), -- Geyser
(@CGUID+198, 48983, 643, 3, 1, 137.7569, 855.8611, 807.7711, 5.51524, 86400, 0, 0), -- Geyser
(@CGUID+199, 48983, 643, 3, 1, 138.0781, 749.1441, 807.5905, 0.7504916, 86400, 0, 0), -- Geyser
(@CGUID+200, 48983, 643, 3, 1, 244.849, 855.1302, 807.5911, 3.909538, 86400, 0, 0), -- Geyser
(@CGUID+201, 48983, 643, 3, 1, 245.5052, 749.3125, 807.6003, 2.391101, 86400, 0, 0), -- Geyser
(@CGUID+202, 50272, 643, 3, 1, -616.6441, 808.8472, 245.6277, 3.368485, 86400, 0, 0), -- Legionnaire Nazgrim
(@CGUID+203, 50276, 643, 3, 1, -616.7604, 803.3108, 245.253, 4.747295, 86400, 0, 0), -- Naz'jar Spiritmender
(@CGUID+204, 50276, 643, 3, 1, -611.7274, 815.2101, 245.1277, 0.541052, 86400, 0, 0), -- Naz'jar Spiritmender
(@CGUID+205, 50278, 643, 3, 1, -618.2656, 819.7743, 245.4425, 1.134464, 86400, 0, 0), -- Naz'jar Invader
(@CGUID+206, 50278, 643, 3, 1, -609.007, 807.0625, 244.6244, 0, 86400, 0, 0), -- Naz'jar Invader
(@CGUID+207, 50278, 643, 3, 1, -610.4809, 796.3316, 245.1174, 4.153883, 86400, 0, 0), -- Naz'jar Invader
(@CGUID+208, 51391, 643, 3, 1, -560.2465, 819.1996, 245.3967, 4.904375, 86400, 0, 0), -- Throne of Tides Teleporter
(@CGUID+209, 51395, 643, 3, 1, -14.53993, 796.316, 808.2356, 1.58825, 86400, 0, 0), -- Throne of Tides Teleporter
(@CGUID+210, 53488, 643, 3, 1, -595.5052, 795.4861, 244.8928, 0, 86400, 0, 0), -- Summon Enabler Stalker
(@CGUID+211, 53488, 643, 3, 1, -628.6702, 804.8403, 247.681, 0, 86400, 0, 0), -- Summon Enabler Stalker
(@CGUID+212, 53488, 643, 3, 1, -598.9757, 823.3489, 244.8928, 0, 86400, 0, 0), -- Summon Enabler Stalker
(@CGUID+213, 53488, 643, 3, 1, -567.1198, 810.2656, 244.9734, 0, 86400, 0, 0); -- Summon Enabler Stalker
-- (@CGUID+174, 44950, 0, 1, 1, -0.6934, -3.6412, 1.5434, 0, 86400, 0, 0), -- Unyielding Behemoth (Hand Visual) - !!! on transport (NYI) !!!
-- (@CGUID+129, 40788, 0, 1, 1, 0.39792, 0, 2.68788, 0, 86400, 0, 0), -- Mindbender Ghur'sha - !!! on transport (NYI) !!!
-- (@CGUID+127, 40655, 643, 3, 1, -77.1632, 822.969, 348.0114, 3.246312, 86400, 0, 0), -- Ozumat

DELETE FROM creature_text WHERE entry IN (39959, 40633, 40586, 40788, 40825, 40792, 40765);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
-- Naz'Jar gauntlet
(39959, 0, 0, 'Armies of the depths, wash over our enemies as a tide of death!', 14, 0, 100, 0, 0, 18890, 'Lady Naz''jar'),
(39959, 1, 0, 'Meddlesome gnats! You think us defeated so easily?', 14, 0, 100, 0, 0, 18891, 'Lady Naz''jar'),

(40633, 0, 0, '%s becomes enraged!', 16, 0, 100, 0, 0, 0, 'Naz''jar Honor Guard'),
-- Naz'jar encounter
(40586, 0, 0, 'You have interfered with our plans for the last time, mortals!', 14, 0, 100, 0, 0, 18886, 'Lady Naz''jar'),
(40586, 1, 0, 'Take arms, minions! Rise from the icy depths!', 14, 0, 100, 0, 0, 18892, 'Lady Naz''jar'),
(40586, 2, 0, 'Destroy these intruders! Leave them for the great dark beyond!', 14, 0, 100, 0, 0, 18893, 'Lady Naz''jar'),
(40586, 3, 0, 'Ulthok, stop them...', 14, 0, 100, 0, 0, 18889, 'Lady Naz''jar'),
(40586, 4, 0, 'Depths take you!', 14, 0, 100, 0, 0, 18887, 'Lady Naz''jar'),
(40586, 4, 1, 'The abyss awaits!', 14, 0, 100, 0, 0, 18888, 'Lady Naz''jar'),
-- Ulthok encounter
(40765, 0, 0, 'Iilth vwah, uhn''agth fhssh za.', 14, 0, 100, 0, 0, 18543, 'Commander Ulthok'),
(40765, 1, 0, 'Where one falls, many shall take its place...', 15, 0, 100, 0, 0, 0, 'Commander Ulthok'),
(40765, 2, 0, 'Ywaq maq oou.', 14, 0, 100, 0, 0, 18542, 'Commander Ulthok'),
(40765, 3, 0, 'They do not die.', 15, 0, 100, 0, 0, 0, 'Commander Ulthok'),
-- Erunak encounter
(40788, 0, 0, 'A new host must be found.', 14, 0, 100, 0, 0, 18860, 'Mindbender Ghur''sha'),
(40788, 1, 0, 'Who are your allies?', 14, 0, 100, 0, 0, 18866, 'Mindbender Ghur''sha SAY_MC'),
(40788, 1, 1, 'Give in...', 14, 0, 100, 0, 0, 18662, 'Mindbender Ghur''sha SAY_MC'),
(40788, 1, 2, 'There is only Ghur''sha.', 14, 0, 100, 0, 0, 18864, 'Mindbender Ghur''sha SAY_MC'),
(40788, 2, 0, 'Too weak to serve.', 14, 0, 100, 0, 0, 18662, 'Mindbender Ghur''sha SAY_SLAY'),
(40788, 2, 1, 'Only your memory remains...', 14, 0, 100, 0, 0, 18862, 'Mindbender Ghur''sha SAY_SLAY'),
(40788, 3, 0, 'Is. This. Reality?', 14, 0, 100, 0, 0, 18867, 'Mindbender Ghur''sha SAY_MIND_FOG'),
(40788, 4, 0, 'They are outside the cycle...', 14, 0, 100, 0, 0, 18863, 'Mindbender Ghur''sha SAY_DEATH'),

(40825, 0, 0, 'I thank you, my friends. Forgive me. I... I have grown too weak to be of any assistance.', 14, 0, 100, 0, 0, 18662, 'Erunak Stonespeaker'),
(40825, 1, 0, 'I am... weary. You must carry on without me. I shall take my leave once my strength has returned.', 14, 0, 100, 0, 0, 18664, 'Erunak Stonespeaker'),
-- Ozumat encounter
(40792, 0, 0, 'Ahh - my fearless assistants, I assume.', 14, 0, 100, 0, 0, 19469, 'Neptulon'),
(40792, 1, 0, 'You may yet regret your presence here.', 14, 0, 100, 0, 0, 19470, 'Neptulon'),
(40792, 2, 0, 'As I purify these waters, the servants of filth will surely be stirred. Beware!', 14, 0, 100, 0, 0, 19471, 'Neptulon'),
(40792, 3, 0, 'Patience, guests. The waters are nearly cleansed.', 14, 0, 100, 0, 0, 19475, 'Neptulon'),
(40792, 4, 0, 'The beast has returned! It must not pollute my waters!', 14, 0, 100, 0, 0, 19476, 'Neptulon'),
(40792, 5, 0, 'Augh... Their filthiness stains me!', 14, 0, 100, 0, 0, 19472, 'Neptulon'),
(40792, 6, 0, 'My waters are cleansed! Drink in their power!', 14, 0, 100, 0, 0, 19478, 'Neptulon'),
(40792, 7, 0, 'Behold the power of pure water!', 14, 0, 100, 0, 0, 19477, 'Neptulon'),
(40792, 8, 0, 'Ozumat is vulnerable, strike now!', 41, 0, 100, 0, 0, 0, 'Neptulon'),
(40792, 9, 0, 'My waters are cleansed! Drink in their power!', 14, 0, 100, 0, 0, 19478, 'Neptulon'),
(40792, 10, 0, 'Behold the power of pure water!', 14, 0, 100, 0, 0, 19477, 'Neptulon'),
(40792, 11, 0, 'Ozumat is vulnerable, strike now!', 41, 0, 100, 0, 0, 19477, 'Neptulon');

UPDATE `creature_model_info` SET `BoundingRadius`=0.5, `CombatReach`=1, `Gender` =0 WHERE `DisplayID` = 25204; -- Ozumat Vehicle
UPDATE `creature_model_info` SET `BoundingRadius`=1.65, `CombatReach`=60.5, `Gender` =0 WHERE `DisplayID` = 33322; -- Ozumat
UPDATE `creature_model_info` SET `BoundingRadius`=0.520833, `CombatReach`=2.25, `Gender` =0 WHERE `DisplayID` = 37370; -- Naz'jar Invader
UPDATE `creature_model_info` SET `BoundingRadius`=0.520833, `CombatReach`=2.25, `Gender` =0 WHERE `DisplayID` = 40584; -- Naz'jar Invader
UPDATE `creature_model_info` SET `BoundingRadius`=0.520833, `CombatReach`=2.25, `Gender` =0 WHERE `DisplayID` = 39616; -- Naz'jar Invader
UPDATE `creature_model_info` SET `BoundingRadius`=1.25, `CombatReach`=1.25, `Gender` =1 WHERE `DisplayID` = 37387; -- Naz'jar Spiritmender
UPDATE `creature_model_info` SET `BoundingRadius`=1.25, `CombatReach`=1.25, `Gender` =1 WHERE `DisplayID` = 41139; -- Naz'jar Spiritmender
UPDATE `creature_model_info` SET `BoundingRadius`=1.25, `CombatReach`=1.25, `Gender` =1 WHERE `DisplayID` = 41096; -- Naz'jar Spiritmender
UPDATE `creature_model_info` SET `BoundingRadius`=0.372, `CombatReach`=1.5, `Gender` =0 WHERE `DisplayID` = 36747; -- Legionnaire Nazgrim
UPDATE `creature_model_info` SET `BoundingRadius`=0.5, `CombatReach`=1, `Gender` =2 WHERE `DisplayID` = 37356; -- Throne of Tides Teleporter
UPDATE `creature_model_info` SET `BoundingRadius`=0.351394, `CombatReach`=1.15, `Gender` =2 WHERE `DisplayID` = 32578; -- Elemental Guard
UPDATE `creature_model_info` SET `BoundingRadius`=0.525, `CombatReach`=1.5, `Gender` =2 WHERE `DisplayID` = 32259; -- Mindbender Ghur'sha
UPDATE `creature_model_info` SET `BoundingRadius`=0.520833, `CombatReach`=2.25, `Gender` =0 WHERE `DisplayID` = 37386; -- Naz'jar Soldier
UPDATE `creature_model_info` SET `BoundingRadius`=0.6, `CombatReach`=3, `Gender` =0 WHERE `DisplayID` = 32568; -- Naz'jar Sentinel
UPDATE `creature_model_info` SET `BoundingRadius`=0.14, `CombatReach`=4, `Gender` =0 WHERE `DisplayID` = 32081; -- Neptulon
UPDATE `creature_model_info` SET `BoundingRadius`=0.417, `CombatReach`=1.5, `Gender` =0 WHERE `DisplayID` = 32313; -- Deep Murloc Drudge
UPDATE `creature_model_info` SET `BoundingRadius`=0.417, `CombatReach`=1.5, `Gender` =0 WHERE `DisplayID` = 31539; -- Deep Murloc Drudge
UPDATE `creature_model_info` SET `BoundingRadius`=0.417, `CombatReach`=1.5, `Gender` =0 WHERE `DisplayID` = 32312; -- Deep Murloc Drudge
UPDATE `creature_model_info` SET `BoundingRadius`=1.085, `CombatReach`=1.5, `Gender` =1 WHERE `DisplayID` = 34342; -- Lady Naz'jar
UPDATE `creature_model_info` SET `BoundingRadius`=0.417, `CombatReach`=1.5, `Gender` =0 WHERE `DisplayID` = 32311; -- Deep Murloc Drudge
UPDATE `creature_model_info` SET `BoundingRadius`=1.25, `CombatReach`=1.25, `Gender` =1 WHERE `DisplayID` = 37388; -- Naz'jar Tempest Witch
UPDATE `creature_model_info` SET `BoundingRadius`=0.675, `CombatReach`=3.375, `Gender` =0 WHERE `DisplayID` = 32348; -- Naz'jar Honor Guard
UPDATE `creature_model_info` SET `BoundingRadius`=0.93, `CombatReach`=4, `Gender` =2 WHERE `DisplayID` = 33792; -- Commander Ulthok
UPDATE `creature_model_info` SET `BoundingRadius`=0.347222, `CombatReach`=0.5, `Gender` =0 WHERE `DisplayID` = 31982; -- Gilgoblin Hunter
UPDATE `creature_model_info` SET `BoundingRadius`=0.347222, `CombatReach`=0.5, `Gender` =0 WHERE `DisplayID` = 32121; -- Gilgoblin Aquamage
UPDATE `creature_model_info` SET `BoundingRadius`=0.15278, `CombatReach`=0.5, `Gender` =2 WHERE `DisplayID` = 33845; -- Unstable Corruption
UPDATE `creature_model_info` SET `BoundingRadius`=0.62, `CombatReach`=6, `Gender` =2 WHERE `DisplayID` = 31674; -- Faceless Watcher
UPDATE `creature_model_info` SET `BoundingRadius`=0.397228, `CombatReach`=1.3, `Gender` =2 WHERE `DisplayID` = 33846; -- Tainted Sentry
UPDATE `creature_model_info` SET `BoundingRadius`=0.39, `CombatReach`=1, `Gender` =2 WHERE `DisplayID` = 23767; -- World Trigger (Friendly + Invis Man)
UPDATE `creature_model_info` SET `BoundingRadius`=0.1, `CombatReach`=0.2, `Gender` =2 WHERE `DisplayID` = 16946; -- Unyielding Behemoth (Hand Visual)
UPDATE `creature_model_info` SET `BoundingRadius`=0.3, `CombatReach`=50, `Gender` =0 WHERE `DisplayID` = 34135; -- Ozumat
UPDATE `creature_model_info` SET `BoundingRadius`=0.31, `CombatReach`=1, `Gender` =2 WHERE `DisplayID` = 32708; -- Faceless Sapper

UPDATE creature_template SET ScriptName = 'npc_throne_of_the_tides_teleporter' WHERE entry IN (51391, 51395);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (50278, 50276, 50272, 40825, 45620, 39616, 41096, 45672, 39960, 40584, 41139, 40579, 40634, 40633, 44404, 40935, 40943);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(50278, 1, 34058, 0, 0), -- Naz'jar Invader
(50276, 1, 58871, 0, 0), -- Naz'jar Spiritmender
(50272, 1, 30848, 0, 0), -- Legionnaire Nazgrim
(40825, 1, 55124, 55124, 0), -- Erunak Stonespeaker
(45620, 1, 13632, 0, 0), -- Naz'jar Soldier
(39616, 1, 34058, 0, 0), -- Naz'jar Invader
(41096, 1, 58871, 0, 0), -- Naz'jar Spiritmender
(45672, 1, 13632, 0, 0), -- Naz'jar Soldier
(39960, 1, 14535, 0, 0), -- Deep Murloc Drudge
(40584, 1, 34058, 0, 0), -- Naz'jar Invader
(41139, 1, 58871, 0, 0), -- Naz'jar Spiritmender
(40579, 1, 14535, 0, 0), -- Deep Murloc Hunter
(40634, 1, 58873, 0, 0), -- Naz'jar Tempest Witch
(40633, 1, 38211, 0, 0), -- Naz'jar Honor Guard
(44404, 1, 58873, 0, 0), -- Naz'jar Tempest Witch
(40935, 1, 55146, 0, 0), -- Gilgoblin Hunter
(40943, 1, 29107, 0, 0); -- Gilgoblin Aquamage

UPDATE creature_template SET InhabitType = 4 WHERE entry IN (22515, 36171, 40655, 44581, 44656, 45030, 44566, 40633, 49084, 44404, 49093);
UPDATE creature_template SET InhabitType = 4 WHERE entry IN (45672, 45621, 41096, 45620, 39616, 40584, 41139, 40765, 49086, 49085, 49064, 50277, 49090); -- First Trash pack, Ulthok
UPDATE creature_template SET modelid1 = 25204 WHERE entry IN (45030, 44581); -- Ozumat Vehicle - 32911 default

DELETE FROM areatrigger_scripts WHERE entry IN (5873, 6017, 6018, 5806, 5834, 6774);
INSERT INTO areatrigger_scripts (entry, ScriptName) VALUES
(5873, 'at_tott_ulthok_room'),
(5806, 'at_tott_first_tunnel'),
(5834, 'at_tott_second_tunnel'),
(6017, 'at_tott_tentacle_right'),
(6018, 'at_tott_tentacle_left'),
(6774, 'at_toott_nazjar_gauntlet');

DELETE FROM conditions WHERE SourceEntry IN (76953, 74563, 74568, 86630, 94490, 96042);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 76953, 0, 35, 1, 10, 1, 0, '', 'Purify - target World Trigger - further than 10m'), -- Neptulon
(13, 1, 76953, 0, 35, 1, 120, 2, 0, '', 'Purify - target World Trigger - within 120m'),
(13, 1, 76953, 0, 31, 3, 36171, 0, 0, '', 'Purify - target World Trigger'),
(13, 1, 74563, 0, 31, 3, 39959, 0, 0, '', 'Leash - Target Lady Naz''jar'), -- Ulthok gauntlet
(13, 1, 74568, 0, 31, 3, 39959, 0, 0, '', 'Leash - Target Lady Naz''jar'),
(13, 1, 86630, 0, 31, 3, 40655, 0, 0, '', 'Shock Defense - Target Ozumat'), -- Cinematic
(13, 1, 94490, 0, 31, 3, 40655, 0, 0, '', 'Shock Defense - Target Ozumat'), -- Cinematic
(13, 1, 96042, 0, 31, 3, 40655, 0, 0, '', 'Shock Defense - Target Ozumat'); -- Cinematic


DELETE FROM spell_script_names WHERE spell_id = 77229;
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(77229, 'spell_tott_camera');

-- Ozumat @ the Elevator platform
-- Vehicle seat controls the animation
-- Seat 0: idle, Seat 1: Shock Defense, Seat 2: swimming
-- 377.5203 Y: 982.3252 Z: 511.5184 - move position
DELETE FROM npc_spellclick_spells WHERE npc_entry = 45030;
INSERT INTO npc_spellclick_spells (npc_entry, spell_id, cast_flags, user_type) VALUES
(45030, 46598, 1, 0);
DELETE FROM vehicle_template_accessory WHERE entry = 45030;
INSERT INTO vehicle_template_accessory (entry, accessory_entry, seat_id, minion, description, summontype, summontimer) VALUES
(45030, 40655, 0, 0, 'Ozumat Vehicle Big - Ozumat', 6, 30000); -- Ozumat hugging the elevator - idle
UPDATE creature_template SET flags_extra = flags_extra | 0x20000000 WHERE entry = 45030; -- Attackable passengers
UPDATE creature_template SET ScriptName = '' WHERE entry = 45030;
UPDATE creature_template SET ScriptName = 'npc_ozumat_cinematic' WHERE entry = 40655;

DELETE FROM creature_template_aura WHERE entry IN (53488, 36171, 50278, 50276, 51391, 45621, 40825, 22517, 40792, 49094, 51395, 40923, 22515, 44950, 39960, 40655, 49066, 49072, 44841, 49061, 44834, 49063);
INSERT INTO creature_template_aura (entry, aura) VALUES
(49063, 83607), -- Blight of Ozumat - Blight DoT
(44834, 83607), -- Blight of Ozumat - Blight DoT
(53488, 99201), -- Summon Enabler Stalker - Summon Enabler
(50278, 29266), -- Naz'jar Invader - Permanent Feign Death
(50276, 29266), -- Naz'jar Spiritmender - Permanent Feign Death
(51391, 95293), -- Throne of Tides Teleporter - Teleporter Base Visual
(45621, 85211), -- Elemental Guard - Water Bolt
(40825, 76616), -- Erunak Stonespeaker - Enslave
(22517, 76345), -- World Trigger (Large AOI) - Water Leak
-- (40792, 76952), -- Neptulon - Purify
(51395, 95293), -- Throne of Tides Teleporter - Teleporter Base Visual
(40923, 76362), -- Unstable Corruption - Unstable Corruption Growth
(39960, 74563), -- Deep Murloc Drudge - Murloc Leash Visual
(39960, 74568), -- Deep Murloc Drudge - Murloc Leash Visual
(44950, 83976), -- Unyielding Behemoth (Hand Visual) - Shrink
(49066, 74563), -- Deep Murloc Drudge H - Murloc Leash Visual
(49066, 74568), -- Deep Murloc Drudge H - Murloc Leash Visual
-- (49094, 76952), -- Neptulon H
(49072, 76616), -- Erunak Stonespeaker H
(44841, 83665), -- Blight Beast - Kte Add Visual
(49061, 83665), -- Blight Beast - Kte Add Visual H
(44841, 83970), -- Blight Beast - Aura of Dread
(49061, 83970); -- Blight Beast - Aura of Dread H
-- (22515, 82953), -- World Trigger - Ozumat Ink
-- (36171, 85170), -- World Trigger (Infinite AOI) - Shock Defense
-- (40765, 76017), -- Commander Ulthok - Ulthok Intro Visual State
-- (18721, 83357), -- World Trigger (Friendly + Invis Man) - Summon Murloc Add Periodic
-- (40584, 74048), -- Naz'jar Invader - Water Window Jump Through Visual
-- (41139, 74048), -- Naz'jar Spiritmender - Water Window Jump Through Visual
-- (40633, 75808), -- Naz'jar Honor Guard - Water Window Break Visual
-- (44404, 75808), -- Naz'jar Tempest Witch - Water Window Break Visual
-- (39616, 74048), -- Naz'jar Invader - Water Window Jump Through Visual
-- (41096, 74048), -- Naz'jar Spiritmender - Water Window Jump Through Visual
-- (44566, 65219), -- Ozumat - -Unknown-
-- (39959, 74563), -- Lady Naz'jar - Murloc Leash Visual casted by Deep Murloc Drudge
-- (39959, 74568), -- Lady Naz'jar - Murloc Leash Visual casted by Deep Murloc Drudge

-- ----------
-- TRASH AI
-- ----------

UPDATE creature_template SET ScriptName = 'npc_tott_nazjar_spiritmender' WHERE entry IN (41096, 41139);
UPDATE creature_template SET AIName = '', ManaModifier = 2 WHERE entry IN (41096, 50277); -- Naz'jar Spiritmender
UPDATE creature_template SET ScriptName = 'npc_faceless_watcher' WHERE entry = 40936;
UPDATE creature_template SET ScriptName = 'npc_tott_nazjar_invader' WHERE entry IN (39616, 40584);
UPDATE creature_template SET ScriptName = 'npc_nazjar_spirit_witch' WHERE entry IN (40634, 44404); -- Naz'jar Tempest Witch
UPDATE creature_template SET AIName = '', ManaModifier = 2 WHERE entry IN (44404, 49093, 40634, 49092); -- Tempest Witch


UPDATE creature_template SET HealthModifier = 1	 WHERE entry = 40935; -- 10N Gilgoblin Hunter 30951
UPDATE creature_template SET HealthModifier = 3.12952731737262	 WHERE entry = 49078; -- 25N Gilgoblin Hunter 96862
UPDATE creature_template SET HealthModifier = 8 WHERE entry = 40925; -- 10N Tainted Sentry 247608
UPDATE creature_template SET HealthModifier = 25.0363477755161, minlevel = 85, maxlevel = 85 WHERE entry = 49102; -- 25N Tainted Sentry 774900

-- Naz'jar Sentinel
SET @ENTRY := 40577;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,6,5000,10000,15000,25000,11,76721,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Nazjar Sentinel - Cast Waterlogged");

-- Naz'jar Tempest Witch
-- SET @ENTRY := 40634;
-- SET @SOURCETYPE := 0;
-- DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
-- UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
-- INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
-- (@ENTRY,@SOURCETYPE,0,0,0,0,100,6,2000,5000,3000,6000,11,75813,0,0,0,0,0,5,0,0,0,0.0,0.0,0.0,0.0,"Nazjar Tempest Witch - Cast Chain Lightning"),
-- (@ENTRY,@SOURCETYPE,1,0,0,0,100,6,5000,10000,13000,20000,11,75992,0,0,0,0,0,5,0,0,0,0.0,0.0,0.0,0.0,"Nazjar Temepst Witch - Cast Lightning Surge");

-- Naz'jar Tempest Witch (Lady Naz'jar)
-- SET @ENTRY := 44404;
-- SET @SOURCETYPE := 0;
-- DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
-- UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
-- INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
-- (@ENTRY,@SOURCETYPE,0,0,0,0,100,6,2000,5000,3000,6000,11,75813,0,0,0,0,0,5,0,0,0,0.0,0.0,0.0,0.0,"Nazjar Tempest Witch - Cast Chain Lightning"),
-- (@ENTRY,@SOURCETYPE,1,0,0,0,100,6,5000,10000,13000,20000,11,75992,0,0,0,0,0,5,0,0,0,0.0,0.0,0.0,0.0,"Nazjar Temepst Witch - Cast Lightning Surge");

-- Naz'jar Honor Guard (Lady Naz'jar)
SET @ENTRY := 40633;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@ENTRY,@SOURCETYPE, '0', '0', '0', '0', '100', '0', '6000', '6000', '6000', '6000', '11', '75907', '0', '0', '0', '0', '0', '5', '0', '0', '0', '0', '0', '0', '0', 'Raufen - Arc Slash'),
(@ENTRY,@SOURCETYPE, '1', '0', '0', '0', '100', '0', '15000', '15000', '15000', '15000', '11', '75998', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - Enrage');

-- Unyielding Behemoth (Ozumat)
SET @ENTRY := 44648;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,6,5000,10000,15000,25000,11,83985,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Unyielding Behemoth - Cast Blight Spray");

-- Vicious Mindlasher (Ozumat)
SET @ENTRY := 44715;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,6,3000,6000,4000,8000,11,83914,0,0,0,0,0,5,0,0,0,0.0,0.0,0.0,0.0,"Vicious Mindlasher - Cast Shadow Bolt"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,6,6000,12000,15000,25000,11,83915,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Vicious Mindlasher - Cast Brain Spike");

-- -- Faceless Watcher
-- SET @ENTRY := 40936;
-- SET @SOURCETYPE := 0;
-- DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
-- UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
-- INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
-- (@ENTRY,@SOURCETYPE,0,0,0,0,100,6,4000,12000,16000,28000,11,76590,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Faceless Watcher - Cast Ground Pound");

-- Gilgoblin Aquamage
SET @ENTRY := 40943;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,6,2000,4000,3000,6000,11,76535,0,0,0,0,0,5,0,0,0,0.0,0.0,0.0,0.0,"Gilgoblin Aquamage - Cast Frost Bolt"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,6,5000,10000,10000,25000,11,76560,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Gilgoblin Aquamage - Cast Tsunami");

-- Tainted Sentry
SET @ENTRY := 40925;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,6,2000,10000,15000,25000,11,76634,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Tainted Sentry - Cast Swell");

-- ----------
-- LADY NAZ'JAR
-- ----------

UPDATE creature_template SET difficulty_entry_1=49079, DamageModifier = 15, baseattacktime = 2000, minlevel=82, maxlevel=82, mechanic_immune_mask=617299711, ScriptName='boss_lady_nazjar' WHERE (entry=40586);
UPDATE creature_template SET minlevel=87, maxlevel=87, DamageModifier = 40, baseattacktime = 2000, faction=16, mechanic_immune_mask=617299711, ScriptName='', flags_extra=flags_extra|1 WHERE (entry=49079);
DELETE FROM creature_template_currency WHERE entry = 49079;
INSERT INTO creature_template_currency VALUES
(49079, 395, 70);

DELETE FROM conditions WHERE SourceTypeOrReferenceId = 13 AND SourceEntry = 75690;
INSERT INTO conditions (SourceTypeOrReferenceId, SourceGroup, SourceEntry, ElseGroup, ConditionTypeOrReference, ConditionValue1, ConditionValue2, ConditionValue3, ErrorTextId, ScriptName, Comment) VALUES
(13, 1, 75690, 0, 31, 3, 44404, 0, 0, '', 'Waterspout - target Naz''jar Tempest Witch'), -- Ulthok gauntlet
(13, 1, 75690, 1, 31, 3, 40633, 0, 0, '', 'Waterspout - target Naz''jar Honor Guard');

DELETE FROM creature_template_aura WHERE entry IN (48571, 40597);
INSERT INTO creature_template_aura (entry, aura) VALUES
(48571, 90440), -- Waterspout
(40597, 75699); -- Geyser - Geyser Visual

DELETE FROM spell_script_names WHERE spell_id = 90484;
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(90484, 'spell_waterspout_periodic');

DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 90484;

UPDATE creature_template SET minlevel=85, maxlevel=85, faction=14, npcflag=33554432, speed_walk=0.5, speed_run=0.5, unit_class=1, unit_flags=0, dynamicflags=8, type_flags=0, VehicleId=502, flags_extra=130 WHERE (entry=48571); -- Waterspout
UPDATE creature_template SET minlevel=85, maxlevel=85, faction=14, AIName='SmartAI', flags_extra=130 WHERE (entry=40597); -- Geyser
DELETE FROM smart_scripts WHERE entryorguid = '40597';
UPDATE creature_template SET ScriptName = 'npc_nazjar_geyser' WHERE entry = 40597; -- Geyser (summon)
-- INSERT INTO smart_scripts (entryorguid, source_type, id, link, event_type, event_phase_mask, event_chance, event_flags, event_param1, event_param2, event_param3, event_param4, action_type, action_param1, action_param2, action_param3, action_param4, action_param5, action_param6, target_type, target_param1, target_param2, target_param3, target_x, target_y, target_z, target_o, comment) VALUES
-- (40597, 0, 0, 0, 1, 0, 100, 0, 6000, 6000, 10000, 10000, 11, 75700, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Geyser Knockback');

UPDATE creature_template SET flags_extra = 128 WHERE entry = 48983; -- Geyser (outer ring)

-- Add waypoints
DELETE FROM waypoint_spline_data WHERE c_entry IN (40633, 44404);
INSERT INTO waypoint_spline_data (c_entry, path_id, wp_id, position_x, position_y, position_z) VALUES
(40633, 0, 1, 250.9375, 802.25, 828.8116), -- Naz'jar Honor Guard
(40633, 0, 2, 249.9375, 802.25, 828.8116),
(40633, 0, 3, 234.5139, 802.1614, 822.7377),
(40633, 0, 4, 208.7847, 802.2274, 808.3681),
(40633, 0, 5, 208.7847, 802.2274, 808.3681),
(44404, 1, 1, 191.2154, 744.6008, 830.6442), -- Naz'jar Tempest Witch 1
(44404, 1, 2, 191.1979, 745.6007, 830.6442),
(44404, 1, 3, 191.7292, 759.5989, 825.8076),
(44404, 1, 4, 191.4826, 784.6146, 808.3681),
(44404, 1, 5, 191.4826, 784.6146, 808.3681),
(44404, 2, 1, 191.9778, 860.5397, 831.4933), -- Naz'jar Tempest Witch 2
(44404, 2, 2, 191.8733, 859.5452, 831.4933),
(44404, 2, 3, 191.776, 845.0608, 823.1224),
(44404, 2, 4, 191.8229, 820.0486, 808.3681),
(44404, 2, 5, 191.8229, 820.0486, 808.3681);

-- ----------
-- Commander Ulthok
-- ----------

DELETE FROM spell_target_position WHERE id = 82960;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`) VALUES
(82960, 0, 643, 60, 802, 806, 0); -- Ulthok Intro Jump

DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 76018;
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(76018, -76017, 1, 'Ulthok Jump Effect - remove visual');

UPDATE creature_template SET difficulty_entry_1 = 49064, minlevel = 82, maxlevel = 82, exp = 3, DamageModifier = 15, mechanic_immune_mask = 650854399, ScriptName = 'boss_commander_ulthok' WHERE (entry = 40765);
UPDATE creature_template SET  DamageModifier = 35, minlevel = 87, maxlevel = 87, faction = 26, mechanic_immune_mask = 650854399, flags_extra = flags_extra|1 WHERE (entry = 49064);

UPDATE creature_template SET difficulty_entry_1 = 49065, minlevel = 80, maxlevel = 80, faction = 14, unit_flags = 6, flags_extra = 130 WHERE (entry = 40784); -- Dark Void
DELETE FROM creature_template_aura WHERE entry = 40784;
INSERT INTO creature_template_aura (entry, aura) VALUES
(40784, 76066); -- Dark Void - Dark Fissure

DELETE FROM creature_template_aura WHERE entry = 49065;
INSERT INTO creature_template_aura (entry, aura) VALUES
(49065, 91371); -- Earth Shards
UPDATE creature_template SET minlevel = 85, maxlevel = 85, faction = 16, flags_extra = 130 WHERE (entry = 49065);

UPDATE creature_template SET VehicleId = 780 WHERE entry IN (40765, 49064); -- Ulthok

-- Dark Fissure handling
DELETE FROM spell_script_names WHERE spell_id = 91375;
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(91375, 'spell_ulthok_dark_fissure');

UPDATE gameobject_template SET ScriptName='go_throne_of_tides_defence_system' WHERE (entry = 203199);

-- ----------
-- Erunak Stonespeaker
-- ----------

UPDATE creature_template SET ScriptName = 'boss_mindbender_ghursha' WHERE entry = 40788;
UPDATE creature_template SET ScriptName = 'boss_erunak_stonespeaker' WHERE entry = 40825;

-- Mind Fog
DELETE FROM creature_template_aura WHERE entry IN (45469, 40861);
INSERT INTO creature_template_aura (entry, aura) VALUES
(45469, 84935), -- Earth Shards
(40861, 76230), -- Mind Fog - Damage
(40861, 76231); -- Mind Fog - Dummy

-- Enslave
DELETE FROM `spell_script_names` WHERE `spell_id` IN (76207, 91413);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(76207, 'spell_mindbender_enslave'),
(91413, 'spell_mindbender_enslave');

DELETE FROM npc_spellclick_spells WHERE npc_entry = 40825;
INSERT INTO npc_spellclick_spells (npc_entry, spell_id, cast_flags, user_type) VALUES
(40825, 46598, 1, 0);
DELETE FROM vehicle_template_accessory WHERE entry = 40825;
INSERT INTO vehicle_template_accessory (entry, accessory_entry, seat_id, minion, description, summontype, summontimer) VALUES
(40825, 40788, 0, 0, 'Erunak Stonespeaker & Mindbender Ghursha', 6, 30000);

-- ----------
-- Neptulon
-- ----------

UPDATE creature_template SET ScriptName = 'npc_neptulon' WHERE entry = 40792;
UPDATE creature_template SET faction = 2263, gossip_menu_id = 11469 WHERE entry IN (40792, 49094);
UPDATE creature_template SET VehicleId = 1438, faction = 14, unit_flags = 64, unit_flags2 = 134250496, InhabitType = 4, ScriptName = 'npc_ozumat_neptulon' WHERE entry = 44566;
UPDATE creature_template SET ScriptName = 'npc_faceless_sapper' WHERE entry = 44752;
UPDATE creature SET orientation = orientation - 3.14 WHERE id = 44581; -- Ozumat Vehicle
UPDATE creature_template SET flags_extra = flags_extra | 0x20000000 WHERE entry = 44581;
UPDATE creature_template SET modelid1 = 11686, modelid2 = 11686 WHERE entry = 44581;
UPDATE creature_template SET faction = 1771 WHERE entry IN (44658, 49068, 44648, 44715, 44841, 44752, 49104, 49107, 49061, 49073); -- Adds
UPDATE creature_template SET faction = 14 WHERE entry IN (44834, 49063); -- Blight of Ozumat
UPDATE creature_template SET InhabitType = 1, flags_extra = 128 WHERE entry IN (44801, 49062);
UPDATE creature_template SET minlevel = 86, maxlevel = 86 WHERE entry = 49073; -- Faceless Sapper (1)

DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 83120;
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(83120, 83585, 1, 'Globe Impact - cast Ozumat Blight');

DELETE FROM conditions WHERE SourceTypeOrReferenceId = 13 AND SourceEntry IN (83606, 83463, 84037, 83360, 83437, 83441, 83648);
INSERT INTO conditions (SourceTypeOrReferenceId, SourceGroup, SourceEntry, ElseGroup, ConditionTypeOrReference, ConditionValue1, ConditionValue2, ConditionValue3, ErrorTextId, ScriptName, Comment) VALUES
(13, 1, 83606, 0, 31, 3, 40792, 0, 0, '', 'Summon Blight of Ozumat - target Neptulon'),
(13, 1, 83463, 0, 31, 3, 40792, 0, 0, '', 'Entangling Grasp - target Neptulon'),
(13, 1, 84037, 0, 31, 3, 44566, 0, 0, '', 'Pure Water - target Ozumat'),
(13, 1, 83360, 0, 31, 3, 44656, 0, 0, '', 'Summon Murloc Add Trigger - target Ozumat Add Spawner'),
(13, 1, 83437, 0, 31, 3, 44656, 0, 0, '', 'Summon Lt Add Trigger - target Ozumat Add Spawner'),
(13, 1, 83441, 0, 31, 3, 44656, 0, 0, '', 'Summon Caster Add Trigger - target Ozumat Add Spawner'),
(13, 1, 83648, 0, 31, 3, 44656, 0, 0, '', 'Summon Kite Add Trigger - target Ozumat Add Spawner');

-- Unyielding Behemoth
DELETE FROM creature_template_aura WHERE entry In (44950, 44801, 49062);
INSERT INTO creature_template_aura (entry, aura) VALUES
(44801, 83525),
(49062, 83525),
(44950, 83976);
UPDATE creature_template SET VehicleId = 1066 WHERE entry IN (44648, 49104);
DELETE FROM npc_spellclick_spells WHERE npc_entry = 44648;
INSERT INTO npc_spellclick_spells (npc_entry, spell_id, cast_flags, user_type) VALUES
(44648, 46598, 1, 0);
DELETE FROM vehicle_template_accessory WHERE entry = 44648;
INSERT INTO vehicle_template_accessory (entry, accessory_entry, seat_id, minion, description, summontype, summontimer) VALUES
(44648, 44950, 0, 0, 'Unyielding Behemoth - Hand Visual', 6, 30000);

-- Add movement
DELETE FROM spell_target_position WHERE id IN (83240, 83241, 83653, 83652);
INSERT INTO spell_target_position (id, EffectIndex, MapID, PositionX, PositionY, PositionZ, Orientation) VALUES
(83240, 0, 643, -95.2135, 1014.13, 253.908, 0), -- Charge to window
(83241, 0, 643, -122.2784, 1007.233,230.0107, 0), -- Jump to ground
(83653, 0, 643, -127.332, 930.429, 253.371, 0), -- Charge to window
(83652, 0, 643, -136.6606, 945.9357, 231.4192, 0); -- Jump to ground
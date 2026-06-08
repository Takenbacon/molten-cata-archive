-- Vision of the Dead
DELETE FROM `creature` WHERE `id` = '17133';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(60033, 17133, 530, 1, 1, 0, 0, -2876.310, 8042.550, -26.192, 5.221, 300, 5, 0, 6116, 0, 1, 0, 0, 0, 0),
(60034, 17133, 530, 1, 1, 0, 0, -2910.910, 8016.220, -19.812, 5.498, 300, 5, 0, 6116, 0, 1, 0, 0, 0, 0),
(60035, 17133, 530, 1, 1, 0, 0, -2952.390, 8188.090, -32.330, 4.919, 300, 5, 0, 6116, 0, 1, 0, 0, 0, 0),
(60036, 17133, 530, 1, 1, 0, 0, -2275.550, 8536.590, -22.779, 2.095, 300, 5, 0, 6116, 0, 1, 0, 0, 0, 0),
(60037, 17133, 530, 1, 1, 0, 0, -2411.950, 8613.670, -26.243, 2.425, 300, 5, 0, 6116, 0, 1, 0, 0, 0, 0),
(60038, 17133, 530, 1, 1, 0, 0, -2508.960, 8588.020, -30.071, 4.194, 300, 5, 0, 6116, 0, 1, 0, 0, 0, 0),
(60039, 17133, 530, 1, 1, 0, 0, -2895.470, 8388.270, -30.439, 6.173, 300, 5, 0, 6116, 0, 1, 0, 0, 0, 0),
(60040, 17133, 530, 1, 1, 0, 0, -2801.830, 8518.930, -31.371, 0.068, 300, 5, 0, 6116, 0, 1, 0, 0, 0, 0),
(60041, 17133, 530, 1, 1, 0, 0, -2584.120, 8624.380, -28.457, 1.473, 300, 5, 0, 6116, 0, 1, 0, 0, 0, 0),
(60042, 17133, 530, 1, 1, 0, 0, -2645.180, 8684.840, -19.338, 1.594, 300, 5, 0, 6116, 0, 1, 0, 0, 0, 0),
(60043, 17133, 530, 1, 1, 0, 0, -2158.460, 8686.800, 5.226, 1.563, 300, 5, 0, 6116, 0, 1, 0, 0, 0, 0),
(60044, 17133, 530, 1, 1, 0, 0, -1217.620, 8319.800, 10.785, 1.410, 300, 5, 0, 6116, 0, 1, 0, 0, 0, 0),
(60045, 17133, 530, 1, 1, 0, 0, -1149.510, 8517.640, 31.688, 0.013, 300, 5, 0, 6116, 0, 1, 0, 0, 0, 0),
(60046, 17133, 530, 1, 1, 0, 0, -1486.010, 8759.600, 28.743, 1.479, 300, 5, 0, 6116, 0, 1, 0, 0, 0, 0),
(60047, 17133, 530, 1, 1, 0, 0, -1853.950, 8854.380, 31.693, 3.581, 300, 5, 0, 6116, 0, 1, 0, 0, 0, 0);

-- Frankly, It Makes No Sense...
UPDATE `gameobject_template` SET `ScriptName`='go_arcano_control_unit' WHERE `entry` IN('185008', '185009', '185010');
DELETE FROM `spell_script_names` WHERE `spell_id` = '37851';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('37851', 'spell_gen_tag_greater_felfire_diemetradon');

-- The Sporelings' Plight
UPDATE `gameobject_template` SET `flags`='0' WHERE (`entry`='182069');

-- Disrupt Their Reinforcements
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-60' WHERE (`item`='28513');

-- Enraged Spirits of Water
DELETE FROM `spell_area` WHERE (`spell`='36107') AND (`area`='3750');
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES ('36107', '3750', '0', '0', '0', '0', '2', '0', '64', '11');

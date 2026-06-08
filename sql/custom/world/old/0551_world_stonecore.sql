
-- Trash
DELETE FROM creature_text WHERE entry IN (43537, 43391);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(43537, 1, 0, '%s begins to transform into a Force of Earth!', 16, 0, 100, 0, 0, 0, 'Stonecore Earthshaper'),
(43391, 0, 0, 'Follow me if you dare!', 14, 0, 100, 0, 0, 21783, 'Millhouse Manastorm'),
(43391, 0, 1, 'It''s time for a tactical retreat!', 14, 0, 100, 0, 0, 21784, 'Millhouse Manastorm'),
(43391, 1, 0, 'You''re gonna be sorry!', 14, 0, 100, 0, 0, 21785, 'Millhouse Manastorm'),
(43391, 1, 1, 'Don''t say I didn''t warn ya!', 14, 0, 100, 0, 0, 21786, 'Millhouse Manastorm'),
(43391, 3, 0, 'Ah-ha! I''ve got you right where I want you!', 14, 0, 100, 0, 0, 21787, 'Millhouse Manastorm'),
(43391, 4, 0, 'Now... witness the full power of Millhouse Manastorm!', 14, 0, 100, 0, 0, 21788, 'Millhouse Manastorm'),
(43391, 5, 0, 'Prison taught me one very important lesson, well, two if you count how to hold your soap, but yes! SURVIVAL!', 14, 0, 100, 0, 0, 21789, 'Millhouse Manastorm');

DELETE FROM waypoint_spline_data WHERE c_entry = 43391;
INSERT INTO waypoint_spline_data (c_entry, path_id, wp_id, position_x, position_y, position_z) VALUES
(43391, 0, 1, 932.676, 969.002, 316.288),
(43391, 0, 2, 959.864, 935.186, 314.291),
(43391, 0, 3, 983.392, 890.182, 304.673),
(43391, 1, 1, 1005.68, 876.84, 300.709),
(43391, 1, 2, 1041.49, 869.239, 295.764),
(43391, 1, 3, 1059.44, 867.264, 293.76),
(43391, 2, 1, 1080.99, 866.177, 290.56),
(43391, 2, 2, 1117.03, 866.651, 286.979),
(43391, 2, 3, 1149.92, 885.75, 284.964);

DELETE FROM `spell_dbc` WHERE `id` = 300002;
INSERT INTO `spell_dbc` (`id`, `attributes`, `durationIndex`, `rangeIndex`, `spellAuraOptionsId`, castingTimeIndex, spellIconId, spellInterruptsId) VALUES
(300002, 0x0, 21, 1, 0, 0, 0, 671); -- Socialize aura

DELETE FROM `spelleffect_dbc` WHERE `id` = 300009;
INSERT INTO `spelleffect_dbc` (`id`, `effect`, `effectAmplitude`, `effectApplyAuraName`, `effectBasePoints`, `effectMiscValue`, `effectImplicitTargetA`, `effectImplicitTargetB`, `effectIndex`, `effectSpellId`) VALUES
(300009, 6, 500, 226, 0, 0, 1, 0, 0, 300002);

DELETE FROM dbc_spell WHERE ID = 300002;
INSERT INTO dbc_spell (ID, name, name_subtext, description, aura_description) VALUES
(300002, 'Stonecore Social Aura', '', '', '');


DELETE FROM spell_script_names WHERE spell_id IN (300002, 81008, 92631);
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(300002, 'spell_stonecore_social_aura'),
(81008, 'spell_stonecore_quake'),
(92631, 'spell_stonecore_quake');

REPLACE INTO spell_target_position (id, effIndex, target_map, target_position_x, target_position_y, target_position_z, target_orientation) VALUES
(81237, 0, 725, 1154.55, 878.843, 287, 3.14); -- Ring Wyrm Charge

DELETE FROM spell_linked_spell WHERE spell_trigger = -86838;
INSERT INTO spell_linked_spell (spell_trigger, spell_effect, type, comment) VALUES
(-86838, -86851, 0, 'Impending Doom');

DELETE FROM areatrigger_scripts WHERE entry IN (6076, 6070);
INSERT INTO areatrigger_scripts (entry, ScriptName) VALUES
(6076, 'at_stonecore_corborus'),
(6070, 'at_stonecore_slabhide');

UPDATE creature_template SET AIName = '', ScriptName = 'npc_stonecore_berserker' WHERE entry = 43430;  
UPDATE creature_template SET AIName = '', ScriptName = 'npc_stonecore_earthshaper' WHERE entry = 43537;
UPDATE creature_template SET AIName = '', ScriptName = 'npc_crystalspawn_giant' WHERE entry = 42810;
UPDATE creature_template SET AIName = '', ScriptName = 'npc_stonecore_bruiser' WHERE entry = 42692;
UPDATE creature_template SET AIName = '', ScriptName = 'npc_crystal_shard_trash' WHERE entry = 43286;
UPDATE creature_template SET AIName = '', ScriptName = 'npc_stonecore_magmalord' WHERE entry = 42789;
UPDATE creature_template SET AIName = '', ScriptName = 'npc_stonecore_imp' WHERE entry = 43014;
UPDATE creature_template SET AIName = '', ScriptName = 'npc_rock_borer' WHERE entry = 43917;
UPDATE creature_template SET AIName = '', InhabitType = 5, ScriptName = 'npc_stonecore_teleporter' WHERE entry IN (51396, 51397);
UPDATE creature_template SET AIName = '', ScriptName = 'npc_stonecore_millhouse_manastorm' WHERE entry = 43391;
UPDATE creature_template SET AIName = '', ScriptNAme = 'npc_stonecore_sentry' WHERE entry = 42695;
UPDATE creature_template SET AIName = '', faction_A = 14, faction_H = 14, flags_extra = 128, ScriptName = 'npc_stalactite_trigger_trash' WHERE entry = 43357;
UPDATE creature_template SET InhabitType = 5 WHERE entry IN (43214, 49538); -- Slabhide
UPDATE creature_template SET flags_extra = 128 WHERE entry = 49473; -- Crystal Shard Pre-effect

UPDATE gameobject_template SET faction = 114 WHERE entry IN (204381, 207343); -- Doors

UPDATE creature_template SET mindmg = 1035.5, maxdmg = 1373.7, attackpower = 1594, dmg_multiplier = 12 WHERE entry IN (42691, 42692, 42695, 42696, 42789, 42808, 43537); -- Trash
UPDATE creature_template SET mindmg = 1035.5, maxdmg = 1373.7, attackpower = 1594, dmg_multiplier = 21 WHERE entry IN (49665, 49661, 49666, 49667, 49664, 49663, 49662);
UPDATE creature_template SET mindmg = 1111.5, maxdmg = 1430.7, attackpower = 1613, dmg_multiplier = 26 WHERE entry IN (42188, 42333, 43214, 43438); -- Bosses
UPDATE creature_template SET mindmg = 1111.5, maxdmg = 1430.7, attackpower = 1613, dmg_multiplier = 35 WHERE entry IN (49654, 49624, 49538, 49642);

DELETE FROM creature_equip_template WHERE entry IN (42333, 42428, 42691, 42692, 42695, 42696, 42789, 43430, 43537, 50048);
INSERT INTO creature_equip_template (entry, id, itemEntry1, itemEntry2, itemEntry3) VALUES
(42333, 1, 34884, 0, 0), -- High Priestess Azil
(42428, 1, 56807, 0, 0), -- Devout Follower
(42691, 1, 42924, 0, 0), -- Stonecore Rift Conjurer
(42692, 1, 38235, 0, 0), -- Stonecore Bruiser
(42695, 1, 1906, 0, 0), -- Stonecore Sentry
(42696, 1, 56050, 0, 0), -- Stonecore Warbringer
(42789, 1, 29435, 12861, 0), -- Stonecore Magmalord
(43430, 1, 56070, 56070, 0), -- Stonecore Berserker
(43537, 1, 58802, 0, 0), -- Stonecore Earthshaper
(50048, 1, 58137, 57763, 0); -- Earthwarden Yrsa

REPLACE INTO creature_template_aura (entry, aura) VALUES
(53488, 99201), -- Summon Enabler Stalker - Summon Enabler
(43662, 81710), -- Unbound Earth Rager - Fracture
(43438, 81237), -- Corborus - Ring Wyrm Charge
(42333, 85654), -- High Priestess Azil - Azil Visual
(43357, 81027), -- Stalactite Trigger - Trash, On Ground - Stalactite
(42808, 79922), -- Stonecore Flayer - Flay
(51396, 95299), -- Stonecore Teleporter - Teleporter Base Visual
(51397, 95299), -- Stonecore Teleporter - Teleporter Base Visual
(49473, 80919), -- Crystal Shard Pre-effect
(42692, 80222), -- Stonecore Bruiser - Beat Down
(43286, 80895); -- Crystal Shard (trash)

DELETE FROM creature_template_bytes WHERE entry IN (42333, 42428, 42691, 42692, 42695, 42696, 42789, 43430, 43537, 50048);
INSERT INTO creature_template_bytes (entry, `index`, bytes) VALUES
(42333, 1, 0x1), -- High Priestess Azil
(42428, 1, 0x1), -- Devout Follower
(42691, 1, 0x1), -- Stonecore Rift Conjurer
(42692, 1, 0x1), -- Stonecore Bruiser
(42695, 1, 0x1), -- Stonecore Sentry
(42696, 1, 0x1), -- Stonecore Warbringer
(42789, 1, 0x1), -- Stonecore Magmalord
(43430, 1, 0x1), -- Stonecore Berserker
(43537, 1, 0x1), -- Stonecore Earthshaper
(50048, 1, 0x1); -- Earthwarden Yrsa

DELETE FROM gameobject WHERE map = 725;
SET @OGUID = (SELECT MAX(guid) FROM gameobject);
INSERT INTO gameobject (guid, id, map, spawnMask, phaseMask, position_x, position_y, position_z, orientation, rotation0, rotation1, rotation2, rotation3, spawntimesecs, animprogress, state) VALUES(@OGUID+349, 207897, 725, 1, 1, 822.2258, 986.4875, 324.2448, 0, 0, 0, 1, -4.371139E-08, 7200, 255, 1), -- Doodad_InstanceNewPortal_Purple01
(@OGUID+1, 207898, 725, 3, 1, 822.2258, 986.4875, 324.2448, 0, 0, 0, 1, -4.371139E-08, 86400, 255, 1), -- Doodad_InstanceNewPortal_Purple_Skull01
(@OGUID+2, 207343, 725, 3, 1, 1156.704, 913.2335, 286.2855, 3.141593, 0, 0, 1, -4.371139E-08, 86400, 255, 1), -- Doodad_Deepholm_Rockdoor_Break01
(@OGUID+3, 204381, 725, 3, 1, 1235.72, 1197.74, 247.605, 0.9773831, 0, 0, 0, 1, 86400, 255, 1), -- Rock Wall
(@OGUID+4, 204381, 725, 3, 1, 1324.743, 1206.684, 245.7733, 2.862335, 0, 0, 0, 1, 86400, 255, 1), -- Rock Wall
(@OGUID+5, 207407, 725, 3, 1, 1049.271, 908.6458, 298.8633, 5.026549, 0, 0, 0, 1, 86400, 255, 1), -- Broken Pillar
(@OGUID+6, 207415, 725, 3, 1, 1103.757, 864.7118, 287.9034, 0.1919852, 0, 0, 0, 1, 86400, 255, 1); -- Twilight Documents

DELETE FROM creature WHERE map = 725;
SET @CGUID = (SELECT MAX(guid) FROM creature);
INSERT INTO creature (guid, id, map, spawnMask, phaseMask, position_x, position_y, position_z, orientation, spawntimesecs, spawndist, MovementType) VALUES
(@CGUID+1, 53488, 725, 3, 1, 841.5174, 986.6302, 317.4827, 0, 86400, 0, 0), -- Summon Enabler Stalker
(@CGUID+2, 22515, 725, 3, 1, 853.125, 987.646, 317.2964, 0, 86400, 0, 0), -- World Trigger
(@CGUID+3, 43391, 725, 3, 1, 902.09, 981.547, 316.8933, 3.01942, 86400, 0, 0), -- Millhouse Manastorm
(@CGUID+4, 50048, 725, 3, 1, 841.7222, 995.1354, 317.5072, 5.916666, 86400, 0, 0), -- Earthwarden Yrsa
(@CGUID+5, 51396, 725, 3, 1, 853.8577, 999.7518, 318.3986, 0, 86400, 0, 0), -- Stonecore Teleporter
(@CGUID+6, 42696, 725, 3, 1, 902.189, 977.795, 316.9604, 2.949606, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+7, 43430, 725, 3, 1, 903.255, 985.352, 317.1983, 3.089233, 86400, 0, 0), -- Stonecore Berserker
(@CGUID+8, 43537, 725, 3, 1, 904.016, 973.24, 317.1674, 2.879793, 86400, 0, 0), -- Stonecore Earthshaper
(@CGUID+9, 43430, 725, 3, 1, 906.934, 988.238, 317.5544, 3.124139, 86400, 0, 0), -- Stonecore Berserker
(@CGUID+10, 43662, 725, 3, 1, 901.4002, 959.9118, 318.9257, 5.136304, 86400, 0, 0), -- Unbound Earth Rager
(@CGUID+11, 43662, 725, 3, 1, 903.5114, 958.4664, 318.9622, 6.195945, 86400, 0, 0), -- Unbound Earth Rager
(@CGUID+12, 49859, 725, 3, 1, 853.9965, 1017.811, 319.7079, 1.336365, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+13, 43662, 725, 3, 1, 903.1294, 955.5067, 318.8993, 6.184547, 86400, 0, 0), -- Unbound Earth Rager
(@CGUID+14, 43662, 725, 3, 1, 905.0214, 960.6023, 318.9824, 1.274514, 86400, 0, 0), -- Unbound Earth Rager
(@CGUID+15, 43662, 725, 3, 1, 906.8406, 957.454, 318.8875, 0.5038968, 86400, 0, 0), -- Unbound Earth Rager
(@CGUID+16, 49857, 725, 3, 1, 854.8055, 1031.469, 320.3308, 5.272503, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+17, 42808, 725, 3, 1, 918.4323, 944.8698, 318.5753, 5.340707, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+18, 42808, 725, 3, 1, 923.7396, 946.9896, 318.3094, 4.939282, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+19, 43662, 725, 3, 1, 934.8777, 964.2864, 315.9913, 5.418955, 86400, 0, 0), -- Unbound Earth Rager
(@CGUID+20, 43662, 725, 3, 1, 936.6354, 969.0146, 316.4059, 0.02780303, 86400, 0, 0), -- Unbound Earth Rager
(@CGUID+21, 43662, 725, 3, 1, 961.0125, 924.7766, 312.4333, 5.580244, 86400, 0, 0), -- Unbound Earth Rager
(@CGUID+22, 43662, 725, 3, 1, 963.418, 928.346, 312.8583, 2.416045, 86400, 0, 0), -- Unbound Earth Rager
(@CGUID+23, 43662, 725, 3, 1, 1014.221, 879.0638, 299.9011, 0.1433138, 86400, 0, 0), -- Unbound Earth Rager
(@CGUID+24, 43662, 725, 3, 1, 1012.298, 871.9153, 299.4763, 3.610162, 86400, 0, 0), -- Unbound Earth Rager
(@CGUID+25, 49929, 725, 3, 1, 928.059, 1031.129, 319.5552, 4.98573, 86400, 0, 0), -- Crimson Shale Hatchling
(@CGUID+26, 49859, 725, 3, 1, 877.9792, 950.783, 319.0897, 0.4886922, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+27, 49857, 725, 3, 1, 946.6371, 996.5625, 318.9726, 0.2067044, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+28, 49859, 725, 3, 1, 907.3108, 1032.995, 320.0582, 4.735131, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+29, 49929, 725, 3, 1, 935.6198, 1026.816, 319.2522, 2.490592, 86400, 0, 0), -- Crimson Shale Hatchling
(@CGUID+30, 49929, 725, 3, 1, 942.9636, 1018.113, 321.2493, 2.741635, 86400, 0, 0), -- Crimson Shale Hatchling
(@CGUID+31, 49857, 725, 3, 1, 845.0261, 963.1268, 317.8885, 4.612766, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+32, 49859, 725, 3, 1, 920.7847, 944.1371, 318.5224, 3.076034, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+33, 49859, 725, 3, 1, 847.3646, 951.2413, 318.6848, 5.062549, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+34, 49857, 725, 3, 1, 963.908, 955.5746, 317.4083, 5.542606, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+35, 49857, 725, 3, 1, 950.9114, 976.5625, 318.3839, 0.4886922, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+36, 49929, 725, 3, 1, 945.1563, 1042.043, 319.1855, 0.5721701, 86400, 0, 0), -- Crimson Shale Hatchling
(@CGUID+37, 49857, 725, 3, 1, 965.6108, 964.5261, 317.8651, 3.653265, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+38, 42808, 725, 3, 1, 962.1511, 1041.561, 320.8443, 4.118977, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+39, 42808, 725, 3, 1, 956.1979, 1040.601, 321.0273, 5.51524, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+40, 49929, 725, 3, 1, 947.434, 1054.965, 318.5831, 6.002621, 86400, 0, 0), -- Crimson Shale Hatchling
(@CGUID+41, 49929, 725, 3, 1, 960.3698, 1042.047, 320.7716, 4.159193, 86400, 0, 0), -- Crimson Shale Hatchling
(@CGUID+42, 49929, 725, 3, 1, 953.6614, 1044.892, 320.0104, 0.4886922, 86400, 0, 0), -- Crimson Shale Hatchling
(@CGUID+43, 43662, 725, 3, 1, 1017.039, 854.7029, 299.5863, 2.85459, 86400, 0, 0), -- Unbound Earth Rager
(@CGUID+44, 43662, 725, 3, 1, 1022.098, 853.21, 299.0582, 3.667104, 86400, 0, 0), -- Unbound Earth Rager
(@CGUID+45, 43662, 725, 3, 1, 1024.126, 849.4834, 298.7182, 2.921565, 86400, 0, 0), -- Unbound Earth Rager
(@CGUID+46, 43662, 725, 3, 1, 1028.079, 851.3758, 298.2368, 2.60317, 86400, 0, 0), -- Unbound Earth Rager
(@CGUID+47, 43662, 725, 3, 1, 1025.824, 855.238, 298.6093, 2.813933, 86400, 0, 0), -- Unbound Earth Rager
(@CGUID+48, 43662, 725, 3, 1, 1068.99, 862.807, 292.7033, 0, 86400, 0, 0), -- Unbound Earth Rager
(@CGUID+49, 43662, 725, 3, 1, 1071.278, 868.2894, 292.3687, 6.062862, 86400, 0, 0), -- Unbound Earth Rager
(@CGUID+50, 43430, 725, 3, 1, 982.464, 887.2, 304.4443, 1.064651, 86400, 0, 0), -- Stonecore Berserker
(@CGUID+51, 43537, 725, 3, 1, 980.774, 891.762, 305.3793, 5.77704, 86400, 0, 0), -- Stonecore Earthshaper
(@CGUID+52, 42696, 725, 3, 1, 986.375, 888.304, 304.0934, 2.600541, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+53, 42696, 725, 3, 1, 984.471, 893.266, 305.1773, 4.485496, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+54, 49857, 725, 3, 1, 996.6362, 908.1558, 307.3232, 2.740633, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+55, 49859, 725, 3, 1, 972.9705, 865.059, 304.5239, 0.4886922, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+56, 49857, 725, 3, 1, 987.3316, 863.1875, 302.9184, 0.4886922, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+57, 49857, 725, 3, 1, 1003.147, 850.6849, 300.5221, 0.4231427, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+58, 43438, 725, 3, 1, 1150.34, 947.063, 283.8904, 4.694936, 86400, 0, 0), -- Corborus
(@CGUID+59, 42333, 725, 3, 1, 1337.3, 964.894, 214.2383, 1.745329, 86400, 0, 0), -- High Priestess Azil
(@CGUID+60, 43430, 725, 3, 1, 1058.08, 865.589, 293.8023, 2.094395, 86400, 0, 0), -- Stonecore Berserker
(@CGUID+61, 43537, 725, 3, 1, 1058.95, 869.467, 293.7943, 3.857178, 86400, 0, 0), -- Stonecore Earthshaper
(@CGUID+62, 42696, 725, 3, 1, 1054.68, 866.424, 294.1293, 0.6457718, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+63, 42696, 725, 3, 1, 1054.48, 869.726, 294.3813, 5.550147, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+64, 49857, 725, 3, 1, 1026.154, 848.6787, 298.446, 1.117545, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+65, 49857, 725, 3, 1, 1014.32, 846.0608, 299.3329, 0.6581088, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+66, 49857, 725, 3, 1, 1072.806, 913.5504, 295.1242, 2.209084, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+67, 49857, 725, 3, 1, 1067.196, 914.7309, 296.2642, 1.447206, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+68, 49857, 725, 3, 1, 1053.724, 835.9739, 295.4408, 2.153282, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+69, 49857, 725, 3, 1, 1059.31, 937.1961, 262.9246, 3.226157, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+70, 40350, 725, 3, 1, 1103.903, 864.7327, 287.9797, 0, 86400, 0, 0), -- Generic Trigger LAB
(@CGUID+71, 49857, 725, 3, 1, 1084.2, 905.9618, 292.5569, 2.727743, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+72, 49857, 725, 3, 1, 1104.964, 849.651, 290.7653, 2.132301, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+73, 42808, 725, 3, 1, 1061.066, 947.1702, 260.0267, 2.548181, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+74, 49857, 725, 3, 1, 1057.188, 944.6996, 259.9003, 4.110066, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+75, 49857, 725, 3, 1, 1057.436, 948.7014, 259.7332, 2.362215, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+76, 42808, 725, 3, 1, 1055.375, 959.1511, 262.1499, 5.375614, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+77, 22515, 725, 3, 1, 1154.21, 917.316, 284.3803, 4.799655, 86400, 0, 0), -- World Trigger
(@CGUID+78, 43430, 725, 3, 1, 1159.9, 888.979, 285.0464, 3.141593, 86400, 0, 0), -- Stonecore Berserker
(@CGUID+79, 43430, 725, 3, 1, 1155.66, 886.653, 285.0464, 3.141593, 86400, 0, 0), -- Stonecore Berserker
(@CGUID+80, 43430, 725, 3, 1, 1156.29, 890.444, 285.0464, 3.159046, 86400, 0, 0), -- Stonecore Berserker
(@CGUID+81, 43430, 725, 3, 1, 1159.66, 892.66, 285.0464, 3.176499, 86400, 0, 0), -- Stonecore Berserker
(@CGUID+82, 42696, 725, 3, 1, 1157.23, 883.25, 285.0464, 3.124139, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+83, 42696, 725, 3, 1, 1157.37, 879.769, 285.0714, 3.089233, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+84, 43537, 725, 3, 1, 1155.75, 893.649, 285.0464, 3.176499, 86400, 0, 0), -- Stonecore Earthshaper
(@CGUID+85, 43537, 725, 3, 1, 1154.65, 880.245, 285.0464, 3.106686, 86400, 0, 0), -- Stonecore Earthshaper
(@CGUID+86, 43537, 725, 3, 1, 1154.8, 883.431, 285.0464, 3.124139, 86400, 0, 0), -- Stonecore Earthshaper
(@CGUID+87, 42696, 725, 3, 1, 1156.36, 876.398, 285.1024, 3.071779, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+88, 43537, 725, 3, 1, 1152.96, 876.873, 285.0464, 3.071779, 86400, 0, 0), -- Stonecore Earthshaper
(@CGUID+89, 42696, 725, 3, 1, 1158.51, 885.663, 285.0464, 3.124139, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+90, 49857, 725, 3, 1, 1189.531, 889.1791, 284.3307, 1.452636, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+91, 49859, 725, 3, 1, 1174.613, 848.1797, 287.1079, 0.4859133, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+92, 49857, 725, 3, 1, 1181.962, 897.316, 284.2685, 6.201401, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+93, 49929, 725, 3, 1, 1138.849, 948.7917, 285.1795, 0.4886922, 86400, 0, 0), -- Crimson Shale Hatchling
(@CGUID+94, 49857, 725, 3, 1, 1196.236, 885.4202, 284.2491, 0.4886922, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+95, 49857, 725, 3, 1, 1195.474, 883.9402, 284.1987, 5.192556, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+96, 49857, 725, 3, 1, 1211.631, 860.8753, 282.6976, 0.6905205, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+97, 42808, 725, 3, 1, 1128.038, 966.8941, 284.703, 1.710423, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+98, 42808, 725, 3, 1, 1134.264, 970.0104, 284.2537, 2.670354, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+99, 49857, 725, 3, 1, 1130.755, 968.8108, 284.4479, 0.4886922, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+100, 42810, 725, 3, 1, 1160.462, 974.0677, 279.9007, 0.9237491, 86400, 0, 0), -- Crystalspawn Giant
(@CGUID+101, 42810, 725, 3, 1, 1077.679, 974.9282, 261.8276, 4.049331, 86400, 0, 0), -- Crystalspawn Giant
(@CGUID+102, 49857, 725, 3, 1, 1156.896, 997.1686, 273.4375, 0.7251829, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+103, 42808, 725, 3, 1, 1175.859, 1020.061, 270.9106, 6.038839, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+104, 42808, 725, 3, 1, 1182.125, 1014.271, 272.226, 1.954769, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+105, 49859, 725, 3, 1, 1093.068, 975.7257, 264.4493, 0.4886922, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+106, 49857, 725, 3, 1, 1150.773, 1000.859, 272.3116, 1.043968, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+107, 49929, 725, 3, 1, 1178.507, 1008.025, 272.8006, 2.757724, 86400, 0, 0), -- Crimson Shale Hatchling
(@CGUID+108, 49857, 725, 3, 1, 1177.321, 1021.399, 271.7957, 5.985375, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+109, 43357, 725, 3, 1, 1196.64, 1116.21, 264.1593, 0, 86400, 0, 0), -- Stalactite Trigger - Trash, On Ground
(@CGUID+110, 43357, 725, 3, 1, 1164.76, 1114.6, 264.4533, 0, 86400, 0, 0), -- Stalactite Trigger - Trash, On Ground
(@CGUID+111, 42188, 725, 3, 1, 1507.859, 1073.26, 217.3286, 0.1047198, 86400, 0, 0), -- Ozruk
(@CGUID+112, 49929, 725, 3, 1, 1165.809, 1043.372, 267.0402, 3.353715, 86400, 0, 0), -- Crimson Shale Hatchling
(@CGUID+113, 49929, 725, 3, 1, 1087.04, 998.1101, 265.7899, 5.34733, 86400, 0, 0), -- Crimson Shale Hatchling
(@CGUID+114, 49929, 725, 3, 1, 1109.601, 1031.894, 266.2679, 3.134363, 86400, 0, 0), -- Crimson Shale Hatchling
(@CGUID+115, 49929, 725, 3, 1, 1088.962, 996.6444, 265.3294, 5.837426, 86400, 0, 0), -- Crimson Shale Hatchling
(@CGUID+116, 49929, 725, 3, 1, 1166.45, 1045.986, 266.5775, 2.900743, 86400, 0, 0), -- Crimson Shale Hatchling
(@CGUID+117, 49929, 725, 3, 1, 1129.747, 1046.536, 265.6197, 0.4886922, 86400, 0, 0), -- Crimson Shale Hatchling
(@CGUID+118, 42810, 725, 3, 1, 1159.158, 1050.322, 265.3191, 3.96368, 86400, 0, 0), -- Crystalspawn Giant
(@CGUID+119, 42808, 725, 3, 1, 1209.561, 1039.465, 259.7205, 0.03490658, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+120, 49929, 725, 3, 1, 1211.435, 1039.601, 259.4377, 2.901212, 86400, 0, 0), -- Crimson Shale Hatchling
(@CGUID+121, 42845, 725, 3, 1, 1209.648, 1039.082, 259.7206, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+122, 42845, 725, 3, 1, 1212.28, 1039.559, 259.3562, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+123, 42845, 725, 3, 1, 1211.061, 1039.894, 259.5081, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+124, 42845, 725, 3, 1, 1210.276, 1041.667, 259.5192, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+125, 42845, 725, 3, 1, 1212.656, 1041.083, 259.2439, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+126, 42845, 725, 3, 1, 1212.339, 1037.733, 259.4041, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+127, 42845, 725, 3, 1, 1213.872, 1038.939, 259.1635, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+128, 42845, 725, 3, 1, 1211.007, 1036.962, 259.8441, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+129, 42845, 725, 3, 1, 1209.017, 1040.7, 259.7321, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+130, 42845, 725, 3, 1, 1211.847, 1041.991, 259.3, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+131, 43357, 725, 3, 1, 1219.36, 1138.91, 260.1913, 0, 86400, 0, 0), -- Stalactite Trigger - Trash, On Ground
(@CGUID+132, 43214, 725, 3, 1, 1191.1, 1154.01, 270.7593, 4.694936, 86400, 0, 0), -- Slabhide
(@CGUID+133, 42808, 725, 3, 1, 1157.274, 1062.512, 265.3413, 0.8726646, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+134, 42808, 725, 3, 1, 1167.023, 1065.917, 265.6194, 3.071779, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+135, 42808, 725, 3, 1, 1162.462, 1062.497, 265.1516, 1.884956, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+136, 42808, 725, 3, 1, 1212.762, 1046.979, 260.0612, 5.637414, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+137, 49859, 725, 3, 1, 1215.089, 1043.785, 259.4303, 4.699138, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+138, 49859, 725, 3, 1, 1188.054, 1076.591, 263.4852, 3.715599, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+139, 49857, 725, 3, 1, 1167.864, 1070.26, 266.8938, 0.6075926, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+140, 43357, 725, 3, 1, 1218.25, 1167.77, 253.5833, 0, 86400, 0, 0), -- Stalactite Trigger - Trash, On Ground
(@CGUID+141, 42808, 725, 3, 1, 1095.49, 1060.309, 268.6975, 2.007129, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+142, 42808, 725, 3, 1, 1097.814, 1066.22, 268.6492, 3.124139, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+143, 49857, 725, 3, 1, 1098.54, 1059.221, 268.1217, 5.655982, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+144, 42845, 725, 3, 1, 1097.965, 1064.696, 268.4244, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+145, 42845, 725, 3, 1, 1100.597, 1065.174, 268.4771, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+146, 42845, 725, 3, 1, 1099.379, 1065.509, 268.511, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+147, 42845, 725, 3, 1, 1100.656, 1063.347, 268.2173, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+148, 42845, 725, 3, 1, 1102.189, 1064.554, 268.4177, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+149, 42845, 725, 3, 1, 1099.325, 1062.576, 268.0865, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+150, 42845, 725, 3, 1, 1097.335, 1066.314, 268.6733, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+151, 42808, 725, 3, 1, 1124.589, 1091.95, 260.6535, 1.605703, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+152, 42808, 725, 3, 1, 1131.7, 1097.41, 262.375, 3.682645, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+153, 49857, 725, 3, 1, 1162.738, 1099.502, 267.4285, 5.037858, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+154, 49857, 725, 3, 1, 1131.539, 1095.971, 261.6294, 0.4431438, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+155, 49857, 725, 3, 1, 1160.96, 1108.722, 266.2591, 1.977305, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+156, 49859, 725, 3, 1, 1125.064, 1091.8, 260.9361, 4.302122, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+157, 49859, 725, 3, 1, 1098.137, 1066.868, 268.6701, 0.5125355, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+158, 42845, 725, 3, 1, 1098.594, 1067.281, 268.7858, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+159, 42845, 725, 3, 1, 1100.974, 1066.698, 268.7016, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+160, 42845, 725, 3, 1, 1100.165, 1067.606, 268.8659, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+161, 49859, 725, 3, 1, 1209.757, 1110.189, 265.5992, 3.598367, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+162, 49857, 725, 3, 1, 1202.1, 1098.487, 266.6597, 2.799784, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+163, 49857, 725, 3, 1, 1208.304, 1104.828, 266.1956, 0.4886922, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+164, 49857, 725, 3, 1, 1213.805, 1114.194, 265.4359, 2.641476, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+165, 42845, 725, 3, 1, 1129.988, 967.3715, 284.4027, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+166, 42845, 725, 3, 1, 1132.62, 967.8489, 284.2766, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+167, 42845, 725, 3, 1, 1131.401, 968.184, 284.3141, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+168, 42845, 725, 3, 1, 1130.616, 969.9566, 284.3379, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+169, 42845, 725, 3, 1, 1132.997, 969.3733, 284.2822, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+170, 42845, 725, 3, 1, 1132.679, 966.0226, 284.2926, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+171, 42845, 725, 3, 1, 1134.212, 967.2292, 284.223, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+172, 42845, 725, 3, 1, 1131.347, 965.2518, 284.565, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+173, 42845, 725, 3, 1, 1129.358, 968.9896, 284.3794, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+174, 42845, 725, 3, 1, 1132.188, 970.2813, 284.2924, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+175, 42808, 725, 3, 1, 1065.851, 1029.036, 266.3629, 2.007129, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+176, 49857, 725, 3, 1, 1153.826, 1115.988, 266.1008, 6.091195, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+177, 49857, 725, 3, 1, 1179.345, 1123.118, 261.7405, 2.794335, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+178, 49857, 725, 3, 1, 1171.898, 1122.002, 262.5648, 2.412799, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+179, 49857, 725, 3, 1, 1154.137, 1122.131, 264.6248, 1.573258, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+180, 42845, 725, 3, 1, 1097.965, 1064.696, 268.4244, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+181, 42845, 725, 3, 1, 1100.597, 1065.174, 268.4771, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+182, 42845, 725, 3, 1, 1099.379, 1065.509, 268.511, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+183, 42845, 725, 3, 1, 1098.594, 1067.281, 268.7858, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+184, 42845, 725, 3, 1, 1100.974, 1066.698, 268.7016, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+185, 42845, 725, 3, 1, 1100.656, 1063.347, 268.2173, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+186, 42845, 725, 3, 1, 1102.189, 1064.554, 268.4177, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+187, 42845, 725, 3, 1, 1099.325, 1062.576, 268.0865, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+188, 42845, 725, 3, 1, 1097.335, 1066.314, 268.6733, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+189, 42845, 725, 3, 1, 1100.165, 1067.606, 268.8659, 0, 86400, 0, 0), -- Rock Borer
(@CGUID+190, 49857, 725, 3, 1, 1067.413, 1019.164, 265.3736, 0.1333092, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+191, 49857, 725, 3, 1, 1225.033, 1148.165, 258.3496, 0.4886922, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+192, 49857, 725, 3, 1, 1224.187, 1150.913, 258.3511, 5.281526, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+193, 49857, 725, 3, 1, 1293.438, 1061.385, 212.651, 4.622367, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+194, 49857, 725, 3, 1, 1273.363, 1092.11, 213.6594, 0.2673528, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+195, 49857, 725, 3, 1, 1271.809, 1094.388, 213.7355, 2.893473, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+196, 49857, 725, 3, 1, 1269.802, 1109, 213.5272, 2.455606, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+197, 49857, 725, 3, 1, 1204.938, 1167.649, 253.4538, 3.328808, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+198, 49857, 725, 3, 1, 1208.507, 1173, 252.5951, 0.4886922, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+199, 42808, 725, 3, 1, 1272.99, 1108.16, 213.3893, 3.857178, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+200, 42808, 725, 3, 1, 1272.76, 1115.8, 213.0593, 2.303835, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+201, 49857, 725, 3, 1, 1271.04, 1115.48, 213.3049, 0.4886922, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+202, 49857, 725, 3, 1, 1209.778, 1181.924, 251.5648, 0.4886922, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+203, 51397, 725, 3, 1, 1313.26, 1236.833, 248.2859, 4.310963, 86400, 0, 0), -- Stonecore Teleporter
(@CGUID+204, 49859, 725, 3, 1, 1368.845, 1204.085, 238.1176, 2.878365, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+205, 49857, 725, 3, 1, 1374.742, 1195.38, 236.7926, 0.4886922, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+206, 49857, 725, 3, 1, 1342.207, 1155.749, 212.998, 2.381956, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+207, 49857, 725, 3, 1, 1325.632, 1128.7, 213.7996, 0.4886922, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+208, 49857, 725, 3, 1, 1333.191, 1130.005, 213.9698, 4.154651, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+209, 42808, 725, 3, 1, 1340.021, 1129.729, 214.0243, 1.867502, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+210, 42808, 725, 3, 1, 1345.069, 1134.851, 214.0043, 2.338741, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+211, 49857, 725, 3, 1, 1434.806, 1197.292, 230.2995, 0.4886922, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+212, 42808, 725, 3, 1, 1407.7, 1167.13, 231.6193, 5.689773, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+213, 42808, 725, 3, 1, 1412.931, 1170.2, 231.5103, 4.921828, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+214, 49857, 725, 3, 1, 1409.36, 1165.96, 231.6381, 0.2237661, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+215, 49857, 725, 3, 1, 1408.37, 1163.593, 231.7245, 2.035859, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+216, 49859, 725, 3, 1, 1419.158, 1165.688, 231.7157, 5.420332, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+217, 42695, 725, 3, 1, 1442.42, 1189.29, 230.9778, 3.682645, 86400, 0, 0), -- Stonecore Sentry
(@CGUID+218, 42692, 725, 3, 1, 1385.253, 1114.956, 212.7276, 2.858697, 86400, 0, 0), -- Stonecore Bruiser
(@CGUID+219, 42696, 725, 3, 1, 1445.65, 1223.67, 231.5803, 0.6283185, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+220, 42789, 725, 3, 1, 1444.83, 1227.64, 231.9683, 0.7330383, 86400, 0, 0), -- Stonecore Magmalord
(@CGUID+221, 42691, 725, 3, 1, 1447.82, 1226.98, 232.3233, 4.45059, 86400, 0, 0), -- Stonecore Rift Conjurer
(@CGUID+222, 42696, 725, 3, 1, 1449.36, 1223.75, 232.0473, 2.338741, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+223, 49857, 725, 3, 1, 1437.709, 1165.354, 234.3208, 4.752353, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+224, 49857, 725, 3, 1, 1444.409, 1177.732, 232.1211, 3.235234, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+225, 49857, 725, 3, 1, 1446.479, 1178.293, 232.1835, 0.2871594, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+226, 49857, 725, 3, 1, 1439.573, 1229.67, 231.7233, 0.4886922, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+227, 49857, 725, 3, 1, 1448.089, 1232.776, 233.4702, 4.25273, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+228, 49857, 725, 3, 1, 1456.925, 1181.59, 232.9453, 4.421949, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+229, 42428, 725, 3, 1, 1360.74, 1096.03, 214.3983, 5.61996, 86400, 0, 0), -- Devout Follower
(@CGUID+230, 42428, 725, 3, 1, 1358.85, 1095.74, 214.3753, 5.637414, 86400, 0, 0), -- Devout Follower
(@CGUID+231, 42428, 725, 3, 1, 1356.94, 1095.36, 214.3513, 5.67232, 86400, 0, 0), -- Devout Follower
(@CGUID+232, 42428, 725, 3, 1, 1354.77, 1095.05, 214.3263, 5.707227, 86400, 0, 0), -- Devout Follower
(@CGUID+233, 42428, 725, 3, 1, 1352.65, 1094.55, 214.3013, 5.72468, 86400, 0, 0), -- Devout Follower
(@CGUID+234, 42428, 725, 3, 1, 1361.11, 1094.18, 214.3873, 5.637414, 86400, 0, 0), -- Devout Follower
(@CGUID+235, 42428, 725, 3, 1, 1350.29, 1094.47, 214.2763, 5.61996, 86400, 0, 0), -- Devout Follower
(@CGUID+236, 42428, 725, 3, 1, 1357.31, 1093.51, 214.3433, 5.707227, 86400, 0, 0), -- Devout Follower
(@CGUID+237, 42428, 725, 3, 1, 1348.4, 1094.18, 214.2503, 5.637414, 86400, 0, 0), -- Devout Follower
(@CGUID+238, 42428, 725, 3, 1, 1360.258, 1093.344, 214.345, 5.794974, 86400, 0, 0), -- Devout Follower
(@CGUID+239, 42428, 725, 3, 1, 1355.13, 1093.2, 214.3193, 5.72468, 86400, 0, 0), -- Devout Follower
(@CGUID+240, 42428, 725, 3, 1, 1346.49, 1093.8, 214.2383, 5.67232, 86400, 0, 0), -- Devout Follower
(@CGUID+241, 42428, 725, 3, 1, 1353.01, 1092.69, 214.2943, 5.759586, 86400, 0, 0), -- Devout Follower
(@CGUID+242, 42428, 725, 3, 1, 1361.52, 1092.3, 214.3793, 5.67232, 86400, 0, 0), -- Devout Follower
(@CGUID+243, 42428, 725, 3, 1, 1350.66, 1092.62, 214.2663, 5.637414, 86400, 0, 0), -- Devout Follower
(@CGUID+244, 42428, 725, 3, 1, 1359.63, 1092.01, 214.3583, 5.707227, 86400, 0, 0), -- Devout Follower
(@CGUID+245, 42428, 725, 3, 1, 1357.71, 1091.64, 214.3363, 5.72468, 86400, 0, 0), -- Devout Follower
(@CGUID+246, 49857, 725, 3, 1, 1457.951, 1222.392, 232.2179, 0.4886922, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+247, 42428, 725, 3, 1, 1355.55, 1091.31, 214.3113, 5.759586, 86400, 0, 0), -- Devout Follower
(@CGUID+248, 42428, 725, 3, 1, 1361.84, 1090.63, 214.3723, 5.707227, 86400, 0, 0), -- Devout Follower
(@CGUID+249, 42428, 725, 3, 1, 1359.96, 1090.34, 214.3513, 5.72468, 86400, 0, 0), -- Devout Follower
(@CGUID+250, 49859, 725, 3, 1, 1461.262, 1217.708, 231.9018, 3.224585, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+251, 49857, 725, 3, 1, 1457.061, 1234.545, 234.2162, 1.708191, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+252, 49857, 725, 3, 1, 1463.29, 1218.313, 232.2976, 6.103233, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+253, 42428, 725, 3, 1, 1366.558, 1088.902, 214.343, 6.138214, 86400, 0, 0), -- Devout Follower
(@CGUID+254, 42428, 725, 3, 1, 1345.874, 1095.271, 214.14, 2.729965, 86400, 0, 0), -- Devout Follower
(@CGUID+255, 42428, 725, 3, 1, 1359.144, 1084.168, 214.2127, 5.821552, 86400, 0, 0), -- Devout Follower
(@CGUID+256, 42428, 725, 3, 1, 1351.59, 1097.942, 214.2619, 0.8949844, 86400, 0, 0), -- Devout Follower
(@CGUID+257, 42428, 725, 3, 1, 1362.36, 1083.762, 214.2571, 5.729606, 86400, 0, 0), -- Devout Follower
(@CGUID+258, 49857, 725, 3, 1, 1423.564, 1080.174, 213.9332, 1.665928, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+259, 49857, 725, 3, 1, 1414.739, 1084.45, 213.0782, 4.337867, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+260, 49857, 725, 3, 1, 1494.615, 1209.733, 229.7906, 0.2006659, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+261, 49857, 725, 3, 1, 1497.468, 1206.51, 228.3199, 2.298513, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+262, 42428, 725, 3, 1, 1357.538, 1091.061, 214.2805, 1.460674, 86400, 0, 0), -- Devout Follower
(@CGUID+263, 49859, 725, 3, 1, 1513.736, 1177.695, 221.6606, 3.92382, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+264, 42691, 725, 3, 1, 1526.127, 1141.314, 216.3902, 5.593829, 86400, 0, 0), -- Stonecore Rift Conjurer
(@CGUID+265, 42696, 725, 3, 1, 1543.366, 1183.951, 218.9069, 2.460914, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+266, 42691, 725, 3, 1, 1539.379, 1187.443, 219.521, 5.375614, 86400, 0, 0), -- Stonecore Rift Conjurer
(@CGUID+267, 42789, 725, 3, 1, 1543.035, 1187.622, 219.5511, 3.647738, 86400, 0, 0), -- Stonecore Magmalord
(@CGUID+268, 42789, 725, 3, 1, 1539.75, 1184.047, 219.1528, 0.9250245, 86400, 0, 0), -- Stonecore Magmalord
(@CGUID+269, 42695, 725, 3, 1, 1536.033, 1186.427, 219.6239, 2.879793, 86400, 0, 0), -- Stonecore Sentry
(@CGUID+270, 49857, 725, 3, 1, 1519.906, 1177.159, 220.7668, 2.554489, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+271, 49857, 725, 3, 1, 1519.483, 1177.737, 220.9244, 5.549525, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+272, 42696, 725, 3, 1, 1545.302, 1215.274, 223.3519, 2.146755, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+273, 42696, 725, 3, 1, 1541.705, 1216.205, 223.5399, 0.4363323, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+274, 42696, 725, 3, 1, 1544.703, 1218.802, 223.5382, 4.258604, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+275, 42691, 725, 3, 1, 1541.995, 1220.243, 223.7124, 0.541052, 86400, 0, 0), -- Stonecore Rift Conjurer
(@CGUID+276, 22515, 725, 3, 1, 1535.25, 1133.851, 216.4158, 2.199115, 86400, 0, 0), -- World Trigger
(@CGUID+277, 42695, 725, 3, 1, 1547.339, 1128.038, 216.3325, 1.576824, 86400, 0, 0), -- Stonecore Sentry
(@CGUID+278, 42696, 725, 3, 1, 1537.535, 1131.781, 216.4158, 2.460914, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+279, 42691, 725, 3, 1, 1533.547, 1135.273, 216.4158, 5.375614, 86400, 0, 0), -- Stonecore Rift Conjurer
(@CGUID+280, 42789, 725, 3, 1, 1538.153, 1135.764, 216.4158, 3.647738, 86400, 0, 0), -- Stonecore Magmalord
(@CGUID+281, 42789, 725, 3, 1, 1533.127, 1130.906, 216.4158, 0.9250245, 86400, 0, 0), -- Stonecore Magmalord
(@CGUID+282, 42691, 725, 3, 1, 1577.613, 1188.903, 220.0661, 4.956735, 86400, 0, 0), -- Stonecore Rift Conjurer
(@CGUID+283, 42789, 725, 3, 1, 1576.866, 1185.425, 219.7041, 0.715585, 86400, 0, 0), -- Stonecore Magmalord
(@CGUID+284, 42696, 725, 3, 1, 1557.37, 1134.91, 215.8003, 4.520403, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+285, 42692, 725, 3, 1, 1594.809, 1173.983, 218.3723, 3.106686, 86400, 0, 0), -- Stonecore Bruiser
(@CGUID+286, 42692, 725, 3, 1, 1562.841, 1132.753, 215.7638, 1.587722, 86400, 0, 0), -- Stonecore Bruiser
(@CGUID+287, 42692, 725, 3, 1, 1530.8, 1100.64, 216.442, 2.216135, 86400, 0, 0), -- Stonecore Bruiser
(@CGUID+288, 42696, 725, 3, 1, 1580.616, 1185.563, 219.6994, 2.268928, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+289, 42789, 725, 3, 1, 1580.578, 1188.481, 220.0066, 3.892084, 86400, 0, 0), -- Stonecore Magmalord
(@CGUID+290, 42696, 725, 3, 1, 1529.601, 1103.38, 216.5011, 2.286381, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+291, 42696, 725, 3, 1, 1526.944, 1104.66, 216.5073, 0.06981317, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+292, 42696, 725, 3, 1, 1529.563, 1106.3, 216.4731, 4.031711, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+293, 42691, 725, 3, 1, 1525.852, 1107.556, 216.514, 5.969026, 86400, 0, 0), -- Stonecore Rift Conjurer
(@CGUID+294, 42691, 725, 3, 1, 1589.837, 1173.269, 218.3077, 0.1745329, 86400, 0, 0), -- Stonecore Rift Conjurer
(@CGUID+295, 42696, 725, 3, 1, 1590.144, 1165.458, 217.829, 1.43117, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+296, 42696, 725, 3, 1, 1588.358, 1168.332, 218.0312, 5.77704, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+297, 42696, 725, 3, 1, 1591.323, 1167.91, 218.0043, 3.769911, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+298, 42691, 725, 3, 1, 1592.5, 1165.972, 217.8656, 2.775074, 86400, 0, 0), -- Stonecore Rift Conjurer
(@CGUID+299, 42696, 725, 3, 1, 1568.069, 1132.299, 215.8003, 5.340707, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+300, 42696, 725, 3, 1, 1556.931, 1130.292, 215.8003, 1.413717, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+301, 42691, 725, 3, 1, 1570.681, 1129.42, 215.8003, 2.391101, 86400, 0, 0), -- Stonecore Rift Conjurer
(@CGUID+302, 42691, 725, 3, 1, 1597.073, 1100.375, 217.0808, 5.77704, 86400, 0, 0), -- Stonecore Rift Conjurer
(@CGUID+303, 42691, 725, 3, 1, 1599.757, 1100.733, 217.0958, 3.682645, 86400, 0, 0), -- Stonecore Rift Conjurer
(@CGUID+304, 42695, 725, 3, 1, 1592.052, 1115.46, 216.2268, 6.092128, 86400, 0, 0), -- Stonecore Sentry
(@CGUID+305, 42692, 725, 3, 1, 1587.819, 1098.625, 216.8654, 3.892084, 86400, 0, 0), -- Stonecore Bruiser
(@CGUID+306, 42696, 725, 3, 1, 1597.991, 1111.736, 216.3481, 2.268928, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+307, 42696, 725, 3, 1, 1594.288, 1116.474, 216.2741, 5.393067, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+308, 42691, 725, 3, 1, 1597.899, 1115.885, 216.228, 3.892084, 86400, 0, 0), -- Stonecore Rift Conjurer
(@CGUID+309, 42789, 725, 3, 1, 1593.722, 1112.556, 216.3091, 0.715585, 86400, 0, 0), -- Stonecore Magmalord
(@CGUID+310, 22515, 725, 3, 1, 1596.123, 1114.085, 216.2637, 2.199115, 86400, 0, 0), -- World Trigger
(@CGUID+311, 42789, 725, 3, 1, 1606.16, 1107.085, 216.786, 1.500983, 86400, 0, 0), -- Stonecore Magmalord
(@CGUID+312, 42695, 725, 3, 1, 1565.802, 1100.393, 215.7766, 1.203143, 86400, 0, 0), -- Stonecore Sentry
(@CGUID+313, 42696, 725, 3, 1, 1598.276, 1098.106, 217.2402, 1.605703, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+314, 42789, 725, 3, 1, 1600.819, 1097.993, 217.2828, 4.049164, 86400, 0, 0), -- Stonecore Magmalord
(@CGUID+315, 42696, 725, 3, 1, 1589.436, 1087.156, 217.7211, 2.268928, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+316, 42696, 725, 3, 1, 1586.432, 1090.497, 217.3748, 4.956735, 86400, 0, 0), -- Stonecore Warbringer
(@CGUID+317, 42691, 725, 3, 1, 1589.398, 1090.075, 217.5177, 3.892084, 86400, 0, 0), -- Stonecore Rift Conjurer
(@CGUID+318, 42789, 725, 3, 1, 1585.981, 1087.464, 217.5582, 0.715585, 86400, 0, 0), -- Stonecore Magmalord
(@CGUID+319, 22515, 725, 3, 1, 1558.358, 1062.399, 218.4382, 2.199115, 86400, 0, 0), -- World Trigger
(@CGUID+320, 42789, 725, 3, 1, 1581.347, 1078.924, 217.8017, 1.767381, 86400, 0, 0), -- Stonecore Magmalord
(@CGUID+321, 49859, 725, 3, 1, 1592.882, 1077.793, 218.3168, 3.626118, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+322, 49857, 725, 3, 1, 1527.924, 1063.441, 217.8576, 0.3152501, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+323, 49859, 725, 3, 1, 1533.209, 1060.285, 218.3249, 5.737707, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+324, 49857, 725, 3, 1, 1453.666, 1039.129, 216.9067, 0.7432653, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+325, 49857, 725, 3, 1, 1462.832, 1038.777, 217.2351, 4.443758, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+326, 49859, 725, 3, 1, 1446.526, 1072.153, 215.971, 1.157448, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+327, 49857, 725, 3, 1, 1448.888, 1036.474, 216.6955, 3.716151, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+328, 49857, 725, 3, 1, 1445.417, 1033.911, 216.5936, 0.2777476, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+329, 42428, 725, 3, 1, 1401.919, 1068.292, 212.6099, 0.6097254, 86400, 0, 0), -- Devout Follower
(@CGUID+330, 49859, 725, 3, 1, 1391.677, 1038.983, 212.6001, 4.989832, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+331, 42808, 725, 3, 1, 1380.189, 1049.55, 212.8623, 3.874631, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+332, 42808, 725, 3, 1, 1383.939, 1050.859, 213.1513, 4.817109, 86400, 0, 0), -- Stonecore Flayer
(@CGUID+333, 49859, 725, 3, 1, 1390.116, 1021.708, 211.9048, 5.798201, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+334, 42428, 725, 3, 1, 1383.764, 1070.731, 213.0842, 0.1155328, 86400, 0, 0), -- Devout Follower
(@CGUID+335, 42428, 725, 3, 1, 1395.98, 1070.027, 212.7822, 6.10505, 86400, 0, 0), -- Devout Follower
(@CGUID+336, 49859, 725, 3, 1, 1383.54, 1009.675, 209.6839, 2.027058, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+337, 49859, 725, 3, 1, 1383.23, 1004.065, 208.9162, 1.813036, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+338, 49859, 725, 3, 1, 1363.347, 1031.448, 210.9562, 0.03253103, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+339, 42428, 725, 3, 1, 1347.635, 1087.188, 214.0641, 3.149323, 86400, 0, 0), -- Devout Follower
(@CGUID+340, 49857, 725, 3, 1, 1337.895, 1056.035, 212.3229, 0.7071689, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+341, 42428, 725, 3, 1, 1334.43, 1085.239, 214.1752, 5.94817, 86400, 0, 0), -- Devout Follower
(@CGUID+342, 42428, 725, 3, 1, 1335.181, 1090.467, 214.1729, 1.534795, 86400, 0, 0), -- Devout Follower
(@CGUID+343, 42428, 725, 3, 1, 1328.342, 1081.591, 213.9598, 2.832054, 86400, 0, 0), -- Devout Follower
(@CGUID+344, 42428, 725, 3, 1, 1331.092, 1095.274, 214.2733, 3.63718, 86400, 0, 0), -- Devout Follower
(@CGUID+345, 49859, 725, 3, 1, 1328.488, 1030.227, 210.2108, 4.867584, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+346, 49857, 725, 3, 1, 1409.499, 1164.239, 231.709, 1.634809, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+347, 49857, 725, 3, 1, 1405.879, 1165.068, 231.6865, 0.5755112, 86400, 0, 0), -- Emerald Shale Hatchling
(@CGUID+348, 49859, 725, 3, 1, 1323.905, 1032.52, 210.3727, 6.135397, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+349, 42428, 725, 3, 1, 1346.099, 996.3055, 208.2366, 4.852015, 86400, 0, 0), -- Devout Follower
(@CGUID+350, 42428, 725, 3, 1, 1319.848, 1090.376, 213.4024, 6.140736, 86400, 0, 0), -- Devout Follower
(@CGUID+351, 42428, 725, 3, 1, 1346.469, 994.4566, 208.1267, 4.852015, 86400, 0, 0), -- Devout Follower
(@CGUID+352, 42428, 725, 3, 1, 1344.207, 996.0243, 208.2371, 4.869469, 86400, 0, 0), -- Devout Follower
(@CGUID+353, 42428, 725, 3, 1, 1317.63, 1086.145, 213.2472, 5.844066, 86400, 0, 0), -- Devout Follower
(@CGUID+354, 42428, 725, 3, 1, 1317.574, 1087.557, 213.271, 2.981145, 86400, 0, 0), -- Devout Follower
(@CGUID+355, 42428, 725, 3, 1, 1346.875, 992.5764, 208.0148, 4.852015, 86400, 0, 0), -- Devout Follower
(@CGUID+356, 49859, 725, 3, 1, 1314.935, 1065.249, 212.5459, 3.767427, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+357, 42428, 725, 3, 1, 1344.58, 994.1719, 208.127, 4.869469, 86400, 0, 0), -- Devout Follower
(@CGUID+358, 42428, 725, 3, 1, 1316.764, 1088.362, 213.2193, 2.838993, 86400, 0, 0), -- Devout Follower
(@CGUID+359, 42428, 725, 3, 1, 1347.2, 990.9028, 207.9154, 4.852015, 86400, 0, 0), -- Devout Follower
(@CGUID+360, 42428, 725, 3, 1, 1342.295, 995.6441, 208.232, 4.886922, 86400, 0, 0), -- Devout Follower
(@CGUID+361, 42428, 725, 3, 1, 1344.986, 992.2952, 208.0152, 4.869469, 86400, 0, 0), -- Devout Follower
(@CGUID+362, 42428, 725, 3, 1, 1316.035, 1089.976, 213.2521, 3.15672, 86400, 0, 0), -- Devout Follower
(@CGUID+363, 42428, 725, 3, 1, 1342.665, 993.7899, 208.1218, 4.886922, 86400, 0, 0), -- Devout Follower
(@CGUID+364, 42428, 725, 3, 1, 1345.316, 990.6233, 207.9159, 4.869469, 86400, 0, 0), -- Devout Follower
(@CGUID+365, 42428, 725, 3, 1, 1340.127, 995.3264, 208.2328, 4.904375, 86400, 0, 0), -- Devout Follower
(@CGUID+366, 42428, 725, 3, 1, 1343.069, 991.9167, 208.0102, 4.886922, 86400, 0, 0), -- Devout Follower
(@CGUID+367, 49859, 725, 3, 1, 1307.451, 1067.639, 212.5142, 6.142572, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+368, 22515, 725, 3, 1, 1331.007, 988.7379, 207.9332, 2.495821, 86400, 0, 0), -- World Trigger
(@CGUID+369, 42428, 725, 3, 1, 1331.172, 992.2361, 208.128, 4.991642, 86400, 0, 0), -- Devout Follower
(@CGUID+370, 42428, 725, 3, 1, 1330.998, 988.0729, 207.8949, 5.009095, 86400, 0, 0), -- Devout Follower
(@CGUID+371, 42428, 725, 3, 1, 1327.616, 990.7188, 208.069, 5.026548, 86400, 0, 0), -- Devout Follower
(@CGUID+372, 42428, 725, 3, 1, 1331.95, 990.5208, 208.0276, 4.991642, 86400, 0, 0), -- Devout Follower
(@CGUID+373, 42428, 725, 3, 1, 1325.582, 989.9063, 208.0244, 5.044002, 86400, 0, 0), -- Devout Follower
(@CGUID+374, 42428, 725, 3, 1, 1329.387, 991.5313, 208.1015, 5.009095, 86400, 0, 0), -- Devout Follower
(@CGUID+375, 42428, 725, 3, 1, 1328.401, 989, 207.9684, 5.026548, 86400, 0, 0), -- Devout Follower
(@CGUID+376, 42428, 725, 3, 1, 1332.776, 988.7847, 207.9203, 4.991642, 86400, 0, 0), -- Devout Follower
(@CGUID+377, 42428, 725, 3, 1, 1330.179, 989.8125, 208.0008, 5.009095, 86400, 0, 0), -- Devout Follower
(@CGUID+378, 42428, 725, 3, 1, 1333.481, 987.2292, 207.8349, 4.991642, 86400, 0, 0), -- Devout Follower
(@CGUID+379, 42428, 725, 3, 1, 1338.771, 991.1042, 208.0012, 4.921828, 86400, 0, 0), -- Devout Follower
(@CGUID+380, 42428, 725, 3, 1, 1343.392, 990.2413, 207.9108, 4.886922, 86400, 0, 0), -- Devout Follower
(@CGUID+381, 42428, 725, 3, 1, 1340.49, 993.4774, 208.1229, 4.904375, 86400, 0, 0), -- Devout Follower
(@CGUID+382, 42428, 725, 3, 1, 1338, 994.8264, 208.2226, 4.921828, 86400, 0, 0), -- Devout Follower
(@CGUID+383, 42428, 725, 3, 1, 1341.217, 989.9219, 207.9115, 4.904375, 86400, 0, 0), -- Devout Follower
(@CGUID+384, 42428, 725, 3, 1, 1339.09, 989.4288, 207.9018, 4.921828, 86400, 0, 0), -- Devout Follower
(@CGUID+385, 42428, 725, 3, 1, 1340.903, 991.5938, 208.0107, 4.904375, 86400, 0, 0), -- Devout Follower
(@CGUID+386, 42428, 725, 3, 1, 1338.361, 992.9688, 208.1123, 4.921828, 86400, 0, 0), -- Devout Follower
(@CGUID+387, 42428, 725, 3, 1, 1303.38, 1084.194, 212.6435, 6.170799, 86400, 0, 0), -- Devout Follower
(@CGUID+388, 42428, 725, 3, 1, 1331.707, 986.5208, 207.8209, 5.009095, 86400, 0, 0), -- Devout Follower
(@CGUID+389, 42428, 725, 3, 1, 1329.925, 985.7118, 207.8039, 5.026548, 86400, 0, 0), -- Devout Follower
(@CGUID+390, 42428, 725, 3, 1, 1326.352, 988.191, 207.938, 5.044002, 86400, 0, 0), -- Devout Follower
(@CGUID+391, 42428, 725, 3, 1, 1323.627, 988.941, 207.9472, 5.061455, 86400, 0, 0), -- Devout Follower
(@CGUID+392, 42428, 725, 3, 1, 1329.224, 987.2639, 207.8639, 5.026548, 86400, 0, 0), -- Devout Follower
(@CGUID+393, 42428, 725, 3, 1, 1327.189, 986.4549, 207.8403, 5.044002, 86400, 0, 0), -- Devout Follower
(@CGUID+394, 42428, 725, 3, 1, 1324.405, 987.2083, 207.8552, 5.061455, 86400, 0, 0), -- Devout Follower
(@CGUID+395, 42428, 725, 3, 1, 1327.884, 984.9028, 207.7882, 5.044002, 86400, 0, 0), -- Devout Follower
(@CGUID+396, 42428, 725, 3, 1, 1325.227, 985.4896, 207.7709, 5.061455, 86400, 0, 0), -- Devout Follower
(@CGUID+397, 42428, 725, 3, 1, 1325.922, 983.934, 207.719, 5.061455, 86400, 0, 0), -- Devout Follower
(@CGUID+398, 42428, 725, 3, 1, 1318.747, 981.0521, 207.4487, 5.148721, 86400, 0, 0), -- Devout Follower
(@CGUID+399, 42428, 725, 3, 1, 1310.839, 978.1077, 207.2379, 5.218534, 86400, 0, 0), -- Devout Follower
(@CGUID+400, 42428, 725, 3, 1, 1315.719, 985.6614, 207.6693, 5.148721, 86400, 0, 0), -- Devout Follower
(@CGUID+401, 42428, 725, 3, 1, 1317.094, 980.0903, 207.4186, 5.166174, 86400, 0, 0), -- Devout Follower
(@CGUID+402, 42428, 725, 3, 1, 1316.163, 981.5174, 207.4372, 5.166174, 86400, 0, 0), -- Devout Follower
(@CGUID+403, 42428, 725, 3, 1, 1312.427, 983.6354, 207.5802, 5.183628, 86400, 0, 0), -- Devout Follower
(@CGUID+404, 42428, 725, 3, 1, 1315.451, 979.0226, 207.3799, 5.183628, 86400, 0, 0), -- Devout Follower
(@CGUID+405, 42428, 725, 3, 1, 1311.55, 980.9445, 207.4017, 5.201081, 86400, 0, 0), -- Devout Follower
(@CGUID+406, 42428, 725, 3, 1, 1308.745, 981.283, 207.4534, 5.218534, 86400, 0, 0), -- Devout Follower
(@CGUID+407, 42428, 725, 3, 1, 1313.552, 977.9202, 207.3265, 5.201081, 86400, 0, 0), -- Devout Follower
(@CGUID+408, 42428, 725, 3, 1, 1314.528, 980.4514, 207.385, 5.183628, 86400, 0, 0), -- Devout Follower
(@CGUID+409, 42428, 725, 3, 1, 1316.741, 984.0799, 207.568, 5.148721, 86400, 0, 0), -- Devout Follower
(@CGUID+410, 42428, 725, 3, 1, 1310.536, 982.5278, 207.5326, 5.201081, 86400, 0, 0), -- Devout Follower
(@CGUID+411, 42428, 725, 3, 1, 1314.057, 984.7014, 207.6281, 5.166174, 86400, 0, 0), -- Devout Follower
(@CGUID+412, 42428, 725, 3, 1, 1311.76, 976.6736, 207.2538, 5.218534, 86400, 0, 0), -- Devout Follower
(@CGUID+413, 42428, 725, 3, 1, 1313.458, 982.0486, 207.4716, 5.183628, 86400, 0, 0), -- Devout Follower
(@CGUID+414, 42428, 725, 3, 1, 1312.635, 979.3524, 207.3106, 5.201081, 86400, 0, 0), -- Devout Follower
(@CGUID+415, 42428, 725, 3, 1, 1309.771, 979.6858, 207.3214, 5.218534, 86400, 0, 0), -- Devout Follower
(@CGUID+416, 42428, 725, 3, 1, 1317.816, 982.4879, 207.4885, 5.148721, 86400, 0, 0), -- Devout Follower
(@CGUID+417, 42428, 725, 3, 1, 1315.095, 983.1163, 207.5196, 5.166174, 86400, 0, 0), -- Devout Follower
(@CGUID+418, 49859, 725, 3, 1, 1215.089, 1043.785, 259.4303, 0.5449995, 86400, 0, 0), -- Topaz Shale Hatchling
(@CGUID+419, 49929, 725, 3, 1, 1213.479, 1038.284, 259.2225, 1.553996, 86400, 0, 0); -- Crimson Shale Hatchling

DELETE FROM creature_aura WHERE guid BETWEEN @CGUID+1 AND @CGUID+419;
REPLACE INTO creature_aura (guid, aura) VALUES
(@CGUID+51, 300002), -- Stonecore Earthshaper
(@CGUID+53, 300002), -- Stonecore Warbringer 
(@CGUID+50, 300002), -- Stonecore Berserker
(@CGUID+52, 300002), -- Stonecore Warbringer 
(@CGUID+62, 300002), -- Stonecore Warbringer 
(@CGUID+63, 300002), -- Stonecore Warbringer 
(@CGUID+60, 300002), -- Stonecore Berserker
(@CGUID+61, 300002), -- Stonecore Earthshaper
(@CGUID+221, 300002), -- Stonecore Rift Conjurer
(@CGUID+219, 300002), -- Stonecore Warbringer
(@CGUID+222, 300002), -- Stonecore Warbringer
(@CGUID+265, 300002), -- Stonecore Warbringer
(@CGUID+266, 300002), -- Stonecore Rift Conjurer
(@CGUID+282, 300002), -- Stonecore Rift Conjurer
(@CGUID+288, 300002), -- Stonecore Warbringer
(@CGUID+284, 300002), -- Stonecore Warbringer
(@CGUID+300, 300002), -- Stonecore Warbringer
(@CGUID+299, 300002), -- Stonecore Warbringer
(@CGUID+301, 300002), -- Stonecore Rift Conjurer
(@CGUID+274, 300002), -- Stonecore Warbringer
(@CGUID+272, 300002), -- Stonecore Warbringer
(@CGUID+273, 300002), -- Stonecore Warbringer
(@CGUID+275, 300002), -- Stonecore Rift Conjurer 
(@CGUID+297, 300002), -- Stonecore Warbringer
(@CGUID+295, 300002), -- Stonecore Warbringer
(@CGUID+298, 300002), -- Stonecore Rift Conjurer 
(@CGUID+296, 300002), -- Stonecore Warbringer
(@CGUID+294, 300002), -- Stonecore Rift Conjurer 
(@CGUID+285, 300002), -- Stonecore Bruiser
(@CGUID+316, 300002), -- Stonecore Warbringer
(@CGUID+315, 300002), -- Stonecore Warbringer
(@CGUID+317, 300002), -- Stonecore Rift Conjurer 
(@CGUID+290, 300002), -- Stonecore Warbringer
(@CGUID+292, 300002), -- Stonecore Warbringer
(@CGUID+291, 300002), -- Stonecore Warbringer
(@CGUID+293, 300002), -- Stonecore Rift Conjurer
(@CGUID+79, 94610), -- Stonecore Berserker
(@CGUID+86, 94610), -- Stonecore Earthshaper
(@CGUID+82, 94610), -- Stonecore Warbringer
(@CGUID+89, 94610), -- Stonecore Warbringer
(@CGUID+85, 94610), -- Stonecore Earthshaper
(@CGUID+80, 94610), -- Stonecore Berserker
(@CGUID+83, 94610), -- Stonecore Warbringer
(@CGUID+78, 94610), -- Stonecore Berserker
(@CGUID+81, 94610), -- Stonecore Berserker
(@CGUID+84, 94610), -- Stonecore Earthshaper
(@CGUID+87, 94610), -- Stonecore Warbringer
(@CGUID+88, 94610); -- Stonecore Earthshaper

-- Sentry 217
DELETE FROM waypoint_data WHERE id = 44086014;
INSERT INTO waypoint_data (id, point, position_x, position_y, position_z, delay) VALUES 
 (44086014, 1, 1449.841187, 1220.232788, 231.585434, 5000), -- Stonecore Sentry
 (44086014, 2, 1468.351440, 1204.003174, 231.986008, 5000), -- Stonecore Sentry
 (44086014, 3, 1467.978516, 1193.967529, 231.077332, 5000), -- Stonecore Sentry
 (44086014, 4, 1443.122559, 1189.774170, 231.022064, 5000); -- Stonecore Sentry
INSERT INTO creature_path(guid, path) VALUES (@CGUID+217, 44086014);
UPDATE creature SET MovementType = 2 WHERE guid = @CGUID+217;
 -- 101
DELETE FROM waypoint_data WHERE id = 44086015;
INSERT INTO waypoint_data (id, point, position_x, position_y, position_z, delay) VALUES 
 (44086015, 1, 1118.702393, 1020.831909, 266.212402, 10000), -- Crystalspawn Giant
 (44086015, 2, 1163.165771, 1018.291138, 269.702454, 10000), -- Crystalspawn Giant
 (44086015, 3, 1120.566650, 1013.449402, 267.059357, 10000), -- Crystalspawn Giant
 (44086015, 4, 1079.121216, 973.824646, 261.564270, 10000); -- Crystalspawn Giant
INSERT INTO creature_path(guid, path) VALUES (@CGUID+101, 44086015);
UPDATE creature SET MovementType = 2 WHERE guid = @CGUID+101;
 -- 100
DELETE FROM waypoint_data WHERE id = 44086016;
INSERT INTO waypoint_data (id, point, position_x, position_y, position_z, delay) VALUES 
 (44086016, 1, 1172.411499, 1010.246338, 271.398438, 10000), -- Crystalspawn Giant
 (44086016, 2, 1159.622314, 1036.423340, 267.284393, 10000), -- Crystalspawn Giant
 (44086016, 3, 1135.521851, 1040.213501, 265.644196, 10000), -- Crystalspawn Giant
 (44086016, 4, 1131.257080, 1022.541382, 267.122009, 10000), -- Crystalspawn Giant
 (44086016, 5, 1158.442261, 1000.454590, 272.462097, 10000); -- Crystalspawn Giant
INSERT INTO creature_path(guid, path) VALUES (@CGUID+100, 44086016);
UPDATE creature SET MovementType = 2 WHERE guid = @CGUID+100;
 -- Bruiser 287
DELETE FROM waypoint_data WHERE id = 44086017;
INSERT INTO waypoint_data (id, point, position_x, position_y, position_z, delay) VALUES 
 (44086017, 1, 1543.928711, 1091.014282, 215.850693, 10000), -- Stonecore Bruiser
 (44086017, 2, 1550.928711, 1128.988647, 216.332809, 10000), -- Stonecore Bruiser
 (44086017, 3, 1582.550049, 1093.936157, 216.904556, 10000), -- Stonecore Bruiser
 (44086017, 4, 1550.920898, 1072.478027, 217.521973, 10000); -- Stonecore Bruiser
INSERT INTO creature_path(guid, path) VALUES (@CGUID+287, 44086017);
UPDATE creature SET MovementType = 2 WHERE guid = @CGUID+287;
 -- Bruiser 286
DELETE FROM waypoint_data WHERE id = 44086018;
INSERT INTO waypoint_data (id, point, position_x, position_y, position_z, delay) VALUES 
 (44086018, 1, 1556.101807, 1161.583984, 215.986908, 10000), -- Stonecore Bruiser
 (44086018, 2, 1533.974854, 1171.903687, 218.956924, 10000), -- Stonecore Bruiser
 (44086018, 3, 1572.738525, 1187.417480, 220.036758, 10000), -- Stonecore Bruiser
 (44086018, 4, 1578.037354, 1139.958496, 215.717316, 10000), -- Stonecore Bruiser
 (44086018, 5, 1563.912598, 1131.050537, 215.717316, 10000); -- Stonecore Bruiser
INSERT INTO creature_path(guid, path) VALUES (@CGUID+286, 44086018);
UPDATE creature SET MovementType = 2 WHERE guid = @CGUID+286;

DELETE FROM waypoint_data WHERE id = 44086022;
INSERT INTO waypoint_data (id, point, position_x, position_y, position_z, delay) VALUES 
 (44086022, 1, 1526.072876, 1177.700195, 220.079788, 10000), -- Stonecore Sentry
 (44086022, 2, 1511.740356, 1193.793579, 223.305771, 10000), -- Stonecore Sentry
 (44086022, 3, 1539.167969, 1216.943359, 223.592682, 10000), -- Stonecore Sentry
 (44086022, 4, 1538.030518, 1190.597290, 219.992920, 10000); -- Stonecore Sentry
INSERT INTO creature_path(guid, path) VALUES (@CGUID+269, 44086022);
UPDATE creature SET MovementType = 2 WHERE guid = @CGUID+269;
 
DELETE FROM waypoint_data WHERE id = 44086023;
INSERT INTO waypoint_data (id, point, position_x, position_y, position_z, delay) VALUES 
 (44086023, 1, 1560.523193, 1087.891602, 216.055206, 10000), -- Stonecore Sentry
 (44086023, 2, 1548.627808, 1066.872681, 217.983902, 10000), -- Stonecore Sentry
 (44086023, 3, 1526.556519, 1101.070313, 216.472046, 10000), -- Stonecore Sentry
 (44086023, 4, 1541.536499, 1121.267334, 216.332550, 10000); -- Stonecore Sentry
INSERT INTO creature_path(guid, path) VALUES (@CGUID+312, 44086023);
UPDATE creature SET MovementType = 2 WHERE guid = @CGUID+312;
 
DELETE FROM waypoint_data WHERE id = 44086024;
INSERT INTO waypoint_data (id, point, position_x, position_y, position_z, delay) VALUES 
 (44086024, 1, 1569.244873, 1127.867188, 215.716995, 10000), -- Stonecore Sentry
 (44086024, 2, 1583.361328, 1089.344604, 217.247498, 10000); -- Stonecore Sentry
INSERT INTO creature_path(guid, path) VALUES (@CGUID+304, 44086024);
UPDATE creature SET MovementType = 2 WHERE guid = @CGUID+304;

DELETE FROM waypoint_data WHERE id = 44086025;
INSERT INTO waypoint_data (id, point, position_x, position_y, position_z, delay) VALUES 
 (44086025, 1, 1347.580322, 1119.872925, 213.111847, 10000), -- Stonecore Bruiser
 (44086025, 2, 1304.679565, 1104.403320, 213.303192, 10000), -- Stonecore Bruiser
 (44086025, 3, 1304.138672, 1076.635132, 212.361710, 10000), -- Stonecore Bruiser
 (44086025, 4, 1366.747559, 1062.311035, 212.769073, 10000); -- Stonecore Bruiser
INSERT INTO creature_path(guid, path) VALUES (@CGUID+218, 44086024);
UPDATE creature SET MovementType = 2 WHERE guid = @CGUID+218;

DELETE FROM waypoint_data WHERE id = 44086028;
INSERT INTO waypoint_data (id, point, position_x, position_y, position_z, delay) VALUES 
 (44086028, 1, 1544.773193, 1151.901367, 216.551224, 10000), -- Stonecore Sentry
 (44086028, 2, 1531.369873, 1171.093994, 219.058975, 10000); -- Stonecore Sentry
INSERT INTO creature_path(guid, path) VALUES (@CGUID+277, 44086028);
UPDATE creature SET MovementType = 2 WHERE guid = @CGUID+277;

-- Devout Followers random movement
UPDATE creature SET spawndist = 40, MovementType = 1 WHERE guid IN (@CGUID+245, @CGUID+243, @CGUID+239, @CGUID+249, @CGUID+236, @CGUID+244, @CGUID+233, @CGUID+232, @CGUID+235, @CGUID+257, @CGUID+248, @CGUID+237, @CGUID+231, @CGUID+238, @CGUID+242, @CGUID+240, @CGUID+230, @CGUID+234, @CGUID+256, @CGUID+254, @CGUID+229, @CGUID+253, @CGUID+342, @CGUID+341, @CGUID+344, @CGUID+343, @CGUID+334, @CGUID+350, @CGUID+340, @CGUID+353, @CGUID+354, @CGUID+358, @CGUID+362);

-- Azil room - kneel animation
REPLACE INTO creature_bytes (guid, `index`, bytes) VALUES
(@CGUID+392, 0, 8), -- Devout Follower
(@CGUID+375, 0, 8), -- Devout Follower
(@CGUID+393, 0, 8), -- Devout Follower
(@CGUID+389, 0, 8), -- Devout Follower
(@CGUID+370, 0, 8), -- Devout Follower
(@CGUID+377, 0, 8), -- Devout Follower
(@CGUID+390, 0, 8), -- Devout Follower
(@CGUID+395, 0, 8), -- Devout Follower
(@CGUID+388, 0, 8), -- Devout Follower
(@CGUID+371, 0, 8), -- Devout Follower
(@CGUID+374, 0, 8), -- Devout Follower
(@CGUID+376, 0, 8), -- Devout Follower
(@CGUID+373, 0, 8), -- Devout Follower
(@CGUID+396, 0, 8), -- Devout Follower
(@CGUID+372, 0, 8), -- Devout Follower
(@CGUID+394, 0, 8), -- Devout Follower
(@CGUID+378, 0, 8), -- Devout Follower
(@CGUID+397, 0, 8), -- Devout Follower
(@CGUID+369, 0, 8), -- Devout Follower
(@CGUID+391, 0, 8), -- Devout Follower
(@CGUID+384, 0, 8), -- Devout Follower
(@CGUID+379, 0, 8), -- Devout Follower
(@CGUID+386, 0, 8), -- Devout Follower
(@CGUID+382, 0, 8), -- Devout Follower
(@CGUID+398, 0, 8), -- Devout Follower
(@CGUID+416, 0, 8), -- Devout Follower
(@CGUID+383, 0, 8), -- Devout Follower
(@CGUID+385, 0, 8), -- Devout Follower
(@CGUID+409, 0, 8), -- Devout Follower
(@CGUID+381, 0, 8), -- Devout Follower
(@CGUID+400, 0, 8), -- Devout Follower
(@CGUID+365, 0, 8), -- Devout Follower
(@CGUID+401, 0, 8), -- Devout Follower
(@CGUID+402, 0, 8), -- Devout Follower
(@CGUID+417, 0, 8), -- Devout Follower
(@CGUID+380, 0, 8), -- Devout Follower
(@CGUID+366, 0, 8), -- Devout Follower
(@CGUID+363, 0, 8), -- Devout Follower
(@CGUID+411, 0, 8), -- Devout Follower
(@CGUID+360, 0, 8), -- Devout Follower
(@CGUID+404, 0, 8), -- Devout Follower
(@CGUID+408, 0, 8), -- Devout Follower
(@CGUID+413, 0, 8), -- Devout Follower
(@CGUID+364, 0, 8), -- Devout Follower
(@CGUID+361, 0, 8), -- Devout Follower
(@CGUID+403, 0, 8), -- Devout Follower
(@CGUID+357, 0, 8), -- Devout Follower
(@CGUID+352, 0, 8), -- Devout Follower
(@CGUID+407, 0, 8), -- Devout Follower
(@CGUID+414, 0, 8), -- Devout Follower
(@CGUID+359, 0, 8), -- Devout Follower
(@CGUID+405, 0, 8), -- Devout Follower
(@CGUID+355, 0, 8), -- Devout Follower
(@CGUID+351, 0, 8), -- Devout Follower
(@CGUID+410, 0, 8), -- Devout Follower
(@CGUID+349, 0, 8), -- Devout Follower
(@CGUID+412, 0, 8), -- Devout Follower
(@CGUID+399, 0, 8), -- Devout Follower
(@CGUID+415, 0, 8), -- Devout Follower
(@CGUID+406, 0, 8); -- Devout Follower

DELETE FROM creature_formations WHERE leaderGUID IN (@CGUID+181, @CGUID+148);
INSERT INTO creature_formations (leaderGUID, memberGUID, dist, angle, groupAI) VALUES
(@CGUID+181, @CGUID+181, 0, 0, 2), -- Rock Borer 
(@CGUID+181, @CGUID+145, 4, 36, 2), -- Rock Borer 
(@CGUID+181, @CGUID+182, 5, 72, 2), -- Rock Borer 
(@CGUID+181, @CGUID+146, 3, 108, 2), -- Rock Borer 
(@CGUID+181, @CGUID+185, 5, 144, 2), -- Rock Borer 
(@CGUID+181, @CGUID+147, 7, 180, 2), -- Rock Borer 
(@CGUID+181, @CGUID+144, 6, 216, 2), -- Rock Borer 
(@CGUID+181, @CGUID+180, 8, 252, 2), -- Rock Borer 
(@CGUID+181, @CGUID+149, 8, 288, 2), -- Rock Borer 
(@CGUID+181, @CGUID+187, 6, 359, 2), -- Rock Borer 
(@CGUID+148, @CGUID+148, 0, 0, 2), -- Rock Borer 
(@CGUID+148, @CGUID+186, 4, 36, 2), -- Rock Borer 
(@CGUID+148, @CGUID+184, 5, 72, 2), -- Rock Borer 
(@CGUID+148, @CGUID+159, 3, 108, 2), -- Rock Borer 
(@CGUID+148, @CGUID+158, 5, 144, 2), -- Rock Borer 
(@CGUID+148, @CGUID+183, 7, 180, 2), -- Rock Borer 
(@CGUID+148, @CGUID+150, 6, 216, 2), -- Rock Borer 
(@CGUID+148, @CGUID+188, 8, 252, 2), -- Rock Borer 
(@CGUID+148, @CGUID+160, 8, 288, 2), -- Rock Borer 
(@CGUID+148, @CGUID+189, 6, 359, 2); -- Rock Borer 

DELETE FROM waypoint_data WHERE id = 44086026;
INSERT INTO waypoint_data (id, point, position_x, position_y, position_z, move_flag) VALUES 
 (44086026, 1, 1122.619263, 1039.250244, 265.174988, 1), -- Rock Borer
 (44086026, 2, 1135.737671, 1043.302124, 265.514648, 1), -- Rock Borer
 (44086026, 3, 1149.306274, 1059.209717, 265.030640, 1), -- Rock Borer
 (44086026, 4, 1157.976685, 1062.031006, 265.303772, 1), -- Rock Borer
 (44086026, 5, 1158.847290, 1043.677979, 266.097137, 1), -- Rock Borer
 (44086026, 6, 1162.007690, 1028.536743, 268.307617, 1), -- Rock Borer
 (44086026, 7, 1175.027832, 1013.161621, 271.235138, 1), -- Rock Borer
 (44086026, 8, 1173.817627, 986.018188, 275.657745, 1), -- Rock Borer
 (44086026, 9, 1165.566528, 985.930847, 275.883820, 1), -- Rock Borer
 (44086026, 10, 1158.307373, 996.324951, 273.509216, 1), -- Rock Borer
 (44086026, 11, 1145.141968, 1011.033508, 269.887512, 1), -- Rock Borer
 (44086026, 12, 1119.188354, 1035.017578, 265.168579, 1); -- Rock Borer
INSERT INTO creature_path(guid, path) VALUES (@CGUID+181, 44086026);
UPDATE creature SET MovementType = 2 WHERE guid = @CGUID+181;

DELETE FROM waypoint_data WHERE id = 44086027;
INSERT INTO waypoint_data (id, point, position_x, position_y, position_z, move_flag) VALUES 
 (44086027, 1, 1109.538940, 1051.105591, 266.098236, 1), -- Rock Borer
 (44086027, 2, 1126.161133, 1042.299072, 265.525146, 1), -- Rock Borer
 (44086027, 3, 1150.131226, 1004.602966, 271.577026, 1), -- Rock Borer
 (44086027, 4, 1177.853638, 1013.811340, 271.403473, 1), -- Rock Borer
 (44086027, 5, 1156.905884, 1034.597534, 266.837585, 1), -- Rock Borer
 (44086027, 6, 1110.047974, 1028.738281, 266.435059, 1), -- Rock Borer
 (44086027, 7, 1095.869873, 1010.124939, 265.457489, 1), -- Rock Borer
 (44086027, 8, 1082.296021, 989.996460, 265.428040, 1), -- Rock Borer
 (44086027, 9, 1094.045532, 989.740540, 264.136383, 1), -- Rock Borer
 (44086027, 10, 1110.881958, 1012.001770, 266.082245, 1), -- Rock Borer
 (44086027, 11, 1113.406860, 1041.619873, 265.743988, 1); -- Rock Borer
INSERT INTO creature_path(guid, path) VALUES (@CGUID+148, 44086027);
UPDATE creature SET MovementType = 2 WHERE guid = @CGUID+148;

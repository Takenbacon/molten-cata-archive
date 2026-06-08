DELETE FROM instance_template WHERE map = 754;
INSERT INTO instance_template VALUES
(754, 0, 'instance_throne_of_the_four_winds', 1);

DELETE FROM creature WHERE map = 754;
DELETE FROM gameobject WHERE map = 754;

DELETE FROM areatrigger_scripts WHERE entry IN (6274,6275,6276,6277,6278,6279,6280,6290);
INSERT INTO areatrigger_scripts (entry, ScriptName) VALUES
(6274, 'at_slipstream_tot4w'),
(6275, 'at_slipstream_tot4w'),
(6276, 'at_slipstream_tot4w'),
(6277, 'at_slipstream_tot4w'),
(6278, 'at_slipstream_tot4w'),
(6279, 'at_slipstream_tot4w'),
(6280, 'at_slipstream_tot4w'),
(6290, 'at_slipstream_tot4w');

UPDATE creature_template SET ScriptName = 'npc_slipstream_tot4w', InhabitType = 4, VehicleId = 1238 WHERE entry = 47066;
DELETE FROM creature_template_aura WHERE entry = 47066;
INSERT INTO creature_template_aura (entry, aura) VALUES
(47066, 87713); -- Slipstream Visual
DELETE FROM npc_spellclick_spells WHERE npc_entry = 47066;
INSERT INTO npc_spellclick_spells (npc_entry, spell_id, cast_flags, user_type) VALUES
(47066, 87742, 1, 0);

INSERT INTO `creature` (`id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `AreaId`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(45870, 754, 15, 1, 0, 0, -48.5569, 1054.37, 198.456, 4.70171, 604800 , 0, 0, 4294600, 0, 0, 0, 0, 0, 0), -- Anshal
(45871, 754, 15, 1, 0, 0, 188.114, 813.822, 198.456, 3.12542, 604800 , 0, 0, 7300820, 0, 0, 0, 0, 0, 0), -- Nezir
(45872, 754, 15, 1, 0, 0, -52.8208, 577.173, 198.456, 1.56596, 604800 , 0, 0, 4294600, 0, 0, 0, 0, 0, 0), -- Rohash
(46753, 754, 15, 1, 0, 0, -50.4909, 815.868, 189.984, 3.944043, 604800 , 0, 0, 4294600, 0, 0, 0, 0, 0, 0), -- Al'Akir

(47066, 754, 15, 32, 0, 0, -48.5569, 1054.37, 198.456, 4.70171, 300, 0, 0, 1, 0, 0, 0, 0, 0, 0), -- Slipstream - Anshal
(47066, 754, 15, 32, 0, 0, 188.114, 813.822, 198.456, 3.12542, 300, 0, 0, 1, 0, 0, 0, 0, 0, 0), -- Slipstream - Nezir
(47066, 754, 15, 32, 0, 0, -52.8208, 577.173, 198.456, 1.56596, 300, 0, 0, 1, 0, 0, 0, 0, 0, 0), -- Slipstream - Rohash

-- (47066, 754, 15, 1, 0, 0, -240.162, 769.122, 195.846, 5.49923, 300, 0, 0, 42, 0, 0, 0, 0, 0, 0), -- Slipstream
-- (47066, 754, 15, 1, 0, 0, -101.552, 626.445, 195.848, 2.35436, 300, 0, 0, 42, 0, 0, 0, 0, 0, 0),
-- (47066, 754, 15, 1, 0, 0, -3.43208, 626.723, 195.846, 0.816079, 300, 0, 0, 42, 0, 0, 0, 0, 0, 0),
-- (47066, 754, 15, 1, 0, 0, 138.67, 764.981, 195.846, 3.92453, 300, 0, 0, 42, 0, 0, 0, 0, 0, 0),
-- (47066, 754, 15, 1, 0, 0, 138.693, 862.983, 195.847, 2.36697, 300, 0, 0, 42, 0, 0, 0, 0, 0, 0),
-- (47066, 754, 15, 1, 0, 0, 0.51813, 1004.95, 195.846, 5.50298, 300, 0, 0, 42, 0, 0, 0, 0, 0, 0),
-- (47066, 754, 15, 1, 0, 0, -97.3398, 1005.53, 195.846, 3.93802, 300, 0, 0, 42, 0, 0, 0, 0, 0, 0),
-- (47066, 754, 15, 1, 0, 0, -239.742, 867.066, 195.846, 0.784143, 300, 0, 0, 42, 0, 0, 0, 0, 0, 0),
(46419, 754, 15, 1, 0, 0, -51.4479, 576.844, 251.4623, 2.338741, 300, 0, 0, 42, 0, 0, 0, 0, 0, 0), -- Hurricane (Area: -Unknown-)
(46419, 754, 15, 1, 0, 0, -51.4479, 576.844, 248.5193, 2.338741, 300, 0, 0, 42, 0, 0, 0, 0, 0, 0), -- Hurricane (Area: -Unknown-)
(46419, 754, 15, 1, 0, 0, -51.4479, 576.844, 250.6343, 2.338741, 300, 0, 0, 42, 0, 0, 0, 0, 0, 0), -- Hurricane (Area: -Unknown-)
(46419, 754, 15, 1, 0, 0, -51.4479, 576.844, 249.8813, 2.338741, 300, 0, 0, 42, 0, 0, 0, 0, 0, 0), -- Hurricane (Area: -Unknown-)
(46419, 754, 15, 1, 0, 0, -51.4479, 576.844, 247.5933, 2.338741, 300, 0, 0, 42, 0, 0, 0, 0, 0, 0); -- Hurricane (Area: -Unknown-)

INSERT INTO `gameobject` (`id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES

(207891, 754, 1, 1, -50.4909, 815.868, 332.984, 3.140180, 0, 0, 0, 0, -600, 0, 1),
(207892, 754, 2, 1, -50.4909, 815.868, 332.984, 3.140180, 0, 0, 0, 0, -600, 0, 1),
(207893, 754, 4, 1, -50.4909, 815.868, 332.984, 3.140180, 0, 0, 0, 0, -600, 0, 1),
(207894, 754, 8, 1, -50.4909, 815.868, 332.984, 3.140180, 0, 0, 0, 0, -600, 0, 1),
(207737, 754, 15, 1, -272.076, 816.277, 202, 3.140180, 0, 0, 0.999898, -0.0280381, 300, 0, 1), -- Raid Platform
(206699, 754, 15, 1, -48.5569, 1054.37,  200.527603, 4.70171, 0, 0, 0.999898, -0.0280381, 300, 0, 1), -- Anshal Effect
(206700, 754, 15, 1, 188.114, 813.822,  202.527603, 3.12542, 0, 0, 0.999898, -0.0280381, 300, 0, 1), -- Nezir Effect
(206701, 754, 15, 1, -52.8208, 577.173,  200.527603, 1.56596, 0, 0, 0.999898, -0.0280381, 300, 0, 1), -- Rohash Effect
(207922, 754, 15, 1, -50.4909, 815.868, 189.984, 3.11662, 0, 0, 0.999898, -0.0280381, 300, 0, 1), --  Al'Akir Effect
(207930, 754, 15, 1, -247.607, 776.485, 198.458, 2.35754, 0, 0, 0.924137, 0.38206, 300, 0, 1), -- Slipstream Effects
(207929, 754, 15, 1, -94.2481, 619.219, 198.458, 5.50306, 0, 0, 0.380245, -0.924886, 300, 0, 1),
(207928, 754, 15, 1, -11.2602, 618.869, 198.458, 3.93226, 0, 0, 0.922867, -0.385118, 300, 0, 1),
(207927, 754, 15, 1, 146.138, 772.356, 198.458, 0.826014, 0, 0, 0.401365, 0.915918, 300, 0, 1),
(207926, 754, 15, 1, 146.203, 855.315, 198.458, 5.49834, 0, 0, 0.382429, -0.923985, 300, 0, 1),
(207925, 754, 15, 1, -7.08924, 1012.53, 198.458, 2.3489, 0, 0, 0.922478, 0.386049, 300, 0, 1),
(207924, 754, 15, 1, -90.0826, 1012.85, 198.458, 0.772608, 0, 0, 0.376767, 0.926308, 300, 0, 1),
(207923, 754, 15, 1, -247.379, 859.524, 198.458, 3.92598, 0, 0, 0.924073, -0.382215, 300, 0, 1);

UPDATE creature_template SET minlevel = 85, maxlevel = 85, faction = 16, DamageModifier = 1, HealthModifier = 1.45532, ManaModifier = 1, VehicleId = 0, mingold = 0, maxgold = 0, mechanic_immune_mask = 0, flags_extra = 0 WHERE entry = 45812; -- Ravenous Creeper
UPDATE creature_template SET minlevel = 1, maxlevel = 1, faction = 35, DamageModifier = 7.5, HealthModifier = 1, ManaModifier = 1, VehicleId = 0, mingold = 0, maxgold = 0, mechanic_immune_mask = 0, flags_extra = 0 WHERE entry = 45813; -- Ravenous Creeper Trigger
UPDATE creature_template SET minlevel = 85, maxlevel = 85, faction = 16, DamageModifier = 1, HealthModifier = 100000, ManaModifier = 1, VehicleId = 0, mingold = 0, maxgold = 0, mechanic_immune_mask = 0, flags_extra = 0 WHERE entry = 46186; -- Ice Patch
UPDATE creature_template SET minlevel = 85, maxlevel = 85, faction = 16, DamageModifier = 1, HealthModifier = 100000, ManaModifier = 1, VehicleId = 0, mingold = 0, maxgold = 0, mechanic_immune_mask = 0, flags_extra = 0 WHERE entry = 46207; -- Tornado
UPDATE creature_template SET minlevel = 85, maxlevel = 85, faction = 16, DamageModifier = 1, HealthModifier = 1, ManaModifier = 1, VehicleId = 0, mingold = 0, maxgold = 0, mechanic_immune_mask = 0, flags_extra = 0 WHERE entry = 46246; -- Soothing Breeze
UPDATE creature_template SET minlevel = 88, maxlevel = 88, faction = 16, DamageModifier = 15, HealthModifier = 50, ManaModifier = 0.009504, VehicleId = 1318, mingold = 0, maxgold = 0, mechanic_immune_mask = 667631615, flags_extra = 1 WHERE entry = 45870; -- Anshal
UPDATE creature_template SET minlevel = 88, maxlevel = 88, faction = 16, DamageModifier = 15, HealthModifier = 85, ManaModifier = 0.009504, VehicleId = 1319, mingold = 2750000, maxgold = 2800000, mechanic_immune_mask = 667631615, flags_extra = 1 WHERE entry = 45871; -- Nezir
UPDATE creature_template SET minlevel = 88, maxlevel = 88, faction = 16, DamageModifier = 15, HealthModifier = 50, ManaModifier = 0.009504, VehicleId = 1322, mingold = 0, maxgold = 0, mechanic_immune_mask = 667631615, flags_extra = 1 WHERE entry = 45872; -- Rohash
UPDATE creature_template SET minlevel = 88, maxlevel = 88, faction = 16, DamageModifier = 25, HealthModifier = 170.004, ManaModifier = 0.009504, VehicleId = 1321, mingold = 0, maxgold = 0, mechanic_immune_mask = 667631615, flags_extra = 1 WHERE entry = 50095; -- Rohash (1)
UPDATE creature_template SET minlevel = 88, maxlevel = 88, faction = 16, DamageModifier = 25, HealthModifier = 301, ManaModifier = 0.009504, VehicleId = 1319, mingold = 2770969, maxgold = 2770969, mechanic_immune_mask = 667631615, flags_extra = 1 WHERE entry = 50098; -- Nezir (1)
UPDATE creature_template SET minlevel = 88, maxlevel = 88, faction = 16, DamageModifier = 25, HealthModifier = 170.004, ManaModifier = 0.009504, VehicleId = 1318, mingold = 0, maxgold = 0, mechanic_immune_mask = 667631615, flags_extra = 1 WHERE entry = 50103; -- Anshal (1)

-- CONCLAVE OF WIND

UPDATE creature_template SET difficulty_entry_1 = 50103, difficulty_entry_2 = 50113, difficulty_entry_3 = 50123 WHERE entry = 45870; -- Anshal
UPDATE creature_template SET minlevel = 88, maxlevel = 88, faction = 16, flags_extra = 1, mechanic_immune_mask = 667631615 WHERE entry IN (50103, 50113, 50123);

UPDATE creature_template SET difficulty_entry_1 = 50098, difficulty_entry_2 = 50108, difficulty_entry_3 = 50118 WHERE entry = 45871; -- Nezir
UPDATE creature_template SET minlevel = 88, maxlevel = 88, faction = 16, flags_extra = 1, mechanic_immune_mask = 667631615 WHERE entry IN (50098, 50108, 50118);

UPDATE creature_template SET difficulty_entry_1 = 50095, difficulty_entry_2 = 50105, difficulty_entry_3 = 50115 WHERE entry = 45872; -- Rohash
UPDATE creature_template SET minlevel = 88, maxlevel = 88, faction = 16, flags_extra = 1, mechanic_immune_mask = 667631615 WHERE entry IN (50095, 50105, 50115);

UPDATE creature_template SET DamageModifier = 15, lootId = entry WHERE entry IN (45870, 45871, 45872); -- 10n
UPDATE creature_template SET DamageModifier = 25, lootId = entry WHERE entry IN (50103, 50098, 50095); -- 25n
UPDATE creature_template SET DamageModifier = 25, lootId = entry WHERE entry IN (50113, 50108, 50105); -- 10hc
UPDATE creature_template SET DamageModifier = 35, lootId = entry WHERE entry IN (50123, 50118, 50115); -- 25hc

UPDATE creature_template SET unit_class = 4, InhabitType = 1, flags_extra = flags_extra | 1, ScriptName = 'boss_anshal' WHERE entry = 45870; -- Anshal
UPDATE creature_template SET unit_class = 4, InhabitType = 1, flags_extra = flags_extra | 1, ScriptName = 'boss_nezir' WHERE entry = 45871; -- Nezir
UPDATE creature_template SET unit_class = 4, InhabitType = 1, flags_extra = flags_extra | 1, ScriptName = 'boss_rohash' WHERE entry = 45872; -- Rohash
UPDATE creature_template SET ScriptName = 'npc_nurture_stalker' WHERE entry = 45813;
UPDATE creature_template SET faction = 14, flags_extra = 128 WHERE entry IN (46246, 46207, 45813, 46186, 46985, 46419);
UPDATE creature_template SET InhabitType = 4, flags_extra = 128 WHERE entry = 46419; -- Hurricane
UPDATE creature_template SET faction = 35, flags_extra = 128 WHERE entry IN ( 46985);
UPDATE `creature_template` SET modelid1 = 35402, modelid2 = 0, `minlevel`=80, `maxlevel`=80, `faction`=14, `speed_walk`=0.4285714, `speed_run`=1.2, `baseattacktime`=2000, `rangeattacktime`=2000, `unit_flags`=33554432, `VehicleId`=1185 WHERE `entry`=46419; -- Hurricane

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`IN (88835, 86290, 86193, 85480, 86481);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition` ,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,88835,0,0,31,0,4,0,0,0,0,'',''), -- Achievement Spell - target players
-- (13,1,86290,0,0,31,0,3,45812,0,0,0,'',''), -- Catch Fall -. target alakir
(13,1,86290,0,0,31,0,3,45812,0,0,0,'',''),
(13,1,85480,0,0,31,0,3,45872,0,0,0,'',''),
(13,1,86193,0,0,31,0,3,45872,0,0,0,'',''),
(13,1,86481,0,0,31,0,3,46419,0,0,0,'','');

DELETE FROM creature_template_aura WHERE entry IN (45813, 46246, 46207, 46186);
INSERT INTO creature_template_aura (entry, aura) VALUES
(46186, 86107), -- Ice Patch
(45813, 85428), -- Nurture trigger
(46246, 86208), -- Soothing Breeze - Visual
(46246, 86206), -- Soothing Breeze - Heal
(46246, 86207), -- Soothing Breeze - Silence
(46207, 86134); -- Tornado

DELETE FROM spell_script_names WHERE spell_id IN (85480, 85763,85573,93190,93191,93192,85576,93181,93182,93183,85578,93147,93148,93149);
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(85480, 'spell_rohash_wind_blast_periodic'),
(85763, 'spell_conclave_winds_distance_checker'),
(85573, 'spell_conclave_winds_damage'), -- Deafening
(93190, 'spell_conclave_winds_damage'), -- Deafening
(93191, 'spell_conclave_winds_damage'), -- Deafening
(93192, 'spell_conclave_winds_damage'), -- Deafening
(85576, 'spell_conclave_winds_damage'), -- Withering
(93181, 'spell_conclave_winds_damage'), -- Withering
(93182, 'spell_conclave_winds_damage'), -- Withering
(93183, 'spell_conclave_winds_damage'), -- Withering
(85578, 'spell_conclave_winds_damage'), -- Chilling
(93147, 'spell_conclave_winds_damage'), -- Chilling
(93148, 'spell_conclave_winds_damage'), -- Chilling
(93149, 'spell_conclave_winds_damage'); -- Chilling



DELETE FROM creature_text WHERE entry IN (45870, 45871, 45872);
INSERT INTO creature_text (entry, groupid, id, text, type, language, probability, emote, duration, sound, comment) VALUES
(45870, 0, 0, 'It shall be I that earns the favor of our lord by casting out the intruders. My calmest wind shall prove too much for them!', 14, 0, 100, 0, 0, 0, 'Anshal SAY_AGGRO'),
(45870, 1, 0, 'The power of our winds, UNLEASHED!', 14, 0, 100, 0, 0, 0, 'Anshal SAY_FULL_POWER'),
(45870, 2, 0, 'My power grows feeble, brothers. I shamefully must rely on you for a time.', 14, 0, 100, 0, 0, 0, 'Anshal SAY_LOW_ENERGY'),
(45870, 3, 0, 'Begone, outsiders!', 14, 0, 100, 0, 0, 0, 'Anshal SAY_SLAY'),
(45870, 3, 1, 'Your presence shall no longer defile our home!', 14, 0, 100, 0, 0, 0, 'Anshal SAY_SLAY'),

(45871, 0, 0, 'As I am the strongest wind, it shall be I that tears the invaders apart!', 14, 0, 100, 0, 0, 0, 'Nezir SAY_AGGRO'),
(45871, 1, 0, 'The power of our winds, UNLEASHED!', 14, 0, 100, 0, 0, 0, 'Nezir SAY_FULL_POWER'),
(45871, 2, 0, 'The intruders stand fast, brothers. I cannot break them. Allow me a brief respite to strengthen my winds.', 14, 0, 100, 0, 0, 0, 'Nezir SAY_LOW_ENERGY'),

(45872, 0, 0, 'The honor of slaying the interlopers shall be mine, brothers! Their feeble bodies will freeze solid from my wind''s icy chill!', 14, 0, 100, 0, 0, 0, 'Rohash SAY_AGGRO'),
(45872, 1, 0, 'The power of our winds, UNLEASHED!', 14, 0, 100, 0, 0, 0, 'Rohash SAY_FULL_POWER'),
(45872, 2, 0, 'The intruders stand fast, brothers. I cannot break them. Allow me a brief respite to strengthen my winds.', 14, 0, 100, 0, 0, 0, 'Rohash SAY_LOW_ENERGY');

-- (55869, 2, 0, 'The Conclave of Wind has dissipated. Your honorable conduct and determination have earned you the right to face me in battle, mortals. I await your assault on my platform! Come!', 14, 0, 100, 0, 0, 25777, 'Al''Akir'),

-- AL'AKIR

DELETE FROM spell_linked_spell WHERE spell_trigger IN (88858, 93286, 93287, 93288, 91020, 93258, 93259, 93260);
REPLACE INTO spell_linked_spell (spell_trigger, spell_effect, type, comment) VALUES
(88858, -82724, 1, 'Al''Akir - Wind Burst - Remove Eye of the Storm'),
(93286, -82724, 1, 'Al''Akir - Wind Burst - Remove Eye of the Storm'),
(93287, -82724, 1, 'Al''Akir - Wind Burst - Remove Eye of the Storm'),
(93288, -82724, 1, 'Al''Akir - Wind Burst - Remove Eye of the Storm');

DELETE FROM spell_script_names WHERE spell_id = 87470;
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(87470, 'spell_alakir_ice_storm');

DELETE FROM vehicle_template_accessory WHERE entry = 47806;
INSERT INTO vehicle_template_accessory (entry, accessory_entry, seat_id, minion, description, summontype, summontimer) VALUES
(47806, 47807, 0, 0, 'Relentless Storm Initial Vehicle - Relentless Storm slot 0', 8, 0),
(47806, 47807, 1, 0, 'Relentless Storm Initial Vehicle - Relentless Storm slot 1', 8, 0),
(47806, 47807, 2, 0, 'Relentless Storm Initial Vehicle - Relentless Storm slot 2', 8, 0),
(47806, 47807, 3, 0, 'Relentless Storm Initial Vehicle - Relentless Storm slot 3', 8, 0),
(47806, 47807, 4, 0, 'Relentless Storm Initial Vehicle - Relentless Storm slot 4', 8, 0),
(47806, 47807, 5, 0, 'Relentless Storm Initial Vehicle - Relentless Storm slot 5', 8, 0);

DELETE FROM npc_spellclick_spells WHERE npc_entry IN (47806, 45710);
INSERT INTO npc_spellclick_spells (npc_entry, spell_id, cast_flags, user_type) VALUES
(45710, 85282, 1, 0),
(47806, 46598, 1, 0);

DELETE FROM areatrigger_scripts WHERE entry = 6281;
INSERT INTO areatrigger_scripts (entry, ScriptName) VALUES
(6281, 'at_alakir_fall');

UPDATE creature_template SET flags_extra = 128, VehicleId = 1134, InhabitType = 4, ScriptName = 'npc_fall_catcher' WHERE entry = 45710; -- Fall Catcher
UPDATE gameobject_template SET type = 33, data0 = 100, data2 = 25, data10 = 1, data11 = 1, data18 = 94, data23 = 1 WHERE entry = 207737; -- Raid Platform

UPDATE creature_template SET difficulty_entry_1 = 50203, difficulty_entry_2 = 50217, difficulty_entry_3 = 50231, ScriptName = 'boss_alakir' WHERE entry = 46753;
UPDATE creature_template SET minlevel = 88, maxlevel = 88, faction = 14 WHERE entry IN (46753, 50203, 50217, 50231);
UPDATE creature_template SET InhabitType = 4, DamageModifier = 20, flags_extra = flags_extra | 0x20000000 WHERE entry = 46753; -- Al'akir 10N
UPDATE creature_template SET InhabitType = 4, DamageModifier = 35, flags_extra = flags_extra | 0x20000000 WHERE entry = 50203; -- Al'akir 25N
UPDATE creature_template SET InhabitType = 4, DamageModifier = 35, flags_extra = flags_extra | 0x20000000 WHERE entry = 50217; -- Al'akir 10H
UPDATE creature_template SET InhabitType = 4, DamageModifier = 40, flags_extra = flags_extra | 0x20000000 WHERE entry = 50231; -- Al'akir 25H
UPDATE creature_model_info SET BoundingRadius = 0.7, CombatReach = 40, gender = 0 WHERE DisplayID = 35248; -- Al'Akir P1
UPDATE creature_model_info SET BoundingRadius = 0.7, CombatReach = 60, gender = 0 WHERE DisplayID = 36062; -- Al'Akir P3

UPDATE creature_template SET VehicleId = 1358, flags_extra = 128, ScriptName = 'npc_squall_line_vehicle' WHERE entry IN (47034, 48852);
UPDATE creature_template SET flags_extra = 128, faction = 14, minlevel = 88, maxlevel = 88, ScriptName = 'npc_squall_line_tornado' WHERE entry IN (48855, 48854);
UPDATE creature_template SET VehicleId = 1359 WHERE entry = 48855; -- Squall Line - SE
UPDATE creature_template SET VehicleId = 1246  WHERE entry = 48854; -- Squall Line - SW
UPDATE creature_template SET VehicleId = 1300, ScriptName = 'npc_relentless_storm', flags_extra = 128 WHERE entry = 47806; -- Relentless Storm Initial Vehicle
UPDATE creature_template SET VehicleId = 1290, flags_extra = 128, InhabitType = 4 WHERE entry = 47807; -- Relentless Storm

UPDATE creature_template SET ScriptName = 'npc_ice_storm_main', flags_extra = 128 WHERE entry = 46734;
UPDATE creature_template SET faction = 14, flags_extra = 128 WHERE entry = 46973;
UPDATE creature_template SET faction = 14, flags_extra = 128, ScriptName = 'npc_stormling_pre_effect' WHERE entry = 47177;
UPDATE creature_template SET faction = 14, minlevel = 87, maxlevel = 88, DamageModifier = 3, InhabitType = 4 WHERE entry = 47175; -- Stormling
UPDATE creature_template SET faction = 14, flags_extra = 128, InhabitType = 4, ScriptName = 'npc_lightning_cloud' WHERE entry = 48190;
UPDATE creature_template SET faction = 14, flags_extra = 128, InhabitType = 4 WHERE entry = 48196; -- Lightning Cloud Extra Visuals
UPDATE `creature_model_info` SET `BoundingRadius`=0.7, `CombatReach`=40, `Gender` =0 WHERE `DisplayID`=35248; -- Al'Akir

DELETE FROM spell_script_names WHERE spell_id IN (89592, 88427, 89588, 93297, 93298, 93299);
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(88427, 'spell_electrocute'),
(89592, 'spell_lightning_cloud_visual'),
(89588, 'spell_lightning_cloud_damage'),
(93297, 'spell_lightning_cloud_damage'),
(93298, 'spell_lightning_cloud_damage'),
(93299, 'spell_lightning_cloud_damage');

DELETE FROM creature_template_aura WHERE entry IN (47806, 48190, 47175, 47177);
INSERT INTO creature_template_aura (entry, aura) VALUES
(47806, 88866), -- Relentless Storm
(48190, 89564), -- Lightning Cloud
(47175, 87906), -- Stormling visual
(47175, 87905), -- Stormling damage
(47177, 87913); -- Stormling pre-effect

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`IN (87904, 101458, 101459, 101460, 88779, 87652);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition` ,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,87904,0,0,31,0,3,46753,0,0,0,'','Al''Akir Feedback'), -- Feedback
(13,1,101458,0,0,31,0,3,46753,0,0,0,'','Al''Akir Feedback'), -- Feedback
(13,1,101459,0,0,31,0,3,46753,0,0,0,'','Al''Akir Feedback'), -- Feedback
(13,1,101460,0,0,31,0,3,46753,0,0,0,'','Al''Akir Feedback'), -- Feedback
(13,1,87652,0,0,31,0,3,48855,0,0,0,'','Al''Akir - Squall Line'),
(13,1,87652,0,1,31,0,3,48854,0,0,0,'','Al''Akir - Squall Line');

DELETE FROM creature_text WHERE entry IN (46753);
INSERT INTO creature_text (entry, groupid, id, text, type, language, probability, emote, duration, sound, comment) VALUES
(46753, 0, 0, 'The Conclave of Wind has dissipated. Your honorable conduct and determination have earned you the right to face me in battle, mortals. I await your assault on my platform! Come!', 14, 0, 100, 0, 0, 0, 'Al''Akir - SAY_INTRO'),
(46753, 1, 0, 'Your challenge is accepted, mortals! Know that you face Al''Akir, Elemental Lord of Air! You have no hope of defeating me!', 14, 0, 100, 0, 0, 0, 'Al''Akir - SAY_AGGRO'),
(46753, 2, 0, 'Like swatting insects...', 14, 0, 100, 0, 0, 0, 'Al''Akir - SAY_SLAY'),
(46753, 2, 1, 'This little one shall vex me no longer.', 14, 0, 100, 0, 0, 0, 'Al''Akir - SAY_SLAY'),
(46753, 3, 0, 'Storms! I summon you to my side!', 14, 0, 100, 0, 0, 0, 'Al''Akir - SAY_SQUALL_LINE'),
(46753, 4, 0, 'Winds! Obey my command!', 14, 0, 100, 0, 0, 0, 'Al''Akir - SAY_WIND_BURST'),
(46753, 5, 0, 'Enough! I will no longer be contained!', 14, 0, 100, 0, 0, 0, 'Al''Akir - SAY_PHASE_3'),
(46753, 6, 0, 'After every storm, comes the calm...', 14, 0, 100, 0, 0, 0, 'Al''Akir - SAY_DEATH');

-- LOOT

-- Conclave of Wind
DELETE FROM creature_loot_template WHERE entry IN (45870, 45871, 45872, 50103, 50098, 50095, 50113, 50108, 50105, 50123, 50118, 50115);
INSERT INTO creature_loot_template (entry, item, Chance, groupid, mincount, maxcount) VALUES
-- Normal 10
(45870, 71716, 0, 1, 1, 1), -- 0	Soothsayer's Runes
(45870, 63494, 0, 1, 1, 1), -- 0	Planetary Band
(45870, 63489, 0, 1, 1, 1), -- 0	Permafrost Signet
(45870, 63488, 0, 1, 1, 1), -- 0	Mistral Circle
(45870, 63498, 0, 1, 1, 1), -- 1	Soul Breath Belt
(45870, 63497, 0, 1, 1, 1), -- 2	Gale Rouser Belt

(45871, 63493, 0, 1, 1, 1), -- 2	Wind Stalker Belt
(45871, 63496, 0, 1, 1, 1), -- 3	Lightning Well Belt
(45871, 63492, 0, 1, 1, 1), -- 3	Star Chaser Belt
(45871, 63495, 0, 1, 1, 1), -- 4	Tempest Keeper Belt
(45871, 63491, 0, 1, 1, 1), -- 4	Thunder Wall Belt
(45871, 63490, 0, 1, 1, 1), -- 4	Sky Strider Belt

-- Normal 25

(50103, 71716, 0, 1, 1, 1), -- 0	Soothsayer's Runes
(50103, 63494, 0, 1, 1, 1), -- 0	Planetary Band
(50103, 63489, 0, 1, 1, 1), -- 0	Permafrost Signet
(50103, 63488, 0, 1, 1, 1), -- 0	Mistral Circle

(50098, 63498, 0, 1, 1, 1), -- 1	Soul Breath Belt
(50098, 63497, 0, 1, 1, 1), -- 2	Gale Rouser Belt
(50098, 63493, 0, 2, 1, 1), -- 2	Wind Stalker Belt
(50098, 63496, 0, 2, 1, 1), -- 3	Lightning Well Belt

(50095, 63492, 0, 1, 1, 1), -- 3	Star Chaser Belt
(50095, 63495, 0, 1, 1, 1), -- 4	Tempest Keeper Belt
(50095, 63491, 0, 1, 1, 1), -- 4	Thunder Wall Belt
(50095, 63490, 0, 1, 1, 1), -- 4	Sky Strider Belt

-- Heroic 10

(50113, 71716, 0, 1, 1, 1), -- 0	Soothsayer's Runes
(50113, 65373, 0, 1, 1, 1), -- 0	Planetary Band
(50113, 65367, 0, 1, 1, 1), -- 0	Permafrost Signet
(50113, 65372, 0, 1, 1, 1), -- 0	Mistral Circle
(50113, 65376, 0, 1, 1, 1), -- 1	Soul Breath Belt
(50113, 65374, 0, 1, 1, 1), -- 2	Gale Rouser Belt

(50105, 65371, 0, 1, 1, 1), -- 2	Wind Stalker Belt
(50105, 65377, 0, 1, 1, 1), -- 3	Lightning Well Belt
(50105, 65368, 0, 1, 1, 1), -- 3	Star Chaser Belt
(50105, 65375, 0, 1, 1, 1), -- 4	Tempest Keeper Belt
(50105, 65370, 0, 1, 1, 1), -- 4	Thunder Wall Belt
(50105, 65369, 0, 1, 1, 1), -- 4	Sky Strider Belt

-- Heroic 25

(50123, 71716, 0, 2, 1, 1), -- 0	Soothsayer's Runes
(50123, 65373, 0, 2, 1, 1), -- 0	Planetary Band
(50123, 65367, 0, 1, 1, 1), -- 0	Permafrost Signet
(50123, 65372, 0, 1, 1, 1), -- 0	Mistral Circle

(50118, 65376, 0, 1, 1, 1), -- 1	Soul Breath Belt
(50118, 65374, 0, 1, 1, 1), -- 2	Gale Rouser Belt
(50118, 65371, 0, 1, 1, 1), -- 2	Wind Stalker Belt
(50118, 65377, 0, 1, 1, 1), -- 3	Lightning Well Belt

(50115, 65368, 0, 1, 1, 1), -- 3	Star Chaser Belt
(50115, 65375, 0, 1, 1, 1), -- 4	Tempest Keeper Belt
(50115, 65370, 0, 1, 1, 1), -- 4	Thunder Wall Belt
(50115, 65369, 0, 2, 1, 1); -- 4	Sky Strider Belt

-- AL'Akir

DELETE FROM gameobject_loot_template WHERE entry IN (207891, 207892, 207893, 207894);
INSERT INTO gameobject_loot_template (entry, item, Chance, groupid, mincount, maxcount) VALUES
-- Normal 10

(207891, 63041, 1, 0, 1, 1), -- 5	Reins of the Drake of the South Wind

(207891, 64316, 0, 1, 1, 1), -- 0	Mantle of the Forlorn Protector
(207891, 64315, 0, 1, 1, 1), -- 0	Mantle of the Forlorn Conqueror
(207891, 64314, 0, 1, 1, 1), -- 0	Mantle of the Forlorn Vanquisher
(207891, 63682, 0, 1, 1, 1), -- 0	Helm of the Forlorn Vanquisher
(207891, 63683, 0, 1, 1, 1), -- 0	Helm of the Forlorn Conqueror
(207891, 63684, 0, 1, 1, 1), -- 0	Helm of the Forlorn Protector

(207891, 68127, 0, 1, 1, 1), -- 7	Stormwake, the Tempest's Reach
(207891, 68129, 0, 1, 1, 1), -- 7	Stormwake, the Tempest's Reach
(207891, 68128, 0, 1, 1, 1), -- 7	Stormwake, the Tempest's Reach

(207891, 63499, 0, 1, 1, 1), -- 0	Cloudburst Ring
(207891, 69830, 0, 1, 1, 1), -- 0	Planetary Amulet
(207891, 69827, 0, 1, 1, 1), -- 0	Mistral Pendant
(207891, 69828, 0, 1, 1, 1), -- 0	Permafrost Choker
(207891, 69829, 0, 1, 1, 1), -- 0	Cloudburst Necklace

(207891, 63507, 0, 2, 1, 1), -- 1	Soul Breath Leggings
(207891, 69834, 0, 2, 1, 1), -- 1	Cloudburst Cloak
(207891, 69833, 0, 2, 1, 1), -- 1	Permafrost Cape
(207891, 69831, 0, 2, 1, 1), -- 1	Mistral Drape
(207891, 69835, 0, 2, 1, 1), -- 1	Planetary Drape
(207891, 63506, 0, 2, 1, 1), -- 2	Gale Rouser Leggings
(207891, 63503, 0, 2, 1, 1), -- 2	Wind Stalker Leggings
(207891, 63505, 0, 2, 1, 1), -- 3	Lightning Well Legguards
(207891, 63502, 0, 2, 1, 1), -- 3	Star Chaser Legguards
(207891, 63504, 0, 2, 1, 1), -- 4	Tempest Keeper Leggings
(207891, 63500, 0, 2, 1, 1), -- 4	Sky Strider Greaves
(207891, 63501, 0, 2, 1, 1), -- 4	Thunder Wall Greaves

-- Normal 25

(207892, 63041, 1, 0, 1, 1), -- 5	Reins of the Drake of the South Wind

(207892, 64316, 0, 1, 1, 1), -- 0	Mantle of the Forlorn Protector
(207892, 64315, 0, 1, 1, 1), -- 0	Mantle of the Forlorn Conqueror
(207892, 64314, 0, 1, 1, 1), -- 0	Mantle of the Forlorn Vanquisher
(207892, 63682, 0, 1, 1, 1), -- 0	Helm of the Forlorn Vanquisher
(207892, 63683, 0, 1, 1, 1), -- 0	Helm of the Forlorn Conqueror
(207892, 63684, 0, 1, 1, 1), -- 0	Helm of the Forlorn Protector

(207892, 68127, 0, 1, 1, 1), -- 7	Stormwake, the Tempest's Reach
(207892, 68129, 0, 1, 1, 1), -- 7	Stormwake, the Tempest's Reach
(207892, 68128, 0, 1, 1, 1), -- 7	Stormwake, the Tempest's Reach

(207892, 63499, 0, 2, 1, 1), -- 0	Cloudburst Ring
(207892, 69830, 0, 2, 1, 1), -- 0	Planetary Amulet
(207892, 69827, 0, 2, 1, 1), -- 0	Mistral Pendant
(207892, 69828, 0, 2, 1, 1), -- 0	Permafrost Choker
(207892, 69829, 0, 2, 1, 1), -- 0	Cloudburst Necklace

(207892, 63507, 0, 3, 1, 1), -- 1	Soul Breath Leggings
(207892, 69834, 0, 3, 1, 1), -- 1	Cloudburst Cloak
(207892, 69833, 0, 3, 1, 1), -- 1	Permafrost Cape
(207892, 69831, 0, 3, 1, 1), -- 1	Mistral Drape
(207892, 69835, 0, 3, 1, 1), -- 1	Planetary Drape
(207892, 63506, 0, 3, 1, 1), -- 2	Gale Rouser Leggings
(207892, 63503, 0, 4, 1, 1), -- 2	Wind Stalker Leggings
(207892, 63505, 0, 4, 1, 1), -- 3	Lightning Well Legguards
(207892, 63502, 0, 4, 1, 1), -- 3	Star Chaser Legguards
(207892, 63504, 0, 4, 1, 1), -- 4	Tempest Keeper Leggings
(207892, 63500, 0, 4, 1, 1), -- 4	Sky Strider Greaves
(207892, 63501, 0, 4, 1, 1), -- 4	Thunder Wall Greaves

-- Heroic

(207893, 65002, 0, 2, 1, 1), -- 0	Crown of the Forlorn Vanquisher
(207893, 65001, 0, 2, 1, 1), -- 0	Crown of the Forlorn Conqueror
(207893, 65000, 0, 2, 1, 1), -- 0	Crown of the Forlorn Protector
(207893, 65087, 0, 1, 1, 1), -- 0	Shoulders of the Forlorn Protector
(207893, 65088, 0, 1, 1, 1), -- 0	Shoulders of the Forlorn Conqueror
(207893, 65089, 0, 1, 1, 1), -- 0	Shoulders of the Forlorn Vanquisher

(207893, 66998, 0, 4, 1, 1), -- 0	Essence of the Forlorn
(207893, 63041, 0, 4, 1, 1), -- 5	Reins of the Drake of the South Wind
(207893, 69880, 0, 4, 1, 1), -- 0	Mistral Pendant
(207893, 65382, 0, 4, 1, 1), -- 0	Cloudburst Ring
(207893, 69882, 0, 4, 1, 1), -- 0	Planetary Amulet
(207893, 69885, 0, 4, 1, 1), -- 0	Cloudburst Necklace
(207893, 69883, 0, 4, 1, 1), -- 0	Permafrost Choker
(207893, 65383, 0, 4, 1, 1), -- 1	Soul Breath Leggings
(207893, 69881, 0, 4, 1, 1), -- 1	Planetary Drape
(207893, 69879, 0, 4, 1, 1), -- 1	Cloudburst Cloak
(207893, 69884, 0, 4, 1, 1), -- 1	Mistral Drape
(207893, 69878, 0, 3, 1, 1), -- 1	Permafrost Cape
(207893, 65384, 0, 3, 1, 1), -- 2	Gale Rouser Leggings
(207893, 65381, 0, 3, 1, 1), -- 2	Wind Stalker Leggings
(207893, 65386, 0, 3, 1, 1), -- 3	Lightning Well Legguards
(207893, 65378, 0, 3, 1, 1), -- 3	Star Chaser Legguards
(207893, 65385, 0, 3, 1, 1), -- 4	Tempest Keeper Leggings
(207893, 65379, 0, 3, 1, 1), -- 4	Sky Strider Greaves
(207893, 65380, 0, 3, 1, 1), -- 4	Thunder Wall Greaves
(207893, 68132, 0, 3, 1, 1), -- 7	Stormwake, the Tempest's Reach
(207893, 68130, 0, 3, 1, 1), -- 7	Stormwake, the Tempest's Reach
(207893, 68131, 0, 3, 1, 1), -- 7	Stormwake, the Tempest's Reach

-- Heroic 25

(207894, 65002, 0, 2, 1, 1), -- 0	Crown of the Forlorn Vanquisher
(207894, 65001, 0, 2, 1, 1), -- 0	Crown of the Forlorn Conqueror
(207894, 65000, 0, 2, 1, 1), -- 0	Crown of the Forlorn Protector
(207894, 65087, 0, 1, 1, 1), -- 0	Shoulders of the Forlorn Protector
(207894, 65088, 0, 1, 1, 1), -- 0	Shoulders of the Forlorn Conqueror
(207894, 65089, 0, 1, 1, 1), -- 0	Shoulders of the Forlorn Vanquisher

(207894, 66998, 0, 3, 1, 1), -- 0	Essence of the Forlorn
(207894, 63041, 0, 3, 1, 1), -- 5	Reins of the Drake of the South Wind
(207894, 69880, 0, 3, 1, 1), -- 0	Mistral Pendant
(207894, 65382, 0, 3, 1, 1), -- 0	Cloudburst Ring
(207894, 69882, 0, 3, 1, 1), -- 0	Planetary Amulet
(207894, 69885, 0, 3, 1, 1), -- 0	Cloudburst Necklace
(207894, 69883, 0, 3, 1, 1), -- 0	Permafrost Choker
(207894, 65383, 0, 4, 1, 1), -- 1	Soul Breath Leggings
(207894, 69881, 0, 4, 1, 1), -- 1	Planetary Drape
(207894, 69879, 0, 4, 1, 1), -- 1	Cloudburst Cloak
(207894, 69884, 0, 4, 1, 1), -- 1	Mistral Drape
(207894, 69878, 0, 4, 1, 1), -- 1	Permafrost Cape
(207894, 65384, 0, 4, 1, 1), -- 2	Gale Rouser Leggings
(207894, 65381, 0, 4, 1, 1), -- 2	Wind Stalker Leggings
(207894, 65386, 0, 5, 1, 1), -- 3	Lightning Well Legguards
(207894, 65378, 0, 5, 1, 1), -- 3	Star Chaser Legguards
(207894, 65385, 0, 5, 1, 1), -- 4	Tempest Keeper Leggings
(207894, 65379, 0, 5, 1, 1), -- 4	Sky Strider Greaves
(207894, 65380, 0, 5, 1, 1), -- 4	Thunder Wall Greaves
(207894, 68132, 0, 5, 1, 1), -- 7	Stormwake, the Tempest's Reach
(207894, 68130, 0, 5, 1, 1), -- 7	Stormwake, the Tempest's Reach
(207894, 68131, 0, 5, 1, 1); -- 7	Stormwake, the Tempest's Reach

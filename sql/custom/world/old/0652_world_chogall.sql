DELETE FROM creature WHERE id = 43324;
INSERT INTO creature (guid, id, map, spawnMask, phaseMask, modelid, equipment_id, position_x, position_y, position_z, orientation, spawntimesecs, spawndist, currentwaypoint, curhealth, curmana, MovementType, npcflag, unit_flags, dynamicflags, AreaID) VALUES
(407840, 43324, 671, 15, 1, 0, 1, -1162.320, -861.495, 841.590, 1.606, 604800, 0, 0, 1, 0, 0, 0, 0, 0, 0);

UPDATE creature_template SET InhabitType = 4 WHERE entry IN (43592, 43999, 43603, 43393, 43406);

-- SELECT * FROM spell_Cast WHERE entry IN (43324,43406,43592,43393,43603) AND spellId NOT IN (93103,73879)
DELETE FROM creature_template_aura WHERE entry IN (43324,50131,50132,50133,43393,43603,43406,43592,43585,43707,50168,50169,50170,43622,50184,50185,50186,44045,50187,50188,50189,43888, 50265, 50194, 50195, 50196, 50197, 50198, 50199);
INSERT INTO creature_template_aura (entry, aura) VALUES
(43324, 88648), -- Cho'gall - Sit Throne
(50131, 88648), -- Cho'gall - Sit Throne
(50132, 88648), -- Cho'gall - Sit Throne
(50133, 88648), -- Cho'gall - Sit Throne
(43324, 73878), -- Cho'gall - Boss Hittin Ya
(50131, 73878), -- Cho'gall - Boss Hittin Ya
(50132, 73878), -- Cho'gall - Boss Hittin Ya
(50133, 73878), -- Cho'gall - Boss Hittin Ya
(43393, 81172), -- Fire Portal - Flame's Orders Stalker Visual
(43603, 81559), -- Shadow Portal - Shadow's Orders Stalker Visual
(43406, 81215), -- Fire Elemental - Elemental Grow
(50194, 81215), -- Fire Elemental - Elemental Grow
-- (50195, 81215), -- Fire Elemental - Elemental Grow
-- (50196, 81215), -- Fire Elemental - Elemental Grow
(43592, 81215), -- Shadow Lord - Elemental Grow
(50197, 81215), -- Shadow Lord - Elemental Grow
-- (50198, 81215), -- Shadow Lord - Elemental Grow
-- (50199, 81215), -- Shadow Lord - Elemental Grow
-- (43406, 93276), -- Fire Elemental - Fire Shell
-- (43592, 93311), -- Shadow Lord - Shadow Shell
(43585, 81536), -- Blaze - Blaze Periodic Trigger
(43707, 81777), -- Blood of the Old God - Corrupted Bite
(50168, 81777), -- Blood of the Old God - Corrupted Bite
(50169, 81777), -- Blood of the Old God - Corrupted Bite
(50170, 81777), -- Blood of the Old God - Corrupted Bite
(43622, 73878), -- Corrupting Adherent -  Boss Hittin Ya
(50184, 73878), -- Corrupting Adherent -  Boss Hittin Ya
(50185, 73878), -- Corrupting Adherent -  Boss Hittin Ya
(50186, 73878), -- Corrupting Adherent -  Boss Hittin Ya
-- (44045, 82451), -- Darkened Creation - Transform Eye Tentacle
-- (50187, 82451), -- Darkened Creation - Transform Eye Tentacle
-- (50188, 82451), -- Darkened Creation - Transform Eye Tentacle
-- (50189, 82451), -- Darkened Creation - Transform Eye Tentacle
(43888, 82167), -- Malformation - Corruption: Malformation
(50265, 93318); -- Spiked Tentacle Summoner

DELETE FROM spell_script_names WHERE ScriptName = "spell_chogall_corrupted_blood_eff";
DELETE FROM spell_script_names WHERE ScriptName = "spell_chogall_corruption";
DELETE FROM spell_script_names WHERE spell_id IN (93103, 82299, 93242, 93243, 93239, 93240, 91317, 93365, 93366, 93367, 81831, 93200, 93201, 93202, 93277,93278,93219,93220, 93227, 93228, 93222, 93223);
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(91317, 'spell_worshipping'),
(93365, 'spell_worshipping'),
(93366, 'spell_worshipping'),
(93367, 'spell_worshipping'),
(81701, 'spell_chogall_corrupted_blood_eff'),
(93187, 'spell_chogall_corrupted_blood_eff'),
(93188, 'spell_chogall_corrupted_blood_eff'),
(93189, 'spell_chogall_corrupted_blood_eff'),
(81689, 'spell_chogall_corruption'), -- Corrupting Crash
(93184, 'spell_chogall_corruption'), -- Corrupting Crash
(93185, 'spell_chogall_corruption'), -- Corrupting Crash
(93186, 'spell_chogall_corruption'), -- Corrupting Crash
(81713, 'spell_chogall_corruption'), -- Depravity
(93175, 'spell_chogall_corruption'), -- Depravity
(93176, 'spell_chogall_corruption'), -- Depravity
(93177, 'spell_chogall_corruption'), -- Depravity
(81761, 'spell_chogall_corruption'), -- Spilled Blood of the Old God
(93172, 'spell_chogall_corruption'), -- Spilled Blood of the Old God
(93173, 'spell_chogall_corruption'), -- Spilled Blood of the Old God
(93174, 'spell_chogall_corruption'), -- Spilled Blood of the Old God
(81775, 'spell_chogall_corruption'), -- Corrupted Bite
(93209, 'spell_chogall_corruption'), -- Corrupted Bite
(93210, 'spell_chogall_corruption'), -- Corrupted Bite
(93211, 'spell_chogall_corruption'), -- Corrupted Bite
(81831, 'spell_chogall_corruption'), -- Corruption: Sickness
(93200, 'spell_chogall_corruption'), -- Corruption: Sickness
(93201, 'spell_chogall_corruption'), -- Corruption: Sickness
(93202, 'spell_chogall_corruption'), -- Corruption: Sickness
(81943, 'spell_chogall_corruption'), -- Corruption: Accelerated
(93196, 'spell_chogall_corruption'), -- Corruption: Accelerated
(93197, 'spell_chogall_corruption'), -- Corruption: Accelerated
(93198, 'spell_chogall_corruption'), -- Corruption: Accelerated
(82363, 'spell_chogall_corruption'), -- Corruption of the Old God
(93169, 'spell_chogall_corruption'), -- Corruption of the Old God
(93170, 'spell_chogall_corruption'), -- Corruption of the Old God
(93171, 'spell_chogall_corruption'), -- Corruption of the Old God
(82919, 'spell_chogall_corruption'), -- Sprayed Corruption
(93108, 'spell_chogall_corruption'), -- Sprayed Corruption
(93109, 'spell_chogall_corruption'), -- Sprayed Corruption
(93110, 'spell_chogall_corruption'), -- Sprayed Corruption
(93103, 'spell_chogall_corrupted_blood'),
(82299, 'spell_fester_blood'),
(93242, 'spell_chogall_elemental_aura'),
(93243, 'spell_chogall_elemental_aura'),
(93239, 'spell_chogall_elemental_aura'),
(93240, 'spell_chogall_elemental_aura'),
(81831, 'spell_corruption_sickness'),
(93200, 'spell_corruption_sickness'),
(93201, 'spell_corruption_sickness'),
(93202, 'spell_corruption_sickness'),
(93227, 'spell_chogall_buff'),
(93228, 'spell_chogall_buff'),
(93222, 'spell_chogall_buff'),
(93223, 'spell_chogall_buff');

DELETE FROM spell_scripts WHERE id IN(81233,81565);

DELETE FROM npc_spellclick_spells WHERE npc_entry = 43324;
INSERT INTO npc_spellclick_spells (npc_entry, spell_id, cast_flags, user_type) VALUES
(43324, 46598, 1, 0);

DELETE FROM conditions WHERE sourceEntry IN(69680,69687,69688,69689,81233,81196,93241,93242,93243,81194,93264,93265,93266,81565,81566,93238,93239,93240,81572,93218,93219,93220,91331,93206,93207,93208,82299,82356,82433);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 81196, 0, 31, 3, 43406, 0, 0, '', 'Absorb Fire - Target Fire Lord'),
(13, 1, 93241, 0, 31, 3, 43406, 0, 0, '', 'Absorb Fire - Target Fire Lord'),
(13, 1, 93242, 0, 31, 3, 43406, 0, 0, '', 'Absorb Fire - Target Fire Lord'),
(13, 1, 93243, 0, 31, 3, 43406, 0, 0, '', 'Absorb Fire - Target Fire Lord'),
(13, 7, 81194, 0, 31, 3, 43324, 0, 0, '', 'Flaming Destruction - Target Cho''Gall'),
(13, 7, 93264, 0, 31, 3, 43324, 0, 0, '', 'Flaming Destruction - Target Cho''Gall'),
(13, 7, 93265, 0, 31, 3, 43324, 0, 0, '', 'Flaming Destruction - Target Cho''Gall'),
(13, 7, 93266, 0, 31, 3, 43324, 0, 0, '', 'Flaming Destruction - Target Cho''Gall'),
(13, 1, 81233, 0, 31, 3, 43324, 0, 0, '', 'Absorb Fire Reverse Cast - Target Cho''Gall'),
(13, 1, 81565, 0, 31, 3, 43324, 0, 0, '', 'Absorb Shadow Reverse Cast - Target Cho''Gall'),
(13, 1, 81566, 0, 31, 3, 43592, 0, 0, '', 'Absorb Shadow - Target Shadow Lord'),
(13, 1, 93238, 0, 31, 3, 43592, 0, 0, '', 'Absorb Shadow - Target Shadow Lord'),
(13, 1, 93239, 0, 31, 3, 43592, 0, 0, '', 'Absorb Shadow - Target Shadow Lord'),
(13, 1, 93240, 0, 31, 3, 43592, 0, 0, '', 'Absorb Shadow - Target Shadow Lord'),
(13, 1, 81572, 0, 31, 3, 43324, 0, 0, '', 'Empowered Shadows - Target Cho''Gall'),
(13, 1, 93218, 0, 31, 3, 43324, 0, 0, '', 'Empowered Shadows - Target Cho''Gall'),
(13, 1, 93219, 0, 31, 3, 43324, 0, 0, '', 'Empowered Shadows - Target Cho''Gall'),
(13, 1, 93220, 0, 31, 3, 43324, 0, 0, '', 'Empowered Shadows - Target Cho''Gall'),
(13, 3, 91331, 0, 31, 3, 43324, 0, 0, '', 'Twisted Devotion - Target Cho''Gall'),
(13, 3, 93206, 0, 31, 3, 43324, 0, 0, '', 'Twisted Devotion - Target Cho''Gall'),
(13, 3, 93207, 0, 31, 3, 43324, 0, 0, '', 'Twisted Devotion - Target Cho''Gall'),
(13, 3, 93208, 0, 31, 3, 43324, 0, 0, '', 'Twisted Devotion - Target Cho''Gall'),
(13, 3, 82299, 0, 31, 3, 43622, 0, 0, '', 'Fester Blood - Target Corrupting Adherent'),
(13, 1, 82356, 0, 31, 3, 43999, 0, 0, '', 'Blood of the Old God Visual - target Corruption');

DELETE FROM spell_linked_spell WHERE spell_trigger IN (91317, 93365, 93366, 93367, 91303, 93203, 93204, 93205);
INSERT INTO `spell_linked_spell` (`spell_trigger`,`spell_effect`,`type`,`comment`) VALUES 
(91317, 92314, 2, 'Conversion - trigger Worshipping Linked'),
(93365, 92314, 2, 'Conversion - trigger Worshipping Linked'),
(93366, 92314, 2, 'Conversion - trigger Worshipping Linked'),
(93367, 92314, 2, 'Conversion - trigger Worshipping Linked');

DELETE FROM spell_target_position WHERE id IN (81611, 82712, 81618, 82713);
INSERT INTO spell_target_position (id, target_map, target_position_x, target_position_y, target_position_z, target_orientation) VALUES
(81611, 671, -1110.06, -796.943, 835.046, 0),
(82712, 671, -1110.06, -796.943, 835.046, 0),
(81618, 671, -1216.4, -798.724, 835.046, 0),
(82713, 671, -1216.4, -798.724, 835.046, 0);

DELETE FROM spell_area WHERE spell IN (81836,81829,82125,82170,82193,93103);
INSERT INTO spell_area (spell, area) VALUES
(81836, 5334),
(81829, 5334),
(82125, 5334),
(82170, 5334),
(82193, 5334),
(93103, 5334);

DELETE FROM spell_proc_event WHERE entry IN (91317, 93365, 93366, 93367);
INSERT INTO spell_proc_event (entry, procFlags, procEx, CustomChance) VALUES
(91317, 0x22220, 0x3, 100),
(93365, 0x22220, 0x3, 100),
(93366, 0x22220, 0x3, 100),
(93367, 0x22220, 0x3, 100);

UPDATE creature_template SET ScriptName = 'boss_chogall' WHERE entry = 43324;
UPDATE creature_template SET speed_run = 2, faction_A = 16, faction_H = 16, minlevel = 88, maxlevel = 88, VehicleId = 961, mingold = 1208993, maxgold = 1402298, flags_extra = 0x1, Mana_mod = 200, lootid = entry, mechanic_immune_mask = 617299967 WHERE entry IN (43324,50131,50132,50133); -- Cho'gall
UPDATE creature_template SET mindmg = 2089, maxdmg = 3329, attackpower = 0, dmg_multiplier = 50, currencyId = 396, currencyCount = 35 WHERE entry = 43324;
UPDATE creature_template SET mindmg = 2089, maxdmg = 3329, attackpower = 0, dmg_multiplier = 60, currencyId = 396, currencyCount = 45 WHERE entry = 50131;
UPDATE creature_template SET mindmg = 2089, maxdmg = 3329, attackpower = 0, dmg_multiplier = 60, currencyId = 396, currencyCount = 35 WHERE entry = 50132;
UPDATE creature_template SET mindmg = 2089, maxdmg = 3329, attackpower = 0, dmg_multiplier = 70, currencyId = 396, currencyCount = 45 WHERE entry = 50133;
UPDATE creature_template SET ScriptName = 'npc_chogall_portal', flags_extra = 128 WHERE entry IN (43603, 43393);
UPDATE creature_template SET minlevel = 87, maxlevel = 87, faction_A = 14, faction_H = 14, ScriptName = 'npc_chogall_elemental' WHERE entry IN (43406, 43592, 50197, 50198, 50199, 50194, 50194, 50196);
UPDATE creature_template SET minlevel = 88, maxlevel = 88, faction_A = 14, faction_H = 14, flags_extra = 0x280 WHERE entry = 43585; -- Blaze
UPDATE creature_template SET ScriptName = 'npc_blood_of_the_old_god' WHERE entry = 43707;
UPDATE creature_template SET mindmg = 1225.5, maxdmg = 1544.7, attackpower = 1651, dmg_multiplier = 2, faction_A = 14, faction_H = 14, minlevel = 88, maxlevel = 88, flags_extra = 0x200 WHERE entry IN (43707,50168,50169,50170); -- Blood of the Old God
UPDATE creature_template SET difficulty_entry_1 = 50168, difficulty_entry_2 = 50169, difficulty_entry_3 = 50170 WHERE entry = 43707; -- Blood of the Old God
UPDATE creature_template SET mindmg = 1225.5, maxdmg = 1544.7, attackpower = 1651, dmg_multiplier = 15, minlevel = 88, maxlevel = 88, faction_A = 14, faction_H = 14, mechanic_immune_mask = 617299967 WHERE entry IN (43622,50184,50185,50186); -- Corrupting Adherent
UPDATE creature_template SET modelid1 = 11686, minlevel = 87, maxlevel = 87, faction_A = 14, faction_H = 14 WHERE entry IN (44045,50187,50188,50189); -- Darkened Creation
UPDATE creature_template SET difficulty_entry_1 = 50184, difficulty_entry_2 = 50185, difficulty_entry_3 = 50186, ScriptName = 'npc_corrupting_adherent' WHERE entry = 43622;
UPDATE creature_template SET difficulty_entry_1 = 50187, difficulty_entry_2 = 50188, difficulty_entry_3 = 50189, ScriptName = 'npc_darkened_creation' WHERE entry = 44045;
UPDATE creature_template SET faction_A = 14, faction_H = 14, minlevel = 88, maxlevel = 88, ScriptName = 'npc_malformation' WHERE entry = 43888;
UPDATE creature_template SET difficulty_entry_1 = 50194, difficulty_entry_2 = 50195, difficulty_entry_3 = 50196 WHERE entry = 43406; -- Fire Elemental
UPDATE creature_template SET difficulty_entry_1 = 50197, difficulty_entry_2 = 50198, difficulty_entry_3 = 50199 WHERE entry = 43592; -- Shadow Lord
UPDATE creature_template SET modelid1 = 33427, modelid2 = 33427, minlevel = 87, maxlevel = 87, faction_A = 14, faction_H = 14, RegenHealth = 0 WHERE entry IN (43406, 50194, 50195, 50196);
UPDATE creature_template SET modelid1 = 33426, modelid2 = 33426, minlevel = 87, maxlevel = 87, faction_A = 14, faction_H = 14, RegenHealth = 0 WHERE entry IN (43592, 50197, 50198, 50199);
UPDATE creature_template SET difficulty_entry_1 = 50283, ScriptName = 'npc_spiked_tentacle' WHERE entry = 50264; -- Spiked Tentacle
UPDATE creature_template SET mindmg = 2089, maxdmg = 3329, dmg_multiplier = 30, minlevel = 87, maxlevel = 87, faction_A = 14, faction_H = 14 WHERE entry IN (50264, 50283); -- Spiked Tentacle
UPDATE creature_template SET minlevel = 85, maxlevel = 85, faction_A = 14, faction_H = 14, flags_extra = 128 WHERE entry = 50265; -- Spiked Tentacle Summoner

UPDATE creature_model_info SET bounding_radius = 6, combat_reach = 6 WHERE modelId = 34576; -- Cho'Gall
UPDATE creature_model_info SET bounding_radius = 0.62, combat_reach = 2 WHERE modelId = 33432; -- Corrupting Adherent
UPDATE creature_model_info SET bounding_radius = 0.155, combat_reach = 6 WHERE modelId = 36745; -- Spiked Tentacle
UPDATE creature_template SET Health_mod = 2.5	 WHERE entry = 50195; -- 10H Fire Elemental 207485
UPDATE creature_template SET Health_mod = 9	 WHERE entry = 50196; -- 25H Fire Elemental 746946
UPDATE creature_template SET Health_mod = 3	 WHERE entry = 50198; -- 10H Shadow Lord 248982
UPDATE creature_template SET Health_mod = 9	 WHERE entry = 50199; -- 25H Shadow Lord 746946
UPDATE creature_template SET Health_mod = 2	 WHERE entry = 44045; -- 10N Darkened Creation 165988
UPDATE creature_template SET Health_mod = 2	 WHERE entry = 50187; -- 25N Darkened Creation 165988
UPDATE creature_template SET Health_mod = 2.4	 WHERE entry = 50188; -- 10H Darkened Creation 199186
UPDATE creature_template SET Health_mod = 3	 WHERE entry = 50189; -- 25H Darkened Creation 248982

DELETE FROM creature_text WHERE entry = 43324;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(43324, 0, 0, 'Enough! (To His will all flesh succumbs, from His kingdom chaos comes!) Yes... what he said.', 14, 0, 100, 0, 0, 22081, 'Cho''Gall - SAY_AGGRO'),
(43324, 1, 0, 'Give me your strength!', 14, 0, 100, 0, 0, 22078, 'Cho''Gall - SAY_CONVERSION'),
(43324, 1, 1, 'Behold the might of the Hammer!', 14, 0, 100, 0, 0, 22079, 'Cho''Gall - SAY_CONVERSION'),
(43324, 1, 2, 'Everyone succumbs in the end!', 14, 0, 100, 0, 0, 22089, 'Cho''Gall - SAY_CONVERSION'),
(43324, 2, 0, 'Behold the destiny of your fragile world!', 14, 0, 100, 0, 0, 22084, 'Cho''Gall - SAY_CORRUPTING_ADHERENT'),
(43324, 2, 1, '(Come brothers! Feast on hope!)', 14, 0, 100, 0, 0, 22086, 'Cho''Gall - SAY_CORRUPTING_ADHERENT'),
(43324, 2, 2, 'More, more!', 14, 0, 100, 0, 0, 22085, 'Cho''Gall - SAY_CORRUPTING_ADHERENT'),
(43324, 2, 3, '(More! They need more!)', 14, 0, 100, 0, 0, 22087, 'Cho''Gall - SAY_CORRUPTING_ADHERENT'),
(43324, 3, 0, 'Brother... it cannot be... (Destiny has come!) My strength... (Too proud! He speaks in blood! Listen!) My mind... (It is for His glory we serve!) What... is happening...? (Gone is the dawn. Come shades of twilight! Come madness! Come Havoc! Come infinite night!)', 14, 0, 100, 0, 0, 22093, 'Cho''Gall - SAY_CORRUPTION'),
(43324, 4, 0, '(The claws of fate grasp the unbelievers!!)', 14, 0, 100, 0, 0, 22094, 'Cho''Gall - SAY_DARKENED_CREATIONS'),
(43324, 4, 1, 'What madness have we wrought... (Not yet enough!)', 14, 0, 100, 0, 0, 22096, 'Cho''Gall - SAY_DARKENED_CREATIONS'),
(43324, 4, 2, 'I can''t take much more... (Brother, it merely begins!!)', 14, 0, 100, 0, 0, 22097, 'Cho''Gall - SAY_DARKENED_CREATIONS'),
(43324, 4, 3, '(The master SEES!! The master SEES!!!)', 14, 0, 100, 0, 0, 22095, 'Cho''Gall - SAY_DARKENED_CREATIONS'),
(43324, 4, 4, '(The master''s eye sees all that was and all to be, or not!)', 14, 0, 100, 0, 0, 22098, 'Cho''Gall - SAY_DARKENED_CREATIONS'),
(43324, 5, 0, '%s cackles maniacally.', 16, 0, 100, 0, 3000, 22083, 'Cho''Gall - SAY_SLAY'),
(43324, 5, 1, '(NOW they see the darkness! Their eyes are open!!)', 14, 0, 100, 0, 3000, 22090, 'Cho''Gall - SAY_SLAY'),
(43324, 5, 2, 'Now the master has them!', 14, 0, 100, 0, 3000, 22091, 'Cho''Gall - SAY_SLAY'),
(43324, 5, 3, '(Chaos! Madness! Like a hug for your brain!!)', 14, 0, 100, 0, 3000, 22092, 'Cho''Gall - SAY_SLAY'),
(43324, 6, 0, 'It is finished. (The fate of all!)', 14, 0, 100, 0, 0, 22101, 'Cho''Gall - SAY_EVADE'),
(43324, 7, 0, 'Brother... we are shattered... (But the master... I still hear... so angry... Master...)', 14, 0, 100, 0, 0, 22099, 'Cho''Gall - SAY_DEATH'),
(43324, 8, 0, 'Brother, we are shattered. Let her finish them. (The Master does not want them near her... Brother?  The Master seethes...)', 14, 0, 100, 0, 0, 22100, 'Cho''Gall - SAY_DEATH');

UPDATE creature_template SET Health_mod = 12.5613794066968	 WHERE entry = 43622; -- 10N Corrupting Adherent 1078922
UPDATE creature_template SET Health_mod = 46.380477809342	 WHERE entry = 50184; -- 25N Corrupting Adherent 3983712
UPDATE creature_template SET Health_mod = 24.1564988590323	 WHERE entry = 50185; -- 10H Corrupting Adherent 2074850
UPDATE creature_template SET Health_mod = 38.6503981744516	 WHERE entry = 50186; -- 25H Corrupting Adherent 3319760

UPDATE creature_template SET Health_mod = 2	 WHERE entry = 44045; -- 10N Darkened Creation 165988
UPDATE creature_template SET Health_mod = 2	 WHERE entry = 50187; -- 25N Darkened Creation 165988
UPDATE creature_template SET Health_mod = 2.4 WHERE entry = 50188; -- 10H Darkened Creation 199186
UPDATE creature_template SET Health_mod = 3	 WHERE entry = 50189; -- 25H Darkened Creation 248982
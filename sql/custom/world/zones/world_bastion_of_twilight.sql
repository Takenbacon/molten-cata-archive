UPDATE creature_template SET HealthModifier = 312	 WHERE entry = 43324; -- 10N Cho'gall 26798304
UPDATE creature_template SET HealthModifier = 944	 WHERE entry = 50131; -- 25N Cho'gall 81082048
UPDATE creature_template SET HealthModifier = 620	 WHERE entry = 50132; -- 10H Cho'gall 53253040
UPDATE creature_template SET HealthModifier = 1918	 WHERE entry = 50133; -- 25H Cho'gall 164740864

UPDATE creature_template SET HealthModifier = 80	 WHERE entry = 43686; -- 10N Ignacious 6871360
UPDATE creature_template SET HealthModifier = 255	 WHERE entry = 49615; -- 25N Ignacious 21902460
UPDATE creature_template SET HealthModifier = 149.5	 WHERE entry = 49616; -- 10H Ignacious 12840854
UPDATE creature_template SET HealthModifier = 442	 WHERE entry = 49617; -- 25H Ignacious 37964264

UPDATE creature_template SET HealthModifier = 80	 WHERE entry = 43687; -- 10N Feludius 6871360
UPDATE creature_template SET HealthModifier = 255	 WHERE entry = 49612; -- 25N Feludius 21902460
UPDATE creature_template SET HealthModifier = 149.5	 WHERE entry = 49613; -- 10H Feludius 12840854
UPDATE creature_template SET HealthModifier = 442	 WHERE entry = 49614; -- 25H Feludius 37964264

UPDATE creature_template SET HealthModifier = 55	 WHERE entry = 43688; -- 10N Arion 4724060
UPDATE creature_template SET HealthModifier = 170	 WHERE entry = 49606; -- 25N Arion 14601640
UPDATE creature_template SET HealthModifier = 97.5	 WHERE entry = 49607; -- 10H Arion 8374470
UPDATE creature_template SET HealthModifier = 286	 WHERE entry = 49608; -- 25H Arion 24565112

UPDATE creature_template SET HealthModifier = 55	 WHERE entry = 43689; -- 10N Terrastra 4724060
UPDATE creature_template SET HealthModifier = 170	 WHERE entry = 49609; -- 25N Terrastra 14601640
UPDATE creature_template SET HealthModifier = 97.5	 WHERE entry = 49610; -- 10H Terrastra 8374470
UPDATE creature_template SET HealthModifier = 286	 WHERE entry = 49611; -- 25H Terrastra 24565112

UPDATE creature_template SET HealthModifier = 302	 WHERE entry = 44600; -- 10N Halfus Wyrmbreaker 25939384
UPDATE creature_template SET HealthModifier = 1080	 WHERE entry = 46209; -- 25N Halfus Wyrmbreaker 92763360
UPDATE creature_template SET HealthModifier = 600	 WHERE entry = 46210; -- 10H Halfus Wyrmbreaker 51535200
UPDATE creature_template SET HealthModifier = 2150	 WHERE entry = 46211; -- 25H Halfus Wyrmbreaker 184667808

UPDATE creature_template SET HealthModifier = 500	 WHERE entry = 45213; -- 10H Sinestra 42946000
UPDATE creature_template SET HealthModifier = 1500	 WHERE entry = 49744; -- 25H Sinestra 128838000

UPDATE creature_template SET HealthModifier = 300	 WHERE entry = 45992; -- 10N Valiona 25767600
UPDATE creature_template SET HealthModifier = 912	 WHERE entry = 49897; -- 25N Valiona 78333504
UPDATE creature_template SET HealthModifier = 560	 WHERE entry = 49898; -- 10H Valiona 48099520
UPDATE creature_template SET HealthModifier = 1920	 WHERE entry = 49899; -- 25H Valiona 164912640

UPDATE creature_template SET HealthModifier = 300	 WHERE entry = 45993; -- 10N Theralion 25767600
UPDATE creature_template SET HealthModifier = 912	 WHERE entry = 49903; -- 25N Theralion 78333504
UPDATE creature_template SET HealthModifier = 560	 WHERE entry = 49904; -- 10H Theralion 48099520
UPDATE creature_template SET HealthModifier = 1920	 WHERE entry = 49905; -- 25H Theralion 164912640

UPDATE creature_template SET HealthModifier = 0.9	 WHERE entry = 50008; -- 10H Twilight Sentry 69741
UPDATE creature_template SET HealthModifier = 3.5	 WHERE entry = 51627; -- 25H Twilight Sentry 271215

UPDATE creature_template SET unit_class = 1 WHERE entry IN (45992, 49897, 49898, 49899, 45993, 49903, 49904, 49905);

UPDATE gameobject SET phaseMask = 1 WHERE id IN (207340, 207339, 207342,207341); -- portal visual outside BoT
UPDATE creature_template SET ManaModifier = 1000 WHERE entry IN (43686, 49615, 49616, 49617, 43687, 49612, 49613, 49614, 43688, 49606, 49607, 49608, 43689, 49609, 49610, 49611); -- Ascendant Council
UPDATE creature_template SET DamageModifier = 5 WHERE entry IN (44641, 46224, 46225, 46226);

UPDATE creature_template SET difficulty_entry_1 = 46224, difficulty_entry_2 = 46225, difficulty_entry_3 = 46226 WHERE entry = 44641; -- Orphaned Emerald Whelp
UPDATE creature_template SET difficulty_entry_1 = 46212, difficulty_entry_2 = 46213, difficulty_entry_3 = 46214 WHERE entry = 44645; -- Nether Scion
UPDATE creature_template SET difficulty_entry_1 = 46218, difficulty_entry_2 = 46219, difficulty_entry_3 = 46220 WHERE entry = 44650; -- Storm Rider
UPDATE creature_template SET difficulty_entry_1 = 46215, difficulty_entry_2 = 46216, difficulty_entry_3 = 46217 WHERE entry = 44652; -- Slate Dragon
UPDATE creature_template SET difficulty_entry_1 = 46221, difficulty_entry_2 = 46222, difficulty_entry_3 = 46223 WHERE entry = 44797; -- Time Warden

UPDATE creature_template SET difficulty_entry_1 = 46212, difficulty_entry_2 = 46213, difficulty_entry_3 = 46214, minlevel = 87, maxlevel = 87, faction = 35 WHERE entry = 44828; -- Nether Scion
UPDATE creature_template SET difficulty_entry_1 = 46218, difficulty_entry_2 = 46219, difficulty_entry_3 = 46220, minlevel = 87, maxlevel = 87, faction = 35 WHERE entry = 44826; -- Storm Rider
UPDATE creature_template SET difficulty_entry_1 = 46215, difficulty_entry_2 = 46216, difficulty_entry_3 = 46217, minlevel = 87, maxlevel = 87, faction = 35 WHERE entry = 44829; -- Slate Dragon
UPDATE creature_template SET difficulty_entry_1 = 46221, difficulty_entry_2 = 46222, difficulty_entry_3 = 46223, minlevel = 87, maxlevel = 87, faction = 35 WHERE entry = 44653; -- Time 

UPDATE creature_template SET HealthModifier = 5	 WHERE entry = 44641; -- 10N Orphaned Emerald Whelp 
UPDATE creature_template SET HealthModifier = 8.75	 WHERE entry = 46225; -- 10H Orphaned Emerald Whelp 
UPDATE creature_template SET HealthModifier = 28.125	 WHERE entry = 46226; -- 25H Orphaned Emerald Whelp 

UPDATE creature_template SET HealthModifier = 50	 WHERE entry = 44645; -- 10N Nether Scion
UPDATE creature_template SET HealthModifier = 144	 WHERE entry = 46212; -- 25N Nether Scion
UPDATE creature_template SET HealthModifier = 70	 WHERE entry = 46213; -- 10H Nether Scion
UPDATE creature_template SET HealthModifier = 200	 WHERE entry = 46214; -- 10H Nether Scion

UPDATE creature_template SET HealthModifier = 50	 WHERE entry = 44650; -- 10N Storm Rider
UPDATE creature_template SET HealthModifier = 144	 WHERE entry = 46218; -- 25N Storm Rider
UPDATE creature_template SET HealthModifier = 70	 WHERE entry = 46219; -- 10H Storm Rider
UPDATE creature_template SET HealthModifier = 200	 WHERE entry = 46220; -- 25H Storm Rider

UPDATE creature_template SET HealthModifier = 50	 WHERE entry = 44652; -- 10N Slate Dragon
UPDATE creature_template SET HealthModifier = 144	 WHERE entry = 46215; -- 25N Slate Dragon
UPDATE creature_template SET HealthModifier = 70	 WHERE entry = 46216; -- 10H Slate Dragon
UPDATE creature_template SET HealthModifier = 200	 WHERE entry = 46217; -- 25H Slate Dragon

UPDATE creature_template SET HealthModifier = 315	 WHERE entry = 44687; -- 10N Proto-Behemoth
UPDATE creature_template SET HealthModifier = 1125	 WHERE entry = 46227; -- 25N Proto-Behemoth
UPDATE creature_template SET HealthModifier = 441	 WHERE entry = 46228; -- 10H Proto-Behemoth
UPDATE creature_template SET HealthModifier = 1575	 WHERE entry = 46229; -- 25H Proto-Behemoth

UPDATE creature_template SET HealthModifier = 50	 WHERE entry = 44797; -- 10N Time Warden
UPDATE creature_template SET HealthModifier = 144	 WHERE entry = 46221; -- 25N Time Warden
UPDATE creature_template SET HealthModifier = 70	 WHERE entry = 46222; -- 10H Time Warden
UPDATE creature_template SET HealthModifier = 200	 WHERE entry = 46223; -- 25H Time Warden

DELETE FROM spell_script_names WHERE spell_id = 83447;
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(83447, 'spell_halfus_free_dragon');

UPDATE creature_template SET HoverHeight = 9, exp = 3, npcflag = 0 WHERE entry IN (44828, 44826, 44829, 44653, 44645, 46212, 46213, 46214, 44650, 46218, 46219, 46220, 44652, 46215, 46216, 46217, 44687, 46227, 46228, 46229, 44797, 46221, 46222, 46223);
DELETE FROM npc_spellclick_spells WHERE npc_entry IN (44828, 44826, 44829, 44653);
INSERT INTO npc_spellclick_spells (npc_entry, spell_id, cast_flags, user_type) VALUES
(44828, 83447, 1, 0),
(44826, 83447, 1, 0),
(44829, 83447, 1, 0),
(44653, 83447, 1, 0);

DELETE FROM conditions WHERE SourceEntry = 83487;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 0, 83487, 0, 18, 1, 44828, 0, 0, '', 'Chain - target Time Warden'),
(13, 0, 83487, 0, 18, 1, 44826, 0, 0, '', 'Chain - target Nether Scion'),
(13, 0, 83487, 0, 18, 1, 44829, 0, 0, '', 'Chain - target Storm Rider'),
(13, 0, 83487, 0, 18, 1, 44653, 0, 0, '', 'Chain - target Slate Dragon'),
(13, 0, 83487, 0, 18, 1, 44797, 0, 0, '', 'Chain - target Time Warden'),
(13, 0, 83487, 0, 18, 1, 44645, 0, 0, '', 'Chain - target Nether Scion'),
(13, 0, 83487, 0, 18, 1, 44650, 0, 0, '', 'Chain - target Storm Rider'),
(13, 0, 83487, 0, 18, 1, 44652, 0, 0, '', 'Chain - target Slate Dragon');

-- VALIONA
UPDATE creature_template SET unit_class = 8 WHERE entry IN (50008, 51627);
UPDATE creature_template SET minlevel = 85, maxlevel = 85, faction = 14 WHERE entry = 51627; -- Twilight Sentry
UPDATE creature_template SET difficulty_entry_1 = 51627 WHERE entry = 50008;
UPDATE creature_template SET faction = 16, minlevel = 88, maxlevel = 88, flags_extra = 128, InhabitType = 1, ScriptName = 'npc_unstable_twilight' WHERE entry = 46304; -- Unstable Twilight
UPDATE creature_template SET difficulty_entry_1 = 51133 WHERE entry = 49864; -- Twilight Fiend
UPDATE creature_template SET minlevel = 85, maxlevel = 85, faction = 14 WHERE entry IN (49864, 51133); -- Twilight Fiend
DELETE FROM creature_template_aura WHERE entry IN (46304, 49864, 51133);
INSERT INTO creature_template_aura (entry, aura) VALUES
(46304, 54341), -- Unstable Twilight - visual
(46304, 86302), -- Unstable Twilight - phase
(49864, 54341), -- Twilight Fiend
(51133, 54341); -- Twilight Fiend

DELETE FROM creature_template_aura WHERE entry IN (50014, 45992, 49897, 49898, 49899, 45993, 49903, 49904, 49905); -- Valiona, Theralion
INSERT INTO creature_template_aura (entry, aura) VALUES
(50014, 93010), -- Twilight Rift
(45992, 86360),
(49897, 86360),
(49898, 86360),
(49899, 86360),
(45993, 86360),
(49903, 86360),
(49904, 86360),
(49905, 86360),
(45992, 88520),
(49897, 88520),
(49898, 88520),
(49899, 88520),
(45993, 88520),
(49903, 88520),
(49904, 88520),
(49905, 88520);

DELETE FROM conditions WHERE SourceTypeOrReferenceId = 13 AND SourceEntry IN (86406, 92926, 92927, 92928);
INSERT INTO conditions (SourceTypeOrReferenceId, SourceGroup, SourceEntry, SourceId, ElseGroup, ConditionTypeOrReference, ConditionTarget, ConditionValue1, ConditionValue2, ConditionValue3, NegativeCondition, ErrorType, ErrorTextId, ScriptName, Comment) VALUES
(13, 2, 86406, 0, 0, 31, 0, 3, 46374, 0, 0, 0, 0, '', 'Dazzling Destruction - target Dazzling Destruction Stalker'),
(13, 2, 92926, 0, 0, 31, 0, 3, 46374, 0, 0, 0, 0, '', 'Dazzling Destruction - target Dazzling Destruction Stalker'),
(13, 2, 92927, 0, 0, 31, 0, 3, 46374, 0, 0, 0, 0, '', 'Dazzling Destruction - target Dazzling Destruction Stalker'),
(13, 2, 92928, 0, 0, 31, 0, 3, 46374, 0, 0, 0, 0, '', 'Dazzling Destruction - target Dazzling Destruction Stalker');

DELETE FROM spell_linked_spell WHERE spell_trigger IN (86415, 86296); -- Twilight protection buff
INSERT INTO spell_linked_spell (spell_trigger, spell_effect, type, comment) VALUES
(86415, -86301, 2, 'Twilight Protection Buff - Unstable Twilight target'), -- Unstable Twilight target
(86415, -86305, 2, 'Twilight Protection Buff - Unstable Twilight'), -- Unstable Twilight
(86415, -92882, 2, 'Twilight Protection Buff - Unstable Twilight'), -- Unstable Twilight
(86415, -92883, 2, 'Twilight Protection Buff - Unstable Twilight'), -- Unstable Twilight
(86415, -92884, 2, 'Twilight Protection Buff - Unstable Twilight'), -- Unstable Twilight
(86415, -93063, 2, 'Twilight Protection Buff - Dazzling Destruction - twilight'), -- Dazzling Destruction - twilight
(86415, -86406, 2, 'Twilight Protection Buff - Dazzling Destruction'), -- Dazzling Destruction
(86415, -92926, 2, 'Twilight Protection Buff - Dazzling Destruction'), -- Dazzling Destruction
(86415, -92927, 2, 'Twilight Protection Buff - Dazzling Destruction'), -- Dazzling Destruction
(86415, -92928, 2, 'Twilight Protection Buff - Dazzling Destruction'), -- Dazzling Destruction
(86415, -86228, 2, 'Twilight Protection Buff - Twilight Flames - instant'), -- Twilight Flames - instant
(86415, -92867, 2, 'Twilight Protection Buff - Twilight Flames - instant'), -- Twilight Flames - instant
(86415, -86199, 2, 'Twilight Protection Buff - Twilight Flames - periodic'), -- Twilight Flames - periodic
(86415, -92868, 2, 'Twilight Protection Buff - Twilight Flames - periodic'), -- Twilight Flames - periodic
(86415, -92869, 2, 'Twilight Protection Buff - Twilight Flames - periodic'), -- Twilight Flames - periodic
(86415, -92870, 2, 'Twilight Protection Buff - Twilight Flames - periodic'), -- Twilight Flames - periodic
(86296, -86202, 0, 'Collapsing Twilight Portal - Remove Twilight Shift'),
(86296, -92889, 0, 'Collapsing Twilight Portal - Remove Twilight Shift'),
(86296, -92890, 0, 'Collapsing Twilight Portal - Remove Twilight Shift'),
(86296, -92891, 0, 'Collapsing Twilight Portal - Remove Twilight Shift'),
(86296, -88436, 0, 'Collapsing Twilight Portal - Remove Twilight Shift'),
(86296, -92892, 0, 'Collapsing Twilight Portal - Remove Twilight Shift'),
(86296, -92893, 0, 'Collapsing Twilight Portal - Remove Twilight Shift'),
(86296, -92894, 0, 'Collapsing Twilight Portal - Remove Twilight Shift'),
(86296, -93064, 0, 'Collapsing Twilight Portal - Remove Twilight Shift');

DELETE FROM spell_linked_spell WHERE spell_trigger IN (88436, 92892, 92893, 92894, 86202, 92889, 92890, 92891, 93064);
INSERT INTO spell_linked_spell (spell_trigger, spell_effect, type, comment) VALUES
(88436, 86415, 1, 'Twilight Protection'), -- Twilight Shift - dazzling
(92892, 86415, 1, 'Twilight Protection'), -- Twilight Shift - dazzling
(92893, 86415, 1, 'Twilight Protection'), -- Twilight Shift - dazzling
(92894, 86415, 1, 'Twilight Protection'), -- Twilight Shift - dazzling
(86202, 86415, 1, 'Twilight Protection'), -- Twilight Shift - breath
(92889, 86415, 1, 'Twilight Protection'), -- Twilight Shift - breath
(92890, 86415, 1, 'Twilight Protection'), -- Twilight Shift - breath
(92891, 86415, 1, 'Twilight Protection'), -- Twilight Shift - breath
(93064, 86415, 1, 'Twilight Protection'), -- Twilight Shift - proc
(93064, 54341, 2, 'Twilight Shift - trigger phase shift'),
(86202, 54341, 2, 'Twilight Shift - trigger phase shift'),
(88436, 54341, 2, 'Twilight Shift - trigger phase shift'),
(92889, 54341, 2, 'Twilight Shift - trigger phase shift'),
(92890, 54341, 2, 'Twilight Shift - trigger phase shift'),
(92891, 54341, 2, 'Twilight Shift - trigger phase shift'),
(92892, 54341, 2, 'Twilight Shift - trigger phase shift'),
(92893, 54341, 2, 'Twilight Shift - trigger phase shift'),
(92894, 54341, 2, 'Twilight Shift - trigger phase shift');

DELETE FROM spell_group_stack_rules WHERE group_id = 2101;
INSERT INTO spell_group_stack_rules (group_id, stack_rule) VALUES
(2101, 1);

DELETE FROM spell_group WHERE id = 2101;
INSERT INTO spell_group (id, spell_id, comment) VALUES
(2101, 88436, 'Twilight Shift'),
(2101, 92892, 'Twilight Shift'),
(2101, 92893, 'Twilight Shift'),
(2101, 92894, 'Twilight Shift'),
(2101, 86202, 'Twilight Shift'),
(2101, 92889, 'Twilight Shift'),
(2101, 92890, 'Twilight Shift'),
(2101, 92891, 'Twilight Shift'),
(2101, 93064, 'Twilight Shift');

DELETE FROM creature WHERE guid = 407762 AND id = 46147; -- Stalker in the middle
UPDATE creature SET phaseMask = 17 WHERE id = 46147;
UPDATE creature_template SET ScriptName = "npc_valiona_center_trigger" WHERE entry = 46147;
UPDATE creature_template SET faction = 14, ManaModifier = 20, ScriptName = "npc_twilight_sentry" WHERE entry = 50008;
UPDATE creature_template SET minlevel = 88, maxlevel = 88, faction = 14, flags_extra = 128 WHERE entry = 50014; -- Twilight Rift
UPDATE creature_template SET modelid1 = 11686 WHERE entry = 46448; -- Fabulous Flames
UPDATE creature_model_info SET BoundingRadius = 0, CombatReach = 0 WHERE DisplayID = 11686;

DELETE FROM conditions WHERE SourceTypeOrReferenceId = 13 AND SourceEntry IN (86288, 93035);
DELETE FROM conditions WHERE SourceTypeOrReferenceId = 17 AND SourceEntry IN (86228, 92867);
INSERT INTO conditions (SourceTypeOrReferenceId, SourceGroup, SourceEntry, SourceId, ElseGroup, ConditionTypeOrReference, ConditionTarget, ConditionValue1, ConditionValue2, ConditionValue3, NegativeCondition, ErrorType, ErrorTextId, ScriptName, Comment) VALUES
(13, 3, 86288, 0, 0, 31, 0, 3, 46147, 0, 0, 0, 0, '', 'Summon Portal - Target Valiona stalker'),
(13, 3, 93035, 0, 0, 31, 0, 3, 46147, 0, 0, 0, 0, '', 'Summon Twilight Sentry - Target Valiona stalker');


DELETE FROM spell_script_names WHERE spell_id = 93051;
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(93051, 'spell_twilight_shift_proc');

DELETE FROM spell_proc_event WHERE entry = 93053;
INSERT INTO spell_proc_event (entry, cooldown) VALUES
(93053, 20); -- Twilight Shift proc aura

DELETE FROM spell_script_names WHERE spell_id IN (86228, 92867,86844, 92872, 92873, 92874, 86406, 92926, 92927, 92928, 93063);
DELETE FROM spell_script_names WHERE ScriptName = 'spell_valiona_normal_only';
DELETE FROM spell_script_names WHERE ScriptName = 'spell_valiona_normal_only_type_1';
DELETE FROM spell_script_names WHERE ScriptName = 'spell_valiona_normal_only_type_2';
DELETE FROM spell_script_names WHERE ScriptName = 'spell_valiona_normal_only_type_3';
DELETE FROM spell_script_names WHERE ScriptName = 'spell_valiona_twilight_only';
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(86844, 'spell_devouring_flames_valiona'),
(92872, 'spell_devouring_flames_valiona'),
(92873, 'spell_devouring_flames_valiona'),
(92874, 'spell_devouring_flames_valiona'),
(86406, 'spell_dazzling_destruction'),
(92926, 'spell_dazzling_destruction'),
(92927, 'spell_dazzling_destruction'),
(92928, 'spell_dazzling_destruction'),
(93063, 'spell_dazzling_destruction_kill'),
(86228, 'spell_valiona_twilight_only'), -- Twilight Flames
(92867, 'spell_valiona_twilight_only'), -- Twilight Flames
(86505, 'spell_valiona_normal_only_type_1'), -- Fabulous Flames
(92907, 'spell_valiona_normal_only'), -- Fabulous Flames
(92908, 'spell_valiona_normal_only_type_1'), -- Fabulous Flames
(92909, 'spell_valiona_normal_only_type_1'), -- Fabulous Flames
(86199, 'spell_valiona_normal_only_type_2'), -- Twilight Flames
(92868, 'spell_valiona_normal_only_type_2'), -- Twilight Flames
(92869, 'spell_valiona_normal_only_type_2'), -- Twilight Flames
(92870, 'spell_valiona_normal_only_type_2'), -- Twilight Flames
(86202, 'spell_valiona_normal_only_type_3'), -- Twilight Shift
(92889, 'spell_valiona_normal_only_type_3'), -- Twilight Shift
(92890, 'spell_valiona_normal_only_type_3'), -- Twilight Shift
(92891, 'spell_valiona_normal_only_type_3'), -- Twilight Shift
(88436, 'spell_valiona_normal_only_type_3'), -- Twilight Shift 2
(92892, 'spell_valiona_normal_only_type_3'), -- Twilight Shift 2
(92893, 'spell_valiona_normal_only_type_3'), -- Twilight Shift 2
(92894, 'spell_valiona_normal_only_type_3'); -- Twilight Shift 2

-- ASCENDANT COUNCIL
DELETE FROM spell_script_names WHERE spell_id IN (92067, 92075, 92076, 92537, 92538, 92539, 92068, 92466, 92467, 92468, 92548, 82746, 92506, 92507, 92508);
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(92067, 'spell_bot_ascendant_debuff'),
(92075, 'spell_bot_ascendant_debuff'),
(92076, 'spell_bot_gravity_core'),
(92537, 'spell_bot_gravity_core'),
(92538, 'spell_bot_gravity_core'),
(92539, 'spell_bot_gravity_core'),
(92068, 'spell_bot_static_overload'),
(92466, 'spell_bot_static_overload'),
(92467, 'spell_bot_static_overload'),
(92468, 'spell_bot_static_overload'),
(82746, 'spell_council_glaciate'),
(92506, 'spell_council_glaciate'),
(92507, 'spell_council_glaciate'),
(92508, 'spell_council_glaciate');

UPDATE creature_model_info SET BoundingRadius = 1.5, CombatReach = 3.5 WHERE DisplayID = 34825; -- Elementium Monstrosity
UPDATE creature_template SET ScriptName = 'npc_bot_frozen_orb', speed_run = 0.7, speed_walk = 0.7, faction = 16, minlevel = 88, maxlevel = 88, flags_extra = 128 WHERE entry = 49518;
UPDATE creature_template SET ScriptName = 'npc_terrastra_eruption_trigger' WHERE entry = 44845;
UPDATE creature_template SET flags_extra = 128 WHERE entry = 49517; -- Frozen orb stalker

DELETE FROM creature_template_aura WHERE entry = 49517;
INSERT INTO creature_template_aura (entry, aura) VALUES
(49517, 92269); -- Frozen Orb Stalker - summon aura

DELETE FROM creature_text WHERE entry = 49518;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(49518, 0, 0, '%s begins to pursue $N!', 41, 0, 100, 0, 0, 0, 'Frozen Orb emote');

UPDATE creature_template SET ScriptName = 'npc_bot_flame_strike', faction = 16, minlevel = 88, maxlevel = 88, flags_extra = 128 WHERE entry = 49432;

DELETE FROM conditions WHERE SourceEntry = 92214;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 2, 92214, 0, 31, 3, 49518, 0, 0, '', 'Flame Strike - target Frozen Orb');

DELETE FROM spell_linked_spell WHERE spell_trigger = 95855;
INSERT INTO spell_linked_spell (spell_trigger, spell_effect, `type`, `comment`) VALUES
(95855, 95823, 1, 'Call Flames - Flames visual');

DELETE FROM creature_template_aura WHERE entry = 44824;
INSERT INTO creature_template_aura (entry, aura) VALUES
(44824, 95760);
UPDATE creature_template SET ScriptName = "npc_bot_gravity_well" WHERE entry = 44824;


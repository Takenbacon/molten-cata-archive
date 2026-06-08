DELETE FROM creature WHERE map = 757;
DELETE FROM gameobject WHERE map = 757;
SET @CGUID = (SELECT MAX(`guid`) FROM `creature`) +1;
SET @OGUID = (SELECT MAX(`guid`) FROM `gameobject`) +1;

UPDATE creature_template SET exp = 3, flags_extra = flags_extra | 0x1, mechanic_immune_mask = 617299967 WHERE entry IN (52363, 54229, 57270, 55869, 51350, 47120);

UPDATE creature_template SET HealthModifier = 275.384086992968, type_flags = type_flags|4 WHERE entry = 52363; -- 10N Occu'thar 23653290
UPDATE creature_template SET HealthModifier = 826.152284263959, type_flags = type_flags|4, VehicleId = 1598 WHERE entry = 54229; -- 25N Occu'thar 70959872
UPDATE creature_template SET HealthModifier = 1.20000240981276, AIName = 'NullCreatureAI' WHERE entry = 52389; -- 10N Eye of Occu'thar 99593
-- UPDATE creature_template SET HealthModifier = 1.20000240981276	 WHERE entry = 0; -- 25N Eye of Occu'thar 99593
UPDATE creature_template SET HealthModifier = 300	 WHERE entry = 55869; -- 10N Alizabal 25767600
UPDATE creature_template SET HealthModifier = 30	 WHERE entry = 56350; -- 10N Disciple of Hate 2324700
UPDATE creature_template SET HealthModifier = 90	 WHERE entry = 57989; -- 25N Disciple of Hate 6974100

UPDATE creature_template SET mingold = 1035600, maxgold = 1958600 WHERE entry = 47120; -- Argaloth
UPDATE creature_template SET mingold = 1035600, maxgold = 1958600 WHERE entry = 51350; -- Argaloth (1)
UPDATE creature_template SET mingold = 3608771, maxgold = 3808771 WHERE entry = 52363; -- Occu'thar
UPDATE creature_template SET mingold = 4006570, maxgold = 4506570 WHERE entry = 54229; -- Occu'thar (1
UPDATE creature_template SET mingold = 3706045, maxgold = 4006045 WHERE entry = 55869; -- Alizabal
UPDATE creature_template SET mingold = 4006045, maxgold = 4506045 WHERE entry = 57270; -- Alizabal (1)

UPDATE creature_template SET difficulty_entry_1 = 54229, DamageModifier = 40 WHERE entry = 52363; -- Occu'thar
UPDATE creature_template SET  DamageModifier = 50 WHERE entry = 54229; -- Occu'thar
UPDATE creature_template SET minlevel = 88, maxlevel = 88, faction = 14, rank = 3, lootid = entry WHERE entry IN (52363, 54229); -- Occu'Thar
UPDATE creature_template SET difficulty_entry_1 = 55026, minlevel = 85, maxlevel = 85, faction = 14, AIName = 'NullCreatureAI' WHERE entry = 52428; -- Eye of Occu'thar
UPDATE creature_template SET difficulty_entry_1 = 56370, minlevel = 85, maxlevel = 85, faction = 14, AIName = 'NullCreatureAI' WHERE entry = 56369; -- Eye of Occu'thar
UPDATE creature_template SET difficulty_entry_1 = 56373, minlevel = 85, maxlevel = 85, faction = 14, AIName = 'NullCreatureAI' WHERE entry = 56372; -- Eye of Occu'thar
UPDATE creature_template SET difficulty_entry_1 = 57270, minlevel = 88, maxlevel = 88, faction = 16, exp = 3, lootid = entry WHERE entry = 55869; -- Alizabal
UPDATE creature_template SET HealthModifier = 900, minlevel = 88, maxlevel = 88, faction = 16, exp = 3, lootid = entry WHERE entry = 57270; -- Alizabal 25
UPDATE creature_template SET difficulty_entry_1 = 57989, minlevel = 85, maxlevel = 85, faction = 90 WHERE entry = 56350; -- Disciple of Hate
UPDATE creature_template SET difficulty_entry_1 = 51350, DamageModifier = 10 WHERE entry = 47120; -- Argaloth 10
UPDATE creature_template SET difficulty_entry_1 = 0, DamageModifier = 10 WHERE entry = 51350; -- Argaloth 25

DELETE FROM creature_template_currency WHERE entry IN (55869, 57270, 47120, 51350, 52363, 54229);
INSERT INTO creature_template_currency VALUES
(55869, 396, 100),
(57270, 396, 100),
(47120, 396, 35 ),
(51350, 396, 45 ),
(52363, 396, 50 ),
(54229, 396, 50 );

DELETE FROM creature_template_aura WHERE entry IN (52427, 56372);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(52427, 96733), -- Destroyed Containment Unit - Permanent Feign Death (Stun)
(56372, 96995), -- Eye of Occu'thar - Eye of Occu'thar Visual
(56372, 97004); -- Eye of Occu'thar - Eyes of Occu'thar

UPDATE `creature_model_info` SET `BoundingRadius`=1.5, `CombatReach`=3, `Gender` =2 WHERE `DisplayID`=35906; -- Destroyed Containment Unit
UPDATE `creature_model_info` SET `BoundingRadius`=0.04, `CombatReach`=0.6, `Gender` =2 WHERE `DisplayID`=37887; -- Eye of Occu'thar
UPDATE `creature_model_info` SET `BoundingRadius`=0.25, `CombatReach`=0.5, `Gender` =2 WHERE `DisplayID`=27823; -- Eyestalk
UPDATE `creature_model_info` SET `BoundingRadius`=1.4, `CombatReach`=16, `Gender` =2 WHERE `DisplayID`=37876; -- Occu'thar
UPDATE `creature_model_info` SET `BoundingRadius`=0.6, `CombatReach`=2, `Gender` =1 WHERE `DisplayID`=39390; -- Disciple of Hate
UPDATE `creature_model_info` SET `BoundingRadius`=5, `CombatReach`=15, `Gender` =0 WHERE `DisplayID`=35426; -- Argaloth
UPDATE `creature_model_info` SET `BoundingRadius`=0.75, `CombatReach`=3.75, `Gender` =1 WHERE `DisplayID`=21252; -- Alizabal

UPDATE creature_template SET faction = 14, minlevel = 87, maxlevel = 87 WHERE entry = 52427; -- Destroyed Containment Unit
UPDATE creature_template SET faction = 16, minlevel = 88, maxlevel = 88 WHERE entry = 55869; -- Alizabal
UPDATE creature_template SET faction = 90, minlevel = 85, maxlevel = 85 WHERE entry = 56350; -- Disciple of Hate

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (56350, 55869);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(56350, 1, 76175, 76175, 0), -- Disciple of Hate
(55869, 1, 76176, 76176, 0); -- Alizabal

DELETE FROM `gameobject` WHERE `guid` BETWEEN @OGUID+0 AND @OGUID+6;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(@OGUID+0, 206969, 757, 2, 1, 151.8988, 1337.152, 172.0938, 3.141593, 0, 0, 1, 0, 604800, 255, 1), -- Doodad_InstancePortal_Green_25Man01
(@OGUID+1, 206968, 757, 1, 1, 151.8988, 1337.152, 172.0938, 3.141593, 0, 0, 1, 0, 604800, 255, 1), -- Doodad_InstancePortal_Green_10Man01
(@OGUID+2, 207981, 757, 8, 1, 151.8988, 1337.152, 172.0938, 3.141593, 0, 0, 1, 0, 604800, 255, 1), -- Doodad_InstancePortal_Green_25Man02
(@OGUID+3, 207980, 757, 4, 1, 151.8988, 1337.152, 172.0938, 3.141593, 0, 0, 1, 0, 604800, 255, 1), -- Doodad_InstancePortal_Green_10Man02
(@OGUID+4, 207619, 757, 3, 1, 269.7156, 1204.399, 160.7703, 3.141593, 0, 0, 1, 0, 604800, 255, 0), -- Doodad_TolBarad_Door_02
(@OGUID+5, 208953, 757, 3, 1, 269.7156, 1471.048, 179.9434, 3.141593, 0, 0, 1, 0, 604800, 255, 0), -- Cell Door
(@OGUID+6, 209849, 757, 3, 1, 386.859, 1337.48, 170.1612, 1.570796, 0, 0, 1, 0, 604800, 255, 0); -- Doodad_TolBarad_Door_01

UPDATE gameobject_template SET faction = 114, flags = 32 WHERE entry IN (208953, 209849, 207619);

DELETE FROM `creature` WHERE `guid` BETWEEN @CGUID+0 AND @CGUID+22;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `MovementType`) VALUES
(@CGUID+0, 32780, 757, 3, 1, 197.6354, 1327.774, 175.5703, 0, 604800, 0, 0), -- Invisible Stalker (All Phases)
(@CGUID+1, 47120, 757, 3, 1, 269.707, 1135.49, 160.9933, 1.570796, 604800, 0, 0), -- Argaloth
(@CGUID+2, 52363, 757, 3, 1, 268.4774, 1553.747, 179.9695, 4.694936, 604800, 0, 0), -- Occu'thar
(@CGUID+3, 52427, 757, 3, 1, 219.4167, 1345.793, 170.275, 4.834562, 604800, 0, 0), -- Destroyed Containment Unit
(@CGUID+4, 52427, 757, 3, 1, 276.7882, 1387.814, 170.275, 3.124139, 604800, 0, 0), -- Destroyed Containment Unit
(@CGUID+5, 53488, 757, 3, 1, 171.8507, 1337.113, 170.275, 0, 604800, 0, 0), -- Summon Enabler Stalker
(@CGUID+6, 55869, 757, 3, 1, 441.2865, 1336.898, 170.2749, 3.089233, 604800, 0, 0), -- Alizabal
(@CGUID+7, 56350, 757, 3, 1, 260.1741, 1365.983, 170.1917, 3.585868, 604800, 0, 0), -- Disciple of Hate
(@CGUID+8, 56350, 757, 3, 1, 327.2205, 1337.582, 170.2749, 3.106686, 604800, 0, 0); -- Disciple of Hate

-- OCCU'THAR
UPDATE `creature_template` SET VehicleId = 1598, `ScriptName`='boss_occuthar' WHERE `entry`=52363;
UPDATE `creature_template` SET `minlevel`=87,`maxlevel`=87,`exp`=3,`faction`=14,`ScriptName`='npc_eyestalk',`flags_extra`=128 WHERE `entry`=52369;
UPDATE `creature_template` SET `minlevel`=87,`maxlevel`=87,`exp`=3,`faction`=14,`ScriptName`='npc_eye_of_occuthar' WHERE `entry`=52389;
UPDATE `creature_template` SET `flags_extra`=128 WHERE `entry`=52368;

UPDATE `creature_template` SET `unit_flags`=33554432 WHERE `entry`=52369;
UPDATE `creature_template` SET `unit_flags`=2048 WHERE `entry`=52389;

DELETE FROM creature_template_aura WHERE entry = 52389;
INSERT INTO creature_template_aura (entry, aura) VALUES
(52389, 96995);

DELETE FROM `spell_script_names` WHERE `spell_id` IN (96872,96931,96932,96942,101009);
INSERT INTO `spell_script_names`(`spell_id`, `ScriptName`) VALUES
(96872 ,'spell_occuthar_focused_fire'),
(96931 ,'spell_occuthar_eyes_of_occuthar'),
(96932 ,'spell_occuthar_eyes_of_occuthar_vehicle'),
(96942 ,'spell_occuthar_occuthars_destruction'),
(101009 ,'spell_occuthar_occuthars_destruction');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=96931;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition` ,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,96931,0,0,31,0,3,52368,0,0,0,'','');

DELETE FROM `creature` WHERE `id`=52368;

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=52363;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(52363, 46598, 1, 0);

DELETE FROM `vehicle_template_accessory` WHERE `entry`=52363;
INSERT INTO `vehicle_template_accessory` (`entry`, `accessory_entry`, `seat_id`, `minion`, `description`, `summontype`, `summontimer`) VALUES
(52363, 52368, 0, 1, 'Occu''thar - Eyestalk (Seat 1)', 8, 0),
(52363, 52368, 1, 1, 'Occu''thar - Eyestalk (Seat 2)', 8, 0),
(52363, 52368, 2, 1, 'Occu''thar - Eyestalk (Seat 3)', 8, 0),
(52363, 52368, 3, 1, 'Occu''thar - Eyestalk (Seat 4)', 8, 0),
(52363, 52368, 4, 1, 'Occu''thar - Eyestalk (Seat 5)', 8, 0),
(52363, 52368, 5, 1, 'Occu''thar - Eyestalk (Seat 6)', 8, 0),
(52363, 52368, 6, 1, 'Occu''thar - Eyestalk (Seat 7)', 8, 0);


-- ARGALOTH

DELETE FROM spell_linked_spell WHERE spell_trigger = 88972;
INSERT INTO spell_linked_spell (spell_trigger, spell_effect, type, comment) VALUES
(88972, 88973, 2, 'Fel Firestorm - trigger secondary');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (88977, 88954,95173,88942,95172,95176,88987);
INSERT INTO `spell_script_names`(`spell_id`, `ScriptName`) VALUES
(88987, 'spell_fel_firestorm_targeted'),
(95176, 'spell_fel_firestorm_targeted'),
(88977,'spell_fel_firestorm_eff'),
(88954,'spell_argaloth_consuming_darkness'),
(95173,'spell_argaloth_consuming_darkness'),
(88942,'spell_argaloth_meteor_slash'),
(95172,'spell_argaloth_meteor_slash');

UPDATE `creature_template` SET `ScriptName`='boss_pit_lord_argaloth' WHERE `entry`=47120;
UPDATE `creature_template` SET `faction`=85,`faction`=16,`flags_extra`=128 WHERE `entry`=47829;

DELETE FROM creature_template_aura WHERE entry = 47829;
INSERT INTO creature_template_aura (entry, aura) VALUES
(47829, 88999);

-- ALIZABAL

DELETE FROM spell_linked_spell WHERE spell_trigger = 105784;
INSERT INTO spell_linked_spell (spell_trigger, spell_effect, type, comment) VALUES
(105784, 104995, 0, 'Blade Dance - dmg periodic aura');

DELETE FROM `areatrigger_scripts` WHERE `entry` = 7246;
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES
(7246, 'at_alizabal_intro');

DELETE FROM spell_script_names WHERE spell_id = 104994;
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(104994, 'spell_alizabal_blade_dance_eff');

UPDATE `creature_template` SET DamageModifier = 50, `ScriptName` = 'boss_alizabal' WHERE `entry` = 55869;

DELETE FROM `creature_text` WHERE `entry` = 55869;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(55869, 1, 0, 'How I HATE this place. My captors may be long-dead, but don''t think I won''t take it all out on you miserable treasure-hunters.', 14, 0, 100, 0, 0, 25779, 'Alizabal SAY_INTRO'),
(55869, 2, 0, 'I hate adventurers.', 14, 0, 100, 0, 0, 25777, 'Alizabal SAY_AGGRO'),
(55869, 3, 0, 'My hate will consume you!', 14, 0, 100, 0, 0, 25789, 'Alizabal SAY_SEETHING_HATE'),
(55869, 3, 1, 'My hatred burns!', 14, 0, 100, 0, 0, 25788, 'Alizabal SAY_SEETHING_HATE'),
(55869, 3, 2, 'Feel my hatred!', 14, 0, 100, 0, 0, 25787, 'Alizabal SAY_SEETHING_HATE'),
(55869, 3, 3, 'My hate will consume you!', 14, 0, 100, 0, 0, 25789, 'Alizabal SAY_SEETHING_HATE'),
(55869, 4, 0, 'I hate martyrs.', 14, 0, 100, 0, 0, 25786, 'Alizabal SAY_SKEWER'),
(55869, 4, 1, 'I hate armor.', 14, 0, 100, 0, 0, 25785, 'Alizabal SAY_SKEWER'),
(55869, 5, 0, 'Alizabal skewers $N to the ground.', 41, 0, 100, 0, 0, 0, 'Alizabal EMOTE_SKEWER'),
(55869, 6, 0, 'I hate you all!', 14, 0, 100, 0, 0, 25790, 'Alizabal to Alizabal SAY_BLADE_DANCE'),
(55869, 6, 1, 'I hate standing still.', 14, 0, 100, 0, 0, 25791, 'Alizabal to Alizabal SAY_BLADE_DANCE'),
(55869, 7, 0, 'Do you hate me? Good.', 14, 0, 100, 0, 0, 25782, 'Alizabal SAY_SLAY'),
(55869, 7, 1, 'I still hate you.', 14, 0, 100, 0, 0, 25781, 'Alizabal SAY_SLAY'),
(55869, 7, 2, 'I didn''t hate that.', 14, 0, 100, 0, 0, 25784, 'Alizabal SAY_SLAY'),
(55869, 7, 3, 'I hate mercy.', 14, 0, 100, 0, 0, 25783, 'Alizabal SAY_SLAY'),
(55869, 8, 0, 'I hate... every one of you...', 14, 0, 100, 0, 0, 25778, 'Alizabal SAY_DEATH'),
(55869, 9, 0, 'I hate incompetent raiders.', 14, 0, 100, 0, 0, 25780, 'Alizabal SAY_WIPE');

DELETE FROM creature_loot_template WHERE entry IN (52363, 54229);
INSERT INTO `creature_loot_template` (`entry`, `item`, `Chance`, `lootmode`, `groupid`, `mincount`, `maxcount`) VALUES

-- 10M
-- Gloves

(52363, 71046, 0, 1, 1, 1, 1), -- Dark Phoenix Gloves
(52363, 70245, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Dreadplate Gauntlets
(52363, 70299, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Silk Handguards
(52363, 70314, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Felweave Handguards
(52363, 71097, 0, 1, 1, 1, 1), -- Obsidian Arborweave Grips
(52363, 71102, 0, 1, 1, 1, 1), -- Obsidian Arborweave Handwraps
(52363, 71107, 0, 1, 1, 1, 1), -- Obsidian Arborweave Gloves
(52363, 70260, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Chain Gauntlets
(52363, 71292, 0, 1, 1, 1, 1), -- Erupting Volcanic Gloves
(52363, 71297, 0, 1, 1, 1, 1), -- Erupting Volcanic Handwraps
(52363, 71302, 0, 1, 1, 1, 1), -- Erupting Volcanic Grips
(52363, 70949, 0, 1, 1, 1, 1), -- Immolation Handguards
(52363, 71064, 0, 1, 1, 1, 1), -- Immolation Gauntlets
(52363, 71092, 0, 1, 1, 1, 1), -- Immolation Gloves
(52363, 70304, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Mooncloth Gloves
(52363, 70309, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Satin Gloves
(52363, 71286, 0, 1, 1, 1, 1), -- Firehawk Gloves
(52363, 71271, 0, 1, 1, 1, 1), -- Handwraps of the Cleansing Flame
(52363, 71276, 0, 1, 1, 1, 1), -- Gloves of the Cleansing Flame
(52363, 70279, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Dragonhide Gloves
(52363, 70284, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Kodohide Gloves
(52363, 70289, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Wyrmhide Gloves
(52363, 70295, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Leather Gloves
(52363, 70265, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Ringmail Gauntlets
(52363, 70270, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Linked Gauntlets
(52363, 70275, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Mail Gauntlets
(52363, 71050, 0, 1, 1, 1, 1), -- Flamewaker's Gloves
(52363, 70942, 0, 1, 1, 1, 1), -- Legguards of the Molten Giant
(52363, 71071, 0, 1, 1, 1, 1), -- Legplates of the Molten Giant
(52363, 70250, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Scaled Gauntlets
(52363, 70354, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Ornamented Gloves
(52363, 70255, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Plate Gauntlets
(52363, 70953, 0, 1, 1, 1, 1), -- Elementium Deathplate Handguards
(52363, 71059, 0, 1, 1, 1, 1), -- Elementium Deathplate Gauntlets
(52363, 70943, 0, 1, 1, 1, 1), -- Handguards of the Molten Giant
(52363, 71069, 0, 1, 1, 1, 1), -- Gauntlets of the Molten Giant
(52363, 71281, 0, 1, 1, 1, 1), -- Balespider's Handwraps

-- Legs

(52363, 70281, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Dragonhide Legguards
(52363, 70286, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Kodohide Legguards
(52363, 70291, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Wyrmhide Legguards
(52363, 70952, 0, 1, 1, 1, 1), -- Elementium Deathplate Legguards
(52363, 71061, 0, 1, 1, 1, 1), -- Elementium Deathplate Greaves
(52363, 70301, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Silk Trousers
(52363, 70297, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Leather Legguards
(52363, 71099, 0, 1, 1, 1, 1), -- Obsidian Arborweave Legguards
(52363, 71104, 0, 1, 1, 1, 1), -- Obsidian Arborweave Legwraps
(52363, 71109, 0, 1, 1, 1, 1), -- Obsidian Arborweave Leggings
(52363, 71048, 0, 1, 1, 1, 1), -- Dark Phoenix Legguards
(52363, 70262, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Chain Leggings
(52363, 71052, 0, 1, 1, 1, 1), -- Flamewaker's Legguards
(52363, 71294, 0, 1, 1, 1, 1), -- Erupting Volcanic Kilt
(52363, 71299, 0, 1, 1, 1, 1), -- Erupting Volcanic Legwraps
(52363, 71304, 0, 1, 1, 1, 1), -- Erupting Volcanic Legguards
(52363, 70247, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Dreadplate Legguards
(52363, 70252, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Scaled Legguards
(52363, 70356, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Ornamented Legplates
(52363, 70257, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Plate Legguards
(52363, 70947, 0, 1, 1, 1, 1), -- Immolation Legguards
(52363, 71066, 0, 1, 1, 1, 1), -- Immolation Legplates
(52363, 71094, 0, 1, 1, 1, 1), -- Immolation Greaves
(52363, 70306, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Mooncloth Leggings
(52363, 70311, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Satin Leggings
(52363, 71288, 0, 1, 1, 1, 1), -- Firehawk Leggings
(52363, 71273, 0, 1, 1, 1, 1), -- Legwraps of the Cleansing Flame
(52363, 71278, 0, 1, 1, 1, 1), -- Leggings of the Cleansing Flame
(52363, 71283, 0, 1, 1, 1, 1), -- Balespider's Leggings
(52363, 70267, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Ringmail Leggings
(52363, 70272, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Linked Leggings
(52363, 70277, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Mail Leggings
(52363, 70316, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Felweave Trousers

-- Jewelry / Cape

(52363, 70376, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Pendant of Diffusion
(52363, 70377, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Pendant of Alacrity
(52363, 70378, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Pendant of Meditation
(52363, 70379, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Necklace of Prowess
(52363, 70380, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Necklace of Proficiency
(52363, 70381, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Choker of Proficiency
(52363, 70382, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Choker of Accuracy

(52363, 70369, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Band of Cruelty
(52363, 70370, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Band of Accuracy
(52363, 70371, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Band of Meditation
(52363, 70372, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Signet of Cruelty
(52363, 70373, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Signet of Accuracy
(52363, 70374, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Ring of Accuracy
(52363, 70375, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Ring of Cruelty

(52363, 70383, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Cloak of Alacrity
(52363, 70384, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Cloak of Prowess
(52363, 70385, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Cape of Prowess
(52363, 70386, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Cape of Cruelty
(52363, 70387, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Drape of Diffusion
(52363, 70388, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Drape of Prowess
(52363, 70389, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Drape of Meditation

-- Belt / Boots / Bracers

(52363, 70360, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Cord of Cruelty
(52363, 70362, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Cord of Accuracy
(52363, 70343, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Belt of Meditation
(52363, 70346, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Belt of Cruelty
(52363, 70347, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Waistband of Cruelty
(52363, 70349, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Waistband of Accuracy
(52363, 70336, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Links of Cruelty
(52363, 70339, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Links of Accuracy
(52363, 70328, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Waistguard of Meditation
(52363, 70331, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Waistguard of Cruelty
(52363, 70320, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Girdle of Cruelty
(52363, 70319, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Clasp of Cruelty
(52363, 70332, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Clasp of Meditation
(52363, 70326, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Girdle of Prowess
(52363, 70368, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Cord of Meditation

(52363, 70344, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Footguards of Meditation
(52363, 70358, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Footguards of Alacrity
(52363, 70348, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Boots of Cruelty
(52363, 70351, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Boots of Alacrity
(52363, 70361, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Treads of Cruelty
(52363, 70364, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Treads of Alacrity
(52363, 70335, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Sabatons of Cruelty
(52363, 70337, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Sabatons of Alacrity
(52363, 70329, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Sabatons of Meditation
(52363, 70341, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Sabatons of Alacrity
(52363, 70321, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Warboots of Cruelty
(52363, 70324, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Greaves of Alacrity
(52363, 70333, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Greaves of Meditation
(52363, 70323, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Warboots of Alacrity
(52363, 70367, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Treads of Meditation

(52363, 70365, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Cuffs of Prowess
(52363, 70363, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Cuffs of Accuracy
(52363, 70345, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Bindings of Meditation
(52363, 70359, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Bindings of Prowess
(52363, 70350, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Armwraps of Accuracy
(52363, 70352, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Armwraps of Alacrity
(52363, 70338, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Wristguards of Alacrity
(52363, 70340, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Wristguards of Accuracy
(52363, 70330, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Armbands of Meditation
(52363, 70342, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Armbands of Prowess
(52363, 70327, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Armplates of Proficiency
(52363, 70325, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Bracers of Prowess
(52363, 70334, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Bracers of Meditation
(52363, 70322, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Armplates of Alacrity
(52363, 70366, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Cuffs of Meditation

-- Trinkets

(52363, 70390, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Medallion of Cruelty
(52363, 70391, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Medallion of Meditation
(52363, 70392, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Medallion of Tenacity
(52363, 70393, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Medallion of Cruelty
(52363, 70394, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Medallion of Meditation
(52363, 70395, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Medallion of Tenacity
(52363, 70402, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Insignia of Dominance
(52363, 70403, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Insignia of Victory
(52363, 70404, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Insignia of Conquest
(52363, 70399, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Badge of Conquest
(52363, 70400, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Badge of Victory
(52363, 70401, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Badge of Dominance
(52363, 70396, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Emblem of Cruelty
(52363, 70397, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Emblem of Meditation
(52363, 70398, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Emblem of Tenacity

-- 25M

-- Gloves

(54229, 71046, 0, 1, 1, 1, 1), -- Dark Phoenix Gloves
(54229, 70245, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Dreadplate Gauntlets
(54229, 70299, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Silk Handguards
(54229, 70314, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Felweave Handguards
(54229, 71097, 0, 1, 1, 1, 1), -- Obsidian Arborweave Grips
(54229, 71102, 0, 1, 1, 1, 1), -- Obsidian Arborweave Handwraps
(54229, 71107, 0, 1, 1, 1, 1), -- Obsidian Arborweave Gloves
(54229, 70260, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Chain Gauntlets
(54229, 71292, 0, 1, 1, 1, 1), -- Erupting Volcanic Gloves
(54229, 71297, 0, 1, 1, 1, 1), -- Erupting Volcanic Handwraps
(54229, 71302, 0, 1, 1, 1, 1), -- Erupting Volcanic Grips
(54229, 70949, 0, 1, 1, 1, 1), -- Immolation Handguards
(54229, 71064, 0, 1, 1, 1, 1), -- Immolation Gauntlets
(54229, 71092, 0, 1, 1, 1, 1), -- Immolation Gloves
(54229, 70304, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Mooncloth Gloves
(54229, 70309, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Satin Gloves
(54229, 71286, 0, 1, 1, 1, 1), -- Firehawk Gloves
(54229, 71271, 0, 1, 1, 1, 1), -- Handwraps of the Cleansing Flame
(54229, 71276, 0, 1, 1, 1, 1), -- Gloves of the Cleansing Flame
(54229, 70279, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Dragonhide Gloves
(54229, 70284, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Kodohide Gloves
(54229, 70289, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Wyrmhide Gloves
(54229, 70295, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Leather Gloves
(54229, 70265, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Ringmail Gauntlets
(54229, 70270, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Linked Gauntlets
(54229, 70275, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Mail Gauntlets
(54229, 71050, 0, 1, 1, 1, 1), -- Flamewaker's Gloves
(54229, 70942, 0, 1, 1, 1, 1), -- Legguards of the Molten Giant
(54229, 71071, 0, 1, 1, 1, 1), -- Legplates of the Molten Giant
(54229, 70250, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Scaled Gauntlets
(54229, 70354, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Ornamented Gloves
(54229, 70255, 0, 1, 1, 1, 1), -- Ruthless Gladiator's Plate Gauntlets
(54229, 70953, 0, 1, 1, 1, 1), -- Elementium Deathplate Handguards
(54229, 71059, 0, 1, 1, 1, 1), -- Elementium Deathplate Gauntlets
(54229, 70943, 0, 1, 1, 1, 1), -- Handguards of the Molten Giant
(54229, 71069, 0, 1, 1, 1, 1), -- Gauntlets of the Molten Giant
(54229, 71281, 0, 1, 1, 1, 1), -- Balespider's Handwraps

-- Legs

(54229, 70281, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Dragonhide Legguards
(54229, 70286, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Kodohide Legguards
(54229, 70291, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Wyrmhide Legguards
(54229, 70952, 0, 1, 2, 1, 1), -- Elementium Deathplate Legguards
(54229, 71061, 0, 1, 2, 1, 1), -- Elementium Deathplate Greaves
(54229, 70301, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Silk Trousers
(54229, 70297, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Leather Legguards
(54229, 71099, 0, 1, 2, 1, 1), -- Obsidian Arborweave Legguards
(54229, 71104, 0, 1, 2, 1, 1), -- Obsidian Arborweave Legwraps
(54229, 71109, 0, 1, 2, 1, 1), -- Obsidian Arborweave Leggings
(54229, 71048, 0, 1, 2, 1, 1), -- Dark Phoenix Legguards
(54229, 70262, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Chain Leggings
(54229, 71052, 0, 1, 2, 1, 1), -- Flamewaker's Legguards
(54229, 71294, 0, 1, 2, 1, 1), -- Erupting Volcanic Kilt
(54229, 71299, 0, 1, 2, 1, 1), -- Erupting Volcanic Legwraps
(54229, 71304, 0, 1, 2, 1, 1), -- Erupting Volcanic Legguards
(54229, 70247, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Dreadplate Legguards
(54229, 70252, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Scaled Legguards
(54229, 70356, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Ornamented Legplates
(54229, 70257, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Plate Legguards
(54229, 70947, 0, 1, 2, 1, 1), -- Immolation Legguards
(54229, 71066, 0, 1, 2, 1, 1), -- Immolation Legplates
(54229, 71094, 0, 1, 2, 1, 1), -- Immolation Greaves
(54229, 70306, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Mooncloth Leggings
(54229, 70311, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Satin Leggings
(54229, 71288, 0, 1, 2, 1, 1), -- Firehawk Leggings
(54229, 71273, 0, 1, 2, 1, 1), -- Legwraps of the Cleansing Flame
(54229, 71278, 0, 1, 2, 1, 1), -- Leggings of the Cleansing Flame
(54229, 71283, 0, 1, 2, 1, 1), -- Balespider's Leggings
(54229, 70267, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Ringmail Leggings
(54229, 70272, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Linked Leggings
(54229, 70277, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Mail Leggings
(54229, 70316, 0, 1, 2, 1, 1), -- Ruthless Gladiator's Felweave Trousers

-- Jewelry / Cape

(54229, 70376, 0, 1, 3, 1, 1), -- Ruthless Gladiator's Pendant of Diffusion
(54229, 70377, 0, 1, 3, 1, 1), -- Ruthless Gladiator's Pendant of Alacrity
(54229, 70378, 0, 1, 3, 1, 1), -- Ruthless Gladiator's Pendant of Meditation
(54229, 70379, 0, 1, 3, 1, 1), -- Ruthless Gladiator's Necklace of Prowess
(54229, 70380, 0, 1, 3, 1, 1), -- Ruthless Gladiator's Necklace of Proficiency
(54229, 70381, 0, 1, 3, 1, 1), -- Ruthless Gladiator's Choker of Proficiency
(54229, 70382, 0, 1, 3, 1, 1), -- Ruthless Gladiator's Choker of Accuracy

(54229, 70369, 0, 1, 3, 1, 1), -- Ruthless Gladiator's Band of Cruelty
(54229, 70370, 0, 1, 3, 1, 1), -- Ruthless Gladiator's Band of Accuracy
(54229, 70371, 0, 1, 3, 1, 1), -- Ruthless Gladiator's Band of Meditation
(54229, 70372, 0, 1, 3, 1, 1), -- Ruthless Gladiator's Signet of Cruelty
(54229, 70373, 0, 1, 3, 1, 1), -- Ruthless Gladiator's Signet of Accuracy
(54229, 70374, 0, 1, 3, 1, 1), -- Ruthless Gladiator's Ring of Accuracy
(54229, 70375, 0, 1, 3, 1, 1), -- Ruthless Gladiator's Ring of Cruelty

(54229, 70383, 0, 1, 3, 1, 1), -- Ruthless Gladiator's Cloak of Alacrity
(54229, 70384, 0, 1, 3, 1, 1), -- Ruthless Gladiator's Cloak of Prowess
(54229, 70385, 0, 1, 3, 1, 1), -- Ruthless Gladiator's Cape of Prowess
(54229, 70386, 0, 1, 3, 1, 1), -- Ruthless Gladiator's Cape of Cruelty
(54229, 70387, 0, 1, 3, 1, 1), -- Ruthless Gladiator's Drape of Diffusion
(54229, 70388, 0, 1, 3, 1, 1), -- Ruthless Gladiator's Drape of Prowess
(54229, 70389, 0, 1, 3, 1, 1), -- Ruthless Gladiator's Drape of Meditation

-- Belt / Boots / Bracers

(54229, 70360, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Cord of Cruelty
(54229, 70362, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Cord of Accuracy
(54229, 70343, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Belt of Meditation
(54229, 70346, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Belt of Cruelty
(54229, 70347, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Waistband of Cruelty
(54229, 70349, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Waistband of Accuracy
(54229, 70336, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Links of Cruelty
(54229, 70339, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Links of Accuracy
(54229, 70328, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Waistguard of Meditation
(54229, 70331, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Waistguard of Cruelty
(54229, 70320, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Girdle of Cruelty
(54229, 70319, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Clasp of Cruelty
(54229, 70332, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Clasp of Meditation
(54229, 70326, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Girdle of Prowess
(54229, 70368, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Cord of Meditation

(54229, 70344, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Footguards of Meditation
(54229, 70358, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Footguards of Alacrity
(54229, 70348, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Boots of Cruelty
(54229, 70351, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Boots of Alacrity
(54229, 70361, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Treads of Cruelty
(54229, 70364, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Treads of Alacrity
(54229, 70335, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Sabatons of Cruelty
(54229, 70337, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Sabatons of Alacrity
(54229, 70329, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Sabatons of Meditation
(54229, 70341, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Sabatons of Alacrity
(54229, 70321, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Warboots of Cruelty
(54229, 70324, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Greaves of Alacrity
(54229, 70333, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Greaves of Meditation
(54229, 70323, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Warboots of Alacrity
(54229, 70367, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Treads of Meditation

(54229, 70365, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Cuffs of Prowess
(54229, 70363, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Cuffs of Accuracy
(54229, 70345, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Bindings of Meditation
(54229, 70359, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Bindings of Prowess
(54229, 70350, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Armwraps of Accuracy
(54229, 70352, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Armwraps of Alacrity
(54229, 70338, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Wristguards of Alacrity
(54229, 70340, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Wristguards of Accuracy
(54229, 70330, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Armbands of Meditation
(54229, 70342, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Armbands of Prowess
(54229, 70327, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Armplates of Proficiency
(54229, 70325, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Bracers of Prowess
(54229, 70334, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Bracers of Meditation
(54229, 70322, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Armplates of Alacrity
(54229, 70366, 0, 1, 4, 1, 1), -- Ruthless Gladiator's Cuffs of Meditation

-- Trinkets

(54229, 70390, 0, 1, 5, 1, 1), -- Ruthless Gladiator's Medallion of Cruelty
(54229, 70391, 0, 1, 5, 1, 1), -- Ruthless Gladiator's Medallion of Meditation
(54229, 70392, 0, 1, 5, 1, 1), -- Ruthless Gladiator's Medallion of Tenacity
(54229, 70393, 0, 1, 5, 1, 1), -- Ruthless Gladiator's Medallion of Cruelty
(54229, 70394, 0, 1, 5, 1, 1), -- Ruthless Gladiator's Medallion of Meditation
(54229, 70395, 0, 1, 5, 1, 1), -- Ruthless Gladiator's Medallion of Tenacity
(54229, 70402, 0, 1, 5, 1, 1), -- Ruthless Gladiator's Insignia of Dominance
(54229, 70403, 0, 1, 5, 1, 1), -- Ruthless Gladiator's Insignia of Victory
(54229, 70404, 0, 1, 5, 1, 1), -- Ruthless Gladiator's Insignia of Conquest
(54229, 70399, 0, 1, 5, 1, 1), -- Ruthless Gladiator's Badge of Conquest
(54229, 70400, 0, 1, 5, 1, 1), -- Ruthless Gladiator's Badge of Victory
(54229, 70401, 0, 1, 5, 1, 1), -- Ruthless Gladiator's Badge of Dominance
(54229, 70396, 0, 1, 5, 1, 1), -- Ruthless Gladiator's Emblem of Cruelty
(54229, 70397, 0, 1, 5, 1, 1), -- Ruthless Gladiator's Emblem of Meditation
(54229, 70398, 0, 1, 5, 1, 1); -- Ruthless Gladiator's Emblem of Tenacity


DELETE FROM creature_loot_template WHERE entry IN (55869, 57270);
INSERT INTO `creature_loot_template` (`entry`, `item`, `Chance`, `lootmode`, `groupid`, `mincount`, `maxcount`) VALUES
-- 10 MAN
-- Gloves

(55869, 76348, 0, 1, 1, 1, 1), -- Gloves of Dying Light
(55869, 76357, 0, 1, 1, 1, 1), -- Handwraps of Dying Light
(55869, 73619, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Dreadplate Gauntlets
(55869, 76975, 0, 1, 1, 1, 1), -- Necrotic Boneplate Gauntlets
(55869, 77009, 0, 1, 1, 1, 1), -- Necrotic Boneplate Handguards
(55869, 76766, 0, 1, 1, 1, 1), -- Gloves of Radiant Glory
(55869, 76875, 0, 1, 1, 1, 1), -- Gauntlets of Radiant Glory
(55869, 77004, 0, 1, 1, 1, 1), -- Handguards of Radiant Glory
(55869, 73599, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Wyrmhide Gloves
(55869, 73607, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Kodohide Gloves
(55869, 73615, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Dragonhide Gloves
(55869, 77024, 0, 1, 1, 1, 1), -- Blackfang Battleweave Gloves
(55869, 73505, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Mail Gauntlets
(55869, 73511, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Linked Gauntlets
(55869, 73516, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Ringmail Gauntlets
(55869, 76757, 0, 1, 1, 1, 1), -- Spiritwalker's Handwraps
(55869, 77038, 0, 1, 1, 1, 1), -- Spiritwalker's Gloves
(55869, 77041, 0, 1, 1, 1, 1), -- Spiritwalker's Grips
(55869, 76985, 0, 1, 1, 1, 1), -- Colossal Dragonplate Gauntlets
(55869, 76989, 0, 1, 1, 1, 1), -- Colossal Dragonplate Handguards
(55869, 76343, 0, 1, 1, 1, 1), -- Gloves of the Faceless Shroud
(55869, 73526, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Leather Gloves
(55869, 76749, 0, 1, 1, 1, 1), -- Deep Earth Handwraps
(55869, 77014, 0, 1, 1, 1, 1), -- Deep Earth Grips
(55869, 77018, 0, 1, 1, 1, 1), -- Deep Earth Gloves
(55869, 73583, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Chain Gauntlets
(55869, 77029, 0, 1, 1, 1, 1), -- Wyrmstalker's Gloves
(55869, 73559, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Ornamented Gloves
(55869, 73570, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Scaled Gauntlets
(55869, 73481, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Plate Gauntlets
(55869, 73576, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Silk Handguards
(55869, 73544, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Satin Gloves
(55869, 73549, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Mooncloth Gloves
(55869, 73487, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Felweave Handguards
(55869, 76212, 0, 1, 1, 1, 1), -- Time Lord's Gloves

-- Legs

(55869, 76751, 0, 1, 2, 1, 1), -- Deep Earth Legwraps
(55869, 77016, 0, 1, 2, 1, 1), -- Deep Earth Legguards
(55869, 77020, 0, 1, 2, 1, 1), -- Deep Earth Leggings
(55869, 73574, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Silk Trousers
(55869, 73542, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Satin Leggings
(55869, 73547, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Mooncloth Leggings
(55869, 73597, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Wyrmhide Legguards
(55869, 73605, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Kodohide Legguards
(55869, 73613, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Dragonhide Legguards
(55869, 73524, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Leather Legguards
(55869, 77026, 0, 1, 2, 1, 1), -- Blackfang Battleweave Legguards
(55869, 73581, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Chain Leggings
(55869, 73503, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Mail Leggings
(55869, 73509, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Linked Leggings
(55869, 73514, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Ringmail Leggings
(55869, 77031, 0, 1, 2, 1, 1), -- Wyrmstalker's Legguards
(55869, 76759, 0, 1, 2, 1, 1), -- Spiritwalker's Legwraps
(55869, 77036, 0, 1, 2, 1, 1), -- Spiritwalker's Kilt
(55869, 77043, 0, 1, 2, 1, 1), -- Spiritwalker's Legguards
(55869, 73617, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Dreadplate Legguards
(55869, 73557, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Ornamented Legplates
(55869, 73568, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Scaled Legguards
(55869, 73479, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Plate Legguards
(55869, 76977, 0, 1, 2, 1, 1), -- Necrotic Boneplate Greaves
(55869, 77011, 0, 1, 2, 1, 1), -- Necrotic Boneplate Legguards
(55869, 76768, 0, 1, 2, 1, 1), -- Greaves of Radiant Glory
(55869, 76877, 0, 1, 2, 1, 1), -- Legplates of Radiant Glory
(55869, 77006, 0, 1, 2, 1, 1), -- Legguards of Radiant Glory
(55869, 76986, 0, 1, 2, 1, 1), -- Colossal Dragonplate Legplates
(55869, 76991, 0, 1, 2, 1, 1), -- Colossal Dragonplate Legguards
(55869, 73485, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Felweave Trousers
(55869, 76214, 0, 1, 2, 1, 1), -- Time Lord's Leggings
(55869, 76346, 0, 1, 2, 1, 1), -- Leggings of Dying Light
(55869, 76359, 0, 1, 2, 1, 1), -- Legwraps of Dying Light
(55869, 76341, 0, 1, 2, 1, 1), -- Leggings of the Faceless Shroud

-- Belt / Boots / Bracers

(55869, 73602, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Belt of Cruelty
(55869, 73610, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Belt of Meditation
(55869, 73532, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Waistband of Accuracy
(55869, 73533, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Waistband of Cruelty
(55869, 73589, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Links of Accuracy
(55869, 73590, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Links of Cruelty
(55869, 73507, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Waistguard of Cruelty
(55869, 73522, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Waistguard of Meditation
(55869, 73555, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Girdle of Cruelty
(55869, 73565, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Clasp of Meditation
(55869, 73566, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Clasp of Cruelty
(55869, 73554, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Girdle of Prowess
(55869, 73639, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Cord of Cruelty
(55869, 73637, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Cord of Meditation
(55869, 73638, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Cord of Accuracy

(55869, 73530, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Boots of Alacrity
(55869, 73531, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Boots of Cruelty
(55869, 73636, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Treads of Cruelty
(55869, 73634, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Treads of Meditation
(55869, 73601, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Footguards of Alacrity
(55869, 73609, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Footguards of Meditation
(55869, 73587, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Sabatons of Alacrity
(55869, 73588, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Sabatons of Cruelty
(55869, 73520, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Sabatons of Meditation
(55869, 73521, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Sabatons of Alacrity
(55869, 73553, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Warboots of Cruelty
(55869, 73563, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Greaves of Meditation
(55869, 73564, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Greaves of Alacrity
(55869, 73552, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Warboots of Alacrity
(55869, 73635, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Treads of Alacrity

(55869, 73528, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Armwraps of Accuracy
(55869, 73529, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Armwraps of Alacrity
(55869, 73585, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Wristguards of Accuracy
(55869, 73586, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Wristguards of Alacrity
(55869, 73518, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Armbands of Meditation
(55869, 73519, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Armbands of Prowess
(55869, 73551, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Armplates of Proficiency
(55869, 73561, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Bracers of Meditation
(55869, 73562, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Bracers of Prowess
(55869, 73550, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Armplates of Alacrity
(55869, 73632, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Cuffs of Prowess
(55869, 73631, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Cuffs of Meditation
(55869, 73633, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Cuffs of Accuracy
(55869, 73600, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Bindings of Prowess
(55869, 73608, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Bindings of Meditation

-- Neck / Finger / Back

(55869, 73492, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Choker of Prowess
(55869, 73493, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Choker of Proficiency
(55869, 73625, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Pendant of Meditation
(55869, 73626, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Pendant of Diffusion
(55869, 73627, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Pendant of Alacrity
(55869, 73644, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Necklace of Prowess
(55869, 73645, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Necklace of Proficiency

(55869, 73488, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Signet of Accuracy
(55869, 73489, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Signet of Cruelty
(55869, 73621, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Band of Meditation
(55869, 73622, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Band of Accuracy
(55869, 73623, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Band of Cruelty
(55869, 73640, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Ring of Accuracy
(55869, 73641, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Ring of Cruelty

(55869, 73494, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Cloak of Prowess
(55869, 73495, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Cloak of Alacrity
(55869, 73628, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Drape of Meditation
(55869, 73629, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Drape of Diffusion
(55869, 73630, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Drape of Prowess
(55869, 73646, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Cape of Prowess
(55869, 73647, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Cape of Cruelty

-- Trinkets

(55869, 73535, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Medallion of Meditation
(55869, 73536, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Medallion of Tenacity
(55869, 73539, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Medallion of Cruelty
(55869, 73534, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Medallion of Meditation
(55869, 73537, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Medallion of Tenacity
(55869, 73538, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Medallion of Cruelty
(55869, 73491, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Insignia of Victory
(55869, 73497, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Insignia of Dominance
(55869, 73643, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Insignia of Conquest
(55869, 73496, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Badge of Victory
(55869, 73498, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Badge of Dominance
(55869, 73648, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Badge of Conquest
(55869, 73591, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Emblem of Meditation
(55869, 73592, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Emblem of Tenacity
(55869, 73593, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Emblem of Cruelty

-- 25 MAN
-- Gloves

(57270, 76348, 0, 1, 1, 1, 1), -- Gloves of Dying Light
(57270, 76357, 0, 1, 1, 1, 1), -- Handwraps of Dying Light
(57270, 73619, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Dreadplate Gauntlets
(57270, 76975, 0, 1, 1, 1, 1), -- Necrotic Boneplate Gauntlets
(57270, 77009, 0, 1, 1, 1, 1), -- Necrotic Boneplate Handguards
(57270, 76766, 0, 1, 1, 1, 1), -- Gloves of Radiant Glory
(57270, 76875, 0, 1, 1, 1, 1), -- Gauntlets of Radiant Glory
(57270, 77004, 0, 1, 1, 1, 1), -- Handguards of Radiant Glory
(57270, 73599, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Wyrmhide Gloves
(57270, 73607, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Kodohide Gloves
(57270, 73615, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Dragonhide Gloves
(57270, 77024, 0, 1, 1, 1, 1), -- Blackfang Battleweave Gloves
(57270, 73505, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Mail Gauntlets
(57270, 73511, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Linked Gauntlets
(57270, 73516, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Ringmail Gauntlets
(57270, 76757, 0, 1, 1, 1, 1), -- Spiritwalker's Handwraps
(57270, 77038, 0, 1, 1, 1, 1), -- Spiritwalker's Gloves
(57270, 77041, 0, 1, 1, 1, 1), -- Spiritwalker's Grips
(57270, 76985, 0, 1, 1, 1, 1), -- Colossal Dragonplate Gauntlets
(57270, 76989, 0, 1, 1, 1, 1), -- Colossal Dragonplate Handguards
(57270, 76343, 0, 1, 1, 1, 1), -- Gloves of the Faceless Shroud
(57270, 73526, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Leather Gloves
(57270, 76749, 0, 1, 1, 1, 1), -- Deep Earth Handwraps
(57270, 77014, 0, 1, 1, 1, 1), -- Deep Earth Grips
(57270, 77018, 0, 1, 1, 1, 1), -- Deep Earth Gloves
(57270, 73583, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Chain Gauntlets
(57270, 77029, 0, 1, 1, 1, 1), -- Wyrmstalker's Gloves
(57270, 73559, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Ornamented Gloves
(57270, 73570, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Scaled Gauntlets
(57270, 73481, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Plate Gauntlets
(57270, 73576, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Silk Handguards
(57270, 73544, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Satin Gloves
(57270, 73549, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Mooncloth Gloves
(57270, 73487, 0, 1, 1, 1, 1), -- Cataclysmic Gladiator's Felweave Handguards
(57270, 76212, 0, 1, 1, 1, 1), -- Time Lord's Gloves

-- Legs

(57270, 76751, 0, 1, 2, 1, 1), -- Deep Earth Legwraps
(57270, 77016, 0, 1, 2, 1, 1), -- Deep Earth Legguards
(57270, 77020, 0, 1, 2, 1, 1), -- Deep Earth Leggings
(57270, 73574, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Silk Trousers
(57270, 73542, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Satin Leggings
(57270, 73547, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Mooncloth Leggings
(57270, 73597, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Wyrmhide Legguards
(57270, 73605, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Kodohide Legguards
(57270, 73613, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Dragonhide Legguards
(57270, 73524, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Leather Legguards
(57270, 77026, 0, 1, 2, 1, 1), -- Blackfang Battleweave Legguards
(57270, 73581, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Chain Leggings
(57270, 73503, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Mail Leggings
(57270, 73509, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Linked Leggings
(57270, 73514, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Ringmail Leggings
(57270, 77031, 0, 1, 2, 1, 1), -- Wyrmstalker's Legguards
(57270, 76759, 0, 1, 2, 1, 1), -- Spiritwalker's Legwraps
(57270, 77036, 0, 1, 2, 1, 1), -- Spiritwalker's Kilt
(57270, 77043, 0, 1, 2, 1, 1), -- Spiritwalker's Legguards
(57270, 73617, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Dreadplate Legguards
(57270, 73557, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Ornamented Legplates
(57270, 73568, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Scaled Legguards
(57270, 73479, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Plate Legguards
(57270, 76977, 0, 1, 2, 1, 1), -- Necrotic Boneplate Greaves
(57270, 77011, 0, 1, 2, 1, 1), -- Necrotic Boneplate Legguards
(57270, 76768, 0, 1, 2, 1, 1), -- Greaves of Radiant Glory
(57270, 76877, 0, 1, 2, 1, 1), -- Legplates of Radiant Glory
(57270, 77006, 0, 1, 2, 1, 1), -- Legguards of Radiant Glory
(57270, 76986, 0, 1, 2, 1, 1), -- Colossal Dragonplate Legplates
(57270, 76991, 0, 1, 2, 1, 1), -- Colossal Dragonplate Legguards
(57270, 73485, 0, 1, 2, 1, 1), -- Cataclysmic Gladiator's Felweave Trousers
(57270, 76214, 0, 1, 2, 1, 1), -- Time Lord's Leggings
(57270, 76346, 0, 1, 2, 1, 1), -- Leggings of Dying Light
(57270, 76359, 0, 1, 2, 1, 1), -- Legwraps of Dying Light
(57270, 76341, 0, 1, 2, 1, 1), -- Leggings of the Faceless Shroud

-- Belt / Boots / Bracers

(57270, 73602, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Belt of Cruelty
(57270, 73610, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Belt of Meditation
(57270, 73532, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Waistband of Accuracy
(57270, 73533, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Waistband of Cruelty
(57270, 73589, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Links of Accuracy
(57270, 73590, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Links of Cruelty
(57270, 73507, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Waistguard of Cruelty
(57270, 73522, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Waistguard of Meditation
(57270, 73555, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Girdle of Cruelty
(57270, 73565, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Clasp of Meditation
(57270, 73566, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Clasp of Cruelty
(57270, 73554, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Girdle of Prowess
(57270, 73639, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Cord of Cruelty
(57270, 73637, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Cord of Meditation
(57270, 73638, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Cord of Accuracy

(57270, 73530, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Boots of Alacrity
(57270, 73531, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Boots of Cruelty
(57270, 73636, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Treads of Cruelty
(57270, 73634, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Treads of Meditation
(57270, 73601, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Footguards of Alacrity
(57270, 73609, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Footguards of Meditation
(57270, 73587, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Sabatons of Alacrity
(57270, 73588, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Sabatons of Cruelty
(57270, 73520, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Sabatons of Meditation
(57270, 73521, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Sabatons of Alacrity
(57270, 73553, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Warboots of Cruelty
(57270, 73563, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Greaves of Meditation
(57270, 73564, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Greaves of Alacrity
(57270, 73552, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Warboots of Alacrity
(57270, 73635, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Treads of Alacrity

(57270, 73528, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Armwraps of Accuracy
(57270, 73529, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Armwraps of Alacrity
(57270, 73585, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Wristguards of Accuracy
(57270, 73586, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Wristguards of Alacrity
(57270, 73518, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Armbands of Meditation
(57270, 73519, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Armbands of Prowess
(57270, 73551, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Armplates of Proficiency
(57270, 73561, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Bracers of Meditation
(57270, 73562, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Bracers of Prowess
(57270, 73550, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Armplates of Alacrity
(57270, 73632, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Cuffs of Prowess
(57270, 73631, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Cuffs of Meditation
(57270, 73633, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Cuffs of Accuracy
(57270, 73600, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Bindings of Prowess
(57270, 73608, 0, 1, 3, 1, 1), -- Cataclysmic Gladiator's Bindings of Meditation

-- Neck / Finger / Back

(57270, 73492, 0, 1, 4, 1, 1), -- Cataclysmic Gladiator's Choker of Prowess
(57270, 73493, 0, 1, 4, 1, 1), -- Cataclysmic Gladiator's Choker of Proficiency
(57270, 73625, 0, 1, 4, 1, 1), -- Cataclysmic Gladiator's Pendant of Meditation
(57270, 73626, 0, 1, 4, 1, 1), -- Cataclysmic Gladiator's Pendant of Diffusion
(57270, 73627, 0, 1, 4, 1, 1), -- Cataclysmic Gladiator's Pendant of Alacrity
(57270, 73644, 0, 1, 4, 1, 1), -- Cataclysmic Gladiator's Necklace of Prowess
(57270, 73645, 0, 1, 4, 1, 1), -- Cataclysmic Gladiator's Necklace of Proficiency

(57270, 73488, 0, 1, 4, 1, 1), -- Cataclysmic Gladiator's Signet of Accuracy
(57270, 73489, 0, 1, 4, 1, 1), -- Cataclysmic Gladiator's Signet of Cruelty
(57270, 73621, 0, 1, 4, 1, 1), -- Cataclysmic Gladiator's Band of Meditation
(57270, 73622, 0, 1, 4, 1, 1), -- Cataclysmic Gladiator's Band of Accuracy
(57270, 73623, 0, 1, 4, 1, 1), -- Cataclysmic Gladiator's Band of Cruelty
(57270, 73640, 0, 1, 4, 1, 1), -- Cataclysmic Gladiator's Ring of Accuracy
(57270, 73641, 0, 1, 4, 1, 1), -- Cataclysmic Gladiator's Ring of Cruelty

(57270, 73494, 0, 1, 4, 1, 1), -- Cataclysmic Gladiator's Cloak of Prowess
(57270, 73495, 0, 1, 4, 1, 1), -- Cataclysmic Gladiator's Cloak of Alacrity
(57270, 73628, 0, 1, 4, 1, 1), -- Cataclysmic Gladiator's Drape of Meditation
(57270, 73629, 0, 1, 4, 1, 1), -- Cataclysmic Gladiator's Drape of Diffusion
(57270, 73630, 0, 1, 4, 1, 1), -- Cataclysmic Gladiator's Drape of Prowess
(57270, 73646, 0, 1, 4, 1, 1), -- Cataclysmic Gladiator's Cape of Prowess
(57270, 73647, 0, 1, 4, 1, 1), -- Cataclysmic Gladiator's Cape of Cruelty

-- Trinkets

(57270, 73535, 0, 1, 5, 1, 1), -- Cataclysmic Gladiator's Medallion of Meditation
(57270, 73536, 0, 1, 5, 1, 1), -- Cataclysmic Gladiator's Medallion of Tenacity
(57270, 73539, 0, 1, 5, 1, 1), -- Cataclysmic Gladiator's Medallion of Cruelty
(57270, 73534, 0, 1, 5, 1, 1), -- Cataclysmic Gladiator's Medallion of Meditation
(57270, 73537, 0, 1, 5, 1, 1), -- Cataclysmic Gladiator's Medallion of Tenacity
(57270, 73538, 0, 1, 5, 1, 1), -- Cataclysmic Gladiator's Medallion of Cruelty
(57270, 73491, 0, 1, 5, 1, 1), -- Cataclysmic Gladiator's Insignia of Victory
(57270, 73497, 0, 1, 5, 1, 1), -- Cataclysmic Gladiator's Insignia of Dominance
(57270, 73643, 0, 1, 5, 1, 1), -- Cataclysmic Gladiator's Insignia of Conquest
(57270, 73496, 0, 1, 5, 1, 1), -- Cataclysmic Gladiator's Badge of Victory
(57270, 73498, 0, 1, 5, 1, 1), -- Cataclysmic Gladiator's Badge of Dominance
(57270, 73648, 0, 1, 5, 1, 1), -- Cataclysmic Gladiator's Badge of Conquest
(57270, 73591, 0, 1, 5, 1, 1), -- Cataclysmic Gladiator's Emblem of Meditation
(57270, 73592, 0, 1, 5, 1, 1), -- Cataclysmic Gladiator's Emblem of Tenacity
(57270, 73593, 0, 1, 5, 1, 1); -- Cataclysmic Gladiator's Emblem of Cruelty

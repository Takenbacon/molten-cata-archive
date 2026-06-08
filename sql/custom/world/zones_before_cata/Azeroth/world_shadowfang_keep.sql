-- Shadowfang Whitescalp
UPDATE `creature_template` SET `DamageModifier`=6 WHERE `entry`=3851;

-- Bleak Worg
UPDATE `creature_template` SET `DamageModifier`=8 WHERE `entry`=3861;

-- Rethilgore
UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=3914;

-- Slavering Worg
UPDATE `creature_template` SET `DamageModifier`=6 WHERE `entry`=3862;

-- Shadowfang Moonwalker
UPDATE `creature_template` SET `DamageModifier`=6 WHERE `entry`=3853;

-- Haunted Servitor
UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=3875;

-- Fel Steed
UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=3864;

-- Razorclaw the Butcher
UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=3886;

-- Shadowfang Wolfguard
UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=3854;

-- Shadowfang Glutton
UPDATE `creature_template` SET `DamageModifier`=5.5 WHERE `entry`=3857;

-- Baron Silverlaine
UPDATE `creature_template` SET `DamageModifier`=6 WHERE `entry`=3887;

-- Shadowfang Darksoul
UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=3855;

-- Wailing Guardsman
UPDATE `creature_template` SET `DamageModifier`=4.5 WHERE `entry`=3877;

-- Commander Springvale
UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=4278;

-- Odo the Blindwatcher
UPDATE `creature_template` SET `DamageModifier`=4.5 WHERE `entry`=4279;

-- Vile Bat
UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=3866;

-- Blood Seeker
UPDATE `creature_template` SET `DamageModifier`=4.5 WHERE `entry`=3868;

-- Son of Arugal
UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=2529;

-- Lupine Delusion
UPDATE `creature_template` SET `DamageModifier`=3.5 WHERE `entry`=5097;

-- Fenrus the Devourer
UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=4274;

-- Arugal's Voidwalker
UPDATE `creature_template` SET `DamageModifier`=2 WHERE `entry`=4627;

-- Lupine Horror
UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=3863;

-- Deathsworn Captain

DELETE FROM creature WHERE id = 3872;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES 
(NULL, 3872, 33, 209, 209, 1, 1, 0, 1, -192.012, 2124.54, 97.3899, 4.29002, 3600, 0, 0, 1563, 0, 2, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=3872;

SET @guid	:= (SELECT `guid` FROM `creature` WHERE `id` = 3872 LIMIT 1);
SET @entry 	:= (SELECT max(entry) FROM `pool_template`) +1;

DELETE FROM `pool_template` WHERE `entry` IN (SELECT `pool_entry` FROM `pool_creature` WHERE `guid` = @guid);

DELETE FROM `pool_creature` WHERE `guid` = @guid;

INSERT INTO `pool_template`
(`entry`, `max_limit`, `description`)
VALUES
(@entry, 1, "Deathsworn Captain");

INSERT INTO `pool_creature`
(`guid`, `pool_entry`, `chance`, `description`)
VALUES
(@guid, @entry, 20, "Deathsworn Captain");

-- Tormented Officer
UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=3873;

-- Shadowfang Ragetooth
UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=3859;

-- Wolf Master Nandos
UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=3927;



-- Archmage Arugal (4275) - Shadowfang Keep

SET @arugal		:= 4275;
SET @tele1		:= 7586;
SET @tele2		:= 7587;
SET @curse		:= 7621;
SET @shock		:= 7803;
SET @bolt		:= 7588;


-- -- Arugal's Quotes:

DELETE FROM `creature_text` WHERE `entry` = @arugal;

INSERT INTO `creature_text`
(entry, groupid, id, text, type, language, probability, emote, duration, sound, BroadcastTextId, TextRange, comment)
VALUES
(@arugal, 0, 0, "Who dares interfere with the Sons of Arugal?", 14, 0, 100, 0, 0, 0, 1435, 0, "Archmage Arugal - On Fenrus the Devourer Death"),
(@arugal, 1, 0, "You, too, shall serve!", 14, 0, 100, 0, 0, 0, 6115, 0, "Archmage Arugal - On Aggro"),
(@arugal, 2, 0, "Release your rage!", 14, 0, 100, 0, 0, 0, 6535, 0, "Archmage Arugal - On Arugal's Curse"),
(@arugal, 3, 0, "Another falls!", 14, 0, 100, 0, 0, 0, 6116, 0, "Archmage Arugal - On Killing a Player");


-- -- Spell Target Positions:

DELETE FROM `spell_target_position`  WHERE `ID` IN (@tele1, @tele2);

INSERT INTO `spell_target_position`
(`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`)
VALUES
(@tele1, 0, 33, -108.4257, 2159.0834, 155.6785, 6.134),
(@tele2, 0, 33, -76.7540, 2152.4099, 155.7920, 2.4958);


-- -- SAI:

UPDATE `creature_template` SET `AIName` = "SmartAI", `DamageModifier` = 5 WHERE `entry` = @arugal;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @arugal AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@arugal, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Archmage Arugal - On Aggro - Talk"),
(@arugal, 0, 1, 0, 0, 0, 100, 0, 0, 0, 3000, 7000, 11, @bolt, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Archmage Arugal - On IC - Cast Void Bolt Every 3 to 7 Secs"),
(@arugal, 0, 2, 0, 0, 0, 100, 0, 15000, 15000, 15000, 15000, 11, @shock, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Archmage Arugal - On IC - Cast Thundershock Every 15 Secs"),
(@arugal, 0, 3, 4, 0, 0, 100, 0, 22000, 25000, 22000, 25000, 11, @curse, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Archmage Arugal - On IC - Cast Arugal's Curse' Every 22 to 25 Secs"),
(@arugal, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Archmage Arugal - On Link - Talk"),
(@arugal, 0, 5, 0, 0, 0, 100, 0, 40000, 40000, 80000, 80000, 11, @tele1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Archmage Arugal - On IC - Cast Shadow Port 1 Every 80 Secs"),
(@arugal, 0, 6, 0, 0, 0, 100, 0, 80000, 80000, 80000, 80000, 11, @tele2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Archmage Arugal - On IC - Cast Shadow Port 2 Every 80 Secs"),
(@arugal, 0, 7, 8, 5, 0, 100, 0, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Archmage Arugal - On Kill - Talk"),
(@arugal, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 109, 0, 1020, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Archmage Arugal - On Link - Add Power (Mana)");




-- Wolf Master Nandos (3927) - Shadowfang Keep

/*
	How it works:
	Only one wolf will be up at a time, every 1 minutes, Nandos will try to call a wolf, but if there's one already (phase 2), he won't, if there isn't (phase 1), he will.
*/

SET @nandos	:= 3927;
SET @spell1	:= 7487;
SET @wolf1	:= 3861;
SET @spell2	:= 7489;
SET @wolf2	:= 3863;
SET @spell3	:= 7488;
SET @wolf3	:= 3862;
SET @entry	:= @nandos *100;

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@nandos, @wolf1, @wolf2, @wolf3) AND `source_type` = 0;

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@entry +1, @entry +2, @entry +3) AND `source_type` = 9;

INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
-- -- Nandos:
(@nandos, 0, 0, 0, 7, 0, 100, 3, 0, 0, 0, 0, 34, 4, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Wolf Master Nandos - On Evade - Set Instance Data 4 to 2 (No Repeat)"),
(@nandos, 0, 1, 0, 6, 0, 100, 3, 0, 0, 0, 0, 34, 4, 3, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Wolf Master Nandos - On Just Died - Set Instance Data 4 to 3 (No Repeat)"),
(@nandos, 0, 2, 0, 4, 0, 100, 3, 0, 0, 0, 0, 34, 4, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Wolf Master Nandos - On Aggro - Set Instance Data 4 to 1 (No Repeat)"),
(@nandos, 0, 3, 0, 4, 0, 100, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Wolf Master Nandos - On Aggro - Set Instance Data 4 to 1 (No Repeat)"),
(@nandos, 0, 4, 0, 0, 0, 100, 0, 0, 0, 60000, 60000, 67, 1, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 0, 0, 0, "Wolf Master Nandos - On IC - Repeat Timed Event Every 60 Secs"),
(@nandos, 0, 5, 6, 59, 1, 100, 0, 1, 0, 0, 0, 87, @entry +1, @entry +2, @entry +3, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Wolf Master Nandos - On Timed Event Triggered (Phase 1) - Randomize Wolf Call"),
(@nandos, 0, 6, 0, 61, 0, 100, 0, 1, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Wolf Master Nandos - On Link - Set Event Phase to 2"),
(@entry +1, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, @spell1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Wolf Master Nandos - On TIMED_ACTIONLIST - Cast Call Bleak Worg"),
(@entry +2, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, @spell2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Wolf Master Nandos - On TIMED_ACTIONLIST - Cast Call Lupine Horror"),
(@entry +3, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, @spell3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Wolf Master Nandos - On TIMED_ACTIONLIST - Cast Call Slavering Worg"),
(@nandos, 0, 7, 0, 38, 0, 100, 0, 0, 1, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Wolf Master Nandos - On Data Set 0 1 - Set Phase to 1"),
(@nandos, 0, 8, 0, 35, 0, 100, 0, 0, 0, 0, 0, 45, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Wolf Master Nandos - On Summoned Despawned - Set Data (Self) to 0 1"),
-- -- Bleak Worg:
(@wolf1, 0, 0, 0, 0, 0, 100, 2, 1200, 4900, 1200, 9400, 11, 7127, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Bleak Worg - In Combat - Cast Wavering Will"),
(@wolf1, 0, 1, 0, 6, 0, 100, 0, 0, 0, 0, 0, 45, 0, 1, 0, 0, 0, 0, 19, @nandos, 100, 0, 0, 0, 0, 0, "Bleak Worg - On Death - Set Data (Nandos) to 0 1"),
-- -- Lupine Horror:
(@wolf2, 0, 0, 0, 0, 0, 100, 2, 12800, 21500, 192000, 206200, 11, 7132, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lupine Horror - In Combat - Cast Summon Lupine Delusions"),
(@wolf2, 0, 1, 0, 6, 0, 100, 0, 0, 0, 0, 0, 45, 0, 1, 0, 0, 0, 0, 19, @nandos, 100, 0, 0, 0, 0, 0, "Lupine Horror - On Death - Set Data (Nandos) to 0 1"),
-- -- Slavering Worg:
(@wolf3, 0, 0, 0, 6, 0, 100, 0, 0, 0, 0, 0, 45, 0, 1, 0, 0, 0, 0, 19, @nandos, 100, 0, 0, 0, 0, 0, "Slavering Worg - On Death - Set Data (Nandos) to 0 1");

-- Boss Immunities

UPDATE `creature_template` SET `mechanic_immune_mask` = 617299803 WHERE `entry` IN (3914, 3886, 4279, 3887, 4278, 4274, 3927, 4275);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Apothecary Trio

DELETE FROM `creature` WHERE `id` IN (36272,36296,36565);

UPDATE `creature_template` SET `faction` = 35, `AIName` = '', `ScriptName` = "npc_apothecary_frye" WHERE `entry` = 36272;
UPDATE `creature_template` SET `gossip_menu_id`=  10847, `faction` = 35, `AIName` = '', `ScriptName` = "npc_apothecary_hummel" WHERE `entry` = 36296;
UPDATE `creature_template` SET `faction`=35, `AIName` = '',`ScriptName` = "npc_apothecary_baxter" WHERE `entry` = 36565;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_crazed_apothecary" WHERE `entry` = 36568;
UPDATE `creature_template` SET `unit_flags` = 33685510 WHERE `entry` = 36530;
UPDATE `creature_template` SET `faction` = 14, `minlevel` = 80, `maxlevel` = 80 WHERE `entry` = 36710;

DELETE FROM `gossip_menu` WHERE `entry` = 10847;
INSERT INTO `gossip_menu` (`entry`, `text_id`) VALUES
(10847, 15040);

DELETE FROM `creature_text` WHERE `entry` IN (36272, 36296, 36565);
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(36272, 0, 0, "Great. We're not gutless, we're incompetent.", 12, 0, 100, 0, 0, 0, "Apothecary Frye - SAY_DEATH"),
(36565, 0, 0, "It has been the greatest honor of my life to serve with you, Hummel.", 12, 0, 100, 0, 0, 0,"Apothecary Baxter - SAY_DEATH"),
(36296, 0, 0, "..please don't think less of me.", 12, 0, 100, 0, 0, 0, "Apothecary Hummel - SAY_DEATH"),
(36296, 1, 0, "Did they bother to tell you who I am and why Iam doing this?", 12, 0, 100, 0, 0, 0, "Apothecary Hummel - SAY_INTRO_1"),
(36296, 2, 0, "...or are they just using you like they do everybody else?", 12, 0, 100, 0, 0, 0, "Apothecary Hummel - SAY_INTRO_2"),
(36296, 3, 0, "But what does it matter. It is time for this to end.", 12, 0, 100, 0, 0, 0, "Apothecary Hummel - SAY_INTRO_3"),
(36296, 4, 0, "Apothecaries! Give your life for The Crown!", 12, 0, 100, 0, 0, 0, "Apothecary Hummel - SAY_SUMMON_ADDS"),
(36296, 5, 0, "Baxter! Get in here and help! NOW!", 12, 0, 100, 0, 0, 0, "Apothecary Hummel - SAY_CALL_BAXTER"),
(36296, 6, 0, "It is time, Frye! Attack!", 12, 0, 100, 0, 0, 0, "Apothecary Hummel - SAY_CALL_FRYE");

DELETE FROM `spell_linked_spell` WHERE `spell_trigger` IN (68530,68529);
INSERT INTO `spell_linked_spell` (`spell_trigger`,`spell_effect`,`type`,`comment`) VALUES
(68530, -68529, 0, "Remove Perfume Immune when Cologne Immune is applied"),
(68529, -68530, 0, "Remove Cologne Immune when Perfume Immune is applied");

DELETE FROM `spell_script_names` WHERE `spell_id` IN (68641, 68607, 68927, 68947, 68948, 68934);
INSERT INTO `spell_script_names` VALUES
(68641, "spell_apothecary_trio_spells"),
(68607, "spell_apothecary_trio_spells"),
(68927, "spell_apothecary_trio_spells"),
(68947, "spell_apothecary_trio_spells"),
(68948, "spell_apothecary_trio_spells"),
(68934, "spell_apothecary_trio_spells");

DELETE FROM `creature_template_aura` WHERE `entry` IN (36296, 36565);
-- INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
-- (36296, 68589),
-- (36565, 68946);

DELETE FROM `game_event_gameobject` WHERE `guid` IN (SELECT `guid` FROM `gameobject` WHERE `id` BETWEEN 200331 AND 200338);
DELETE FROM `game_event_gameobject` WHERE `guid` IN (SELECT `guid` FROM `gameobject` WHERE `id` IN (201289, 202105, 201906, 200300));
DELETE FROM `gameobject` WHERE `id` BETWEEN 200331 AND 200338;
DELETE FROM `gameobject` WHERE `id` IN (201289, 202105, 201906, 200300);

SET @GUID = (SELECT max(guid) FROM `gameobject`);

INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(@GUID + 1,'200332','33','1','1','-228.634','2196.77','79.7618','6.06264','0','0','0.110052','-0.993926','300','0','1'), 
(@GUID + 2,'200332','33','1','1','-229.234','2192.63','79.7622','6.13725','0','0','0.0729044','-0.997339','300','0','1'), 
(@GUID + 3,'200332','33','1','1','-228.925','2195.46','82.4863','6.02886','0','0','0.126822','-0.991926','300','0','1'), 
(@GUID + 4,'200336','33','1','1','-195.872','2205.43','79.7639','1.19474','0','0','0.56247','0.826818','300','0','1'), 
(@GUID + 5,'200336','33','1','1','-217.118','2219.3','79.7625','2.30215','0','0','0.913203','0.407506','300','0','1'), 
(@GUID + 6,'200333','33','1','1','-193.981','2199.37','79.7493','3.65696','0','0','0.966982','-0.254843','300','0','1'), 
(@GUID + 7,'200334','33','1','1','-205.174','2177.62','81.039','3.76692','0','0','0.951517','-0.307595','300','0','1'), 
(@GUID + 8,'200335','33','1','1','-196.882','2195.72','79.765','1.72096','0','0','0.758156','0.652074','300','0','1'), 
(@GUID + 9,'200337','33','1','1','-220.423','2216.37','81.0388','2.59275','0','0','0.962583','0.270989','300','0','1'), 
(@GUID + 10,'200337','33','1','1','-213.83','2218.7','79.7631','5.03141','0','0','0.585816','-0.810444','300','0','1'), 
(@GUID + 11,'200337','33','1','1','-217.341','2220.39','80.8288','2.23539','0','0','0.899095','0.437754','300','0','1'), 
(@GUID + 12,'200337','33','1','1','-216.527','2219.35','80.7348','2.23539','0','0','0.899095','0.437754','300','0','1'), 
(@GUID + 13,'200337','33','1','1','-215.719','2218.32','80.7345','2.23539','0','0','0.899095','0.437754','300','0','1'), 
(@GUID + 14,'200337','33','1','1','-218.174','2219.65','80.7954','2.38305','0','0','0.928935','0.370244','300','0','1'), 
(@GUID + 15,'200337','33','1','1','-217.446','2218.96','80.7347','2.38305','0','0','0.928935','0.370244','300','0','1'), 
(@GUID + 16,'200337','33','1','1','-216.943','2218.31','80.7347','2.35556','0','0','0.923758','0.382976','300','0','1'), 
(@GUID + 17,'200337','33','1','1','-216.325','2217.69','80.7346','2.35556','0','0','0.923758','0.382976','300','0','1'), 
(@GUID + 18,'200337','33','1','1','-218.195','2219.56','81.9112','2.35556','0','0','0.923758','0.382976','300','0','1'), 
(@GUID + 19,'200338','33','1','1','-198.645','2203.81','79.7959','4.6882','0','0','0.715608','-0.698502','300','0','1'), 
(@GUID + 20,'200338','33','1','1','-196.699','2203.76','80.7359','0.933992','0','0','0.450206','0.892925','300','0','1'), 
(@GUID + 21,'200338','33','1','1','-195.022','2206.03','80.7362','0.933992','0','0','0.450206','0.892925','300','0','1'), 
(@GUID + 22,'200338','33','1','1','-196.073','2206.38','80.7368','1.10678','0','0','0.525574','0.850748','300','0','1'), 
(@GUID + 23,'200338','33','1','1','-195.499','2206.3','81.6454','1.26386','0','0','0.590703','0.806889','300','0','1'), 
(@GUID + 24,'200338','33','1','1','-196.832','2193.36','79.764','5.88593','0','0','0.197326','-0.980338','300','0','1'), 
(@GUID + 25,'200338','33','1','1','-197.179','2192.53','79.7641','5.90163','0','0','0.18962','-0.981858','300','0','1'), 
(@GUID + 26,'200338','33','1','1','-198.496','2193.06','79.7644','5.90163','0','0','0.18962','-0.981858','300','0','1'),
(@GUID + 27,'201289','33','1','1','-222.652','2207.23','79.7614','3.34831','0','0','0.994663','-0.103174','300','0','1'),
(@GUID + 28,'201289','33','1','1','-222.311','2211.65','79.7616','2.93597','0','0','0.99472','0.102628','300','0','1'),
(@GUID + 29,'201289','33','1','1','-220.849','2216.83','79.7609','2.90848','0','0','0.993215','0.11629','300','0','1'),
(@GUID + 30,'201289','33','1','1','-205.261','2177.29','79.7651','0.756489','0','0','0.369289','0.929314','300','0','1'),
(@GUID + 31,'202105','33','1','1','-227.017','2172.73','79.7664','3.8541','0','0','0.93721','-0.348765','300','0','1'),
(@GUID + 32,'201906','33','1','1','-199.137','2165.32','80.6689','2.04204','0','0','0','1','180','100','1'),
(@GUID + 33,'201906','33','1','1','-200.911','2162.44','79.7639','2.04204','0','0','0','1','180','100','1'),
(@GUID + 34,'201906','33','1','1','-199.852','2164.86','80.6729','3.08918','0','0','0','1','180','100','1'),
(@GUID + 35,'201906','33','1','1','-201.056','2165.41','80.6763','0.680677','0','0','0','1','180','100','1'),
(@GUID + 36,'201906','33','1','1','-200.339','2165.8','80.671','-0.645772','0','0','0','1','180','100','1'),
(@GUID + 37,'201906','33','1','1','-201.795','2162.82','79.7638','2.04204','0','0','0','1','180','100','1'),
(@GUID + 38,'201906','33','1','1','-199.467','2166.15','80.6654','0.174532','0','0','0','1','180','100','1'),
(@GUID + 39,'201906','33','1','1','-200.524','2164.54','80.6773','0.174532','0','0','0','1','180','100','1'),
(@GUID + 40,'201906','33','1','1','-201.818','2165.14','80.6793','1.37881','0','0','0','1','180','100','1'),
(@GUID + 41,'200300','33','1','1','-228.6340','2196.7700','79.7618','6.0626','0','0','0','1','180','100','1'),
(@GUID + 42,'200300','33','1','1','-228.9250','2195.4599','82.4862','6.1372','0','0','0','1','180','100','1'),
(@GUID + 43,'200300','33','1','1','-229.2339','2192.6298','79.7621','6.0288','0','0','0','1','180','100','1');

DELETE FROM `game_event_gameobject` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 43;
INSERT INTO `game_event_gameobject` VALUES
(8, @GUID + 1),
(8, @GUID + 2),
(8, @GUID + 3),
(8, @GUID + 4),
(8, @GUID + 5),
(8, @GUID + 6),
(8, @GUID + 7),
(8, @GUID + 8),
(8, @GUID + 9),
(8, @GUID + 10),
(8, @GUID + 11),
(8, @GUID + 12),
(8, @GUID + 13),
(8, @GUID + 14),
(8, @GUID + 15),
(8, @GUID + 16),
(8, @GUID + 17),
(8, @GUID + 18),
(8, @GUID + 19),
(8, @GUID + 20),
(8, @GUID + 21),
(8, @GUID + 22),
(8, @GUID + 23),
(8, @GUID + 24),
(8, @GUID + 25),
(8, @GUID + 26),
(8, @GUID + 27),
(8, @GUID + 28),
(8, @GUID + 29),
(8, @GUID + 30),
(8, @GUID + 31),
(8, @GUID + 32),
(8, @GUID + 33),
(8, @GUID + 34),
(8, @GUID + 35),
(8, @GUID + 36),
(8, @GUID + 37),
(8, @GUID + 38),
(8, @GUID + 39),
(8, @GUID + 40),
(8, @GUID + 41),
(8, @GUID + 42),
(8, @GUID + 43);
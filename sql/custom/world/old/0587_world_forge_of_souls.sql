UPDATE `creature_template` SET `AIName`='SmartAI',`exp`=2,`minlevel`=83,`maxlevel`=83,`baseattacktime`=2000,`flags_extra`=`flags_extra`|0x80 WHERE `entry`=36536; -- Well of Souls

DELETE FROM `smart_scripts` WHERE `entryorguid`=36536;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(36536,0,0,0,54,0,0,0,0,0,0,0,11,68854,0,0,0,0,0,1,0,0,0,0,0,0,0,'Well of Souls - On summon - Cast Well of Souls');

UPDATE `achievement_criteria_template` SET `ScriptName` = 'achievement_three_faced' WHERE `id`=12976;

SET @EQUIP := 10137;

UPDATE `creature_template` SET `faction_A`=1770,`faction_H`=1770,`baseattacktime`=2000,`npcflag`=3,`unit_flags`=33088,`dynamicflags`=0,`speed_run`=1,`flags_extra`=`flags_extra`|2 WHERE `entry`=37597; -- Lady Jaina Proudmoore
UPDATE `creature_template` SET `faction_A`=1770,`faction_H`=1770,`baseattacktime`=2000,`unit_flags`=33088,`equipment_id`=1221,`speed_run`=1,`flags_extra`=`flags_extra`|2 WHERE `entry`=38160; -- Lady Jaina Proudmoore
UPDATE `creature_template` SET `baseattacktime`=5000,`unit_class`=2,`speed_walk`=0.4,`speed_run`=1.1428571428571 WHERE `entry`=36967; -- Spiteful Apparition (Ambient)
UPDATE `creature_template` SET `baseattacktime`=2000,`speed_walk`=1.111112,`speed_run`=1.1428571428571 WHERE `entry`=36666; -- Spectral Warden
UPDATE `creature_template` SET `equipment_id`=637,`speed_run`=1.1428571428571,`flags_extra`=`flags_extra`|2 WHERE `entry`=37582; -- Archmage Koreln
UPDATE `creature_template` SET `faction_A`=1770,`faction_H`=1770,`baseattacktime`=2000,`unit_flags`=32832,`equipment_id`=637,`speed_run`=1.1428571428571,`flags_extra`=`flags_extra`|2 WHERE `entry`=37774; -- Archmage Elandra
UPDATE `creature_template` SET `faction_A`=534,`faction_H`=534,`baseattacktime`=2000,`unit_flags`=32832,`equipment_id`=@EQUIP,`speed_run`=1.1428571428571 WHERE `entry`=37496; -- Coliseum Champion
UPDATE `creature_template` SET `unit_flags`=`unit_flags`|32832,`speed_run`=1.1428571428571 WHERE `entry`=37779; -- Dark Ranger Loralen
UPDATE `creature_template` SET `baseattacktime`=2000,`npcflag`=`npcflag`|3,`dynamicflags`=0,`speed_run`=1.1428571428571,`flags_extra`=`flags_extra`|2 WHERE `entry`=37596; -- Lady Sylvanas Windrunner
UPDATE `creature_template` SET `baseattacktime`=2000,`speed_walk`=0.4,`speed_run`=1.1428571428571,`InhabitType`=7,`flags_extra`=`flags_extra`|128 WHERE `entry`=36508; -- Soulguard Beam Focus Target

DELETE FROM `creature_equip_template` WHERE `entry`=@EQUIP;
INSERT INTO `creature_equip_template` (`entry`,`equipentry1`,`equipentry2`,`equipentry3`) VALUES
(@EQUIP,47814,46963,0);

DELETE FROM `creature_template_addon` WHERE `entry` IN (36508,37583,37779);
INSERT INTO `creature_template_addon` (`entry`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`) VALUES
(37779,0,0,1,433, NULL), -- Dark Ranger Loralen
(37583,0,0,2,0, NULL), -- Dark Ranger Kalira
(36508,0,33554432,1,0, NULL); -- Soulguard Beam Focus Target

UPDATE `creature_model_info` SET `bounding_radius`=0.208,`combat_reach`=1.5,`gender`=1 WHERE `modelid`=30684; -- Archmage Elandra
UPDATE `creature_model_info` SET `bounding_radius`=0.347,`combat_reach`=1.5,`gender`=0 WHERE `modelid`=30638; -- Coliseum Champion
UPDATE `creature_model_info` SET `bounding_radius`=0.465,`combat_reach`=0,`gender`=1 WHERE `modelid`=30867; -- Lady Jaina Proudmoore
UPDATE `creature_model_info` SET `bounding_radius`=0.354,`combat_reach`=2.25,`gender`=1 WHERE `modelid`=30168; -- Soulguard Animator
UPDATE `creature_model_info` SET `bounding_radius`=0.465,`combat_reach`=1.5,`gender`=0 WHERE `modelid`=30270; -- Soulguard Bonecaster
UPDATE `creature_model_info` SET `bounding_radius`=0.459,`combat_reach`=2.25,`gender`=1 WHERE `modelid`=30240; -- Soulguard Adept
UPDATE `creature_model_info` SET `bounding_radius`=0.5,`combat_reach`=1,`gender`=2 WHERE `modelid`=25942; -- Spiteful Apparition (Ambient)
UPDATE `creature_model_info` SET `bounding_radius`=2.5,`combat_reach`=3.75,`gender`=0 WHERE `modelid`=30283; -- Spectral Warden
UPDATE `creature_model_info` SET `bounding_radius`=0.383,`combat_reach`=1.5,`gender`=0 WHERE `modelid`=30862; -- Ebon Blade Commander
UPDATE `creature_model_info` SET `bounding_radius`=0.372,`combat_reach`=1.2,`gender`=1 WHERE `modelid`=28213; -- Lady Sylvanas Windrunner
UPDATE `creature_model_info` SET `bounding_radius`=0.5,`combat_reach`=1,`gender`=2 WHERE `modelid`=11686; -- Soulguard Beam Focus Target

DELETE FROM `spell_script_names` WHERE `spell_id` IN (68793,69050) AND `ScriptName`='spell_bronjahm_magic_bane';
DELETE FROM `spell_script_names` WHERE `spell_id`=68861 AND `ScriptName`='spell_bronjahm_consume_soul';
DELETE FROM `spell_script_names` WHERE `spell_id`=69008 AND `ScriptName`='spell_bronjahm_soulstorm_channel';
DELETE FROM `spell_script_names` WHERE `spell_id`=68870 AND `ScriptName`='spell_bronjahm_soulstorm_visual';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(68793,'spell_bronjahm_magic_bane'),
(69050,'spell_bronjahm_magic_bane'),
(68861,'spell_bronjahm_consume_soul'),
(69008,'spell_bronjahm_soulstorm_channel'),
(68870,'spell_bronjahm_soulstorm_visual');

DELETE FROM `spell_linked_spell` WHERE `spell_trigger`=-68839;
INSERT INTO `spell_linked_spell` (`spell_trigger`,`spell_effect`,`type`,`comment`) VALUES
(-68839,68846,0, 'Bronjahm: Corrupt Soul Summon');

UPDATE `instance_template` SET `script`='instance_forge_of_souls' WHERE `map`=632;
UPDATE `creature_template` SET `Scriptname`='boss_devourer_of_souls' WHERE `entry`=36502;
UPDATE `creature_template` SET `Scriptname`='boss_bronjahm' WHERE `entry`=36497;
UPDATE `creature_template` SET `Scriptname`='npc_jaina_fos' WHERE `entry`=37597;
UPDATE `creature_template` SET `Scriptname`='npc_sylvanas_fos' WHERE `entry`=37596;

-- TEXTS
-- Bronjahm
DELETE FROM `script_texts` WHERE `entry` BETWEEN -1632006 AND -1632001;
DELETE FROM `creature_text` WHERE `entry`=36497;
INSERT INTO `creature_text`(`entry`,`groupid`,`id`,`type`,`sound`,`probability`,`comment`,`text`) VALUES
(36497,0,0,14,16595,100,"Bronjahm SAY_AGGRO","Finally...a captive audience!"),
(36497,1,0,14,16596,100,"Bronjahm SAY_SLAY_1","Fodder for the engine!"),
(36497,1,1,14,16597,100,"Bronjahm SAY_SLAY_2","Another soul to strengthen the host!"),
(36497,2,0,14,16598,100,"Bronjahm SAY_DEATH",""),
(36497,3,0,14,16599,100,"Bronjahm SAY_SOUL_STORM","The vortex of the harvested calls to you!"),
(36497,4,0,14,16600,100,"Bronjahm SAY_CORRUPT_SOUL","I will sever the soul from your body!");

-- Devourer of Souls
DELETE FROM `script_texts` WHERE `entry` BETWEEN -1632030 AND -1632010;
DELETE FROM `creature_text` WHERE `entry` IN (36502,38160,38161);
INSERT INTO `creature_text`(`entry`,`groupid`,`id`,`type`,`sound`,`probability`,`comment`,`text`) VALUES
(36502,0,0,14,16884,100,"Devourer of Souls SAY_FACE_ANGER_AGGRO","You dare look upon the host of souls? I SHALL DEVOUR YOU WHOLE!"),
(36502,0,1,14,16890,100,"Devourer of Souls SAY_FACE_DESIRE_AGGRO","You dare look upon the host of souls? I SHALL DEVOUR YOU WHOLE!"),
(36502,1,0,14,16885,100,"Devourer of Souls SAY_FACE_ANGER_SLAY_1","Damnation!"),
(36502,1,1,14,16886,100,"Devourer of Souls SAY_FACE_ANGER_SLAY_2","Doomed for eternity!"),
(36502,2,0,14,16896,100,"Devourer of Souls SAY_FACE_SORROW_SLAY_1","Damnation!"),
(36502,2,1,14,16897,100,"Devourer of Souls SAY_FACE_SORROW_SLAY_2","Doomed for eternity!"),
(36502,3,0,14,16891,100,"Devourer of Souls SAY_FACE_DESIRE_SLAY_1","Damnation!"),
(36502,3,1,14,16892,100,"Devourer of Souls SAY_FACE_DESIRE_SLAY_2","Doomed for eternity!"),
(36502,4,0,14,16887,100,"Devourer of Souls SAY_FACE_ANGER_DEATH","The swell of souls will not be abated! You only delay the inevitable!"),
(36502,4,1,14,16898,100,"Devourer of Souls SAY_FACE_SORROW_DEATH","The swell of souls will not be abated! You only delay the inevitable!"),
(36502,4,2,14,16893,100,"Devourer of Souls SAY_FACE_DESIRE_DEATH","The swell of souls will not be abated! You only delay the inevitable!"),
(36502,5,0,41,0,100,"Devourer of Souls EMOTE_MIRRORED_SOUL","Devourer of Souls begins to cast Mirrored Soul!"),
(36502,6,0,41,0,100,"Devourer of Souls EMOTE_UNLEASH_SOUL","Devourer of Souls begins to Unleash Souls!"),
(36502,7,0,14,16888,100,"Devourer of Souls SAY_FACE_ANGER_UNLEASH_SOUL","SUFFERING! ANGUISH! CHAOS! RISE AND FEED!"),
(36502,7,1,14,16899,100,"Devourer of Souls SAY_FACE_SORROW_UNLEASH_SOUL","SUFFERING! ANGUISH! CHAOS! RISE AND FEED!"),
(36502,7,2,14,16894,100,"Devourer of Souls SAY_FACE_DESIRE_UNLEASH_SOUL","SUFFERING! ANGUISH! CHAOS! RISE AND FEED!"),
(36502,8,0,41,0,100,"Devourer of Souls EMOTE_WAILING_SOUL","Devourer of Souls begins to cast Wailing Souls!"),
(36502,9,0,14,16889,100,"Devourer of Souls SAY_FACE_ANGER_WAILING_SOUL","Stare into the abyss, and see your end!"),
(36502,9,1,14,16895,100,"Devourer of Souls SAY_FACE_DESIRE_WAILING_SOUL","Stare into the abyss, and see your end!"),
(38160,0,0,14,16625,100,"jaina SAY_JAINA_OUTRO","Excellent work, champions! We shall set up our base camp in these chambers. My mages will get the Scourge transport device working shortly. Step inside it when you're ready for your next mission. I will meet you on the other side."),
(38161,0,0,14,17044,100,"sylvanas SAY_SYLVANAS_OUTRO","Excellent work, champions! We shall set up our base camp in these chambers. My mages will get the Scourge transport device working shortly. Step inside when you are ready for your next mission. I will meet you on the other side.");

-- Jaina
DELETE FROM `script_texts` WHERE `entry` BETWEEN -1632047 AND -1632040;
DELETE FROM `creature_text` WHERE `entry`=37597;
INSERT INTO `creature_text`(`entry`,`groupid`,`id`,`type`,`sound`,`probability`,`comment`,`text`) VALUES
(37597,0,0,12,16617,100,"jaina SAY_INTRO_1","Thank the light for seeing you here safely. We have much work to do if we are to defeat the Lich King and put an end to the Scourge."),
(37597,1,0,12,16618,100,"jaina SAY_INTRO_2","Our allies within the Argent Crusade and the Knights of the Ebon Blade have broken through the front gate of Icecrown and are attempting to establish a foothold within the Citadel."),
(37597,2,0,12,16619,100,"jaina SAY_INTRO_3","Their success hinges upon what we discover in these cursed halls. Although our mission is a wrought with peril, we must persevere!"),
(37597,3,0,12,16620,100,"jaina SAY_INTRO_4","With the attention of the Lich King drawn toward the front gate, we will be working our way through the side in search of information that will enable us to defeat the Scourge - once and for all."),
(37597,4,0,12,16621,100,"jaina SAY_INTRO_5","King Varian's SI7 agents have gathered information about a private sanctum of the Lich King's deep within a place called the Halls of Reflection."),
(37597,5,0,12,16622,100,"jaina SAY_INTRO_6","We will carve a path through this wretched place and find a way to enter the Halls of Reflection. I sense powerful magic hidden away within those walls... Magic that could be the key to destroy the Scourge."),
(37597,6,0,12,16623,100,"jaina SAY_INTRO_7","Your first mission is to destroy the machines of death within this malevolent engine of souls, and clear a path for our soldiers."),
(37597,7,0,12,16624,100,"jaina SAY_INTRO_8","Make haste, champions! I will prepare the troops to fall in behind you.");

-- Sylvanas
DELETE FROM `script_texts` WHERE `entry` BETWEEN -1632055 AND -1632050;
DELETE FROM `creature_text` WHERE `entry`=37596;
INSERT INTO `creature_text`(`entry`,`groupid`,`id`,`type`,`sound`,`probability`,`comment`,`text`) VALUES
(37596,0,0,12,17038,100,"sylvanas SAY_INTRO_1","The Argent Crusade and the Knights of the Ebon Blade have assaulted the gates of Icecrown Citadel and are preparing for a massive attack upon the Scourge. Our missition is a bit more subtle, but equally as important."),
(37596,1,0,12,17039,100,"sylvanas SAY_INTRO_2","With the attention of the Lich King turned towards the front gate, we'll be working our way through the side in search of information that will enable us to defeat the Lich King - once and for all."),
(37596,2,0,12,17040,100,"sylvanas SAY_INTRO_3","Our scouts have reported that the Lich King has a private chamber, outside of the Frozen Throne, deep within a place called the Halls of Reflection. That is our target, champions."),
(37596,3,0,12,17041,100,"sylvanas SAY_INTRO_4","We will cut a swath of destruction through this cursed place and find a way to enter the Halls of Reflection. If there is anything of value to be found here, it will be found in the Halls."),
(37596,4,0,12,17042,100,"sylvanas SAY_INTRO_5","Your first mission is to destroy the machines of death within this wretched engine of souls, and clear a path for our soldiers."),
(37596,5,0,12,17043,100,"sylvanas SAY_INTRO_6","The Dark Lady watches over you. Make haste!");



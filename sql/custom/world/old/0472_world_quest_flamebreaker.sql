-- [SQL] [Blue's report] [10417] Quests - Flamebreaker scripted
SET @ENTRY_BLAZEBOUND_ELEMENTAL := 38896;
SET @ENTRY_UNBOUND_FLAME_SPIRIT := 40065;
SET @SPELL_FLAMING_SLICE := 80031;
SET @SPELL_FLAMEBREAKER := 75206;
UPDATE `creature_template` SET `exp` = '3', `faction_A` = '2234', `faction_H` = '2234', `speed_walk` = '1.55556', `mindmg` = '391', `maxdmg` = '585', `attackpower` = '146', `dmg_multiplier` = '37.7', `unit_class` = '2', `unit_flags` = '32768', `InhabitType` = '3' WHERE `entry` = @ENTRY_BLAZEBOUND_ELEMENTAL;
UPDATE `creature_template` SET `minlevel` = '80', `maxlevel` = '80', `exp` = '3', `faction_A` = '2234', `faction_H` = '2234', `dmg_multiplier` = '2', `baseattacktime` = '2400', `unit_class` = '2', `unit_flags` = '32768', `WDBVerified` = '15595' WHERE `entry` = @ENTRY_UNBOUND_FLAME_SPIRIT;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @ENTRY_BLAZEBOUND_ELEMENTAL AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@ENTRY_BLAZEBOUND_ELEMENTAL, '0', '0', '0', '0', '0', '100', '0', '1000', '2000', '8000', '9000', '11', @SPELL_FLAMING_SLICE, '0', '0', '0', '0', '0', '2', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Blazebound Elemental - IC - Cast Flaming Slice"),
(@ENTRY_BLAZEBOUND_ELEMENTAL, '0', '1', '0', '8', '0', '100', '0', @SPELL_FLAMEBREAKER, '0', '60000', '60000', '41', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Blazebound Elemental - On Spellhit - Despawn");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '17' AND `SourceEntry` = @SPELL_FLAMEBREAKER;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
('17','0',@SPELL_FLAMEBREAKER,'0','0','31','1','3',@ENTRY_BLAZEBOUND_ELEMENTAL,'0','0','0','0','',"Flameseer's Staff targets Blazebound Elemental");
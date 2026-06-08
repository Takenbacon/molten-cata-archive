-- [SQL] [Internal] Exploits - Shahram summon will no longer cause mass spawns
-- [SQL] [1076] Items - Shahram summoned by Blackblade of Shahram will now have a complex AI
SET @ENTRY_SHAHRAM := 10718;
SET @SPELL_FLAMES := 16596;
SET @SPELL_CURSE := 16597;
SET @SPELL_WILL := 16598;
SET @SPELL_BLESSING := 16599;
SET @SPELL_MIGHT := 16600;
SET @SPELL_FIST := 16601;
SET @SPELL_SHAHRAM_DUMMY := 16604;
SET @SPELL_SHAHRAM_PASSIVE := 16606;
UPDATE `creature_template` SET `minlevel` = 63, `maxlevel` = 63, `unit_flags` = 33554432, `AIName` = "SmartAI" WHERE `entry` = @ENTRY_SHAHRAM;
DELETE FROM `creature_template_aura` WHERE `entry` = @ENTRY_SHAHRAM;
DELETE FROM `creature_template_bytes` WHERE `entry` = @ENTRY_SHAHRAM;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@ENTRY_SHAHRAM, @ENTRY_SHAHRAM*100, @ENTRY_SHAHRAM*101, @ENTRY_SHAHRAM*102, @ENTRY_SHAHRAM*103, @ENTRY_SHAHRAM*104, @ENTRY_SHAHRAM*105);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@ENTRY_SHAHRAM, 0, 0, 0, 0, 0, 100, 1, 500, 500, 0, 0, 11, @SPELL_SHAHRAM_PASSIVE, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Shahram - On Spawn - Cast Passive Aura"),
(@ENTRY_SHAHRAM, 0, 1, 0, 0, 0, 100, 1, 1000, 1000, 0, 0, 87, @ENTRY_SHAHRAM*100, @ENTRY_SHAHRAM*101, @ENTRY_SHAHRAM*102, @ENTRY_SHAHRAM*103, @ENTRY_SHAHRAM*104, @ENTRY_SHAHRAM*105, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Shahram - On Spawn - Run random Script"), 
(@ENTRY_SHAHRAM, 0, 2, 0, 0, 0, 100, 1, 4000, 4000, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Shahram - IC - after 5secs Despawn"),
(@ENTRY_SHAHRAM, 0, 3, 0, 1, 0, 100, 1, 5000, 5000, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Shahram - OOC - after 5secs Despawn"),
(@ENTRY_SHAHRAM*100, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_FLAMES, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Shahram - On Script - Cast Flames of Shahram"),
(@ENTRY_SHAHRAM*101, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_CURSE, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Shahram - On Script - Cast Curse of Shahram"),
(@ENTRY_SHAHRAM*102, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_WILL, 0, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Shahram - On Script - Cast Will of Shahram"),
(@ENTRY_SHAHRAM*103, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_BLESSING, 0, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Shahram - On Script - Cast Blessing of Shahram"),
(@ENTRY_SHAHRAM*104, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_MIGHT, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Shahram - On Script - Cast Might of Shahram"),
(@ENTRY_SHAHRAM*105, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_FIST, 0, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Shahram - On Script - Cast Fist of Shahram");
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` IN (@SPELL_SHAHRAM_PASSIVE, @SPELL_SHAHRAM_DUMMY);
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(@SPELL_SHAHRAM_PASSIVE, @SPELL_SHAHRAM_DUMMY, 0, "Nepenthe-Shahram Passive - Shahram dummy");
DELETE FROM `item_template_addon` WHERE `Id` = 12592;
INSERT INTO `item_template_addon` (`Id`, `SpellPPMChance`) VALUES
(12592, 0.5);
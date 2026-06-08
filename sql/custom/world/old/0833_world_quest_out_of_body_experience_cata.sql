-- [SQL] [Mino's report] [11685] Quests - Out of Body Experience scripted
SET @CGUID                           := 142712;   -- 5 required
SET @NPC_SHADE_OF_ARUGAL             := 27620;    -- Shade of Arugal
SET @NPC_VALANAR                     := 27619;    -- Valanar
SET @NPC_THERALDIS                   := 27624;    -- Theraldis
SET @NPC_KELESETH                    := 27618;    -- Keleseth
SET @NPC_ATHERANN                    := 27616;    -- Atherann
SET @SPELL_OOBE                      := 49097;    -- Out of Body Experience Invisibility + Detection + Teleport Silverpine
SET @SPELL_AURGAL_EVENT_INVISIBILITY := 49130;    -- Arugal Event Invisibility
SET @SPELL_TELEPORT_BACK             := 49098;    -- Grizzly Hills - Quest - Arugal Teleport Back
SET @SPELL_EVENT_CHANNEL             := 49128;    -- Arugal Event Channel
SET @SPELL_QUEST_CREDIT              := 49131;    -- Out of Body Experience Quest Credit
SET @AREATRIGGER_ENTRY               := 4990;     -- Areatrigger
DELETE FROM `creature` WHERE `id` IN (@NPC_SHADE_OF_ARUGAL, @NPC_VALANAR, @NPC_THERALDIS, @NPC_KELESETH, @NPC_ATHERANN);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`,  `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(@CGUID+0, @NPC_SHADE_OF_ARUGAL, 0, 1, 1, 0, 0, -463.526, 1499.51, 20.4721, 1.55035, 120, 0, 0, 10635, 0, 0, 0, 0, 0),
(@CGUID+1, @NPC_ATHERANN, 0, 1, 1, 0, 0, -458.712, 1504.8, 16.9815, 3.93558, 120, 0, 0, 29820, 0, 0, 0, 0, 0),
(@CGUID+2, @NPC_KELESETH, 0, 1, 1, 0, 0, -471.433, 1500.51, 25.185257, 0.024287, 120, 0, 0, 28830, 0, 0, 0, 0, 0),
(@CGUID+3, @NPC_VALANAR, 0, 1, 1, 0, 0, -462.81, 1491.7, 17.2292, 1.65734, 120, 0, 0, 96100, 3309, 0, 0, 0, 0),
(@CGUID+4, @NPC_THERALDIS, 0, 1, 1, 0, 0, -472.925, 1495.71, 25.185257, 0.577431, 120, 0, 0, 28830, 0, 0, 0, 0, 0);
-- Also serves as a fail safe, if you accidently remove the aura you will be prompted to a credit
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` IN (-@SPELL_OOBE, @SPELL_OOBE);
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(-@SPELL_OOBE, @SPELL_TELEPORT_BACK, 0, "When Out of Body Experience expires cast Arugal Teleport Back"),
(@SPELL_OOBE, @SPELL_AURGAL_EVENT_INVISIBILITY, 2, "When Out of Body Experience adds aura Arugal Event Invisibility");
DELETE FROM `spell_target_position` WHERE `id` IN (@SPELL_OOBE, @SPELL_TELEPORT_BACK);
INSERT INTO `spell_target_position` (`id`, `effIndex`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES 
(@SPELL_OOBE, 1, 0, -465.564789, 1502.318237, 20.132151, 4.998528), -- Silverpine Forest
(@SPELL_TELEPORT_BACK, 1, 571, 3842.16, -3428.43, 293.105, 1.8776); -- Grizzly Hills
-- Detection Auras
DELETE FROM `creature_template_aura` WHERE `entry` IN (@NPC_SHADE_OF_ARUGAL, @NPC_VALANAR, @NPC_THERALDIS, @NPC_KELESETH, @NPC_ATHERANN);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@NPC_SHADE_OF_ARUGAL, @SPELL_AURGAL_EVENT_INVISIBILITY),
(@NPC_ATHERANN, @SPELL_AURGAL_EVENT_INVISIBILITY),
(@NPC_KELESETH, @SPELL_AURGAL_EVENT_INVISIBILITY),
(@NPC_VALANAR, @SPELL_AURGAL_EVENT_INVISIBILITY),
(@NPC_THERALDIS, @SPELL_AURGAL_EVENT_INVISIBILITY);
DELETE FROM `creature_template_mount` WHERE `entry` IN (@NPC_SHADE_OF_ARUGAL, @NPC_VALANAR, @NPC_THERALDIS, @NPC_KELESETH, @NPC_ATHERANN);
INSERT INTO `creature_template_mount` (`entry`, `mount`) VALUES
(@NPC_THERALDIS, 10721);
DELETE FROM `areatrigger_scripts` WHERE `entry` = @AREATRIGGER_ENTRY;
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES
(@AREATRIGGER_ENTRY, "SmartTrigger");
UPDATE `creature_template` SET `faction_A` = 16, `faction_H` = 16, `AIName` = "SmartAI", `unit_flags` = `unit_flags`|2, `flags_extra` = 0, `InhabitType` = IF (`entry` = @NPC_SHADE_OF_ARUGAL, 4, `InhabitType`) WHERE `entry` IN (@NPC_SHADE_OF_ARUGAL, @NPC_VALANAR, @NPC_THERALDIS, @NPC_KELESETH, @NPC_ATHERANN);
DELETE FROM `smart_scripts` WHERE `source_type` = 2 AND `entryorguid` = @AREATRIGGER_ENTRY;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (@NPC_SHADE_OF_ARUGAL, @NPC_VALANAR, @NPC_THERALDIS, @NPC_KELESETH, @NPC_ATHERANN);
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` = @NPC_SHADE_OF_ARUGAL*100;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@AREATRIGGER_ENTRY, 2, 0, 0, 46, 0, 100, 0, @AREATRIGGER_ENTRY, 0, 0, 0, 45, 0, 1, 0, 0, 0, 0, 10, @CGUID+0, 0, 0, 0, 0, 0, 0, "Nepenthe-OOBE Areatrigger - On Trigger - Set data 0 1 Shade of Arugal"),
--
(@NPC_SHADE_OF_ARUGAL, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Shade of Arugal - on Spawn - React State Passive"),
(@NPC_SHADE_OF_ARUGAL, 0, 1, 0, 38, 0, 100, 0, 0, 1, 0, 0, 80, @NPC_SHADE_OF_ARUGAL*100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Shade of Arugal - on Data set 0 1 - Run script"),

(@NPC_SHADE_OF_ARUGAL*100, 9, 0, 0, 0, 0, 100, 1, 5000, 5000, 0, 0, 45, 0, 1, 0, 0, 0, 0, 19, @NPC_VALANAR, 20, 0, 0, 0, 0, 0, "Nepenthe-Shade of Arugal - On script - set Data 0 1 Prince Valanar"), -- prevent multiple events during an event
(@NPC_SHADE_OF_ARUGAL*100, 9, 1, 0, 0, 0, 100, 0, 8000, 8000, 0, 0, 45, 0, 1, 0, 0, 0, 0, 19, @NPC_THERALDIS, 20, 0, 0, 0, 0, 0, "Nepenthe-Shade of Arugal - On script - set Data 0 1 Prince Theraldis"),
(@NPC_SHADE_OF_ARUGAL*100, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_QUEST_CREDIT, 2, 0, 0, 0, 0, 17, 0, 30, 0, 0, 0, 0, 0, "Nepenthe-Shade of Arugal - On script - cast Out of Body Experience Quest Credit"),
(@NPC_SHADE_OF_ARUGAL*100, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 78, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Shade of Arugal - On script - call script reset"),
--
(@NPC_VALANAR, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Valanar - on Spawn - react Passive"),
(@NPC_VALANAR, 0, 1, 0, 1, 0, 100, 0, 1000, 1000, 60000, 60000, 11, @SPELL_EVENT_CHANNEL, 2, 0, 0, 0, 0, 11, @NPC_SHADE_OF_ARUGAL, 20, 0, 0, 0, 0, 0, "Nepenthe-Valanar - OOC - cast Arugal Event Channel"), 
(@NPC_VALANAR, 0, 2, 0, 38, 0, 100, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Valanar - on Data set 0 1 - Say text"),
--
(@NPC_KELESETH, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Keleseth - on Spawn - react Passive"),
(@NPC_KELESETH, 0, 1, 0, 1, 0, 100, 0, 1000, 1000, 60000, 60000, 11, @SPELL_EVENT_CHANNEL, 2, 0, 0, 0, 0, 11, @NPC_SHADE_OF_ARUGAL, 20, 0, 0, 0, 0, 0, "Nepenthe-Keleseth - OOC - cast Arugal Event Channel"),
--
(@NPC_ATHERANN, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Atherann - on Spawn - react Passive"),
(@NPC_ATHERANN, 0, 1, 0, 1, 0, 100, 0, 1000, 1000, 60000, 60000, 11, @SPELL_EVENT_CHANNEL, 2, 0, 0, 0, 0, 11, @NPC_SHADE_OF_ARUGAL, 20, 0, 0, 0, 0, 0, "Nepenthe-Atherann - OOC - cast Arugal Event Channel"),
--
(@NPC_THERALDIS, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Theraldis - on Spawn - react Passive"),
(@NPC_THERALDIS, 0, 1, 0, 38, 0, 100, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Theraldis - on Data set 0 1 - Say text");
DELETE FROM `creature_text` WHERE `entry` IN (@NPC_VALANAR, @NPC_THERALDIS);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_VALANAR, 0, 0, "Rise, Arugal! The power of the Lich King commands you!", 12, 0, 100, 0, 0, 0, "Prince Valanar - Silverpine"),
(@NPC_THERALDIS, 0, 0, "Yes... he shall suit our needs perfectly. Have him sent to Solstice Village when you're ready. Arthas will not be pleased if we fall behind schedule.", 12, 0, 100, 0, 0, 0, "Prince Theraldis - Silverpine");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = @SPELL_EVENT_CHANNEL;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = @AREATRIGGER_ENTRY;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, @SPELL_EVENT_CHANNEL, 0, 0, 31, 0, 3, @NPC_SHADE_OF_ARUGAL, 0, 0, 0, "", "Arugal Event Channel targets Shade of Arugal"),
(22, 1, @AREATRIGGER_ENTRY, 2, 0, 1, 0, @SPELL_OOBE, 0, 0, 0, 0, "", "SAI areatrigger 4990 triggers only if player has aura Out of Body Experience"),
(22, 1, @AREATRIGGER_ENTRY, 2, 0, 9, 0, 12327, 0, 0, 0, 0, "", "SAI areatrigger 4990 triggers only if player has taken Quest Out of Body Experience");
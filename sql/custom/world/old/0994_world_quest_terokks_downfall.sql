-- [SQL] [Ed's report] [1561] Exploits - Terokk's Downfall: Terokk's summon will now have a cooldown
UPDATE `quest_template` SET `StartScript` = 0 WHERE `id` = 11073;
DELETE FROM `quest_start_scripts` WHERE `id` = 11073;
DELETE FROM `event_scripts` WHERE `id` = 15014;
INSERT INTO `event_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`, `dataint`, `x`, `y`, `z`, `o`) VALUES
(15014, 2, 10, 21838, 180000, 0, -3784.145508, 3508.970459, 287.007935, 3.390554);
UPDATE `creature_template` SET `AIName` = "" WHERE `entry` = 23038;
UPDATE `creature_template` SET `mechanic_immune_mask` = 619593727, `flags_extra` = 0, `AIName` = "SmartAI" WHERE `entry` = 21838;
UPDATE `creature_template` SET `maxlevel` = 71, `faction_A` = 1870, `faction_H` = 1870, `speed_run` = 1.71429, `unit_flags` = 32768, `AIName` = "SmartAI", `InhabitType` = 7 WHERE `entry` = 23377;
UPDATE `creature_template` SET `unit_flags` = 0, `AIName` = "SmartAI" WHERE `entry` = 23277;
UPDATE `gameobject_template` SET `AIName` = "SmartGameObjectAI" WHERE `entry` = 185928;
DELETE FROM `gossip_menu_option` WHERE `menu_id` = 8687;
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `box_coded`, `box_money`, `box_text`) VALUES
(8687, 0, 0, "<Call forth Terrok.>", 1, 1, 0, 0, 0, 0, "");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 8687;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ScriptName`, `Comment`) VALUES
(15, 8687, 0, 0, 2, 32720, 1, 0, "", "Show gossip if player has item");
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` IN (40733, 40657, 40720);
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(40657, 40655, 1, "Ancient Flames cast Skyguard Flare");
DELETE FROM `spell_dbc` WHERE `Id` = 40720;
INSERT INTO `spell_dbc` (`Id`, `castingTimeIndex`, `rangeIndex`, `durationIndex`, `spellIconId`) VALUES
(40720, 1, 1, 0, 1);
DELETE FROM `spelleffect_dbc` WHERE `effectSpellId` = 40720;
INSERT INTO `spelleffect_dbc` (`Id`, `effect`, `effectApplyAuraName`, `effectRadiusIndex`, `effectBasePoints`, `effectMiscValue`, `effectImplicitTargetA`, `effectImplicitTargetB`, `effectSpellId`, `effectIndex`) VALUES
(300016, 3, 0, 0, 0, 0, 25, 0, 40720, 0);
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (23038, 21838, 23377, 23277);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (23038, 21838, 23377, 23277) AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 185928 AND `source_type` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(185928, 1, 0, 1, 62, 0, 100, 0, 8687, 0, 0, 0, 85, 41004, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ancient Skull Pile - On Gossip Select - Cast Summon Terokk"),
(185928, 1, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ancient Skull Pile - On Gossip Select - Close Gossip"),
(21838, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Terokk - On Aggro - Say Line 0"),
(21838, 0, 1, 0, 0, 0, 100, 0, 4000, 7000, 10000, 15000, 11, 40721, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Terokk - IC - Cast Shadow Bolt Volley"),
(21838, 0, 2, 0, 0, 0, 100, 0, 6000, 9000, 7000, 9000, 11, 15284, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Terokk - IC - Cast Cleave"),
(21838, 0, 3, 4, 2, 0, 100, 1, 0, 30, 120000, 120000, 11, 40733, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Terokk - Between 0-30% Health - Cast Divine Shield"),
(21838, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 10, 495, 23377, 0, 0, 0, 0, 0, "Nepenthe-Terokk - Between 0-30% Health - Set data 1 1 Skyguard Ace"),
(21838, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 12, 23377, 4, 60000, 0, 0, 0, 8, 0, 0, 0, -3775.180664, 3500.089111, 286.804352, 2.065805, "Nepenthe-Terokk - Between 0-30% Health - Summon Skyguard Ace"),
(21838, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 12, 23377, 4, 60000, 0, 0, 0, 8, 0, 0, 0, -3779.056885, 3516.144775, 286.569366, 3.822478, "Nepenthe-Terokk - Between 0-30% Health - Summon Skyguard Ace"),
(21838, 0, 7, 0, 2, 0, 100, 1, 0, 60, 120000, 120000, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Terokk - Between 0-30% Health - Say Line 1"),
(21838, 0, 8, 9, 2, 0, 100, 1, 0, 25, 0, 0, 11, 28747, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Terokk - Between 0-25% Health - Cast Frenzy"),
(21838, 0, 9, 10, 2, 0, 100, 1, 0, 25, 0, 0, 11, 40726, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Terokk - Between 0-25% Health - Cast Chosen One"),
(21838, 0, 10, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Terokk - Between 0-25% Health - Say Line 2"),
(21838, 0, 11, 0, 6, 0, 100, 1, 0, 0, 0, 0, 11, 40722, 7, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Terokk - Just Died - Cast Will of the Arakkoa God"),
(21838, 0, 12, 0, 8, 0, 100, 0, 40720, 0, 0, 0, 28, 40733, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Terokk - On Spellhit - Remove Divine Shield"),
(23377, 0, 0, 1, 38, 0, 100, 0, 1, 1, 0, 0, 11, 40657, 0, 0, 0, 0, 0, 9, 21838, 0, 500, 0, 0, 0, 0, "Nepenthe-Skyguard Ace - On Data Set 1 1 - Cast Ancient Flames at Terokk"),
(23377, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Skyguard Ace - On Data Set 1 1 - Say Line 0"),
(23377, 0, 2, 0, 0, 0, 100, 0, 1000, 1000, 15000, 15000, 11, 40657, 0, 0, 0, 0, 0, 9, 21838, 0, 50, 0, 0, 0, 0, "Nepenthe-Skyguard Ace - IC - Cast Ancient Flames at Terokk"),
(23277, 0, 0, 0, 1, 0, 100, 1, 500, 500, 0, 0, 11, 40656, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Skyguard Target - On Spawn - Cast Skyguard Flare aura"),
(23277, 0, 1, 0, 1, 0, 100, 1, 30000, 30000, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Skyguard Target - OOC timer - Despawn");
DELETE FROM `creature_text` WHERE `entry` IN (21838, 23377);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(21838, 0, 0, "Who calls me to this world? The stars are not yet aligned... my powers fail me! You will pay for this!", 12, 0, 100, 0, 0, 0, "Terokk"),
(21838, 1, 0, "Kwa! You cannot kill me, I am immortal!", 14, 0, 100, 0, 0, 0, "Terokk"),
(21838, 2, 0, "%s goes into a frenzy!", 16, 0, 100, 0, 0, 0, "Terokk"),
(23377, 0, 0, "Enemy sighted! Fall into formation and prepare for bombing maneuvers!", 14, 0, 100, 0, 0, 0, "Skyguard Ace");
UPDATE `gameobject` SET `spawntimesecs` = 120 WHERE `id` = 185928;
DELETE FROM `creature` WHERE `id` = 23377;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(495, 23377, 530, 1, 1, 0, 1, -3569.13, 3465.86, 360.078, 3.01545, 120, 0, 0, 7588, 0, 2, 0, 0, 0),
(497, 23377, 530, 1, 1, 0, 1, -3554.8, 3456.17, 363.214, 3.46053, 120, 0, 0, 7588, 0, 2, 0, 0, 0),
(499, 23377, 530, 1, 1, 0, 1, -3590.34, 3475.65, 351.954, 3.05311, 120, 0, 0, 7588, 0, 2, 0, 0, 0);
DELETE FROM `waypoint_data` WHERE `id` IN (495, 497, 499);
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_flag`, `action`, `action_chance`, `wpguid`) VALUES
(495, 1, -3547.37, 3462.99, 365.912, 0, 0, 0, 0, 100, 0),
(495, 2, -3548.36, 3463.1, 365.912, 0, 0, 0, 0, 100, 0),
(495, 3, -3761.51, 3494.25, 305.438, 0, 0, 0, 0, 100, 0),
(495, 4, -3746.02, 3524.33, 304.604, 0, 0, 0, 0, 100, 0),
(495, 5, -3779.01, 3555.69, 304.327, 0, 0, 0, 0, 100, 0),
(495, 6, -3821.49, 3536.95, 304.382, 0, 0, 0, 0, 100, 0),
(495, 7, -3830.61, 3503.1, 303.993, 0, 0, 0, 0, 100, 0),
(495, 8, -3805.38, 3480.28, 302.41, 0, 0, 0, 0, 100, 0),
(495, 9, -3774.93, 3484.55, 305.438, 0, 0, 0, 0, 100, 0),
(495, 10, -3761.51, 3494.25, 305.438, 0, 0, 0, 0, 100, 0),
(495, 11, -3746.02, 3524.33, 304.604, 0, 0, 0, 0, 100, 0),
(497, 1, -3547.37, 3462.99, 365.912, 0, 0, 0, 0, 100, 0),
(497, 2, -3548.36, 3463.1, 365.912, 0, 0, 0, 0, 100, 0),
(497, 3, -3761.51, 3494.25, 305.438, 0, 0, 0, 0, 100, 0),
(497, 4, -3746.02, 3524.33, 304.604, 0, 0, 0, 0, 100, 0),
(497, 5, -3779.01, 3555.69, 304.327, 0, 0, 0, 0, 100, 0),
(497, 6, -3821.49, 3536.95, 304.382, 0, 0, 0, 0, 100, 0),
(497, 7, -3830.61, 3503.1, 303.993, 0, 0, 0, 0, 100, 0),
(497, 8, -3805.38, 3480.28, 302.41, 0, 0, 0, 0, 100, 0),
(497, 9, -3774.93, 3484.55, 305.438, 0, 0, 0, 0, 100, 0),
(497, 10, -3761.51, 3494.25, 305.438, 0, 0, 0, 0, 100, 0),
(497, 11, -3746.02, 3524.33, 304.604, 0, 0, 0, 0, 100, 0),
(499, 1, -3547.37, 3462.99, 365.912, 0, 0, 0, 0, 100, 0),
(499, 2, -3548.36, 3463.1, 365.912, 0, 0, 0, 0, 100, 0),
(499, 3, -3761.51, 3494.25, 305.438, 0, 0, 0, 0, 100, 0),
(499, 4, -3746.02, 3524.33, 304.604, 0, 0, 0, 0, 100, 0),
(499, 5, -3779.01, 3555.69, 304.327, 0, 0, 0, 0, 100, 0),
(499, 6, -3821.49, 3536.95, 304.382, 0, 0, 0, 0, 100, 0),
(499, 7, -3830.61, 3503.1, 303.993, 0, 0, 0, 0, 100, 0),
(499, 8, -3805.38, 3480.28, 302.41, 0, 0, 0, 0, 100, 0),
(499, 9, -3774.93, 3484.55, 305.438, 0, 0, 0, 0, 100, 0),
(499, 10, -3761.51, 3494.25, 305.438, 0, 0, 0, 0, 100, 0),
(499, 11, -3746.02, 3524.33, 304.604, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_template_mount` WHERE `entry` = 23377;
DELETE FROM `creature_mount` WHERE `guid` IN (495, 497, 499);
INSERT INTO `creature_mount` (`guid`, `mount`) VALUES
(495, 21158),
(497, 21158),
(499, 21158);
DELETE FROM `creature_path` WHERE `guid` IN (495, 497, 499);
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(495, 495),
(497, 497),
(499, 499);
DELETE FROM `creature_loot_template` WHERE `entry` = 21838;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(21838, 21877, 20, 1, 0, 4, 6),
(21838, 23802, 0.168, 1, 0, -23802, 1),
(21838, 25341, 10, 1, 0, -25341, 1),
(21838, 25397, 10, 1, 0, -25397, 1),
(21838, 27498, 0.252, 1, 0, -27498, 1),
(21838, 22146, 0.084, 1, 0, -22146, 1),
(21838, 33457, 0.3972, 1, 0, -33457, 1),
(21838, 27854, 2, 1, 0, 1, 1),
(21838, 27860, 2, 1, 0, 1, 1),
(21838, 31556, 0, 1, 2, 1, 1),
(21838, 31564, 0, 1, 2, 1, 1),
(21838, 31572, 0, 1, 2, 1, 1),
(21838, 31580, 0, 1, 2, 1, 1),
(21838, 32534, 0, 1, 2, 1, 1),
(21838, 32535, 0, 1, 2, 1, 1),
(21838, 32536, 5, 1, 2, 1, 1),
(21838, 32537, 5, 1, 2, 1, 1),
(21838, 32540, 2, 1, 2, 1, 1),
(21838, 32541, 2, 1, 2, 1, 1),
(21838, 32782, 2, 1, 0, 1, 1);
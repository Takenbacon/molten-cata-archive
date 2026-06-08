-- Bloody Imp-ossible!
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = '18884';
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_warp_chaser' WHERE (`entry`='18884');

-- Seared Scourge
DELETE FROM `creature_ai_scripts` WHERE (`creature_id`=26570);
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=26570;
DELETE FROM `smart_scripts` WHERE (`entryorguid`=26570 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(26570, 0, 0, 0, 8, 0, 100, 0, 47214, 0, 0, 0, 11, 42726, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Famished Scourge Troll in Spellhit Cast Cosmetic Immolation (Whole Body)'),
(26570, 0, 1, 0, 8, 0, 100, 0, 47214, 0, 0, 0, 11, 47208, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Famished Scourge Troll in Spell Hit Cast Kill Credit Spell For Player'),
(26570, 0, 2, 0, 8, 0, 100, 0, 47214, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Famished Scourge Troll Dies In Spell Hit'),
(26570, 0, 3, 0, 1, 0, 100, 0, 100, 100, 5000, 5000, 11, 47178, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Famished Scourge Troll Cast Cosmetic Plague in Self ICC');
UPDATE `smart_scripts` SET `target_type`='7' WHERE (`entryorguid`='26570') AND (`source_type`='0') AND (`id`='1') AND (`link`='0');
UPDATE `creature` SET `spawntimesecs` = 60, `MovementType` = 1, `spawndist` = 10 WHERE `id` =26570;
UPDATE `creature_template` SET `speed_run` = 6, `spell1` = 51744 WHERE `entry` =26570;

-- Stepping Up Surveillance
DELETE FROM `areatrigger_scripts` WHERE `entry` = '5455';
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES ('5455', 'at_the_masters_glaive');

UPDATE `creature_template` SET `ScriptName`='npc_doomspeaker_trevellion' WHERE (`entry`='34326');

DELETE FROM `creature_text` WHERE `entry` IN('34326', '34427');
INSERT INTO `creature_text` (`entry`, `text`, `type`, `language`, `comment`) VALUES ('34326', 'Our men are almost finished unearthing great Soggoth. Is the ritual ready?', '12', '100', 'Doomspeaker Trevellion SAY_1');
INSERT INTO `creature_text` (`entry`, `text`, `type`, `language`, `comment`) VALUES ('34427', 'Not quite. We shall need a great many offerings of sacrifice before the Herald of the Old Gods roams the land again.', '12', '100', 'Thalya the Voidcaller SAY_1');
INSERT INTO `creature_text` (`entry`, `groupid`, `text`, `type`, `language`, `comment`) VALUES ('34326', '1', 'Do not worry. Like I said, our men are almost done unearthing the Slithering One. They will make for a suitable -- and even voluntary -- sacrifice. Soggoth will rise!', '12', '100', 'Doomspeaker Trevellion SAY_2');

REPLACE INTO `instance_template` (`map`, `parent`, `script`, `allowMount`) VALUES (169, 0, 'instance_ny_emerald_dream', 0);

-- Delete all
DELETE FROM `creature` WHERE `guid` IN (SELECT `guid` FROM `game_event_creature` WHERE `eventEntry` IN (150,151,251));
DELETE FROM `game_event_creature` WHERE `eventEntry` IN (150,151,251);
DELETE FROM `gameobject` WHERE `guid` IN (SELECT `guid` FROM `game_event_gameobject` WHERE `eventEntry` IN (150,151,251));
DELETE FROM `game_event_gameobject` WHERE `eventEntry` IN (150,151,251);
DELETE FROM `game_event` WHERE `eventEntry` IN (150,151,251);

DELETE FROM `creature_template` WHERE `entry` IN (500002,500007,500008,500009,500010,500011);
DELETE FROM `gameobject_template` WHERE `entry` IN (203452,206078,206080,206082,206084,210341,50000,500000,500001);

DELETE FROM `creature_loot_template` WHERE `entry` IN (500007,500008);
DELETE FROM `creature_template_currency` WHERE `entry` IN (500002,500007,500008);
DELETE FROM `gameobject_loot_template` WHERE `entry` = 50000;

DELETE FROM `creature_text` WHERE `entry` IN (500002,500007,500008);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 500002;
-- Libby Parker
UPDATE `creature_template` SET `faction_A`='12', `faction_H`='12' WHERE (`entry`='43178');

-- Armed and Ready quest is no longer available
DELETE FROM `disables` WHERE (`sourceType`='1') AND (`entry`='325');
INSERT INTO `disables` (`sourceType`, `entry`, `comment`) VALUES ('1', '325', 'Deprecated quest: Armed and Ready');

-- Ol' Sooty doesn't have waypoints anymore
DELETE FROM waypoints WHERE entry = '1225';
DELETE FROM smart_scripts WHERE `entryorguid` = '1225' and `source_type` = '0';
UPDATE `creature_template` SET `ainame` = '' WHERE `entry` = '1225';

-- Goregek the Gorilla Hunter
DELETE FROM `creature` WHERE `id` = '28214';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('372356', '28214', '571', '1', '1', '0', '0', '5231.3', '4495.74', '-83.2173', '0.352819', '120', '0', '0', '14921', '0', '0', '0');

-- Bloodsail Treachery
DELETE FROM `gameobject_queststarter` WHERE `quest` = '26610';
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES ('2083', '26610');

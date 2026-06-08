UPDATE `quest_template` SET `RequiredRaces`='64'  WHERE `Id`='26204';

DELETE FROM creature_template_aura WHERE entry = 42557;
INSERT INTO creature_template_aura VALUES
(42557, 79344);

UPDATE `creature_template` SET `modelid1`='23257', `modelid2`='0', unit_flags2 = 2099200 WHERE `entry`='42557';

DELETE FROM creature WHERE id = 42557;
SET @CGUID = (SELECT max(guid) FROM creature);
INSERT INTO creature (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(@CGUID+1, 42557, 0, 1, 1, 0, 0, -5067.047, 485.0833, 400.9318, 4.956735, 120, 0, 0, 0, 0, 0, 0, 0, 0), -- 42557 (Area: 5495) (Auras: 79344 - 79344)
(@CGUID+2, 42557, 0, 1, 1, 0, 0, -5064.069, 486.2465, 400.9359, 5.148721, 120, 0, 0, 0, 0, 0, 0, 0, 0), -- 42557 (Area: 5495) (Auras: 79344 - 79344)
(@CGUID+3, 42557, 0, 1, 1, 0, 0, -5073.502, 480.9514, 401.0502, 5.148721, 120, 0, 0, 0, 0, 0, 0, 0, 0), -- 42557 (Area: 5495) (Auras: 79344 - 79344)
(@CGUID+4, 42557, 0, 1, 1, 0, 0, -5070.42, 482.2813, 401.033, 4.956735, 120, 0, 0, 0, 0, 0, 0, 0, 0); -- 42557 (Area: 5495) (Auras: 79344 - 79344)




UPDATE `smart_scripts` SET `event_param4`='12000' WHERE (`entryorguid`='42563') AND (`source_type`='0') AND (`id`='0') AND (`link`='0');
UPDATE gameobject_template SET flags = 32, faction = 114 WHERE entry = 203975;
UPDATE gameobject SET spawntimesecs = 60 WHERE id = 203975;

UPDATE creature_template SET AIName = "", ScriptName = "npc_dun_morogh_toxic_sludge" WHERE entry = 42184;
DELETE FROM smart_scripts WHERE entryorguid = 42184 AND source_type = 0;
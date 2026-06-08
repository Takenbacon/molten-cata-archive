DELETE FROM creature WHERE id IN (46185, 46165, 46208);

SET @CGUID = (SELECT max(guid) FROM creature);
INSERT INTO creature (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(@CGUID+1, 46185, 0, 1, 1, 0, 0, -5168.48, 734.568, 288.7883, 4.660029, 1, 0, 0, 0, 0, 0, 0, 0, 0), -- 46185 (Area: 5495) (Auras: )
(@CGUID+2, 46185, 0, 1, 1, 0, 0, -5177.83, 735.214, 288.9413, 4.660029, 1, 0, 0, 0, 0, 0, 0, 0, 0), -- 46185 (Area: 5495)
(@CGUID+3, 46185, 0, 1, 1, 0, 0, -5173.01, 734.88, 288.8873, 4.660029, 1, 0, 0, 0, 0, 0, 0, 0, 0), -- 46185 (Area: 5495)
(@CGUID+4, 46165, 0, 1, 1, 0, 0, -5164.91, 724.458, 293.7614, 2.984513, 120, 0, 0, 0, 0, 0, 0, 0, 0), -- 46165 (Area: 5495) (Auras: 85875 - 85875, 86083 - 86083)
(@CGUID+5, 46165, 0, 1, 1, 0, 0, -5165.61, 715.434, 293.4563, 2.984513, 120, 0, 0, 0, 0, 0, 0, 0, 0), -- 46165 (Area: 5495) (Auras: 85875 - 85875, 86083 - 86083)
(@CGUID+6, 46165, 0, 1, 1, 0, 0, -5165.91, 705.408, 293.2493, 2.984513, 120, 0, 0, 0, 0, 0, 0, 0, 0), -- 46165 (Area: 5495) (Auras: 85875 - 85875, 86083 - 86083)
(@CGUID+7, 46165, 0, 1, 1, 0, 0, -5183.54, 708.332, 293.3803, 2.984513, 120, 0, 0, 0, 0, 0, 0, 0, 0), -- 46165 (Area: 5495) (Auras: 85875 - 85875, 86083 - 86083)
(@CGUID+8, 46165, 0, 1, 1, 0, 0, -5182.43, 726.920, 293.3253, 2.984513, 120, 0, 0, 0, 0, 0, 0, 0, 0), -- 46165 (Area: 5495) (Auras: 85875 - 85875, 86083 - 86083)
(@CGUID+9, 46165, 0, 1, 1, 0, 0, -5183.16, 717.538, 293.3264, 5.811946, 120, 0, 0, 0, 0, 0, 0, 0, 0), -- 46165 (Area: 5495) (Auras: 85875 - 85875, 86083 - 86083)
(@CGUID+10, 46208, 0, 1, 1, 0, 0, -5163.96, 719.311, 287.4803, 3.159046, 120, 0, 0, 0, 0, 0, 0, 0, 0), -- 46208 (Area: 5495) (Auras: )
(@CGUID+11, 46208, 0, 1, 1, 0, 0, -5164.86, 709.828, 287.4803, 2.670354, 120, 0, 0, 0, 0, 0, 0, 0, 0), -- 46208 (Area: 5495) (Auras: )
(@CGUID+12, 46208, 0, 1, 1, 0, 0, -5183.92, 722.26, 287.4803, 5.88176, 120, 0, 0, 0, 0, 0, 0, 0, 0), -- 46208 (Area: 5495) (Auras: )
(@CGUID+13, 46208, 0, 1, 1, 0, 0, -5184.19, 712.642, 287.4803, 0.2268928, 120, 0, 0, 0, 0, 0, 0, 0, 0); -- 46208 (Area: 5495) (Auras: )

UPDATE creature_template SET VehicleID = 1172, ScriptName = "npc_dun_morogh_sanitron_500", InhabitType = 4 WHERE entry = 46185;
UPDATE creature_template SET VehicleID = 0, minlevel = 1, maxlevel = 1, faction_A = 35, faction_H = 35, unit_flags = 33554432, InhabitType = 4 WHERE entry = 46165;
UPDATE creature_template SET VehicleID = 1173, minlevel = 1, maxlevel = 1, modelid1 = 27669, modelid2 = 0, faction_A = 35, faction_H = 35, unit_flags = 33536, unit_flags2 = 2099200 WHERE entry = 46208;

DELETE FROM creature_template_aura WHERE entry IN (46165);
INSERT INTO creature_template_aura VALUES
(46165, 85875),
(46165, 86083);

DELETE FROM vehicle_template_accessory WHERE entry IN (46208);
INSERT INTO vehicle_template_accessory VALUES
(46208, 45847, 0, 0, "S.A.F.E. Operative on cannon", 6, 10000);

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 46208;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(46208, 46598, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 46185;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(46185, 0, 0, 'Commencing decontamination sequence...', 12, 0, 100, 0, 0, 0, 'Sanitron 500 to Player'),
(46185, 1, 0, 'Decontamination complete. Standby for delivery.', 12, 0, 100, 0, 0, 0, 'Sanitron 500 to Player'),
(46185, 2, 0, 'Warning, system overload. Malfunction imminent!', 12, 0, 100, 0, 0, 0, 'Sanitron 500 to Player');

DELETE FROM creature WHERE position_x LIKE "-5163%" AND position_y LIKE "719%" AND id = 45847;
DELETE FROM creature WHERE position_x LIKE "-5164%" AND position_y LIKE "709%" AND id = 45847;
DELETE FROM creature WHERE position_x LIKE "-5184%" AND position_y LIKE "712%" AND id = 45847;
DELETE FROM creature WHERE position_x LIKE "-5183%" AND position_y LIKE "722%" AND id = 45847;

DELETE FROM gameobject WHERE id IN (205936, 205920);
SET @OGUID = (SELECT max(guid) FROM gameobject);
INSERT INTO gameobject (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(@OGUID+1, 205936, 0, 1, 1, -5165.85, 705.352, 287.397, 0, 0, 0, 0, 1, 120, 255, 1), -- 205936 (Area: 5495)
(@OGUID+2, 205936, 0, 1, 1, -5183.5, 708.241, 287.397, 0, 0, 0, 0, 1, 120, 255, 1), -- 205936 (Area: 5495)
(@OGUID+3, 205936, 0, 1, 1, -5182.61, 726.661, 287.397, 0, 0, 0, 0, 1, 120, 255, 1), -- 205936 (Area: 5495)
(@OGUID+4, 205936, 0, 1, 1, -5164.68, 724.337, 287.397, 0, 0, 0, 0, 1, 120, 255, 1), -- 205936 (Area: 5495)
(@OGUID+5, 205936, 0, 1, 1, -5165.51, 715.302, 287.397, 0, 0, 0, 0, 1, 120, 255, 1), -- 205936 (Area: 5495)
(@OGUID+6, 205936, 0, 1, 1, -5183.28, 717.561, 287.397, 0, 0, 0, 0, 1, 120, 255, 1), -- 205936 (Area: 5495)
(@OGUID+7, 205920, 0, 1, 1, -5165.49, 715.307, 293.655, 0, 0, 0, 0, 1, 120, 255, 1), -- 205920 (Area: 5495)
(@OGUID+8, 205920, 0, 1, 1, -5182.42, 726.674, 293.235, 0, 0, 0, 0, 1, 120, 255, 1), -- 205920 (Area: 5495)
(@OGUID+9, 205920, 0, 1, 1, -5183.51, 708.262, 293.769, 6.248279, 0, 0, 0, 1, 120, 255, 1), -- 205920 (Area: 5495)
(@OGUID+10, 205920, 0, 1, 1, -5165.81, 705.391, 293.648, 6.248279, 0, 0, 0, 1, 120, 255, 1), -- 205920 (Area: 5495)
(@OGUID+11, 205920, 0, 1, 1, -5164.83, 724.462, 293.71, 0, 0, 0, 0, 1, 120, 255, 1), -- 205920 (Area: 5495)
(@OGUID+12, 205920, 0, 1, 1, -5183.28, 717.571, 293.655, 0, 0, 0, 0, 1, 120, 255, 1); -- 205920 (Area: 5495)

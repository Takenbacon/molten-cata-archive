REPLACE INTO creature_template (entry, modelid1, name, subname, IconName, minlevel, maxlevel, faction_A, faction_H, npcflag, speed_walk, speed_run, mindmg, maxdmg, attackpower, dmg_multiplier, baseattacktime, unit_class, unit_flags, unit_flags2, type, InhabitType, equipment_id, flags_extra) VALUES
(54443, 38800, 'Vaultkeeper Razhid', 'Void Storage', 'Voidstorage', 85, 85, 35, 35, 536870912, 1, 1.14286, 550, 950, 36, 7, 2000, 8, 512, 2048, 7, 3, 54443, 2048),
(54472, 38800, 'Vaultkeeper Jazra', 'Void Storage', 'Voidstorage', 85, 85, 35, 35, 536870912, 1, 1.14286, 550, 950, 36, 7, 2000, 8, 512, 2048, 7, 3, 54472, 2048);

DELETE FROM creature WHERE id IN (54443, 54472);
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO creature (guid, id, map, spawnMask, phaseMask, modelid, equipment_id, position_x, position_y, position_z, orientation, spawntimesecs, spawndist, currentwaypoint, curhealth, curmana, MovementType) VALUES
(@GUID + 1, 54443, 0, 1, 1, 38800, 0, -8696.64, 841.182, 98.7685, 2.25148, 300, 0, 0, 185976, 58182, 0),
(@GUID + 2, 54472, 1, 1, 1, 38800, 0, 1725.56, -4515.26, 30.7725, 0.610865, 300, 0, 0, 185976, 58182, 0);

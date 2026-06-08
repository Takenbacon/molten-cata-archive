-- Cleanup all duplicate spawns in creature and gameobjects tables added in Psmdb-Skyfire times
-- creatures
DELETE
  `t1`
FROM
  `creature` AS `t1`
LEFT JOIN
  `creature_template` AS `t2` ON `t1`.`id` = `t2`.`entry`
WHERE
  `t2`.`entry` IS NULL;

ALTER TABLE `creature`
  ADD CONSTRAINT `fk__creature__creature_template`
  FOREIGN KEY (`id`) REFERENCES `creature_template`(`entry`);

/*SELECT
  `a`.`guid`, `a`.`position_x`, `a`.`position_y`, `a`.`position_z`,
  `b`.`guid`, `b`.`position_x`, `b`.`position_y`, `b`.`position_z`
FROM
  `creature` `a`
JOIN
  `creature` `b` ON `a`.`id` = `b`.`id`
WHERE
  ABS(`a`.`position_x` - `b`.`position_x`) <= 0.1 AND
  ABS(`a`.`position_y` - `b`.`position_y`) <= 0.1 AND
  ABS(`a`.`position_z` - `b`.`position_z`) <= 0.1 AND
  `a`.`map` = `b`.`map` AND
  `a`.`spawnMask` = `b`.`spawnMask` AND
  `a`.`phaseMask` = `b`.`phaseMask` AND
  `a`.`guid` < `b`.`guid`;*/
DELETE
  `a`
FROM
  `creature` `a`
JOIN
  `creature` `b` ON `a`.`id` = `b`.`id`
WHERE
  ABS(`a`.`position_x` - `b`.`position_x`) <= 0.1 AND
  ABS(`a`.`position_y` - `b`.`position_y`) <= 0.1 AND
  ABS(`a`.`position_z` - `b`.`position_z`) <= 0.1 AND
  `a`.`map` = `b`.`map` AND
  `a`.`spawnMask` = `b`.`spawnMask` AND
  `a`.`phaseMask` = `b`.`phaseMask` AND
  `a`.`guid` < `b`.`guid`;
-- gameobjects
DELETE
  `t1`
FROM
  `gameobject` AS `t1`
LEFT JOIN
  `gameobject_template` AS `t2` ON `t1`.`id` = `t2`.`entry`
WHERE
  `t2`.`entry` IS NULL;
  
ALTER TABLE `gameobject`
  ADD CONSTRAINT `fk__gameobject__gameobject_template`
  FOREIGN KEY (`id`) REFERENCES `gameobject_template`(`entry`);

/*SELECT
  `a`.`guid`, `a`.`position_x`, `a`.`position_y`, `a`.`position_z`,
  `b`.`guid`, `b`.`position_x`, `b`.`position_y`, `b`.`position_z`
FROM
  `gameobject` `a`
JOIN
  `gameobject` `b` ON `a`.`id` = `b`.`id`
WHERE
  ABS(`a`.`position_x` - `b`.`position_x`) <= 0.1 AND
  ABS(`a`.`position_y` - `b`.`position_y`) <= 0.1 AND
  ABS(`a`.`position_z` - `b`.`position_z`) <= 0.1 AND
  `a`.`map` = `b`.`map` AND
  `a`.`spawnMask` = `b`.`spawnMask` AND
  `a`.`phaseMask` = `b`.`phaseMask` AND
  `a`.`guid` < `b`.`guid`;*/
DELETE
  `a`
FROM
  `gameobject` `a`
JOIN
  `gameobject` `b` ON `a`.`id` = `b`.`id`
WHERE
  ABS(`a`.`position_x` - `b`.`position_x`) <= 0.1 AND
  ABS(`a`.`position_y` - `b`.`position_y`) <= 0.1 AND
  ABS(`a`.`position_z` - `b`.`position_z`) <= 0.1 AND
  `a`.`map` = `b`.`map` AND
  `a`.`spawnMask` = `b`.`spawnMask` AND
  `a`.`phaseMask` = `b`.`phaseMask` AND
  `a`.`guid` < `b`.`guid`;
	
-- removal of leftover spawns on very close position
DELETE FROM `creature` WHERE `guid` = '79664';
DELETE FROM `creature` WHERE `id` IN ('32639', '32638', '32642', '32641');
DELETE `t1`
FROM `creature_template_addon` AS `t1`
LEFT JOIN `creature_template` AS `t2`
ON `t1`.`entry` = `t2`.`entry`
WHERE `t2`.`entry` IS NULL;

ALTER TABLE `creature_template_addon`
  ADD CONSTRAINT `fk__creature_template_addon__creature_template`
    FOREIGN KEY (`entry`) REFERENCES `creature_template`(`entry`)
    ON DELETE CASCADE ON UPDATE RESTRICT;

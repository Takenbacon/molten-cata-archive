DELETE `t1`
FROM `spell_script_names` AS `t1`
JOIN `spell_script_names` AS `t2`
ON `t1`.`spell_id` = -`t2`.`spell_id`
WHERE `t1`.`spell_id` < 0;

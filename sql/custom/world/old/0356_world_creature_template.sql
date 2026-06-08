-- [SQL] [Internal] Npcs - Make 811 creatures of level higher than 83 use cataclysm base health values
UPDATE `creature_template` SET `maxlevel` = `minlevel` WHERE `maxlevel` < `minlevel`; -- 52 rows affected
UPDATE `creature_template` SET `exp` = '3' WHERE `minlevel` >= '84' OR `maxlevel` >= '84';
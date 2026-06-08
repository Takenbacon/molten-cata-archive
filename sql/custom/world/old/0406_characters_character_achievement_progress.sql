-- Update '3000 Daily quests' progress
UPDATE `character_achievement_progress` as cap1 INNER JOIN `character_achievement_progress` as cap2
ON cap1.`guid` = cap2.`guid` AND cap2.`criteria` = 4985 AND cap1.`criteria` = 16819
SET cap1.`counter` = cap2.`counter`;

-- Update '150 Rated BGs' progress
UPDATE `character_achievement_progress` as cap1 INNER JOIN `character_achievement_progress` as cap2
ON cap1.`guid` = cap2.`guid` AND cap2.`criteria` = 15293 AND cap1.`criteria` = 17546
SET cap1.`counter` = cap2.`counter`;

UPDATE `character_achievement_progress` as cap1 INNER JOIN `character_achievement_progress` as cap2
ON cap1.`guid` = cap2.`guid` AND cap2.`criteria` = 15289 AND cap1.`criteria` = 17547
SET cap1.`counter` = cap2.`counter`;

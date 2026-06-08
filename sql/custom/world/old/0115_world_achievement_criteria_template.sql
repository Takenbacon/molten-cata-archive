-- Disable by custom condition all 'Logged during X Aniversary' achievements
UPDATE `achievement_criteria_template` SET `rType1` = 19 WHERE `id` IN (9058, 11238, 12562, 16082, 17804, 18500);

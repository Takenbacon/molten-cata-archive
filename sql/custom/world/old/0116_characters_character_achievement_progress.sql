-- Remove all saved data related to 'Logged during X Aniversary' achievements
DELETE FROM `character_achievement` WHERE `achievement` IN  (2398, 3636, 4400, 5512, 5863, 6131);

DELETE FROM `character_achievement_progress` WHERE `criteria` IN (9058, 11238, 12562, 16082, 17804, 18500);

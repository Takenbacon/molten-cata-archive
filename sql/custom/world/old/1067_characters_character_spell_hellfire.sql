-- [SQL] Warlock - Old version of Hellfire (Demonology) removed (Feedback #5925)
UPDATE IGNORE `character_spell` SET `spell` = 1949 WHERE `spell` IN (1949, 85403);
DELETE FROM `character_spell` WHERE `spell` = 85403;

UPDATE IGNORE `character_action` SET `action` = 1949 WHERE `action` IN (1949, 85403) AND `type` = 0;
DELETE FROM `character_action` WHERE `action` = 85403 AND `type` = 0;
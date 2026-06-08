ALTER TABLE
  `phase_definitions`
MODIFY COLUMN
  `phasemask` INT UNSIGNED NOT NULL DEFAULT 0,
MODIFY COLUMN
  `phaseId` SMALLINT UNSIGNED NOT NULL DEFAULT 0,
MODIFY COLUMN
  `terrainswapmap` SMALLINT UNSIGNED NOT NULL DEFAULT 0,
ADD COLUMN
  `worldMapAreaId` SMALLINT UNSIGNED NOT NULL DEFAULT 0 AFTER `terrainswapmap`;

ALTER TABLE
  `spell_phase`
MODIFY COLUMN
  `phasemask` INT UNSIGNED NOT NULL DEFAULT 0,
MODIFY COLUMN
  `Id` INT UNSIGNED NOT NULL,
ADD CONSTRAINT
  `fk__spell_phase__dbc_spell`
    FOREIGN KEY (`Id`) REFERENCES `dbc_spell`(`id`)
    ON DELETE RESTRICT;

UPDATE `phase_definitions` SET `worldMapAreaId` = 683, `phaseId` = 0 WHERE `zoneId` = 616 AND `entry` = 1;

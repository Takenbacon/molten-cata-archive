DROP TABLE IF EXISTS `character_glyphs_new`;
CREATE TABLE `character_glyphs_new` (
  `guid` INT UNSIGNED NOT NULL,
  `spec` TINYINT UNSIGNED NOT NULL,
  `slot` TINYINT UNSIGNED NOT NULL,
  `glyph` INT UNSIGNED NOT NULL,
  PRIMARY KEY (`guid`, `spec`, `slot`)
) ENGINE = INNODB ROW_FORMAT = DYNAMIC;

INSERT INTO
  `character_glyphs_new`
SELECT
  `guid`, `spec`, 0, `glyph1`
FROM
  `character_glyphs`
WHERE
  `glyph1` <> 0;

INSERT INTO
  `character_glyphs_new`
SELECT
  `guid`, `spec`, 1, `glyph2`
FROM
  `character_glyphs`
WHERE
  `glyph2` <> 0;

INSERT INTO
  `character_glyphs_new`
SELECT
  `guid`, `spec`, 2, `glyph3`
FROM
  `character_glyphs`
WHERE
  `glyph3` <> 0;

INSERT INTO
  `character_glyphs_new`
SELECT
  `guid`, `spec`, 3, `glyph4`
FROM
  `character_glyphs`
WHERE
  `glyph4` <> 0;

INSERT INTO
  `character_glyphs_new`
SELECT
  `guid`, `spec`, 4, `glyph5`
FROM
  `character_glyphs`
WHERE
  `glyph5` <> 0;

INSERT INTO
  `character_glyphs_new`
SELECT
  `guid`, `spec`, 5, `glyph6`
FROM
  `character_glyphs`
WHERE
  `glyph6` <> 0;

INSERT INTO
  `character_glyphs_new`
SELECT
  `guid`, `spec`, 6, `glyph7`
FROM
  `character_glyphs`
WHERE
  `glyph7` <> 0;

INSERT INTO
  `character_glyphs_new`
SELECT
  `guid`, `spec`, 7, `glyph8`
FROM
  `character_glyphs`
WHERE
  `glyph8` <> 0;

INSERT INTO
  `character_glyphs_new`
SELECT
  `guid`, `spec`, 8, `glyph9`
FROM
  `character_glyphs`
WHERE
  `glyph9` <> 0;

DROP TABLE `character_glyphs`;
RENAME TABLE `character_glyphs_new` TO `character_glyphs`;

ALTER TABLE `character_glyphs`
  ADD CONSTRAINT `fk__character_glyphs__characters`
    FOREIGN KEY (`guid`) REFERENCES `characters`(`guid`)
    ON DELETE CASCADE;

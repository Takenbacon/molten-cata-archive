-- I know that it wipes pet data, we do not care about it at this moment
DROP TABLE IF EXISTS character_pet;

DROP TABLE IF EXISTS pet_slot;
DROP TABLE IF EXISTS pet_action_bar;
DROP TABLE IF EXISTS pet_info;

CREATE TABLE pet_info (
  id INT UNSIGNED NOT NULL,
  `owner` INT UNSIGNED NOT NULL,
  entry INT UNSIGNED NOT NULL,
  model_id INT UNSIGNED NOT NULL,
  create_spell_id INT UNSIGNED NOT NULL DEFAULT 0,
  `type` TINYINT UNSIGNED NOT NULL,
  `level` TINYINT UNSIGNED NOT NULL,
  experience INT UNSIGNED NOT NULL DEFAULT 0,
  react_state TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `name` VARCHAR(21) NOT NULL DEFAULT 'Pet',
  renamed TINYINT UNSIGNED NOT NULL DEFAULT 0,
  cur_health INT UNSIGNED NOT NULL,
  cur_mana INT UNSIGNED NOT NULL,
  save_time INT UNSIGNED NOT NULL DEFAULT 0,
  PRIMARY KEY (id),
  CONSTRAINT fk__pet_info__characters
    FOREIGN KEY (`owner`) REFERENCES characters(guid)
    ON DELETE CASCADE ON UPDATE RESTRICT
) ENGINE=INNODB ROW_FORMAT=DYNAMIC DEFAULT CHARSET=UTF8;

CREATE TABLE pet_slot (
  id INT UNSIGNED NOT NULL,
  slot TINYINT UNSIGNED NOT NULL,
  PRIMARY KEY (id),
  CONSTRAINT fk__pet_slot__pet_info
    FOREIGN KEY (id) REFERENCES pet_info(id)
    ON DELETE CASCADE ON UPDATE RESTRICT
) ENGINE=INNODB ROW_FORMAT=DYNAMIC DEFAULT CHARSET=UTF8;

CREATE TABLE pet_action_bar (
  id INT UNSIGNED NOT NULL,
  `index` TINYINT UNSIGNED NOT NULL,
  `type` TINYINT UNSIGNED NOT NULL,
  `action` INT UNSIGNED NOT NULL,
  PRIMARY KEY (id, `index`),
  CONSTRAINT fk__pet_action_bar__pet_info
    FOREIGN KEY (id) REFERENCES pet_info(id)
    ON DELETE CASCADE ON UPDATE RESTRICT
) ENGINE=INNODB ROW_FORMAT=DYNAMIC DEFAULT CHARSET=UTF8;

ALTER TABLE pet_aura
  ADD CONSTRAINT fk__pet_aura__pet_info
    FOREIGN KEY (guid) REFERENCES pet_info(id)
    ON DELETE CASCADE ON UPDATE RESTRICT;

ALTER TABLE pet_spell
  ADD CONSTRAINT fk__pet_spell__pet_info
    FOREIGN KEY (guid) REFERENCES pet_info(id)
    ON DELETE CASCADE ON UPDATE RESTRICT;

ALTER TABLE pet_spell_cooldown
  ADD CONSTRAINT fk__pet_spell_cooldown__pet_info
    FOREIGN KEY (guid) REFERENCES pet_info(id)
    ON DELETE CASCADE ON UPDATE RESTRICT;

ALTER TABLE character_pet_declinedname
  RENAME TO pet_declined_name;

ALTER TABLE pet_declined_name
  DROP COLUMN `owner`,
  ADD CONSTRAINT fk__pet_declined_name__pet_info
    FOREIGN KEY (id) REFERENCES pet_info(id)
    ON DELETE CASCADE ON UPDATE RESTRICT;

ALTER TABLE characters
  DROP COLUMN guildid,
  DROP COLUMN stable_slots,
  ADD COLUMN current_pet_id INT UNSIGNED DEFAULT NULL AFTER extra_flags,
  ADD CONSTRAINT fk__characters__pet_info
    FOREIGN KEY (current_pet_id) REFERENCES pet_info(id)
    ON DELETE SET NULL ON UPDATE RESTRICT;

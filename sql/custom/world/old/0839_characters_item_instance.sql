CREATE TABLE item_instance_charges (
  guid INT UNSIGNED NOT NULL,
  `offset` TINYINT UNSIGNED NOT NULL,
  `value` INT NOT NULL,
  PRIMARY KEY (guid, `offset`),
  CONSTRAINT fk__item_instance_charges__item_instance
    FOREIGN KEY (guid) REFERENCES item_instance(guid)
    ON DELETE CASCADE ON UPDATE RESTRICT
) ENGINE = INNODB DEFAULT CHARSET = utf8;

CREATE TABLE item_instance_enchants (
  guid INT UNSIGNED NOT NULL,
  `offset` TINYINT UNSIGNED NOT NULL,
  `value` INT UNSIGNED NOT NULL,
  PRIMARY KEY (guid, `offset`),
  CONSTRAINT fk__item_instance_enchants__item_instance
    FOREIGN KEY (guid) REFERENCES item_instance(guid)
    ON DELETE CASCADE ON UPDATE RESTRICT
) ENGINE = INNODB DEFAULT CHARSET = utf8;

DELIMITER ;;

CREATE PROCEDURE item_instance_charges_convert()
  DETERMINISTIC
  MODIFIES SQL DATA
  SQL SECURITY INVOKER
BEGIN
  DECLARE l_guid INT UNSIGNED;  
  DECLARE l_charges TINYTEXT;
  DECLARE l_enchants TEXT;

  DECLARE l_charge_value INT;
  DECLARE l_enchant_value INT UNSIGNED;
  DECLARE l_loop_index INT;

  DECLARE l_done BOOLEAN DEFAULT FALSE;

  DECLARE l_cursor CURSOR FOR SELECT ii.guid, ii.charges, ii.enchantments FROM item_instance AS ii;

  DECLARE CONTINUE HANDLER FOR NOT FOUND SET l_done = TRUE;

  OPEN l_cursor;

  REPEAT
    FETCH l_cursor INTO l_guid, l_charges, l_enchants;
    IF NOT l_done THEN
      -- move item_instance.charges blob to item_instance_charges
      SET l_loop_index = -6;
      WHILE l_loop_index <> -1 DO
        SELECT CAST(SUBSTRING_INDEX(SUBSTRING_INDEX(l_charges, ' ', l_loop_index), ' ', 1) AS SIGNED) INTO l_charge_value;
        IF l_charge_value <> 0 THEN
          INSERT INTO item_instance_charges (guid, `offset`, `value`) VALUES (l_guid, 6 + l_loop_index, l_charge_value);
        END IF;
        SET l_loop_index = l_loop_index + 1;
      END WHILE;
      -- move item_instance.enchantments blob to item_instance_enchants
      SET l_loop_index = -46;
      WHILE l_loop_index <> -1 DO
        SELECT CAST(SUBSTRING_INDEX(SUBSTRING_INDEX(l_enchants, ' ', l_loop_index), ' ', 1) AS UNSIGNED) INTO l_enchant_value;
        IF l_enchant_value <> 0 THEN
          INSERT INTO item_instance_enchants (guid, `offset`, `value`) VALUES (l_guid, 46 + l_loop_index, l_enchant_value);
        END IF;
        SET l_loop_index = l_loop_index + 1;
      END WHILE;
    END IF;
  UNTIL l_done END REPEAT;

  CLOSE l_cursor;
END;;

DELIMITER ;

CALL item_instance_charges_convert();
DROP PROCEDURE item_instance_charges_convert;

ALTER TABLE item_instance
  DROP COLUMN charges,
  DROP COLUMN enchantments;

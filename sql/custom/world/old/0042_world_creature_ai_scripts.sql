DELETE t1
FROM creature_ai_scripts AS t1
LEFT JOIN creature_template AS t2
ON t1.creature_id = t2.entry
WHERE t2.entry IS NULL;

ALTER TABLE creature_ai_scripts
  MODIFY COLUMN creature_id MEDIUMINT UNSIGNED NOT NULL,
  ADD CONSTRAINT fk__creature_ai_scripts__creature_template
    FOREIGN KEY (creature_id) REFERENCES creature_template(entry)
    ON DELETE CASCADE ON UPDATE RESTRICT;

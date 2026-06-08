ALTER TABLE `pet_aura`
  DROP FOREIGN KEY `fk__pet_aura__pet_info`,
  DROP PRIMARY KEY;

ALTER TABLE `pet_aura`
  CHANGE COLUMN `guid` `id` INT UNSIGNED NOT NULL,
  ADD PRIMARY KEY (`id`, `spell`, `effect_mask`),
  ADD CONSTRAINT `fk__pet_aura__pet_info` FOREIGN KEY (`id`) REFERENCES `pet_info` (`id`) ON DELETE CASCADE;

ALTER TABLE `pet_spell`
  DROP FOREIGN KEY `fk__pet_spell__pet_info`,
  DROP PRIMARY KEY;

ALTER TABLE `pet_spell`
  CHANGE COLUMN `guid` `id` INT UNSIGNED NOT NULL,
  ADD PRIMARY KEY (`id`, `spell`),
  ADD CONSTRAINT `fk__pet_spell__pet_info` FOREIGN KEY (`id`) REFERENCES `pet_info` (`id`) ON DELETE CASCADE;

ALTER TABLE `pet_spell_cooldown`
  DROP FOREIGN KEY `fk__pet_spell_cooldown__pet_info`,
  DROP PRIMARY KEY;

ALTER TABLE `pet_spell_cooldown`
  CHANGE COLUMN `guid` `id` INT UNSIGNED NOT NULL,
  ADD PRIMARY KEY (`id`, `spell`),
  ADD CONSTRAINT `fk__pet_spell_cooldown__pet_info` FOREIGN KEY (`id`) REFERENCES `pet_info` (`id`) ON DELETE CASCADE;

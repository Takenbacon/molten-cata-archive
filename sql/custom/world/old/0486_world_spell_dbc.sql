DELETE FROM `spell_dbc` WHERE `id` = 300001;
INSERT INTO `spell_dbc` (`id`, `attributes`, `durationIndex`, `rangeIndex`, `spellAuraOptionsId`)
VALUES
  (300001, 0x40, 21, 1, 669);

DELETE FROM `spelleffect_dbc` WHERE `id` IN (300006, 300007);
INSERT INTO `spelleffect_dbc` (`id`, `effect`, `effectApplyAuraName`, `effectBasePoints`, `effectMiscValue`, `effectImplicitTargetA`, `effectIndex`, `effectSpellId`)
VALUES
  (300006, 6, 87, 10, 127, 1, 0, 300001),
  (300007, 6, 118, -10, 127, 1, 1, 300001);

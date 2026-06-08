-- [SQL] [Kysio's report] Items - Vicious Gladiator's Plate Gauntlets on Captain Dirgehammer will now require the correct class gloves to buy
-- [SQL] [9685] [Implex's report] Items - Vicious Gladiator's Spellblade on Captain Dirgehammer price corrected
UPDATE `npc_vendor` SET `ExtendedCost` = '3163' WHERE `item` = '60419';
UPDATE `npc_vendor` SET `ExtendedCost` = '3549' WHERE `item` = '61329';
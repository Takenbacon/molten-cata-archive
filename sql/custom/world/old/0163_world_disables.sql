-- [SQL] Mana Tide Totem and Fel Intelligence spells disabled until fixed
DELETE FROM `disables` WHERE `sourceType` = 0 AND `entry` IN (16190, 54424);
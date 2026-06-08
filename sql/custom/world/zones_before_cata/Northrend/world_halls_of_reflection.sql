DELETE FROM `creature` WHERE `id` = 36723;

/*---------------------------------------------------------------------------------------------------------------*/
/*                                                Creatures Loot                                                 */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM `creature_loot_template` WHERE `entry` IN
(
    38112,38113,38599,38603,37158
);
INSERT INTO `creature_loot_template` (`Entry`,`Item`,`Reference`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
(38112, 1, 35053, 100, 0, 1, 1, 2, 2, "Falric"),
(38112, 43228, 0, 100, 0, 1, 0, 1, 1, "Stone Keeper's Shard Loot Normal"),
(38112, 47241, 0, 100, 0, 1, 0, 1, 1, "Falric"),
(38113, 1, 35054, 100, 0, 1, 1, 2, 2, "Marwyn"),
(38113, 43228, 0, 100, 0, 1, 0, 1, 1, "Stone Keeper's Shard Loot Normal"),
(38113, 47241, 0, 100, 0, 1, 0, 1, 1, "Marwyn"),
(38599, 1, 35055, 100, 0, 1, 1, 2, 2, "Falric (HC)"),
(38599, 43228, 0, 100, 0, 1, 0, 4, 4, "Stone Keeper's Shard Loot Heroic"),
(38599, 47241, 0, 100, 0, 1, 0, 1, 1, "Falric (HC)"),
(38603, 1, 35056, 100, 0, 1, 1, 2, 2, "Marwyn (HC)"),
(38603, 43228, 0, 100, 0, 1, 0, 4, 4, "Stone Keeper's Shard Loot Heroic"),
(38603, 47241, 0, 100, 0, 1, 0, 1, 1, "Marwyn (HC)"),
(37158, 50254, 0, 100, 1, 1, 0, 1, 1, "Quel'Delar (HC)");

DELETE FROM `gameobject_loot_template` WHERE `entry` IN
(
    27985, 27993
);
INSERT INTO `gameobject_loot_template` (`Entry`,`Item`,`Reference`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
(27985, 1, 35091, 100, 0, 1, 0, 2, 2, "Wrath of the Lich King"),
(27985, 43228, 0, 100, 0, 1, 0, 1, 1, "Stone Keeper's Shard Loot Normal"),
(27985, 47241, 0, 100, 0, 1, 0, 1, 1, "Wrath of the Lich King"),
(27993, 1, 35092, 100, 0, 1, 0, 2, 2, "Wrath of the Lich King (HC)"),
(27993, 43102, 0, 85, 0, 1, 0, 1, 1, "Wrath of the Lich King (HC)"),
(27993, 47241, 0, 100, 0, 1, 0, 1, 1, "Wrath of the Lich King (HC)"),
(27993, 43228, 0, 100, 0, 1, 0, 4, 4, "Stone Keeper's Shard Loot Heroic");

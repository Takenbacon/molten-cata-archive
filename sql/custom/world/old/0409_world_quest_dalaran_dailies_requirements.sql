-- [SQL] Daily Quests - Dalaran: The Ghostfish, Jewel Of The Sewers, Blood Is Thicker, Dangerously Delicious, Disarmed! and The Secret to Perfect Kimchi will now require 350 Fishing skill
-- [SQL] [9929] Daily Quests - Dalaran: Remembering the Ancestors, Back to Basics, Ribs for the Sentinels, Spice Bread Aplenty, Cheese for Glowergold, Convention at the Legerdemain, Infused Mushroom Meatloaf, Mustard Dogs!, Sewer Stew will now require 350 Cooking skill
UPDATE `quest_template` SET `RequiredSkillPoints` = 350 WHERE `RequiredSkillId` IN (185, 356) AND `RequiredSkillPoints` IN (1, 425) AND `Id` IN (SELECT `quest` FROM `creature_questrelation` WHERE `id` IN (4210, 28742, 28705, 29631));
-- [SQL] [Implex' report] [10937] Quests - 10 Dalaran Cooking quests hotfixed
UPDATE `quest_template` SET `ExclusiveGroup` = 0 WHERE `ExclusiveGroup` IN (13100, 13104, 13112);
-- [SQL] [Blue's report] Quests - Dalaran Cooking and Fishing quests money reward corrected
UPDATE `quest_template` SET `RewardOrRequiredMoney` = 71000 AND `RewardMoneyMaxLevel` = 124050 WHERE `Id` IN (9324, 9325, 9326, 9330, 9331, 9332, 11933, 11935, 13100, 13101, 13102, 13103, 13107, 13112, 13113, 13114, 13115, 13116, 25347, 25417);
-- [SQL] Cooking and Fishing Daily Quests in Stormwind, Ironforge, Darnassus, Orgrimmar, Thunder Bluff and Undercity requirements have been corrected
UPDATE `quest_template` SET `ExclusiveGroup` = 0, `RequiredSkillPoints` = 1 WHERE `Id` IN (26190, 26183, 26153, 26192, 26177, 29351, 29352, 29353, 29355, 29356, 29313, 29314, 29316, 29318, 29357, 26220, 26233, 26226, 26235, 26227, 29315, 29332, 29333, 29334,
29360, 29358, 29362, 29363, 29364, 29365, 26488, 26420, 26536, 26442, 26414, 29342, 29343, 29344, 29347, 29350, 29321, 29323, 29324, 29325, 29359, 26588, 26556, 26572, 26557, 26543, 29317, 29319, 29320, 29322, 29361, 29345, 29346, 29348, 29349, 29354);
-- [SQL] Jewelcrafting Daily Quests - Nibbler! No!, A Present for Lila, Ogrezonians in the mood (Both Factions) will now be available and require 475 Jewelcrafting skill
UPDATE `quest_template` SET `ExclusiveGroup` = 0, `RequiredSkillId` = 755, `RequiredSkillPoints` = 475 WHERE `Id` IN (25154, 25156, 25105, 25155, 25157, 25160, 25162, 25158, 25161, 25159);
UPDATE `quest_template` SET `Title` = "Nibbler! No!" WHERE `Id` IN (25105, 25158);
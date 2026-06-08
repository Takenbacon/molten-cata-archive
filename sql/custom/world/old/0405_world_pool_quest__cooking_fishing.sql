-- Quests - Only one from Stormwind, Ironforge and Darnassus Cooking or Fishing dailies will available each day
-- Quests - Only one from Orgrimmar, Thunder Bluff and Undercity Cooking or Fishing dailies will available each day
SET @POOL_ID := 541;
DELETE FROM `pool_quest` WHERE `entry` IN (26190, 26183, 26153, 26192, 26177, 29351, 29352, 29353, 29355, 29356, 29313, 29314, 29316, 29318, 29357, 26220, 26233, 26226, 26235, 26227, 29315, 29332, 29333, 29334, 29360, 29358, 29362, 29363, 29364, 29365);
/*INSERT INTO `pool_quest` (`entry`, `pool_entry`, `description`) VALUES
(26190, @POOL_ID+0, "A Fisherman's Feast"), -- Cooking Alliance pool - Stormwind
(26183, @POOL_ID+0, "The King's Cider"),
(26153, @POOL_ID+0, "Penny's Pumpkin Pancakes"),
(26192, @POOL_ID+0, "Orphans Like Cookies Too!"),
(26177, @POOL_ID+0, "Feeling Crabby?"),
(29351, @POOL_ID+0, "A Round for the Guards"), -- Ironforge
(29352, @POOL_ID+0, "A Fowl Shortage"),
(29353, @POOL_ID+0, "Keepin the Haggis Flowin"),
(29355, @POOL_ID+0, "Cant Get Enough Spice Bread"),
(29356, @POOL_ID+0, "I Need to Cask a Favor"),
(29313, @POOL_ID+0, "The Secret to Perfect Kimchi"), -- Darnassus
(29314, @POOL_ID+0, "Remembering the Ancestors"),
(29316, @POOL_ID+0, "Back to Basics"),
(29318, @POOL_ID+0, "Ribs for the Sentinels"),
(29357, @POOL_ID+0, "Spice Bread Aplenty"),
(26220, @POOL_ID+1, "Everything Is Better with Bacon"), -- Cooking Horde pool - Orgrimmar
(26233, @POOL_ID+1, "Stealing From Our Own"),
(26226, @POOL_ID+1, "Crawfish Creole"),
(26235, @POOL_ID+1, "Even Thieves Get Hungry"),
(26227, @POOL_ID+1, "Careful, This Fruit Bites Back"),
(29315, @POOL_ID+1, "Fungus Among Us"), -- Undercity
(29332, @POOL_ID+1, "Lily, Oh Lily"),
(29333, @POOL_ID+1, "Escargot A Go-Go"),
(29334, @POOL_ID+1, "Roach Coach"),
(29360, @POOL_ID+1, "Would You Like Some Flies With That?"),
(29358, @POOL_ID+1, "Pining for Nuts"), -- Thunder Bluff 
(29362, @POOL_ID+1, '"Magic" Mushrooms'),
(29363, @POOL_ID+1, "Mulgore Spice Bread"),
(29364, @POOL_ID+1, "Corn Mash"),
(29365, @POOL_ID+1, "Perfectly Picked Portions");*/
DELETE FROM `pool_quest` WHERE `entry` IN (26488, 26420, 26536, 26442, 26414, 29342, 29343, 29344, 29347, 29350, 29321, 29323, 29324, 29325, 29359, 26588, 26556, 26572, 26557, 26543, 29317, 29319, 29320, 29322, 29361, 29345, 29346, 29348, 29349, 29354);
/*INSERT INTO `pool_quest` (`entry`, `pool_entry`, `description`) VALUES
(26488, @POOL_ID+2, "Big Gulp"), -- Fishing Alliance pool - Stormwind
(26420, @POOL_ID+2, "Diggin' For Worms"),
(26536, @POOL_ID+2, "Thunder Falls"),
(26442, @POOL_ID+2, "Rock Lobster"),
(26414, @POOL_ID+2, "Hitting a Walleye"),
(29342, @POOL_ID+2, "Cold Water Fishing"), -- Ironforge
(29343, @POOL_ID+2, "One fer the Ages"),
(29344, @POOL_ID+2, "Fish fer Squirky"),
(29347, @POOL_ID+2, "Live Bait"),
(29350, @POOL_ID+2, "The Gnomish Bait-o-Matic"),
(29321, @POOL_ID+2, "Happy as a Clam Digger"), -- Darnassus
(29323, @POOL_ID+2, "Stocking Up"),
(29324, @POOL_ID+2, "The Sisters Pendant"),
(29325, @POOL_ID+2, "A Slippery Snack"),
(29359, @POOL_ID+2, "An Old Favorite"),
(26588, @POOL_ID+3, "A Furious Catch"), -- Fishing Horde pool - Orgrimmar
(26556, @POOL_ID+3, "No Dumping Allowed"),
(26572, @POOL_ID+3, "A Golden Opportunity"),
(26557, @POOL_ID+3, "A Staggering Effort"),
(26543, @POOL_ID+3, "Clammy Hands"),
(29317, @POOL_ID+3, "Fish Head"), -- Undercity
(29319, @POOL_ID+3, "Tadpole Terror"),
(29320, @POOL_ID+3, "Like Pike?"),
(29322, @POOL_ID+3, "Time for Slime"),
(29361, @POOL_ID+3, "Moat Monster!"),
(29345, @POOL_ID+3, "Pond Predators"), -- Thunder Bluff
(29346, @POOL_ID+3, "The Rings the Thing"),
(29348, @POOL_ID+3, "The Race to Restock"),
(29349, @POOL_ID+3, "Craving Crayfish"),
(29354, @POOL_ID+3, "Shiny Baubles");*/
DELETE FROM `pool_template` WHERE `entry` BETWEEN @POOL_ID+0 AND @POOL_ID+3 OR `entry` BETWEEN @POOL_ID+6 AND @POOL_ID+13;
/*INSERT INTO `pool_template` (`entry`, `max_limit`, `description`) VALUES
(@POOL_ID+0, 1, "Cata Cooking Dailies - Alliance"),
(@POOL_ID+1, 1, "Cata Cooking Dailies - Horde"),
(@POOL_ID+2, 1, "Cata Fishing Dailies - Alliance"),
(@POOL_ID+3, 1, "Cata Fishing Dailies - Horde");*/
-- [SQL] Cooking and Fishing Daily Quests in Stormwind, Ironforge, Darnassus, Orgrimmar, Thunder Bluff and Undercity requirements have been corrected
UPDATE `quest_template` SET `ExclusiveGroup` = 26183, `RequiredSkillPoints` = 1 WHERE `Id` IN (26183, 26190, 26153, 26192, 26177, 29351, 29352, 29353, 29355, 29356, 29313, 29314, 29316, 29318, 29357); -- Azeroth Cooking Alliance
UPDATE `quest_template` SET `ExclusiveGroup` = 26235, `RequiredSkillPoints` = 1 WHERE `Id` IN (26235, 26220, 26233, 26226, 26227, 29315, 29332, 29333, 29334, 29360, 29358, 29362, 29363, 29364, 29365); -- Azeroth Cooking Horde
UPDATE `quest_template` SET `ExclusiveGroup` = 26488, `RequiredSkillPoints` = 1 WHERE `Id` IN (26488, 26420, 26536, 26442, 26414, 29342, 29343, 29344, 29347, 29350, 29321, 29323, 29324, 29325, 29359); -- Azeroth Fishing Alliance
UPDATE `quest_template` SET `ExclusiveGroup` = 26572, `RequiredSkillPoints` = 1 WHERE `Id` IN (26572, 26588, 26556, 26557, 26543, 29317, 29319, 29320, 29322, 29361, 29345, 29346, 29348, 29349, 29354); -- Azeroth Fishing Horde
ALTER TABLE `creature`
    ADD COLUMN `flags_extra` int(10) unsigned NOT NULL DEFAULT '0' AFTER `dynamicflags`;

ALTER TABLE `creature_model_info`
CHANGE `modelid` `DisplayID` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
CHANGE `bounding_radius` `BoundingRadius` FLOAT NOT NULL DEFAULT '0',
CHANGE `combat_reach` `CombatReach` FLOAT NOT NULL DEFAULT '0',
CHANGE `gender` `Gender` TINYINT(3) UNSIGNED NOT NULL DEFAULT '2',
CHANGE `modelid_other_gender` `DisplayID_Other_Gender` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0';

ALTER TABLE `gameobject`
    ADD COLUMN `VerifiedBuild` smallint(5) DEFAULT '0';
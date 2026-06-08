-- [SQL] [Slava's report] Npcs - Xavier the Hunstman training gossip text will be only visible to hunters
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 11109;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 11109, 17266, 0, 15, 4, 0, 0, 0, 0, "", "Show gossip option if player is a Hunter"),
(15, 11109, 15461, 0, 15, 4, 0, 0, 1, 0, "", "Show gossip option if player is not a Hunter");
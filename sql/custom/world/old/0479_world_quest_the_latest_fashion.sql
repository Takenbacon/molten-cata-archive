-- [SQL] [Implex report] [9949] Quests - The Latest Fashion! (both factions) scripted
UPDATE `quest_template` SET `RequiredSkillPoints` = 475, `WDBVerified` = 15595 WHERE `Id` IN (25159, 25157);
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` IN (73667, 73619);
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(73667, 73619, 0, "Stardust No. 2 - Stardust"),
(73619, 94040, 0, "Stardust - Quest Kill Credit (DND)");
DELETE FROM `conditions` WHERE `SourceEntry` = 73667 AND `SourceTypeOrReferenceId` = 17;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(17, 0, 73667, 0, 0, 1, 1, 73619, 0, 0, 1, 0, "", "Forbid Stardust No. 2 if Stardust already present");
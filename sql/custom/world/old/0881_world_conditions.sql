-- [SQL] [Internal] [Feeds's report] Exploits - Spell: Dryad Spear targets added
DELETE FROM `conditions` WHERE `SourceEntry` = 62599 AND `SourceTypeOrReferenceId` IN (13, 17);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 62599, 0, 0, 31, 0, 3, 32869, 0, 0, 0, 0, "", "Dryad Spear targets Sheya Stormweaver"),
(17, 0, 62599, 0, 1, 31, 0, 3, 32868, 0, 0, 0, 0, "", "Dryad Spear targets Lorenth Thundercall");

-- [SQL] [Internal] [Kysio's report] Exploits - Rina's Diminution Powder will now target Dire Wolf
DELETE FROM `conditions` WHERE `SourceEntry` = 36310 AND `SourceTypeOrReferenceId` IN (13, 17);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 36310, 0, 0, 31, 1, 3, 20058, 0, 0, 0, 0, "", "Rina's Diminution Powder targets Bloodmaul Dire Wolf");

-- [SQL] [Internal] [Kysio's report] Exploits - Spell: Quest - Sunwell Daily - Ship Bombing Run Bomb targets added
DELETE FROM `conditions` WHERE `SourceEntry` = 45115 AND `SourceTypeOrReferenceId` IN (13, 17);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 45115, 0, 0, 31, 0, 3, 25090, 0, 0, 0, 0, "", "Quest - Sunwell Daily - Ship Bombing Run Bomb targets Sin'Loren Credit"),
(13, 1, 45115, 0, 1, 31, 0, 3, 25091, 0, 0, 0, 0, "", "Quest - Sunwell Daily - Ship Bombing Run Bomb targets Bloodoath Credit"),
(13, 1, 45115, 0, 2, 31, 0, 3, 25092, 0, 0, 0, 0, "", "Quest - Sunwell Daily - Ship Bombing Run Bomb targets Dawnchaser Credit");

-- [SQL] [Internal] [Kysio's report] Exploits - Arcane Chains will now target Beryl Sorcerer
-- [SQL] [Internal] [Kysio's report] Exploits - Call Withered Ent will now target a dead Darkscale Scout
-- [SQL] [Internal] [Kysio's report] Exploits - Leech Infestation will now target Rejuvenated Thunder Lizard
DELETE FROM `conditions` WHERE `SourceEntry` IN (45611, 64306, 68290) AND `SourceTypeOrReferenceId` IN (13, 17);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 45611, 0, 0, 31, 1, 3, 25316, 0, 0, 0, 0, "", "Arcane Chains targets Beryl Sorcerer"),
(13, 1, 64306, 0, 0, 31, 0, 3, 33206, 0, 0, 0, 0, "", "Call Withered Ent targets dead Darkscale Scout"),
(13, 1, 64306, 0, 0, 36, 1, 0, 0, 0, 1, 0, 0, "", "Call Withered Ent targets dead Darkscale Scout"),
(17, 0, 68290, 0, 0, 31, 0, 3, 35412, 0, 0, 0, 0, "", "Leech Infestation targets Rejuvenated Thunder Lizard");
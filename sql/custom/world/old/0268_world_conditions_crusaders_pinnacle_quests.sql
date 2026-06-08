-- [SQL] [494] Loremaster Quests - Death Knight: The Restless Dead, The Purging Of Scourgeholme, The Scourgestone, The Stone That Started A Revolution, It Could Kill Us All, The Air Stands Still are now accessible and possible to complete
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN ('19', '20') AND `SourceEntry` IN ('13110', '13118', '13122', '13125', '13130', '13135');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
('19','0','13110','0','8','13104','0','0','0','','Accepting The Restless Dead requires Once More Unto The Breach, Hero (DK only) to be rewarded'),
('19','0','13110','1','8','13105','0','0','0','','Accepting The Restless Dead requires Once More Unto The Breach, Hero (Non-DK) to be rewarded'),
('19','0','13118','0','8','13104','0','0','0','','Accepting The Purging Of Scourgeholme requires Once More Unto The Breach, Hero (DK only) to be rewarded'),
('19','0','13118','1','8','13105','0','0','0','','Accepting The Purging Of Scourgeholme requires Once More Unto The Breach, Hero (Non-DK) to be rewarded'),
('19','0','13122','0','8','13104','0','0','0','','Accepting The Scourgestone requires Once More Unto The Breach, Hero (DK only) to be rewarded'),
('19','0','13122','1','8','13105','0','0','0','','Accepting The Scourgestone requires Once More Unto The Breach, Hero (Non-DK) to be rewarded'),
('19','0','13130','0','8','13104','0','0','0','','Accepting The Stone That Started A Revolution requires Once More Unto The Breach, Hero (DK only) to be rewarded'),
('19','0','13130','1','8','13105','0','0','0','','Accepting The Stone That Started A Revolution requires Once More Unto The Breach, Hero (Non-DK) to be rewarded'),
('19','0','13135','0','8','13104','0','0','0','','Accepting It Could Kill Us All requires Once More Unto The Breach, Hero (DK only) to be rewarded'),
('19','0','13135','1','8','13105','0','0','0','','Accepting It Could Kill Us All requires Once More Unto The Breach, Hero (Non-DK) to be rewarded'),
('20','0','13110','0','8','13104','0','0','0','','Quest mark for The Restless Dead requires Once More Unto The Breach, Hero (DK only) to be rewarded'),
('20','0','13110','1','8','13105','0','0','0','','Quest mark for The Restless Dead requires Once More Unto The Breach, Hero (Non-DK) to be rewarded'),
('20','0','13118','0','8','13104','0','0','0','','Quest mark for The Purging Of Scourgeholme requires Once More Unto The Breach, Hero (DK only) to be rewarded'),
('20','0','13118','1','8','13105','0','0','0','','Quest mark for The Purging Of Scourgeholme requires Once More Unto The Breach, Hero (Non-DK) to be rewarded'),
('20','0','13122','0','8','13104','0','0','0','','Quest mark for The Scourgestone requires Once More Unto The Breach, Hero (DK only) to be rewarded'),
('20','0','13122','1','8','13105','0','0','0','','Quest mark for The Scourgestone requires Once More Unto The Breach, Hero (Non-DK) to be rewarded'),
('20','0','13125','0','8','13110','0','0','0','','Quest mark for The Air Stands Still requires The Restless Dead to be rewarded'),
('20','0','13125','0','8','13118','0','0','0','','Quest mark for The Air Stands Still requires The Purging Of Scourgeholme to be rewarded'),
('20','0','13130','0','8','13104','0','0','0','','Quest mark for The Stone That Started A Revolution requires Once More Unto The Breach, Hero (DK only) to be rewarded'),
('20','0','13130','1','8','13105','0','0','0','','Quest mark for The Stone That Started A Revolution requires Once More Unto The Breach, Hero (Non-DK) to be rewarded'),
('20','0','13135','0','8','13104','0','0','0','','Quest mark for It Could Kill Us All requires Once More Unto The Breach, Hero (DK only) to be rewarded'),
('20','0','13135','1','8','13105','0','0','0','','Quest mark for It Could Kill Us All requires Once More Unto The Breach, Hero (Non-DK) to be rewarded');
UPDATE `quest_template` SET `PrevQuestId` = '0', `NextQuestId` = '13139' WHERE `entry` IN ('13110', '13125', '13130', '13135');
UPDATE `quest_template` SET `PrevQuestId` = '0', `NextQuestId` = '13125' WHERE `entry` IN ('13118', '13122');
-- Quests - Once More Unto The Breach, Hero class requirements corrected
UPDATE `quest_template` SET `SkillOrClassMask` = '-1503' WHERE `entry` = '13104';
UPDATE `quest_template` SET `SkillOrClassMask` = '-32', `RequiredRaces` = '0' WHERE `entry` = '13105';
-- slight modification required for cata structure compatibility of this sql
UPDATE `quest_template` SET `PrevQuestId` = '0', `NextQuestId` = '13139' WHERE `Id` IN ('13110', '13125', '13130', '13135');
UPDATE `quest_template` SET `PrevQuestId` = '0', `NextQuestId` = '13125' WHERE `Id` IN ('13118', '13122');
UPDATE `quest_template` SET `RequiredClasses` = '1503' WHERE `Id` = '13104';
UPDATE `quest_template` SET `RequiredClasses` = '32', `RequiredRaces` = '0' WHERE `Id` = '13105';
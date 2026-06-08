DELETE FROM smart_scripts WHERE entryorguid IN (6735, 6746);
UPDATE `creature_template` SET `AIName`='' WHERE `entry` IN (6735, 6746);

DELETE FROM `quest_template_addon` WHERE `Id` IN(8357, 8360);
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`) VALUES
('8357', '39361', '1'),
('8360', '39361', '1');

-- Remove AIName for AOEAI / NullAI / AggressorAI creatures that have ScriptName
UPDATE creature_template set AIName = '' WHERE (AIName = 'AOEAI' OR AIName = 'NullAI' OR AIName = 'AggressorAI') AND ScriptName <> '';

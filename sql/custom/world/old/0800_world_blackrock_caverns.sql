
DELETE FROM conditions WHERE SourceTypeOrReferenceId = 13 AND SourceEntry IN (93454, 75677, 93499);
INSERT INTO conditions (SourceTypeOrReferenceId, SourceGroup, SourceEntry, SourceId, ElseGroup, ConditionTypeOrReference, ConditionTarget, ConditionValue1, ConditionValue2, ConditionValue3, NegativeCondition , ErrorTextId, ScriptName, Comment) VALUES
(13, 2, 93454, 0, 0, 31, 0, 3, 50376, 0, 0, 0, '', 'BRC: The Skullcracker - target Angered Earth'),
(13, 1, 93499, 0, 0, 31, 0, 4, 0, 0, 0, 0, '', 'BRC: Bound Flames - target players'),
(13, 1, 75677, 0, 0, 31, 0, 3, 39842, 0, 0, 0, '', 'BRC: Nether Beam - target stalker');

UPDATE creature_template SET InhabitType = 4, ScriptName = 'npc_zealot_trigger' WHERE entry = 39842; -- stalker
UPDATE creature_template SET mechanic_immune_mask = mechanic_immune_mask & ~0x40 WHERE entry IN (40817, 40818);

DELETE FROM creature_text WHERE entry = 49476;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(49476, 0, 0, 'RAZ, NOOOOOOOOOOO!!!!', 14, 0, 100, 0, 0, 18902, 'Finkle Einhorn');

UPDATE creature_template SET mechanic_immune_mask = mechanic_immune_mask & ~0x02000000 WHERE entry IN (39679, 39680); -- Corla interrupt immunity

UPDATE creature_template SET ScriptName = 'npc_corla_zealot' WHERE entry = 50284;
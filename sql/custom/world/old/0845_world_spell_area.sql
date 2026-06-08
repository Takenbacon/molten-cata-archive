-- [SQL] [Kysio's report] Exploits: Quests - Banish the Demons: Banishing Crystal will be only usable in Forge Camp: Terror and Forge Camp: Wrath
DELETE FROM `conditions` WHERE `SourceEntry` = 40817 AND `SourceTypeOrReferenceId` IN (13, 17);
DELETE FROM `spell_area` WHERE `spell` = 40817; -- Summon Banishing Portal
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`) VALUES
(40817, 3784, 0, 0, 0, 0, 2, 0), -- Forge Camp: Terror
(40817, 3785, 0, 0, 0, 0, 2, 0); -- Forge Camp: Wrath
DELETE FROM creature_loot_template WHERE entry IN (15952, 16060);
INSERT INTO creature_loot_template (entry, item, Chance, lootmode, groupid, mincount, maxcount) VALUES
-- Maexxna
(15952, 39221, 0, 1, 1, 1, 1), -- Wraith Spear
(15952, 39224, 0, 1, 1, 1, 1), -- Leggings of Discord
(15952, 39225, 0, 1, 1, 1, 1), -- Cloak of Armed Strife
(15952, 39226, 0, 1, 1, 1, 1), -- Maexxna's Femur
(15952, 39228, 0, 1, 1, 1, 1), -- Web Cocoon Grips
(15952, 39229, 0, 1, 2, 1, 1), -- Embrace of the Spider
(15952, 39230, 0, 1, 2, 1, 1), -- Spaulders of the Monstrosity
(15952, 39231, 0, 1, 2, 1, 1), -- Timeworn Silken Band
(15952, 39232, 0, 1, 2, 1, 1), -- Pendant of Lost Vocations
(15952, 39233, 0, 1, 2, 1, 1), -- Aegis of Damnation
-- Gothik
(16060, 39344, 0, 1, 1, 1, 1), -- Slayer of the Lifeless
(16060, 39345, 0, 1, 1, 1, 1), -- Girdle of the Ascended Phantom
(16060, 39369, 0, 1, 1, 1, 1), -- Sabatons of Deathlike Gloom
(16060, 39379, 0, 1, 1, 1, 1), -- Spectral Rider's Girdle
(16060, 39386, 0, 1, 1, 1, 1), -- Tunic of Dislocation
(16060, 39388, 0, 1, 2, 1, 1), -- Spirit-World Glass
(16060, 39389, 0, 1, 2, 1, 1), -- Signet of the Malevolent
(16060, 39390, 0, 1, 2, 1, 1), -- Resurgent Phantom Bindings
(16060, 39391, 0, 1, 2, 1, 1), -- Heinous Mail Chestguard
(16060, 39392, 0, 1, 2, 1, 1); -- Veiled Amulet of Life


DELETE FROM `creature_text` WHERE `entry` = 16060;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(16060, 0, 0, 'Foolishly you have sought your own demise. Brazenly you have disregarded powers beyond your understanding. You have fought hard to invade the realm of the harvester. Now there is only one way out - to walk the lonely path of the damned.', 14, 0, 100, 0, 0, 8807, 'gothik SAY_SPEECH'),
(16060, 1, 0, 'Death is the only escape.', 14, 0, 100, 0, 0, 8806, 'gothik SAY_KILL'),
(16060, 2, 0, 'I... am... undone!', 14, 0, 100, 0, 0, 8805, 'gothik SAY_DEATH'),
(16060, 3, 0, 'I have waited long enough! Now, you face the harvester of souls!', 14, 0, 100, 0, 0, 8808, 'gothik SAY_TELEPORT');


UPDATE achievement_criteria_template SET ScriptName = 'achievement_momma_said_knock_you_out' WHERE id IN (7265, 7549);
UPDATE achievement_criteria_template SET ScriptName = 'achievement_safety_dance' WHERE id IN (7264, 7548);
UPDATE achievement_criteria_template SET ScriptName = 'achievement_spore_loser' WHERE id IN (7612, 7613);

UPDATE creature_template SET AIName = '', ScriptName = 'npc_heigan_eye_stalk' WHERE entry = 16236;

-- Gothik
UPDATE creature SET spawndist = 0, MovementType = 0 WHERE id = 16137;

UPDATE creature_template SET spell1 = 55604, spell2 = 55604, spell3 = 0, spell4 = 0 WHERE entry = 16124; -- Unrelenting Trainee
UPDATE creature_template SET spell1 = 27825, spell2 = 27825, spell3 = 0, spell4 = 0 WHERE entry = 16125; -- Unrelenting Death Knight
UPDATE creature_template SET spell1 = 55606, spell2 = 55606, spell3 = 27831, spell4 = 0 WHERE entry = 16126; -- Unrelenting Rider
UPDATE creature_template SET spell1 = 27989, spell2 = 27989, spell3 = 0, spell4 = 0 WHERE entry = 16127; -- Spectral Trainee
UPDATE creature_template SET spell1 = 56408, spell2 = 56408, spell3 = 0, spell4 = 0 WHERE entry = 16148; -- Spectral Death Knight
UPDATE creature_template SET spell1 = 27993, spell2 = 27993, spell3 = 0, spell4 = 0 WHERE entry = 16149; -- Spectral Horse
UPDATE creature_template SET spell1 = 27994, spell2 = 27994, spell3 = 55606, spell4 = 27995 WHERE entry = 16150; -- Spectral Rider
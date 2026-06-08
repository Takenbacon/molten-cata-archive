-- Heroic: Nefarian - Title: Blackwing's Bane
DELETE FROM `achievement_reward` WHERE `entry` = 5116;
INSERT INTO `achievement_reward` (`entry`, `title_A`, `title_H`)
VALUES
  (5116, 229, 229);

-- Defender of a Shattered World - Title: Defender of a Shattered World
DELETE FROM `achievement_reward` WHERE `entry` = 5506;
INSERT INTO `achievement_reward` (`entry`, `title_A`, `title_H`)
VALUES
  (5506, 227, 227);

-- Heroic: Sinestra - Title: Dragonslayer
DELETE FROM `achievement_reward` WHERE `entry` = 5121;
INSERT INTO `achievement_reward` (`entry`, `title_A`, `title_H`)
VALUES
  (5121, 228, 228);

-- Heroic: Al'Akir - Title: Of the Four Winds
DELETE FROM `achievement_reward` WHERE `entry` = 5123;
INSERT INTO `achievement_reward` (`entry`, `title_A`, `title_H`)
VALUES
  (5123, 226, 226);

-- 250000 Honorable Kills - Title: The Bloodthirsty
DELETE FROM `achievement_reward` WHERE `entry` = 5363;
INSERT INTO `achievement_reward` (`entry`, `title_A`, `title_H`)
VALUES
  (5363, 225, 225);

-- Avengers of Hyjal - Title: Avenger of Hyjal
DELETE FROM `achievement_reward` WHERE `entry` = 5827;
INSERT INTO `achievement_reward` (`entry`, `title_A`, `title_H`)
VALUES
  (5827, 267, 267);

-- Destroyer's End - Title: Destroyer's End
DELETE FROM `achievement_reward` WHERE `entry` = 6177;
INSERT INTO `achievement_reward` (`entry`, `title_A`, `title_H`)
VALUES
  (6177, 287, 287);

-- Heroic: Ragnaros - Title: Firelord
DELETE FROM `achievement_reward` WHERE `entry` = 5803;
INSERT INTO `achievement_reward` (`entry`, `title_A`, `title_H`)
VALUES
  (5803, 278, 278);

-- Heroic: Madness of Deathwing - Title: Savior of Azeroth
DELETE FROM `achievement_reward` WHERE `entry` = 6116;
INSERT INTO `achievement_reward` (`entry`, `title_A`, `title_H`)
VALUES
  (6116, 285, 285);

-- Scourer of the Eternal Sands - Title: The Camel-Hoarder
DELETE FROM `achievement_reward` WHERE `entry` = 5767;
INSERT INTO `achievement_reward` (`entry`, `title_A`, `title_H`)
VALUES
  (5767, 258, 258);

-- Veteran of the Molten Front - Title: The Flamebreaker
DELETE FROM `achievement_reward` WHERE `entry` = 5879;
INSERT INTO `achievement_reward` (`entry`, `title_A`, `title_H`)
VALUES
  (5879, 276, 276);

-- Glory of the Cataclysm Hero - Item: Reins of the Volcanic Stone Drake
DELETE FROM `achievement_reward` WHERE `entry` = 4845;
INSERT INTO `achievement_reward` (`entry`, `item`, `sender`, `subject`, `text`)
VALUES
(
  4845, 62900, 36622,
  'Glory of the Cataclysm Hero',
  'Champion,'
  '$B$B'
  'I have received word of your great deeds from my allies in the Earthen Ring. '
  'Many have taken up arms in defense of our troubled world, but your achievements are of particular note.'
  '$B$B'
  'Please accept this gift in recognition of your skill and bravery. '
  'With heroes like you and your comrades assisting our cause, we may yet prevail.'
  '$B$B'
  'Thrall'
);

-- Glory of the Cataclysm Raider - Item: Reins of the Drake of the East Wind
DELETE FROM `achievement_reward` WHERE `entry` = 4853;
INSERT INTO `achievement_reward` (`entry`, `item`, `sender`, `subject`, `text`)
VALUES
(
  4853, 62901, 36622,
  'Glory of the Cataclysm Raider',
  'Champion,'
  '$B$B'
  'I have received word of your great deeds from my allies in the Earthen Ring. '
  'Many have taken up arms in defense of our troubled world, but your achievements are of particular note.'
  '$B$B'
  'Your bravery should not go unrecognized. Please accept this gift on behalf of the Earthen Ring. '
  'With heroes like you and your comrades assisting our cause, we may yet prevail.'
  '$B$B'
  'Thrall'
);

-- Rock Lover - Item: Pebble
DELETE FROM `achievement_reward` WHERE `entry` = 5449;
INSERT INTO `achievement_reward` (`entry`, `item`, `sender`, `subject`, `text`)
VALUES
(
  5449, 60869, 34337,
  'Recovered Item',
  'We recovered a lost item in the twisting nether and noted that it was yours.'
  '$B$B'
  'Please find said object enclosed.'
);

-- Glory of the Firelands Raider - Item: Corrupted Egg of Millagazor
DELETE FROM `achievement_reward` WHERE `entry` = 5828;
INSERT INTO `achievement_reward` (`entry`, `item`, `sender`, `subject`, `text`)
VALUES
(
  5828, 69230, 17949,
  'Glory of the Firelands Raider',
  'Champion,'
  '$B$B'
  'When the world''s strongest rose to the rallying call of the Avengers of Hyjal, you stood among the very '
  'greatest of them, the best and the bravest who dared all in that maw of fire and hatred.'
  '$B$B'
  'It is for this reason that I ask a boon of you:'
  '$B$B'
  'A clutch of Millagazor''s eggs has been discovered, tainted by the otherworldly vileness of the Twilight''s Hammer. '
  'Rather than destroying what remains of her brood, it is my hope that champions such as you, through strength of '
  'character and force of will, can tame the ill-fated hatchlings, offering them lives as noble steeds and companions '
  'rather than doomed monstrosities.'
  '$B$B'
  'Will you honor my humble request and take this egg, to raise it as your own...?'
  '$B$B'
  'Malfurion Stormrage'
);

-- Legacy of Leyara - Item: Smoke-Stained Locket
DELETE FROM `achievement_reward` WHERE `entry` = 5859;
INSERT INTO `achievement_reward` (`entry`, `item`, `sender`, `subject`, `text`)
VALUES
(
  5859, 69854, 52823,
  'Left Behind',
  'I found this Locket in the Igneous Depths. Near the lava''s edge. It is not mine, and I know that it does not '
  'belong to either Arch Druids. Perhaps it belonged to one of the fire druids.'
  '$B$B'
  'No matter who its owner, I have no use for it. Please, take it as a small token of our appreciation for all '
  'you''ve done for us.'
);

-- The 'Unbeatable?' Pterodactyl: BEATEN. - Item: Chirping Box
DELETE FROM `achievement_reward` WHERE `entry` = 5860;
INSERT INTO `achievement_reward` (`entry`, `item`, `sender`, `subject`, `text`)
VALUES
(
  5860, 69838, 40578,
  'Please... Just Take It',
  'Ever since his brother was taken away, this little creature has been nothing short of a handful. The guardians '
  'and I have done everything we can to contain his energy, but our efforts have fallen depressingly short. It is '
  'now clear:'
  '$B$B'
  'He wants to be with his brother.'
  '$B$B'
  'It took us nearly an hour to get him contained. Please, take him with you. Perhaps some time outside of this '
  'cavern will do him good.'
  '$B$B'
  '~Farden Talonshrike'
);

-- The Molten Front Offensive - Item: Flameward Hippogryph
DELETE FROM `achievement_reward` WHERE `entry` = 5866;
INSERT INTO `achievement_reward` (`entry`, `item`, `sender`, `subject`, `text`)
VALUES
(
  5866, 69213, 17949,
  'A Gift from the Arch Druid',
  'Never again will Hyjal shudder beneath the endless forces of flame. Never again shall the mortal races of the '
  'world tremble before the minions of Ragnaros.'
  '$B$B'
  'Now, thanks to your efforts, they will tremble before US.'
  '$B$B'
  'Your heroism on the Molten Front has been instrumental in the fight against the Firelord. You have gathered '
  'allies from all over Kalimdor and turned them into an army. You have fought the minions of Ragnaros... and '
  'prevailed. And for that, you have our deepest thanks.'
);

-- Littlest Pet Shop - Item: Celestial Dragon
DELETE FROM `achievement_reward` WHERE `entry` = 5875;
INSERT INTO `achievement_reward` (`entry`, `item`, `sender`, `subject`, `text`)
VALUES
(
  5875, 54810, 28951,
  'Keep Collecting!',
  'Hello!'
  '$B$B'
  'Wow, you''re becoming quite the collector of cute critters, aren''t you?'
  '$B$B'
  'I thought I''d write a little note and send a small gift to encourage your efforts. Keep it up!'
  '$B$B'
  '--Breanni'
);

-- Petting Zoo - Item: Nuts' Acorn
DELETE FROM `achievement_reward` WHERE `entry` = 5876;
INSERT INTO `achievement_reward` (`entry`, `item`, `sender`, `subject`, `text`)
VALUES
(
  5876, 71140, 28951,
  'I''m Going Nuts!',
  'Hello again, Friend!'
  '$B$B'
  'This mischievous little fellow is driving everyone in the pet store nuts!'
  '$B$B'
  'I thought that perhaps you might take him along on some of your adventures... perhaps he''ll '
  'calm down after he''s seen a bit of the world.'
  '$B$B'
  'You DO wear a helmet, right...?'
  '$B$B'
  '--Breanni'
);

-- Menagerie - Item: Brilliant Kaliri
DELETE FROM `achievement_reward` WHERE `entry` = 5877;
INSERT INTO `achievement_reward` (`entry`, `item`, `sender`, `subject`, `text`)
VALUES
(
  5877, 71387, 28951,
  'Keep Collecting!',
  'Hello!'
  '$B$B'
  'Wow, you''re becoming quite the collector of cute critters, aren''t you?'
  '$B$B'
  'I thought I''d write a little note and send a small gift to encourage your efforts. Keep it up!'
  '$B$B'
  '--Breanni'
);

-- Glory of the Dragon Soul Raider - Item: Reins of the Twilight Harbinger
DELETE FROM `achievement_reward` WHERE `entry` = 6169;
INSERT INTO `achievement_reward` (`entry`, `item`, `sender`, `subject`, `text`)
VALUES
(
  6169, 77068, 36622,
  'Glory of the Dragon Soul Raider',
  'Champion,'
  '$B$B'
  'Your actions turned the tide in the great battle against Deathwing, and we could not have succeeded '
  'without your aid. You battled with bravery and valor, overcoming the Destroyer''s armies though you '
  'were beset with adversity at every turn.'
  '$B$B'
  'With the fall of Deathwing and the Twilight Hammer, a new age dawns. The future remains uncertain, '
  'but it is assuredly a better one thanks to your efforts. Enclosed is a small token of our profound '
  'appreciation.'
  '$B$B'
  'Thrall'
);

-- [SQL] [Internal] Corrected achievement rewards which were missing text or sender
REPLACE INTO `achievement_reward` (`entry`, `title_A`, `title_H`, `item`, `sender`, `subject`, `text`) VALUES
(5325,194,194,70910,39605,'Horde War Wolf','How many Alliance heads have fallen into the dust by your hand? How many Victories won, enemies crushed, battefields(sic) taken?$b$bThe eyes of Hellscream have been upon you, and they are pleased. Ride on proudly, for the Horde!$b$b--Warchief Garrosh Hellscream'),
(5326,259,259,70910,39605,'Horde War Wolf','How many Alliance heads have fallen into the dust by your hand? How many Victories won, enemies crushed, battefields(sic) taken?$b$bThe eyes of Hellscream have been upon you, and they are pleased. Ride on proudly, for the Horde!$b$b--Warchief Garrosh Hellscream'),
(5328,193,193,70909,29611,'Alliance War Steed','Time and again your skill and bravery have been proven on the field of battle.$b$bYour deeds will not go unrewarded. Ride on proudly, for the Alliance!$b$b--Your King'),
(5329,260,260,70909,29611,'Alliance War Steed','Time and again your skill and bravery have been proven on the field of battle.$b$bYour deeds will not go unrewarded. Ride on proudly, for the Alliance!$b$b--Your King'),
(5823,0,0,70909,29611,'Alliance War Steed','Time and again your skill and bravery have been proven on the field of battle.$b$bYour deeds will not go unrewarded. Ride on proudly, for the Alliance!$b$b--Your King'),
(5824,0,0,70910,39605,'Horde War Wolf','How many Alliance heads have fallen into the dust by your hand? How many Victories won, enemies crushed, battefields(sic) taken?$b$bThe eyes of Hellscream have been upon you, and they are pleased. Ride on proudly, for the Horde!$b$b--Warchief Garrosh Hellscream');
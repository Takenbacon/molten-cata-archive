
DELETE FROM creature WHERE id IN (15214, 36737, 45213, 46277, 46834, 46835, 46842, 46842, 51609, 51629) AND `map` = 671;
DELETE FROM gameobject WHERE id IN (207679, 203993, 203999, 203996, 203997, 203998, 203992, 208044, 208045) AND `map` = 671;
SET @CGUID = (SELECT MAX(`guid`) FROM `creature`);
SET @OGUID = (SELECT MAX(`guid`) FROM `gameobject`);

-- DELETE FROM `creature` WHERE `guid` BETWEEN @CGUID+1 AND @CGUID+47;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `MovementType`) VALUES
(@CGUID+1, 15214, 671, 15, 1, -963.3837, -750.2656, 438.6763, 0, 7200, 0, 0), -- Invisible Stalker
(@CGUID+2, 36737, 671, 15, 1, -948.092, -731.5087, 430.6763, 0, 7200, 0, 0), -- Invisible Stalker
-- (@CGUID+3, 43324, 671, 15, 1, -1130.75, -817.314, 467.747, 1.995812, 7200, 0, 0), -- Cho'gall
-- (@CGUID+4, 45213, 671, 15, 1, -946.5, -730.995, 437.0903, 4.13643, 7200, 0, 0), -- Sinestra
-- (@CGUID+5, 46277, 671, 15, 1, -1010.747, -813.0486, 438.6769, 0.6283185, 7200, 0, 0), -- Calen
-- (@CGUID+6, 46834, 671, 15, 1, -984.271, -776.491, 438.6763, 0, 7200, 0, 0), -- Sinestra Controller
-- (@CGUID+7, 46835, 671, 15, 1, -988.96, -787.071, 444.2303, 0.8552113, 7200, 0, 0), -- Sinestra Channel Target
-- (@CGUID+7, 46835, 671, 15, 1, -987.826198, -789.377419, 443.7634685, 0.8552113, 7200, 0, 0), -- Sinestra Channel Target
-- (@CGUID+8, 46842, 671, 15, 1, -896.797, -766.221, 442.0393, 4.555309, 7200, 0, 0), -- Pulsing Twilight Egg
-- (@CGUID+9, 46842, 671, 15, 1, -993.602, -665.991, 440.4233, 4.555309, 7200, 0, 0), -- Pulsing Twilight Egg
(@CGUID+10, 51609, 671, 15, 1, -1038.663, -773.2518, 437.2552, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+11, 51609, 671, 15, 1, -1043.372, -791.007, 435.3601, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+12, 51609, 671, 15, 1, -1075.951, -701.6996, 441.0677, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+13, 51609, 671, 15, 1, -893.4254, -752.1441, 442.4785, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+14, 51609, 671, 15, 1, -967.0521, -679.0868, 433.6933, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+15, 51609, 671, 15, 1, -957.9948, -678.2136, 434.631, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+16, 51609, 671, 15, 1, -987.0104, -662.4496, 440.9741, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+17, 51609, 671, 15, 1, -1068.304, -830.5938, 452.0094, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+18, 51609, 671, 15, 1, -931.5643, -787.2882, 436.1369, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+19, 51609, 671, 15, 1, -986.4827, -725.7309, 435.9988, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+20, 51609, 671, 15, 1, -1084.292, -724.0139, 435.1678, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+21, 51609, 671, 15, 1, -986.7014, -830.0399, 438.4399, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+22, 51609, 671, 15, 1, -1082.075, -715.1962, 438.7717, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+23, 51609, 671, 15, 1, -1043.28, -782.5555, 435.6493, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+24, 51609, 671, 15, 1, -977.7639, -826.2118, 438.1003, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+25, 51609, 671, 15, 1, -1005.342, -653.0313, 439.0823, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+26, 51609, 671, 15, 1, -1024.28, -749.9132, 437.8808, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+27, 51609, 671, 15, 1, -960.6198, -813.5903, 438.6804, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+28, 51609, 671, 15, 1, -972.2396, -826.3715, 437.5063, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+29, 51609, 671, 15, 1, -888.3438, -773.3871, 442.7499, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+30, 51609, 671, 15, 1, -947.3594, -810.3941, 437.3804, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+31, 51609, 671, 15, 1, -1071.87, -688.2153, 439.2569, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+32, 51609, 671, 15, 1, -1064.823, -830.9514, 449.6106, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+33, 51609, 671, 15, 1, -975.8246, -726.3802, 437.1228, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+34, 51609, 671, 15, 1, -1004.731, -738.382, 438.1567, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+35, 51609, 671, 15, 1, -1038.215, -766.0364, 437.7898, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+36, 51609, 671, 15, 1, -938.7917, -761.257, 437.7297, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+37, 51609, 671, 15, 1, -994.842, -829.4514, 438.7515, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+38, 51609, 671, 15, 1, -1015.533, -745.4323, 438.7277, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+39, 51609, 671, 15, 1, -1038.472, -788.9358, 437.2496, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+40, 51609, 671, 15, 1, -1043.953, -768.8438, 434.2498, 0, 7200, 0, 0), -- Sinestra Egg Cosmetic Stalker (DND)
(@CGUID+41, 51629, 671, 15, 1, -996.7344, -731.1545, 438.3048, 0, 7200, 0, 0), -- Flames (DND)
(@CGUID+42, 51629, 671, 15, 1, -932.1215, -774.4445, 439.7818, 0, 7200, 0, 0), -- Flames (DND)
(@CGUID+43, 51629, 671, 15, 1, -998.559, -711.1545, 439.3392, 2.844887, 7200, 0, 0), -- Flames (DND)
(@CGUID+44, 51629, 671, 15, 1, -912.8768, -770.6337, 440.4303, 0, 7200, 0, 0), -- Flames (DND)
(@CGUID+45, 51629, 671, 15, 1, -999.3333, -693.7205, 440.8748, 0, 7200, 0, 0), -- Flames (DND)
(@CGUID+46, 51629, 671, 15, 1, -895.8924, -765.8889, 442.1663, 0, 7200, 0, 0), -- Flames (DND)
(@CGUID+47, 51629, 671, 15, 1, -994.3299, -665.816, 440.4507, 0, 7200, 0, 0); -- Flames (DND)

REPLACE INTO gameobject_template (entry, type, displayId, name, IconName, castBarCaption, unk1, faction, flags, size, questItem1, questItem2, questItem3, questItem4, questItem5, questItem6, currencyId, currencyCnt, data0, data1, data2, data3, data4, data5, data6, data7, data8, data9, data10, data11, data12, data13, data14, data15, data16, data17, data18, data19, data20, data21, data22, data23, data24, data25, data26, data27, data28, data29, data30, data31, unkInt32, AIName, ScriptName, WDBVerified) VALUES
(208044, 3, 10588, 'Cache of the Broodmother', '', '', '', 0, 0, 2.5, 0, 0, 0, 0, 0, 0, 0, 0, 1634, 208044, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 1),
(208045, 3, 10588, 'Cache of the Broodmother', '', '', '', 0, 0, 2.5, 0, 0, 0, 0, 0, 0, 0, 0, 1634, 208045, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 1);

-- DELETE FROM `gameobject` WHERE `guid` BETWEEN @OGUID+0 AND @OGUID+117;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(@OGUID+1, 207679, 671, 15, 1, -1030.437, -827.9797, 440.6256, 3.141593, 0, 0, 1, 0, 86400, 255, 0), -- Doodad_GrimBatolRaid_Fire_Wall_01
(@OGUID+2, 203993, 671, 15, 1, -1001.527, -771.3469, 468.3632, 5.000371, 0, 0, 1, 0, 86400, 255, 1), -- Doodad_StratholmeFloatingEmbers63
(@OGUID+3, 203999, 671, 15, 1, -1011.884, -710.1545, 448.8809, 1.378809, 0, 0, 1, 0, 86400, 255, 1), -- Doodad_StratholmeFloatingEmbers70
(@OGUID+4, 203996, 671, 15, 1, -1011.884, -710.1545, 422.5634, 1.378809, 0, 0, 1, 0, 86400, 255, 1), -- Doodad_StratholmeFloatingEmbers67
(@OGUID+5, 203997, 671, 15, 1, -959.235, -699.8132, 422.5634, 0.3316126, 0, 0, 1, 0, 86400, 255, 1), -- Doodad_StratholmeFloatingEmbers68
(@OGUID+6, 203998, 671, 15, 1, -959.235, -699.8132, 448.8809, 0.3316126, 0, 0, 1, 0, 86400, 255, 1), -- Doodad_StratholmeFloatingEmbers69
(@OGUID+7, 203992, 671, 15, 1, -1103.725, -724.1163, 468.1491, 4.913104, 0, 0, 1, 0, 86400, 255, 1), -- Doodad_StratholmeFloatingEmbers62
(@OGUID+8, 208044, 671, 4, 1, -958.652100, -751.215820, 438.59304, 4.01, 0, 0, 1, 0, -604800, 0, 1), -- Cache of the Broodmother
(@OGUID+9, 208045, 671, 8, 1, -958.652100, -751.215820, 438.59304, 4.01, 0, 0, 1, 0, -604800, 0, 1); -- Cache of the Broodmother

DELETE FROM gameobject_loot_template WHERE entry IN (208044, 208045);
INSERT INTO gameobject_loot_template (entry, item, ChanceOrQuestChance, lootmode, groupid, mincountOrRef, maxcount) VALUES 
(208045, 60232, 100, 1, 1, 1, 1), -- Shroud of Endless Grief
(208045, 60226, 100, 1, 1, 1, 1), -- Dargonax's Signet
(208045, 60227, 100, 1, 1, 1, 1), -- Caelestrasz's Will
(208045, 60233, 100, 1, 2, 1, 1), -- Shard of Woe
(208045, 60231, 100, 1, 2, 1, 1), -- Belt of the Fallen Brood
(208045, 60230, 100, 1, 3, 1, 1), -- Twilight Scale Leggings
(208045, 60237, 100, 1, 3, 1, 1), -- Crown of the Twilight Queen
(208045, 60234, 100, 1, 4, 1, 1), -- Bindings of Bleak Betrayal
(208045, 60238, 100, 1, 4, 1, 1), -- Bracers of the Dark Mother
(208045, 60228, 100, 1, 4, 1, 1), -- Bracers of the Mat'redor
(208045, 60236, 100, 1, 5, 1, 1), -- Nightmare Rider's Boots
(208045, 60229, 100, 1, 5, 1, 1), -- War-Torn Crushers
(208045, 60235, 100, 1, 5, 1, 1), -- Boots of Az'galada
(208044, 60232, 100, 1, 1, 1, 1), -- Shroud of Endless Grief
(208044, 60226, 100, 1, 1, 1, 1), -- Dargonax's Signet
(208044, 60227, 100, 1, 1, 1, 1), -- Caelestrasz's Will
(208044, 60233, 100, 1, 1, 1, 1), -- Shard of Woe
(208044, 60231, 100, 1, 1, 1, 1), -- Belt of the Fallen Brood
(208044, 60230, 100, 1, 1, 1, 1), -- Twilight Scale Leggings
(208044, 60237, 100, 1, 2, 1, 1), -- Crown of the Twilight Queen
(208044, 60234, 100, 1, 2, 1, 1), -- Bindings of Bleak Betrayal
(208044, 60238, 100, 1, 2, 1, 1), -- Bracers of the Dark Mother
(208044, 60228, 100, 1, 2, 1, 1), -- Bracers of the Mat'redor
(208044, 60236, 100, 1, 2, 1, 1), -- Nightmare Rider's Boots
(208044, 60229, 100, 1, 2, 1, 1), -- War-Torn Crushers
(208044, 60235, 100, 1, 2, 1, 1); -- Boots of Az'galada

UPDATE `creature_model_info` SET `bounding_radius`=13, `combat_reach`=32.5, `gender`=1 WHERE `modelid`=34335; -- Sinestra
UPDATE `creature_model_info` SET `bounding_radius`=0.5, `combat_reach`=1, `gender`=2 WHERE `modelid`=16925; -- Sinestra Channel Target
UPDATE `creature_model_info` SET `bounding_radius`=3, `combat_reach`=10, `gender`=2 WHERE `modelid`=35318; -- Pulsing Twilight Egg
UPDATE `creature_model_info` SET `bounding_radius`=0.48625, `combat_reach`=1.875, `gender`=0 WHERE `modelid`=34541; -- Calen

DELETE FROM areatrigger_scripts WHERE entry = 6312;
INSERT INTO areatrigger_scripts (entry, ScriptName) VALUES
(6312, 'at_sinestra_spawn');

DELETE FROM creature_template_aura WHERE entry IN (45213, 49744, 36737, 46842, 46277, 48018, 48415);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
-- (49862, 92957), -- Shadow Orb
-- (49863, 92957), -- Shadow Orb
(45213, 89350), -- Sinestra - Drained
(49744, 89350), -- Sinestra - Drained
(36737, 95824), -- Invisible Stalker - Lava Visual (DND)
(46842, 87654), -- Pulsing Twilight Egg - Twilight Carapace
(48018, 89284), -- Twilight Essence
(48018, 89288), -- Twilight Essence
(48415, 90044);
-- (46277, 87229); -- Calen - Fiery Barrier

DELETE FROM conditions WHERE SourceEntry = 95855;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 95855, 0, 31, 3, 51629, 0, 0, '', 'Call Flames - Target Flames');
DELETE FROM spell_linked_spell WHERE spell_trigger = 95855;
INSERT INTO spell_linked_spell (spell_trigger, spell_effect, `type`, `comment`) VALUES
(95855, 95823, 1, 'Call Flames - Flames visual');

DELETE FROM creature_text WHERE entry IN (45213, 46277, 48048, 48050, 48049, 48047, 47265);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(45213, 0, 0, 'We were fools to entrust an imbecile like Cho''gall with such a sacred duty! I will deal with you intruders myself!', 14, 0, 100, 0, 0, 20199, 'Sinestra SAY_INTRO'),
(45213, 1, 0, 'Feed, children!  Take your fill from their meaty husks!', 14, 0, 100, 0, 0, 20207, 'Sinestra SAY_SUMMON'),
(45213, 2, 0, 'I tire of this.  Do you see this clutch amidst which you stand?  I have nurtured the spark within them, but that life-force is and always will be mine.  Behold, power beyond your comprehension!', 14, 0, 100, 0, 0, 20204, 'Sinestra SAY_PHASE_2'),
(45213, 3, 0, 'This will be your tomb as well as theirs!', 14, 0, 100, 0, 0, 20205, 'Sinestra to Calen SAY_DUEL'),
(45213, 4, 0, 'You mistake this for weakness?  Fool!', 14, 0, 100, 0, 0, 20203, 'Sinestra to Calen SAY_WINNING'),
(45213, 5, 0, 'The barrier protecting the Pulsing Twilight Eggs dissipates as Sinestra harnesses their power!', 41, 0, 100, 0, 0, 20203, 'Sinestra EMOTE_INFUSION'),
(45213, 6, 0, 'Enough!  Drawing upon this source will set us back months.  You should feel honored to be worthy of its expenditure.  Now... die!', 14, 0, 100, 0, 0, 20206, 'Sinestra to Sinestra Controller SAY_PHASE_3'),
(45213, 7, 0, 'Powerless....', 14, 0, 100, 0, 0, 20202, 'Sinestra SAY_SLAY'),
(45213, 7, 1, 'My brood will feed on your bones!', 14, 0, 100, 0, 0, 20201, 'Sinestra SAY_SLAY'),
(45213, 8, 0, 'Deathwing! I have fallen.... The brood... is lost.', 14, 0, 100, 0, 0, 20200, 'Sinestra SAY_DEATH'),
(45213, 9, 0, 'My brood will feast upon your essence!', 14, 0, 100, 0, 0, 20213, 'Sinestra SAY_CALEN_DIES'),
(45213, 10, 0, 'SUFFER!', 14, 0, 100, 0, 0, 20209, 'Sinestra '),
(45213, 11, 0, 'FEEL MY HATRED!', 14, 0, 100, 0, 0, 20210, 'Sinestra '),
(45213, 12, 0, 'Come forth children of Twilight!', 14, 0, 100, 0, 0, 20211, 'Sinestra '),
(45213, 13, 0, 'YOUR MOTHER CALLS!', 14, 0, 100, 0, 0, 20212, 'Sinestra '),
(45213, 14, 0, 'The energy infuse within my clutch is mine to reclaim!', 14, 0, 100, 0, 0, 20208, 'Sinestra SAY_UNK'),

(46277, 0, 0, 'Heroes, you are not alone in this dark place!', 14, 0, 100, 0, 0, 21588, 'Calen'),
(46277, 1, 0, 'Sintharia, your master owes me a great debt -- one that I intend to extract from his consort''s hide!', 14, 0, 100, 0, 0, 21590, 'Calen'),
(46277, 2, 0, 'You are weakening, Sintharia!  Accept the inevitable!', 14, 0, 100, 0, 0, 21593, 'Calen to Sinestra Controller'),
(46277, 3, 0, 'The fires dim, champions....  Take this, the last of my power.  Succeed where I have failed.  Avenge me.  Avenge the world....', 14, 0, 100, 0, 0, 21591, 'Calen to Sinestra'),

(48048, 0, 0, 'Twilight essence begins to bubble forth from the corpse of the whelp....', 16, 0, 100, 0, 0, 0, 'Twilight Whelp - EMOTE_DEATH_1'),
(48048, 1, 0, '%s is revived by the commingled essences!', 16, 0, 100, 0, 0, 0, 'Twilight Whelp - EMOTE_REVIVED'),
(48048, 2, 0, '%s''s corpse disintegrates into frothing twilight essence.', 16, 0, 100, 0, 0, 0, 'Twilight Whelp - EMOTE_DEATH_2'),
(48050, 0, 0, 'Twilight essence begins to bubble forth from the corpse of the whelp....', 16, 0, 100, 0, 0, 0, 'Twilight Whelp - EMOTE_DEATH_1'),
(48050, 1, 0, '%s is revived by the commingled essences!', 16, 0, 100, 0, 0, 0, 'Twilight Whelp - EMOTE_REVIVED'),
(48050, 2, 0, '%s''s corpse disintegrates into frothing twilight essence.', 16, 0, 100, 0, 0, 0, 'Twilight Whelp - EMOTE_DEATH_2'),
(48049, 0, 0, 'Twilight essence begins to bubble forth from the corpse of the whelp....', 16, 0, 100, 0, 0, 0, 'Twilight Whelp - EMOTE_DEATH_1'),
(48049, 1, 0, '%s is revived by the commingled essences!', 16, 0, 100, 0, 0, 0, 'Twilight Whelp - EMOTE_REVIVED'),
(48049, 2, 0, '%s''s corpse disintegrates into frothing twilight essence.', 16, 0, 100, 0, 0, 0, 'Twilight Whelp - EMOTE_DEATH_2'),
(47265, 0, 0, 'Twilight essence begins to bubble forth from the corpse of the whelp....', 16, 0, 100, 0, 0, 0, 'Twilight Whelp - EMOTE_DEATH_1'),
(47265, 1, 0, '%s is revived by the commingled essences!', 16, 0, 100, 0, 0, 0, 'Twilight Whelp - EMOTE_REVIVED'),
(47265, 2, 0, '%s''s corpse disintegrates into frothing twilight essence.', 16, 0, 100, 0, 0, 0, 'Twilight Whelp - EMOTE_DEATH_2'),
(48047, 0, 0, 'Twilight essence begins to bubble forth from the corpse of the whelp....', 16, 0, 100, 0, 0, 0, 'Twilight Whelp - EMOTE_DEATH_1'),
(48047, 1, 0, '%s is revived by the commingled essences!', 16, 0, 100, 0, 0, 0, 'Twilight Whelp - EMOTE_REVIVED'),
(48047, 2, 0, '%s''s corpse disintegrates into frothing twilight essence.', 16, 0, 100, 0, 0, 0, 'Twilight Whelp - EMOTE_DEATH_2');


DELETE FROM waypoint_spline_data WHERE c_entry IN (48436, 47265, 48047, 48048, 48049, 48050, 48415);
INSERT INTO waypoint_spline_data (c_entry, path_id, wp_id, position_x, position_y, position_z) VALUES
(48436, 0, 1, -1201.796, -611.1514, 503.7043), -- Twilight Drake
(48436, 0, 2, -1200.89, -611.574, 503.7043),
(48436, 0, 3, -1163.53, -627.634, 482.546),
(48436, 0, 4, -1109.58, -620.378, 476.954),
(48436, 0, 5, -1017.42, -732.285, 455.603),
(48436, 0, 6, -1008.14, -761.5, 445.408),
(48049, 0, 0, -962.7772, -591.487, 453.8337), -- Twilight Whelps
(48049, 0, 1, -961.92, -592.002, 453.8337),
(48049, 0, 2, -923.557, -605.538, 455.081),
(48049, 0, 3, -889.668, -642.064, 455.081),
(48049, 0, 4, -896.255, -725.295, 455.081),
(48049, 0, 5, -933.41, -748.793, 455.081),
(48049, 0, 6, -958.543, -768.108, 443.793),
(48049, 0, 7, -958.543, -768.108, 443.793),
(48050, 0, 0, -838.6662, -760.527, 466.4597),
(48050, 0, 1, -837.809, -761.042, 466.4597),
(48050, 0, 2, -831.455, -794.257, 465.615),
(48050, 0, 3, -872.743, -824.042, 460.426),
(48050, 0, 4, -918.045, -809.549, 460.426),
(48050, 0, 5, -940.762, -800.24, 454.898),
(48050, 0, 6, -962.766, -794.615, 444.2),
(48050, 0, 7, -962.766, -794.615, 444.2),
(48047, 0, 0, -1139.11, -669.122, 457.5827),
(48047, 0, 1, -1139.64, -668.274, 457.5827),
(48047, 0, 2, -1127.37, -642.193, 451.342),
(48047, 0, 3, -1069.9, -655.299, 451.342),
(48047, 0, 4, -1046.7, -683.132, 451.342),
(48047, 0, 5, -1016.95, -725.042, 451.342),
(48047, 0, 6, -1008.07, -762.759, 447.596),
(48047, 0, 7, -1008.07, -762.759, 447.596),
(48048, 0, 0, -1004.417, -587.582, 456.0607),
(48048, 0, 1, -1003.56, -588.097, 456.0607),
(48048, 0, 2, -1023.72, -592.168, 455.595),
(48048, 0, 3, -1032.02, -625.417, 455.595),
(48048, 0, 4, -1027.78, -655.714, 455.595),
(48048, 0, 5, -1026.46, -711.153, 455.595),
(48048, 0, 6, -1019.02, -768.503, 447.166),
(48048, 0, 7, -1019.02, -768.503, 447.166),
(47265, 0, 0, -1145.67, -684.956, 459.5197),
(47265, 0, 1, -1146.2, -684.108, 459.5197),
(47265, 0, 2, -1157.73, -713.861, 466.12),
(47265, 0, 3, -1095.75, -761.019, 462.023),
(47265, 0, 4, -1040.6, -779.778, 451.191),
(47265, 0, 5, -1020.21, -784.495, 447.745),
(47265, 0, 6, -1020.21, -784.495, 447.745),
(48415, 0, 0, -1058.835, -843.887, 448.3832),
(48415, 0, 1, -1057.925, -843.4727, 448.3832),
(48415, 0, 2, -1055.517, -842.377, 447.4842),
(48415, 0, 3, -1050.193, -839.9532, 446.149),
(48415, 0, 4, -1045.41, -837.776, 444.6588),
(48415, 0, 5, -1040.633, -834.111, 442.9362),
(48415, 0, 6, -1030.08, -826.014, 439.7244),
(48415, 0, 7, -1030.08, -826.014, 439.7244);

UPDATE creature_template SET ScriptName = 'boss_sinestra' WHERE entry = 45213;
UPDATE creature_template SET ScriptName = 'npc_pulsing_twilight_egg', faction_A = 16, faction_H = 16, unit_flags = 0x2000100, unit_flags2 = 0x8000 WHERE entry = 46842; -- not selectable / immune
UPDATE creature_template SET ScriptName = 'npc_sinestra_shadow_orb', faction_A = 14, faction_H = 14, minlevel = 87, maxlevel = 87, unit_flags = 0x2000000 WHERE entry IN (49862, 49863); -- Shadow Orb (not selectable)
UPDATE creature_template SET ScriptName = 'npc_calen' WHERE entry = 46277;
UPDATE creature_template SET ScriptName = 'npc_egg_visual_stalker' WHERE entry = 51609;
UPDATE creature_template SET InhabitType = 4, flags_extra = 128 WHERE entry = 46835; -- Sinestra Channel Target
UPDATE creature_template SET InhabitType = 4 WHERE entry = 36737; -- Invisible Stalker
UPDATE creature_template SET scale = 0.2 WHERE entry = 51608; -- Fiery Barrier Stalker
UPDATE creature_template SET ScriptName = 'npc_sinestra_twilight_whelp', mindmg = 1225.5, maxdmg = 1544.7, attackpower = 1651, dmg_multiplier = 5, faction_A = 16, faction_H = 16 WHERE entry IN (47265, 48047, 48048, 48049, 48050); -- Twilight Whelps
UPDATE creature_template SET ScriptName = 'npc_sinestra_twilight_spitecaller', mindmg = 1225.5, maxdmg = 1544.7, attackpower = 1651, dmg_multiplier = 15, faction_A = 16, faction_H = 16, mechanic_immune_mask = 0x02000000 WHERE entry = 48415; -- Twilight Spitecaller
UPDATE creature_template SET ScriptName = 'npc_sinestra_twilight_drake', mindmg = 1225.5, maxdmg = 1544.7, attackpower = 1651, dmg_multiplier = 21, faction_A = 14, faction_H = 14 WHERE entry = 48436; -- Twilight Drake
UPDATE creature_template SET faction_A = 16, faction_H = 16, flags_extra = 128 WHERE entry = 51629; -- Flames
UPDATE creature_template SET ScriptName = 'npc_sinestra_controller', flags_extra = 128 WHERE entry = 46834;
UPDATE creature_template SET faction_A = 14, faction_H = 14, minlevel = 88, maxlevel = 88, flags_extra = 128 WHERE entry = 48018; -- Twilight Essence
UPDATE creature_template SET speed_run = 1, speed_walk = 1 WHERE entry IN (49862, 49863); -- Shadow Orb
UPDATE creature_template SET difficulty_entry_1 = 49744, dmg_multiplier = 60, mingold = 0, maxgold = 0 WHERE entry = 45213; -- Sinestra
UPDATE creature_template SET InhabitType = 4, Mana_mod = 422.3879619, faction_A = 14, faction_H = 14, minlevel = 88, maxlevel = 88, mechanic_immune_mask = 617299967, flags_extra = 1, RegenHealth = 0, lootid = 0 WHERE entry IN (49744, 45213); -- Sinestra 25
UPDATE creature_template SET mindmg = 3249, maxdmg = 4890, attackpower = 0, dmg_multiplier = 60 WHERE entry = 49744;
UPDATE creature_template SET rank = 3, exp = 3 WHERE entry IN (49744, 45213);

DELETE FROM creature_equip_template WHERE entry = 48415;
INSERT INTO `creature_equip_template` (`entry`, `id`, `itemEntry1`, `itemEntry2`, `itemEntry3`) VALUES
(48415, 0, 55131, 0, 0);

DELETE FROM conditions WHERE SourceEntry IN (89435, 92956, 88146, 92950);
INSERT INTO conditions (SourceTypeOrReferenceId, SourceGroup, SourceEntry, ElseGroup, ConditionTypeOrReference, ConditionValue1, ConditionValue2, ConditionValue3, ErrorTextId, ScriptName, Comment) VALUES
(13, 3, 89435, 0, 31, 4, 0, 0, 0, '', 'Wrack - target players'),
(13, 3, 92956, 0, 31, 4, 0, 0, 0, '', 'Wrack - target players'),
(13, 1, 88146, 0, 31, 3, 48049, 0, 0, '', 'Twilight Essence 10 - target Twilight Whelp'),
(13, 1, 88146, 1, 31, 3, 48050, 0, 0, '', 'Twilight Essence 10 - target Twilight Whelp'),
(13, 1, 88146, 2, 31, 3, 48048, 0, 0, '', 'Twilight Essence 10 - target Twilight Whelp'),
(13, 1, 88146, 3, 31, 3, 48047, 0, 0, '', 'Twilight Essence 10 - target Twilight Whelp'),
(13, 1, 88146, 4, 31, 3, 47265, 0, 0, '', 'Twilight Essence 10 - target Twilight Whelp'),
(13, 1, 92950, 0, 31, 3, 48049, 0, 0, '', 'Twilight Essence 25 - target Twilight Whelp'),
(13, 1, 92950, 1, 31, 3, 48050, 0, 0, '', 'Twilight Essence 25 - target Twilight Whelp'),
(13, 1, 92950, 2, 31, 3, 48048, 0, 0, '', 'Twilight Essence 25 - target Twilight Whelp'),
(13, 1, 92950, 3, 31, 3, 48047, 0, 0, '', 'Twilight Essence 25 - target Twilight Whelp'),
(13, 1, 92950, 4, 31, 3, 47265, 0, 0, '', 'Twilight Essence 25 - target Twilight Whelp'),
(13, 1, 88146, 5, 31, 3, 48436, 0, 0, '', 'Twilight Essence 10 - target Twilight Drake'),
(13, 1, 92950, 5, 31, 3, 48436, 0, 0, '', 'Twilight Essence 25 - target Twilight Drake');

DELETE FROM spell_script_names WHERE spell_id IN (92852, 92954, 87323, 92941, 87299, 89421, 92955, 89435, 92956, 90044, 89284, 88146, 92950);
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(92852, 'spell_bot_slicer_periodic'),
(92954, 'spell_bot_slicer_periodic'),
(87323, 'spell_pyrrhic_focus'),
(92941, 'spell_pyrrhic_focus'),
(87299, 'spell_mana_barrier'),
(89421, 'spell_wrack_periodic_dot'),
(92955, 'spell_wrack_periodic_dot'),
(89435, 'spell_wrack_periodic_dot'),
(92956, 'spell_wrack_periodic_dot'),
(89435, 'spell_wrack_effect'),
(92956, 'spell_wrack_effect'),
(90044, 'spell_sinestra_indomitable'),
(89284, 'spell_sinestra_twilight_essence'),
(88146, 'spell_sinestra_twilight_essence_periodic'),
(92950, 'spell_sinestra_twilight_essence_periodic');
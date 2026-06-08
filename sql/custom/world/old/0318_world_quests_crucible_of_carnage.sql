-- [SQL] [10044] [Kaer's report] Multiple changes:
-- Quests - The Crucible of Carnage: The Bloodeye Bruiser! (all 3 versions) scripted
-- Quests - The Crucible of Carnage: The Wayward Wildhammer! scripted
-- Quests - The Crucible of Carnage: The Deadly Dragonmaw! scripted
-- Quests - The Crucible of Carnage: Calder's Creation! scripted
-- Quests - The Crucible of Carnage: The Earl of Evisceration! scripted
-- Quests - The Crucible of Carnage: The Twilight Terror! scripted
UPDATE `creature_template` SET `speed_run` = '1.35714', `mindmg` = '550', `maxdmg` = '950', `attackpower` = '36', `dmg_multiplier` = '7', `baseattacktime` = '2000', `unit_flags` = '33536' WHERE `entry` = '46935';
UPDATE `creature_template` SET `maxlevel` = '85', `mindmg` = '550', `maxdmg` = '950', `attackpower` = '36', `baseattacktime` = '2000', `unit_flags` = '33536', `speed_run` = '1.35714' WHERE `entry` = '46936';
UPDATE `creature_template` SET `minlevel` = '85', `maxlevel` = '85', `faction_A` = '14', `faction_H` = '14', `speed_run` = '0.992063', `mindmg` = '500', `maxdmg` = '750', `attackpower` = '187', `dmg_multiplier` = '35', `unit_flags` = '32832', `dynamicflags` = '4', `type_flags` = '2147483648', `InhabitType` = '3', `AIName` = 'SmartAI' WHERE `entry` = '46944';
UPDATE `creature_template` SET `minlevel` = '85', `maxlevel` = '85', `exp` = '3', `faction_A` = '2306', `faction_H` = '2306', `mindmg` = '500', `maxdmg` = '750', `attackpower` = '187', `dmg_multiplier` = '35', `baseattacktime` = '2000', `unit_flags` = '33344', `type_flags` = '2147483648', `dynamicflags` = '4', `VehicleId` = '1269', `AIName` = 'SmartAI' WHERE `entry` = '46945';
UPDATE `creature_template` SET `minlevel` = '85', `maxlevel` = '85', `exp` = '3', `faction_A` = '2338', `faction_H` = '2338', `mindmg` = '500', `maxdmg` = '750', `attackpower` = '187', `dmg_multiplier` = '35', `baseattacktime` = '2000', `unit_flags` = '33344', `type_flags` = '2147483648', `dynamicflags` = '4', `VehicleId` = '1269', `AIName` = 'SmartAI' WHERE `entry` = '46946';
UPDATE `creature_template` SET `minlevel` = '85', `maxlevel` = '85', `exp` = '3', `faction_A` = '2146', `faction_H` = '2146', `mindmg` = '500', `maxdmg` = '750', `attackpower` = '187', `dmg_multiplier` = '35', `baseattacktime` = '2000', `unit_flags` = '33344', `type_flags` = '2147483648', `dynamicflags` = '4',`speed_walk` = '0.888888', `speed_run` = '1.5873', `AIName` = 'SmartAI' WHERE `entry` = '46947';
UPDATE `creature_template` SET `minlevel` = '85', `maxlevel` = '85', `exp` = '3', `faction_A` = '2146', `faction_H` = '2146', `mindmg` = '500', `maxdmg` = '750', `attackpower` = '187', `dmg_multiplier` = '35', `baseattacktime` = '2000', `unit_flags` = '33344', `type_flags` = '2147483648', `dynamicflags` = '4', `VehicleId` = '1279', `AIName` = 'SmartAI' WHERE `entry` = '46948';
UPDATE `creature_template` SET `faction_A` = '2146', `faction_H` = '2146', `speed_run` = '1.35714', `mindmg` = '550', `maxdmg` = '950', `attackpower` = '36', `dmg_multiplier` = '7', `baseattacktime` = '2000', `dynamicflags` = '4', `AIName` = 'SmartAI' WHERE `entry` = '47525';
UPDATE `creature_template` SET `faction_A` = '2146', `faction_H` = '2146', `mindmg` = '465', `maxdmg` = '697', `attackpower` = '174', `dmg_multiplier` = '37.7', `unit_flags` = '33344', `dynamicflags` = '4', `type` = '4', `type_flags` = '2147483648', `InhabitType` = '3', `AIName` = 'SmartAI' WHERE `entry` = '46949';
UPDATE `creature_template` SET `faction_A` = '1732', `faction_H` = '1732', `speed_run` = '1.35714', `mindmg` = '550', `maxdmg` = '950', `attackpower` = '36', `dmg_multiplier` = '7', `unit_flags` = '33536', `flags_extra` = '66' WHERE `entry` = '48392';
UPDATE `creature_template` SET `flags_extra` = '66' WHERE `entry` = '48391';
DELETE FROM `creature` WHERE `id` IN ('46935', '46936', '46944', '46945', '46946', '46947', '46948', '46949', '47525');
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
('6628451', '46935', '0', '1', '1', '0', '0', '-4204.6', '-5103.08', '25.642', '4.569', '90', '0', '0', '85239', '0', '0', '0', '0', '0'),
('6397236', '46936', '0', '1', '1', '0', '0', '-4211.27', '-5103.99', '25.873', '4.733', '90', '0', '0', '85239', '0', '0', '0', '0', '0');
DELETE FROM `smart_scripts` WHERE `entryorguid` IN ('46944', '46945', '46946', '46947', '46948', '46949', '47525') AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('46944','0','0','0','0','0','100','0','1000','1000','12000','15000','11','88482','0','0','0','0','0','18','8','0','0','0','0','0','0', "Nepenthe-Hurp'derp - cast Overhead Smash"),
('46944','0','1','0','0','0','100','0','30000','30000','30000','30000','11','91933','0','0','0','0','0','18','10','0','0','0','0','0','0', "Nepenthe-Hurp'derp - cast Intimidating Roar"),
('46944','0','2','0','0','0','100','0','15000','15000','20000','20000','11','83016','1','0','0','0','0','18','45','0','0','0','0','0','0', "Nepenthe-Hurp'derp - cast Whirlwind"),
('46944','0','3','0','6','0','100','0','0','0','0','0','15','27861','0','0','0','0','0','16','0','0','0','0','0','0','0', "Nepenthe-Hurp'derp - quest complete"),
('46944','0','4','0','6','0','100','0','0','0','0','0','15','27862','0','0','0','0','0','16','0','0','0','0','0','0','0', "Nepenthe-Hurp'derp - quest complete"),
('46944','0','5','0','6','0','100','0','0','0','0','0','15','27863','0','0','0','0','0','16','0','0','0','0','0','0','0', "Nepenthe-Hurp'derp - quest complete"),
('46945','0','0','0','1','0','100','1','1000','1000','125000','125000','1','0','0','0','0','0','0','1','0','0','0','0','0','0','0', "Nepenthe-Torg Drakeflayer - on spawn Say Line 0"),
('46945','0','1','2','0','0','100','0','5000','8000','12000','15000','11','80182','1','0','0','0','0','2','0','0','0','0','0','0','0', "Nepenthe-Torg Drakeflayer - cast Uppercut"),
('46945','0','2','0','61','0','100','0','0','0','0','0','1','1','0','0','0','0','0','1','0','0','0','0','0','0','0', "Nepenthe-Torg Drakeflayer - link Say Line 1"),
('46945','0','3','0','4','0','100','0','0','0','0','0','11','88288','1','0','0','0','0','2','0','0','0','0','0','0','0', "Nepenthe-Torg Drakeflayer - cast Charge"),
('46945','0','4','0','6','0','100','0','0','0','0','0','15','27864','0','0','0','0','0','16','0','0','0','0','0','0','0', "Nepenthe-Torg Drakeflayer - quest complete"),
('46946','0','0','0','1','0','100','1','1000','1000','125000','125000','1','0','0','0','0','0','0','1','0','0','0','0','0','0','0', "Nepenthe-Sully Kneecapper - on spawn Say Line 0"),
('46946','0','1','2','0','0','100','0','5000','8000','12000','15000','11','80182','1','0','0','0','0','2','0','0','0','0','0','0','0', "Nepenthe-Sully Kneecapper - cast Uppercut"),
('46946','0','2','0','61','0','100','0','0','0','0','0','1','1','0','0','0','0','0','1','0','0','0','0','0','0','0', "Nepenthe-Sully Kneecapper - link Say Line 1"),
('46946','0','3','0','4','0','100','0','0','0','0','0','11','88288','1','0','0','0','0','2','0','0','0','0','0','0','0', "Nepenthe-Sully Kneecapper - cast Charge"),
('46946','0','4','0','6','0','100','0','0','0','0','0','15','27865','0','0','0','0','0','16','0','0','0','0','0','0','0', "Nepenthe-Sully Kneecapper - quest complete"),
('46947','0','0','0','1','0','100','1','1000','1000','125000','125000','1','0','0','0','0','0','0','1','0','0','0','0','0','0','0', "Nepenthe-Cadaver Collage - on spawn Say Line 0"),
('46947','0','1','0','4','0','100','0','0','0','0','0','1','1','0','0','0','0','0','1','0','0','0','0','0','0','0', "Nepenthe-Cadaver Collage - on aggro Say Line 1"),
('46947','0','2','3','0','0','100','0','12000','12000','20000','26000','11','88605','0','0','0','0','0','2','0','0','0','0','0','0','0', "Nepenthe-Cadaver Collage - cast Repulsive Kick"),
('46947','0','3','0','61','0','100','0','0','0','0','0','1','2','0','0','0','0','0','1','0','0','0','0','0','0','0', "Nepenthe-Cadaver Collage - link Say Line 2"),
('46947','0','4','5','0','0','100','0','25000','25000','25000','25000','11','88615','0','0','0','0','0','18','40','0','0','0','0','0','0', "Nepenthe-Cadaver Collage - cast Inhale"),
('46947','0','5','0','61','0','100','0','0','0','0','0','1','3','0','0','0','0','0','1','0','0','0','0','0','0','0', "Nepenthe-Cadaver Collage - link Say Line 3"),
('46947','0','6','0','0','0','100','0','28000','28000','28000','28000','11','88607','1','0','0','0','0','18','40','0','0','0','0','0','0', "Nepenthe-Cadaver Collage - cast Belch"),
('46947','0','7','0','6','0','100','0','0','0','0','0','11','88614','0','0','0','0','0','1','0','0','0','0','0','0','0', "Nepenthe-Cadaver Collage - on death cast Plague Explosion"),
('46947','0','8','0','6','0','100','0','0','0','0','0','11','90447','2','0','0','0','0','1','0','0','0','0','0','0','0', "Nepenthe-Cadaver Collage - on death cast Poison Cloud"),
('46947','0','9','0','6','0','100','0','0','0','0','0','15','27866','0','0','0','0','0','16','0','0','0','0','0','0','0', "Nepenthe-Cadaver Collage - quest complete"),
('46948','0','0','0','1','0','100','1','1000','1000','125000','125000','1','0','0','0','0','0','0','1','0','0','0','0','0','0','0', "Nepenthe-Lord Geoffery Tulvan - on spawn Say Line 0"),
('46948','0','1','0','4','0','100','0','0','0','0','0','1','1','0','0','0','0','0','1','0','0','0','0','0','0','0', "Nepenthe-Lord Geoffery Tulvan - on aggro Say Line 1"),
('46948','0','2','3','0','0','100','0','40000','40000','120000','120000','11','88616','1','0','0','0','0','2','0','0','0','0','0','0','0', "Nepenthe-Lord Geoffery Tulvan - cast Undying Frenzy"),
('46948','0','3','0','61','0','100','0','0','0','0','0','1','2','0','0','0','0','0','1','0','0','0','0','0','0','0', "Nepenthe-Lord Geoffery Tulvan - link Say Line 2"),
('46948','0','4','0','0','0','100','0','8000','8000','11000','15000','11','80182','0','0','0','0','0','2','0','0','0','0','0','0','0', "Nepenthe-Lord Geoffery Tulvan - cast Uppercut"),
('46948','0','5','6','0','0','100','0','30000','30000','120000','120000','11','88619','1','0','0','0','0','2','0','0','0','0','0','0','0', "Nepenthe-Lord Geoffery Tulvan - cast Death by Peasant"),
('46948','0','6','0','61','0','100','0','0','0','0','0','1','3','0','0','0','0','0','1','0','0','0','0','0','0','0', "Nepenthe-Lord Geoffery Tulvan - link Say Line 3"),
('46948','0','7','0','6','0','100','0','0','0','0','0','15','27867','0','0','0','0','0','16','0','0','0','0','0','0','0', "Nepenthe-Lord Geoffery Tulvan - quest complete"),
('47525','0','0','0','1','0','100','1','1000','1000','125000','125000','1','0','0','0','0','0','0','1','0','0','0','0','0','0','0', "Nepenthe-Servant of Lord Geoffery - on spawn Say Line 0"),
('47525','0','1','0','4','0','100','0','0','0','0','0','1','1','0','0','0','0','0','1','0','0','0','0','0','0','0', "Nepenthe-Servant of Lord Geoffery - on aggro Say Line 1"),
('46949','0','0','1','0','0','100','0','8000','8000','14000','19000','11','90446','1','0','0','0','0','5','0','0','0','0','0','0','0', "Nepenthe-Emberscar the Devourer - cast Fireball"),
('46949','0','1','0','61','0','100','0','0','0','0','0','1','0','0','0','0','0','0','1','0','0','0','0','0','0','0', "Nepenthe-Emberscar the Devourer - link Say Line 0"),
('46949','0','2','3','0','0','100','0','15000','15000','25000','25000','11','90333','1','0','0','0','0','18','10','0','0','0','0','0','0', "Nepenthe-Emberscar the Devourer - cast Magmatic Fault"),
('46949','0','3','0','61','0','100','0','0','0','0','0','1','1','0','0','0','0','0','1','0','0','0','0','0','0','0', "Nepenthe-Emberscar the Devourer - link Say Line 1"),
('46949','0','4','5','0','0','100','0','19000','19000','35000','35000','11','90409','1','0','0','0','0','18','10','0','0','0','0','0','0', "Nepenthe-Emberscar the Devourer - cast Activate Pools"),
('46949','0','5','0','61','0','100','0','0','0','0','0','1','2','0','0','0','0','0','1','0','0','0','0','0','0','0', "Nepenthe-Emberscar the Devourer - link Say Line 2"),
('46949','0','6','0','6','0','100','0','0','0','0','0','15','27868','0','0','0','0','0','16','0','0','0','0','0','0','0', "Nepenthe-Emberscar the Devourer - quest complete");
DELETE FROM `creature_text` WHERE `entry` IN ('46944', '46945', '46946', '46947', '46948', '46949', '47525');
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('46945', '0', '0', "All of the highlands belong to the Dragonmaw, even this pit!", '14', '0', '100', '0', '0', '0', "Torg Drakeflayer"),
('46945', '1', '0', "Pitiful meat bags! Feel the full force of the Dragonmaw!", '14', '0', '100', '0', '0', '0', "Torg Drakeflayer"),
('46946', '0', '0', "My little sister could best the lot of ya. This ain't no arena. This is a nursery!", '14', '0', '100', '0', '0', '0', "Sully Kneecapper"),
('46946', '1', '0', "Perhaps ye filthy animals would like another taste o the dirt!", '14', '0', '100', '0', '0', '0', "Sully Kneecapper"),
('46947', '0', '0', "As you wish, Daddy!", '12', '0', '100', '0', '0', '0', "Cadaver Collage"),
('46947', '1', '0', "Calder said that if I kill you, I get to have your parts!", '14', '0', '100', '0', '0', '0', "Cadaver Collage"),
('46947', '2', '0', "Eww! Get away from me, you nasty thing!", '14', '0', '100', '0', '0', '0', "Cadaver Collage"),
('46947', '3', '0', "Oh! Too full... oh no...", '14', '0', '100', '0', '0', '0', "Cadaver Collage"),
('46948', '0', '0', "Grab a seat, chaps. Let me coach you on some true carnage!", '14', '0', '100', '0', '0', '0', "Lord Geoffery Tulvan"),
('46948', '1', '0', "Enough toying around! It's time to get my hands dirty!", '14', '0', '100', '0', '0', '0', "Lord Geoffery Tulvan"),
('46948', '2', '0', "I dare say I've had enough of this. Time to bring out... THE BEAST WITHIN!", '14', '0', '100', '0', '0', '0', "Lord Geoffery Tulvan"),
('46948', '3', '0', "Why hello chaps, I have a not so surprising surprise for you this eve.", '14', '0', '100', '0', '0', '0', "Lord Geoffery Tulvan"),
('47525', '0', '0', "Spot of tea, gov'na?", '12', '0', '100', '0', '0', '0', "Servant of Lord Geoffery"),
('47525', '1', '0', "I'm going to dust you into oblivion!", '12', '0', '100', '0', '0', '0', "Servant of Lord Geoffery"),
('46949', '0', '0', "Even the skies burn with my fury!", '14', '0', '100', '0', '0', '0', "Emberscar the Devourer"),
('46949', '1', '0', "Burn in the liquid heat of the Firelands!", '14', '0', '100', '0', '0', '0', "Emberscar the Devourer"),
('46949', '2', '0', "This land shall be purged in the Twilight's Flame!", '14', '0', '100', '0', '0', '0', "Emberscar the Devourer");
UPDATE `quest_template` SET `ExclusiveGroup` = '27861', `NextQuestId` = '0', `PrevQuestId` = '9977', `Flags` = '130', `QuestGiverPortrait` = '20856', `QuestTurnInPortrait` = '12829', `OfferRewardText` = "Not bad, friend. You might make some gold out here - if you manage to stay alive.", `QuestGiverTargetName` = "Hurp'derp", `QuestGiverTextWindow` = "The Bloodeye Clan's contribution to combatant crushing.", `QuestTurnTargetName` = "Wodin", `QuestTurnTextWindow` = "Gurg's right hand man.", `SpecialFlags` = '2', `StartScript` = '27863', `CompleteScript` = '27863', `WDBVerified` = '15595' WHERE `Id` = '27861';
UPDATE `quest_template` SET `ExclusiveGroup` = '27861', `NextQuestId` = '0', `PrevQuestId` = '12948', `Flags` = '130', `QuestGiverPortrait` = '20856', `QuestTurnInPortrait` = '12829', `OfferRewardText` = "Not bad, friend. You might make some gold out here - if you manage to stay alive.", `QuestGiverTargetName` = "Hurp'derp", `QuestGiverTextWindow` = "The Bloodeye Clan's contribution to combatant crushing.", `QuestTurnTargetName` = "Wodin", `QuestTurnTextWindow` = "Gurg's right hand man.", `SpecialFlags` = '2', `StartScript` = '27863', `CompleteScript` = '27863', `WDBVerified` = '15595' WHERE `Id` = '27862';
UPDATE `quest_template` SET `ExclusiveGroup` = '27861', `NextQuestId` = '0', `Flags` = '130', `SpecialFlags` = '2', `StartScript` = `Id`, `CompleteScript` = `Id`, `WDBVerified` = '15595' WHERE `Id` = '27863';
UPDATE `quest_template` SET `RequiredRaces` = '2098253', `PrevQuestId` = '0', `NextQuestId` = '27866', `Flags` = '135331970', `SpecialFlags` = '2', `StartScript` = `Id`, `CompleteScript` = `Id`, `WDBVerified` = '15595' WHERE `Id` = '27864';
UPDATE `quest_template` SET `RequiredRaces` = '946', `PrevQuestId` = '0', `NextQuestId` = '27866', `Flags` = '135331970', `SpecialFlags` = '2', `StartScript` = `Id`, `CompleteScript` = `Id`, `WDBVerified` = '15595' WHERE `Id` = '27865';
UPDATE `quest_template` SET `Flags` = '137429122', `SpecialFlags` = '2', `StartScript` = `Id`, `CompleteScript` = `Id`, `WDBVerified` = '15595' WHERE `Id` = '27866';
UPDATE `quest_template` SET `PrevQuestId` = '27866', `Flags` = '135331970', `SpecialFlags` = '2', `StartScript` = `Id`, `CompleteScript` = `Id`, `WDBVerified` = '15595' WHERE `Id` = '27867';
UPDATE `quest_template` SET `PrevQuestId` = '27867', `Flags` = '134283394', `SpecialFlags` = '2', `StartScript` = `Id`, `CompleteScript` = `Id`, `WDBVerified` = '15595' WHERE `Id` = '27868';
UPDATE `quest_template` SET `RequiredRaces` = '946', `WDBVerified` = '15595' WHERE `Id` = '28038';
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN ('19', '20') AND `SourceEntry` IN ('27864', '27865');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
('19','0','27864','0','8','27861','0','0','0','',"Accepting The Crucible of Carnage: The Deadly Dragonmaw! requires The Crucible of Carnage: The Bloodeye Bruiser! (Champion of Ring of Blood) to be rewarded"),
('19','0','27864','1','8','27862','0','0','0','',"Accepting The Crucible of Carnage: The Deadly Dragonmaw! requires The Crucible of Carnage: The Bloodeye Bruiser! (Champion of Anguish) to be rewarded"),
('19','0','27864','2','8','27863','0','0','0','',"Accepting The Crucible of Carnage: The Deadly Dragonmaw! requires The Crucible of Carnage: The Bloodeye Bruiser! (Newcomer) to be rewarded"),
('19','0','27865','0','8','27861','0','0','0','',"Accepting The Crucible of Carnage: The Wayward Wildhammer! requires The Crucible of Carnage: The Bloodeye Bruiser! (Champion of Ring of Blood) to be rewarded"),
('19','0','27865','1','8','27862','0','0','0','',"Accepting The Crucible of Carnage: The Wayward Wildhammer! requires The Crucible of Carnage: The Bloodeye Bruiser! (Champion of Anguish) to be rewarded"),
('19','0','27865','2','8','27863','0','0','0','',"Accepting The Crucible of Carnage: The Wayward Wildhammer! requires The Crucible of Carnage: The Bloodeye Bruiser! (Newcomer) to be rewarded"),
('20','0','27864','0','8','27861','0','0','0','',"Quest mark for The Crucible of Carnage: The Deadly Dragonmaw! requires The Crucible of Carnage: The Bloodeye Bruiser! (Champion of Ring of Blood) to be rewarded"),
('20','0','27864','1','8','27862','0','0','0','',"Quest mark for The Crucible of Carnage: The Deadly Dragonmaw! requires The Crucible of Carnage: The Bloodeye Bruiser! (Champion of Anguish) to be rewarded"),
('20','0','27864','2','8','27863','0','0','0','',"Quest mark for The Crucible of Carnage: The Deadly Dragonmaw! requires The Crucible of Carnage: The Bloodeye Bruiser! (Newcomer) to be rewarded"),
('20','0','27865','0','8','27861','0','0','0','',"Quest mark for The Crucible of Carnage: The Wayward Wildhammer! requires The Crucible of Carnage: The Bloodeye Bruiser! (Champion of Ring of Blood) to be rewarded"),
('20','0','27865','1','8','27862','0','0','0','',"Quest mark for The Crucible of Carnage: The Wayward Wildhammer! requires The Crucible of Carnage: The Bloodeye Bruiser! (Champion of Anguish) to be rewarded"),
('20','0','27865','2','8','27863','0','0','0','',"Quest mark for The Crucible of Carnage: The Wayward Wildhammer! requires The Crucible of Carnage: The Bloodeye Bruiser! (Newcomer) to be rewarded");
DELETE FROM `creature_questrelation` WHERE `quest` IN ('27861', '27862');
INSERT INTO `creature_questrelation` (`id`, `quest`) VALUES
('46935', '27861'),
('46935', '27862');
DELETE FROM `creature_involvedrelation` WHERE `quest` IN ('27861', '27862');
INSERT INTO `creature_involvedrelation` (`id`, `quest`) VALUES
('46936', '27861'),
('46936', '27862');
DELETE FROM `quest_start_scripts` WHERE `id` BETWEEN '27863' AND '27868';
INSERT INTO `quest_start_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`, `dataint`, `x`, `y`, `z`, `o`) VALUES
('27863','0','0','12','0','2000005409','0','0','0','0'),
('27863','2','10','46944','120000','0','-4194.99','-5143.27','-7.73657','0.612491'),
('27863','5','0','14','0','2000005410','0','0','0','0'),
('27864','0','0','14','0','2000005413','0','0','0','0'),
('27864','2','10','46945','120000','0','-4194.99','-5143.27','-7.73657','0.612491'),
('27865','0','0','14','0','2000005411','0','0','0','0'),
('27865','5','10','46946','120000','0','-4183.06','-5159.28','-7.7328','1.86'),
('27866','0','0','14','0','2000005416','0','0','0','0'),
('27866','2','10','46947','120000','0','-4194.99','-5143.27','-7.73657','0.612491'),
('27867','0','0','14','0','2000005418','0','0','0','0'),
('27867','2','10','46948','120000','0','-4194.99','-5143.27','-7.73657','0.612491'),
('27868','0','0','14','0','2000005422','0','0','0','0'),
('27868','2','10','46949','120000','0','-4194.99','-5143.27','-7.73657','0.612491'),
('27868','5','0','14','0','2000005420','0','0','0','0');
DELETE FROM `quest_end_scripts` WHERE `id` BETWEEN '27863' AND '27868';
INSERT INTO `quest_end_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`, `dataint`, `x`, `y`, `z`, `o`) VALUES
('27863','5','0','14','0','2000005423','0','0','0','0'),
('27864','0','0','14','0','2000005414','0','0','0','0'),
('27865','0','0','14','0','2000005412','0','0','0','0'),
('27866','0','0','14','0','2000005417','0','0','0','0'),
('27867','0','0','14','0','2000005419','0','0','0','0'),
('27868','0','0','14','0','2000005421','0','0','0','0');
DELETE FROM `db_script_string` WHERE `entry` BETWEEN '2000005409' AND '2000005423';
INSERT INTO `db_script_string` (`entry`, `content_default`, `content_loc1`, `content_loc2`, `content_loc3`, `content_loc4`, `content_loc5`, `content_loc6`, `content_loc7`, `content_loc8`) VALUES
('2000005409',"The grand Crucible of Carnage awaits, $N. Remember, once a battle starts you have to stay in the arena. WIN OR DIE!",NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL),
('2000005410',"Here we are once again, ladies and gentlemen. The epic struggle between life and death in the Crucible of Carnage! For this round we have $N versus... a really fat ogre? Wait, seriously?! That's all we could come up with on short notice? What am I paying you for?",NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL),
('2000005411',"I've got a LITTLE somethin' special for ya this time, folks! You aren't half the man of this half-man! $N vs. the vicious Wildhammer... SULLY KNEECAPPER!!!",NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL),
('2000005412',"Ladies and gentlemen, these deliverers of dismemberment have come out VICTORIOUS! Bets on the next round start now! Let's get this money flowin'.",NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL),
('2000005413',"The battle is about to begin! $N vs. the vicious Dragonmaw, Torg Drakeflayer! I THINK he's vicious anyway - hard to tell. I just let him because they let us take over their old arena here. Here's hoping for some blood!",NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL),
('2000005414',"OOOOOOOH! Check that mess out! Amazing win! Way to stick it through him!",NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL),
('2000005416',"Imagine my surprise when I was approached by the genius forsaken, Calder Gray, and propsitioned with a combatant made of all the best features of our previous champions... LITERALLY! Who could refuse a chance to challenge CALDER'S CREATION?!",NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL),
('2000005417',"I felt that one from the stands! I think we have a clear winner here boys, and the bodyparts littering the arena agree.",NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL),
('2000005418',"Hailing from the semi-distant wreck of a landscape that was once Gilneas, our champion arises! Keep your pants up $N, you don't want to show this guy a full moon!",NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL),
('2000005419',"There's no denying it - they really put that dog down! So much for our former champion!",NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL),
('2000005420',"The Twilight's Hammer: happy to serve local nefarious schemes anytime, anywhere. And today is no exception! Our final combatant hails from the not so distant Bastion of Twilight! Or is it the Twilight Bastion... bah, who cares!",NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL),
('2000005421',"I DON'T BELIEVE IT! WE HAVE A NEW CHAMPION OF CARNAGE!!! Our big, bad beefy challenger has been defeated by a ragtag crew of nobodies! Incredible finish!",NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL),
('2000005422',"It looks like we have one more challenger yet to face though, so let's get those wagers in!",NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL),
('2000005423',"Once a match starts there's two ways out: WIN OR DIE! Fleeing is not an option!",NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL);
-- Quests - Only one from Lower City dailies will available each day
DELETE FROM `game_event` WHERE `eventEntry` BETWEEN '100' AND '123';
INSERT INTO `game_event` (`eventEntry`, `start_time`, `end_time`, `occurence`, `length`, `holiday`, `description`, `world_event`) VALUES
('100','2013-04-11 02:00:00','2020-12-29 23:00:00','23040','1440','0','Daily Heroic AuchenaiCrypts','0'),
('101','2013-04-07 02:00:00','2020-12-29 23:00:00','23040','1440','0','Daily Heroic HellfireRamparts','0'),
('102','2013-04-09 02:00:00','2020-12-29 23:00:00','23040','1440','0','Daily Heroic Mana-Tombs','0'),
('103','2013-04-10 02:00:00','2020-12-29 23:00:00','23040','1440','0','Daily Heroic OldHillsbrad','0'),
('104','2013-04-12 02:00:00','2020-12-29 23:00:00','23040','1440','0','Daily Heroic SethekkHalls','0'),
('105','2013-04-06 02:00:00','2020-12-29 23:00:00','23040','1440','0','Daily Heroic ShadowLabyrinth','0'),
('106','2013-04-14 02:00:00','2020-12-29 23:00:00','23040','1440','0','Daily Heroic Arcatraz','0'),
('107','2013-04-05 02:00:00','2020-12-29 23:00:00','23040','1440','0','Daily Heroic BloodFurnace','0'),
('108','2013-04-08 02:00:00','2020-12-29 23:00:00','23040','1440','0','Daily Heroic Mechanar','0'),
('109','2013-04-13 02:00:00','2020-12-29 23:00:00','23040','1440','0','Daily Heroic SlavePens','0'),
('110','2013-04-16 02:00:00','2020-12-29 23:00:00','23040','1440','0','Daily Heroic Steamvault','0'),
('111','2013-04-01 03:00:00','2020-12-29 23:00:00','23040','1440','0','Daily Heroic Underbog','0'),
('112','2013-04-03 02:00:00','2020-12-29 23:00:00','23040','1440','0','Daily Heroic BlackMorass','0'),
('113','2013-04-02 03:00:00','2020-12-29 23:00:00','23040','1440','0','Daily Heroic Botanica','0'),
('114','2013-04-04 02:00:00','2020-12-29 23:00:00','23040','1440','0','Daily Heroic ShatteredHalls','0'),
('115','2013-04-15 02:00:00','2020-12-29 23:00:00','23040','1440','0','Daily Heroic MagistersTerrace','0'),
('116','2013-04-16 02:00:00','2020-12-29 23:00:00','11520','1440','0','Daily Steamvault','0'),
('117','2013-04-01 03:00:00','2020-12-29 23:00:00','11520','1440','0','Daily Shattered Halls','0'),
('118','2013-04-16 02:00:00','2020-12-29 23:00:00','11520','1440','0','Daily Mechanar','0'),
('119','2013-04-01 03:00:00','2020-12-29 23:00:00','11520','1440','0','Daily Botanica','0'),
('120','2013-04-16 02:00:00','2020-12-29 23:00:00','11520','1440','0','Daily Black Morass','0'),
('121','2013-04-01 03:00:00','2020-12-29 23:00:00','11520','1440','0','Daily Arcatraz','0'),
('122','2013-04-01 03:00:00','2020-12-29 23:00:00','11520','1440','0','Daily Shadow Labyrinth','0'),
('123','2013-04-16 02:00:00','2020-12-29 23:00:00','11520','1440','0','Daily Magisters Terrace','0');
DELETE FROM `game_event_creature_quest` WHERE `id` IN ('24369', '24370');
INSERT INTO `game_event_creature_quest` (`eventEntry`, `id`, `quest`) VALUES
('100','24369','11374'),('101','24369','11354'),('102','24369','11373'),('103','24369','11378'),
('104','24369','11372'),('105','24369','11375'),('106','24369','11388'),('107','24369','11362'),('108','24369','11386'),
('109','24369','11368'),('110','24369','11370'),('111','24369','11369'),('112','24369','11382'),('113','24369','11384'),
('114','24369','11363'),('115','24369','11499'),('116','24370','11371'),('117','24370','11364'),('118','24370','11387'),
('119','24370','11385'),('120','24370','11383'),('121','24370','11389'),('122','24370','11376'),('123','24370','11500');
/* to do: add hologram spawns for each day
and fix: His quests can be picked up one day and done on some later day, but you will be unable to get a second quest from him while you still have the first, and you may not get a new quest on the same day you hand one in.

SET @POOL_ID := 356;
DELETE FROM `pool_template` WHERE `entry` IN (@POOL_ID, @POOL_ID+1);
INSERT INTO `pool_template` (`entry`,`max_limit`,`description`) VALUES
(@POOL_ID,'1','Wind Trader Zhareem - Daily Quests'),
(@POOL_ID+1,'1','Nether-Stalker Mah''duun - Daily Quests');
DELETE FROM `pool_quest` WHERE `entry` IN ('11369','11384','11382','11363','11362','11375','11354','11386','11373','11378','11374','11372','11368','11388','11499','11370') AND `pool_entry` = @POOL_ID;
DELETE FROM `pool_quest` WHERE `entry` IN ('11389','11371','11376','11383','11364','11500','11385','11387') AND `pool_entry` = @POOL_ID+1;
INSERT INTO `pool_quest` (`entry`,`pool_entry`,`description`) VALUES
('11369',@POOL_ID,'Wanted: A Black Stalker Egg'),
('11384',@POOL_ID,'Wanted: A Warp Splinter Clipping'),
('11382',@POOL_ID,'Wanted: Aeonus''s Hourglass'),
('11363',@POOL_ID,'Wanted: Bladefist''s Seal'),
('11362',@POOL_ID,'Wanted: Keli''dan''s Feathered Stave'),
('11375',@POOL_ID,'Wanted: Murmur''s Whisper'),
('11354',@POOL_ID,'Wanted: Nazan''s Riding Crop'),
('11386',@POOL_ID,'Wanted: Pathaleon''s Projector'),
('11373',@POOL_ID,'Wanted: Shaffar''s Wondrous Pendant'),
('11378',@POOL_ID,'Wanted: The Epoch Hunter''s Head'),
('11374',@POOL_ID,'Wanted: The Exarch''s Soul Gem'),
('11372',@POOL_ID,'Wanted: The Headfeathers of Ikiss'),
('11368',@POOL_ID,'Wanted: The Heart of Quagmirran'),
('11388',@POOL_ID,'Wanted: The Scroll of Skyriss'),
('11499',@POOL_ID,'Wanted: The Signet Ring of Prince Kael''thas'),
('11370',@POOL_ID,'Wanted: The Warlord''s Treatise'),
('11389',@POOL_ID+1,'Wanted: Arcatraz Sentinels'),
('11371',@POOL_ID+1,'Wanted: Coilfang Myrmidons'),
('11376',@POOL_ID+1,'Wanted: Malicious Instructors'),
('11383',@POOL_ID+1,'Wanted: Rift Lords'),
('11364',@POOL_ID+1,'Wanted: Shattered Hand Centurions'),
('11500',@POOL_ID+1,'Wanted: Sisters of Torment'),
('11385',@POOL_ID+1,'Wanted: Sunseeker Channelers'),
('11387',@POOL_ID+1,'Wanted: Tempest-Forge Destroyers');*/
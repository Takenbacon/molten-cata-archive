-- [c++ and SQL] Jewelcrafting - Gem Perfection implemented (Feedback #9571)
DELETE FROM `spell_learn_spell` WHERE `SpellID` = 55534;
INSERT INTO `spell_learn_spell` (`entry`, `SpellID`, `Active`) VALUES
(51311, 55534, 1);
ALTER TABLE `skill_extra_item_template` ADD (`newItemId` mediumint(8) unsigned NOT NULL DEFAULT 0);
DELETE FROM `skill_extra_item_template` WHERE `requiredSpecialization` = 55534;
INSERT INTO `skill_extra_item_template` (`spellId`, `requiredSpecialization`, `additionalCreateChance`, `additionalMaxNum`, `newItemId`) VALUES

-- Blue
(73230,	55534,	20,	1,	52168),	 -- Perfect Rigid Zephyrite
(73227,	55534,	20,	1,	52171),	 -- Perfect Solid Zephyrite
(73228,	55534,	20,	1,	52170),	 -- Perfect Sparkling Zephyrite
(73229,	55534,	20,	1,	52169),	 -- Perfect Stormy Zephyrite
-- Green
(73277,	55534,	20,	1,	52133),	 -- Perfect Forceful Jasper
(73274,	55534,	20,	1,	52136),	 -- Perfect Jagged Jasper
(73278,	55534,	20,	1,	52132),	 -- Perfect Lightning Jasper
(73273,	55534,	20,	1,	52137),	 -- Perfect Nimble Jasper
(73275,	55534,	20,	1,	52135),	 -- Perfect Piercing Jasper
(73279,	55534,	20,	1,	52131),	 -- Perfect Puissant Jasper
(73272,	55534,	20,	1,	52138),	 -- Perfect Regal Jasper
(73281,	55534,	20,	1,	52129),	 -- Perfect Sensei's Jasper
(73276,	55534,	20,	1,	52134),	 -- Perfect Steady Jasper
(73280,	55534,	20,	1,	52130),	 -- Perfect Zen Jasper
-- Orange
(73268,	55534,	20,	1,	52142),	 -- Perfect Adept Hessonite
(73270,	55534,	20,	1,	52140),	 -- Perfect Artful Hessonite
(73262,	55534,	20,	1,	52148),	 -- Perfect Deadly Hessonite
(73265,	55534,	20,	1,	52145),	 -- Perfect Deft Hessonite
(73264,	55534,	20,	1,	52146),	 -- Perfect Fierce Hessonite
(73269,	55534,	20,	1,	52141),	 -- Perfect Fine Hessonite
(73260,	55534,	20,	1,	52149),	 -- Perfect Inscribed Hessonite
(73271,	55534,	20,	1,	52139),	 -- Perfect Keen Hessonite
(73258,	55534,	20,	1,	52151),	 -- Perfect Polished Hessonite
(73263,	55534,	20,	1,	52147),	 -- Perfect Potent Hessonite
(73266,	55534,	20,	1,	52144),	 -- Perfect Reckless Hessonite
(73259,	55534,	20,	1,	52150),	 -- Perfect Resolute Hessonite
(73267,	55534,	20,	1,	52143),	 -- Perfect Skillful Hessonite
-- Purple
(73250,	55534,	20,	1,	52152),	 -- Perfect Accurate Nightstone
(73242,	55534,	20,	1,	52160),	 -- Perfect Defender's Nightstone
(73246,	55534,	20,	1,	52156),	 -- Perfect Etched Nightstone
(73247,	55534,	20,	1,	52155),	 -- Perfect Glinting Nightstone
(73244,	55534,	20,	1,	52158),	 -- Perfect Guardian's Nightstone
(73245,	55534,	20,	1,	52157),	 -- Perfect Purified Nightstone
(73248,	55534,	20,	1,	52154),	 -- Perfect Retaliating Nightstone
(73241,	55534,	20,	1,	52161),	 -- Perfect Shifting Nightstone
(73240,	55534,	20,	1,	52162),	 -- Perfect Sovereign Nightstone
(73243,	55534,	20,	1,	52159),	 -- Perfect Timeless Nightstone
(73249,	55534,	20,	1,	52153),	 -- Perfect Veiled Nightstone
-- Red
(73222,	55534,	20,	1,	52176),	 -- Perfect Bold Carnelian
(73225,	55534,	20,	1,	52173),	 -- Perfect Brilliant Carnelian
(73223,	55534,	20,	1,	52175),	 -- Perfect Delicate Carnelian
(73224,	55534,	20,	1,	52174),	 -- Perfect Flashing Carnelian
(73226,	55534,	20,	1,	52172),	 -- Perfect Precise Carnelian
-- Yellow
(73239,	55534,	20,	1,	52163),	 -- Perfect Fractured Alicite
(73233,	55534,	20,	1,	52165),	 -- Perfect Mystic Alicite
(73234,	55534,	20,	1,	52164),	 -- Perfect Quick Alicite
(73232,	55534,	20,	1,	52166),	 -- Perfect Smooth Alicite
(73231,	55534,	20,	1,	52167),	 -- Perfect Subtle Alicite
-- Blue
(53854,	55534,	20,	1,	41447),	 -- Perfect Rigid Chalcedony
(53934,	55534,	20,	1,	41441),	 -- Perfect Solid Chalcedony
(53940,	55534,	20,	1,	41440),	 -- Perfect Sparkling Chalcedony
(53941,	55534,	20,	1,	41442),	 -- Perfect Sparkling Chalcedony
(53943,	55534,	20,	1,	41443),	 -- Perfect Stormy Chalcedony
-- Green
(53925,	55534,	20,	1,	41465),	 -- Perfect Energized Dark Jade
(53930,	55534,	20,	1,	41467),	 -- Perfect Energized Dark Jade
(53920,	55534,	20,	1,	41466),	 -- Perfect Forceful Dark Jade
(53870,	55534,	20,	1,	41456),	 -- Perfect Jagged Dark Jade
(53916,	55534,	20,	1,	41468),	 -- Perfect Jagged Dark Jade
(53923,	55534,	20,	1,	41469),	 -- Perfect Lightning Dark Jade
(53928,	55534,	20,	1,	41475),	 -- Perfect Lightning Dark Jade
(53922,	55534,	20,	1,	41470),	 -- Perfect Misty Dark Jade
(53927,	55534,	20,	1,	41477),	 -- Perfect Misty Dark Jade
(53917,	55534,	20,	1,	41481),	 -- Perfect Nimble Dark Jade
(53931,	55534,	20,	1,	41472),	 -- Perfect Radiant Dark Jade
(53932,	55534,	20,	1,	41478),	 -- Perfect Radiant Dark Jade
(53868,	55534,	20,	1,	41458),	 -- Perfect Regal Dark Jade
(53918,	55534,	20,	1,	41464),	 -- Perfect Regal Dark Jade
(53933,	55534,	20,	1,	41474),	 -- Perfect Shattered Dark Jade
(53919,	55534,	20,	1,	41476),	 -- Perfect Steady Dark Jade
(53924,	55534,	20,	1,	41471),	 -- Perfect Turbid Dark Jade
(53929,	55534,	20,	1,	41480),	 -- Perfect Turbid Dark Jade
-- Orange
(53874,	55534,	20,	1,	41483),	 -- Perfect Champion's Huge Citrine
(53877,	55534,	20,	1,	41429),	 -- Perfect Deadly Huge Citrine
(53886,	55534,	20,	1,	41484),	 -- Perfect Deadly Huge Citrine
(53880,	55534,	20,	1,	41485),	 -- Perfect Deft Huge Citrine
(53889,	55534,	20,	1,	41501),	 -- Perfect Deft Huge Citrine
(53876,	55534,	20,	1,	41489),	 -- Perfect Fierce Huge Citrine
(53872,	55534,	20,	1,	41492),	 -- Perfect Inscribed Huge Citrine
(53879,	55534,	20,	1,	41487),	 -- Perfect Lucent Huge Citrine
(53888,	55534,	20,	1,	41493),	 -- Perfect Lucent Huge Citrine
(53882,	55534,	20,	1,	41495),	 -- Perfect Potent Huge Citrine
(53885,	55534,	20,	1,	41497),	 -- Perfect Reckless Huge Citrine
(53893,	55534,	20,	1,	41498),	 -- Perfect Resolute Huge Citrine
(53875,	55534,	20,	1,	41499),	 -- Perfect Resplendent Huge Citrine
(53890,	55534,	20,	1,	41490),	 -- Perfect Stalwart Huge Citrine
(53891,	55534,	20,	1,	41500),	 -- Perfect Stalwart Huge Citrine
(53884,	55534,	20,	1,	41486),	 -- Perfect Willful Huge Citrine
-- Purple
(53892,	55534,	20,	1,	41482),	 -- Perfect Accurate Shadow Crystal
(53869,	55534,	20,	1,	41451),	 -- Perfect Defender's Shadow Crystal
(53873,	55534,	20,	1,	41488),	 -- Perfect Etched Shadow Crystal
(53861,	55534,	20,	1,	41454),	 -- Perfect Glinting Shadow Crystal
(53867,	55534,	20,	1,	41462),	 -- Perfect Glinting Shadow Crystal
(53878,	55534,	20,	1,	41491),	 -- Perfect Glinting Shadow Crystal
(53887,	55534,	20,	1,	41496),	 -- Perfect Glinting Shadow Crystal
(53871,	55534,	20,	1,	41453),	 -- Perfect Guardian's Shadow Crystal
(53865,	55534,	20,	1,	41455),	 -- Perfect Mysterious Shadow Crystal
(53863,	55534,	20,	1,	41457),	 -- Perfect Purified Shadow Crystal
(53864,	55534,	20,	1,	41459),	 -- Perfect Purified Shadow Crystal
(53921,	55534,	20,	1,	41463),	 -- Perfect Purified Shadow Crystal
(53926,	55534,	20,	1,	41473),	 -- Perfect Purified Shadow Crystal
(53860,	55534,	20,	1,	41450),	 -- Perfect Shifting Shadow Crystal
(53866,	55534,	20,	1,	41460),	 -- Perfect Shifting Shadow Crystal
(53859,	55534,	20,	1,	41461),	 -- Perfect Sovereign Shadow Crystal
(53862,	55534,	20,	1,	41452),	 -- Perfect Timeless Shadow Crystal
(53894,	55534,	20,	1,	41479),	 -- Perfect Timeless Shadow Crystal
(53883,	55534,	20,	1,	41502),	 -- Perfect Veiled Shadow Crystal
-- Red
(53831,	55534,	20,	1,	41432),	 -- Perfect Bold Bloodstone
(53834,	55534,	20,	1,	41438),	 -- Perfect Brilliant Bloodstone
(53852,	55534,	20,	1,	41444),	 -- Perfect Brilliant Bloodstone
(53832,	55534,	20,	1,	41433),	 -- Perfect Delicate Bloodstone
(53835,	55534,	20,	1,	41434),	 -- Perfect Delicate Bloodstone
(53844,	55534,	20,	1,	41435),	 -- Perfect Flashing Bloodstone
(54017,	55534,	20,	1,	41437),	 -- Perfect Precise Bloodstone
-- Yellow
(39917,	55534,	20,	1,	41445),	 -- Perfect Mystic Sun Crystal
(39918,	55534,	20,	1,	41446),	 -- Perfect Quick Sun Crystal
(39909,	55534,	20,	1,	41436),	 -- Perfect Smooth Sun Crystal
(39914,	55534,	20,	1,	41448),	 -- Perfect Smooth Sun Crystal
(39907,	55534,	20,	1,	41439),	 -- Perfect Subtle Sun Crystal
(39916,	55534,	20,	1,	41449);	 -- Perfect Subtle Sun Crystal

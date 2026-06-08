DELETE FROM `instance_encounters` WHERE `map` IN (720, 757, 859, 938, 939, 940, 967);
DELETE FROM `instance_encounters` WHERE `map` = 608 AND `difficulty` = 1 AND `index` IN (1, 2);
INSERT INTO `instance_encounters` (`map`, `index`, `difficulty`, `name`, `type`, `entry`, `dungeon`) VALUES
/* Firelands */
(720, 0, 0, 'Majordomo Staghelm', 0, 52571, 0),
(720, 1, 0, 'Beth''tilac', 0, 52498, 0),
(720, 2, 0, 'Baleroc', 0, 53494, 0),
(720, 3, 0, 'Ragnaros', 0, 52409, 361),
(720, 4, 0, 'Lord Rhyolith', 0, 52558, 0),
(720, 5, 0, 'Shannox', 0, 53691, 0),
(720, 6, 0, 'Alysrazor', 0, 52530, 0),
/* Firelands H */
(720, 0, 1, 'Majordomo Staghelm', 0, 52571, 0),
(720, 1, 1, 'Beth''tilac', 0, 52498, 0),
(720, 2, 1, 'Baleroc', 0, 53494, 0),
(720, 3, 1, 'Ragnaros', 0, 52409, 362),
(720, 4, 1, 'Lord Rhyolith', 0, 52558, 0),
(720, 5, 1, 'Shannox', 0, 53691, 0),
(720, 6, 1, 'Alysrazor', 0, 52530, 0),
/* Baradin Hold */
(757, 0, 0, 'Argaloth', 0, 47120, 0),
(757, 1, 0, 'Occu''thar', 0, 52363, 0),
(757, 2, 0, 'Alizabal', 0, 55869, 328),
/* Baradin Hold H */
(757, 0, 1, 'Argaloth', 0, 47120, 0),
(757, 1, 1, 'Occu''thar', 0, 52363, 0),
(757, 2, 1, 'Alizabal', 0, 55869, 329),
/* Violet Hold H (missing entries) */
(608, 1, 1, 'Second Prisoner', 0, 29316, 0),
(608, 2, 1, 'Cyanigosa', 0, 31134, 221),
/* Zul''Gurub H */
(859, 0, 1, 'High Priest Venoxis', 0, 52155, 0),
(859, 1, 1, 'Bloodlord Mandokir', 0, 52151, 0),
(859, 2, 1, 'High Priestess Kilnara', 0, 52059, 0),
(859, 3, 1, 'Zanzil', 0, 52053, 0),
(859, 4, 1, 'Jin''do the Godbreaker', 0, 52148, 334),
/* End Time H */
(938, 1, 1, 'Second Echo', 0, 9999, 0),
(938, 2, 1, 'First Echo', 0, 9999, 0),
(938, 4, 1, 'Murozond', 0, 54432, 435),
/* Well of Eternity H */
(939, 0, 1, 'Peroth''arn', 0, 55085, 0),
(939, 1, 1, 'Queen Azshara', 0, 54853, 0),
(939, 2, 1, 'Mannoroth', 0, 54969, 437),
/* Hour of Twilight H */
(940, 0, 1, 'Arcurion', 0, 54590, 0),
(940, 1, 1, 'Archbishop Benedictus', 0, 54938, 439),
(940, 2, 1, 'Asira Dawnslayer', 0, 54968, 0),
/* Dragon Soul (The Siege of Wyrmrest Temple H) */
(967, 1, 1, 'Morchok', 0, 55265, 0),
(967, 2, 1, 'Warlord Zon''ozz', 0, 55308, 0),
(967, 3, 1, 'Yor''sahj the Unsleeping', 0, 55312, 0),
(967, 4, 1, 'Hagara', 0, 55689, 416),
/* Dragon Soul (Fall of Deathwing H) */
(967, 0, 1, 'Spine of Deathwing', 0, 53879, 0),
(967, 5, 1, 'Ultraxion', 0, 55294, 0),
(967, 6, 1, 'Warmaster Blackhorn', 0, 56427, 0),
(967, 7, 1, 'Madness of Deathwing', 0, 56173, 417);

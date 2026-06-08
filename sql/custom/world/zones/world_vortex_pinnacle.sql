/*---------------------------------------------------------------------------------------------------------------*/
/*                                             VORTEX PINNACLE                                                   */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM `creature_template_mount` WHERE `entry` IN
(
    43873,43874,43875,43876,43878,43879,45455,45477,45478,45504,45572,45704,45705,45912,45913,45915,
    45916,45917,45918,45919,45920,45922,45923,45924,45925,45926,45927,45928,45929,45930,45931,45932,
    45933,45935,45936,45981,47085,49943,51157,52019,45991,46007,47342,47305,42844,46387,46492
);

DELETE FROM `creature_template_aura` WHERE `entry` IN
(
    43873,43874,43875,43876,43878,43879,45455,45477,45478,45504,45572,45704,45705,45912,45913,45915,
    45916,45917,45918,45919,45920,45922,45923,45924,45925,45926,45927,45928,45929,45930,45931,45932,
    45933,45935,45936,45981,47085,49943,51157,52019,45991,46007,47342,47305,42844,46387,46492
);

DELETE FROM `creature_template_path` WHERE `entry` IN
(
    43873,43874,43875,43876,43878,43879,45455,45477,45478,45504,45572,45704,45705,45912,45913,45915,
    45916,45917,45918,45919,45920,45922,45923,45924,45925,45926,45927,45928,45929,45930,45931,45932,
    45933,45935,45936,45981,47085,49943,51157,52019,45991,46007,47342,47305,42844,46387,46492
);

DELETE FROM `creature_template_emote` WHERE `entry` IN
(
    43873,43874,43875,43876,43878,43879,45455,45477,45478,45504,45572,45704,45705,45912,45913,45915,
    45916,45917,45918,45919,45920,45922,45923,45924,45925,45926,45927,45928,45929,45930,45931,45932,
    45933,45935,45936,45981,47085,49943,51157,52019,45991,46007,47342,47305,42844,46387,46492
);

DELETE FROM `creature_template_bytes` WHERE `entry` IN
(
    43873,43874,43875,43876,43878,43879,45455,45477,45478,45504,45572,45704,45705,45912,45913,45915,
    45916,45917,45918,45919,45920,45922,45923,45924,45925,45926,45927,45928,45929,45930,45931,45932,
    45933,45935,45936,45981,47085,49943,51157,52019,45991,46007,47342,47305,42844,46387,46492
);

DELETE FROM `creature_text` WHERE `entry` IN
(
    43873,43874,43875,43876,43878,43879,45455,45477,45478,45504,45572,45704,45705,45912,45913,45915,
    45916,45917,45918,45919,45920,45922,45923,45924,45925,45926,45927,45928,45929,45930,45931,45932,
    45933,45935,45936,45981,47085,49943,51157,52019,45991,46007,47342,47305,42844,46387,46492
);

DELETE FROM `creature_loot_template` WHERE `entry` IN
(
    43873,43874,43875,43876,43878,43879,45455,45477,45478,45504,45572,45704,45705,45912,45913,45915,
    45916,45917,45918,45919,45920,45922,45923,45924,45925,45926,45927,45928,45929,45930,45931,45932,
    45933,45935,45936,45981,47085,49943,51157,52019,45991,46007,47342,47305,42844,46387,46492
);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN
(
    43873,43874,43875,43876,43878,43879,45455,45477,45478,45504,45572,45704,45705,45912,45913,45915,
    45916,45917,45918,45919,45920,45922,45923,45924,45925,45926,45927,45928,45929,45930,45931,45932,
    45933,45935,45936,45981,47085,49943,51157,52019,45991,46007,47342,47305,42844,46387,46492
);

DELETE FROM `creature_template` WHERE `entry` IN
(
    43873,43874,43875,43876,43878,43879,45455,45477,45478,45504,45572,45704,45705,45912,45913,45915,
    45916,45917,45918,45919,45920,45922,45923,45924,45925,45926,45927,45928,45929,45930,45931,45932,
    45933,45935,45936,45981,47085,49943,51157,52019,45991,46007,47342,47305,42844,46387,46492
);
INSERT INTO `creature_template` (`entry`,`difficulty_entry_1`,`difficulty_entry_2`,`difficulty_entry_3`,`KillCredit1`,`KillCredit2`,`modelid1`,`modelid2`,`modelid3`,`modelid4`,`name`,`subname`,`IconName`,`gossip_menu_id`,`minlevel`,`maxlevel`,`exp`,`faction`,`npcflag`,`speed_walk`,`speed_run`,`scale`,`rank`,`dmgschool`,`DamageModifier`,`baseattacktime`,`rangeattacktime`,`unit_class`,`unit_flags`,`unit_flags2`,`dynamicflags`,`family`,`trainer_type`,`trainer_class`,`trainer_race`,`type`,`type_flags`,`lootid`,`pickpocketloot`,`skinloot`,`resistance1`,`resistance2`,`resistance3`,`resistance4`,`resistance5`,`resistance6`,`spell1`,`spell2`,`spell3`,`spell4`,`spell5`,`spell6`,`spell7`,`spell8`,`PetSpellDataId`,`VehicleId`,`mingold`,`maxgold`,`AIName`,`MovementType`,`InhabitType`,`HoverHeight`,`HealthModifier`,`ManaModifier`,`ArmorModifier`,`RacialLeader`,`questItem1`,`questItem2`,`questItem3`,`questItem4`,`questItem5`,`questItem6`,`movementId`,`RegenHealth`,`mechanic_immune_mask`,`flags_extra`,`ScriptName`,`VerifiedBuild`) VALUES
(42844,0,0,0,0,0,1126,11686,0,0,"Invisible Stalker (Cataclysm Boss,Ignore Combat\)","","",0,88,88,3,16,0,1,1.14286,1,0,36,7,2000,2000,1,33587200,2048,0,0,0,0,0,10,1048652,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,1,1,1,0,0,0,0,0,0,0,0,1,0,128,"",15595),
(43873,43874,0,0,0,0,34265,0,0,0,"Altairus","","",0,85,85,3,16,0,1,1.14286,1,1,0,35,2000,0,2,0,0,0,0,0,0,0,2,104,43873,0,43873,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,15000,25000,"",0,3,10,31,1,1,0,0,0,0,0,0,0,167,1,650854399,0,"boss_altairus",14480),
(43874,0,0,0,0,0,34265,0,0,0,"Altairus (1\)","","",0,87,87,3,16,0,1,1.14286,1,1,0,45,2000,0,2,0,0,0,0,0,0,0,1,104,43874,0,43873,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,15000,25000,"",0,3,10,80,1,1,0,0,0,0,0,0,0,167,1,650854399,1,"",14480),
(43875,43876,0,0,0,0,35388,0,0,0,"Asaad","Caliph of Zephyrs","",0,85,85,3,16,0,1,1.14286,1,1,0,35,2000,0,2,0,0,0,0,0,0,0,4,104,43875,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,15000,25000,"",0,7,1,40,25,1,0,52506,0,0,0,0,0,167,1,650854399,0,"boss_asaad",14480),
(43876,0,0,0,0,0,35388,0,0,0,"Asaad (1\)","Caliph of Zephyrs","",0,87,87,3,16,0,1,1.14286,1,1,0,45,2000,0,2,0,0,0,0,0,0,0,4,104,43876,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,15000,25000,"",0,7,1,54,1,1,0,52506,0,0,0,0,0,167,1,650854399,1,"",14480),
(43878,43879,0,0,0,0,35181,0,0,0,"Grand Vizier Ertan","","",0,85,85,3,16,0,1,1.14286,1,1,0,35,2000,0,2,0,0,0,0,0,0,0,4,104,43878,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,15000,25000,"",0,1,1,31,50,1,0,52506,65660,0,0,0,0,167,1,650854399,0,"boss_grand_vizier_ertan",14480),
(43879,0,0,0,0,0,35181,0,0,0,"Grand Vizier Ertan (1\)","","",0,87,87,3,16,0,1,1.14286,1,1,0,45,2000,0,2,0,0,0,0,0,0,0,4,104,43879,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,15000,25000,"",0,3,1,63,1,1,0,52506,65660,0,0,0,0,167,1,650854399,1,"",14480),
(45455,0,0,0,0,0,34532,0,0,0,"Slipstream","","vehichleCursor",0,82,82,3,35,16777216,1,1.14286,1,1,0,12,2000,0,1,0,0,0,0,0,0,0,4,1048584,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1113,0,0,"",0,4,1,1,1,1,0,0,0,0,0,0,0,0,1,650854399,0,"npc_slipstream_vp",14480),
(45477,45478,0,0,0,0,37224,0,0,0,"Gust Soldier","","",0,82,82,3,16,0,1,1.14286,1,1,0,12,2000,0,1,0,0,0,0,0,0,0,4,8,45477,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"SmartAI",0,3,1,5,1,1,0,52506,0,0,0,0,0,0,1,650854399,0,"",14480),
(45478,0,0,0,0,0,37224,0,0,0,"Gust Soldier (1\)","","",0,85,85,3,16,0,1,1.14286,1,1,0,21,2000,0,1,0,0,0,0,0,0,0,4,8,45477,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"",0,3,1,5,5,1,0,52506,0,0,0,0,0,0,1,650854399,0,"",14480),
(45504,0,0,0,0,0,1126,11686,0,0,"Slipstream Landing Zone","","",0,82,82,3,35,0,1,1.14286,1,1,0,12,2000,0,1,0,0,0,0,0,0,0,4,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1114,0,0,"",0,7,1,1,1,1,0,0,0,0,0,0,0,0,1,650854399,128,"npc_slipstream_vp",14480),
(45572,0,0,0,0,0,34581,0,0,0,"Howling Gale","","",0,82,82,3,16,0,1,1.14286,1,1,0,12,2000,0,1,0,0,0,0,0,0,0,4,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,46.5145,1,1,0,0,0,0,0,0,0,0,1,650854399,0,"",14480),
(45704,45705,0,0,0,0,35080,0,0,0,"Lurking Tempest","","",0,82,82,3,16,0,1,1.14286,1,1,0,12,2000,0,1,0,0,0,0,0,0,0,4,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"",0,1,1,5,1,1,0,52506,0,0,0,0,0,76,1,650854399,0,"npc_lurking_tempest",14480),
(45705,0,0,0,0,0,35080,0,0,0,"Lurking Tempest (1\)","","",0,85,85,3,16,0,1,1.14286,1,1,0,21,2000,0,1,0,0,0,0,0,0,0,4,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"",0,3,1,5,1,1,0,52506,0,0,0,0,0,84,1,650854399,0,"",14480),
(45912,45913,0,0,0,0,36060,0,0,0,"Wild Vortex","","",0,82,82,3,16,0,1,1.14286,1,1,0,12,2000,0,2,0,0,0,0,0,0,0,4,8,45912,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"SmartAI",0,1,1,5,5,1,0,52506,0,0,0,0,0,0,1,650854399,0,"",14480),
(45913,0,0,0,0,0,36060,0,0,0,"Wild Vortex (1\)","","",0,85,85,3,16,0,1,1.14286,1,1,0,21,2000,0,2,0,0,0,0,0,0,0,4,8,45912,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"",0,3,1,5,5,1,0,52506,0,0,0,0,0,0,1,650854399,0,"",14480),
(45915,45916,0,0,0,0,33828,0,0,0,"Armored Mistral","","",0,82,82,3,16,0,1,1.14286,1,1,0,12,2000,0,1,0,0,0,0,0,0,0,4,8,45915,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"SmartAI",0,1,1,5,1,1,0,52506,0,0,0,0,0,0,1,650854399,0,"",14480),
(45916,0,0,0,0,0,33828,0,0,0,"Armored Mistral (1\)","","",0,85,85,3,16,0,1,1.14286,1,1,0,21,2000,0,1,0,0,0,0,0,0,0,4,8,45915,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"",0,3,1,5,5,1,0,52506,0,0,0,0,0,0,1,650854399,0,"",14480),
(45917,45918,0,0,0,0,36061,0,0,0,"Cloud Prince","","",0,82,82,3,16,0,1,1.14286,1,1,0,12,2000,0,2,0,0,0,0,0,0,0,4,8,45917,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"SmartAI",0,3,1,10,10,1,0,52506,0,0,0,0,0,0,1,650854399,0,"",14480),
(45918,0,0,0,0,0,36061,0,0,0,"Cloud Prince (1\)","","",0,85,85,3,16,0,1,1.14286,1,1,0,21,2000,0,2,0,0,0,0,0,0,0,4,8,45917,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"",0,3,1,15,5,1,0,52506,0,0,0,0,0,0,1,650854399,0,"",14480),
(45919,45920,0,0,0,0,34771,0,0,0,"Young Storm Dragon","","",0,82,82,3,16,0,1,1.14286,1,1,0,12,2000,0,1,0,0,0,0,0,0,0,2,8,45919,0,45919,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"SmartAI",0,3,10,10,1,1,0,0,0,0,0,0,0,150,1,650854399,0,"",14480),
(45920,0,0,0,0,0,34771,0,0,0,"Young Storm Dragon (1\)","","",0,85,85,3,16,0,1,1.14286,1,1,0,21,2000,0,1,0,0,0,0,0,0,0,2,8,45919,0,45919,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"",0,3,10,15,5,1,0,0,0,0,0,0,0,150,1,650854399,0,"",14480),
(45922,45923,0,0,0,0,19673,0,0,0,"Empyrean Assassin","","",0,82,82,3,16,0,1,1.14286,1,1,0,12,2000,0,2,0,0,0,0,0,0,0,4,8,45922,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"SmartAI",0,1,1,5,1,1,0,52506,0,0,0,0,0,0,1,650854399,0,"",14480),
(45923,0,0,0,0,0,19673,0,0,0,"Empyrean Assassin (1\)","","",0,85,85,3,16,0,1,1.14286,1,1,0,21,2000,0,2,0,0,0,0,0,0,0,4,8,45922,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"",0,1,1,5,5,1,0,52506,0,0,0,0,0,0,1,650854399,0,"",14480),
(45924,45925,0,0,0,0,35383,0,0,0,"Turbulent Squall","","",0,82,82,3,16,0,1,1.14286,1,1,0,12,2000,0,2,0,0,0,0,0,0,0,4,8,45924,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"SmartAI",0,1,1,5,5,1,0,0,0,0,0,0,0,0,1,650854399,0,"",14480),
(45925,0,0,0,0,0,35383,0,0,0,"Turbulent Squall (1\)","","",0,85,85,3,16,0,1,1.14286,1,1,0,21,2000,0,2,0,0,0,0,0,0,0,4,8,45924,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"",0,1,1,5,5,1,0,0,0,0,0,0,0,0,1,650854399,0,"",14480),
(45926,45927,0,0,0,0,34745,0,0,0,"Servant of Asaad","","",0,82,82,3,16,0,1,1.14286,1,1,0,12,2000,0,2,0,0,0,0,0,0,0,7,8,45926,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"SmartAI",0,1,1,5,5,1,0,0,0,0,0,0,0,0,1,650854399,0,"",14480),
(45927,0,0,0,0,0,34745,0,0,0,"Servant of Asaad (1\)","","",0,85,85,3,16,0,1,1.14286,1,1,0,21,2000,0,2,0,0,0,0,0,0,0,7,8,45926,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"",0,1,1,5,5,1,0,0,0,0,0,0,0,0,1,650854399,0,"",14480),
(45928,45929,0,0,0,0,34735,0,0,0,"Executor of the Caliph","","",0,82,82,3,16,0,0.666668,1.14286,1,1,0,12,2000,0,1,0,0,0,0,0,0,0,7,8,45928,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"SmartAI",0,1,1,5,1,1,0,0,0,0,0,0,0,0,1,650854399,0,"",14480),
(45929,0,0,0,0,0,34735,0,0,0,"Executor of the Caliph (1\)","","",0,85,85,3,16,0,1,1.14286,1,1,0,21,2000,0,1,0,0,0,0,0,0,0,7,8,45928,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"",0,1,1,5,5,1,0,0,0,0,0,0,0,0,1,650854399,0,"",14480),
(45930,45931,0,0,0,0,34790,0,0,0,"Minister of Air","","",0,82,82,3,16,0,0.666668,1.14286,1,1,0,12,2000,0,2,0,0,0,0,0,0,0,7,8,45930,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"SmartAI",0,1,1,5,5,1,0,0,0,0,0,0,0,0,1,650854399,0,"",14480),
(45931,0,0,0,0,0,34790,0,0,0,"Minister of Air (1\)","","",0,85,85,3,16,0,1,1.14286,1,1,0,21,2000,0,2,0,0,0,0,0,0,0,7,8,45930,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"",0,1,1,5,5,1,0,0,0,0,0,0,0,0,1,650854399,0,"",14480),
(45932,45933,0,0,0,0,37225,0,0,0,"Skyfall Star","","",0,82,82,3,16,0,1,1.14286,1,1,0,12,2000,0,1,0,0,0,0,0,0,0,4,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"SmartAI",0,1,1,0.8,1,1,0,0,0,0,0,0,0,70,1,650854399,0,"",14480),
(45933,0,0,0,0,0,37225,0,0,0,"Skyfall Star (1\)","","",0,85,85,3,16,0,1,1.14286,1,1,0,21,2000,0,1,0,0,0,0,0,0,0,4,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"",0,1,1,0.8,1,1,0,0,0,0,0,0,0,70,1,650854399,0,"",14480),
(45935,45936,0,0,0,0,34736,0,0,0,"Temple Adept","","",0,82,82,3,16,0,0.666668,1.14286,1,1,0,12,2000,0,2,0,0,0,0,0,0,0,7,8,45935,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"SmartAI",0,1,1,5,5,1,0,0,0,0,0,0,0,0,1,650854399,0,"",14480),
(45936,0,0,0,0,0,34736,0,0,0,"Temple Adept (1\)","","",0,85,85,3,16,0,1,1.14286,1,1,0,21,2000,0,2,0,0,0,0,0,0,0,7,8,45935,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11000,13000,"",0,3,1,5,5,1,0,0,0,0,0,0,0,0,1,650854399,0,"",14480),
(45981,0,0,0,0,0,34794,0,0,0,"Skyfall","","",0,82,82,3,35,0,1,1.14286,1,1,0,12,2000,0,1,33587200,0,0,0,0,0,0,4,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,1,1,1,0,0,0,0,0,0,0,0,1,650854399,0,"",14480),
(45991,0,0,0,0,0,1126,34811,0,0,"Zephyr","","",0,1,1,0,35,0,2.2,2.5,1,1,0,7.5,0,0,1,0,0,0,0,0,0,0,4,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,1,1,1,0,0,0,0,0,0,0,167,1,0,128,"",1),
(46007,0,0,0,0,0,1126,11686,0,0,"Ertan's Vortex","","",0,85,85,3,14,0,1.2,0.428571,1,0,0,1,0,0,1,33554432,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,1,1,1,0,0,0,0,0,0,0,76,1,0,128,"npc_ertans_vortex",1),
(46387,0,0,0,0,0,1126,11686,0,0,"Storm Target","","",0,1,1,0,35,0,1,1.14286,1,0,0,1,0,0,1,33554432,2048,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,1,1,1,0,0,0,0,0,0,0,0,1,0,128,"",1),
(46492,0,0,0,0,0,1126,11686,0,0,"Unstable Grounding Field","","",0,1,1,0,35,0,2.2,0.5,1,0,0,1,0,0,1,0,2048,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,1,1,1,0,0,0,0,0,0,0,79,1,0,128,"npc_assad_storm_target",1),
(47085,0,0,0,0,0,1126,11686,0,0,"Grounding Field","","",0,82,82,3,35,0,1,1.14286,1,0,0,12,2000,0,1,0,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,1,1,1,0,0,0,0,0,0,0,0,1,0,128,"npc_grounding_field",14480),
(47305,0,0,0,0,0,1126,11686,0,0,"Air Current","","",0,1,1,0,35,0,1,1.14286,1,0,0,1,0,0,1,0,2048,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,1,1,1,0,0,0,0,0,0,0,0,1,0,128,"",1),
(47342,0,0,0,0,0,1126,11686,0,0,"Twister","","",0,85,85,3,14,0,1,1.14286,1,0,0,1,0,0,1,33685510,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,1,1,1,0,0,0,0,0,0,0,70,1,0,128,"",1),
(49943,0,0,0,0,0,35119,0,0,0,"Itesh","","",12542,82,82,3,35,11,1,1.14286,1,0,0,12,2000,0,1,0,0,0,0,0,0,0,7,1048576,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,1,1,1,0,0,0,0,0,0,0,0,1,0,0,"",14480),
(51157,0,0,0,0,0,33553,0,0,0,"Golden Orb","","LootAll",0,85,85,3,35,1,1,1.14286,1,1,0,12,2000,0,1,0,0,0,0,0,0,0,10,1048576,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,1,1,1,0,0,0,0,0,0,0,0,1,650854399,0,"npc_golden_orb_vp",14480),
(52019,0,0,0,0,0,37225,0,0,0,"Skyfall Star","","",0,85,85,3,16,0,1,1.14286,1,1,0,21,2000,0,1,0,0,0,0,0,0,0,4,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"SmartAI",0,1,1,0.8,1,1,0,0,0,0,0,0,0,70,1,650854399,0,"",14480);

--  Vortex Pinnacle standart trash loot
DELETE FROM `reference_loot_template` WHERE `entry` = 657;
INSERT INTO `reference_loot_template` (`entry`,`item`,`Chance`,`lootmode`,`groupid`,`reference`,`mincount`,`maxcount`) VALUES
(657, 55854, 1, 1, 1, 0, 1, 1),          --  Rainsong
(657, 55855, 1, 1, 1, 0, 1, 1),          --  Darksky Treads
(657, 100000, 100, 1, 0, 100000, 1, 1); --  World drop

DELETE FROM `creature` WHERE `map` = 657;
DELETE FROM `creature_formations` WHERE `leaderGUID` NOT IN (SELECT `guid` FROM `creature`);
DELETE FROM `waypoint_data` WHERE `id` NOT IN
(SELECT `path` FROM `creature_path` UNION SELECT `path` FROM `creature_template_path`);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` < 0 AND
-entryorguid NOT IN (SELECT guid FROM creature);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
--  Grand Vizier Ertan
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@GUID + 1, 43878, 657, 3, 1, 0, 0, -719.587, 4.32986, 635.7563, 5.480334, 604800, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 43878;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`emote`,`sound`,`comment`) VALUES
(43878,0,0,'Grand Vizier Ertan retracts his cyclone shield!',41,0,0,'boss_grand_vizier_ertan'),
(43878,1,0,'Filthy beasts! Your presence in Skywall will not be tolerated!',14,0,20876,'boss_grand_vizier_ertan'),
(43878,2,0,'Ravaged!',14,0,20877,'boss_grand_vizier_ertan'),
(43878,3,0,'AHHHHHHHHH!',14,0,20878,'boss_grand_vizier_ertan');

DELETE FROM `creature_template_aura` WHERE `entry` = 46007;
INSERT INTO `creature_template_aura` (`entry`,`aura`) VALUES
(46007, 86267);

DELETE FROM `spell_script_names` WHERE `spell_id` = 86284;
INSERT INTO `spell_script_names` VALUES
(86284, 'spell_ertan_vortex_storms_edge_check_player');

DELETE FROM `creature_loot_template` WHERE `entry` IN (43878,43879);
INSERT INTO `creature_loot_template` (`entry`,`item`,`Chance`,`QuestRequired`,`lootmode`,`groupid`,`mincount`,`maxcount`) VALUES
--  Normal
(43878, 55830, 0, 0, 1, 1, 1, 1),
(43878, 55831, 0, 0, 1, 1, 1, 1),
(43878, 55832, 0, 0, 1, 1, 1, 1),
(43878, 55833, 0, 0, 1, 1, 1, 1),
(43878, 55834, 0, 0, 1, 1, 1, 1),
(43878, 65660, 100, 1, 1, 0, 1, 1),
--  Heroic
(43879, 56356, 0, 0, 1, 1, 1, 1),
(43879, 56357, 0, 0, 1, 1, 1, 1),
(43879, 56358, 0, 0, 1, 1, 1, 1),
(43879, 56359, 0, 0, 1, 1, 1, 1),
(43879, 56360, 0, 0, 1, 1, 1, 1),
(43879, 65660, 100, 1, 1, 0, 1, 1);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
--  Altairus
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@GUID + 1, 43873, 657, 3, 1, 0, 0, -1183.98, 51.1441, 741.0573, 5.899213, 604800, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 43873;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`emote`,`sound`,`comment`) VALUES
(43873,0,0,'The wind abruptly shifts direction at Altairu\'s command!',41,0,0,'boss_altairus');

DELETE FROM `creature_template_bytes` WHERE `entry` IN (43873,43874);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(43873, 0, 50331648),
(43874, 0, 50331648);

DELETE FROM `creature_template_aura` WHERE `entry` = 47342;
INSERT INTO `creature_template_aura` (`entry`,`aura`) VALUES
(47342, 88313);

DELETE FROM `creature_loot_template` WHERE `entry` IN (43873, 43874);
INSERT INTO `creature_loot_template` (`entry`,`item`,`Chance`,`lootmode`,`groupid`,`mincount`,`maxcount`) VALUES
--  Normal
(43873, 55835, 0, 1, 1, 1, 1),
(43873, 55838, 0, 1, 1, 1, 1),
(43873, 55839, 0, 1, 1, 1, 1),
(43873, 55840, 0, 1, 1, 1, 1),
(43873, 55841, 0, 1, 1, 1, 1),
(43873, 63040, 0.8, 1, 0, 1, 1),
--  Heroic
(43874, 56361, 0, 1, 1, 1, 1),
(43874, 56362, 0, 1, 1, 1, 1),
(43874, 56363, 0, 1, 1, 1, 1),
(43874, 56364, 0, 1, 1, 1, 1),
(43874, 56365, 0, 1, 1, 1, 1),
(43874, 63040, 0.8, 1, 0, 1, 1);

DELETE FROM `creature_template_bytes` WHERE `entry` IN (43873,43874);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`)VALUES
(43873, 0, 0x2000000),
(43874, 0, 0x2000000);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
--  Asaad <Caliph of Zephyrs>
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@GUID + 1, 43875, 657, 3, 1, 0, 0, -622.729, 503.509, 646.7143, 3.141593, 604800, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 43875;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`emote`,`sound`,`comment`) VALUES
(43875,0,0,'Asaad conjures a temporary grounding field!',41,0,0,'boss_asaad'),
(43875,1,0,'YOU tread upon the sacrosanct! Mortals have no place amidst the clouds.',14,0,20867,'boss_asaad'),
(43875,2,0,'Al\'Akir, your servant calls for aid!',14,0,20869,'boss_asaad'),
(43875,3,0,'The winds take me!',14,0,20870,'boss_asaad'),
(43875,4,0,'BACK to the earth with you!',14,0,20868,'boss_asaad');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (86715, 86981, 87517, 96260);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 1, 86715, 0, 31, 3, 46387, 0, 0, '', ''),
(13, 1, 86981, 0, 31, 3, 46387, 0, 0, '', ''),
(13, 1, 87517, 0, 31, 3, 46387, 0, 0, '', ''),
(13, 2, 87517, 0, 31, 3, 46387, 0, 0, '', ''),
(13, 4, 87517, 0, 31, 3, 46387, 0, 0, '', ''),
(13, 1, 96260, 0, 31, 3, 46387, 0, 0, '', '');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (86715, 87553, 93994, 87618);
INSERT INTO `spell_script_names` VALUES
(86715, 'spell_asaad_supremacy_of_the_storm_visual'),
(87553, 'spell_asaad_sots_damage'),
(93994, 'spell_asaad_sots_damage'),
(87618, 'spell_asaad_static_cling');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (87517);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 87517, 0, 0, 31, 0, 3, 46387, 0, 0, 0, 0, '', ''),
(13, 1, 87517, 0, 0, 1, 0, 86925, 0, 0, 0, 0, 0, '', ''),
(13, 2, 87517, 0, 1, 31, 0, 3, 46387, 0, 0, 0, 0, '', ''),
(13, 2, 87517, 0, 1, 1, 0, 86921, 0, 0, 0, 0, 0, '', ''),
(13, 4, 87517, 0, 2, 31, 0, 3, 46387, 0, 0, 0, 0, '', ''),
(13, 4, 87517, 0, 2, 1, 0, 86923, 0, 0, 0, 0, 0, '', '');

-- Skyfall Star
DELETE FROM `creature_template_aura` WHERE `entry` = 52019;
INSERT INTO `creature_template_aura` (`entry`,`aura`) VALUES
(52019, 87845);

DELETE FROM `smart_scripts` WHERE `entryorguid`=52019 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(52019,0,0,0,0,0,100,0,45000,45000,0,0,11,87862,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Skyfall Star cast Death State Visual"),
(52019,0,1,0,0,0,100,0,46000,46000,0,0,51,0,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Skyfall Star kill self");

DELETE FROM `creature_loot_template` WHERE `entry` IN (43875,43876);
INSERT INTO `creature_loot_template` (`entry`,`item`,`Chance`,`lootmode`,`groupid`,`mincount`,`maxcount`) VALUES
--  Normal
(43875, 55842, 0, 1, 1, 1, 1),
(43875, 55844, 0, 1, 1, 1, 1),
(43875, 55845, 0, 1, 1, 1, 1),
(43875, 55846, 0, 1, 1, 1, 1),
(43875, 55847, 0, 1, 1, 1, 1),
(43875, 55848, 0, 1, 1, 1, 1),
(43875, 55849, 0, 1, 2, 1, 1),
(43875, 55850, 0, 1, 2, 1, 1),
(43875, 55851, 0, 1, 2, 1, 1),
(43875, 55852, 0, 1, 2, 1, 1),
(43875, 55853, 0, 1, 2, 1, 1),
--  Heroic
(43876, 52078, 100, 1, 0, 1, 1),
(43876, 56366, 0, 1, 1, 1, 1),
(43876, 56367, 0, 1, 1, 1, 1),
(43876, 56368, 0, 1, 1, 1, 1),
(43876, 56369, 0, 1, 1, 1, 1),
(43876, 56370, 0, 1, 1, 1, 1),
(43876, 56371, 0, 1, 1, 1, 1),
(43876, 56372, 0, 1, 2, 1, 1),
(43876, 56373, 0, 1, 2, 1, 1),
(43876, 56374, 0, 1, 2, 1, 1),
(43876, 56375, 0, 1, 2, 1, 1),
(43876, 56376, 0, 1, 2, 1, 1);

UPDATE achievement_criteria_template SET mType2 = 0, ScriptName = 'achievement_asaad_no_static_at_all' WHERE id = 15984;
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
--  Lurking Tempest
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@GUID + 1, 45704, 657, 3, 1, 0, 0, -519.0938, -152.8194, 639.0195, 0.4712389, 7200, 0, 0, 0, 0, 0),
(@GUID + 2, 45704, 657, 3, 1, 0, 0, -561.8281, -139.776, 623.7429, 4.537856, 7200, 0, 0, 0, 0, 0),
(@GUID + 3, 45704, 657, 3, 1, 0, 0, -650.0104, -65.13368, 619.8268, 5.497787, 7200, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 45704;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`emote`,`sound`,`comment`) VALUES
(45704,0,0,'Lurking Tempest realizes it\'s been spotted and quickly plays dead!',16,0,0,'npc_lurking_tempest');
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Gust Soldier
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@GUID + 1, 45477, 657, 3, 1, 0, 0, -418.019, -37.6424, 634.5143, 6.195919, 7200, 0, 0, 0, 0, 0),
(@GUID + 2, 45477, 657, 3, 1, 0, 0, -404.377, -70.6997, 634.5143, 1.204277, 7200, 0, 0, 0, 0, 0),
(@GUID + 3, 45477, 657, 3, 1, 0, 0, -501.7525, -164.065, 638.9373, 3.0214, 7200, 5, 0, 0, 0, 1),
(@GUID + 4, 45477, 657, 3, 1, 0, 0, -569.291, -179.3808, 624.1453, 3.031515, 7200, 5, 0, 0, 0, 1),
(@GUID + 5, 45477, 657, 3, 1, 0, 0, -538.4373, -212.7896, 631.13, 5.632878, 7200, 5, 0, 0, 0, 1),
(@GUID + 6, 45477, 657, 3, 1, 0, 0, -579.9744, -180.4823, 624.1594, 5.613449, 7200, 5, 0, 0, 0, 1),
(@GUID + 7, 45477, 657, 3, 1, 0, 0, -580.2804, -194.8125, 625.411, 0.1817696, 7200, 5, 0, 0, 0, 1),
(@GUID + 8, 45477, 657, 3, 1, 0, 0, -539.9091, -229.2679, 631.1071, 4.752232, 7200, 5, 0, 0, 0, 1),
(@GUID + 9, 45477, 657, 3, 1, 0, 0, -515.2983, -205.3878, 635.1425, 4.146654, 7200, 5, 0, 0, 0, 1);

DELETE FROM `smart_scripts` WHERE `entryorguid`=45477 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(45477,0,0,0,0,0,100,0,10000,20000,12500,24000,11,87933,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Gust Soldier cast Air Nova"),
(45477,0,1,0,0,0,100,0,5000,10000,12500,25000,11,87923,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Gust Soldier cast Wind Blast"),
(45477,0,2,0,4,0,100,0,0,0,0,0,11,87930,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Gust Soldier cast Charge");

DELETE FROM `creature_loot_template` WHERE `entry` = 45477;
INSERT INTO `creature_loot_template` (`entry`,`item`,`Chance`,`QuestRequired`,`lootmode`,`groupid`,`reference`,`mincount`,`maxcount`) VALUES
(45477, 52328, 33, 0, 1, 0, 0, 2, 6),   --  Volatile Air
(45477, 52506, 100, 1, 1, 0, 0, 1, 1), --  Elemental Goo
(45477, 657, 100, 0, 1, 0, 657, 1, 1); --  Vortex Pinnacle trash loot
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Wild Vortex
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@GUID + 1, 45912, 657, 3, 1, 0, 0, -390.436, -64.9878, 634.5143, 1.64061, 7200, 0, 0, 0, 0, 0),
(@GUID + 2, 45912, 657, 3, 1, 0, 0, -423.58, -51.2708, 634.5143, 0.3490658, 7200, 0, 0, 0, 0, 0),
(@GUID + 3, 45912, 657, 3, 1, 0, 0, -492.7083, -185.1736, 638.7111, 0, 7200, 5, 0, 0, 0, 1),
(@GUID + 4, 45912, 657, 3, 1, 0, 0, -494.386, -190.6212, 638.1859, 5.000894, 7200, 5, 0, 0, 0, 1),
(@GUID + 5, 45912, 657, 3, 1, 0, 0, -501.3085, -193.6302, 637.7698, 3.038651, 7200, 5, 0, 0, 0, 1),
(@GUID + 6, 45912, 657, 3, 1, 0, 0, -522.66, -211.9902, 633.6722, 0.6075257, 7200, 5, 0, 0, 0, 1),
(@GUID + 7, 45912, 657, 3, 1, 0, 0, -566.7971, -191.0062, 625.5186, 3.020206, 7200, 5, 0, 0, 0, 1),
(@GUID + 8, 45912, 657, 3, 1, 0, 0, -584.417, -115.842, 619.8263, 5.113815, 7200, 0, 0, 0, 0, 0),
(@GUID + 9, 45912, 657, 3, 1, 0, 0, -599.738, -132.148, 619.8263, 5.88176, 7200, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `entryorguid`=45912 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(45912,0,0,0,0,0,100,2,1200,3000,10000,12000,11,88029,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Wild Vortex cast Wind Shock"),
(45912,0,1,0,0,0,100,2,5000,8000,13000,16000,11,88032,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Wild Vortex cast Lightning Bolt"),
(45912,0,2,0,0,0,100,30,200,800,6500,6600,11,61394,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Wild Vortex cast Frozen Wake"),
(45912,0,3,0,0,0,100,30,15000,17000,18000,20000,11,88010,0,0,0,0,0,5,0,0,0,0.0,0.0,0.0,0.0,"Wild Vortex cast Cyclone");

DELETE FROM `creature_loot_template` WHERE `entry` = 45912;
INSERT INTO `creature_loot_template` (`entry`,`item`,`Chance`,`QuestRequired`,`lootmode`,`groupid`,`reference`,`mincount`,`maxcount`) VALUES
(45912, 52328, 33, 0, 1, 0, 2, 0, 6),   --  Volatile Air
(45912, 52506, 100, 1, 1, 0, 0, 1, 1), --  Elemental Goo
(45912, 657, 100, 0, 1, 0, 657, 1, 1); --  Vortex Pinnacle trash loot
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
--  Itesh
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@GUID + 1, 49943, 657, 3, 1, 0, 0, -324.8004, 7.833333, 627.0626, 2.86234, 7200, 0, 0, 0, 0, 0);

REPLACE INTO `creature_queststarter` (`id`,`quest`) VALUES
(49943, 28760),
(49943, 28779);

REPLACE INTO `gossip_menu` (`entry`,`text_id`) VALUES
(12542, 17620);

REPLACE INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`lang0`,`Probability0`,`em0_0`,`em0_1`,`em0_2`,`em0_3`,`em0_4`,`em0_5`,`text1_0`,`text1_1`,`lang1`,`Probability1`,`em1_0`,`em1_1`,`em1_2`,`em1_3`,`em1_4`,`em1_5`,`text2_0`,`text2_1`,`lang2`,`Probability2`,`em2_0`,`em2_1`,`em2_2`,`em2_3`,`em2_4`,`em2_5`,`text3_0`,`text3_1`,`lang3`,`Probability3`,`em3_0`,`em3_1`,`em3_2`,`em3_3`,`em3_4`,`em3_5`,`text4_0`,`text4_1`,`lang4`,`Probability4`,`em4_0`,`em4_1`,`em4_2`,`em4_3`,`em4_4`,`em4_5`,`text5_0`,`text5_1`,`lang5`,`Probability5`,`em5_0`,`em5_1`,`em5_2`,`em5_3`,`em5_4`,`em5_5`,`text6_0`,`text6_1`,`lang6`,`Probability6`,`em6_0`,`em6_1`,`em6_2`,`em6_3`,`em6_4`,`em6_5`,`text7_0`,`text7_1`,`lang7`,`Probability7`,`em7_0`,`em7_1`,`em7_2`,`em7_3`,`em7_4`,`em7_5`) VALUES
(17620, 'Escaping from this place is proving harder than I thought.$B$BWhere do you go when there is nowhere to go in sight?', '', 0, 1, 0, 0, 0, 0, 0, 0, '', '', 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0, 0, 0, 0, 0, 0, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
--  Armored Mistral
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@GUID + 1, 45915, 657, 3, 1, 0, 0, -418.155, -65.0139, 634.5143, 0.715585, 7200, 0, 0, 0, 0, 0),
(@GUID + 2, 45915, 657, 3, 1, 0, 0, -472.9754, -120.2196, 638.8203, 0.768127, 7200, 0, 0, 0, 0, 0),
(@GUID + 3, 45915, 657, 3, 1, 0, 0, -459.1278, -104.5208, 638.8203, 0.7754474, 7200, 0, 0, 0, 0, 2);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 45915;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(45915,0,0,0,0,0,100,30,12000,20000,22000,30000,11,88055,1,0,0,0,0,1,0,0,0,0,0,0,0,"Armored Mistral cast Storm Surge"),
(45915,0,1,0,0,0,100,30,4000,8000,13000,17000,11,88061,1,0,0,0,0,1,0,0,0,0,0,0,0,"Armored Mistral cast Gale Strike"),
(45915,0,2,0,2,0,100,30,0,20,1000,1800,11,88058,1,0,0,0,0,1,0,0,0,0,0,0,0,"Armored Mistral cast Rising Winds");

DELETE FROM `waypoint_data` WHERE `id` = @GUID + 3;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`) VALUES
(@GUID + 3, 1, -449.466, -96.6116, 638.819),
(@GUID + 3, 2, -453.087, -100.239, 638.819),
(@GUID + 3, 3, -457.24, -104.352, 638.819),
(@GUID + 3, 4, -462.3, -109.189, 638.819),
(@GUID + 3, 5, -466.053, -112.86, 638.819),
(@GUID + 3, 6, -470.206, -116.923, 638.819),
(@GUID + 3, 7, -475.953, -122.97, 638.819),
(@GUID + 3, 8, -479.331, -126.172, 638.819),
(@GUID + 3, 9, -484.079, -131.316, 638.819),
(@GUID + 3, 10, -488.143, -135.516, 638.819),
(@GUID + 3, 11, -483.676, -131.036, 638.819),
(@GUID + 3, 12, -480.119, -127.327, 638.819),
(@GUID + 3, 13, -477.012, -124.013, 638.819),
(@GUID + 3, 14, -473.329, -120.272, 638.819),
(@GUID + 3, 15, -469.646, -116.531, 638.819),
(@GUID + 3, 16, -465.834, -112.75, 638.819),
(@GUID + 3, 17, -460.949, -107.903, 638.819),
(@GUID + 3, 18, -457.391, -104.374, 638.819),
(@GUID + 3, 19, -454.081, -101.09, 638.819),
(@GUID + 3, 20, -451.505, -98.5488, 638.819);

DELETE FROM `creature_path` WHERE `guid` = @GUID + 3;
INSERT INTO `creature_path` (`guid`,`path`) VALUES
(@GUID + 3, @GUID + 3);

DELETE FROM `creature_formations` WHERE `leaderGUID` = @GUID + 3;
INSERT INTO `creature_formations` (`leaderGUID`,`memberGUID`,`dist`,`angle`,`groupAI`) VALUES
(@GUID + 3, @GUID + 3, 0, 0, 2),
(@GUID + 3, @GUID + 2, 7, 180, 2);

DELETE FROM `creature_loot_template` WHERE `entry` = 45915;
INSERT INTO `creature_loot_template` (`entry`,`item`,`Chance`,`QuestRequired`,`lootmode`,`groupid`,`reference`,`mincount`,`maxcount`) VALUES
(45915, 52328, 33, 0, 1, 0, 0, 2, 6),   --  Volatile Air
(45915, 52506, 100, 1, 1, 0, 0, 1, 1), --  Elemental Goo
(45915, 657, 100, 0, 1, 0, 657, 1, 1); --  Vortex Pinnacle trash loot
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Cloud Prince
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@GUID + 1, 45917, 657, 3, 1, 0, 0, -592.736, -123.337, 619.8263, 5.497787, 7200, 0, 0, 0, 0, 0),
(@GUID + 2, 45917, 657, 3, 1, 0, 0, -668.6233, -63.64931, 619.8224, 5.550147, 7200, 0, 0, 0, 0, 0),
(@GUID + 3, 45917, 657, 3, 1, 0, 0, -652.717, -47.63889, 619.8234, 5.410521, 7200, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `entryorguid`=45917 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(45917,0,0,0,0,0,100,0,5000,10000,10000,25000,11,88074,0,0,0,0,0,5,0,0,0,0.0,0.0,0.0,0.0,"Cloud Prince cast Typhoon"),
(45917,0,1,0,0,0,100,0,2000,5000,10000,25000,11,88073,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Cloud Prince cast Starfall"),
(45917,0,2,0,0,0,100,0,2500,5000,10000,25000,11,88081,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Cloud Prince summon Whipping Wind");

-- Whipping Wind
DELETE FROM `smart_scripts` WHERE `entryorguid`=47238 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(47238,0,0,0,0,0,100,0,1000,1000,2000,2000,11,88080,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Whipping Wind cast Lightning Bolt");

DELETE FROM `creature_loot_template` WHERE `entry` = 45917;
INSERT INTO `creature_loot_template` (`entry`,`item`,`Chance`,`lootmode`,`groupid`,`reference`,`mincount`,`maxcount`) VALUES
(45917, 52328, 33, 1, 0, 0, 2, 6),   --  Volatile Air
(45917, 657, 100, 1, 0, 657, 1, 1); --  Vortex Pinnacle trash loot
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
--  Golden Orb
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@GUID + 1, 51157, 657, 2, 1, 0, 0, -785.059, -31.76042, 635.1252, 0, 7200, 0, 0, 0, 0, 0),
(@GUID + 2, 51157, 657, 2, 1, 0, 0, -749.4722, 74.68229, 631.1963, 0, 7200, 0, 0, 0, 0, 0),
(@GUID + 3, 51157, 657, 2, 1, 0, 0, -1032.677, -38.38542, 705.9167, 0, 7200, 0, 0, 0, 0, 0),
(@GUID + 4, 51157, 657, 2, 1, 0, 0, -1088.38, -56.26042, 705.9065, 0, 7200, 0, 0, 0, 0, 0),
(@GUID + 5, 51157, 657, 2, 1, 0, 0, -1206.191, 41.1632, 754.2231, 0, 7200, 0, 0, 0, 0, 0),
(@GUID + 6, 51157, 657, 2, 1, 0, 0, -1226.01, 88.93056, 754.2231, 0, 7200, 0, 0, 0, 0, 0),
(@GUID + 7, 51157, 657, 2, 1, 0, 0, -1066.165, 524.7882, 677.7614, 0, 7200, 0, 0, 0, 0, 0),
(@GUID + 8, 51157, 657, 2, 1, 0, 0, -1004.285, 430.224, 657.9739, 0, 7200, 0, 0, 0, 0, 0),
(@GUID + 9, 51157, 657, 2, 1, 0, 0, -763.6198, 411.309, 682.6913, 0, 7200, 0, 0, 0, 0, 0);

DELETE FROM `creature_template_aura` WHERE `entry` = 51157;
INSERT INTO `creature_template_aura` (`entry`,`aura`) VALUES
(51157, 94316);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
--  Slipstream
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 45455;
INSERT INTO `npc_spellclick_spells` (`npc_entry`,`spell_id`,`cast_flags`,`user_type`)VALUES
(45455, 46598, 1, 0);

DELETE FROM `creature_template_aura` WHERE `entry` = 45455;
INSERT INTO `creature_template_aura` (`entry`,`aura`) VALUES
(45455, 85021);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Turbulent Squall
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@GUID + 1, 45924, 657, 3, 1, 0, 0, -939.155, -143.243, 670.2243, 5.201081, 7200, 0, 0, 0, 0, 0),
(@GUID + 2, 45924, 657, 3, 1, 0, 0, -966.16, -169.941, 670.1903, 5.759586, 7200, 0, 0, 0, 0, 0),
(@GUID + 3, 45924, 657, 3, 1, 0, 0, -975.819, -173.043, 672.6453, 5.986479, 7200, 0, 0, 0, 0, 0),
(@GUID + 4, 45924, 657, 3, 1, 0, 0, -984.875, -174.967, 676.3273, 6.091199, 7200, 0, 0, 0, 0, 0),
(@GUID + 5, 45924, 657, 3, 1, 0, 0, -996.002, -174.469, 680.3823, 6.108652, 7200, 0, 0, 0, 0, 0),
(@GUID + 6, 45924, 657, 3, 1, 0, 0, -936.123, -131.561, 673.4803, 4.974188, 7200, 0, 0, 0, 0, 0),
(@GUID + 7, 45924, 657, 3, 1, 0, 0, -934.01, -120.943, 677.5303, 4.869469, 7200, 0, 0, 0, 0, 0),
(@GUID + 8, 45924, 657, 3, 1, 0, 0, -935.212, -109.497, 682.0773, 4.852015, 7200, 0, 0, 0, 0, 0),
(@GUID + 9, 45924, 657, 3, 1, 0, 0, -1173.43, 38.029, 707.718, 5.65607, 7200, 0, 0, 0, 0, 0),
(@GUID + 10, 45924, 657, 3, 1, 0, 0, -1166.19, 68.3797, 709.878, 6.22156, 7200, 0, 0, 0, 0, 0),
(@GUID + 11, 45924, 657, 3, 1, 0, 0, -1168.28, 51.4847, 707.713, 5.98439, 7200, 0, 0, 0, 0, 0),
(@GUID + 12, 45924, 657, 3, 1, 0, 0, -1183.61, 26.1406, 709.699, 5.40877, 7200, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `entryorguid`=45924 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(45924,0,0,0,0,0,100,30,15000,20000,35000,40000,11,88170,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Turbulent Squall cast Cloudburst"),
(45924,0,1,0,0,0,100,30,3000,3000,22000,23000,11,88175,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Turbulent Squall cast Asphyxiate"),
(45924,0,2,0,0,0,100,30,7000,7000,12000,13000,11,88171,0,0,0,0,0,5,0,0,0,0.0,0.0,0.0,0.0,"Turbulent Squall cast Hurricane");

DELETE FROM `creature_loot_template` WHERE `entry` = 45924;
INSERT INTO `creature_loot_template` (`entry`,`item`,`Chance`,`lootmode`,`groupid`,`reference`,`mincount`,`maxcount`) VALUES
(45924, 52328, 33, 1, 0, 0, 2, 6),   --  Volatile Air
(45924, 657, 100, 1, 0, 657, 1, 1); --  Vortex Pinnacle trash loot
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Young Storm Dragon
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@GUID + 1, 45919, 657, 3, 1, 0, 0, -989.747, -119.878, 695.0003, 5.462881, 7200, 0, 0, 0, 0, 0),
(@GUID + 2, 45919, 657, 3, 1, 0, 0, -1134.43, 27.9358, 704.8183, 5.462881, 7200, 0, 0, 0, 0, 0);

DELETE FROM `creature_template_bytes` WHERE `entry` IN (45919,45920);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(45919, 0, 50331648),
(45920, 0, 50331648);

DELETE FROM `smart_scripts` WHERE `entryorguid`=45919 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(45919,0,0,0,0,0,100,30,4000,8000,20000,24000,11,88194,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Young Storm Dragon cast Chilling Blast"),
(45919,0,1,0,2,0,100,30,0,45,12000,13000,11,88192,1,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Young Storm Dragon cast Brutal Strikes"),
(45919,0,2,0,2,0,100,30,0,20,16000,18000,11,88201,1,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Young Storm Dragon cast Healing Well");

DELETE FROM `creature_loot_template` WHERE `entry` = 45919;
INSERT INTO `creature_loot_template` (`entry`,`item`,`Chance`,`lootmode`,`groupid`,`reference`,`mincount`,`maxcount`) VALUES
(45919, 52328, 33, 1, 0, 0, 2, 6),   --  Volatile Air
(45919, 657, 100, 1, 0, 657, 1, 1); --  Vortex Pinnacle trash loot
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
--  Empyrean Assassin
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@GUID + 1, 45922, 657, 3, 1, 0, 0, -1035.682, -154.797, 694.9168, 2.345528, 7200, 0, 0, 0, 0, 2),
(@GUID + 2, 45922, 657, 3, 1, 0, 0, -1025.216, -158.3413, 693.9102, 2.345534, 7200, 0, 0, 0, 0, 0),
(@GUID + 3, 45922, 657, 3, 1, 0, 0, -959.396, -73.96444, 694.9168, 5.579341, 7200, 0, 0, 0, 0, 2),
(@GUID + 4, 45922, 657, 3, 1, 0, 0, -957.0475, -69.81723, 694.9168, 5.684849, 7200, 0, 0, 0, 0, 0),
(@GUID + 5, 45922, 657, 3, 1, 0, 0, -1137.099, -7.811446, 704.74, 6.27255, 7200, 0, 0, 0, 0, 0),
(@GUID + 6, 45922, 657, 3, 1, 0, 0, -1137.051, -2.811678, 704.7393, 6.27255, 7200, 0, 28, 0, 0, 2),
(@GUID + 7, 45922, 657, 3, 1, 0, 0, -1120.298, 51.5539, 704.736, 2.335453, 7200, 0, 12, 0, 0, 2),
(@GUID + 8, 45922, 657, 3, 1, 0, 0, -1116.65, 54.902, 704.7371, 2.294837, 7200, 0, 0, 0, 0, 0),
(@GUID + 9, 45922, 657, 3, 1, 0, 0, -1167.31, 78.7216, 713.012, 0.344122, 7200, 0, 0, 0, 0, 0),
(@GUID + 10, 45922, 657, 3, 1, 0, 0, -1192.87, 18.9399, 713.345, 5.39423, 7200, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 45922;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(45922,0,0,0,0,0,100,30,5000,6000,6000,7000,11,88182,1,0,0,0,0,2,0,0,0,0,0,0,0,"Empyrean Assassin cast Lethargic Poison"),
(45922,0,1,0,2,0,100,30,0,40,8000,10000,11,88186,1,0,0,0,0,1,0,0,0,0,0,0,0,"Empyrean Assassin cast Vapor Form");

DELETE FROM `creature_template_aura` WHERE `entry` = 45922;
INSERT INTO `creature_template_aura` (`entry`,`aura`) VALUES
(45922, 88184);

DELETE FROM `creature_aura` WHERE `guid` IN (@GUID + 1, @GUID + 3, @GUID + 6, @GUID + 7);
INSERT INTO `creature_aura` (`guid`,`aura`) VALUES
(@GUID + 1, 88184),
(@GUID + 3, 88184),
(@GUID + 6, 88184),
(@GUID + 7, 88184);

DELETE FROM `creature_formations` WHERE `leaderGUID` IN (@GUID + 6, @GUID + 7);
INSERT INTO `creature_formations` (`leaderGUID`,`memberGUID`,`dist`,`angle`,`groupAI`) VALUES
(@GUID + 1, @GUID + 1, 0, 0, 2),
(@GUID + 1, @GUID + 2, 3, 90, 2),
(@GUID + 3, @GUID + 3, 0, 0, 2),
(@GUID + 3, @GUID + 4, 3, 90, 2),
(@GUID + 6, @GUID + 6, 0, 0, 2),
(@GUID + 6, @GUID + 5, 3, 90, 2),
(@GUID + 7, @GUID + 7, 0, 0, 2),
(@GUID + 7, @GUID + 8, 3, 90, 2);

DELETE FROM `waypoint_data` WHERE `id` IN (@GUID + 7, @GUID + 3, @GUID + 1);
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`) VALUES
(@GUID + 7, 1, -1129.41, -3.82978, 704.734),
(@GUID + 7, 2, -1123.46, -1.42245, 704.734),
(@GUID + 7, 3, -1117.16, 2.10237, 704.734),
(@GUID + 7, 4, -1112.55, 6.13947, 704.734),
(@GUID + 7, 5, -1108.76, 11.9992, 704.734),
(@GUID + 7, 6, -1106, 17.7865, 704.734),
(@GUID + 7, 7, -1103.46, 24.678, 704.717),
(@GUID + 7, 8, -1102.68, 32.6848, 704.638),
(@GUID + 7, 9, -1104.28, 41.2469, 704.637),
(@GUID + 7, 10, -1108.62, 48.6928, 704.706),
(@GUID + 7, 11, -1114.01, 54.1335, 704.737),
(@GUID + 7, 12, -1121.09, 57.305, 704.737),
(@GUID + 7, 13, -1128.85, 59.3815, 704.737),
(@GUID + 7, 14, -1138.85, 60.1357, 704.737),
(@GUID + 7, 15, -1133.64, 59.9544, 704.737),
(@GUID + 7, 16, -1124.81, 58.5306, 704.737),
(@GUID + 7, 17, -1118.51, 56.4267, 704.737),
(@GUID + 7, 18, -1112.45, 53.2029, 704.737),
(@GUID + 7, 19, -1106.7, 45.363, 704.671),
(@GUID + 7, 20, -1103.6, 37.2558, 704.638),
(@GUID + 7, 21, -1102.79, 28.2439, 704.679),
(@GUID + 7, 22, -1104.67, 21.6476, 704.737),
(@GUID + 7, 23, -1107.11, 14.9665, 704.737),
(@GUID + 7, 24, -1110.79, 8.87619, 704.737),
(@GUID + 7, 25, -1114.79, 4.10386, 704.737),
(@GUID + 7, 26, -1120.21, 0.472676, 704.737),
(@GUID + 7, 27, -1126.48, -2.60312, 704.737),
(@GUID + 7, 28, -1134.94, -4.1342, 704.737),
(@GUID + 7, 29, -1139.43, -3.39359, 704.737),
(@GUID + 7, 30, -1144.73, -1.60594, 704.737),
(@GUID + 7, 31, -1149.97, 1.17833, 704.737),
(@GUID + 7, 32, -1154.2, 4.29774, 704.737),
(@GUID + 3, 1, -951.826, -77.6345, 694.917),
(@GUID + 3, 2, -959.606, -71.3375, 694.917),
(@GUID + 3, 3, -965.862, -67.6155, 694.917),
(@GUID + 3, 4, -972.854, -64.7159, 694.917),
(@GUID + 3, 5, -981.201, -62.3564, 694.917),
(@GUID + 3, 6, -988.41, -61.9767, 694.917),
(@GUID + 3, 7, -998.211, -63.365, 694.917),
(@GUID + 3, 8, -988.41, -61.9767, 694.917),
(@GUID + 3, 9, -981.201, -62.3564, 694.917),
(@GUID + 3, 10, -972.854, -64.7159, 694.917),
(@GUID + 3, 11, -965.862, -67.6155, 694.917),
(@GUID + 3, 12, -959.606, -71.3375, 694.917),
(@GUID + 1, 1, -1032.6, -156.387, 694.917),
(@GUID + 1, 2, -1038.29, -148.679, 694.917),
(@GUID + 1, 3, -1041.5, -141.497, 694.917),
(@GUID + 1, 4, -1044.88, -133.709, 694.917),
(@GUID + 1, 5, -1046.86, -124.599, 694.917),
(@GUID + 1, 6, -1047, -116.891, 694.917),
(@GUID + 1, 7, -1046.17, -108.103, 694.917),
(@GUID + 1, 8, -1047, -116.891, 694.917),
(@GUID + 1, 9, -1046.86, -124.599, 694.917),
(@GUID + 1, 10, -1044.88, -133.709, 694.917),
(@GUID + 1, 11, -1041.5, -141.497, 694.917),
(@GUID + 1, 12, -1038.29, -148.679, 694.917);

DELETE FROM `creature_path` WHERE `guid` IN (@GUID + 1, @GUID + 3, @GUID + 6, @GUID + 7);
INSERT INTO `creature_path` (`guid`,`path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 3, @GUID + 3),
(@GUID + 6, @GUID + 7),
(@GUID + 7, @GUID + 7);

DELETE FROM `creature_loot_template` WHERE `entry` = 45922;
INSERT INTO `creature_loot_template` (`entry`,`item`,`Chance`,`lootmode`,`groupid`,`reference`,`mincount`,`maxcount`) VALUES
(45922, 52328, 33, 1, 0, 0, 2, 6),   --  Volatile Air
(45922, 657, 100, 1, 0, 657, 1, 1); --  Vortex Pinnacle trash loot
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
--  Howling Gale
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@GUID + 1, 45572, 657, 3, 1, 0, 0, -1052.99, -56.23958, 700.5693, 0, 7200, 0, 0, 0, 0, 0),
(@GUID + 2, 45572, 657, 3, 1, 0, 0, -1073.375, -35.96354, 700.5583, 0, 7200, 0, 0, 0, 0, 0);

DELETE FROM `creature_template_aura` WHERE `entry` = 45572;
INSERT INTO `creature_template_aura` (`entry`,`aura`) VALUES
(45572, 85084);

DELETE FROM `spell_script_names` WHERE `spell_id` = 85084;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(85084,'spell_howling_gale_periodic');
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
--  Temple Adept
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@GUID + 1, 45935, 657, 3, 1, 0, 1, -1111.547, 479.0851, 644.9398, 2.670354, 7200, 0, 0, 0, 0, 0),
(@GUID + 2, 45935, 657, 3, 1, 0, 1, -1024.05, 481.128, 699.977, 0.8031495, 7200, 0, 0, 0, 0, 2),
(@GUID + 3, 45935, 657, 3, 1, 0, 1, -1002.76, 460.309, 699.974, 0.8031495, 7200, 0, 0, 0, 0, 2),
(@GUID + 4, 45935, 657, 3, 1, 0, 1, -865.4219, 494.9219, 700.0602, 2.268928, 7200, 0, 0, 0, 0, 0),
(@GUID + 5, 45935, 657, 3, 1, 0, 1, -845.6059, 512.1962, 700.0641, 2.286381, 7200, 0, 0, 0, 0, 0),
(@GUID + 6, 45935, 657, 3, 1, 0, 1, -825.2014, 484.0781, 700.0819, 2.373648, 7200, 0, 0, 0, 0, 0),
(@GUID + 7, 45935, 657, 3, 1, 0, 1, -822.25, 496.0504, 700.0477, 2.373648, 7200, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 45935;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(45935,0,0,0,0,0,100,30,1000,4000,5000,8000,11,88959,1,0,0,0,0,2,0,0,0,0,0,0,0,"Temple Adept cast Holy Smite"),
(45935,0,1,0,2,0,100,30,10,50,7000,11000,11,87779,1,0,0,0,0,11,0,40,0,0,0,0,0,"Temple Adept cast Greater Heal"),
(45935,0,2,0,0,0,100,30,20000,20000,40000,41000,11,87780,1,0,0,0,0,11,0,40,0,0,0,0,0,"Temple Adept cast Desperate Speed");

DELETE FROM `waypoint_data` WHERE `id` IN (@GUID + 2, @GUID + 3);
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`) VALUES
(@GUID + 2, 1, -1024.05, 481.128, 699.977),
(@GUID + 2, 2, -996.272278, 509.909851, 700.021),
(@GUID + 3, 1, -1002.76, 460.309, 699.974),
(@GUID + 3, 2, -974.982239, 489.090851, 700.021);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 2 AND @GUID + 3;
INSERT INTO `creature_path` (`guid`,`path`) VALUES
(@GUID + 2, @GUID + 2),
(@GUID + 3, @GUID + 3);

REPLACE INTO `creature_equip_template` (`CreatureID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(45935, 68005, 0, 0),
(45936, 68005, 0, 0);

DELETE FROM `creature_loot_template` WHERE `entry` = 45935;
INSERT INTO `creature_loot_template` (`entry`,`item`,`Chance`,`lootmode`,`groupid`,`reference`,`mincount`,`maxcount`) VALUES
(45935, 53010, 50, 1, 0, 0, 1, 6),   --  Embersilk Cloth
(45935, 68197, 5, 1, 0, 0, 1, 2),    --  Scavenged Animal Parts
(45935, 68198, 14, 1, 0, 0, 1, 2),   --  Ruined Embersilk Scraps
(45935, 657, 100, 1, 0, 657, 1, 1); --  Vortex Pinnacle trash loot
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
--  Servant of Asaad
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@GUID + 1, 45926, 657, 3, 1, 0, 1, -1112.144, 470.8629, 644.9246, 2.6529, 7200, 0, 0, 0, 0, 0),
(@GUID + 2, 45926, 657, 3, 1, 0, 1, -854.8455, 503.7344, 700.1058, 2.321288, 7200, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 45926;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(45926,0,0,0,0,0,100,30,5000,5000,10000,11000,11,58127,1,0,0,0,0,2,0,0,0,0,0,0,0,"Servant of Asaad cast Divine Storm"),
(45926,0,1,0,0,0,100,30,2000,2000,4000,4100,11,87771,1,0,0,0,0,2,0,0,0,0,0,0,0,"Servant of Asaad cast Crusader Strike"),
(45926,0,2,0,2,0,100,30,10,40,16000,17000,11,87772,1,0,0,0,0,1,0,0,0,0,0,0,0,"Servant of Asaad cast Hand of Protection (Rank 3)");

REPLACE INTO `creature_equip_template` (`CreatureID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(45926, 57032, 0, 0),
(45927, 57032, 0, 0);

DELETE FROM `creature_loot_template` WHERE `entry` = 45926;
INSERT INTO `creature_loot_template` (`entry`,`item`,`Chance`,`lootmode`,`groupid`,`reference`,`mincount`,`maxcount`) VALUES
(45926, 53010, 50, 1, 0, 0, 1, 6),   --  Embersilk Cloth
(45926, 68197, 5, 1, 0, 0, 1, 2),    --  Scavenged Animal Parts
(45926, 68198, 14, 1, 0, 0, 1, 2),   --  Ruined Embersilk Scraps
(45926, 657, 100, 1, 0, 657, 1, 1); --  Vortex Pinnacle trash loot
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Minister of Air
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@GUID + 1, 45930, 657, 3, 1, 0, 1, -1106.401, 485.3993, 644.9298, 2.6529, 7200, 0, 0, 0, 0, 0),
(@GUID + 2, 45930, 657, 3, 1, 0, 1, -1005.98, 478.215, 700.021, 0.8031495, 7200, 0, 0, 0, 0, 2),
(@GUID + 3, 45930, 657, 3, 1, 0, 1, -846.8299, 470.3351, 700.0483, 2.303835, 7200, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `entryorguid`=45930 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(45930,0,0,0,0,0,100,30,100,300,10000,20000,11,87768,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Minister of Air cast Lightning Nova"),
(45930,0,1,0,0,0,100,30,3000,4000,10000,17000,11,87762,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Minister of Air cast Lightning Lash");

DELETE FROM `spell_script_names` WHERE `spell_id` IN (87765, 92778);
INSERT INTO `spell_script_names` VALUES
(87765, 'spell_lightning_lash_dummy'),
(92778, 'spell_lightning_lash_dummy');

DELETE FROM `waypoint_data` WHERE `id` = @GUID + 2;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`) VALUES
(@GUID + 2, 1, -1005.98, 478.215, 700.021),
(@GUID + 2, 2, -978.202209, 506.996857, 700.021);

DELETE FROM `creature_path` WHERE `guid` IN (@GUID + 2);
INSERT INTO `creature_path` (`guid`,`path`) VALUES
(@GUID + 2, @GUID + 2);

REPLACE INTO `creature_equip_template` (`CreatureID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(45930, 58805, 0, 0),
(45931, 58805, 0, 0);

DELETE FROM `creature_loot_template` WHERE `entry` = 45930;
INSERT INTO `creature_loot_template` (`entry`,`item`,`Chance`,`lootmode`,`groupid`,`reference`,`mincount`,`maxcount`) VALUES
(45930, 53010, 50, 1, 0, 0, 1, 6),   --  Embersilk Cloth
(45930, 68197, 5, 1, 0, 0, 1, 2),    --  Scavenged Animal Parts
(45930, 68198, 14, 1, 0, 0, 1, 2),   --  Ruined Embersilk Scraps
(45930, 657, 100, 1, 0, -657, 1, 1); --  Vortex Pinnacle trash loot
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
--  Executor of the Caliph
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@GUID + 1, 45928, 657, 3, 1, 0, 1, -1123.944, 473.7014, 644.8436, 1.178468, 7200, 0, 0, 0, 0, 2),
(@GUID + 2, 45928, 657, 3, 1, 0, 1, -1021.22, 463.024, 700.021, 0.8031473, 7200, 0, 0, 0, 0, 2),
(@GUID + 3, 45928, 657, 3, 1, 0, 1, -1013.48, 470.767, 700.021, 0.8031495, 7200, 0, 0, 0, 0, 2),
(@GUID + 4, 45928, 657, 3, 1, 0, 1, -857.3542, 495.3455, 700.0806, 2.286381, 7200, 0, 0, 0, 0, 0),
(@GUID + 5, 45928, 657, 3, 1, 0, 1, -824.0278, 472.4254, 700.106, 2.338741, 7200, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 45928;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(45928,0,0,0,0,0,100,30,500,1000,10000,11000,11,87759,1,0,0,0,0,2,0,0,0,0,0,0,0,"Executor of the Caliph cast Shockwave"),
(45928,0,1,0,0,0,100,30,2000,2500,5000,6000,11,76622,1,0,0,0,0,2,0,0,0,0,0,0,0,"Executor of the Caliph cast Sunder Armor"),
(45928,0,2,0,0,0,100,30,4000,4000,7000,8000,11,78660,1,0,0,0,0,2,0,0,0,0,0,0,0,"Executor of the Caliph cast Devastate"),
(45928,0,3,0,2,0,100,30,20,50,13000,14000,11,87761,1,0,0,0,0,1,0,0,0,0,0,0,0,"Executor of the Caliph cast Rally");

DELETE FROM `waypoint_data` WHERE `id` IN (@GUID + 1, @GUID + 2, @GUID + 3);
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`) VALUES
(@GUID + 1, 1, -1116.13, 491.363, 644.84),
(@GUID + 1, 2, -1123.57, 473.867, 644.856),
(@GUID + 2, 1, -1021.22, 463.024, 700.021),
(@GUID + 2, 2, -993.442200, 491.805847, 700.021),
(@GUID + 3, 1, -1013.48, 470.767, 700.021),
(@GUID + 3, 2, -985.702209, 499.548859, 700.021);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 3;
INSERT INTO `creature_path` (`guid`,`path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2),
(@GUID + 3, @GUID + 3);

REPLACE INTO `creature_equip_template` (`CreatureID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(45928, 57027, 0, 0),
(45929, 57027, 0, 0);

DELETE FROM `creature_loot_template` WHERE `entry` = 45928;
INSERT INTO `creature_loot_template` (`entry`,`item`,`Chance`,`lootmode`,`groupid`,`mincount`,`maxcount`) VALUES
(45928, 53010, 50, 0, 0, 1, 6),   --  Embersilk Cloth
(45928, 68197, 5, 0, 0, 1, 2),    --  Scavenged Animal Parts
(45928, 68198, 14, 0, 0, 1, 2),   --  Ruined Embersilk Scraps
(45928, 657, 100, 0, 657, 1, 1); --  Vortex Pinnacle trash loot
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
--  Skyfall Star
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@GUID + 1, 45932, 657, 3, 1, 0, 0, -924.444, 565.505, 716.6143, 0, 7200, 0, 0, 0, 0, 0),
(@GUID + 2, 45932, 657, 3, 1, 0, 0, -919.589, 557.378, 716.6143, 0, 7200, 0, 0, 0, 0, 0),
(@GUID + 3, 45932, 657, 3, 1, 0, 0, -918.365, 575.523, 716.6143, 0, 7200, 0, 0, 0, 0, 0),
(@GUID + 4, 45932, 657, 3, 1, 0, 0, -911.5, 559.076, 716.6143, 0, 7200, 0, 0, 0, 0, 0),
(@GUID + 5, 45932, 657, 3, 1, 0, 0, -922.568, 572.76, 716.6143, 0, 7200, 0, 0, 0, 0, 0),
(@GUID + 6, 45932, 657, 3, 1, 0, 0, -917.411, 562.898, 716.6143, 0, 7200, 0, 0, 0, 0, 0),
(@GUID + 7, 45932, 657, 3, 1, 0, 0, -910.854, 565.316, 716.6143, 0, 7200, 0, 0, 0, 0, 0),
(@GUID + 8, 45932, 657, 3, 1, 0, 0, -911.905, 572.38, 716.6143, 0, 7200, 0, 0, 0, 0, 0),
(@GUID + 9, 45932, 657, 3, 1, 0, 0, -690.545, 500.667, 648.0363, 2.897247, 7200, 0, 0, 0, 0, 0),
(@GUID + 10, 45932, 657, 3, 1, 0, 0, -693.46, 498.672, 648.0363, 2.897247, 7200, 0, 0, 0, 0, 0),
(@GUID + 11, 45932, 657, 3, 1, 0, 0, -692.582, 509.233, 648.0363, 2.897247, 7200, 0, 0, 0, 0, 0),
(@GUID + 12, 45932, 657, 3, 1, 0, 0, -696.323, 507.385, 648.0363, 2.897247, 7200, 0, 0, 0, 0, 0),
(@GUID + 13, 45932, 657, 3, 1, 0, 0, -690.71, 505.573, 648.0363, 2.897247, 7200, 0, 0, 0, 0, 0),
(@GUID + 14, 45932, 657, 3, 1, 0, 0, -697.596, 500.194, 648.0363, 2.897247, 7200, 0, 0, 0, 0, 0),
(@GUID + 15, 45932, 657, 3, 1, 0, 0, -699.214, 507.453, 648.0363, 2.897247, 7200, 0, 0, 0, 0, 0),
(@GUID + 16, 45932, 657, 3, 1, 0, 0, -698.644, 503.625, 648.0363, 2.897247, 7200, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 45932;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(45932,0,0,0,0,0,100,30,1000,6000,6000,10000,11,87854,1,0,0,0,0,5,0,0,0,0,0,0,0,"Skyfall Star cast Arcane Barrage");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
--  Skyfall
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@GUID + 1, 45981, 657, 3, 1, 0, 0, -917.865, 567.325, 717.1413, 3.909538, 7200, 0, 0, 0, 0, 0),
(@GUID + 2, 45981, 657, 3, 1, 0, 0, -695.193, 503.347, 648.4973, 3.106686, 7200, 0, 0, 0, 0, 0);

DELETE FROM `creature_template_aura` WHERE `entry` = 45981;
INSERT INTO `creature_template_aura` (`entry`,`aura`) VALUES
(45981, 85719);
/*---------------------------------------------------------------------------------------------------------------*/
/*                                               OTHER EVENTS                                                    */
/*---------------------------------------------------------------------------------------------------------------*/
--  Grounding Field
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (87724);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 87724, 0, 0, 31, 0, 3, 47085, 0, 0, 0, 0, '', ''),
(13, 1, 87724, 0, 0, 1, 0, 87721, 0, 0, 0, 0, 0, '', ''),
(13, 2, 87724, 0, 1, 31, 0, 3, 47085, 0, 0, 0, 0, '', ''),
(13, 2, 87724, 0, 1, 1, 0, 87722, 0, 0, 0, 0, 0, '', ''),
(13, 4, 87724, 0, 2, 31, 0, 3, 47085, 0, 0, 0, 0, '', ''),
(13, 4, 87724, 0, 2, 1, 0, 87723, 0, 0, 0, 0, 0, '', '');

DELETE FROM `quest_poi` WHERE (`questId`=28760 AND `id`=3) OR (`questId`=28760 AND `id`=4) OR (`questId`=28779 AND `id`=1) OR (`questId`=28779 AND `id`=0);
INSERT INTO `quest_poi` (`questId`,`id`,`objIndex`,`mapid`,`WorldMapAreaId`,`FloorId`,`unk3`,`unk4`) VALUES
(28760, 3, 0, 657, 769, 1, 0, 7),
(28760, 4, -1, 657, 769, 1, 0, 7),
(28779, 1, 4, 657, 769, 1, 0, 7),
(28779, 0, -1, 657, 769, 1, 0, 7);

DELETE FROM `quest_poi_points` WHERE (`questId`=28760 AND `id`=3) OR (`questId`=28760 AND `id`=4) OR (`questId`=28779 AND `id`=1) OR (`questId`=28779 AND `id`=0);
INSERT INTO `quest_poi_points` (`questId`,`id`,`idx`,`x`,`y`) VALUES
(28760, 3, 0, -624, 506),
(28760, 4, 0, -328, -11),
(28779, 1, 0, -719, 4),
(28779, 0, 0, -317, -14);

DELETE FROM `spell_script_names` WHERE `spell_id` = 87726;
INSERT INTO `spell_script_names` VALUES
(87726, 'spell_grounding_field');

DELETE FROM `creature_template_aura` WHERE `entry` = 45991;
INSERT INTO `creature_template_aura` (`entry`,`aura`) VALUES
(45991, 85734);

DELETE FROM `disables` WHERE `sourceType` = 2 AND `entry` = 657;

DELETE FROM `creature_template_currency` WHERE `entry` IN (43876,43874,43879);
INSERT INTO `creature_template_currency` (`entry`, `currencyId`, `currencyCount`) VALUES
(43876, 395, 70),
(43874, 395, 70),
(43879, 395, 70);
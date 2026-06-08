-- [SQL] [Blue's report] [9794] Professions - Alchemy Specializations are now obtainable for Alliance
UPDATE `creature_template` SET `npcflag` = `npcflag`|2 WHERE `entry` = 5499;
-- Potion Master
UPDATE `quest_template` SET `RequiredSkillPoints` = 475, `OfferRewardText` = 'Excellent!', `RequestItemsText` = 'Have you the potions?', `CompletedText` = 'Return to an alchemy trainer in any capital city.' WHERE `Id` = 29067;
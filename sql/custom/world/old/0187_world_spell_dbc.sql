DELETE FROM spell_dbc WHERE id = 300000; -- Dummy Aura
INSERT INTO spell_dbc (id, attributes, attributesEx, attributesEx2, attributesEx3, attributesEx4, attributesEx5, attributesEx6, attributesEx7, attributesEx8, attributesEx9, castingTimeIndex, durationIndex, powerType, rangeIndex, speed, spellVisualId_1, spellVisualId_2, spellIconId, activeIconId, schoolMask, runeCostId, spellDifficultyId, spellScalingId, spellAuraOptionsId, spellAuraRestrictionsId, spellCastingRequirementsId, spellCategoriesId, spellClassOptionsId, spellCooldownsId, spellEquippedItemsId, spellInterruptsId, spellLevelsId, spellPowerId, spellReagentsId, spellShapeshiftId, spellTargetRestrictionsId, spellTotemsId) VALUES 
(300000, 0, 0x00004000, 0, 0x00000080, 0, 0, 0, 0, 0, 0, 0, 5, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

DELETE FROM spelleffect_dbc WHERE id = 300004;
INSERT INTO spelleffect_dbc (id, effect, effectValueMultiplier, effectApplyAuraName, effectAmplitude, effectBasePoints, effectBonusCoefficient, effectDamageMultiplier, effectChainTarget, effectDieSides, effectItemType, effectMechanic, effectMiscValue, effectMiscValueB, effectPointsPerComboPoint, effectRadiusIndex, effectRadiusMaxIndex, effectRealPointsPerLevel, effectSpellClassMask_1, effectSpellClassMask_2, effectSpellClassMask_3, effectTriggerSpell, effectImplicitTargetA, effectImplicitTargetB, effectSpellId, effectIndex) VALUES 
(300004, 6, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 27, 0, 300000, 0);

UPDATE creature_template SET ScriptName = 'npc_dru_wild_mushroom' WHERE entry = 47649;

DELETE FROM spell_script_names WHERE spell_id = 88751;
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(88751, 'spell_dru_wild_mushroom_detonate');

DELETE FROM spell_bonus_data WHERE entry = 78777;
INSERT INTO spell_bonus_data (entry, direct_bonus, comments) VALUES
(78777, 0.6032, 'Wild Mushroom Explosion');

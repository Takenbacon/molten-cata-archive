-- False Idols
DELETE FROM `quest_template_addon` WHERE `Id` = '25705';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`) VALUES ('25705', '-203289', '8');

-- Deactivating the Spire
DELETE FROM `quest_template_addon` WHERE `Id` = '8889';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`) VALUES ('8889', '-180916', '-180919', '-180920', '1', '1', '1');

DELETE FROM `spell_dbc` WHERE `id` IN('34448', '34452');
INSERT INTO `spell_dbc` (`id`, `castingTimeIndex`, `durationIndex`, `rangeIndex`, `spellIconId`) VALUES
('34448', '1', '0', '1', '1'),
('34452', '1', '0', '1', '1');

DELETE FROM `spelleffect_dbc` WHERE `effectSpellId` IN('34448', '34452');
INSERT INTO `spelleffect_dbc` (`id`, `effect`, `effectApplyAuraName`, `effectBasePoints`, `effectImplicitTargetA`, `effectImplicitTargetB`, `effectSpellId`, `effectIndex`) VALUES
('300012', '77', '0', '0', '1', '0', '34448', '0'),
('300013', '77', '0', '0', '1', '0', '34452', '0');

DELETE FROM `dbc_spell` WHERE `id` IN('34448', '34452');
INSERT INTO `dbc_spell` (`id`, `name`, `name_subtext`, `description`, `aura_description`) VALUES
('34448', 'Serverside spell orb of translocation', '(gobjid=180911)', 'none', 'none'),
('34452', 'Serverside spell orb of translocation', '(gobjid=180912)', 'none', 'none');

DELETE FROM `spell_scripts` WHERE `id` IN('34448', '34452');
INSERT INTO `spell_scripts` (`id`, `command`, `datalong`, `dataint`, `x`, `y`, `z`, `o`) VALUES
('34448', '6', '530', '0', '9330', '-7812', '137', '5'),
('34452', '6', '530', '0', '9333', '-7879', '75', '2');

-- Deactivate An'owyn
DELETE FROM `quest_template_addon` WHERE `Id` = '9169';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`) VALUES ('9169', '-181359', '1');

-- The Stagnant Oasis
DELETE FROM `quest_template_addon` WHERE `Id` = '877';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`) VALUES ('877', '-3737', '1');

-- Marking the Path
DELETE FROM `quest_template_addon` WHERE `Id` = '9391';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`) VALUES ('9391', '-181581', '-181580', '-181579', '1', '1', '1');

-- Clues in the Thicket
DELETE FROM `quest_template_addon` WHERE `Id` = '9971';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`) VALUES ('9971', '-183789', '1');

-- Restoring the Light
DELETE FROM `quest_template_addon` WHERE `Id` = '10021';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`) VALUES ('10021', '-182563', '-182565', '-182566', '1', '1', '1');

-- The Path of Glory
DELETE FROM `quest_template_addon` WHERE `Id` = '10047';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`) VALUES ('10047', '-182789', '8');

-- Disrupt Their Reinforcements
DELETE FROM `quest_template_addon` WHERE `Id` = '10144';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`) VALUES ('10144', '-184414', '-184415', '1', '1');

-- Disrupt Their Reinforcements (Horde)
DELETE FROM `quest_template_addon` WHERE `Id` = '10208';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`) VALUES ('10208', '-184290', '-184289', '1', '1');

-- Protecting Our Own
DELETE FROM `quest_template_addon` WHERE `Id` = '10457';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`) VALUES ('10457', '-184631', '5');

DELETE FROM `spell_dbc` WHERE `id` = 36024;
INSERT INTO `spell_dbc` (`id`, `castingTimeIndex`, `durationIndex`, `rangeIndex`, `spellIconId`) VALUES
('36024', '1', '0', '1', '1');

DELETE FROM `spelleffect_dbc` WHERE `effectSpellId` = 36024;
INSERT INTO `spelleffect_dbc` (`id`, `effect`, `effectApplyAuraName`, `effectBasePoints`, `effectImplicitTargetA`, `effectImplicitTargetB`, `effectSpellId`, `effectIndex`) VALUES
('300014', '77', '0', '0', '1', '0', '36024', '0');

DELETE FROM `dbc_spell` WHERE `id` = 36024;
INSERT INTO `dbc_spell` (`id`, `name`, `name_subtext`, `description`, `aura_description`) VALUES
('36024', 'Serverside spell grove seedling', '(gobjid=184631)', 'none', 'none');

DELETE FROM `spell_scripts` WHERE `id` = 36024;
INSERT INTO `spell_scripts` (`id`, `command`, `datalong`, `datalong2`, `x`, `y`, `z`, `o`) VALUES
('36024', '10', '21072', '20000', '0', '0', '0', '0');

-- Veil Lithic: Preemptive Strike
DELETE FROM `quest_template_addon` WHERE `Id` = '10861';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`) VALUES ('10861', '-185211', '3');

-- Veil Shalas: Signal Fires
DELETE FROM `quest_template_addon` WHERE `Id` = '10874';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`, `RequiredNpcOrGoCount4`) VALUES ('10874', '-185216', '-185217', '-185218', '-185219', '1', '1', '1', '1');

-- Reading the Meters
DELETE FROM `quest_template_addon` WHERE `Id` = '11900';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`, `RequiredNpcOrGoCount4`) VALUES ('11900', '-188100', '-188101', '-188102', '-188103', '1', '1', '1', '1');

-- Hatching a Plan
DELETE FROM `quest_template_addon` WHERE `Id` = '11936';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`) VALUES ('11936', '-188133', '5');

-- Call to Arms!
DELETE FROM `quest_template_addon` WHERE `Id` = '11965';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`) VALUES ('11965', '-188163', '1');

-- Defiling the Defilers
DELETE FROM `quest_template_addon` WHERE `Id` = '12265';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`) VALUES ('12265', '-188695', '8');

-- Vandalizing Jotunheim
DELETE FROM `quest_template_addon` WHERE `Id` = '13084';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`) VALUES ('13084', '-191820', '10');

-- The Witness and the Hero
DELETE FROM `quest_template_addon` WHERE `Id` = '13034';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`) VALUES ('13034', '-192493', '-192494', '-192495', '1', '1', '1');

-- A Lesson Learned
DELETE FROM `quest_template_addon` WHERE `Id` = '10515';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`) VALUES ('10515', '-184684', '10');

-- Spill Their Blood
DELETE FROM `quest_template_addon` WHERE `Id` = '13134';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`) VALUES ('13134', '-192933', '-192932', '0', '5', '5');

-- Where Are They Coming From?
DELETE FROM `quest_template_addon` WHERE `Id` = '13117';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`) VALUES ('13117', '-192858', '1');

-- Learning to Leave and Return: the Magical Way
DELETE FROM `quest_template_addon` WHERE `Id` = '12790';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`) VALUES ('12790', '-191229', '-191230', '1', '1');

-- The Honored Ancestors (10759)
DELETE FROM `quest_template_addon` WHERE `Id` = '11605';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`) VALUES ('11605', '-187662', '-187663', '-187664', '1', '1', '1');

-- The Aberrations Must Die
DELETE FROM `quest_template_addon` WHERE `Id` = '13425';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`) VALUES ('13425', '-191840', '30');

-- Aberrations
DELETE FROM `quest_template_addon` WHERE `Id` = '12925';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`) VALUES ('12925', '-191840', '30');

-- The Runic Prophecies
DELETE FROM `quest_template_addon` WHERE `Id` = '11993';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`) VALUES ('11993', '-188264', '-188288', '-188289', '1', '1', '1');

-- The Runic Prophecies (Horde)
DELETE FROM `quest_template_addon` WHERE `Id` = '12058';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`) VALUES ('12058', '-188264', '-188288', '-188289', '1', '1', '1');

-- Breaking Through Jin'Alai
DELETE FROM `quest_template_addon` WHERE `Id` = '12627';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`, `RequiredNpcOrGoCount4`) VALUES ('12627', '-190630', '-190630', '-190619', '-190620', '1', '1', '1', '1');

-- Doorway to the Abyss
DELETE FROM `quest_template_addon` WHERE `Id` = '10392';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo2`, `RequiredNpcOrGoCount2`) VALUES ('10392', '-182935', '1');
-- Invasion Point: Annihilator
DELETE FROM `quest_template_addon` WHERE `Id` = '10397';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo2`, `RequiredNpcOrGoCount2`) VALUES ('10397', '-182935', '1');

-- The Shrine of Dath'Remar
DELETE FROM `quest_template_addon` WHERE `Id` = '8345';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`) VALUES ('8345', '-180516', '1');

-- Investigate the Amani Catacombs
DELETE FROM `quest_template_addon` WHERE `Id` = '9193';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`) VALUES ('9193', '-181148', '10');

-- A Little Dash of Seasoning
DELETE FROM `quest_template_addon` WHERE `Id` = '9275';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`) VALUES ('9275', '-181250', '-181251', '-181252', '1', '1', '1');

-- Healing the Lake
DELETE FROM `quest_template_addon` WHERE `Id` = '9294';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`) VALUES ('9294', '-181433', '1');

-- From the Ashes
DELETE FROM `quest_template_addon` WHERE `Id` = '10771';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`) VALUES ('10771', '-185124', '-185147', '-185148', '1', '1', '1');

-- Weapons of Destruction
DELETE FROM `quest_template_addon` WHERE `Id` = '12660';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`) VALUES ('12660', '-190590', '4');

-- Don't Forget the Eggs!
DELETE FROM `quest_template_addon` WHERE `Id` = '29808';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`) VALUES ('29808', '-193051', '6');

-- Recruitment (11259)
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = '49340';
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES ('49340', '91942', '1', '0');
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceGroup`='49340') AND (`SourceEntry`='91942');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('18', '49340', '91942', '9', '26800', 'Raufen - Required quest active (Recruiter)');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `NegativeCondition`, `Comment`) VALUES ('18', '49340', '91942', '8', '26800', '1', 'Raufen - Forbidden rewarded quest (Recruiter)');
-- TODO:
-- ID - 91945 Reverse Cast Ride Vehicle
-- Add vehicle to Darnell to pick up corpses

-- The Truth of the Grave
UPDATE `smart_scripts` SET `event_param1`='11132' WHERE (`entryorguid`='38910') AND (`source_type`='0') AND (`id`='0') ;
DELETE FROM `gossip_menu_option` WHERE `menu_id` = '11132';
INSERT INTO `gossip_menu_option` (`menu_id`, `option_text`, `option_id`, `npc_option_npcflag`) VALUES ('11132', 'You\'re not hideous, Lilian... you\'re one of us. Here, look in this mirror, see for yourself.', '1', '1');

-- Assault on the Rotbrain Encampment
UPDATE `quest_template` SET `Method`='2', `SpecialFlags`='4' WHERE (`Id`='24971');

-- Variety is the Spice of Death
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceGroup`='38933') AND (`SourceEntry`='73123');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('18', '38933', '73123', '9', '24976', 'Raufen - Required quest active (Recruiter)');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `NegativeCondition`, `Comment`) VALUES ('18', '38933', '73123', '8', '24976', '1', 'Raufen - Forbidden rewarded quest (Recruiter)');

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = '38933';
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES ('38933', '73123', '11', '0');

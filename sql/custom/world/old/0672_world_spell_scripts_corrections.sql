-- Lifeblood wrong ranked spell used
UPDATE `spell_script_names` SET `spell_id`='-81708' WHERE (`spell_id`='-55428') AND (`ScriptName`='spell_gen_lifeblood');

-- Guardian spirit is no longer ranked spell
UPDATE `spell_script_names` SET `spell_id`='47788' WHERE (`spell_id`='-47788') AND (`ScriptName`='spell_pri_guardian_spirit');

-- Death Coil is no longer ranked spell
UPDATE `spell_script_names` SET `spell_id`='47541' WHERE (`spell_id`='-47541') AND (`ScriptName`='spell_dk_death_coil');

-- Living Bomb is no longer ranked spell
UPDATE `spell_script_names` SET `spell_id`='44457' WHERE (`spell_id`='-44457') AND (`ScriptName`='spell_mage_living_bomb');

-- Ardent Defender is no longer ranked spell
UPDATE `spell_script_names` SET `spell_id`='31850' WHERE (`spell_id`='-31850') AND (`ScriptName`='spell_pal_ardent_defender');

-- Blast Wave is no longer ranked spell
UPDATE `spell_script_names` SET `spell_id`='11113' WHERE (`spell_id`='-11113') AND (`ScriptName`='spell_mage_blast_wave');

-- Primal Tenacity no longer exists
DELETE FROM `spell_script_names` WHERE (`spell_id`='-33851') AND (`ScriptName`='spell_dru_primal_tenacity');

-- Seal of Command script no longer exists
DELETE FROM `spell_script_names` WHERE (`spell_id`='20425') AND (`ScriptName`='spell_pal_judgement_of_command');

-- Moved Ignite to ranked-chain
DELETE FROM `spell_script_names` WHERE (`ScriptName`='spell_mage_ignite');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-11119', 'spell_mage_ignite');

-- Moved Feral Agression to ranked-chain
DELETE FROM `spell_script_names` WHERE (`spell_id`='16859') AND (`ScriptName`='spell_dru_feral_aggression');
UPDATE `spell_script_names` SET `spell_id`='-16858' WHERE (`spell_id`='16858') AND (`ScriptName`='spell_dru_feral_aggression');

-- Moved Cheat Death to ranked-chain
DELETE FROM `spell_script_names` WHERE (`ScriptName`='spell_rog_cheat_death');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-31228', 'spell_rog_cheat_death');

-- Moved Shadow Infusion to ranked-chain
DELETE FROM `spell_script_names` WHERE (`ScriptName`='spell_dk_shadow_infusion');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-48965', 'spell_dk_shadow_infusion');

-- Moved Honor Among Thieves to ranked-chain
DELETE FROM `spell_script_names` WHERE (`ScriptName`='spell_rog_honor_among_thieves');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-51698', 'spell_rog_honor_among_thieves');

-- Moved Judgements of the Just to ranked-chain
DELETE FROM `spell_script_names` WHERE (`spell_id`='53696') AND (`ScriptName`='spell_pal_judgements_of_the_just');
UPDATE `spell_script_names` SET `spell_id`='-53695' WHERE (`spell_id`='53695') AND (`ScriptName`='spell_pal_judgements_of_the_just');

-- Moved Solar Shower to ranked-chain
DELETE FROM `spell_script_names` WHERE (`ScriptName`='spell_druid_solar_shower');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-81006', 'spell_druid_solar_shower');

-- Moved Evangelism to ranked-chain
DELETE FROM `spell_script_names` WHERE (`spell_id`='81662') AND (`ScriptName`='spell_pri_evangelism');
UPDATE `spell_script_names` SET `spell_id`='-81659' WHERE (`spell_id`='81659') AND (`ScriptName`='spell_pri_evangelism');

-- Moved Safeless Healer to ranked-chain
DELETE FROM `spell_script_names` WHERE (`spell_id`='85804') AND (`ScriptName`='spell_pal_safeless_healer');
UPDATE `spell_script_names` SET `spell_id`='-85803' WHERE (`spell_id`='85803') AND (`ScriptName`='spell_pal_safeless_healer');

-- Moved Eternal Glory to ranked-chain
DELETE FROM `spell_script_names` WHERE (`spell_id`='87164') AND (`ScriptName`='spell_pal_eternal_glory');
UPDATE `spell_script_names` SET `spell_id`='-87163' WHERE (`spell_id`='87163') AND (`ScriptName`='spell_pal_eternal_glory');

-- Moved Ebon Plaguebringer to ranked-chain
DELETE FROM `spell_script_names` WHERE (`spell_id`='51160') AND (`ScriptName`='spell_dk_ebon_plaguebringer');
UPDATE `spell_script_names` SET `spell_id`='-51099' WHERE (`spell_id`='51099') AND (`ScriptName`='spell_dk_ebon_plaguebringer');

-- Removed wrong Everlasting Affliction assigment
DELETE FROM `spell_script_names` WHERE (`spell_id`='47201') AND (`ScriptName`='spell_warl_everlasting_affliction');

-- Assigned script for Netherbloom
DELETE FROM `spell_script_names` WHERE `spell_id` = '28702';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('28702', 'spell_gen_netherbloom');

-- Assigned script for Nightmare Vine
DELETE FROM `spell_script_names` WHERE `spell_id` = '28720';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('28720', 'spell_gen_nightmare_vine');

-- Moved Grand Crusader to SpellScripts
DELETE FROM `spell_ranks` WHERE `first_spell_id` = '75806';
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
('75806', '75806', '1'),
('75806', '85043', '2');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-75806';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-75806', 'spell_pal_grand_crusader');

-- Corrected typo
UPDATE `spell_script_names` SET `ScriptName`='spell_pri_holy_word_sanctuary' WHERE (`spell_id`='88685') AND (`ScriptName`='spell_pri_holy_world_sanctuary');

-- Assigned script for Renew
DELETE FROM `spell_script_names` WHERE `spell_id` = '139';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('139', 'spell_pri_renew');

-- Obsidian Armor gen spell assigned
DELETE FROM `spell_script_names` WHERE `spell_id` = '27539';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('27539', 'spell_gen_obsidian_armor');

-- Tricks of Trades assigned
DELETE FROM `spell_script_names` WHERE `spell_id` = '57934';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('57934', 'spell_rog_tricks_of_the_trade');
DELETE FROM `spell_script_names` WHERE `spell_id` = '59628';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('59628', 'spell_rog_tricks_of_the_trade_proc');

-- Delete non existing spells from npc_trainer
DELETE npc.* FROM npc_trainer npc LEFT JOIN dbc_spell spell ON npc.spell = spell.id WHERE npc.spell > 0 AND spell.id IS NULL;

DELETE FROM `npc_trainer` WHERE (`entry`='5024') AND (`spell`='-5024');

-- Filled missing flags
UPDATE `creature_template` SET `npcflag`='4241' WHERE (`entry`='49885');
UPDATE `creature_template` SET `npcflag`='17' WHERE `entry` IN('45139', '11066', '11046', '10266', '6387', '1383', '2857', '5811');
UPDATE `creature_template` SET `npcflag`='19' WHERE (`entry`='3412');

-- Delete non-existing spells from spell_proc_event
DELETE spellProc.* FROM spell_proc_event spellProc LEFT JOIN dbc_spell spell ON spellProc.entry = spell.id WHERE spell.id IS NULL;

-- Set Default faction (35) for templates with non-set faction
UPDATE creature_template SET faction_A = 35 WHERE faction_A = 0;
UPDATE creature_template SET faction_H = 35 WHERE faction_H = 0;

-- Remove non-existing spell links
DELETE FROM spell_linked_spell WHERE spell_effect = 63510;

-- Remove outdated spell scripts
DELETE FROM `spell_script_names` WHERE (`spell_id`='13161') AND (`ScriptName`='spell_hun_aspect_of_the_beast');
DELETE FROM `spell_script_names` WHERE (`spell_id`='69366') AND (`ScriptName`='spell_dru_moonkin_form_passive');
DELETE FROM `spell_script_names` WHERE (`spell_id`='20911');
DELETE FROM `spell_script_names` WHERE (`spell_id`='25899');

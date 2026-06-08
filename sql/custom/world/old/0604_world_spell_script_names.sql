UPDATE `spell_script_names` SET `ScriptName`='spell_item_shadowmourne_soul_fragment' WHERE (`spell_id`='71905') AND (`ScriptName`='spell_item_shadowmourne');

DELETE FROM `spell_script_names` WHERE spell_id = '71903';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('71903', 'spell_item_shadowmourne');

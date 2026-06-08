DELETE FROM spell_script_names WHERE spell_id = 80326;
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(80326, 'spell_camouflage_periodic');

DELETE FROM spell_linked_spell WHERE spell_trigger IN (51753, 51755);
INSERT INTO `spell_linked_spell` (`spell_trigger`,`spell_effect`,`type`,`comment`) VALUES 
(51753,51755,1,'Camouflage - trigger Camouflage aura'),
(51755,80326,2,'Camouflage - trigger Camouflage Periodic');
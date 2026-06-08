DELETE FROM spell_script_names WHERE spell_id = 74455;
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(74455, 'spell_saviana_conflagration');

UPDATE instance_template SET script = "instance_ruby_sanctum" WHERE map = 724;

DELETE FROM creature WHERE id = 39863;

UPDATE creature SET MovementType = 0, spawndist = 0 WHERE id IN (26712, 39746, 39794, 39794);

UPDATE creature_template SET ScriptName = '' WHERE entry IN (39863, 40029, 40041, 40081, 40083, 40142, 40146);
UPDATE creature_template SET scale = 1 WHERE entry IN (40001, 40670, 40671, 40672, 40135, 40673, 40674, 40675); -- Combustion / Consumption

UPDATE creature_template SET ScriptName = 'npc_meteor_strike' WHERE entry = 40029;
UPDATE creature_template SET ScriptName = 'boss_halion' WHERE entry = 39863;
UPDATE creature_template SET ScriptName = 'boss_halion_twilight' WHERE entry = 40142;
UPDATE creature_template SET ScriptName = 'npc_halion_controller' WHERE entry = 40146;
UPDATE creature_template SET ScriptName = 'npc_shadow_orb' WHERE entry = 40083;
UPDATE creature_template SET ScriptName = 'npc_shadow_orb_carrier' WHERE entry = 40081;
UPDATE creature_model_info SET bounding_radius = 1.8, combat_reach = 18 WHERE modelid = 31952;

UPDATE gameobject_template SET flags = 32, ScriptName = 'go_twilight_portal' WHERE entry IN (202795, 202796);
UPDATE gameobject_template SET data10 = 74807, flags = 32 WHERE entry = 202794;

DELETE FROM spell_area WHERE spell = 74807;
INSERT INTO spell_area (spell,area) VALUES 
(74807,4987);

DELETE FROM `spell_linked_spell` WHERE (`spell_trigger`='-74562') AND (`spell_effect`='74610');
DELETE FROM `spell_linked_spell` WHERE (`spell_trigger`='-74792') AND (`spell_effect`='74800');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (74562,74567,74610,74641,74792,74795,74800,74805,74807,74808,74812,75396,74769,77844,77845,77846);
DELETE FROM spell_script_names WHERE spell_id IN(74803,74629,74795,74567,74792,74562,74769,77844,77845,77846, 75415);
INSERT INTO spell_script_names (spell_id,ScriptName) VALUES 
(74803,'spell_halion_combustion_periodic'),
(74629,'spell_halion_combustion_periodic'),
(74795,'spell_halion_mark'),
(74567,'spell_halion_mark'),
(74792,'spell_halion_combustion_periodic_aura'),
(74562,'spell_halion_combustion_periodic_aura'),
(74769,'spell_halion_twilight_cutter'),
(77844,'spell_halion_twilight_cutter'),
(77845,'spell_halion_twilight_cutter'),
(77846,'spell_halion_twilight_cutter'),
(75415,'spell_rallying_shout');

DELETE FROM spell_linked_spell WHERE spell_trigger IN(74792,74562,-74795,-74567,74812);
INSERT INTO spell_linked_spell (spell_trigger,spell_effect,type,comment) VALUES 
(74792,74795,2,'Halion - Soul consumption triggers mark'),
(74562,74567,2,'Halion - Fiery Combustion triggers mark'),
(74812,-74807,1,'Halion - remove phasing aura');

DELETE FROM spell_group_stack_rules WHERE group_id = 2017;
INSERT INTO spell_group_stack_rules (group_id,stack_rule) VALUES 
(2017,1);
DELETE FROM spell_group WHERE id = 2017;
INSERT INTO spell_group VALUES
(2017, 74826, 'Ruby Sanctum Aura'),
(2017, 74827, 'Ruby Sanctum Aura'),
(2017, 74828, 'Ruby Sanctum Aura'),
(2017, 74829, 'Ruby Sanctum Aura'),
(2017, 74830, 'Ruby Sanctum Aura'),
(2017, 74831, 'Ruby Sanctum Aura'),
(2017, 74832, 'Ruby Sanctum Aura'),
(2017, 74833, 'Ruby Sanctum Aura'),
(2017, 74834, 'Ruby Sanctum Aura'),
(2017, 74835, 'Ruby Sanctum Aura'),
(2017, 74836, 'Ruby Sanctum Aura');

UPDATE creature_template SET scale='2' WHERE (entry='40041');

DELETE FROM creature_template_aura WHERE entry IN(40041,40001,40670,40671,40672,40135,40673,40674,40675);
INSERT INTO creature_template_aura (entry,aura) VALUES 
(40041,74713),
(40001,74629),
(40670,74629),
(40671,74629),
(40672,74629),
(40135,74803),
(40673,74803),
(40674,74803),
(40675,74803);

DELETE FROM creature_text WHERE entry IN(39863, 40142);
INSERT INTO creature_text (entry, groupid, id, text, type, language, probability, emote, duration, sound, comment) VALUES
 -- Halion (normal)
(39863,1,0,'Not good enough.',14,0,0,0,0,17504,'Halion SAY_BERSERK'),
(39863,2,0,'Another "hero" falls.',14,0,0,0,0,17501,'Halion SAY_SLAY'),
(39863,3,0,'Relish this victory, mortals, for it will be your last! This world will burn with the master\'s return!',14,0,0,0,0,17503,'Halion SAY_DEATH'),
(39863,4,0,'Meddlesome insects! You\'re too late: The Ruby Sanctum\'s lost.',14,0,0,0,0,17499,'Halion SAY_SPAWN'),
(39863,5,0,'Your world teeters on the brink of annihilation. You will ALL bear witness to the coming of a new age of DESTRUCTION!',14,0,0,0,0,17500,'Halion SAY_AGGRO'),
(39863,6,0,'The heavens burn!',14,0,0,0,0,17505,'Halion SAY_FIREBALL'),
(39863,7,0,'You will find only suffering within the realm of twilight! Enter if you dare!',14,0,0,0,0,17507,'Halion SAY_PHASE_2'),
(39863,8,0,'Your efforts force halion further out of the physical realm',41,0,0,0,0,0,'Halion SAY_YOUR_EFFORTS'),
(39863,9,0,'Your companions\' efforts force halion further into the physical realm',41,0,0,0,0,0,'Halion SAY_COMP_EFFORTS'),
-- Halion (twilight)
(40142,1,0,'Not good enough.',14,0,0,0,0,17504,'Halion TW SAY_BERSERK'),
(40142,2,0,'Another "hero" falls.',14,0,0,0,0,17501,'Halion TW SAY_SLAY'),
(40142,2,1,'',14,0,0,0,0,17502,'Halion SAY_SLAY'),
(40142,3,0,'Relish this victory, mortals, for it will be your last! This world will burn with the master\'s return!',14,0,0,0,0,17503,'Halion TW SAY_DEATH'),
(40142,4,0,'Beware the shadow!',14,0,0,0,0,17506,'Halion TW SAY_SPHERE'),
(40142,5,0,'I am the light and the darkness! Cower, mortals, before the herald of Deathwing!',14,0,0,0,0,17508,'Halion TW SAY_PHASE_3'),
(40142,8,0,'Your efforts force halion further out of the twilight realm',41,0,0,0,0,0,'Halion SAY_YOUR_EFFORTS'),
(40142,9,0,'Your companions\' efforts force halion further into the twilight realm',41,0,0,0,0,0,'Halion SAY_COMP_EFFORTS'),
(40142,10,0,'The orbiting spheres pulse with dark energy!',41,0,0,0,0,0,'Halion SAY_SPHERES_WARN');
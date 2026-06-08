DELETE FROM spell_script_names WHERE spell_id IN (53475, 53487, 54015);
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(53487, 'spell_shalazar_change_standing'), -- Wolvar Honored
(53475, 'spell_shalazar_change_standing'), -- Oracle Friendly
(54015, 'spell_shalazar_change_standing'); -- Oracle Honored


DELETE FROM creature WHERE id IN (28667, 28668);
UPDATE creature_template SET ScriptName = 'npc_artruis_the_heartless' WHERE entry = 28659;
UPDATE creature_template SET ScriptName = 'npc_artruis_chief_generic' WHERE entry IN (28667, 28668);

DELETE FROM creature_template_aura WHERE entry IN (28667, 28668);

DELETE FROM conditions WHERE SourceEntry = 52185;
INSERT INTO conditions (SourceTypeOrReferenceId, SourceGroup, SourceEntry, ElseGroup, ConditionTypeOrReference, ConditionValue1, ConditionValue2, ConditionValue3, ErrorTextId, ScriptName, Comment) VALUES
(13, 0, 52185, 0, 18, 1, 28667, 0, 0, '', 'Shield of Light - target stalker'),
(13, 0, 52185, 0, 18, 1, 28668, 0, 0, '', 'Shield of Light - target stalker');

DELETE FROM creature_text WHERE entry = 28659;
INSERT INTO creature_text (entry,groupid,id,text,type,probability,emote,sound,comment) VALUES 
(28659,0,0,'Ah, the hero. Your little friends said you would come. This certainly saves me the trouble of hunting you down myself.',14,100,0,0,'Artruis - SAY_PHASE_1'),
(28659,1,0,'Even shattered into countless pieces, the crystals all around weaken me... perhaps I should not have underestimated the titans so...',14,100,0,0,'Artruis - SAY_PHASE_2'),
(28659,2,0,'These two brave, ignorant fools despise each other, yet somehow they both spoke of you as a hero. Perhaps you just lack the will to choose a side... let me extend you that opportunity.',14,100,0,0,'Artruis - SAY_PHASE_3');

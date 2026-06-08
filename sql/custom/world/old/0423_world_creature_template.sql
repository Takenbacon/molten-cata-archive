DELETE FROM smart_scripts WHERE entryorguid = 43126;

UPDATE creature_template SET difficulty_entry_1 = 0, faction_a = 16, faction_h = 16, mechanic_immune_mask = 613097436, AIName = '', ScriptName = 'npc_atramedes_spirit', mindmg = 619.2, maxdmg = 835.2, attackpower = 976, baseattacktime = 2000 WHERE entry IN (43126, 43130, 43129, 43128, 43127, 43125, 43122, 43119);

UPDATE creature_template SET spell1 = 80766, spell2 = 80871 WHERE entry = 43126; -- Spirit of Thaurissan   - Avatar
UPDATE creature_template SET spell1 = 80770, spell2 = 80872 WHERE entry = 43130; -- Spirit of Burningeye   - Whirlwind
UPDATE creature_template SET spell1 = 80769, spell2 = 80873 WHERE entry = 43129; -- Spirit of Shadowforge  - Chain_Lightning
UPDATE creature_template SET spell1 = 80768, spell2 = 80874 WHERE entry = 43128; -- Spirit of Anvilrage    - Stormbolt
UPDATE creature_template SET spell1 = 80767, spell2 = 80875 WHERE entry = 43127; -- Spirit of Ironstar     - Execution Sentence
UPDATE creature_template SET spell1 = 80764, spell2 = 80876 WHERE entry = 43125; -- Spirit of Moltenfist   - Thunderclap
UPDATE creature_template SET spell1 = 80763, spell2 = 80877 WHERE entry = 43122; -- Spirit of Corehammer   - Burden of the Crown
UPDATE creature_template SET spell1 = 80762, spell2 = 80878 WHERE entry = 43119; -- Spirit of Angerforge   - Stoneblood

DELETE FROM creature WHERE id IN (43126, 49740);
DELETE FROM creature WHERE guid IN (6019105, 6019106, 6019107, 6019108, 6019109, 6019110, 6019111, 6019057, 6019120, 6019121);
INSERT INTO creature (guid, id, map, spawnMask, phaseMask, modelid, equipment_id, position_x, position_y, position_z, orientation, spawntimesecs, spawndist, currentwaypoint, curhealth, curmana, MovementType, npcflag, unit_flags, dynamicflags, AreaID) VALUES
(6019105, 43128, 669, 15, 1, 0, 1, 119.507751, -171.745544, 76.669411, 4.871498, 86400, 0, 0, 1260, 0, 0, 0, 0, 0, 0), -- Spirit of Anvilrage
(6019106, 43122, 669, 15, 1, 0, 1, 139.600464, -171.564606, 76.647377, 4.403466, 86400, 0, 0, 1260, 0, 0, 0, 0, 0, 0), -- Spirit of Corehammer
(6019107, 43125, 669, 15, 1, 0, 1, 159.767792, -181.880478, 76.646065, 3.977820, 86400, 0, 0, 1260, 0, 0, 0, 0, 0, 0), -- Spirit of Moltenfist
(6019108, 43129, 669, 15, 1, 0, 1, 172.523087, -194.785049, 76.646072, 3.687220, 86400, 0, 0, 1260, 0, 0, 0, 0, 0, 0), -- Spirit of Shadowforge

(6019109, 43126, 669, 15, 1, 0, 1, 172.709442, -254.730988, 76.646065, 2.571965, 86400, 0, 0, 1260, 0, 0, 0, 0, 0, 0), -- Spirit of Thaurissan
(6019110, 43130, 669, 15, 1, 0, 1, 161.188477, -267.737579, 76.646111, 2.289220, 86400, 0, 0, 1260, 0, 0, 0, 0, 0, 0), -- Spirit of Burningeye
(6019111, 43127, 669, 15, 1, 0, 1, 142.008682, -277.398499, 76.646095, 1.801689, 86400, 0, 0, 1260, 0, 0, 0, 0, 0, 0), -- Spirit of Ironstar
(6019057, 43119, 669, 15, 1, 0, 1, 119.292381, -277.460846, 76.646072, 1.257571, 86400, 0, 0, 1260, 0, 0, 0, 0, 0, 0), -- Spirit of Angerforge
(6019120, 42949, 669, 15, 1, 0, 1, 179.183578, -250.788712, 76.646080, 2.569224, 86400, 0, 0, 1260, 0, 0, 0, 0, 0, 0),
(6019121, 42949, 669, 15, 1, 0, 1, 179.593719, -198.697739, 76.646095, 3.711978, 86400, 0, 0, 1260, 0, 0, 0, 0, 0, 0);


DELETE FROM conditions WHERE sourceEntry IN (80871, 80872, 80873, 80874, 80875, 80876, 80877, 80878);
INSERT INTO conditions (SourceTypeOrReferenceId, SourceGroup, SourceEntry, SourceId, ElseGroup, ConditionTypeOrReference, ConditionTarget, ConditionValue1, ConditionValue2, ConditionValue3, NegativeCondition, ErrorType, ErrorTextId, ScriptName, Comment) VALUES
(13, 1, 80874, 0, 0, 31, 0, 3, 43122, 0, 0, 0, 0, '', 'Bestowal of Anvilrage - target Spirit of Corehammer'),
(13, 1, 80874, 0, 1, 31, 0, 3, 43125, 0, 0, 0, 0, '', 'Bestowal of Anvilrage - target Spirit of Moltenfist'),
(13, 1, 80874, 0, 2, 31, 0, 3, 43129, 0, 0, 0, 0, '', 'Bestowal of Anvilrage - target Spirit of Shadowforge'),

(13, 1, 80877, 0, 0, 31, 0, 3, 43128, 0, 0, 0, 0, '', 'Bestowal of Corehammer - target Spirit of Anvilrage'),
(13, 1, 80877, 0, 1, 31, 0, 3, 43125, 0, 0, 0, 0, '', 'Bestowal of Corehammer - target Spirit of Moltenfist'),
(13, 1, 80877, 0, 2, 31, 0, 3, 43129, 0, 0, 0, 0, '', 'Bestowal of Corehammer - target Spirit of Shadowforge'),

(13, 1, 80876, 0, 0, 31, 0, 3, 43128, 0, 0, 0, 0, '', 'Bestowal of Moltenfist - target Spirit of Anvilrage'),
(13, 1, 80876, 0, 1, 31, 0, 3, 43122, 0, 0, 0, 0, '', 'Bestowal of Moltenfist - target Spirit of Corehammer'),
(13, 1, 80876, 0, 2, 31, 0, 3, 43129, 0, 0, 0, 0, '', 'Bestowal of Moltenfist - target Spirit of Shadowforge'),

(13, 1, 80873, 0, 0, 31, 0, 3, 43128, 0, 0, 0, 0, '', 'Bestowal of Shadowforge - target Spirit of Anvilrage'),
(13, 1, 80873, 0, 1, 31, 0, 3, 43122, 0, 0, 0, 0, '', 'Bestowal of Shadowforge - target Spirit of Corehammer'),
(13, 1, 80873, 0, 2, 31, 0, 3, 43125, 0, 0, 0, 0, '', 'Bestowal of Shadowforge - target Spirit of Moltenfist'),


(13, 1, 80871, 0, 0, 31, 0, 3, 43130, 0, 0, 0, 0, '', 'Bestowal of Thaurissan - target Spirit of Burningeye'),
(13, 1, 80871, 0, 1, 31, 0, 3, 43127, 0, 0, 0, 0, '', 'Bestowal of Thaurissan - target Spirit of Ironstar'),
(13, 1, 80871, 0, 2, 31, 0, 3, 43119, 0, 0, 0, 0, '', 'Bestowal of Thaurissan - target Spirit of Angerforge'),

(13, 1, 80872, 0, 0, 31, 0, 3, 43126, 0, 0, 0, 0, '', 'Bestowal of Burningeye - target Spirit of Thaurissan'),
(13, 1, 80872, 0, 1, 31, 0, 3, 43127, 0, 0, 0, 0, '', 'Bestowal of Burningeye - target Spirit of Ironstar'),
(13, 1, 80872, 0, 2, 31, 0, 3, 43119, 0, 0, 0, 0, '', 'Bestowal of Burningeye - target Spirit of Angerforge'),

(13, 1, 80875, 0, 0, 31, 0, 3, 43126, 0, 0, 0, 0, '', 'Bestowal of Ironstar - target Spirit of Thaurissan'),
(13, 1, 80875, 0, 1, 31, 0, 3, 43130, 0, 0, 0, 0, '', 'Bestowal of Ironstar - target Spirit of Burningeye'),
(13, 1, 80875, 0, 2, 31, 0, 3, 43119, 0, 0, 0, 0, '', 'Bestowal of Ironstar - target Spirit of Angerforge'),

(13, 1, 80878, 0, 0, 31, 0, 3, 43126, 0, 0, 0, 0, '', 'Bestowal of Angerforge - target Spirit of Thaurissan'),
(13, 1, 80878, 0, 1, 31, 0, 3, 43130, 0, 0, 0, 0, '', 'Bestowal of Angerforge - target Spirit of Burningeye'),
(13, 1, 80878, 0, 2, 31, 0, 3, 43127, 0, 0, 0, 0, '', 'Bestowal of Angerforge - target Spirit of Ironstar');

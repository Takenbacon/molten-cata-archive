-- Is That Your Goblin?
UPDATE `creature_template` SET `npcflag`='1' WHERE (`entry`='30154');

-- Taking On All Challengers
UPDATE `creature_template` SET `npcflag`='1' WHERE (`entry`='30012');

-- You'll Need A Bear
DELETE FROM `spell_area` WHERE (`spell`='55857') AND (`area`='4437') AND (`quest_start`='0') AND (`aura_spell`='0') AND (`racemask`='0') AND (`gender`='2');

-- Finding the Survivors (Warmaul Prison Key)
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-75' WHERE (`item`='25604');

-- Test at Sea
DELETE FROM `spell_script_names` WHERE `spell_id` = '43115';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('43115', 'spell_q11170_plague_vial');

DELETE bytes.* FROM creature_bytes bytes INNER JOIN creature c ON bytes.guid = c.guid WHERE c.id = 24120;
DELETE FROM creature_ai_scripts WHERE creature_id = 24120;
UPDATE creature_template SET AIName = '' WHERE entry = 24120;

-- (9847) Step One: The Priestess (no longer auto-completed)
UPDATE quest_template SET flags = flags &~ 65536 WHERE id = 27705;

-- (10615) Agents of Destruction (Overseer Gorthak spawned)
DELETE FROM `creature` WHERE `id` = 17304;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('220000', '17304', '1', '1', '1', '16973', '0', '2438.2', '-3544.47', '98.3949', '1.44862', '300', '0', '0', '702', '0', '0', '0');

-- (10926) Gargantapid
UPDATE `creature_template` SET `minlevel`='46', `maxlevel`='46', `faction_A`='413', `faction_H`='413', `mindmg`='60', `maxdmg`='91', `type_flags`='1' WHERE (`entry`='40581');

-- (11117) The Power of the Elements
UPDATE `creature_template` SET `AIName`='NullCreatureAI' WHERE (`entry`='25987');

-- (11122) Strengthen the Ancients
UPDATE `creature_template` SET `npcflag`='0', `ScriptName`='' WHERE (`entry`='26421');

DELETE FROM `creature_text` WHERE `entry` = '26421';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('26421', '0', '0', 'Breaking off a piece of its bark, the %s hands it to you before departing.', '16', '0', '100', '0', '0', '0', 'Woodlands Walker'),
('26421', '1', '0', 'The %s is angered by your request and attacks!', '16', '0', '100', '0', '0', '0', 'Woodlands Walker');

-- (10045) Until Death Do Us Part
DELETE FROM `gameobject_involvedrelation` WHERE `quest` = '264';
INSERT INTO `gameobject_involvedrelation` (`id`, `quest`) VALUES ('24776', '264');

-- (10681) And Now, the Moment of Truth

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='19606');

DELETE FROM creature_ai_scripts WHERE `creature_id` = '19606';

DELETE FROM `smart_scripts` WHERE (`entryorguid`='19606') AND (`source_type`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('19606', '0', '0', '0', '1', '0', '100', '0', '120000', '120000', '120000', '120000', '1', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Grek - OOC - Say Grek1'),
('19606', '0', '1', '0', '1', '0', '100', '0', '420000', '420000', '420000', '420000', '1', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Grek - OOC - Say Grek2'),
('19606', '0', '2', '3', '62', '0', '100', '0', '7999', '0', '0', '0', '1', '2', '3000', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Grek - On gossip select - Say Quest1'),
('19606', '0', '3', '0', '61', '0', '100', '0', '0', '0', '0', '0', '72', '0', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Grek - Link - Close gossip'),
('19606', '0', '4', '5', '52', '0', '100', '0', '2', '19606', '0', '0', '1', '3', '10000', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Grek - On text_over - Say Quest2'),
('19606', '0', '5', '0', '61', '0', '100', '0', '0', '0', '0', '0', '33', '19606', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Grek - Link - Give quest credit');

DELETE FROM `creature_text` WHERE `entry` = '19606';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('19606', '0', '0', 'Someone come read this wanted poster to Grek. Grek can\'t read.', '12', '0', '100', '18', '0', '6941', 'Grek1'),
('19606', '1', '0', 'Grek get a drink.', '12', '0', '100', '7', '0', '0', 'Grek2'),
('19606', '2', '0', 'Grek try!', '12', '0', '100', '5', '0', '0', 'Grek - Quest1'),
('19606', '3', '0', 'This oil no good for Grek! What Grek look like to you, some weakling in robes?', '12', '0', '100', '6', '0', '0', 'Grek - Quest2');

-- (10819) Hand-me-downs
UPDATE `npc_spellclick_spells` SET `cast_flags`='11' WHERE (`npc_entry`='36756') AND (`spell_id`='69261');

-- (10611) Reclaiming Felfire Hill
UPDATE `quest_template` SET `RequiredNpcOrGo1`='-181690', `RequiredNpcOrGoCount1`='8' WHERE (`Id`='26446');

-- (10244) The Might of the Horde
UPDATE `creature_template` SET `ScriptName`='npc_warsong_battle_standard_q12053' WHERE (`entry`='26678');

-- (10846) Whitebark's Memory
DELETE FROM creature_ai_scripts WHERE `creature_id` = '19456';
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='19456');
DELETE FROM `creature_text` WHERE `entry` = '19456';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('19456', '0', '0', 'Haven\'t you done enough harm? Must you also disturb my slumber?', '12', '0', '100', '0', '2000', '0', 'Whitebark\'s Spirit - 19456'),
('19456', '1', '0', 'What good does this violence serve? What is done is done. I have failed my people.', '12', '0', '100', '0', '1000', '0', 'Whitebark\'s Spirit - 19456');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '19456';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(19456, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 42, 0, 25, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Whitebark\'s Spirit - On summon - Set invincibility HP at 25%'),
(19456, 0, 1, 0, 4, 0, 100, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Whitebark\'s Spirit - On aggro (not repeatable) - Say 0'),
(19456, 0, 2, 3, 2, 0, 100, 0, 24, 26, 120000, 120000, 102, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Whitebark\'s Spirit - 24-26% HP - Disable HP reg /video/'),
(19456, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 101, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Whitebark\'s Spirit - Linked - Set home position'),
(19456, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 2, 35, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Whitebark\'s Spirit - Linked - Change faction to friendly'),
(19456, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Whitebark\'s Spirit - Linked - Say 1'),
(19456, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 24, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Whitebark\'s Spirit - Linked - evade'),
(19456, 0, 7, 0, 0, 0, 100, 0, 2500, 5500, 12000, 14500, 11, 31287, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Whitebark\'s Spirit - IC - Casts Entangling Roots'),
(19456, 0, 8, 0, 0, 0, 100, 0, 7500, 7500, 9500, 16000, 11, 11442, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Whitebark\'s Spirit - IC - Casts Withered Touch'),
(19456, 0, 9, 0, 1, 0, 100, 0, 60000, 60000, 60000, 60000, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Whitebark\'s Spirit - After 60sec OOC - Despawn');

-- (10847, 10848) Unstable Mana Crystals will no longer require prequest which has been deprecated and unavailable.
UPDATE `quest_template` SET `NextQuestId`='0' WHERE (`Id`='9357');

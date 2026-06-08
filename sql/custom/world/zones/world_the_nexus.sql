-- Enable Nexus Instance (commented out)
-- DELETE FROM `disables` WHERE (`sourceType`='2') AND (`entry`='576');

-- Grand Magus Telestra texts
DELETE FROM `creature_text` WHERE `entry` = '26731';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('26731', '0', '0', 'You know what they say about curiosity.', '14', '0', '100', '0', '0', '13319', 'grand magus telestra SAY_AGGRO'),
('26731', '1', '0', 'Death becomes you!', '14', '0', '100', '0', '0', '13324', 'grand magus telestra SAY_KILL'),
('26731', '2', '0', 'Damn the... luck.', '14', '0', '100', '0', '0', '13320', 'grand magus telestra SAY_DEATH'),
('26731', '3', '0', 'Now to finish the job!', '14', '0', '100', '0', '0', '13323', 'grand magus telestra SAY_MERGE'),
('26731', '4', '0', 'There\'s plenty of me to go around.', '14', '0', '100', '0', '0', '13321', 'grand magus telestra SAY_SPLIT_1'),
('26731', '4', '1', 'I\'ll give you more than you can handle.', '14', '0', '100', '0', '0', '13322', 'grand magus telestra SAY_SPLIT_2');

-- Anomalus texts
DELETE FROM `creature_text` WHERE `entry` = '26763';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('26763', '0', '0', 'Chaos beckons.', '14', '0', '100', '0', '0', '13186', 'anomalus SAY_AGGRO'),
('26763', '1', '0', 'Of course.', '14', '0', '100', '0', '0', '13187', 'anomalus SAY_DEATH'),
('26763', '2', '0', 'Reality... unwoven.', '14', '0', '100', '0', '0', '13188', 'anomalus SAY_RIFT'),
('26763', '3', '0', 'Indestructible.', '14', '0', '100', '0', '0', '13189', 'anomalus SAY_SHIELD'),
('26763', '4', '0', '%s opens a Chaotic Rift!', '41', '0', '100', '0', '0', '0', 'Anomalus'),
('26763', '5', '0', '%s shields himself and diverts his power to the rifts!', '41', '0', '100', '0', '0', '0', 'Anomalus');

-- Ormorok the Tree-Shaper texts
DELETE FROM `creature_text` WHERE `entry` = '26794';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES ('26794', '1', '0', 'Noo!', '14', '0', '0', '0', '0', '13328', 'ormorok SAY_AGGRO'),
('26794', '2', '0', 'Aaggh!', '14', '0', '0', '0', '0', '13330', 'ormorok SAY_DEATH'),
('26794', '3', '0', 'Back!', '14', '0', '0', '0', '0', '13331', 'ormorok SAY_REFLECT'),
('26794', '4', '0', 'Bleed!', '14', '0', '0', '0', '0', '13332', 'ormorok SAY_CRYSTAL_SPIKES'),
('26794', '5', '0', 'Aaggh! Kill!', '14', '0', '0', '0', '0', '13329', 'ormorok SAY_KILL');

-- Keristrasza
DELETE FROM `creature_text` WHERE `entry` = '26723';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('26723', '0', '0', 'Preserve? Why? There\'s no truth in it. No no no... only in the taking! I see that now!', '14', '0', '100', '0', '0', '13450', 'keristrasza SAY_AGGRO'),
('26723', '1', '0', 'Now we\'ve come to the truth!', '14', '0', '100', '0', '0', '13453', 'keristrasza SAY_SLAY'),
('26723', '2', '0', 'Finish it! FINISH IT! Kill me, or I swear by the Dragonqueen you\'ll never see daylight again!', '14', '0', '100', '0', '0', '13452', 'keristrasza SAY_ENRAGE'),
('26723', '3', '0', 'Dragonqueen... Life-Binder... preserve... me.', '14', '0', '100', '0', '0', '13454', 'keristrasza SAY_DEATH'),
('26723', '4', '0', 'Stay. Enjoy your final moments.', '14', '0', '100', '0', '0', '13451', 'keristrasza SAY_CRYSTAL_NOVA');

-- Remove trigger flag from Chaotic Rift
UPDATE `creature_template` SET `unit_flags`='0', `flags_extra`='0' WHERE `entry` IN('30522', '26918');

-- Remove spawned Chaotic Rift (They are spawned in encounter)
DELETE FROM `creature` WHERE `id` = '26918';

-- Chaos Theory achievement
DELETE FROM `disables` WHERE (`sourceType`='4') AND (`entry`='7316');

-- Split Personality
DELETE FROM `disables` WHERE (`sourceType`='4') AND (`entry`='7577');

-- Ormorok the Tree-Shaper Crystal Spikes
DELETE FROM `spell_scripts` WHERE `id` IN (47958,57082);
INSERT INTO `spell_scripts`(`id`,`command`,`datalong`,`datalong2`) VALUES
-- Non heroic
(47958,15,47954,1),
(47958,15,47955,1),
(47958,15,47956,1),
(47958,15,47957,1),
-- Heroic
(57082,15,57077,1),
(57082,15,57078,1),
(57082,15,57080,1),
(57082,15,57081,1);

DELETE FROM `spelldifficulty_dbc` WHERE `id` IN (47958,48016,48017) OR `spellid0` IN (47958,48016,48017);
INSERT INTO `spelldifficulty_dbc`(`id`,`spellid0`,`spellid1`) VALUES
(47958,47958,57082), -- Crystal Spikes
(48016,48016,57066), -- Trample
(48017,48017,57086); -- Frenzy

-- Assign aura script for spawning Crystal Spike rows
DELETE FROM `spell_script_names` WHERE `spell_id`=47941;
INSERT INTO `spell_script_names`(`spell_id`,`ScriptName`) VALUES
(47941,'spell_crystal_spike');

-- Apply aura to triggers
DELETE FROM `creature_template_aura` WHERE `entry` IN (27101,27079);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
('27101', '47941'), -- Aura to summon the next trigger after 250ms
('27079', '47941'); -- Aura to summon the next trigger after 250ms and visual effect

-- Assign core scripts and SmartAI to trigger
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_crystal_spike_trigger' WHERE `entry` IN (27101,27079);
UPDATE `creature_template` SET `AIName`='SmartAI',`ScriptName`='' WHERE `entry`=27099;

-- SAI for Crystal Spike (Damage dealer)
DELETE FROM `smart_scripts` WHERE `entryorguid`=27099 AND `source_type`=0;
INSERT INTO `smart_scripts`(`entryorguid`,`event_type`,`action_type`,`action_param1`,`action_param2`,`target_type`,`comment`) VALUES
(27099,54,80,2709900,2,1,'Crystal Spike - Is summoned - Call timed action list');

-- Timed action list
DELETE FROM `smart_scripts` WHERE `entryorguid`=2709900 AND `source_type`=9;
INSERT INTO `smart_scripts`(`entryorguid`,`source_type`,`id`,`event_param1`,`event_param2`,`action_type`,`action_param1`,`action_param2`,`target_type`,`comment`) VALUES
(2709900,9,1,2100,2100,11,47944,2,1,'Crystal Spike - Timed action list - Cast damage spell'),
(2709900,9,2,0,0,41,0,0,1,'Crystal Spike - Timed action list - Despawn');

-- Achievement Intese Cold
DELETE FROM `disables` WHERE (`sourceType`='4') AND (`entry`='7315');

-- Corrected text and faction of Commander Kolurg and Commander Stoutbeard
UPDATE `creature_text` SET `text`='Now we\'re gettin\' somewhere!' WHERE (`entry`='26796') AND (`groupid`='1') AND (`id`='0');

UPDATE `creature_template` SET `faction`='1801' WHERE (`entry`='26798');
UPDATE `creature_template` SET `faction`='1801' WHERE (`entry`='30397');
UPDATE `creature_template` SET `faction`='1802' WHERE (`entry`='26796');
UPDATE `creature_template` SET `faction`='1802' WHERE (`entry`='30398');

-- Crystal Spike
UPDATE `creature_template` SET `faction`='16', `flags_extra`='128' WHERE (`entry`='27079');
UPDATE `creature_template` SET `faction`='16', `flags_extra`='0' WHERE (`entry`='27099');
UPDATE `creature_template` SET `faction`='16', `flags_extra`='128' WHERE (`entry`='27101');

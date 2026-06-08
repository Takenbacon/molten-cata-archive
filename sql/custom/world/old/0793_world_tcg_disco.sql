UPDATE `creature_template` SET `unit_flags`='0', `AIName`='SmartAI', `flags_extra`='0' WHERE (`entry`='27989');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '27989' AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('27989', '11', '11', '50487', '1', 'Raufen - D.I.S.C.O');
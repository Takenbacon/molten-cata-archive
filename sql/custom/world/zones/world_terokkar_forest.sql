-/*---------------------------------------------------------------------------------------------------------------*/ 
-
-/*---------------------------------------------------------------------------------------------------------------*/
--- Terokk
UPDATE `creature_template` SET `unit_flags` = 256, `AIName` = '', `ScriptName` = "npc_terokk" WHERE `entry` = 21838;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 21838 AND `source_type` = 0;

DELETE FROM `creature_text` WHERE `entry` = 21838;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(21838, 0, 0, "Who calls me to this world?  The stars are not yet aligned... my powers fail me!  You will pay for this!", 12, 0, 100, 0, 0, 0, 21639, 0, ""),
(21838, 1, 0, "Terokk becomes enraged as his shield shatters.", 16, 0, 100, 0, 0, 0, 38630, 0, ""),
(21838, 2, 0, "Show me how tough you are, $n!", 14, 0, 100, 0, 0, 0, 0, 0, ""),
(21838, 3, 0, "Kwa! You cannot kill me, I am immortal!", 14, 0, 100, 0, 0, 0, 24020, 0, "");

UPDATE `creature_template` SET `flags_extra` = 0, `modelid1` = 11686, `modelid2` = 0, `unit_flags` = 33554950 WHERE `entry` = 23277;

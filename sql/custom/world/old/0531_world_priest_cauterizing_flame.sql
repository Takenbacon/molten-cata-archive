UPDATE `creature_template` SET `ScriptName`='npc_pri_cauterizing_flame' WHERE (`entry`='53475');

DELETE FROM `spell_proc_event` WHERE (`entry`='99135');
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`) VALUES ('99135', '6');

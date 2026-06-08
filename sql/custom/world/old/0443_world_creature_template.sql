-- [SQL] [Kysio's report] Npcs - Orgrimmar Grunt will no longer act as a mailbox
UPDATE `creature_template` SET `npcflag` = '0', `ScriptName` = 'guard_generic' WHERE `entry` = '51346';
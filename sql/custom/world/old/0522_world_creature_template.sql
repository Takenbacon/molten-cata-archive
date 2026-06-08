UPDATE creature_template SET ScriptName = 'npc_plague_walker', AIName = '' WHERE entry = 30283;
DELETE FROM smart_scripts WHERE entryorguid = 30283;
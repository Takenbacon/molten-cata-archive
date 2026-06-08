-- (11602 - Correction) Template fixed for Kona Thunderwalk
UPDATE `creature_template` SET `minlevel`='31', `maxlevel`='31', `faction_A`='83', `faction_H`='83', `mindmg`='40', `maxdmg`='59', `spell1`='19030', `spell2`='19030', `spell3`='12161', `spell4`='80957', `ScriptName`='generic_creature' WHERE (`entry`='38384');

-- (10932 - Correction) Template fixed for Warlord Halthar
UPDATE `creature_template` SET `minlevel`='85', `maxlevel`='85', `exp`='3', `faction_A`='2308', `faction_H`='2308', `mindmg`='500', `maxdmg`='750', `dmg_multiplier`='35', `spell1`='59992', `spell2`='81442', `spell3`='15578', `spell4`='49807', `ScriptName`='generic_creature' WHERE (`entry`='46493');

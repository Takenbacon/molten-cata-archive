-- [SQL] [Gackt's report] Npcs - D'lom the Collector <Therazane Quartermaster> will no longer disappear
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `id` = 45408;
UPDATE `creature_template` SET `speed_walk` = 1.55556, `baseattacktime` = 2000, `unit_flags` = 768, `WDBVerified` = 15595 WHERE `entry` = 45408;
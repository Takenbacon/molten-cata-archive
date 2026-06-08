-- [SQL] [Slava's report] Exploits - Sky-Reaver Klum will now be immune to mind control to avoid overspawn
UPDATE `creature_template` SET `mechanic_immune_mask` = 1 WHERE `entry` = 31085;
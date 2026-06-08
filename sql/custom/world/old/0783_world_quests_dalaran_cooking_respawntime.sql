-- [SQL] [12493] Quests - Sewer Stew, Mustard Dogs!, Infused Mushroom Meatloaf, Cheese for Glowergold, Convention at the Legerdemain related respawn timers tweaked
UPDATE `gameobject_template` SET `flags` = 4 WHERE `entry` IN (192828, 192827, 192818, 192825, 192824, 192823);
UPDATE `gameobject` SET `spawntimesecs` = 120 WHERE `id` IN (192828, 192827, 192818, 192825, 192824, 192823);
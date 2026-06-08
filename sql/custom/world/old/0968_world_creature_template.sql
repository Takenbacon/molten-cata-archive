DELETE FROM npc_vendor WHERE entry IN (49588, 49586, 49587, 49590);
UPDATE creature_template SET npcflag = 128, ScriptName = 'npc_guild_page' WHERE entry IN (49588, 49586, 49587, 49590);

DELETE FROM creature_template_aura WHERE entry IN (49588, 49586, 49587, 49590);
INSERT INTO creature_template_aura (entry, aura) VALUES
(49586, 95479), -- ALLIANCE
(49588, 95480); -- HORDE

DELETE FROM npc_vendor WHERE entry IN (49588, 49586, 49587, 49590);
INSERT INTO npc_vendor(entry, slot, item, maxcount, incrtime, ExtendedCost, type) VALUES
(49588, 0, 61931, 0, 0, 0, 1), -- HORDE Polished Helm of Valor
(49588, 0, 61935, 0, 0, 0, 1), -- HORDE Tarnished Raging Berserker's Helm
(49588, 0, 61936, 0, 0, 0, 1), -- HORDE Mystical Coif of Elements
(49588, 0, 61937, 0, 0, 0, 1), -- HORDE Stained Shadowcraft Cap
(49588, 0, 61942, 0, 0, 0, 1), -- HORDE Preened Tribal War Feathers
(49588, 0, 61958, 0, 0, 0, 1), -- HORDE Tattered Dreadmist Mask
(49588, 0, 62038, 0, 0, 0, 1), -- HORDE Worn Stoneskin Gargoyle Cape
(49588, 0, 62039, 0, 0, 0, 1), -- HORDE Inherited Cape of the Black Baron
(49588, 0, 62040, 0, 0, 0, 1), -- HORDE Ancient Bloodmoon Cloak
(49588, 0, 62286, 0, 0, 0, 1), -- HORDE Guild Vault Voucher (7th Slot)
(49588, 0, 62799, 0, 0, 0, 1), -- HORDE Recipe: Broiled Dragon Feast
(49588, 0, 62800, 0, 0, 0, 1), -- HORDE Recipe: Seafood Magnifique Feast
(49588, 0, 63125, 0, 0, 0, 1), -- HORDE Reins of the Dark Phoenix
(49588, 0, 63138, 0, 0, 0, 1), -- HORDE Dark Phoenix Hatchling
(49588, 0, 63207, 0, 0, 0, 1), -- HORDE Wrap of Unity
(49588, 0, 63353, 0, 0, 0, 1), -- HORDE Shroud of Cooperation
(49588, 0, 63398, 0, 0, 0, 1), -- HORDE Armadillo Pup
(49588, 0, 64400, 0, 0, 0, 1), -- HORDE Banner of Cooperation
(49588, 0, 64401, 0, 0, 0, 1), -- HORDE Standard of Unity
(49588, 0, 64402, 0, 0, 0, 1), -- HORDE Battle Standard of Coordination
(49588, 0, 65362, 0, 0, 0, 1), -- HORDE Guild Page
(49588, 0, 65364, 0, 0, 0, 1), -- HORDE Guild Herald
(49588, 0, 65435, 0, 0, 0, 1), -- HORDE Recipe: Cauldron of Battle
(49588, 0, 65498, 0, 0, 0, 1), -- HORDE Recipe: Big Cauldron of Battle
(49588, 0, 67107, 0, 0, 0, 1), -- HORDE Reins of the Kor'kron Annihilator
(49588, 0, 69209, 0, 0, 0, 1), -- HORDE Illustrious Guild Tabard
(49588, 0, 69210, 0, 0, 0, 1), -- HORDE Renowned Guild Tabard

(49590, 0, 61931, 0, 0, 0, 1), -- HORDE HERALD Polished Helm of Valor
(49590, 0, 61935, 0, 0, 0, 1), -- HORDE HERALD Tarnished Raging Berserker's Helm
(49590, 0, 61936, 0, 0, 0, 1), -- HORDE HERALD Mystical Coif of Elements
(49590, 0, 61937, 0, 0, 0, 1), -- HORDE HERALD Stained Shadowcraft Cap
(49590, 0, 61942, 0, 0, 0, 1), -- HORDE HERALD Preened Tribal War Feathers
(49590, 0, 61958, 0, 0, 0, 1), -- HORDE HERALD Tattered Dreadmist Mask
(49590, 0, 62038, 0, 0, 0, 1), -- HORDE HERALD Worn Stoneskin Gargoyle Cape
(49590, 0, 62039, 0, 0, 0, 1), -- HORDE HERALD Inherited Cape of the Black Baron
(49590, 0, 62040, 0, 0, 0, 1), -- HORDE HERALD Ancient Bloodmoon Cloak
(49590, 0, 62286, 0, 0, 0, 1), -- HORDE HERALD Guild Vault Voucher (7th Slot)
(49590, 0, 62799, 0, 0, 0, 1), -- HORDE HERALD Recipe: Broiled Dragon Feast
(49590, 0, 62800, 0, 0, 0, 1), -- HORDE HERALD Recipe: Seafood Magnifique Feast
(49590, 0, 63125, 0, 0, 0, 1), -- HORDE HERALD Reins of the Dark Phoenix
(49590, 0, 63138, 0, 0, 0, 1), -- HORDE HERALD Dark Phoenix Hatchling
(49590, 0, 63207, 0, 0, 0, 1), -- HORDE HERALD Wrap of Unity
(49590, 0, 63353, 0, 0, 0, 1), -- HORDE HERALD Shroud of Cooperation
(49590, 0, 63398, 0, 0, 0, 1), -- HORDE HERALD Armadillo Pup
(49590, 0, 64400, 0, 0, 0, 1), -- HORDE HERALD Banner of Cooperation
(49590, 0, 64401, 0, 0, 0, 1), -- HORDE HERALD Standard of Unity
(49590, 0, 64402, 0, 0, 0, 1), -- HORDE HERALD Battle Standard of Coordination
(49590, 0, 65362, 0, 0, 0, 1), -- HORDE HERALD Guild Page
(49590, 0, 65364, 0, 0, 0, 1), -- HORDE HERALD Guild Herald
(49590, 0, 65435, 0, 0, 0, 1), -- HORDE HERALD Recipe: Cauldron of Battle
(49590, 0, 65498, 0, 0, 0, 1), -- HORDE HERALD Recipe: Big Cauldron of Battle
(49590, 0, 67107, 0, 0, 0, 1), -- HORDE HERALD Reins of the Kor'kron Annihilator
(49590, 0, 69209, 0, 0, 0, 1), -- HORDE HERALD Illustrious Guild Tabard
(49590, 0, 69210, 0, 0, 0, 1), -- HORDE HERALD Renowned Guild Tabard

(49586, 0, 61931, 0, 0, 0, 1), -- ALLIANCE Polished Helm of Valor
(49586, 0, 61935, 0, 0, 0, 1), -- ALLIANCE Tarnished Raging Berserker's Helm
(49586, 0, 61936, 0, 0, 0, 1), -- ALLIANCE Mystical Coif of Elements
(49586, 0, 61937, 0, 0, 0, 1), -- ALLIANCE Stained Shadowcraft Cap
(49586, 0, 61942, 0, 0, 0, 1), -- ALLIANCE Preened Tribal War Feathers
(49586, 0, 61958, 0, 0, 0, 1), -- ALLIANCE Tattered Dreadmist Mask
(49586, 0, 62038, 0, 0, 0, 1), -- ALLIANCE Worn Stoneskin Gargoyle Cape
(49586, 0, 62039, 0, 0, 0, 1), -- ALLIANCE Inherited Cape of the Black Baron
(49586, 0, 62040, 0, 0, 0, 1), -- ALLIANCE Ancient Bloodmoon Cloak
(49586, 0, 62286, 0, 0, 0, 1), -- ALLIANCE Guild Vault Voucher (7th Slot)
(49586, 0, 62298, 0, 0, 0, 1), -- ALLIANCE Reins of the Golden King
(49586, 0, 62799, 0, 0, 0, 1), -- ALLIANCE Recipe: Broiled Dragon Feast
(49586, 0, 62800, 0, 0, 0, 1), -- ALLIANCE Recipe: Seafood Magnifique Feast
(49586, 0, 63125, 0, 0, 0, 1), -- ALLIANCE Reins of the Dark Phoenix
(49586, 0, 63138, 0, 0, 0, 1), -- ALLIANCE Dark Phoenix Hatchling
(49586, 0, 63207, 0, 0, 0, 1), -- ALLIANCE Wrap of Unity
(49586, 0, 63353, 0, 0, 0, 1), -- ALLIANCE Shroud of Cooperation
(49586, 0, 63398, 0, 0, 0, 1), -- ALLIANCE Armadillo Pup
(49586, 0, 64400, 0, 0, 0, 1), -- ALLIANCE Banner of Cooperation
(49586, 0, 64401, 0, 0, 0, 1), -- ALLIANCE Standard of Unity
(49586, 0, 64402, 0, 0, 0, 1), -- ALLIANCE Battle Standard of Coordination
(49586, 0, 65362, 0, 0, 0, 1), -- ALLIANCE Guild Page
(49586, 0, 65364, 0, 0, 0, 1), -- ALLIANCE Guild Herald
(49586, 0, 65435, 0, 0, 0, 1), -- ALLIANCE Recipe: Cauldron of Battle
(49586, 0, 65498, 0, 0, 0, 1), -- ALLIANCE Recipe: Big Cauldron of Battle
(49586, 0, 69209, 0, 0, 0, 1), -- ALLIANCE Illustrious Guild Tabard
(49586, 0, 69210, 0, 0, 0, 1), -- ALLIANCE Renowned Guild Tabard

(49587, 0, 61931, 0, 0, 0, 1), -- ALLIANCE HERALD Polished Helm of Valor
(49587, 0, 61935, 0, 0, 0, 1), -- ALLIANCE HERALD Tarnished Raging Berserker's Helm
(49587, 0, 61936, 0, 0, 0, 1), -- ALLIANCE HERALD Mystical Coif of Elements
(49587, 0, 61937, 0, 0, 0, 1), -- ALLIANCE HERALD Stained Shadowcraft Cap
(49587, 0, 61942, 0, 0, 0, 1), -- ALLIANCE HERALD Preened Tribal War Feathers
(49587, 0, 61958, 0, 0, 0, 1), -- ALLIANCE HERALD Tattered Dreadmist Mask
(49587, 0, 62038, 0, 0, 0, 1), -- ALLIANCE HERALD Worn Stoneskin Gargoyle Cape
(49587, 0, 62039, 0, 0, 0, 1), -- ALLIANCE HERALD Inherited Cape of the Black Baron
(49587, 0, 62040, 0, 0, 0, 1), -- ALLIANCE HERALD Ancient Bloodmoon Cloak
(49587, 0, 62286, 0, 0, 0, 1), -- ALLIANCE HERALD Guild Vault Voucher (7th Slot)
(49587, 0, 62298, 0, 0, 0, 1), -- ALLIANCE HERALD Reins of the Golden King
(49587, 0, 62799, 0, 0, 0, 1), -- ALLIANCE HERALD Recipe: Broiled Dragon Feast
(49587, 0, 62800, 0, 0, 0, 1), -- ALLIANCE HERALD Recipe: Seafood Magnifique Feast
(49587, 0, 63125, 0, 0, 0, 1), -- ALLIANCE HERALD Reins of the Dark Phoenix
(49587, 0, 63138, 0, 0, 0, 1), -- ALLIANCE HERALD Dark Phoenix Hatchling
(49587, 0, 63207, 0, 0, 0, 1), -- ALLIANCE HERALD Wrap of Unity
(49587, 0, 63353, 0, 0, 0, 1), -- ALLIANCE HERALD Shroud of Cooperation
(49587, 0, 63398, 0, 0, 0, 1), -- ALLIANCE HERALD Armadillo Pup
(49587, 0, 64400, 0, 0, 0, 1), -- ALLIANCE HERALD Banner of Cooperation
(49587, 0, 64401, 0, 0, 0, 1), -- ALLIANCE HERALD Standard of Unity
(49587, 0, 64402, 0, 0, 0, 1), -- ALLIANCE HERALD Battle Standard of Coordination
(49587, 0, 65362, 0, 0, 0, 1), -- ALLIANCE HERALD Guild Page
(49587, 0, 65364, 0, 0, 0, 1), -- ALLIANCE HERALD Guild Herald
(49587, 0, 65435, 0, 0, 0, 1), -- ALLIANCE HERALD Recipe: Cauldron of Battle
(49587, 0, 65498, 0, 0, 0, 1), -- ALLIANCE HERALD Recipe: Big Cauldron of Battle
(49587, 0, 69209, 0, 0, 0, 1), -- ALLIANCE HERALD Illustrious Guild Tabard
(49587, 0, 69210, 0, 0, 0, 1); -- ALLIANCE HERALD Renowned Guild Tabard
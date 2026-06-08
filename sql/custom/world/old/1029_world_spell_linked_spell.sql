DELETE FROM spell_linked_spell WHERE spell_trigger IN (1850, 2983, 8892, 13141, 23451, 46989, 47000, 51582, 55004, 64128, 68992, 77761, 77764, 87833);

INSERT INTO spell_linked_spell (spell_trigger, spell_effect, type, comment) VALUES
( 1850, 96223, 2, 'Dash - trigger Run Speed Marker'),
( 2983, 96223, 2, 'Sprint - trigger Run Speed Marker'),
( 8892, 96223, 2, 'Goblin Rocket Boots - trigger Run Speed Marker'),
( 13141, 96223, 2, 'Gnomish Rocket Boots - trigger Run Speed Marker'),
( 23451, 96223, 2, 'Speed - trigger Run Speed Marker'),
( 46989, 96223, 2, 'Improved Blink - trigger Run Speed Marker'),
( 47000, 96223, 2, 'Improved Blink - trigger Run Speed Marker'),
( 51582, 96223, 2, 'Rocket Boots Engaged - trigger Run Speed Marker'),
( 55004, 96223, 2, 'Nitro Boosts - trigger Run Speed Marker'),
( 64128, 96223, 2, 'Body and Soul - trigger Run Speed Marker'),
( 68992, 96223, 2, 'Darkflight - trigger Run Speed Marker'),
( 77761, 96223, 2, 'Stampeding Roar - trigger Run Speed Marker'),
( 77764, 96223, 2, 'Stampeding Roar - trigger Run Speed Marker'),
( 87833, 96223, 2, 'Invisibility Speed - trigger Run Speed Marker');

-- new gameobjects will now sparkle if player is on the right quest
UPDATE `gameobject_template` SET `flags` = `flags`|'4' WHERE `entry` IN
('208474', '208541', '208545', '208829', '208872', '208880',
'209033', '209035', '209036', '209037', '209347', '209348');
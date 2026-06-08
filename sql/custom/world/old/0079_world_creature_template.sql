-- Remove incorrect flags_extra
UPDATE creature_template set flags_extra = flags_extra &~ 0x40000000 where flags_extra & 0x40000000;
UPDATE creature_template set flags_extra = flags_extra &~ 0x00004000 where flags_extra & 0x00004000;

-- Set spawn-distance to 0 if movement-type of creature is idle.
UPDATE `creature` SET spawndist = '0' WHERE `spawndist` <> '0' AND `MovementType` = '0';

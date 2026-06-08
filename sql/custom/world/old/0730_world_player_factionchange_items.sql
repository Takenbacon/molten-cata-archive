-- [SQL] [Kysio's report] Factionchange - Wrynn's Battlegear will no longer be changed to Thrall's Battlegear
DELETE FROM `player_factionchange_items` WHERE `alliance_id` BETWEEN 48356 AND 48370;
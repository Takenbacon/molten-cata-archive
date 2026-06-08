UPDATE conditions SET sourceGroup = 2 WHERE sourceTypeOrReferenceID = 13 AND sourceEntry IN (84915, 92497, 92498, 92499); -- Liquid Ice
UPDATE creature_template SET InhabitType = 1 WHERE entry = 45420; -- Ascendant Council Stalker
UPDATE creature_template SET InhabitType = 4 WHERE entry IN (44687,46227,46228,46229); -- Proto-Drake - Halfus
UPDATE creature_template SET mechanic_immune_mask = 0x24CB3FFF WHERE entry IN (44645, 44650, 44652, 44797); -- Halfus' Dragons
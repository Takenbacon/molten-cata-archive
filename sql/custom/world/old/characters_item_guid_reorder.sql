-- ----------------------------------------------------------------------------
-- preparation step
-- ----------------------------------------------------------------------------

SET @@foreign_key_checks = 0;

DROP TABLE IF EXISTS item_guid_map;
CREATE TEMPORARY TABLE item_guid_map (
  new INT UNSIGNED NOT NULL AUTO_INCREMENT,
  old INT UNSIGNED NOT NULL,
  PRIMARY KEY (new),
  UNIQUE KEY (old)
) ENGINE = INNODB;

INSERT INTO
  item_guid_map (old)
SELECT
  guid
FROM
  item_instance
ORDER BY
  guid;

-- ----------------------------------------------------------------------------
-- auctionhouse
-- ----------------------------------------------------------------------------

UPDATE
  auctionhouse AS a
  JOIN item_guid_map AS igm
    ON a.itemguid = igm.old
SET
  a.itemguid = igm.new;

-- ----------------------------------------------------------------------------
-- character_equipmentsets
-- ----------------------------------------------------------------------------

TRUNCATE character_equipmentsets;

-- ----------------------------------------------------------------------------
-- character_gifts
-- ----------------------------------------------------------------------------

UPDATE
  character_gifts AS cg
  JOIN item_guid_map AS igm
    ON cg.item_guid = igm.old
SET
  cg.item_guid = igm.new;

-- ----------------------------------------------------------------------------
-- character_inventory
-- ----------------------------------------------------------------------------

DELETE
  ci
FROM
  character_inventory AS ci
  JOIN petition AS p
    ON ci.item = p.petitionguid;

DELETE
  ci
FROM
  character_inventory AS ci
  LEFT JOIN item_guid_map AS igm
    ON ci.bag = igm.old
WHERE
  ci.bag <> 0
  AND igm.old IS NULL;

UPDATE
  character_inventory AS ci
  JOIN item_guid_map AS igm
    ON ci.bag = igm.old
SET
  ci.bag = igm.new;

UPDATE
  character_inventory AS ci
  JOIN item_guid_map AS igm
    ON ci.item = igm.old
SET
  ci.item = igm.new; 

-- ----------------------------------------------------------------------------
-- guild_bank_item
-- ----------------------------------------------------------------------------

UPDATE
  guild_bank_item AS gbi
  JOIN item_guid_map AS igm
    ON gbi.item_guid = igm.old
SET
  gbi.item_guid = igm.new;

-- ----------------------------------------------------------------------------
-- item_loot_items
-- ----------------------------------------------------------------------------

UPDATE
  item_loot_items AS ili
  JOIN item_guid_map AS igm
    ON ili.container_id = igm.old
SET
  ili.container_id = igm.new;

-- ----------------------------------------------------------------------------
-- item_loot_money
-- ----------------------------------------------------------------------------

UPDATE
  item_loot_money AS ilm
  JOIN item_guid_map AS igm
    ON ilm.container_id = igm.old
SET
  ilm.container_id = igm.new;

-- ----------------------------------------------------------------------------
-- item_refund_instance
-- ----------------------------------------------------------------------------

UPDATE
  item_refund_instance AS iri
  JOIN item_guid_map AS igm
    ON iri.item_guid = igm.old
SET
  iri.item_guid = igm.new;

-- ----------------------------------------------------------------------------
-- item_soulbound_trade_data
-- ----------------------------------------------------------------------------

UPDATE
  item_soulbound_trade_data AS istd
  JOIN item_guid_map AS igm
    ON istd.itemGuid = igm.old
SET
  istd.itemGuid = igm.new;

-- ----------------------------------------------------------------------------
-- mail_items
-- ----------------------------------------------------------------------------

UPDATE
  mail_items AS mi
  JOIN item_guid_map AS igm
    ON mi.item_guid = igm.old
SET
  mi.item_guid = igm.new;

-- ----------------------------------------------------------------------------
-- petition
-- ----------------------------------------------------------------------------

TRUNCATE petition;

-- ----------------------------------------------------------------------------
-- petition_sign
-- ----------------------------------------------------------------------------

TRUNCATE petition_sign;

-- ----------------------------------------------------------------------------
-- item_instance
-- ----------------------------------------------------------------------------

UPDATE
  item_instance AS ii
  JOIN item_guid_map AS igm
    ON ii.guid = igm.old
SET
  ii.guid = igm.new;

-- ----------------------------------------------------------------------------
-- character_void_storage
-- ----------------------------------------------------------------------------

DELETE FROM item_guid_map;

INSERT INTO
  item_guid_map (old)
SELECT
  item_guid
FROM
  character_void_storage
ORDER BY
  item_guid;

UPDATE
  character_void_storage AS cvs
  JOIN item_guid_map AS igm
    ON cvs.item_guid = igm.old
SET
  cvs.item_guid = igm.new;

-- ----------------------------------------------------------------------------
-- cleanup step
-- ----------------------------------------------------------------------------

DROP TABLE item_guid_map;

SET @@foreign_key_checks = 1;

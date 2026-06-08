ALTER TABLE mail_items
  DROP PRIMARY KEY,
  DROP FOREIGN KEY fk__mail_items__characters,
  DROP COLUMN receiver,
  DROP INDEX item_guid_idx,
  ADD PRIMARY KEY (item_guid),
  ADD INDEX idx__mail_id (mail_id);

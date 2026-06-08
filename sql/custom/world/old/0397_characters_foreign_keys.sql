-- -----------------------------------------------------------------------------
-- character_account_data
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_account_data AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_account_data
ADD CONSTRAINT
  fk__character_account_data__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_achievement
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_achievement AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_achievement
ADD CONSTRAINT
  fk__character_achievement__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_achievement_progress
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_achievement_progress AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_achievement_progress
ADD CONSTRAINT
  fk__character_achievement_progress__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_action
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_action AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_action
ADD CONSTRAINT
  fk__character_action__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_arena_stats
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_arena_stats AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_arena_stats
MODIFY COLUMN
  guid INT UNSIGNED NOT NULL,
ADD CONSTRAINT
  fk__character_arena_stats__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_aura
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_aura AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_aura
ADD CONSTRAINT
  fk__character_aura__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_banned
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_banned AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_banned
ADD CONSTRAINT
  fk__character_banned__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_battleground_data
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_battleground_data AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_battleground_data
ADD CONSTRAINT
  fk__character_battleground_data__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_battleground_random
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_battleground_random AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_battleground_random
ADD CONSTRAINT
  fk__character_battleground_random__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_currency
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_currency AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_currency
ADD CONSTRAINT
  fk__character_currency__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_declinedname
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_declinedname AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_declinedname
ADD CONSTRAINT
  fk__character_declinedname__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_digsites
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_digsites AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_digsites
ADD CONSTRAINT
  fk__character_digsites__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_equipmentsets
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_equipmentsets AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_equipmentsets
MODIFY COLUMN
  guid INT UNSIGNED NOT NULL,
ADD CONSTRAINT
  fk__character_equipmentsets__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_gifts
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_gifts AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_gifts
ADD CONSTRAINT
  fk__character_gifts__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_glyphs
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_glyphs AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_glyphs
ADD CONSTRAINT
  fk__character_glyphs__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_homebind
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_homebind AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_homebind
ADD CONSTRAINT
  fk__character_homebind__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_instance
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_instance AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_instance
ADD CONSTRAINT
  fk__character_instance__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_inventory
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_inventory AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_inventory
ADD CONSTRAINT
  fk__character_inventory__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_queststatus
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_queststatus AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_queststatus
ADD CONSTRAINT
  fk__character_queststatus__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_queststatus_rewarded
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_queststatus_rewarded AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_queststatus_rewarded
ADD CONSTRAINT
  fk__character_queststatus_rewarded__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_reputation
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_reputation AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_reputation
ADD CONSTRAINT
  fk__character_reputation__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_skills
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_skills AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_skills
ADD CONSTRAINT
  fk__character_skills__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_social
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_social AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

DELETE
  t1
FROM
  character_social AS t1
  LEFT JOIN characters AS t2
    ON t1.friend = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_social
ADD CONSTRAINT
  fk__character_social_guid__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE,
ADD CONSTRAINT
  fk__character_social_friend__characters
    FOREIGN KEY (friend) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_spell
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_spell AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_spell
ADD CONSTRAINT
  fk__character_spell__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_spell_cooldown
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_spell_cooldown AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_spell_cooldown
ADD CONSTRAINT
  fk__character_spell_cooldown__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_stats
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_stats AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_stats
ADD CONSTRAINT
  fk__character_stats__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- character_talent
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  character_talent AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  character_talent
ADD CONSTRAINT
  fk__character_talent__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- gm_tickets
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  gm_tickets AS t1
  LEFT JOIN characters AS t2
    ON t1.guid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  gm_tickets
ADD CONSTRAINT
  fk__gm_tickets__characters
    FOREIGN KEY (guid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- guild_bank_eventlog
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  guild_bank_eventlog AS t1
  LEFT JOIN characters AS t2
    ON t1.PlayerGuid = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  guild_bank_eventlog
ADD CONSTRAINT
  fk__guild_bank_eventlog__characters
    FOREIGN KEY (PlayerGuid) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- mail
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  mail AS t1
  LEFT JOIN characters AS t2
    ON t1.receiver = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  mail
ADD CONSTRAINT
  fk__mail__characters
    FOREIGN KEY (receiver) REFERENCES characters(guid)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- mail_items
-- -----------------------------------------------------------------------------

DELETE
  t1
FROM
  mail_items AS t1
  LEFT JOIN characters AS t2
    ON t1.receiver = t2.guid
WHERE
  t2.guid IS NULL;

ALTER TABLE
  mail_items
ADD CONSTRAINT
  fk__mail_items__characters
    FOREIGN KEY (receiver) REFERENCES characters(guid)
    ON DELETE CASCADE;

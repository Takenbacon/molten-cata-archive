ALTER TABLE
  mailbox_queue
ADD INDEX
  idx_receiver (receiver);

DELETE
  mq
FROM
  mailbox_queue AS mq
  LEFT JOIN characters AS c
    ON mq.receiver = c.guid
WHERE
  c.guid IS NULL;

ALTER TABLE
  mailbox_queue
ADD CONSTRAINT
  fk__mailbox_queue__characters
    FOREIGN KEY (receiver) REFERENCES characters (guid)
    ON DELETE CASCADE ON UPDATE RESTRICT;

DROP TABLE IF EXISTS spam_keywords;
CREATE TABLE spam_keywords (
  keyword varchar(50) NOT NULL,
  PRIMARY KEY (keyword)
)
ENGINE = INNODB DEFAULT CHARSET = utf8;

DELETE FROM rbac_permissions WHERE id = 1027;
INSERT INTO rbac_permissions (id, `name`)
VALUES
  (1027, 'Command: reload spam_keywords');

DELETE FROM rbac_linked_permissions WHERE linkedId = 1027;
INSERT INTO rbac_linked_permissions (id, linkedId)
VALUES
  (196, 1027);

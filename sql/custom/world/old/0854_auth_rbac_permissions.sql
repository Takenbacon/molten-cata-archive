DELETE FROM `rbac_permissions` WHERE `id` = 207;
INSERT INTO `rbac_permissions` (`id`, `name`)
VALUES
  (207, 'Command: rbac account check');

DELETE FROM `rbac_linked_permissions` WHERE `id` = 196 AND `linkedId` BETWEEN 202 AND 207;
INSERT INTO `rbac_linked_permissions` (`id`, `linkedId`)
VALUES
  (196, 202),
  (196, 203),
  (196, 204),
  (196, 205),
  (196, 206),
  (196, 207);

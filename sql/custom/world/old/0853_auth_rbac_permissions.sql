DELETE FROM `rbac_permissions` WHERE `id` IN (1007, 1008, 1028, 1029);

INSERT INTO rbac_permissions (id, `name`)
VALUES
  (1007, 'Command: guild rank create'),
  (1008, 'Command: guild rank delete'),
  (1028, 'Command: guild rank switch'),
  (1029, 'Command: guild info');

INSERT INTO rbac_linked_permissions (id, linkedId)
VALUES
  (196, 1007),
  (196, 1008),
  (196, 1028),
  (196, 1029);

-- Deleting more as it's cleaning old RBAC stuff
DELETE FROM `trinity_string` WHERE `entry` BETWEEN 65 AND 95;
INSERT INTO `trinity_string` (`entry`, `content_default`)
VALUES
  (65, 'Account %u (%s) granted permissions:'),
  (66, 'Account %u (%s) denied permissions:'),
  (67, 'Account %u (%s) inherited permissions by sec level %u:'),
  (68, 'Permissions:'),
  (69, 'Linked permissions:'),
  (70, 'Empty List'),
  (71, '- %u (%s)'),
  (72, 'Couldn''t grant permission %u (%s) realmId %d. Account %u (%s) already has that permission'),
  (73, 'Couldn''t grant permission %u (%s) realmId %d. Account %u (%s) has that permission in deny list'),
  (74, 'Granted permission %u (%s) realmId %d to account %u (%s)'),
  (75, 'Couldn''t deny permission %u (%s) realmId %d. Account %u (%s) already has that permission'),
  (76, 'Couldn''t deny permission %u (%s) realmId %d. Account %u (%s) has that permission in deny list'),
  (77, 'Denied permission %u (%s) realmId %d to account %u (%s)'),
  (78, 'Revoked permission %u (%s) realmId %d to account %u (%s)'),
  (79, 'Couldn''t revoke permission %u (%s) realmId %d. Account %u (%s) does not have that permission');

DELETE FROM `command` WHERE `name` = 'rbac account check';
INSERT INTO `command` (`name`,`permission`, `help`)
VALUES
  ('rbac account check', 207, 'Syntax: rbac account check [$account] [$permission]\r\nCheck if the permissions of selected player or given account is granted after all calculations');

DELETE FROM `rbac_roles` WHERE `id` = 102;
DELETE FROM `rbac_permissions` WHERE `id` = 102;
DELETE FROM `rbac_role_permissions` WHERE `roleId` = 102;
INSERT INTO `rbac_permissions` (`id`, `name`) VALUES (102, 'Use calendar');
INSERT INTO `rbac_roles` (`id`, `name`) VALUES (102, 'Use calendar');
INSERT INTO `rbac_role_permissions` (`roleId`, `permissionId`) VALUES (102, 102);
INSERT INTO `rbac_group_roles` (`groupId`, `roleId`) VALUES (3, 102);

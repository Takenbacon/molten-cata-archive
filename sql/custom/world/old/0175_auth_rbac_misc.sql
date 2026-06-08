DELETE FROM `rbac_roles` WHERE `id` = 103;
DELETE FROM `rbac_permissions` WHERE `id` = 103;
DELETE FROM `rbac_role_permissions` WHERE `roleId` = 103;
INSERT INTO `rbac_permissions` (`id`, `name`) VALUES (103, 'Skip who spam check');
INSERT INTO `rbac_roles` (`id`, `name`) VALUES (103, 'Skip who spam check');
INSERT INTO `rbac_role_permissions` (`roleId`, `permissionId`) VALUES (103, 103);
INSERT INTO `rbac_group_roles` (`groupId`, `roleId`) VALUES (3, 103);

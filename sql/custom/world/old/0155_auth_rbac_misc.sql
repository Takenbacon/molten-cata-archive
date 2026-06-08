DELETE FROM `rbac_roles` WHERE `id` = 101;
DELETE FROM `rbac_permissions` WHERE `id` = 101;
DELETE FROM `rbac_role_permissions` WHERE `roleId` = 101;
INSERT INTO `rbac_permissions` (`id`, `name`) VALUES (101, 'Skip needed requirements to use say/yell check');
INSERT INTO `rbac_roles` (`id`, `name`) VALUES (101, 'Skip needed requirements to use say/yell check');
INSERT INTO `rbac_role_permissions` (`roleId`, `permissionId`) VALUES (101, 101);
INSERT INTO `rbac_group_roles` (`groupId`, `roleId`) VALUES (3, 101);

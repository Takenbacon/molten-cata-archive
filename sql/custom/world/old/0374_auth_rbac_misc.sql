-- Convert role "Quick Login/Logout" to "Skip Queue"
UPDATE `rbac_roles` SET `name` = 'Skip Queue' WHERE `id` = 5;

-- Create new role "Instant Logout"
INSERT INTO `rbac_roles` (`id`, `name`) VALUES (104, 'Instant Logout');

-- Assign permission "Instant Logout" to the new role
UPDATE `rbac_role_permissions` SET `roleId` = 104 WHERE `roleId` = 5 AND `permissionId` = 1;

-- Assign new role "Instant Logout" To GMs and "skip Time/Level check to Yell" to Donors
INSERT INTO `rbac_group_roles` (`groupId`, `roleId`) VALUES (3, 104), (2, 101);

-- Remove "Two Side mail Interaction", "Allow Say chat between Factions", "See Two side WHO list" from Donors
DELETE FROM `rbac_group_roles` WHERE `groupId` = 2 AND `roleId` IN (19, 28, 35);


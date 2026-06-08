-- delete "guild activity" and reuse "guild news" to "guild validate"
DELETE FROM `rbac_permissions` WHERE `id` = 1008;

UPDATE `rbac_permissions` SET `name` = 'Command: guild validate' WHERE `id` = 1009;

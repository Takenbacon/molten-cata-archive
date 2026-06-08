-- delete "guild news", "guild activity" and add "guild validate"
DELETE FROM `command` WHERE `permission` IN (1008, 1009);
INSERT INTO `command` VALUES ('guild validate',1009,'Syntax: .guild validate \"$GuildName\"\r\n\r\Validate guild $GuildName. Guild name must in quotes.');

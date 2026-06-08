DELETE FROM `command` WHERE `permission` IN (1007, 1008, 1028, 1029);
INSERT INTO `command`
VALUES
  ('guild rank create',1007,'Syntax: .guild rank create \"$GuildName\" \"$RankName\"\r\n\r\Created the rank $RankName in $GuildName. Both params must be in quotes.'),
  ('guild rank delete',1008,'Syntax: .guild rank delete \"$GuildName\" $rankId\r\n\r\Deletes rank $rankId from $GuildName. GuildName must be in quotes.'),
  ('guild rank switch',1028,'Syntax: .guild rank switch \"$GuildName\" $rankId [0/1]\r\n\r\Switches rank $rankId with (next/previous) rank from $GuildName. GuildName must be in quotes.'),
  ('guild info',1029,'Syntax: .guild info \"$GuildName\"\r\n\r\Shows info about guild $GuildName. GuildName must be in quotes.');

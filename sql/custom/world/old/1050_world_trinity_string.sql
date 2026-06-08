delete from trinity_string where entry in (11015, 11016);
insert into trinity_string (entry, content_default)
values
  (11015, '%s. Matchmaking: %d, personal: %d'),
  (11016, 'Player: %s');

delete from command where permission in (208, 209);
insert into command (permission, name, help)
values
  (208, 'player', 'Syntax: .player $subcommand\nType .player to see the list of possible subcommands or .help player $subcommand to see info on the subcommand'),
  (209, 'player pvpinfo', 'Syntax: .player pvpinfo [$name/#guid]\nOutput matchmaking and personal rating for every bracket for selected player or the player found by $name or #guid.');

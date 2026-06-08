drop table if exists arena_game_detail;
drop table if exists arena_game_summary;

create table arena_game_summary (
  game_id int unsigned not null,
  map_id int unsigned not null,
  start_time int unsigned not null,
  end_time int unsigned not null,
  winner_name varchar(24) default null,
  winner_team_rating int unsigned not null,
  loser_name varchar(24) default null,
  loser_team_rating int unsigned not null,
  primary key (game_id),
  index idx__winner_name (winner_name),
  index idx__loser_name (loser_name)
) engine = innodb default charset = utf8 row_format = dynamic;

create table arena_game_detail (
  game_id int unsigned not null,
  member_guid int unsigned not null,
  change_type tinyint unsigned not null,
  personal_change int not null,
  matchmaking_change int not null,
  damage_done int unsigned not null,
  healing_done int unsigned not null,
  killing_blows int unsigned not null,
  deaths int unsigned not null,
  primary key (game_id, member_guid),
  index idx__member_guid (member_guid),
  constraint fk__arena_game_detail__arena_game_summary
    foreign key (game_id) references arena_game_summary (game_id)
    on delete cascade,
  constraint fk__arena_game_detail__characters
    foreign key (member_guid) references characters (guid)
    on delete cascade
) engine = innodb default charset = utf8 row_format = dynamic;

replace into
  arena_game_summary (
    game_id,
    map_id,
    start_time,
    end_time,
    winner_name,
    winner_team_rating,
    loser_name,
    loser_team_rating)
select
  t1.game_id,
  t1.map_id,
  t1.start_time,
  t1.end_time,
  null,
  0,
  null,
  0
from
  arena_game_chart t1;

update
  arena_game_summary t1
  join arena_game_chart t2
    on t1.game_id = t2.game_id
  left join arena_team t3
    on t2.team_id = t3.arenateamid
set
  t1.winner_name = coalesce(t3.name, '<deleted>'),
  t1.winner_team_rating = t2.team_rating
where
  t2.change_type = 1;

update
  arena_game_summary t1
  join arena_game_chart t2
    on t1.game_id = t2.game_id
  left join arena_team t3
    on t2.team_id = t3.arenateamid
set
  t1.loser_name = coalesce(t3.name, '<deleted>'),
  t1.loser_team_rating = t2.team_rating
where
  t2.change_type = 2;

update
  arena_game_summary
set
  winner_name = '<unknown>'
where
  winner_name is null;

update
  arena_game_summary
set
  loser_name = '<unknown>'
where
  loser_name is null;

alter table
  arena_game_summary
modify column
  winner_name varchar(24) not null,
modify column
  loser_name varchar(24) not null;

alter table
  arena_game_chart
add index
  idx__member_guid (member_guid);

insert into
  arena_game_detail (
    game_id,
    member_guid,
    change_type,
    personal_change,
    matchmaking_change,
    damage_done,
    healing_done,
    killing_blows,
    deaths)
select
  t1.game_id,
  t1.member_guid,
  t1.change_type,
  t1.rating_change,
  0,
  t1.damage_done,
  t1.healing_done,
  t1.killing_blows,
  t1.deaths  
from
  arena_game_chart t1
  join characters t2
    on t1.member_guid = t2.guid;

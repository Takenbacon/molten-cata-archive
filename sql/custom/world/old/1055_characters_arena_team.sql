alter table
  arena_team
add column
  create_time timestamp not null default current_timestamp,
add unique index
  idx__name (name);

update
  arena_team
set
  create_time = current_timestamp();

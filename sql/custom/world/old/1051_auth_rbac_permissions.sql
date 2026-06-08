delete from rbac_permissions where id in (208, 209);
insert into rbac_permissions (id, name)
values
  (208, 'Command: .player'),
  (209, 'Command: .player pvpinfo');

delete from rbac_linked_permissions where linkedId in (208, 209);
insert into rbac_linked_permissions (id, linkedId)
values
  (196, 208),
  (196, 209);

delete from rbac_permissions where id = 1047;
insert into rbac_permissions (id, `name`)
values
  (1047, 'Log packets from client to server');

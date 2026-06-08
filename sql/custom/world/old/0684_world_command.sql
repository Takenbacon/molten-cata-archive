DELETE FROM command WHERE `name` = 'modify honor';
INSERT INTO command(`name`, `security`, `help`) VALUES ('modify honor', 2, 'Syntax: .modify honor #amount\r\n');

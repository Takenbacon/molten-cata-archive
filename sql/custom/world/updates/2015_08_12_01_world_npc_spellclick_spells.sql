ALTER TABLE `npc_spellclick_spells` ADD COLUMN `required_seat` tinyint(3) signed NOT NULL DEFAULT -1 AFTER `user_type`;
ALTER TABLE npc_spellclick_spells DROP PRIMARY KEY, ADD PRIMARY KEY(`npc_entry`,`spell_id`,`required_seat`);

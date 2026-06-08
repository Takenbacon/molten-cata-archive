SET foreign_key_checks = 0;
DROP TRIGGER IF EXISTS creature_after_update;
DELIMITER $$
CREATE TRIGGER creature_after_update AFTER UPDATE ON creature
FOR EACH ROW BEGIN
	UPDATE creature_aura SET guid=NEW.guid WHERE guid=OLD.guid;
	UPDATE creature_bytes SET guid=NEW.guid WHERE guid=OLD.guid;
	UPDATE creature_emote SET guid=NEW.guid WHERE guid=OLD.guid;
	UPDATE creature_mount SET guid=NEW.guid WHERE guid=OLD.guid;
	UPDATE creature_path SET guid=NEW.guid WHERE guid=OLD.guid;
	UPDATE creature_script_names SET guid=NEW.guid WHERE guid=OLD.guid;
	UPDATE game_event_creature SET guid=NEW.guid WHERE guid=OLD.guid;
	UPDATE game_event_creature_quest SET id=NEW.guid WHERE id=OLD.guid;
	UPDATE game_event_npcflag SET guid=NEW.guid WHERE guid=OLD.guid;
	UPDATE pool_creature SET guid=NEW.guid WHERE guid=OLD.guid;
	UPDATE vehicle_accessory SET guid=NEW.guid WHERE guid=OLD.guid;
	UPDATE creature_formations SET leaderGUID=NEW.guid WHERE leaderGUID=OLD.guid;
	UPDATE creature_formations SET memberGUID=NEW.guid WHERE memberGUID=OLD.guid;
	UPDATE creature_formations_turn_points SET leaderGUID=NEW.guid WHERE leaderGUID=OLD.guid;
	UPDATE smart_scripts SET entryorguid=-NEW.guid WHERE entryorguid=-OLD.guid and source_type = 0;
	UPDATE linked_respawn SET guid=NEW.guid WHERE guid=OLD.guid;
	UPDATE linked_respawn SET linkedGuid=NEW.guid WHERE linkedGuid=OLD.guid;
END$$
DELIMITER ;
SELECT 0 INTO @temp_var;
UPDATE creature SET guid=4294967294 WHERE guid=0;
UPDATE creature SET guid=@temp_var:=@temp_var+1 ORDER BY guid ASC;
DROP TRIGGER IF EXISTS creature_after_update;
SET foreign_key_checks = 1;
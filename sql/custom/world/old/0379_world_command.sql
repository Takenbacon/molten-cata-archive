-- Remove command "reset all" from database because of problems it can cause
DELETE FROM `command` WHERE `name` = 'reset all';
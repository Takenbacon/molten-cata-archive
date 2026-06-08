UPDATE creature_text SET probability = 100 where probability = 0;
ALTER TABLE creature_text MODIFY COLUMN probability float NOT NULL DEFAULT '100';

DROP TABLE `character_explored_zones`;
DROP TABLE `character_taxi_nodes`;

ALTER TABLE `characters`
  ADD COLUMN `taximask` TEXT NOT NULL AFTER `orientation`,
  ADD COLUMN `exploredZones` LONGTEXT AFTER `activespec`;

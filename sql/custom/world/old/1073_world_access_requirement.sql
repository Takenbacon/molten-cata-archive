-- [SQL] Instances - access to Black Morass will no longer require a quest (Refs #5987), added Pit of Saron and Halls of Reflection quest required text
REPLACE INTO `access_requirement` (`mapId`, `difficulty`, `level_min`, `level_max`, `quest_done_A`, `quest_done_H`, `completed_achievement`, `quest_failed_text`, `comment`) VALUES
('269','0','66','0','0','0','0',NULL,'Caverns Of Time, Black Morass (Entrance)'),
('269','1','70','0','0','0','0',NULL,'Caverns Of Time, Black Morass (Entrance)'),
('658','0','80','0','24499','24511','0','You must complete the quest \"Echoes of Tortured Souls\" and be level 80 before entering the Pit of Saron.','Pit of Saron (Entrance)'),
('658','1','80','0','24499','24511','0','You must complete the quest \"Echoes of Tortured Souls\" and be level 80 before entering the Pit of Saron.','Pit of Saron (Entrance)'),
('668','0','80','0','24710','24712','0','You must complete the quest \"Deliverance from the Pit\" and be level 80 before entering the Halls of Reflection.','Halls of Reflection (Entrance)'),
('668','1','80','0','24710','24712','0','You must complete the quest \"Deliverance from the Pit\" and be level 80 before entering the Halls of Reflection.','Halls of Reflection (Entrance)');
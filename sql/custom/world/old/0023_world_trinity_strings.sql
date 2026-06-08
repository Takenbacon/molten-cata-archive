DELETE FROM trinity_string WHERE entry IN (63, 64, 65, 66, 67, 68);
INSERT INTO trinity_string VALUES
(64, '|cffff0000 %s has been banned for %s. Reason: %s.', NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL),
(65, '|cffff0000 %s has been banned permanently. Reason %s.', NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL),
(66, '|cffff0000 Account %s has been banned for %s. Reason %s.', NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL),
(67, '|cffff0000 Account %s has been banned permanently. Reason %s.', NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL),
(68, '|cffff0000 IP %s has been banned for %s. Reason: %s.', NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL),
(69, '|cffff0000 IP %s has been banned permanently. Reason %s', NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
-- [SQL] [Ed's request] Added Molten anti-scam announce
-- Cata
DELETE FROM `autobroadcast` WHERE `entry` IN (4, 7);
INSERT INTO `autobroadcast` (`entry`, `content_default`) VALUES
(4, "|cffb1cbfaRemember to read and revise server rules, play fair and be polite. Molten staff will never ask you for your password. Remember to keep your account information safe and secure.|r"),
(7, "|cffb1cbfaThe only official Molten website is https://www.molten-wow.com/. Do not fall prone to phishing scams or other malicious advertisement aimed at stealing your information.|r");
-- WotLK
DELETE FROM `db_autoannouncements` WHERE `entry` IN (4, 5);
INSERT INTO `db_autoannouncements` (`entry`, `content_default`) VALUES
(4, "|cffb1cbfaRemember to read and revise server rules, play fair and be polite. Molten staff will never ask you for your password. Remember to keep your account information safe and secure.|r"),
(5, "|cffb1cbfaThe only official Molten website is https://www.molten-wow.com/. Do not fall prone to phishing scams or other malicious advertisement aimed at stealing your information.|r");
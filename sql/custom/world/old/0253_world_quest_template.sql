-- Exploits - Forged Documents will now be considered daily
UPDATE `quest_template` SET `Flags` = '4096', `SpecialFlags` = '1' WHERE `Id` IN ('27686', '27675');
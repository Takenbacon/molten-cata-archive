-- Client Crashes - Death Knight creation, Totems and Spirit Healer client crashes fixed, thanks Jorge and other devs + QA for the investigation
UPDATE `creature_template` SET `speed_run` = '1' WHERE `speed_run` = '0';
UPDATE `creature_template` SET `speed_walk` = '1.14286' WHERE `speed_walk` = '0';
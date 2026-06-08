-- Client Crashes - Fixed many client crashes related to emotes
UPDATE `creature_emote` SET `emote` = '010' WHERE `emote` = '094'; -- STATE_DANCE
UPDATE `creature_emote` SET `emote` = '027' WHERE `emote` = '044'; -- STATE_READYUNARMED
UPDATE `creature_emote` SET `emote` = '029' WHERE `emote` = '025'; -- STATE_POINT(DNR)
UPDATE `creature_emote` SET `emote` = '064' WHERE `emote` = '462'; -- STATE_STUN
UPDATE `creature_emote` SET `emote` = '068' WHERE `emote` = '016'; -- STATE_KNEEL
UPDATE `creature_emote` SET `emote` = '069' WHERE `emote` = '432'; -- STATE_USESTANDING
UPDATE `creature_emote` SET `emote` = '193' WHERE `emote` = '050'; -- STATE_SPELLPRECAST
UPDATE `creature_emote` SET `emote` = '214' WHERE `emote` = '213'; -- STATE_READYRIFLE
UPDATE `creature_emote` SET `emote` = '233' WHERE `emote` = '467'; -- STATE_WORK_MINING
UPDATE `creature_emote` SET `emote` = '234' WHERE `emote` = '466'; -- STATE_WORK_CHOPWOOD
UPDATE `creature_emote` SET `emote` = '253' WHERE `emote` = '021'; -- STATE_APPLAUD
UPDATE `creature_emote` SET `emote` = '333' WHERE `emote` IN ('036', '045'); -- STATE_READY1H
UPDATE `creature_emote` SET `emote` = '375' WHERE `emote` = '037'; -- STATE_READY2H
UPDATE `creature_emote` SET `emote` = '376' WHERE `emote` = '048'; -- STATE_READYBOW
UPDATE `creature_emote` SET `emote` = '378' WHERE `emote` = '001';
UPDATE `creature_emote` SET `emote` = '379' WHERE `emote` = '380'; -- STATE_FISHING
UPDATE `creature_emote` SET `emote` = '392' WHERE `emote` = '011'; -- STATE_LAUGH
UPDATE `creature_emote` SET `emote` = '400' WHERE `emote` = '401'; -- STATE_DANCESPECIAL
UPDATE `creature_emote` SET `emote` = '416' WHERE `emote` = '402'; -- STATE_CUSTOM_SPELL_01
UPDATE `creature_emote` SET `emote` = '417' WHERE `emote` = '403'; -- STATE_CUSTOM_SPELL_02
UPDATE `creature_emote` SET `emote` = '418' WHERE `emote` = '007'; -- STATE_EAT
UPDATE `creature_emote` SET `emote` = '419' WHERE `emote` = '405'; -- STATE_CUSTOM_SPELL_04
UPDATE `creature_emote` SET `emote` = '420' WHERE `emote` = '404'; -- STATE_CUSTOM_SPELL_03
UPDATE `creature_emote` SET `emote` = '421' WHERE `emote` = '406'; -- STATE_CUSTOM_SPELL_05
UPDATE `creature_emote` SET `emote` = '428' WHERE `emote` = '381'; -- STATE_LOOT
UPDATE `creature_emote` SET `emote` = '451' WHERE `emote` = '477'; -- STATE_SPECIALUNARMED
DELETE FROM `creature_emote` WHERE `emote` IN ('014', '020', '393');

UPDATE `creature_template_emote` SET `emote` = '010' WHERE `emote` = '094'; -- STATE_DANCE
UPDATE `creature_template_emote` SET `emote` = '027' WHERE `emote` = '044'; -- STATE_READYUNARMED
UPDATE `creature_template_emote` SET `emote` = '029' WHERE `emote` = '025'; -- STATE_POINT(DNR)
UPDATE `creature_template_emote` SET `emote` = '064' WHERE `emote` = '462'; -- STATE_STUN
UPDATE `creature_template_emote` SET `emote` = '068' WHERE `emote` = '016'; -- STATE_KNEEL
UPDATE `creature_template_emote` SET `emote` = '069' WHERE `emote` = '432'; -- STATE_USESTANDING
UPDATE `creature_template_emote` SET `emote` = '193' WHERE `emote` = '050'; -- STATE_SPELLPRECAST
UPDATE `creature_template_emote` SET `emote` = '214' WHERE `emote` = '213'; -- STATE_READYRIFLE
UPDATE `creature_template_emote` SET `emote` = '233' WHERE `emote` = '467'; -- STATE_WORK_MINING
UPDATE `creature_template_emote` SET `emote` = '234' WHERE `emote` = '466'; -- STATE_WORK_CHOPWOOD
UPDATE `creature_template_emote` SET `emote` = '253' WHERE `emote` = '021'; -- STATE_APPLAUD
UPDATE `creature_template_emote` SET `emote` = '333' WHERE `emote` IN ('036', '045'); -- STATE_READY1H
UPDATE `creature_template_emote` SET `emote` = '375' WHERE `emote` = '037'; -- STATE_READY2H
UPDATE `creature_template_emote` SET `emote` = '376' WHERE `emote` = '048'; -- STATE_READYBOW
UPDATE `creature_template_emote` SET `emote` = '378' WHERE `emote` = '001';
UPDATE `creature_template_emote` SET `emote` = '379' WHERE `emote` = '380'; -- STATE_FISHING
UPDATE `creature_template_emote` SET `emote` = '392' WHERE `emote` = '011'; -- STATE_LAUGH
UPDATE `creature_template_emote` SET `emote` = '400' WHERE `emote` = '401'; -- STATE_DANCESPECIAL
UPDATE `creature_template_emote` SET `emote` = '416' WHERE `emote` = '402'; -- STATE_CUSTOM_SPELL_01
UPDATE `creature_template_emote` SET `emote` = '417' WHERE `emote` = '403'; -- STATE_CUSTOM_SPELL_02
UPDATE `creature_template_emote` SET `emote` = '418' WHERE `emote` = '007'; -- STATE_EAT
UPDATE `creature_template_emote` SET `emote` = '419' WHERE `emote` = '405'; -- STATE_CUSTOM_SPELL_04
UPDATE `creature_template_emote` SET `emote` = '420' WHERE `emote` = '404'; -- STATE_CUSTOM_SPELL_03
UPDATE `creature_template_emote` SET `emote` = '421' WHERE `emote` = '406'; -- STATE_CUSTOM_SPELL_05
UPDATE `creature_template_emote` SET `emote` = '428' WHERE `emote` = '381'; -- STATE_LOOT
UPDATE `creature_template_emote` SET `emote` = '451' WHERE `emote` = '477'; -- STATE_SPECIALUNARMED
DELETE FROM `creature_template_emote` WHERE `emote` IN ('014', '020', '393');

UPDATE `creature_transport` SET `emote` = '010' WHERE `emote` = '094'; -- STATE_DANCE
UPDATE `creature_transport` SET `emote` = '027' WHERE `emote` = '044'; -- STATE_READYUNARMED
UPDATE `creature_transport` SET `emote` = '029' WHERE `emote` = '025'; -- STATE_POINT(DNR)
UPDATE `creature_transport` SET `emote` = '064' WHERE `emote` = '462'; -- STATE_STUN
UPDATE `creature_transport` SET `emote` = '068' WHERE `emote` = '016'; -- STATE_KNEEL
UPDATE `creature_transport` SET `emote` = '069' WHERE `emote` = '432'; -- STATE_USESTANDING
UPDATE `creature_transport` SET `emote` = '193' WHERE `emote` = '050'; -- STATE_SPELLPRECAST
UPDATE `creature_transport` SET `emote` = '214' WHERE `emote` = '213'; -- STATE_READYRIFLE
UPDATE `creature_transport` SET `emote` = '233' WHERE `emote` = '467'; -- STATE_WORK_MINING
UPDATE `creature_transport` SET `emote` = '234' WHERE `emote` = '466'; -- STATE_WORK_CHOPWOOD
UPDATE `creature_transport` SET `emote` = '253' WHERE `emote` = '021'; -- STATE_APPLAUD
UPDATE `creature_transport` SET `emote` = '333' WHERE `emote` IN ('036', '045'); -- STATE_READY1H
UPDATE `creature_transport` SET `emote` = '375' WHERE `emote` = '037'; -- STATE_READY2H
UPDATE `creature_transport` SET `emote` = '376' WHERE `emote` = '048'; -- STATE_READYBOW
UPDATE `creature_transport` SET `emote` = '378' WHERE `emote` = '001';
UPDATE `creature_transport` SET `emote` = '379' WHERE `emote` = '380'; -- STATE_FISHING
UPDATE `creature_transport` SET `emote` = '392' WHERE `emote` = '011'; -- STATE_LAUGH
UPDATE `creature_transport` SET `emote` = '400' WHERE `emote` = '401'; -- STATE_DANCESPECIAL
UPDATE `creature_transport` SET `emote` = '416' WHERE `emote` = '402'; -- STATE_CUSTOM_SPELL_01
UPDATE `creature_transport` SET `emote` = '417' WHERE `emote` = '403'; -- STATE_CUSTOM_SPELL_02
UPDATE `creature_transport` SET `emote` = '418' WHERE `emote` = '007'; -- STATE_EAT
UPDATE `creature_transport` SET `emote` = '419' WHERE `emote` = '405'; -- STATE_CUSTOM_SPELL_04
UPDATE `creature_transport` SET `emote` = '420' WHERE `emote` = '404'; -- STATE_CUSTOM_SPELL_03
UPDATE `creature_transport` SET `emote` = '421' WHERE `emote` = '406'; -- STATE_CUSTOM_SPELL_05
UPDATE `creature_transport` SET `emote` = '428' WHERE `emote` = '381'; -- STATE_LOOT
UPDATE `creature_transport` SET `emote` = '451' WHERE `emote` = '477'; -- STATE_SPECIALUNARMED
UPDATE `creature_transport` SET `emote` = '0' WHERE `emote` IN ('014', '020', '393');

UPDATE `smart_scripts` SET `action_param1` = '010' WHERE `action_param1` = '094' AND `action_type` IN ('5', '17'); -- STATE_DANCE
UPDATE `smart_scripts` SET `action_param1` = '027' WHERE `action_param1` = '044' AND `action_type` IN ('5', '17'); -- STATE_READYUNARMED
UPDATE `smart_scripts` SET `action_param1` = '029' WHERE `action_param1` = '025' AND `action_type` IN ('5', '17'); -- STATE_POINT(DNR)
UPDATE `smart_scripts` SET `action_param1` = '064' WHERE `action_param1` = '462' AND `action_type` IN ('5', '17'); -- STATE_STUN
UPDATE `smart_scripts` SET `action_param1` = '068' WHERE `action_param1` = '016' AND `action_type` IN ('5', '17'); -- STATE_KNEEL
UPDATE `smart_scripts` SET `action_param1` = '069' WHERE `action_param1` = '432' AND `action_type` IN ('5', '17'); -- STATE_USESTANDING
UPDATE `smart_scripts` SET `action_param1` = '193' WHERE `action_param1` = '050' AND `action_type` IN ('5', '17'); -- STATE_SPELLPRECAST
UPDATE `smart_scripts` SET `action_param1` = '214' WHERE `action_param1` = '213' AND `action_type` IN ('5', '17'); -- STATE_READYRIFLE
UPDATE `smart_scripts` SET `action_param1` = '233' WHERE `action_param1` = '467' AND `action_type` IN ('5', '17'); -- STATE_WORK_MINING
UPDATE `smart_scripts` SET `action_param1` = '234' WHERE `action_param1` = '466' AND `action_type` IN ('5', '17'); -- STATE_WORK_CHOPWOOD
UPDATE `smart_scripts` SET `action_param1` = '253' WHERE `action_param1` = '021' AND `action_type` IN ('5', '17'); -- STATE_APPLAUD
UPDATE `smart_scripts` SET `action_param1` = '333' WHERE `action_param1` IN ('036', '045') AND `action_type` IN ('5', '17'); -- STATE_READY1H
UPDATE `smart_scripts` SET `action_param1` = '375' WHERE `action_param1` = '037' AND `action_type` IN ('5', '17'); -- STATE_READY2H
UPDATE `smart_scripts` SET `action_param1` = '376' WHERE `action_param1` = '048' AND `action_type` IN ('5', '17'); -- STATE_READYBOW
UPDATE `smart_scripts` SET `action_param1` = '378' WHERE `action_param1` = '001' AND `action_type` IN ('5', '17');
UPDATE `smart_scripts` SET `action_param1` = '379' WHERE `action_param1` = '380' AND `action_type` IN ('5', '17'); -- STATE_FISHING
UPDATE `smart_scripts` SET `action_param1` = '392' WHERE `action_param1` = '011' AND `action_type` IN ('5', '17'); -- STATE_LAUGH
UPDATE `smart_scripts` SET `action_param1` = '400' WHERE `action_param1` = '401' AND `action_type` IN ('5', '17'); -- STATE_DANCESPECIAL
UPDATE `smart_scripts` SET `action_param1` = '416' WHERE `action_param1` = '402' AND `action_type` IN ('5', '17'); -- STATE_CUSTOM_SPELL_01
UPDATE `smart_scripts` SET `action_param1` = '417' WHERE `action_param1` = '403' AND `action_type` IN ('5', '17'); -- STATE_CUSTOM_SPELL_02
UPDATE `smart_scripts` SET `action_param1` = '418' WHERE `action_param1` = '007' AND `action_type` IN ('5', '17'); -- STATE_EAT
UPDATE `smart_scripts` SET `action_param1` = '419' WHERE `action_param1` = '405' AND `action_type` IN ('5', '17'); -- STATE_CUSTOM_SPELL_04
UPDATE `smart_scripts` SET `action_param1` = '420' WHERE `action_param1` = '404' AND `action_type` IN ('5', '17'); -- STATE_CUSTOM_SPELL_03
UPDATE `smart_scripts` SET `action_param1` = '421' WHERE `action_param1` = '406' AND `action_type` IN ('5', '17'); -- STATE_CUSTOM_SPELL_05
UPDATE `smart_scripts` SET `action_param1` = '428' WHERE `action_param1` = '381' AND `action_type` IN ('5', '17'); -- STATE_LOOT
UPDATE `smart_scripts` SET `action_param1` = '451' WHERE `action_param1` = '477' AND `action_type` IN ('5', '17'); -- STATE_SPECIALUNARMED
DELETE FROM `smart_scripts` WHERE `action_param1` IN ('014', '020', '393') AND `action_type` IN ('5', '17');
UPDATE `smart_scripts` SET `action_param1` = '010' WHERE `action_param1` = '094' AND `action_type` = '10'; -- STATE_DANCE
UPDATE `smart_scripts` SET `action_param1` = '027' WHERE `action_param1` = '044' AND `action_type` = '10'; -- STATE_READYUNARMED
UPDATE `smart_scripts` SET `action_param1` = '029' WHERE `action_param1` = '025' AND `action_type` = '10'; -- STATE_POINT(DNR)
UPDATE `smart_scripts` SET `action_param1` = '064' WHERE `action_param1` = '462' AND `action_type` = '10'; -- STATE_STUN
UPDATE `smart_scripts` SET `action_param1` = '068' WHERE `action_param1` = '016' AND `action_type` = '10'; -- STATE_KNEEL
UPDATE `smart_scripts` SET `action_param1` = '069' WHERE `action_param1` = '432' AND `action_type` = '10'; -- STATE_USESTANDING
UPDATE `smart_scripts` SET `action_param1` = '193' WHERE `action_param1` = '050' AND `action_type` = '10'; -- STATE_SPELLPRECAST
UPDATE `smart_scripts` SET `action_param1` = '214' WHERE `action_param1` = '213' AND `action_type` = '10'; -- STATE_READYRIFLE
UPDATE `smart_scripts` SET `action_param1` = '233' WHERE `action_param1` = '467' AND `action_type` = '10'; -- STATE_WORK_MINING
UPDATE `smart_scripts` SET `action_param1` = '234' WHERE `action_param1` = '466' AND `action_type` = '10'; -- STATE_WORK_CHOPWOOD
UPDATE `smart_scripts` SET `action_param1` = '253' WHERE `action_param1` = '021' AND `action_type` = '10'; -- STATE_APPLAUD
UPDATE `smart_scripts` SET `action_param1` = '333' WHERE `action_param1` IN ('036', '045') AND `action_type` = '10'; -- STATE_READY1H
UPDATE `smart_scripts` SET `action_param1` = '375' WHERE `action_param1` = '037' AND `action_type` = '10'; -- STATE_READY2H
UPDATE `smart_scripts` SET `action_param1` = '376' WHERE `action_param1` = '048' AND `action_type` = '10'; -- STATE_READYBOW
UPDATE `smart_scripts` SET `action_param1` = '378' WHERE `action_param1` = '001' AND `action_type` = '10';
UPDATE `smart_scripts` SET `action_param1` = '379' WHERE `action_param1` = '380' AND `action_type` = '10'; -- STATE_FISHING
UPDATE `smart_scripts` SET `action_param1` = '392' WHERE `action_param1` = '011' AND `action_type` = '10'; -- STATE_LAUGH
UPDATE `smart_scripts` SET `action_param1` = '400' WHERE `action_param1` = '401' AND `action_type` = '10'; -- STATE_DANCESPECIAL
UPDATE `smart_scripts` SET `action_param1` = '416' WHERE `action_param1` = '402' AND `action_type` = '10'; -- STATE_CUSTOM_SPELL_01
UPDATE `smart_scripts` SET `action_param1` = '417' WHERE `action_param1` = '403' AND `action_type` = '10'; -- STATE_CUSTOM_SPELL_02
UPDATE `smart_scripts` SET `action_param1` = '418' WHERE `action_param1` = '007' AND `action_type` = '10'; -- STATE_EAT
UPDATE `smart_scripts` SET `action_param1` = '419' WHERE `action_param1` = '405' AND `action_type` = '10'; -- STATE_CUSTOM_SPELL_04
UPDATE `smart_scripts` SET `action_param1` = '420' WHERE `action_param1` = '404' AND `action_type` = '10'; -- STATE_CUSTOM_SPELL_03
UPDATE `smart_scripts` SET `action_param1` = '421' WHERE `action_param1` = '406' AND `action_type` = '10'; -- STATE_CUSTOM_SPELL_05
UPDATE `smart_scripts` SET `action_param1` = '428' WHERE `action_param1` = '381' AND `action_type` = '10'; -- STATE_LOOT
UPDATE `smart_scripts` SET `action_param1` = '451' WHERE `action_param1` = '477' AND `action_type` = '10'; -- STATE_SPECIALUNARMED
DELETE FROM `smart_scripts` WHERE `action_param1` IN ('014', '020', '393') AND `action_type` = '10';
UPDATE `smart_scripts` SET `action_param2` = '010' WHERE `action_param2` = '094' AND `action_type` = '10'; -- STATE_DANCE
UPDATE `smart_scripts` SET `action_param2` = '027' WHERE `action_param2` = '044' AND `action_type` = '10'; -- STATE_READYUNARMED
UPDATE `smart_scripts` SET `action_param2` = '029' WHERE `action_param2` = '025' AND `action_type` = '10'; -- STATE_POINT(DNR)
UPDATE `smart_scripts` SET `action_param2` = '064' WHERE `action_param2` = '462' AND `action_type` = '10'; -- STATE_STUN
UPDATE `smart_scripts` SET `action_param2` = '068' WHERE `action_param2` = '016' AND `action_type` = '10'; -- STATE_KNEEL
UPDATE `smart_scripts` SET `action_param2` = '069' WHERE `action_param2` = '432' AND `action_type` = '10'; -- STATE_USESTANDING
UPDATE `smart_scripts` SET `action_param2` = '193' WHERE `action_param2` = '050' AND `action_type` = '10'; -- STATE_SPELLPRECAST
UPDATE `smart_scripts` SET `action_param2` = '214' WHERE `action_param2` = '213' AND `action_type` = '10'; -- STATE_READYRIFLE
UPDATE `smart_scripts` SET `action_param2` = '233' WHERE `action_param2` = '467' AND `action_type` = '10'; -- STATE_WORK_MINING
UPDATE `smart_scripts` SET `action_param2` = '234' WHERE `action_param2` = '466' AND `action_type` = '10'; -- STATE_WORK_CHOPWOOD
UPDATE `smart_scripts` SET `action_param2` = '253' WHERE `action_param2` = '021' AND `action_type` = '10'; -- STATE_APPLAUD
UPDATE `smart_scripts` SET `action_param2` = '333' WHERE `action_param2` IN ('036', '045') AND `action_type` = '10'; -- STATE_READY1H
UPDATE `smart_scripts` SET `action_param2` = '375' WHERE `action_param2` = '037' AND `action_type` = '10'; -- STATE_READY2H
UPDATE `smart_scripts` SET `action_param2` = '376' WHERE `action_param2` = '048' AND `action_type` = '10'; -- STATE_READYBOW
UPDATE `smart_scripts` SET `action_param2` = '378' WHERE `action_param2` = '001' AND `action_type` = '10';
UPDATE `smart_scripts` SET `action_param2` = '379' WHERE `action_param2` = '380' AND `action_type` = '10'; -- STATE_FISHING
UPDATE `smart_scripts` SET `action_param2` = '392' WHERE `action_param2` = '011' AND `action_type` = '10'; -- STATE_LAUGH
UPDATE `smart_scripts` SET `action_param2` = '400' WHERE `action_param2` = '401' AND `action_type` = '10'; -- STATE_DANCESPECIAL
UPDATE `smart_scripts` SET `action_param2` = '416' WHERE `action_param2` = '402' AND `action_type` = '10'; -- STATE_CUSTOM_SPELL_01
UPDATE `smart_scripts` SET `action_param2` = '417' WHERE `action_param2` = '403' AND `action_type` = '10'; -- STATE_CUSTOM_SPELL_02
UPDATE `smart_scripts` SET `action_param2` = '418' WHERE `action_param2` = '007' AND `action_type` = '10'; -- STATE_EAT
UPDATE `smart_scripts` SET `action_param2` = '419' WHERE `action_param2` = '405' AND `action_type` = '10'; -- STATE_CUSTOM_SPELL_04
UPDATE `smart_scripts` SET `action_param2` = '420' WHERE `action_param2` = '404' AND `action_type` = '10'; -- STATE_CUSTOM_SPELL_03
UPDATE `smart_scripts` SET `action_param2` = '421' WHERE `action_param2` = '406' AND `action_type` = '10'; -- STATE_CUSTOM_SPELL_05
UPDATE `smart_scripts` SET `action_param2` = '428' WHERE `action_param2` = '381' AND `action_type` = '10'; -- STATE_LOOT
UPDATE `smart_scripts` SET `action_param2` = '451' WHERE `action_param2` = '477' AND `action_type` = '10'; -- STATE_SPECIALUNARMED
DELETE FROM `smart_scripts` WHERE `action_param2` IN ('014', '020', '393') AND `action_type` = '10';
UPDATE `smart_scripts` SET `action_param3` = '010' WHERE `action_param3` = '094' AND `action_type` = '10'; -- STATE_DANCE
UPDATE `smart_scripts` SET `action_param3` = '027' WHERE `action_param3` = '044' AND `action_type` = '10'; -- STATE_READYUNARMED
UPDATE `smart_scripts` SET `action_param3` = '029' WHERE `action_param3` = '025' AND `action_type` = '10'; -- STATE_POINT(DNR)
UPDATE `smart_scripts` SET `action_param3` = '064' WHERE `action_param3` = '462' AND `action_type` = '10'; -- STATE_STUN
UPDATE `smart_scripts` SET `action_param3` = '068' WHERE `action_param3` = '016' AND `action_type` = '10'; -- STATE_KNEEL
UPDATE `smart_scripts` SET `action_param3` = '069' WHERE `action_param3` = '432' AND `action_type` = '10'; -- STATE_USESTANDING
UPDATE `smart_scripts` SET `action_param3` = '193' WHERE `action_param3` = '050' AND `action_type` = '10'; -- STATE_SPELLPRECAST
UPDATE `smart_scripts` SET `action_param3` = '214' WHERE `action_param3` = '213' AND `action_type` = '10'; -- STATE_READYRIFLE
UPDATE `smart_scripts` SET `action_param3` = '233' WHERE `action_param3` = '467' AND `action_type` = '10'; -- STATE_WORK_MINING
UPDATE `smart_scripts` SET `action_param3` = '234' WHERE `action_param3` = '466' AND `action_type` = '10'; -- STATE_WORK_CHOPWOOD
UPDATE `smart_scripts` SET `action_param3` = '253' WHERE `action_param3` = '021' AND `action_type` = '10'; -- STATE_APPLAUD
UPDATE `smart_scripts` SET `action_param3` = '333' WHERE `action_param3` IN ('036', '045') AND `action_type` = '10'; -- STATE_READY1H
UPDATE `smart_scripts` SET `action_param3` = '375' WHERE `action_param3` = '037' AND `action_type` = '10'; -- STATE_READY2H
UPDATE `smart_scripts` SET `action_param3` = '376' WHERE `action_param3` = '048' AND `action_type` = '10'; -- STATE_READYBOW
UPDATE `smart_scripts` SET `action_param3` = '378' WHERE `action_param3` = '001' AND `action_type` = '10';
UPDATE `smart_scripts` SET `action_param3` = '379' WHERE `action_param3` = '380' AND `action_type` = '10'; -- STATE_FISHING
UPDATE `smart_scripts` SET `action_param3` = '392' WHERE `action_param3` = '011' AND `action_type` = '10'; -- STATE_LAUGH
UPDATE `smart_scripts` SET `action_param3` = '400' WHERE `action_param3` = '401' AND `action_type` = '10'; -- STATE_DANCESPECIAL
UPDATE `smart_scripts` SET `action_param3` = '416' WHERE `action_param3` = '402' AND `action_type` = '10'; -- STATE_CUSTOM_SPELL_01
UPDATE `smart_scripts` SET `action_param3` = '417' WHERE `action_param3` = '403' AND `action_type` = '10'; -- STATE_CUSTOM_SPELL_02
UPDATE `smart_scripts` SET `action_param3` = '418' WHERE `action_param3` = '007' AND `action_type` = '10'; -- STATE_EAT
UPDATE `smart_scripts` SET `action_param3` = '419' WHERE `action_param3` = '405' AND `action_type` = '10'; -- STATE_CUSTOM_SPELL_04
UPDATE `smart_scripts` SET `action_param3` = '420' WHERE `action_param3` = '404' AND `action_type` = '10'; -- STATE_CUSTOM_SPELL_03
UPDATE `smart_scripts` SET `action_param3` = '421' WHERE `action_param3` = '406' AND `action_type` = '10'; -- STATE_CUSTOM_SPELL_05
UPDATE `smart_scripts` SET `action_param3` = '428' WHERE `action_param3` = '381' AND `action_type` = '10'; -- STATE_LOOT
UPDATE `smart_scripts` SET `action_param3` = '451' WHERE `action_param3` = '477' AND `action_type` = '10'; -- STATE_SPECIALUNARMED
DELETE FROM `smart_scripts` WHERE `action_param3` IN ('014', '020', '393') AND `action_type` = '10';
UPDATE `smart_scripts` SET `event_param1` = '010' WHERE `event_param1` = '094' AND `event_type` = '22'; -- STATE_DANCE
UPDATE `smart_scripts` SET `event_param1` = '027' WHERE `event_param1` = '044' AND `event_type` = '22'; -- STATE_READYUNARMED
UPDATE `smart_scripts` SET `event_param1` = '029' WHERE `event_param1` = '025' AND `event_type` = '22'; -- STATE_POINT(DNR)
UPDATE `smart_scripts` SET `event_param1` = '064' WHERE `event_param1` = '462' AND `event_type` = '22'; -- STATE_STUN
UPDATE `smart_scripts` SET `event_param1` = '068' WHERE `event_param1` = '016' AND `event_type` = '22'; -- STATE_KNEEL
UPDATE `smart_scripts` SET `event_param1` = '069' WHERE `event_param1` = '432' AND `event_type` = '22'; -- STATE_USESTANDING
UPDATE `smart_scripts` SET `event_param1` = '193' WHERE `event_param1` = '050' AND `event_type` = '22'; -- STATE_SPELLPRECAST
UPDATE `smart_scripts` SET `event_param1` = '214' WHERE `event_param1` = '213' AND `event_type` = '22'; -- STATE_READYRIFLE
UPDATE `smart_scripts` SET `event_param1` = '233' WHERE `event_param1` = '467' AND `event_type` = '22'; -- STATE_WORK_MINING
UPDATE `smart_scripts` SET `event_param1` = '234' WHERE `event_param1` = '466' AND `event_type` = '22'; -- STATE_WORK_CHOPWOOD
UPDATE `smart_scripts` SET `event_param1` = '253' WHERE `event_param1` = '021' AND `event_type` = '22'; -- STATE_APPLAUD
UPDATE `smart_scripts` SET `event_param1` = '333' WHERE `event_param1` IN ('036', '045') AND `event_type` = '22'; -- STATE_READY1H
UPDATE `smart_scripts` SET `event_param1` = '375' WHERE `event_param1` = '037' AND `event_type` = '22'; -- STATE_READY2H
UPDATE `smart_scripts` SET `event_param1` = '376' WHERE `event_param1` = '048' AND `event_type` = '22'; -- STATE_READYBOW
UPDATE `smart_scripts` SET `event_param1` = '378' WHERE `event_param1` = '001' AND `event_type` = '22';
UPDATE `smart_scripts` SET `event_param1` = '379' WHERE `event_param1` = '380' AND `event_type` = '22'; -- STATE_FISHING
UPDATE `smart_scripts` SET `event_param1` = '392' WHERE `event_param1` = '011' AND `event_type` = '22'; -- STATE_LAUGH
UPDATE `smart_scripts` SET `event_param1` = '400' WHERE `event_param1` = '401' AND `event_type` = '22'; -- STATE_DANCESPECIAL
UPDATE `smart_scripts` SET `event_param1` = '416' WHERE `event_param1` = '402' AND `event_type` = '22'; -- STATE_CUSTOM_SPELL_01
UPDATE `smart_scripts` SET `event_param1` = '417' WHERE `event_param1` = '403' AND `event_type` = '22'; -- STATE_CUSTOM_SPELL_02
UPDATE `smart_scripts` SET `event_param1` = '418' WHERE `event_param1` = '007' AND `event_type` = '22'; -- STATE_EAT
UPDATE `smart_scripts` SET `event_param1` = '419' WHERE `event_param1` = '405' AND `event_type` = '22'; -- STATE_CUSTOM_SPELL_04
UPDATE `smart_scripts` SET `event_param1` = '420' WHERE `event_param1` = '404' AND `event_type` = '22'; -- STATE_CUSTOM_SPELL_03
UPDATE `smart_scripts` SET `event_param1` = '421' WHERE `event_param1` = '406' AND `event_type` = '22'; -- STATE_CUSTOM_SPELL_05
UPDATE `smart_scripts` SET `event_param1` = '428' WHERE `event_param1` = '381' AND `event_type` = '22'; -- STATE_LOOT
UPDATE `smart_scripts` SET `event_param1` = '451' WHERE `event_param1` = '477' AND `event_type` = '22'; -- STATE_SPECIALUNARMED
DELETE FROM `smart_scripts` WHERE `event_param1` IN ('014', '020', '393') AND `event_type` = '22';

UPDATE `creature_ai_scripts` SET `action1_param1` = '010' WHERE `action1_param1` = '094' AND `action1_type` IN ('5', '17'); -- STATE_DANCE
UPDATE `creature_ai_scripts` SET `action1_param1` = '027' WHERE `action1_param1` = '044' AND `action1_type` IN ('5', '17'); -- STATE_READYUNARMED
UPDATE `creature_ai_scripts` SET `action1_param1` = '029' WHERE `action1_param1` = '025' AND `action1_type` IN ('5', '17'); -- STATE_POINT(DNR)
UPDATE `creature_ai_scripts` SET `action1_param1` = '064' WHERE `action1_param1` = '462' AND `action1_type` IN ('5', '17'); -- STATE_STUN
UPDATE `creature_ai_scripts` SET `action1_param1` = '068' WHERE `action1_param1` = '016' AND `action1_type` IN ('5', '17'); -- STATE_KNEEL
UPDATE `creature_ai_scripts` SET `action1_param1` = '069' WHERE `action1_param1` = '432' AND `action1_type` IN ('5', '17'); -- STATE_USESTANDING
UPDATE `creature_ai_scripts` SET `action1_param1` = '193' WHERE `action1_param1` = '050' AND `action1_type` IN ('5', '17'); -- STATE_SPELLPRECAST
UPDATE `creature_ai_scripts` SET `action1_param1` = '214' WHERE `action1_param1` = '213' AND `action1_type` IN ('5', '17'); -- STATE_READYRIFLE
UPDATE `creature_ai_scripts` SET `action1_param1` = '233' WHERE `action1_param1` = '467' AND `action1_type` IN ('5', '17'); -- STATE_WORK_MINING
UPDATE `creature_ai_scripts` SET `action1_param1` = '234' WHERE `action1_param1` = '466' AND `action1_type` IN ('5', '17'); -- STATE_WORK_CHOPWOOD
UPDATE `creature_ai_scripts` SET `action1_param1` = '253' WHERE `action1_param1` = '021' AND `action1_type` IN ('5', '17'); -- STATE_APPLAUD
UPDATE `creature_ai_scripts` SET `action1_param1` = '333' WHERE `action1_param1` IN ('036', '045') AND `action1_type` IN ('5', '17'); -- STATE_READY1H
UPDATE `creature_ai_scripts` SET `action1_param1` = '375' WHERE `action1_param1` = '037' AND `action1_type` IN ('5', '17'); -- STATE_READY2H
UPDATE `creature_ai_scripts` SET `action1_param1` = '376' WHERE `action1_param1` = '048' AND `action1_type` IN ('5', '17'); -- STATE_READYBOW
UPDATE `creature_ai_scripts` SET `action1_param1` = '378' WHERE `action1_param1` = '001' AND `action1_type` IN ('5', '17');
UPDATE `creature_ai_scripts` SET `action1_param1` = '379' WHERE `action1_param1` = '380' AND `action1_type` IN ('5', '17'); -- STATE_FISHING
UPDATE `creature_ai_scripts` SET `action1_param1` = '392' WHERE `action1_param1` = '011' AND `action1_type` IN ('5', '17'); -- STATE_LAUGH
UPDATE `creature_ai_scripts` SET `action1_param1` = '400' WHERE `action1_param1` = '401' AND `action1_type` IN ('5', '17'); -- STATE_DANCESPECIAL
UPDATE `creature_ai_scripts` SET `action1_param1` = '416' WHERE `action1_param1` = '402' AND `action1_type` IN ('5', '17'); -- STATE_CUSTOM_SPELL_01
UPDATE `creature_ai_scripts` SET `action1_param1` = '417' WHERE `action1_param1` = '403' AND `action1_type` IN ('5', '17'); -- STATE_CUSTOM_SPELL_02
UPDATE `creature_ai_scripts` SET `action1_param1` = '418' WHERE `action1_param1` = '007' AND `action1_type` IN ('5', '17'); -- STATE_EAT
UPDATE `creature_ai_scripts` SET `action1_param1` = '419' WHERE `action1_param1` = '405' AND `action1_type` IN ('5', '17'); -- STATE_CUSTOM_SPELL_04
UPDATE `creature_ai_scripts` SET `action1_param1` = '420' WHERE `action1_param1` = '404' AND `action1_type` IN ('5', '17'); -- STATE_CUSTOM_SPELL_03
UPDATE `creature_ai_scripts` SET `action1_param1` = '421' WHERE `action1_param1` = '406' AND `action1_type` IN ('5', '17'); -- STATE_CUSTOM_SPELL_05
UPDATE `creature_ai_scripts` SET `action1_param1` = '428' WHERE `action1_param1` = '381' AND `action1_type` IN ('5', '17'); -- STATE_LOOT
UPDATE `creature_ai_scripts` SET `action1_param1` = '451' WHERE `action1_param1` = '477' AND `action1_type` IN ('5', '17'); -- STATE_SPECIALUNARMED
DELETE FROM `creature_ai_scripts` WHERE `action1_param1` IN ('014', '020', '393') AND `action1_type` IN ('5', '17');

UPDATE `creature_ai_scripts` SET `action2_param1` = '010' WHERE `action2_param1` = '094' AND `action2_type` IN ('5', '17'); -- STATE_DANCE
UPDATE `creature_ai_scripts` SET `action2_param1` = '027' WHERE `action2_param1` = '044' AND `action2_type` IN ('5', '17'); -- STATE_READYUNARMED
UPDATE `creature_ai_scripts` SET `action2_param1` = '029' WHERE `action2_param1` = '025' AND `action2_type` IN ('5', '17'); -- STATE_POINT(DNR)
UPDATE `creature_ai_scripts` SET `action2_param1` = '064' WHERE `action2_param1` = '462' AND `action2_type` IN ('5', '17'); -- STATE_STUN
UPDATE `creature_ai_scripts` SET `action2_param1` = '068' WHERE `action2_param1` = '016' AND `action2_type` IN ('5', '17'); -- STATE_KNEEL
UPDATE `creature_ai_scripts` SET `action2_param1` = '069' WHERE `action2_param1` = '432' AND `action2_type` IN ('5', '17'); -- STATE_USESTANDING
UPDATE `creature_ai_scripts` SET `action2_param1` = '193' WHERE `action2_param1` = '050' AND `action2_type` IN ('5', '17'); -- STATE_SPELLPRECAST
UPDATE `creature_ai_scripts` SET `action2_param1` = '214' WHERE `action2_param1` = '213' AND `action2_type` IN ('5', '17'); -- STATE_READYRIFLE
UPDATE `creature_ai_scripts` SET `action2_param1` = '233' WHERE `action2_param1` = '467' AND `action2_type` IN ('5', '17'); -- STATE_WORK_MINING
UPDATE `creature_ai_scripts` SET `action2_param1` = '234' WHERE `action2_param1` = '466' AND `action2_type` IN ('5', '17'); -- STATE_WORK_CHOPWOOD
UPDATE `creature_ai_scripts` SET `action2_param1` = '253' WHERE `action2_param1` = '021' AND `action2_type` IN ('5', '17'); -- STATE_APPLAUD
UPDATE `creature_ai_scripts` SET `action2_param1` = '333' WHERE `action2_param1` IN ('036', '045') AND `action2_type` IN ('5', '17'); -- STATE_READY1H
UPDATE `creature_ai_scripts` SET `action2_param1` = '375' WHERE `action2_param1` = '037' AND `action2_type` IN ('5', '17'); -- STATE_READY2H
UPDATE `creature_ai_scripts` SET `action2_param1` = '376' WHERE `action2_param1` = '048' AND `action2_type` IN ('5', '17'); -- STATE_READYBOW
UPDATE `creature_ai_scripts` SET `action2_param1` = '378' WHERE `action2_param1` = '001' AND `action2_type` IN ('5', '17');
UPDATE `creature_ai_scripts` SET `action2_param1` = '379' WHERE `action2_param1` = '380' AND `action2_type` IN ('5', '17'); -- STATE_FISHING
UPDATE `creature_ai_scripts` SET `action2_param1` = '392' WHERE `action2_param1` = '011' AND `action2_type` IN ('5', '17'); -- STATE_LAUGH
UPDATE `creature_ai_scripts` SET `action2_param1` = '400' WHERE `action2_param1` = '401' AND `action2_type` IN ('5', '17'); -- STATE_DANCESPECIAL
UPDATE `creature_ai_scripts` SET `action2_param1` = '416' WHERE `action2_param1` = '402' AND `action2_type` IN ('5', '17'); -- STATE_CUSTOM_SPELL_01
UPDATE `creature_ai_scripts` SET `action2_param1` = '417' WHERE `action2_param1` = '403' AND `action2_type` IN ('5', '17'); -- STATE_CUSTOM_SPELL_02
UPDATE `creature_ai_scripts` SET `action2_param1` = '418' WHERE `action2_param1` = '007' AND `action2_type` IN ('5', '17'); -- STATE_EAT
UPDATE `creature_ai_scripts` SET `action2_param1` = '419' WHERE `action2_param1` = '405' AND `action2_type` IN ('5', '17'); -- STATE_CUSTOM_SPELL_04
UPDATE `creature_ai_scripts` SET `action2_param1` = '420' WHERE `action2_param1` = '404' AND `action2_type` IN ('5', '17'); -- STATE_CUSTOM_SPELL_03
UPDATE `creature_ai_scripts` SET `action2_param1` = '421' WHERE `action2_param1` = '406' AND `action2_type` IN ('5', '17'); -- STATE_CUSTOM_SPELL_05
UPDATE `creature_ai_scripts` SET `action2_param1` = '428' WHERE `action2_param1` = '381' AND `action2_type` IN ('5', '17'); -- STATE_LOOT
UPDATE `creature_ai_scripts` SET `action2_param1` = '451' WHERE `action2_param1` = '477' AND `action2_type` IN ('5', '17'); -- STATE_SPECIALUNARMED
DELETE FROM `creature_ai_scripts` WHERE `action2_param1` IN ('014', '020', '393') AND `action2_type` IN ('5', '17');

UPDATE `creature_ai_scripts` SET `action3_param1` = '010' WHERE `action3_param1` = '094' AND `action3_type` IN ('5', '17'); -- STATE_DANCE
UPDATE `creature_ai_scripts` SET `action3_param1` = '027' WHERE `action3_param1` = '044' AND `action3_type` IN ('5', '17'); -- STATE_READYUNARMED
UPDATE `creature_ai_scripts` SET `action3_param1` = '029' WHERE `action3_param1` = '025' AND `action3_type` IN ('5', '17'); -- STATE_POINT(DNR)
UPDATE `creature_ai_scripts` SET `action3_param1` = '064' WHERE `action3_param1` = '462' AND `action3_type` IN ('5', '17'); -- STATE_STUN
UPDATE `creature_ai_scripts` SET `action3_param1` = '068' WHERE `action3_param1` = '016' AND `action3_type` IN ('5', '17'); -- STATE_KNEEL
UPDATE `creature_ai_scripts` SET `action3_param1` = '069' WHERE `action3_param1` = '432' AND `action3_type` IN ('5', '17'); -- STATE_USESTANDING
UPDATE `creature_ai_scripts` SET `action3_param1` = '193' WHERE `action3_param1` = '050' AND `action3_type` IN ('5', '17'); -- STATE_SPELLPRECAST
UPDATE `creature_ai_scripts` SET `action3_param1` = '214' WHERE `action3_param1` = '213' AND `action3_type` IN ('5', '17'); -- STATE_READYRIFLE
UPDATE `creature_ai_scripts` SET `action3_param1` = '233' WHERE `action3_param1` = '467' AND `action3_type` IN ('5', '17'); -- STATE_WORK_MINING
UPDATE `creature_ai_scripts` SET `action3_param1` = '234' WHERE `action3_param1` = '466' AND `action3_type` IN ('5', '17'); -- STATE_WORK_CHOPWOOD
UPDATE `creature_ai_scripts` SET `action3_param1` = '253' WHERE `action3_param1` = '021' AND `action3_type` IN ('5', '17'); -- STATE_APPLAUD
UPDATE `creature_ai_scripts` SET `action3_param1` = '333' WHERE `action3_param1` IN ('036', '045') AND `action3_type` IN ('5', '17'); -- STATE_READY1H
UPDATE `creature_ai_scripts` SET `action3_param1` = '375' WHERE `action3_param1` = '037' AND `action3_type` IN ('5', '17'); -- STATE_READY2H
UPDATE `creature_ai_scripts` SET `action3_param1` = '376' WHERE `action3_param1` = '048' AND `action3_type` IN ('5', '17'); -- STATE_READYBOW
UPDATE `creature_ai_scripts` SET `action3_param1` = '378' WHERE `action3_param1` = '001' AND `action3_type` IN ('5', '17');
UPDATE `creature_ai_scripts` SET `action3_param1` = '379' WHERE `action3_param1` = '380' AND `action3_type` IN ('5', '17'); -- STATE_FISHING
UPDATE `creature_ai_scripts` SET `action3_param1` = '392' WHERE `action3_param1` = '011' AND `action3_type` IN ('5', '17'); -- STATE_LAUGH
UPDATE `creature_ai_scripts` SET `action3_param1` = '400' WHERE `action3_param1` = '401' AND `action3_type` IN ('5', '17'); -- STATE_DANCESPECIAL
UPDATE `creature_ai_scripts` SET `action3_param1` = '416' WHERE `action3_param1` = '402' AND `action3_type` IN ('5', '17'); -- STATE_CUSTOM_SPELL_01
UPDATE `creature_ai_scripts` SET `action3_param1` = '417' WHERE `action3_param1` = '403' AND `action3_type` IN ('5', '17'); -- STATE_CUSTOM_SPELL_02
UPDATE `creature_ai_scripts` SET `action3_param1` = '418' WHERE `action3_param1` = '007' AND `action3_type` IN ('5', '17'); -- STATE_EAT
UPDATE `creature_ai_scripts` SET `action3_param1` = '419' WHERE `action3_param1` = '405' AND `action3_type` IN ('5', '17'); -- STATE_CUSTOM_SPELL_04
UPDATE `creature_ai_scripts` SET `action3_param1` = '420' WHERE `action3_param1` = '404' AND `action3_type` IN ('5', '17'); -- STATE_CUSTOM_SPELL_03
UPDATE `creature_ai_scripts` SET `action3_param1` = '421' WHERE `action3_param1` = '406' AND `action3_type` IN ('5', '17'); -- STATE_CUSTOM_SPELL_05
UPDATE `creature_ai_scripts` SET `action3_param1` = '428' WHERE `action3_param1` = '381' AND `action3_type` IN ('5', '17'); -- STATE_LOOT
UPDATE `creature_ai_scripts` SET `action3_param1` = '451' WHERE `action3_param1` = '477' AND `action3_type` IN ('5', '17'); -- STATE_SPECIALUNARMED
DELETE FROM `creature_ai_scripts` WHERE `action3_param1` IN ('014', '020', '393') AND `action3_type` IN ('5', '17');

UPDATE `creature_ai_scripts` SET `action1_param1` = '010' WHERE `action1_param1` = '094' AND `action1_type` = '10'; -- STATE_DANCE
UPDATE `creature_ai_scripts` SET `action1_param1` = '027' WHERE `action1_param1` = '044' AND `action1_type` = '10'; -- STATE_READYUNARMED
UPDATE `creature_ai_scripts` SET `action1_param1` = '029' WHERE `action1_param1` = '025' AND `action1_type` = '10'; -- STATE_POINT(DNR)
UPDATE `creature_ai_scripts` SET `action1_param1` = '064' WHERE `action1_param1` = '462' AND `action1_type` = '10'; -- STATE_STUN
UPDATE `creature_ai_scripts` SET `action1_param1` = '068' WHERE `action1_param1` = '016' AND `action1_type` = '10'; -- STATE_KNEEL
UPDATE `creature_ai_scripts` SET `action1_param1` = '069' WHERE `action1_param1` = '432' AND `action1_type` = '10'; -- STATE_USESTANDING
UPDATE `creature_ai_scripts` SET `action1_param1` = '193' WHERE `action1_param1` = '050' AND `action1_type` = '10'; -- STATE_SPELLPRECAST
UPDATE `creature_ai_scripts` SET `action1_param1` = '214' WHERE `action1_param1` = '213' AND `action1_type` = '10'; -- STATE_READYRIFLE
UPDATE `creature_ai_scripts` SET `action1_param1` = '233' WHERE `action1_param1` = '467' AND `action1_type` = '10'; -- STATE_WORK_MINING
UPDATE `creature_ai_scripts` SET `action1_param1` = '234' WHERE `action1_param1` = '466' AND `action1_type` = '10'; -- STATE_WORK_CHOPWOOD
UPDATE `creature_ai_scripts` SET `action1_param1` = '253' WHERE `action1_param1` = '021' AND `action1_type` = '10'; -- STATE_APPLAUD
UPDATE `creature_ai_scripts` SET `action1_param1` = '333' WHERE `action1_param1` IN ('036', '045') AND `action1_type` = '10'; -- STATE_READY1H
UPDATE `creature_ai_scripts` SET `action1_param1` = '375' WHERE `action1_param1` = '037' AND `action1_type` = '10'; -- STATE_READY2H
UPDATE `creature_ai_scripts` SET `action1_param1` = '376' WHERE `action1_param1` = '048' AND `action1_type` = '10'; -- STATE_READYBOW
UPDATE `creature_ai_scripts` SET `action1_param1` = '378' WHERE `action1_param1` = '001' AND `action1_type` = '10';
UPDATE `creature_ai_scripts` SET `action1_param1` = '379' WHERE `action1_param1` = '380' AND `action1_type` = '10'; -- STATE_FISHING
UPDATE `creature_ai_scripts` SET `action1_param1` = '392' WHERE `action1_param1` = '011' AND `action1_type` = '10'; -- STATE_LAUGH
UPDATE `creature_ai_scripts` SET `action1_param1` = '400' WHERE `action1_param1` = '401' AND `action1_type` = '10'; -- STATE_DANCESPECIAL
UPDATE `creature_ai_scripts` SET `action1_param1` = '416' WHERE `action1_param1` = '402' AND `action1_type` = '10'; -- STATE_CUSTOM_SPELL_01
UPDATE `creature_ai_scripts` SET `action1_param1` = '417' WHERE `action1_param1` = '403' AND `action1_type` = '10'; -- STATE_CUSTOM_SPELL_02
UPDATE `creature_ai_scripts` SET `action1_param1` = '418' WHERE `action1_param1` = '007' AND `action1_type` = '10'; -- STATE_EAT
UPDATE `creature_ai_scripts` SET `action1_param1` = '419' WHERE `action1_param1` = '405' AND `action1_type` = '10'; -- STATE_CUSTOM_SPELL_04
UPDATE `creature_ai_scripts` SET `action1_param1` = '420' WHERE `action1_param1` = '404' AND `action1_type` = '10'; -- STATE_CUSTOM_SPELL_03
UPDATE `creature_ai_scripts` SET `action1_param1` = '421' WHERE `action1_param1` = '406' AND `action1_type` = '10'; -- STATE_CUSTOM_SPELL_05
UPDATE `creature_ai_scripts` SET `action1_param1` = '428' WHERE `action1_param1` = '381' AND `action1_type` = '10'; -- STATE_LOOT
UPDATE `creature_ai_scripts` SET `action1_param1` = '451' WHERE `action1_param1` = '477' AND `action1_type` = '10'; -- STATE_SPECIALUNARMED
DELETE FROM `creature_ai_scripts` WHERE `action1_param1` IN ('014', '020', '393') AND `action1_type` = '10';
UPDATE `creature_ai_scripts` SET `action1_param2` = '010' WHERE `action1_param2` = '094' AND `action1_type` = '10'; -- STATE_DANCE
UPDATE `creature_ai_scripts` SET `action1_param2` = '027' WHERE `action1_param2` = '044' AND `action1_type` = '10'; -- STATE_READYUNARMED
UPDATE `creature_ai_scripts` SET `action1_param2` = '029' WHERE `action1_param2` = '025' AND `action1_type` = '10'; -- STATE_POINT(DNR)
UPDATE `creature_ai_scripts` SET `action1_param2` = '064' WHERE `action1_param2` = '462' AND `action1_type` = '10'; -- STATE_STUN
UPDATE `creature_ai_scripts` SET `action1_param2` = '068' WHERE `action1_param2` = '016' AND `action1_type` = '10'; -- STATE_KNEEL
UPDATE `creature_ai_scripts` SET `action1_param2` = '069' WHERE `action1_param2` = '432' AND `action1_type` = '10'; -- STATE_USESTANDING
UPDATE `creature_ai_scripts` SET `action1_param2` = '193' WHERE `action1_param2` = '050' AND `action1_type` = '10'; -- STATE_SPELLPRECAST
UPDATE `creature_ai_scripts` SET `action1_param2` = '214' WHERE `action1_param2` = '213' AND `action1_type` = '10'; -- STATE_READYRIFLE
UPDATE `creature_ai_scripts` SET `action1_param2` = '233' WHERE `action1_param2` = '467' AND `action1_type` = '10'; -- STATE_WORK_MINING
UPDATE `creature_ai_scripts` SET `action1_param2` = '234' WHERE `action1_param2` = '466' AND `action1_type` = '10'; -- STATE_WORK_CHOPWOOD
UPDATE `creature_ai_scripts` SET `action1_param2` = '253' WHERE `action1_param2` = '021' AND `action1_type` = '10'; -- STATE_APPLAUD
UPDATE `creature_ai_scripts` SET `action1_param2` = '333' WHERE `action1_param2` IN ('036', '045') AND `action1_type` = '10'; -- STATE_READY1H
UPDATE `creature_ai_scripts` SET `action1_param2` = '375' WHERE `action1_param2` = '037' AND `action1_type` = '10'; -- STATE_READY2H
UPDATE `creature_ai_scripts` SET `action1_param2` = '376' WHERE `action1_param2` = '048' AND `action1_type` = '10'; -- STATE_READYBOW
UPDATE `creature_ai_scripts` SET `action1_param2` = '378' WHERE `action1_param2` = '001' AND `action1_type` = '10';
UPDATE `creature_ai_scripts` SET `action1_param2` = '379' WHERE `action1_param2` = '380' AND `action1_type` = '10'; -- STATE_FISHING
UPDATE `creature_ai_scripts` SET `action1_param2` = '392' WHERE `action1_param2` = '011' AND `action1_type` = '10'; -- STATE_LAUGH
UPDATE `creature_ai_scripts` SET `action1_param2` = '400' WHERE `action1_param2` = '401' AND `action1_type` = '10'; -- STATE_DANCESPECIAL
UPDATE `creature_ai_scripts` SET `action1_param2` = '416' WHERE `action1_param2` = '402' AND `action1_type` = '10'; -- STATE_CUSTOM_SPELL_01
UPDATE `creature_ai_scripts` SET `action1_param2` = '417' WHERE `action1_param2` = '403' AND `action1_type` = '10'; -- STATE_CUSTOM_SPELL_02
UPDATE `creature_ai_scripts` SET `action1_param2` = '418' WHERE `action1_param2` = '007' AND `action1_type` = '10'; -- STATE_EAT
UPDATE `creature_ai_scripts` SET `action1_param2` = '419' WHERE `action1_param2` = '405' AND `action1_type` = '10'; -- STATE_CUSTOM_SPELL_04
UPDATE `creature_ai_scripts` SET `action1_param2` = '420' WHERE `action1_param2` = '404' AND `action1_type` = '10'; -- STATE_CUSTOM_SPELL_03
UPDATE `creature_ai_scripts` SET `action1_param2` = '421' WHERE `action1_param2` = '406' AND `action1_type` = '10'; -- STATE_CUSTOM_SPELL_05
UPDATE `creature_ai_scripts` SET `action1_param2` = '428' WHERE `action1_param2` = '381' AND `action1_type` = '10'; -- STATE_LOOT
UPDATE `creature_ai_scripts` SET `action1_param2` = '451' WHERE `action1_param2` = '477' AND `action1_type` = '10'; -- STATE_SPECIALUNARMED
DELETE FROM `creature_ai_scripts` WHERE `action1_param2` IN ('014', '020', '393') AND `action1_type` = '10';
UPDATE `creature_ai_scripts` SET `action1_param3` = '010' WHERE `action1_param3` = '094' AND `action1_type` = '10'; -- STATE_DANCE
UPDATE `creature_ai_scripts` SET `action1_param3` = '027' WHERE `action1_param3` = '044' AND `action1_type` = '10'; -- STATE_READYUNARMED
UPDATE `creature_ai_scripts` SET `action1_param3` = '029' WHERE `action1_param3` = '025' AND `action1_type` = '10'; -- STATE_POINT(DNR)
UPDATE `creature_ai_scripts` SET `action1_param3` = '064' WHERE `action1_param3` = '462' AND `action1_type` = '10'; -- STATE_STUN
UPDATE `creature_ai_scripts` SET `action1_param3` = '068' WHERE `action1_param3` = '016' AND `action1_type` = '10'; -- STATE_KNEEL
UPDATE `creature_ai_scripts` SET `action1_param3` = '069' WHERE `action1_param3` = '432' AND `action1_type` = '10'; -- STATE_USESTANDING
UPDATE `creature_ai_scripts` SET `action1_param3` = '193' WHERE `action1_param3` = '050' AND `action1_type` = '10'; -- STATE_SPELLPRECAST
UPDATE `creature_ai_scripts` SET `action1_param3` = '214' WHERE `action1_param3` = '213' AND `action1_type` = '10'; -- STATE_READYRIFLE
UPDATE `creature_ai_scripts` SET `action1_param3` = '233' WHERE `action1_param3` = '467' AND `action1_type` = '10'; -- STATE_WORK_MINING
UPDATE `creature_ai_scripts` SET `action1_param3` = '234' WHERE `action1_param3` = '466' AND `action1_type` = '10'; -- STATE_WORK_CHOPWOOD
UPDATE `creature_ai_scripts` SET `action1_param3` = '253' WHERE `action1_param3` = '021' AND `action1_type` = '10'; -- STATE_APPLAUD
UPDATE `creature_ai_scripts` SET `action1_param3` = '333' WHERE `action1_param3` IN ('036', '045') AND `action1_type` = '10'; -- STATE_READY1H
UPDATE `creature_ai_scripts` SET `action1_param3` = '375' WHERE `action1_param3` = '037' AND `action1_type` = '10'; -- STATE_READY2H
UPDATE `creature_ai_scripts` SET `action1_param3` = '376' WHERE `action1_param3` = '048' AND `action1_type` = '10'; -- STATE_READYBOW
UPDATE `creature_ai_scripts` SET `action1_param3` = '378' WHERE `action1_param3` = '001' AND `action1_type` = '10';
UPDATE `creature_ai_scripts` SET `action1_param3` = '379' WHERE `action1_param3` = '380' AND `action1_type` = '10'; -- STATE_FISHING
UPDATE `creature_ai_scripts` SET `action1_param3` = '392' WHERE `action1_param3` = '011' AND `action1_type` = '10'; -- STATE_LAUGH
UPDATE `creature_ai_scripts` SET `action1_param3` = '400' WHERE `action1_param3` = '401' AND `action1_type` = '10'; -- STATE_DANCESPECIAL
UPDATE `creature_ai_scripts` SET `action1_param3` = '416' WHERE `action1_param3` = '402' AND `action1_type` = '10'; -- STATE_CUSTOM_SPELL_01
UPDATE `creature_ai_scripts` SET `action1_param3` = '417' WHERE `action1_param3` = '403' AND `action1_type` = '10'; -- STATE_CUSTOM_SPELL_02
UPDATE `creature_ai_scripts` SET `action1_param3` = '418' WHERE `action1_param3` = '007' AND `action1_type` = '10'; -- STATE_EAT
UPDATE `creature_ai_scripts` SET `action1_param3` = '419' WHERE `action1_param3` = '405' AND `action1_type` = '10'; -- STATE_CUSTOM_SPELL_04
UPDATE `creature_ai_scripts` SET `action1_param3` = '420' WHERE `action1_param3` = '404' AND `action1_type` = '10'; -- STATE_CUSTOM_SPELL_03
UPDATE `creature_ai_scripts` SET `action1_param3` = '421' WHERE `action1_param3` = '406' AND `action1_type` = '10'; -- STATE_CUSTOM_SPELL_05
UPDATE `creature_ai_scripts` SET `action1_param3` = '428' WHERE `action1_param3` = '381' AND `action1_type` = '10'; -- STATE_LOOT
UPDATE `creature_ai_scripts` SET `action1_param3` = '451' WHERE `action1_param3` = '477' AND `action1_type` = '10'; -- STATE_SPECIALUNARMED
DELETE FROM `creature_ai_scripts` WHERE `action1_param3` IN ('014', '020', '393') AND `action1_type` = '10';
UPDATE `creature_ai_scripts` SET `action2_param1` = '010' WHERE `action2_param1` = '094' AND `action2_type` = '10'; -- STATE_DANCE
UPDATE `creature_ai_scripts` SET `action2_param1` = '027' WHERE `action2_param1` = '044' AND `action2_type` = '10'; -- STATE_READYUNARMED
UPDATE `creature_ai_scripts` SET `action2_param1` = '029' WHERE `action2_param1` = '025' AND `action2_type` = '10'; -- STATE_POINT(DNR)
UPDATE `creature_ai_scripts` SET `action2_param1` = '064' WHERE `action2_param1` = '462' AND `action2_type` = '10'; -- STATE_STUN
UPDATE `creature_ai_scripts` SET `action2_param1` = '068' WHERE `action2_param1` = '016' AND `action2_type` = '10'; -- STATE_KNEEL
UPDATE `creature_ai_scripts` SET `action2_param1` = '069' WHERE `action2_param1` = '432' AND `action2_type` = '10'; -- STATE_USESTANDING
UPDATE `creature_ai_scripts` SET `action2_param1` = '193' WHERE `action2_param1` = '050' AND `action2_type` = '10'; -- STATE_SPELLPRECAST
UPDATE `creature_ai_scripts` SET `action2_param1` = '214' WHERE `action2_param1` = '213' AND `action2_type` = '10'; -- STATE_READYRIFLE
UPDATE `creature_ai_scripts` SET `action2_param1` = '233' WHERE `action2_param1` = '467' AND `action2_type` = '10'; -- STATE_WORK_MINING
UPDATE `creature_ai_scripts` SET `action2_param1` = '234' WHERE `action2_param1` = '466' AND `action2_type` = '10'; -- STATE_WORK_CHOPWOOD
UPDATE `creature_ai_scripts` SET `action2_param1` = '253' WHERE `action2_param1` = '021' AND `action2_type` = '10'; -- STATE_APPLAUD
UPDATE `creature_ai_scripts` SET `action2_param1` = '333' WHERE `action2_param1` IN ('036', '045') AND `action2_type` = '10'; -- STATE_READY1H
UPDATE `creature_ai_scripts` SET `action2_param1` = '375' WHERE `action2_param1` = '037' AND `action2_type` = '10'; -- STATE_READY2H
UPDATE `creature_ai_scripts` SET `action2_param1` = '376' WHERE `action2_param1` = '048' AND `action2_type` = '10'; -- STATE_READYBOW
UPDATE `creature_ai_scripts` SET `action2_param1` = '378' WHERE `action2_param1` = '001' AND `action2_type` = '10';
UPDATE `creature_ai_scripts` SET `action2_param1` = '379' WHERE `action2_param1` = '380' AND `action2_type` = '10'; -- STATE_FISHING
UPDATE `creature_ai_scripts` SET `action2_param1` = '392' WHERE `action2_param1` = '011' AND `action2_type` = '10'; -- STATE_LAUGH
UPDATE `creature_ai_scripts` SET `action2_param1` = '400' WHERE `action2_param1` = '401' AND `action2_type` = '10'; -- STATE_DANCESPECIAL
UPDATE `creature_ai_scripts` SET `action2_param1` = '416' WHERE `action2_param1` = '402' AND `action2_type` = '10'; -- STATE_CUSTOM_SPELL_01
UPDATE `creature_ai_scripts` SET `action2_param1` = '417' WHERE `action2_param1` = '403' AND `action2_type` = '10'; -- STATE_CUSTOM_SPELL_02
UPDATE `creature_ai_scripts` SET `action2_param1` = '418' WHERE `action2_param1` = '007' AND `action2_type` = '10'; -- STATE_EAT
UPDATE `creature_ai_scripts` SET `action2_param1` = '419' WHERE `action2_param1` = '405' AND `action2_type` = '10'; -- STATE_CUSTOM_SPELL_04
UPDATE `creature_ai_scripts` SET `action2_param1` = '420' WHERE `action2_param1` = '404' AND `action2_type` = '10'; -- STATE_CUSTOM_SPELL_03
UPDATE `creature_ai_scripts` SET `action2_param1` = '421' WHERE `action2_param1` = '406' AND `action2_type` = '10'; -- STATE_CUSTOM_SPELL_05
UPDATE `creature_ai_scripts` SET `action2_param1` = '428' WHERE `action2_param1` = '381' AND `action2_type` = '10'; -- STATE_LOOT
UPDATE `creature_ai_scripts` SET `action2_param1` = '451' WHERE `action2_param1` = '477' AND `action2_type` = '10'; -- STATE_SPECIALUNARMED
DELETE FROM `creature_ai_scripts` WHERE `action2_param1` IN ('014', '020', '393') AND `action2_type` = '10';
UPDATE `creature_ai_scripts` SET `action2_param2` = '010' WHERE `action2_param2` = '094' AND `action2_type` = '10'; -- STATE_DANCE
UPDATE `creature_ai_scripts` SET `action2_param2` = '027' WHERE `action2_param2` = '044' AND `action2_type` = '10'; -- STATE_READYUNARMED
UPDATE `creature_ai_scripts` SET `action2_param2` = '029' WHERE `action2_param2` = '025' AND `action2_type` = '10'; -- STATE_POINT(DNR)
UPDATE `creature_ai_scripts` SET `action2_param2` = '064' WHERE `action2_param2` = '462' AND `action2_type` = '10'; -- STATE_STUN
UPDATE `creature_ai_scripts` SET `action2_param2` = '068' WHERE `action2_param2` = '016' AND `action2_type` = '10'; -- STATE_KNEEL
UPDATE `creature_ai_scripts` SET `action2_param2` = '069' WHERE `action2_param2` = '432' AND `action2_type` = '10'; -- STATE_USESTANDING
UPDATE `creature_ai_scripts` SET `action2_param2` = '193' WHERE `action2_param2` = '050' AND `action2_type` = '10'; -- STATE_SPELLPRECAST
UPDATE `creature_ai_scripts` SET `action2_param2` = '214' WHERE `action2_param2` = '213' AND `action2_type` = '10'; -- STATE_READYRIFLE
UPDATE `creature_ai_scripts` SET `action2_param2` = '233' WHERE `action2_param2` = '467' AND `action2_type` = '10'; -- STATE_WORK_MINING
UPDATE `creature_ai_scripts` SET `action2_param2` = '234' WHERE `action2_param2` = '466' AND `action2_type` = '10'; -- STATE_WORK_CHOPWOOD
UPDATE `creature_ai_scripts` SET `action2_param2` = '253' WHERE `action2_param2` = '021' AND `action2_type` = '10'; -- STATE_APPLAUD
UPDATE `creature_ai_scripts` SET `action2_param2` = '333' WHERE `action2_param2` IN ('036', '045') AND `action2_type` = '10'; -- STATE_READY1H
UPDATE `creature_ai_scripts` SET `action2_param2` = '375' WHERE `action2_param2` = '037' AND `action2_type` = '10'; -- STATE_READY2H
UPDATE `creature_ai_scripts` SET `action2_param2` = '376' WHERE `action2_param2` = '048' AND `action2_type` = '10'; -- STATE_READYBOW
UPDATE `creature_ai_scripts` SET `action2_param2` = '378' WHERE `action2_param2` = '001' AND `action2_type` = '10';
UPDATE `creature_ai_scripts` SET `action2_param2` = '379' WHERE `action2_param2` = '380' AND `action2_type` = '10'; -- STATE_FISHING
UPDATE `creature_ai_scripts` SET `action2_param2` = '392' WHERE `action2_param2` = '011' AND `action2_type` = '10'; -- STATE_LAUGH
UPDATE `creature_ai_scripts` SET `action2_param2` = '400' WHERE `action2_param2` = '401' AND `action2_type` = '10'; -- STATE_DANCESPECIAL
UPDATE `creature_ai_scripts` SET `action2_param2` = '416' WHERE `action2_param2` = '402' AND `action2_type` = '10'; -- STATE_CUSTOM_SPELL_01
UPDATE `creature_ai_scripts` SET `action2_param2` = '417' WHERE `action2_param2` = '403' AND `action2_type` = '10'; -- STATE_CUSTOM_SPELL_02
UPDATE `creature_ai_scripts` SET `action2_param2` = '418' WHERE `action2_param2` = '007' AND `action2_type` = '10'; -- STATE_EAT
UPDATE `creature_ai_scripts` SET `action2_param2` = '419' WHERE `action2_param2` = '405' AND `action2_type` = '10'; -- STATE_CUSTOM_SPELL_04
UPDATE `creature_ai_scripts` SET `action2_param2` = '420' WHERE `action2_param2` = '404' AND `action2_type` = '10'; -- STATE_CUSTOM_SPELL_03
UPDATE `creature_ai_scripts` SET `action2_param2` = '421' WHERE `action2_param2` = '406' AND `action2_type` = '10'; -- STATE_CUSTOM_SPELL_05
UPDATE `creature_ai_scripts` SET `action2_param2` = '428' WHERE `action2_param2` = '381' AND `action2_type` = '10'; -- STATE_LOOT
UPDATE `creature_ai_scripts` SET `action2_param2` = '451' WHERE `action2_param2` = '477' AND `action2_type` = '10'; -- STATE_SPECIALUNARMED
DELETE FROM `creature_ai_scripts` WHERE `action2_param2` IN ('014', '020', '393') AND `action2_type` = '10';
UPDATE `creature_ai_scripts` SET `action2_param3` = '010' WHERE `action2_param3` = '094' AND `action2_type` = '10'; -- STATE_DANCE
UPDATE `creature_ai_scripts` SET `action2_param3` = '027' WHERE `action2_param3` = '044' AND `action2_type` = '10'; -- STATE_READYUNARMED
UPDATE `creature_ai_scripts` SET `action2_param3` = '029' WHERE `action2_param3` = '025' AND `action2_type` = '10'; -- STATE_POINT(DNR)
UPDATE `creature_ai_scripts` SET `action2_param3` = '064' WHERE `action2_param3` = '462' AND `action2_type` = '10'; -- STATE_STUN
UPDATE `creature_ai_scripts` SET `action2_param3` = '068' WHERE `action2_param3` = '016' AND `action2_type` = '10'; -- STATE_KNEEL
UPDATE `creature_ai_scripts` SET `action2_param3` = '069' WHERE `action2_param3` = '432' AND `action2_type` = '10'; -- STATE_USESTANDING
UPDATE `creature_ai_scripts` SET `action2_param3` = '193' WHERE `action2_param3` = '050' AND `action2_type` = '10'; -- STATE_SPELLPRECAST
UPDATE `creature_ai_scripts` SET `action2_param3` = '214' WHERE `action2_param3` = '213' AND `action2_type` = '10'; -- STATE_READYRIFLE
UPDATE `creature_ai_scripts` SET `action2_param3` = '233' WHERE `action2_param3` = '467' AND `action2_type` = '10'; -- STATE_WORK_MINING
UPDATE `creature_ai_scripts` SET `action2_param3` = '234' WHERE `action2_param3` = '466' AND `action2_type` = '10'; -- STATE_WORK_CHOPWOOD
UPDATE `creature_ai_scripts` SET `action2_param3` = '253' WHERE `action2_param3` = '021' AND `action2_type` = '10'; -- STATE_APPLAUD
UPDATE `creature_ai_scripts` SET `action2_param3` = '333' WHERE `action2_param3` IN ('036', '045') AND `action2_type` = '10'; -- STATE_READY1H
UPDATE `creature_ai_scripts` SET `action2_param3` = '375' WHERE `action2_param3` = '037' AND `action2_type` = '10'; -- STATE_READY2H
UPDATE `creature_ai_scripts` SET `action2_param3` = '376' WHERE `action2_param3` = '048' AND `action2_type` = '10'; -- STATE_READYBOW
UPDATE `creature_ai_scripts` SET `action2_param3` = '378' WHERE `action2_param3` = '001' AND `action2_type` = '10';
UPDATE `creature_ai_scripts` SET `action2_param3` = '379' WHERE `action2_param3` = '380' AND `action2_type` = '10'; -- STATE_FISHING
UPDATE `creature_ai_scripts` SET `action2_param3` = '392' WHERE `action2_param3` = '011' AND `action2_type` = '10'; -- STATE_LAUGH
UPDATE `creature_ai_scripts` SET `action2_param3` = '400' WHERE `action2_param3` = '401' AND `action2_type` = '10'; -- STATE_DANCESPECIAL
UPDATE `creature_ai_scripts` SET `action2_param3` = '416' WHERE `action2_param3` = '402' AND `action2_type` = '10'; -- STATE_CUSTOM_SPELL_01
UPDATE `creature_ai_scripts` SET `action2_param3` = '417' WHERE `action2_param3` = '403' AND `action2_type` = '10'; -- STATE_CUSTOM_SPELL_02
UPDATE `creature_ai_scripts` SET `action2_param3` = '418' WHERE `action2_param3` = '007' AND `action2_type` = '10'; -- STATE_EAT
UPDATE `creature_ai_scripts` SET `action2_param3` = '419' WHERE `action2_param3` = '405' AND `action2_type` = '10'; -- STATE_CUSTOM_SPELL_04
UPDATE `creature_ai_scripts` SET `action2_param3` = '420' WHERE `action2_param3` = '404' AND `action2_type` = '10'; -- STATE_CUSTOM_SPELL_03
UPDATE `creature_ai_scripts` SET `action2_param3` = '421' WHERE `action2_param3` = '406' AND `action2_type` = '10'; -- STATE_CUSTOM_SPELL_05
UPDATE `creature_ai_scripts` SET `action2_param3` = '428' WHERE `action2_param3` = '381' AND `action2_type` = '10'; -- STATE_LOOT
UPDATE `creature_ai_scripts` SET `action2_param3` = '451' WHERE `action2_param3` = '477' AND `action2_type` = '10'; -- STATE_SPECIALUNARMED
DELETE FROM `creature_ai_scripts` WHERE `action2_param3` IN ('014', '020', '393') AND `action2_type` = '10';
UPDATE `creature_ai_scripts` SET `action3_param1` = '010' WHERE `action3_param1` = '094' AND `action3_type` = '10'; -- STATE_DANCE
UPDATE `creature_ai_scripts` SET `action3_param1` = '027' WHERE `action3_param1` = '044' AND `action3_type` = '10'; -- STATE_READYUNARMED
UPDATE `creature_ai_scripts` SET `action3_param1` = '029' WHERE `action3_param1` = '025' AND `action3_type` = '10'; -- STATE_POINT(DNR)
UPDATE `creature_ai_scripts` SET `action3_param1` = '064' WHERE `action3_param1` = '462' AND `action3_type` = '10'; -- STATE_STUN
UPDATE `creature_ai_scripts` SET `action3_param1` = '068' WHERE `action3_param1` = '016' AND `action3_type` = '10'; -- STATE_KNEEL
UPDATE `creature_ai_scripts` SET `action3_param1` = '069' WHERE `action3_param1` = '432' AND `action3_type` = '10'; -- STATE_USESTANDING
UPDATE `creature_ai_scripts` SET `action3_param1` = '193' WHERE `action3_param1` = '050' AND `action3_type` = '10'; -- STATE_SPELLPRECAST
UPDATE `creature_ai_scripts` SET `action3_param1` = '214' WHERE `action3_param1` = '213' AND `action3_type` = '10'; -- STATE_READYRIFLE
UPDATE `creature_ai_scripts` SET `action3_param1` = '233' WHERE `action3_param1` = '467' AND `action3_type` = '10'; -- STATE_WORK_MINING
UPDATE `creature_ai_scripts` SET `action3_param1` = '234' WHERE `action3_param1` = '466' AND `action3_type` = '10'; -- STATE_WORK_CHOPWOOD
UPDATE `creature_ai_scripts` SET `action3_param1` = '253' WHERE `action3_param1` = '021' AND `action3_type` = '10'; -- STATE_APPLAUD
UPDATE `creature_ai_scripts` SET `action3_param1` = '333' WHERE `action3_param1` IN ('036', '045') AND `action3_type` = '10'; -- STATE_READY1H
UPDATE `creature_ai_scripts` SET `action3_param1` = '375' WHERE `action3_param1` = '037' AND `action3_type` = '10'; -- STATE_READY2H
UPDATE `creature_ai_scripts` SET `action3_param1` = '376' WHERE `action3_param1` = '048' AND `action3_type` = '10'; -- STATE_READYBOW
UPDATE `creature_ai_scripts` SET `action3_param1` = '378' WHERE `action3_param1` = '001' AND `action3_type` = '10';
UPDATE `creature_ai_scripts` SET `action3_param1` = '379' WHERE `action3_param1` = '380' AND `action3_type` = '10'; -- STATE_FISHING
UPDATE `creature_ai_scripts` SET `action3_param1` = '392' WHERE `action3_param1` = '011' AND `action3_type` = '10'; -- STATE_LAUGH
UPDATE `creature_ai_scripts` SET `action3_param1` = '400' WHERE `action3_param1` = '401' AND `action3_type` = '10'; -- STATE_DANCESPECIAL
UPDATE `creature_ai_scripts` SET `action3_param1` = '416' WHERE `action3_param1` = '402' AND `action3_type` = '10'; -- STATE_CUSTOM_SPELL_01
UPDATE `creature_ai_scripts` SET `action3_param1` = '417' WHERE `action3_param1` = '403' AND `action3_type` = '10'; -- STATE_CUSTOM_SPELL_02
UPDATE `creature_ai_scripts` SET `action3_param1` = '418' WHERE `action3_param1` = '007' AND `action3_type` = '10'; -- STATE_EAT
UPDATE `creature_ai_scripts` SET `action3_param1` = '419' WHERE `action3_param1` = '405' AND `action3_type` = '10'; -- STATE_CUSTOM_SPELL_04
UPDATE `creature_ai_scripts` SET `action3_param1` = '420' WHERE `action3_param1` = '404' AND `action3_type` = '10'; -- STATE_CUSTOM_SPELL_03
UPDATE `creature_ai_scripts` SET `action3_param1` = '421' WHERE `action3_param1` = '406' AND `action3_type` = '10'; -- STATE_CUSTOM_SPELL_05
UPDATE `creature_ai_scripts` SET `action3_param1` = '428' WHERE `action3_param1` = '381' AND `action3_type` = '10'; -- STATE_LOOT
UPDATE `creature_ai_scripts` SET `action3_param1` = '451' WHERE `action3_param1` = '477' AND `action3_type` = '10'; -- STATE_SPECIALUNARMED
DELETE FROM `creature_ai_scripts` WHERE `action3_param1` IN ('014', '020', '393') AND `action3_type` = '10';
UPDATE `creature_ai_scripts` SET `action3_param2` = '010' WHERE `action3_param2` = '094' AND `action3_type` = '10'; -- STATE_DANCE
UPDATE `creature_ai_scripts` SET `action3_param2` = '027' WHERE `action3_param2` = '044' AND `action3_type` = '10'; -- STATE_READYUNARMED
UPDATE `creature_ai_scripts` SET `action3_param2` = '029' WHERE `action3_param2` = '025' AND `action3_type` = '10'; -- STATE_POINT(DNR)
UPDATE `creature_ai_scripts` SET `action3_param2` = '064' WHERE `action3_param2` = '462' AND `action3_type` = '10'; -- STATE_STUN
UPDATE `creature_ai_scripts` SET `action3_param2` = '068' WHERE `action3_param2` = '016' AND `action3_type` = '10'; -- STATE_KNEEL
UPDATE `creature_ai_scripts` SET `action3_param2` = '069' WHERE `action3_param2` = '432' AND `action3_type` = '10'; -- STATE_USESTANDING
UPDATE `creature_ai_scripts` SET `action3_param2` = '193' WHERE `action3_param2` = '050' AND `action3_type` = '10'; -- STATE_SPELLPRECAST
UPDATE `creature_ai_scripts` SET `action3_param2` = '214' WHERE `action3_param2` = '213' AND `action3_type` = '10'; -- STATE_READYRIFLE
UPDATE `creature_ai_scripts` SET `action3_param2` = '233' WHERE `action3_param2` = '467' AND `action3_type` = '10'; -- STATE_WORK_MINING
UPDATE `creature_ai_scripts` SET `action3_param2` = '234' WHERE `action3_param2` = '466' AND `action3_type` = '10'; -- STATE_WORK_CHOPWOOD
UPDATE `creature_ai_scripts` SET `action3_param2` = '253' WHERE `action3_param2` = '021' AND `action3_type` = '10'; -- STATE_APPLAUD
UPDATE `creature_ai_scripts` SET `action3_param2` = '333' WHERE `action3_param2` IN ('036', '045') AND `action3_type` = '10'; -- STATE_READY1H
UPDATE `creature_ai_scripts` SET `action3_param2` = '375' WHERE `action3_param2` = '037' AND `action3_type` = '10'; -- STATE_READY2H
UPDATE `creature_ai_scripts` SET `action3_param2` = '376' WHERE `action3_param2` = '048' AND `action3_type` = '10'; -- STATE_READYBOW
UPDATE `creature_ai_scripts` SET `action3_param2` = '378' WHERE `action3_param2` = '001' AND `action3_type` = '10';
UPDATE `creature_ai_scripts` SET `action3_param2` = '379' WHERE `action3_param2` = '380' AND `action3_type` = '10'; -- STATE_FISHING
UPDATE `creature_ai_scripts` SET `action3_param2` = '392' WHERE `action3_param2` = '011' AND `action3_type` = '10'; -- STATE_LAUGH
UPDATE `creature_ai_scripts` SET `action3_param2` = '400' WHERE `action3_param2` = '401' AND `action3_type` = '10'; -- STATE_DANCESPECIAL
UPDATE `creature_ai_scripts` SET `action3_param2` = '416' WHERE `action3_param2` = '402' AND `action3_type` = '10'; -- STATE_CUSTOM_SPELL_01
UPDATE `creature_ai_scripts` SET `action3_param2` = '417' WHERE `action3_param2` = '403' AND `action3_type` = '10'; -- STATE_CUSTOM_SPELL_02
UPDATE `creature_ai_scripts` SET `action3_param2` = '418' WHERE `action3_param2` = '007' AND `action3_type` = '10'; -- STATE_EAT
UPDATE `creature_ai_scripts` SET `action3_param2` = '419' WHERE `action3_param2` = '405' AND `action3_type` = '10'; -- STATE_CUSTOM_SPELL_04
UPDATE `creature_ai_scripts` SET `action3_param2` = '420' WHERE `action3_param2` = '404' AND `action3_type` = '10'; -- STATE_CUSTOM_SPELL_03
UPDATE `creature_ai_scripts` SET `action3_param2` = '421' WHERE `action3_param2` = '406' AND `action3_type` = '10'; -- STATE_CUSTOM_SPELL_05
UPDATE `creature_ai_scripts` SET `action3_param2` = '428' WHERE `action3_param2` = '381' AND `action3_type` = '10'; -- STATE_LOOT
UPDATE `creature_ai_scripts` SET `action3_param2` = '451' WHERE `action3_param2` = '477' AND `action3_type` = '10'; -- STATE_SPECIALUNARMED
DELETE FROM `creature_ai_scripts` WHERE `action3_param2` IN ('014', '020', '393') AND `action3_type` = '10';
UPDATE `creature_ai_scripts` SET `action3_param3` = '010' WHERE `action3_param3` = '094' AND `action3_type` = '10'; -- STATE_DANCE
UPDATE `creature_ai_scripts` SET `action3_param3` = '027' WHERE `action3_param3` = '044' AND `action3_type` = '10'; -- STATE_READYUNARMED
UPDATE `creature_ai_scripts` SET `action3_param3` = '029' WHERE `action3_param3` = '025' AND `action3_type` = '10'; -- STATE_POINT(DNR)
UPDATE `creature_ai_scripts` SET `action3_param3` = '064' WHERE `action3_param3` = '462' AND `action3_type` = '10'; -- STATE_STUN
UPDATE `creature_ai_scripts` SET `action3_param3` = '068' WHERE `action3_param3` = '016' AND `action3_type` = '10'; -- STATE_KNEEL
UPDATE `creature_ai_scripts` SET `action3_param3` = '069' WHERE `action3_param3` = '432' AND `action3_type` = '10'; -- STATE_USESTANDING
UPDATE `creature_ai_scripts` SET `action3_param3` = '193' WHERE `action3_param3` = '050' AND `action3_type` = '10'; -- STATE_SPELLPRECAST
UPDATE `creature_ai_scripts` SET `action3_param3` = '214' WHERE `action3_param3` = '213' AND `action3_type` = '10'; -- STATE_READYRIFLE
UPDATE `creature_ai_scripts` SET `action3_param3` = '233' WHERE `action3_param3` = '467' AND `action3_type` = '10'; -- STATE_WORK_MINING
UPDATE `creature_ai_scripts` SET `action3_param3` = '234' WHERE `action3_param3` = '466' AND `action3_type` = '10'; -- STATE_WORK_CHOPWOOD
UPDATE `creature_ai_scripts` SET `action3_param3` = '253' WHERE `action3_param3` = '021' AND `action3_type` = '10'; -- STATE_APPLAUD
UPDATE `creature_ai_scripts` SET `action3_param3` = '333' WHERE `action3_param3` IN ('036', '045') AND `action3_type` = '10'; -- STATE_READY1H
UPDATE `creature_ai_scripts` SET `action3_param3` = '375' WHERE `action3_param3` = '037' AND `action3_type` = '10'; -- STATE_READY2H
UPDATE `creature_ai_scripts` SET `action3_param3` = '376' WHERE `action3_param3` = '048' AND `action3_type` = '10'; -- STATE_READYBOW
UPDATE `creature_ai_scripts` SET `action3_param3` = '378' WHERE `action3_param3` = '001' AND `action3_type` = '10';
UPDATE `creature_ai_scripts` SET `action3_param3` = '379' WHERE `action3_param3` = '380' AND `action3_type` = '10'; -- STATE_FISHING
UPDATE `creature_ai_scripts` SET `action3_param3` = '392' WHERE `action3_param3` = '011' AND `action3_type` = '10'; -- STATE_LAUGH
UPDATE `creature_ai_scripts` SET `action3_param3` = '400' WHERE `action3_param3` = '401' AND `action3_type` = '10'; -- STATE_DANCESPECIAL
UPDATE `creature_ai_scripts` SET `action3_param3` = '416' WHERE `action3_param3` = '402' AND `action3_type` = '10'; -- STATE_CUSTOM_SPELL_01
UPDATE `creature_ai_scripts` SET `action3_param3` = '417' WHERE `action3_param3` = '403' AND `action3_type` = '10'; -- STATE_CUSTOM_SPELL_02
UPDATE `creature_ai_scripts` SET `action3_param3` = '418' WHERE `action3_param3` = '007' AND `action3_type` = '10'; -- STATE_EAT
UPDATE `creature_ai_scripts` SET `action3_param3` = '419' WHERE `action3_param3` = '405' AND `action3_type` = '10'; -- STATE_CUSTOM_SPELL_04
UPDATE `creature_ai_scripts` SET `action3_param3` = '420' WHERE `action3_param3` = '404' AND `action3_type` = '10'; -- STATE_CUSTOM_SPELL_03
UPDATE `creature_ai_scripts` SET `action3_param3` = '421' WHERE `action3_param3` = '406' AND `action3_type` = '10'; -- STATE_CUSTOM_SPELL_05
UPDATE `creature_ai_scripts` SET `action3_param3` = '428' WHERE `action3_param3` = '381' AND `action3_type` = '10'; -- STATE_LOOT
UPDATE `creature_ai_scripts` SET `action3_param3` = '451' WHERE `action3_param3` = '477' AND `action3_type` = '10'; -- STATE_SPECIALUNARMED
DELETE FROM `creature_ai_scripts` WHERE `action3_param3` IN ('014', '020', '393') AND `action3_type` = '10';

UPDATE `creature_ai_scripts` SET `event_param1` = '010' WHERE `event_param1` = '094' AND `event_type` = '22'; -- STATE_DANCE
UPDATE `creature_ai_scripts` SET `event_param1` = '027' WHERE `event_param1` = '044' AND `event_type` = '22'; -- STATE_READYUNARMED
UPDATE `creature_ai_scripts` SET `event_param1` = '029' WHERE `event_param1` = '025' AND `event_type` = '22'; -- STATE_POINT(DNR)
UPDATE `creature_ai_scripts` SET `event_param1` = '064' WHERE `event_param1` = '462' AND `event_type` = '22'; -- STATE_STUN
UPDATE `creature_ai_scripts` SET `event_param1` = '068' WHERE `event_param1` = '016' AND `event_type` = '22'; -- STATE_KNEEL
UPDATE `creature_ai_scripts` SET `event_param1` = '069' WHERE `event_param1` = '432' AND `event_type` = '22'; -- STATE_USESTANDING
UPDATE `creature_ai_scripts` SET `event_param1` = '193' WHERE `event_param1` = '050' AND `event_type` = '22'; -- STATE_SPELLPRECAST
UPDATE `creature_ai_scripts` SET `event_param1` = '214' WHERE `event_param1` = '213' AND `event_type` = '22'; -- STATE_READYRIFLE
UPDATE `creature_ai_scripts` SET `event_param1` = '233' WHERE `event_param1` = '467' AND `event_type` = '22'; -- STATE_WORK_MINING
UPDATE `creature_ai_scripts` SET `event_param1` = '234' WHERE `event_param1` = '466' AND `event_type` = '22'; -- STATE_WORK_CHOPWOOD
UPDATE `creature_ai_scripts` SET `event_param1` = '253' WHERE `event_param1` = '021' AND `event_type` = '22'; -- STATE_APPLAUD
UPDATE `creature_ai_scripts` SET `event_param1` = '333' WHERE `event_param1` IN ('036', '045') AND `event_type` = '22'; -- STATE_READY1H
UPDATE `creature_ai_scripts` SET `event_param1` = '375' WHERE `event_param1` = '037' AND `event_type` = '22'; -- STATE_READY2H
UPDATE `creature_ai_scripts` SET `event_param1` = '376' WHERE `event_param1` = '048' AND `event_type` = '22'; -- STATE_READYBOW
UPDATE `creature_ai_scripts` SET `event_param1` = '378' WHERE `event_param1` = '001' AND `event_type` = '22';
UPDATE `creature_ai_scripts` SET `event_param1` = '379' WHERE `event_param1` = '380' AND `event_type` = '22'; -- STATE_FISHING
UPDATE `creature_ai_scripts` SET `event_param1` = '392' WHERE `event_param1` = '011' AND `event_type` = '22'; -- STATE_LAUGH
UPDATE `creature_ai_scripts` SET `event_param1` = '400' WHERE `event_param1` = '401' AND `event_type` = '22'; -- STATE_DANCESPECIAL
UPDATE `creature_ai_scripts` SET `event_param1` = '416' WHERE `event_param1` = '402' AND `event_type` = '22'; -- STATE_CUSTOM_SPELL_01
UPDATE `creature_ai_scripts` SET `event_param1` = '417' WHERE `event_param1` = '403' AND `event_type` = '22'; -- STATE_CUSTOM_SPELL_02
UPDATE `creature_ai_scripts` SET `event_param1` = '418' WHERE `event_param1` = '007' AND `event_type` = '22'; -- STATE_EAT
UPDATE `creature_ai_scripts` SET `event_param1` = '419' WHERE `event_param1` = '405' AND `event_type` = '22'; -- STATE_CUSTOM_SPELL_04
UPDATE `creature_ai_scripts` SET `event_param1` = '420' WHERE `event_param1` = '404' AND `event_type` = '22'; -- STATE_CUSTOM_SPELL_03
UPDATE `creature_ai_scripts` SET `event_param1` = '421' WHERE `event_param1` = '406' AND `event_type` = '22'; -- STATE_CUSTOM_SPELL_05
UPDATE `creature_ai_scripts` SET `event_param1` = '428' WHERE `event_param1` = '381' AND `event_type` = '22'; -- STATE_LOOT
UPDATE `creature_ai_scripts` SET `event_param1` = '451' WHERE `event_param1` = '477' AND `event_type` = '22'; -- STATE_SPECIALUNARMED
DELETE FROM `creature_ai_scripts` WHERE `event_param1` IN ('014', '020', '393') AND `event_type` = '22';
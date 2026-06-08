/*FIRST PORTALS
* Portal to Maelstrom - After taking A/H:quest = http://www.wowhead.com/quest=27203/the-maelstrom ; http://www.youtube.com/watch?v=7SyLFeAhPrI ; http://www.youtube.com/watch?v=GYeZjrsMd64 ; http://www.youtube.com/watch?v=AH6AUPGeFgY ; http://www.youtube.com/watch?v=gxapx4WFjmY
MAELSTROM -- Portal is located in main faction cities, near quest givers and becomes phased again after completing the quest (Deepholm, Realm of Earth)
Also this need to be completed be for Malstorm is completed or done: The Eye of the Storm http://www.wowhead.com/quest=28805

205268 - [Portal to the Maelstrom]*/

/* 
*Portal to Mount Hyjal after completing A/H:quest = http://www.wowhead.com/quest=25316/as-hyjal-burns ; http://wowpedia.org/Mount_Hyjal#Portals
80-82 MOUNT HYJAL -- This one is the questline to that will open up the Hyjal portal. This is the first portal they should open unless they choose to open Vashj'ir first. Both can be opened at 80 by doing the quests
http://www.wowhead.com/quest=27726/heros-call-mount-hyjal -- Alliance https://www.youtube.com/watch?v=ixi7-QTlhDM -- Alliance video example
http://www.wowhead.com/quest=27721 -- Horde https://www.youtube.com/watch?v=lxpYjYZTehI -- Video example 1
-- Hyjal should also have return portals that will take you back to orgrimmar or stormwind...Return portals shown here
http://www.mmomeltingpot.com/wp-content/uploads/2011/07/hyjal_return_portals.jpg.jpg

209038 - [Portal to Hyjal] 
207692 - [Portal to Hyjal] 
207688 - [Portal to Hyjal] 
203135 - [Portal to Hyjal]*/

/*
* Portal to Vashj'ir after completing A:quest=14482/H:quest = http://www.wowhead.com/quest=25924#comments http://www.wowhead.com/zone=5146/vashjir#comments ; http://wowpedia.org/Vashj%27ir
80-82 Vashj'ir -- This is another portal they can open before Hyjal if they wanted to do this zone first.
http://www.wowhead.com/quest=27724 -- Alliance
http://www.wowhead.com/quest=27718 -- Horde

207691 - [Portal to Vashj'ir]
207690 - [Portal to Vashj'ir]*/

/*SECOND PORTAL
* Portal to Deepholm after completing A/H:quest=27123 http://wowpedia.org/Deepholm#Portals
- Portal in main cities to Deepholm appear after arriving to Deepholm and turning in first quest, portals out of Deepholm appear at the same time.
82-83 DEEPHOLM -- This one is the questline to that will open up the Deepholm portal.
http://www.wowhead.com/quest=27727 -- Alliance https://www.youtube.com/watch?v=PN_NtmTpe44 -- Alliance video example
http://www.wowhead.com/quest=27722 -- Horde

207693 - [Portal to Deepholm] 
207689 - [Portal to Deepholm]*/

/*THIRD PORTAL
* Portal to Uldum after completing A/H:quest = http://www.wowhead.com/quest=28112/escape-from-the-lost-city
- [Portals back to cities appear after completing quest=28134]
83-84 ULDUM -- This one is the questline to that will open up the Uldum portal.
http://www.wowhead.com/quest=28558/heros-call-uldum -- Alliance https://www.youtube.com/watch?v=cKD_jjUsx-E -- Alliance video example
http://www.wowhead.com/quest=28557 -- Horde

207687 - [Portal to Uldum]
207695 - [Portal to Uldum]*/

/*FOURTH PORTAL
* Portal to Twilight Highlands after completing A:quest=27545/H:quest=26830
- A: Both portals can be used now (Stormwind one appears as well)/ H: after completing 26830 quest portal opens, while portal to Orgrimmar opens after turning it quest=26840.
84-85  Twilight Highlands -- This one is the questline to that will open up the Uldum portal.
http://www.wowhead.com/quest=28716/heros-call-twilight-highlands -- Alliance https://www.youtube.com/watch?v=UO6wp92ydCo -- Alliance video example 1 ; https://www.youtube.com/watch?v=flUXeraykPI -- Alliance video example 2 continued.
http://www.wowhead.com/quest=28717 -- Horde

207694 - [Portal to Twilight Highlands]
207686 - [Portal to Twilight Highlands]*/

/*FIFTH PORTAL
* Portal to Tol Barad - 85;
-- This portal does not appear until you are 85

206594 - [Portal to Tol Barad]
206616 - [Portal to Tol Barad]
206615 - [Portal to Tol Barad]
206596 - [Portal to Tol Barad]
206595 - [Portal to Tol Barad]*/
-- [SQL] [Gackt's bugreport] General - Tol Barad portal will now require level 85
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` IN (88339, 88341);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 88339, 0, 0, 27, 0, 85, 3, 0, 0, 0, "", "Spell Portal Effect: Tol Barad requires level 85"),
(17, 0, 88341, 0, 0, 27, 0, 85, 3, 0, 0, 0, "", "Spell Portal Effect: Tol Barad requires level 85");
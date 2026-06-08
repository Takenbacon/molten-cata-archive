DELETE FROM `gossip_menu` WHERE `entry` IN ('125', '3062', '21263', '21264', '21265', '21266', '21267', '21268', '21269', '21270', '21271', '21251', '8439',
'9780', '9615', '9513', '9511', '9785', '9784', '9780', '9503', '9505', '9640', '9674', '9709', '9714', '10118', '9832', '9780', '9780', '9780', '9780', '9780',
'9780', '9780', '21255', '21256', '8440', '9797', '10136', '10138', '21252');
REPLACE INTO `gossip_menu` (`entry`, `text_id`) VALUES
('125','624'),
('3062','3794'),
('3062','3795'),
('8439','10544'),
('9503','12796'),
('9505','12798'),
('9511','12810'),
('9513','12812'),
('9615','12998'),
('9615','12999'),
('9615','13001'),
('9674','13120'),
('9709','13270'),
('9709','13271'),
('9714','13289'),
('9714','13290'),
('9780','13458'),
('9784','7778'),
('9785','7778'),
('9832','13583'),
('10118','14045'),
('10118','14076'),
('21251','8076'),
('21251','12845'),
('21255','14192'),
('21256','14194'),
('8440','10545'),
('9797','13501'),
('10136','14072'),
('10138','14074'),
('21252','8077'),
('21256','14194');

DELETE FROM `npc_text` WHERE `id` IN (SELECT `text_id` FROM `gossip_menu` WHERE `entry` IN ('125', '3062', '21263', '21264', '21265', '21266', '21267', '21268',
'21269', '21270', '21271', '21251', '8439', '9780', '9615', '9513', '9511', '9785', '9784', '9780', '9503', '9505', '9640', '9674', '9709', '9714', '10118',
'9832', '9780', '9780', '9780', '9780', '9780', '9780', '9780', '21255', '21256', '8440', '9797', '10136', '10138', '21252'));
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `lang0`, `prob0`, `em0_0`, `em0_1`, `em0_2`, `em0_3`, `em0_4`, `em0_5`, `text1_0`, `text1_1`, `lang1`, `prob1`, `em1_0`, `em1_1`, `em1_2`, `em1_3`, `em1_4`, `em1_5`, `text2_0`, `text2_1`, `lang2`, `prob2`, `em2_0`, `em2_1`, `em2_2`, `em2_3`, `em2_4`, `em2_5`, `text3_0`, `text3_1`, `lang3`, `prob3`, `em3_0`, `em3_1`, `em3_2`, `em3_3`, `em3_4`, `em3_5`, `text4_0`, `text4_1`, `lang4`, `prob4`, `em4_0`, `em4_1`, `em4_2`, `em4_3`, `em4_4`, `em4_5`, `text5_0`, `text5_1`, `lang5`, `prob5`, `em5_0`, `em5_1`, `em5_2`, `em5_3`, `em5_4`, `em5_5`, `text6_0`, `text6_1`, `lang6`, `prob6`, `em6_0`, `em6_1`, `em6_2`, `em6_3`, `em6_4`, `em6_5`, `text7_0`, `text7_1`, `lang7`, `prob7`, `em7_0`, `em7_1`, `em7_2`, `em7_3`, `em7_4`, `em7_5`, `WDBVerified`) VALUES
('624','Yes, I am. What\'s it to you?','','0','1','1','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','1'),
('3794','Heya mon.  Once I get my hands on a few more supplies, I fix ya right up!','','0','1','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','15595'),
('3795','Ya mon, I be Gadrin\'s assistant.  Dis here volunteer work be my way of gettin through Witch Doctor School.  Since you help him, I help ya for free.  Whatcha need fixin?','','0','1','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','12340'),
('10544','We\'re putting the final preparations together even as we speak.  The rest will depend upon how quickly you can organize your forces at Ruuan Weald.$B$BDo you think that you can handle that and get it done quickly?','','0','1','0','1','500','6','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','12340'),
('10545','That\'s the spirit!$B$BI\'m glad that we had this little meeting.  I feel much better about the attack now.  With leaders like you on the front, how can we lose?$B$BAlright, you have your marching orders.  Now get back to the Ruuan Weald and make it happen!','','0','1','0','4','500','1','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','12340'),
('12796','The sapling they grew bore a fruit.  At first it seemed to work.  Ursoc did come back and I was filled with joy for a brief moment.$B$BAs he recovered, it was clear that he wasn\'t the same.  Neither were the furbolg.$B$BWhatever evil caused the ancient druids to tear down Vordrassil manifested itself in the new tree and turned them all into monsters filled with bloodlust.$B$BThe thing that now walks the Grizzly Hills is not my father and it must be put to rest.','','0','1','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','15595'),
('12798','A furbolg named Tur Ragepaw.  Not one of ours.$B$BThis one came from the southern lands.  He was of the Timbermaw tribe.$B$BHe wanted to see Ursoc.  He seemed to think that Vordrassil\'s taint could be purified and used to save my father.$B$BIt is foolish to entertain such hopes.  You will agree when you see the darkness that has afflicted him like I have.','','0','1','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','15595'),
('12810','','Greetings, $c.$B$BHow may I help you?','0','1','0','1','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','12340'),
('12812','Yes? What is it?','','0','1','6','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','15595'),
('12998','<Drakuru extends his bleeding hand through the cage and looks at you with anticipation.>','','0','1','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','15595'),
('12999','Time was when I\'d pull yer heart out ya just ta see da look on yer face....','','0','1','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','15595'),
('13001','Ey, mon!$b$bGood to be seein\' ya again... $N, right? Yes, yes, of course.$b$bYou and I gunna be real good friends. Drakuru know dese things.$b$b<A grin slowly spreads across the troll\'s painted face.>','','0','1','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','15595'),
('13120','<The captive crocolisk lets out a low growl as you approach.>','','0','1','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','12340'),
('13270','None know the Scourge better than we death knights.$b$bBelieve me, $r, there\'s nothing more effective than fighting fire with fire....','','0','1','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','15595'),
('13271','Take it easy on old Nass. He\'s not as young and resilient as he once was.','','0','1','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','12340'),
('13289','','Move along. Nothing to see here.','0','1','1','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','15595'),
('13290','','<Bloodrose eyes you curiously.>$b$bI cannot help but wonder what makes you worthy of such attention.$b$bNo offense....','0','1','1','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','15595'),
('13458','Greetings, $c.','Greetings, $c.','0','1','1','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','15595'),
('7778','Where would you like to fly to?','Where would you like to fly to?','0','1','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','15595'),
('13501','Here you are, $n.$b$bNow please, return your focus to the task at hand....','','0','1','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','15595'),
('13583','Looking for a tabard?','Looking for a tabard?','0','1','1','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','15595'),
('14045','Good day to you!','','0','1','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','12340'),
('14076','Since you are a tailor of some skill, I can tell you that I know some special recipes.   I know recipes for both the Wispcloak and the Deathchill Cloak.','','0','1','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','15595'),
('14072','In my travels I have learned the recipe for the Wispcloak.$B$BThis cloak is a tradeable Epic spellcasting cloak that grants Stamina, Spellpower, Intellect and Mana Recovery.   I am looking for someone worthy to teach this recipe to.$B$BSomeone who had completed all the normal dungeons of Northrend and had the \"Northrend Dungeonmaster\" achievement would be worthy of learning the recipe for the Wispcloak.','','0','1','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','15595'),
('14074','I have ventured to dark places and learned the tailoring recipe for the Deathchill Cloak.$B$BThis cloak is a tradeable Epic cloak for spellcasters that grants Spellpower, Haste and Critical Strike.   I am looking for someone worthy to teach this recipe to.$B$BSomeone who had completed most of the quests across Northrend and had the \"Loremaster of Northrend\" achievement would be worthy of learning the recipe for the Deathchill Cloak.','','0','1','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','15595'),
('8076','Around this reindeer\'s neck is a tag with the Smokywood Pastures logo on it and a name - \"Metzen\".$B$BMetzen looks at you with sad, forlorn eyes.  It is almost as if the reindeer has been immobilized by some unseen force.','','0','1','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','11159'),
('12845','\'Ello, $c!$b$bYa ready ta head on down to Venture Bay and crack some Horde skulls?','','0','1','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','1'),
('8077','Metzen\'s eyes light up with reindeer joy as you sprinkle the dust on him.  He shakes his antlers at you and breathes out a heavy sigh of what sounds like relief.$B$BAround you, magical energy begins to swell.  It would seem that something\'s about to happen!','','0','1','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','11159'),
('14192','Welcome $c, to my humble retreat.  I find this place very relaxing and I have always loved being at home in Dalaran.  Sometimes though, it can be a lonely place...  such a lonely place.','','0','1','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','11723'),
('14194','Amazing!  There are passages in here that I have never seen before.  This must have taken quite a while for you to track down.  If you ever find anymore books like this, I would like to be notified immediately.$B$BPlease take one of my Kirin Tor Familiars with you just in case you stumble across anything.','','0','1','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','11723');

DELETE FROM `gossip_scripts` WHERE `id` IN (SELECT `action_script_id` FROM `gossip_menu_option` WHERE `menu_id` IN ('125', '3062', '21263', '21264', '21265',
'21266', '21267', '21268', '21269', '21270', '21271', '21251','8439', '9780', '9615', '9513', '9511', '9785', '9784', '9780', '9503', '9505', '9640', '9674',
'9709', '9714', '10118', '9832', '9780', '9780', '9780','9780', '9780', '9780', '9780', '21205', '6321', '6322', '6341', '21249', '9500','27274','9504',
'21231', '21232', '21255', '21256', '8440', '9797', '10136', '10138', '21252'));
UPDATE `gossip_menu_option` SET `action_script_id` = '0' WHERE `menu_id` IN ('125', '3062', '21263', '21264', '21265', '21266', '21267', '21268', '21269', 
'21270', '21271', '21251','8439', '9780', '9615', '9513', '9511', '9785', '9784', '9780', '9503', '9505', '9640', '9674', '9709', '9714', '10118', '9832', 
'9780', '9780', '9780','9780', '9780', '9780', '9780', '21205', '6321', '6322', '6341', '21249', '9500','27274','9504', '21231', '21232', '21255', '21256', 
'8440', '9797', '10136', '10138', '21252');
DELETE FROM `gossip_menu_option` WHERE `menu_id` IN ('125', '3062', '21263', '21264', '21265', '21266', '21267', '21268', '21269', '21270', '21271', '21251',
'8439', '9780', '9615', '9513', '9511', '9785', '9784', '9780', '9503', '9505', '9640', '9674', '9709', '9714', '10118', '9832', '9780', '9780', '9780',
'9780', '9780', '9780', '9780', '21255', '21256', '8440', '9797', '10136', '10138', '21252');
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `box_coded`, `box_money`, `box_text`) VALUES
('125','0','0','You\'ve got something I need, Astor. And I\'ll be taking it now.','1','1','0','0','0','0',''),
('3062','0','0','Low spirits','1','1','0','0','0','0',''),
('3062','1','0','Bad hang nail','1','1','0','0','0','0',''),
('3062','2','0','Feeling underpowered','1','1','0','0','0','0',''),
('3062','3','0','Jungle Fever','1','1','0','0','0','0',''),
('3062','4','0','Uni-brow','1','1','0','0','0','0',''),
('3062','5','0','Whiplash','1','1','0','0','0','0',''),
('3062','6','0','I don\'t want to go back to work','1','1','0','0','0','0',''),
('8439','0','0','Absolutely!','1','1','8440','0','0','0',''),
('9503','0','0','Thank you, Son of Ursoc.  I\'ll see what can be done.','1','1','0','0','0','0',''),
('9505','0','0','Thank you, Kodian.  I\'ll do what I can.','1','1','0','0','0','0',''),
('9511','0','0','I am ready to be teleported to Dalaran.','1','1','0','0','0','0',''),
('9513','0','0','I am ready to be teleported to Dalaran.','1','1','0','0','0','0',''),
('9615','0','0','Shake Drakuru\'s outstretched hand.','1','1','0','0','0','0',''),
('9640','0','0','Soldier, you have new orders. You\'re to pull back and report to the sergeant!','1','1','0','0','0','0',''),
('9674','0','0','You look safe enough... let\'s do this.','1','1','0','0','0','0',''),
('9709','0','0','I\'ve lost Nass...','1','1','0','0','0','0',''),
('9709','1','0','I\'ve lost my ensorcelled choker!','1','1','9797','0','0','0',''),
('9714','0','0','Stefan told me you would demonstrate the purpose of this item','1','1','0','0','0','0',''),
('9780','0','0','I am ready to be teleported to Dalaran.','1','1','0','0','0','0',''),
('9784','0','2','Show me where I can fly.','4','8192','0','0','0','0',''),
('9784','1','0','I wish to travel to Light\'s Breach.','1','1','0','0','0','0',''),
('9785','0','2','Show me where I can fly.','4','8192','0','0','0','0',''),
('9785','1','0','I wish to travel to Light\'s Breach.','1','1','0','0','0','0',''),
('9832','0','1','Let me browse your goods.','3','128','0','0','0','0',''),
('9832','1','0','I\'ve lost my Blood Knight Tabard.','1','1','0','0','0','0',''),
('9832','2','0','I\'ve lost my Tabard of the Hand.','1','1','0','0','0','0',''),
('9832','3','0','I\'ve lost my Tabard of the Protector.','1','1','0','0','0','0',''),
('9832','4','0','I\'ve lost my Green Trophy Tabard of the Illidari.','1','1','0','0','0','0',''),
('9832','5','0','I\'ve lost my Purple Trophy Tabard of the Illidari.','1','1','0','0','0','0',''),
('9832','6','0','I\'ve lost my Tabard of Summer Skies.','1','1','0','0','0','0',''),
('9832','7','0','I\'ve lost my Tabard of Summer Flames.','1','1','0','0','0','0',''),
('9832','8','0','I\'ve lost my Loremaster\'s Colors.','1','1','0','0','0','0',''),
('9832','9','0','I\'ve lost my Tabard of the Explorer.','1','1','0','0','0','0',''),
('9832','10','0','I\'ve lost my Tabard of the Achiever.','1','1','0','0','0','0',''),
('10118','0','3','Train me.','5','16','0','0','0','0',''),
('10118','2','0','Tell me about the Wispcloak Recipe.','1','1','10136','0','0','0',''),
('10118','3','0','I am ready to learn the Wispcloak Recipe.','1','1','0','0','0','0',''),
('10118','4','0','Tell me about the Deathchill Cloak Recipe.','1','1','10138','0','0','0',''),
('10118','5','0','I am ready to learn the Deathchill Cloak Recipe.','1','1','0','0','0','0',''),
('21251','0','0','Sprinkle some of the reindeer dust onto Metzen.','1','1','21252','0','0','0',''),
('21263','0','0','I seem to have misplaced my Zandalar Freethinker\'s Armguards. Can you help?','1','3','0','0','0','0',''),
('21263','1','0','I seem to have misplaced my Zandalar Freethinker\'s Belt. Can you help?','1','3','0','0','0','0',''),
('21263','2','0','I seem to have misplaced my Zandalar Freethinker\'s Breastplate. Can you help?','1','3','0','0','0','0',''),
('21263','3','0','I seem to have misplaced my Hero\'s Brand. Can you help?','1','3','0','0','0','0',''),
('21263','4','0','I seem to have misplaced my Heathen\'s Brand. Can you help?','1','3','0','0','0','0',''),
('21263','5','0','I seem to have misplaced my Heathen\'s Brand. Can you help?','1','3','0','0','0','0',''),
('21263','6','0','I seem to have misplaced my Heathen\'s Brand. Can you help?','1','3','0','0','0','0',''),
('21264','0','0','I seem to have misplaced my Zandalar Vindicator\'s Armguards. Can you help?','1','3','0','0','0','0',''),
('21264','1','0','I seem to have misplaced my Zandalar Vindicator\'s Belt. Can you help?','1','3','0','0','0','0',''),
('21264','2','0','I seem to have misplaced my Zandalar Vindicator\'s Breastplate. Can you help?','1','3','0','0','0','0',''),
('21264','3','0','I seem to have misplaced my Rage of Mugamba. Can you help?','1','3','0','0','0','0',''),
('21264','4','0','I seem to have misplaced my Strength of Mugamba. Can you help?','1','3','0','0','0','0',''),
('21264','5','0','I seem to have misplaced my Strength of Mugamba. Can you help?','1','3','0','0','0','0',''),
('21264','6','0','I seem to have misplaced my Strength of Mugamba. Can you help?','1','3','0','0','0','0',''),
('21265','0','0','I seem to have misplaced my Zandalar Confessor\'s Bindings. Can you help?','1','3','0','0','0','0',''),
('21265','1','0','I seem to have misplaced my Zandalar Confessor\'s Mantle. Can you help?','1','3','0','0','0','0',''),
('21265','2','0','I seem to have misplaced my Zandalar Confessor\'s Wraps. Can you help?','1','3','0','0','0','0',''),
('21265','3','0','I seem to have misplaced my All-Seeing Eye of Zuldazar. Can you help?','1','3','0','0','0','0',''),
('21265','4','0','I seem to have misplaced my Eye of Zuldazar. Can you help?','1','3','0','0','0','0',''),
('21265','5','0','I seem to have misplaced my Eye of Zuldazar. Can you help?','1','3','0','0','0','0',''),
('21265','6','0','I seem to have misplaced my Eye of Zuldazar. Can you help?','1','3','0','0','0','0',''),
('21266','0','0','I seem to have misplaced my Zandalar Demoniac\'s Robe. Can you help?','1','3','0','0','0','0',''),
('21266','1','0','I seem to have misplaced my Zandalar Demoniac\'s Mantle. Can you help?','1','3','0','0','0','0',''),
('21266','2','0','I seem to have misplaced my Zandalar Demoniac\'s Wraps. Can you help?','1','3','0','0','0','0',''),
('21266','3','0','I seem to have misplaced my Kezan\'s Unstoppable Taint. Can you help?','1','3','0','0','0','0',''),
('21266','4','0','I seem to have misplaced my Kezan\'s Taint. Can you help?','1','3','0','0','0','0',''),
('21266','5','0','I seem to have misplaced my Kezan\'s Taint. Can you help?','1','3','0','0','0','0',''),
('21266','6','0','I seem to have misplaced my Kezan\'s Taint. Can you help?','1','3','0','0','0','0',''),
('21267','0','0','I seem to have misplaced my Zandalar Illusionist\'s Robe. Can you help?','1','3','0','0','0','0',''),
('21267','1','0','I seem to have misplaced my Zandalar Illusionist\'s Mantle. Can you help?','1','3','0','0','0','0',''),
('21267','2','0','I seem to have misplaced my Zandalar Illusionist\'s Wraps. Can you help?','1','3','0','0','0','0',''),
('21267','3','0','I seem to have misplaced my Jewel of Kajaro. Can you help?','1','3','0','0','0','0',''),
('21267','4','0','I seem to have misplaced my Pebble of Kajaro. Can you help?','1','3','0','0','0','0',''),
('21267','5','0','I seem to have misplaced my Pebble of Kajaro. Can you help?','1','3','0','0','0','0',''),
('21267','6','0','I seem to have misplaced my Pebble of Kajaro. Can you help?','1','3','0','0','0','0',''),
('21268','0','0','I seem to have misplaced my Zandalar Augur\'s Belt. Can you help?','1','3','0','0','0','0',''),
('21268','1','0','I seem to have misplaced my Zandalar Augur\'s Bracers. Can you help?','1','3','0','0','0','0',''),
('21268','2','0','I seem to have misplaced my Zandalar Augur\'s Hauberk. Can you help?','1','3','0','0','0','0',''),
('21268','3','0','I seem to have misplaced my Unmarred Vision of Voodress. Can you help?','1','3','0','0','0','0',''),
('21268','4','0','I seem to have misplaced my Vision of Voodress. Can you help?','1','3','0','0','0','0',''),
('21268','5','0','I seem to have misplaced my Vision of Voodress. Can you help?','1','3','0','0','0','0',''),
('21268','6','0','I seem to have misplaced my Vision of Voodress. Can you help?','1','3','0','0','0','0',''),
('21269','0','0','I seem to have misplaced my Zandalar Haruspex\'s Belt. Can you help?','1','3','0','0','0','0',''),
('21269','1','0','I seem to have misplaced my Zandalar Haruspex\'s Bracers. Can you help?','1','3','0','0','0','0',''),
('21269','2','0','I seem to have misplaced my Zandalar Haruspex\'s Tunic. Can you help?','1','3','0','0','0','0',''),
('21269','3','0','I seem to have misplaced my Pristine Enchanted South Seas Kelp. Can you help?','1','3','0','0','0','0',''),
('21269','4','0','I seem to have misplaced my Enchanted South Seas Kelp. Can you help?','1','3','0','0','0','0',''),
('21269','5','0','I seem to have misplaced my Enchanted South Seas Kelp. Can you help?','1','3','0','0','0','0',''),
('21269','6','0','I seem to have misplaced my Enchanted South Seas Kelp. Can you help?','1','3','0','0','0','0',''),
('21270','0','0','I seem to have misplaced my Zandalar Madcap\'s Mantle. Can you help?','1','3','0','0','0','0',''),
('21270','1','0','I seem to have misplaced my Zandalar Madcap\'s Bracers. Can you help?','1','3','0','0','0','0',''),
('21270','2','0','I seem to have misplaced my Zandalar Madcap\'s Tunic. Can you help?','1','3','0','0','0','0',''),
('21270','3','0','I seem to have misplaced my Zandalarian Shadow Mastery Talisman. Can you help?','1','3','0','0','0','0',''),
('21270','4','0','I seem to have misplaced my Zandalarian Shadow Talisman. Can you help?','1','3','0','0','0','0',''),
('21270','5','0','I seem to have misplaced my Zandalarian Shadow Talisman. Can you help?','1','3','0','0','0','0',''),
('21270','6','0','I seem to have misplaced my Zandalarian Shadow Talisman. Can you help?','1','3','0','0','0','0',''),
('21271','0','0','I seem to have misplaced my Zandalar Predator\'s Belt. Can you help?','1','3','0','0','0','0',''),
('21271','1','0','I seem to have misplaced my Zandalar Predator\'s Bracers. Can you help?','1','3','0','0','0','0',''),
('21271','2','0','I seem to have misplaced my Zandalar Predator\'s Mantle. Can you help?','1','3','0','0','0','0',''),
('21271','3','0','I seem to have misplaced my Maelstrom\'s Wrath. Can you help?','1','3','0','0','0','0',''),
('21271','4','0','I seem to have misplaced my Maelstrom\'s Tendril. Can you help?','1','3','0','0','0','0',''),
('21271','5','0','I seem to have misplaced my Maelstrom\'s Tendril. Can you help?','1','3','0','0','0','0',''),
('21271','6','0','I seem to have misplaced my Maelstrom\'s Tendril. Can you help?','1','3','0','0','0','0',''),
('21255','0','0','I have a book that might interest you. Would you like to take a look?','1','1','21256','0','0','0',''),
('21256','0','0','Thank you! I\'ll be sure to notify you if I find anything else.','1','1','0','0','0','0','');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN ('14', '15') AND `SourceGroup` IN ('125', '3062', '21263', '21264', '21265', '21266', '21267',
'21268', '21269', '21270', '21271', '21251', '8439', '9780', '9615', '9513', '9511', '9785', '9784', '9780', '9503', '9505', '9640', '9674', '9709', '9714',
'10118', '9832', '9780', '9780', '9780', '9780', '9780', '9780', '9780', '21255', '21256', '8440', '9797', '10136', '10138', '21252');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
('14','3062','3794','0','0','14','0','826','0','0','0','0','','Bom\'bay - show text 3794 if player does not have quest Zalazane'),
('14','3062','3795','0','0','8','0','826','0','0','0','0','','Bom\'bay - show text 3795 if player has quest Zalazane rewarded'),
('14','9615','12998','0','0','1','0','50001','0','0','0','0','','Drakuru has different gossip if player has aura 50001'),
('14','9615','12999','0','0','1','0','50001','0','0','1','0','','Drakuru has gossip only if player has not aura 50001'),
('14','9615','13001','0','0','8','0','11989','0','0','0','0','','Drakuru has different gossip if player has quest 11989 rewarded'),
('14','9709','13271','0','0','1','0','61438','0','0','1','0','','Stefan Vadu - Show different gossip if player is not affected by aura 61438'),
('14','9709','13271','0','0','9','0','12630','0','0','0','0','','Stefan Vadu - Show different gossip if player has taken quest 12630'),
('14','9714','13290','0','0','9','0','12637','0','0','0','0','','Bloodrose Datura - Show different gossip if player has taken quest 12637'),
('14','9714','13290','0','1','9','0','12638','0','0','0','0','','Bloodrose Datura - Show different gossip if player has taken quest 12638'),
('14','10118','14076','0','0','7','0','197','420','0','0','0','','Only show gossip text 14076 if player has Tailoring with skill level 420'),
('15','3062','0','0','0','8','0','826','0','0','0','0','','Bom\'bay - show gossip option 0 if player has quest Zalazane rewarded'),
('15','3062','1','0','0','8','0','826','0','0','0','0','','Bom\'bay - show gossip option 1 if player has quest Zalazane rewarded'),
('15','3062','2','0','0','8','0','826','0','0','0','0','','Bom\'bay - show gossip option 2 if player has quest Zalazane rewarded'),
('15','3062','3','0','0','8','0','826','0','0','0','0','','Bom\'bay - show gossip option 3 if player has quest Zalazane rewarded'),
('15','3062','4','0','0','8','0','826','0','0','0','0','','Bom\'bay - show gossip option 4 if player has quest Zalazane rewarded'),
('15','3062','5','0','0','8','0','826','0','0','0','0','','Bom\'bay - show gossip option 5 if player has quest Zalazane rewarded'),
('15','3062','6','0','0','8','0','826','0','0','0','0','','Bom\'bay - show gossip option 6 if player has quest Zalazane rewarded'),
('15','9503','0','0','0','9','0','12231','0','0','0','0','','Orsonn - Show gossip option only if player has taken quest 12231'),
('15','9503','0','0','1','9','0','12247','0','0','0','0','','Orsonn - Show gossip option only if player has taken quest 12247'),
('15','9505','0','0','0','9','0','12231','0','0','0','0','','Kodian - Show gossip option only if player has taken quest 12231'),
('15','9505','0','0','1','9','0','12247','0','0','0','0','','Kodian - Show gossip option only if player has taken quest 12247'),
('15','9511','0','0','0','28','0','12794','0','0','0','0','','Show gossip option only if player has complete quest 12794'),
('15','9513','0','0','0','28','0','12791','0','0','0','0','','Show gossip option only if player has complete quest 12791'),
('15','9615','0','0','0','1','0','50001','0','0','0','0','','Drakuru - Show gossip option if player has aura 50001'),
('15','9640','0','0','2','9','0','12504','0','0','0','0','','Show gossip option 0 if player has quest 12504 marked as taken'),
('15','9674','0','0','0','9','0','12536','0','0','0','0','0','Only show gossip 9674 when quest 12536 is added'),
('15','9709','0','0','0','1','0','61438','0','0','1','0','','Show gossip option only if player is not affected by aura 61438'),
('15','9709','0','0','0','9','0','12630','0','0','0','0','','Show gossip option only if player has taken quest 12630'),
('15','9709','1','0','0','2','0','38699','1','0','1','0','','Show gossip option only if player has no item 38699'),
('15','9709','1','0','0','9','0','12648','0','0','0','0','','Show gossip option only if player has taken quest 12648'),
('15','9709','1','0','1','2','0','38699','1','0','1','0','','Show gossip option only if player no item 38699'),
('15','9709','1','0','1','9','0','12649','0','0','0','0','','Show gossip option only if player has taken quest 12649'),
('15','9709','1','0','2','2','0','38699','1','0','1','0','','Show gossip option only if player no item 38699'),
('15','9709','1','0','2','9','0','12661','0','0','0','0','','Show gossip option only if player has taken quest 12661'),
('15','9709','1','0','3','2','0','38699','1','0','1','0','','Show gossip option only if player no item 38699'),
('15','9709','1','0','3','9','0','12669','0','0','0','0','','Show gossip option only if player has taken quest 12669'),
('15','9709','1','0','4','2','0','38699','1','0','1','0','','Show gossip option only if player no item 38699'),
('15','9709','1','0','4','9','0','12676','0','0','0','0','','Show gossip option only if player has taken quest 12676'),
('15','9709','1','0','5','2','0','38699','1','0','1','0','','Show gossip option only if player no item 38699'),
('15','9709','1','0','5','9','0','12677','0','0','0','0','','Show gossip option only if player has taken quest 12677'),
('15','9709','1','0','6','2','0','38699','1','0','1','0','','Show gossip option only if player no item 38699'),
('15','9709','1','0','6','9','0','12713','0','0','0','0','','Show gossip option only if player has taken quest 12713'),
('15','9714','0','0','0','2','0','38678','1','0','0','0','','Show gossip option only if player has item 38678'),
('15','9714','0','0','0','9','0','12637','0','0','0','0','','Show gossip option only if player has taken quest 12637'),
('15','9714','0','0','1','9','0','12638','0','0','0','0','','Show gossip option only if player has taken quest 12638'),
('15','9780','0','0','0','28','0','12791','0','0','0','0','','Show gossip option only if player has complete quest 12791'),
('15','9780','0','0','1','28','0','12794','0','0','0','0','','Show gossip option only if player has complete quest 12794'),
('15','9780','0','0','2','28','0','12796','0','0','0','0','','Show gossip option only if player has complete quest 12796'),
('15','9784','1','0','0','28','0','12770','0','0','0','0','','Samuel Clearbook - Show gossip option only if player has complete quest 12770'),
('15','9785','1','0','0','28','0','12763','0','0','0','0','','Makki Wintergale - Show gossip option only if player has complete quest 12763'),
('15','9832','1','0','0','2','0','25549','1','1','1','0','','Only show gossip if player doesn\'t have Blood Knight Tabard'),
('15','9832','1','0','0','8','0','9737','0','0','0','0','','Only show gossip if player already finished quest True Masters of Light'),
('15','9832','2','0','0','2','0','24344','1','1','1','0','','Only show gossip if player doesn\'t have Tabard of the Hand'),
('15','9832','2','0','0','8','0','9762','0','0','0','0','','Only show gossip if player already finished quest The Unwritten Prophecy'),
('15','9832','3','0','0','2','0','28788','1','1','1','0','','Only show gossip if player doesn\'t have Tabard of the protector'),
('15','9832','3','0','0','8','0','10259','0','0','0','0','','Only show gossip if player already finished quest Into the Breach'),
('15','9832','4','0','0','2','0','31404','1','1','1','0','','Only show gossip if player doesn\'t have Green Trophy Tabard of Illidari'),
('15','9832','4','0','0','2','0','31405','1','1','1','0','','Only show gossip if player doesn\'t have Purple Trophy Tabard of Illidari'),
('15','9832','4','0','0','2','0','31408','1','1','1','0','','Only show gossip if player doesn\'t have Offering of the Sha\'tar'),
('15','9832','4','0','0','8','0','10781','0','0','0','0','','Only show gossip if player already finished quest Battle of the Crimson Watch'),
('15','9832','5','0','0','2','0','31404','1','1','1','0','','Only show gossip if player doesn\'t have Green Trophy Tabard of Illidari'),
('15','9832','5','0','0','2','0','31405','1','1','1','0','','Only show gossip if player doesn\'t have Purple Trophy Tabard of Illidari'),
('15','9832','5','0','0','2','0','31408','1','1','1','0','','Only show gossip if player doesn\'t have Offering of the Sha\'tar'),
('15','9832','5','0','0','8','0','10781','0','0','0','0','','Only show gossip if player already finished quest Battle of the Crimson Watch'),
('15','9832','6','0','0','2','0','35279','1','1','1','0','','Only show gossip if player doesn\'t have Tabard of Summer Skies'),
('15','9832','6','0','0','2','0','35280','1','1','1','0','','Only show gossip if player doesn\'t have Tabard of Summer Flames'),
('15','9832','6','0','0','8','0','11972','0','0','0','0','','Only show gossip if player already finished quest Shards of Ahune'),
('15','9832','7','0','0','2','0','35279','1','1','1','0','','Only show gossip if player doesn\'t have Tabard of Summer Skies'),
('15','9832','7','0','0','2','0','35280','1','1','1','0','','Only show gossip if player doesn\'t have Tabard of Summer Flames'),
('15','9832','7','0','0','8','0','11972','0','0','0','0','','Only show gossip if player already finished quest Shards of Ahune'),
('15','9832','8','0','0','2','0','43300','1','1','1','0','','Only show gossip if player doesn\'t have Loremaster\'s Colors'),
('15','9832','8','0','0','17','0','1681','0','0','0','0','','Only show gossip if player have achievement Loremaster (A)'),
('15','9832','8','0','1','2','0','43300','1','1','1','0','','Only show gossip if player doesn\'t have Loremaster\'s Colors'),
('15','9832','8','0','1','17','0','1682','0','0','0','0','','Only show gossip if player have achievement Loremaster (H)'),
('15','9832','9','0','0','2','0','43348','1','1','1','0','','Only show gossip if player doesn\'t have Tabard of the Explorer'),
('15','9832','9','0','0','17','0','45','0','0','0','0','','Only show gossip if player have achievement Explore Northrend'),
('15','9832','10','0','0','2','0','40643','1','1','1','0','','Only show gossip if player doesn\'t have Tabard of the Explorer'),
('15','9832','10','0','0','17','0','1021','0','0','0','0','','Only show gossip if player have achievement Twenty-Five Tabards'),
('15','10118','2','0','0','7','0','197','420','0','0','0','','Only show gossip option if player has Tailoring with skill level 420'),
('15','10118','2','0','0','25','0','56016','0','0','1','0','','Only show gossip option if player has not learned spell 56016'),
('15','10118','3','0','0','7','0','197','420','0','0','0','','Only show gossip option if player has Tailoring with skill level 420 Alliance'),
('15','10118','3','0','0','17','0','41','0','0','0','0','','Only show gossip option if player has achievement Loremaster of Northrend Alliance'),
('15','10118','3','0','0','25','0','56016','0','0','1','0','','Only show gossip option if player has not learned spell 56016'),
('15','10118','3','0','1','7','0','197','420','0','0','0','','Only show gossip option if player has Tailoring with skill level 420 Horde'),
('15','10118','3','0','1','17','0','1360','0','0','0','0','','Only show gossip option if player has achievement Loremaster of Northrend Horde'),
('15','10118','4','0','0','7','0','197','420','0','0','0','','Only show gossip option if player has Tailoring with skill level 420'),
('15','10118','4','0','0','25','0','56017','0','0','1','0','','Only show gossip option if player has not learned spell 56017'),
('15','10118','5','0','0','7','0','197','420','0','0','0','','Only show gossip option if player has Tailoring with skill level 420'),
('15','10118','5','0','0','17','0','1288','0','0','0','0','','Only show gossip option if player has achievement Northrend Dungeonmaster'),
('15','10118','5','0','0','25','0','56017','0','0','1','0','','Only show gossip option if player has not learned spell 56017'),
('15','21251','0','0','0','2','0','21211','1','0','0','0','','Metzen the Reindeer: Gossip option - player should have item Pouch of Reindeer Dust in inventory'),
('15','21263','0','0','0','2','0','19827','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Freethinker\'s Armguards'),
('15','21263','0','0','0','8','0','8053','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Freethinker\'s Armguards is rewarded'),
('15','21263','1','0','0','2','0','19826','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Freethinker\'s Belt'),
('15','21263','1','0','0','8','0','8054','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Freethinker\'s Belt is rewarded'),
('15','21263','2','0','0','2','0','19825','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Freethinker\'s Breastplate'),
('15','21263','2','0','0','8','0','8055','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Freethinker\'s Breastplate is rewarded'),
('15','21263','3','0','0','2','0','19588','1','1','1','0','','Only allow gossip option to be visible if player does not have item Hero\'s Brand'),
('15','21263','3','0','0','8','0','8048','0','0','0','0','','Only allow gossip option to be visible if quest The Hero\'s Brand is rewarded'),
('15','21263','4','0','0','2','0','19579','1','1','1','0','','Only allow gossip option to be visible if player does not have item Heathen\'s Brand'),
('15','21263','4','0','0','8','0','8045','0','0','0','0','','Only allow gossip option to be visible if quest The Heathen\'s Brand is rewarded'),
('15','21263','5','0','0','2','0','19585','1','1','1','0','','Only allow gossip option to be visible if player does not have item Heathen\'s Brand'),
('15','21263','5','0','0','8','0','8046','0','0','0','0','','Only allow gossip option to be visible if quest The Heathen\'s Brand is rewarded'),
('15','21263','6','0','0','2','0','19586','1','1','1','0','','Only allow gossip option to be visible if player does not have item Heathen\'s Brand'),
('15','21263','6','0','0','8','0','8047','0','0','0','0','','Only allow gossip option to be visible if quest The Heathen\'s Brand is rewarded'),
('15','21264','0','0','0','2','0','19824','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Vindicator\'s Armguards'),
('15','21264','0','0','0','8','0','8058','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Vindicator\'s Armguards is rewarded'),
('15','21264','1','0','0','2','0','19823','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Vindicator\'s Belt'),
('15','21264','1','0','0','8','0','8078','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Vindicator\'s Belt is rewarded'),
('15','21264','2','0','0','2','0','19822','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Vindicator\'s Breastplate'),
('15','21264','2','0','0','8','0','8079','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Vindicator\'s Breastplate is rewarded'),
('15','21264','3','0','0','2','0','19577','1','1','1','0','','Only allow gossip option to be visible if player does not have item Rage of Mugamba'),
('15','21264','3','0','0','8','0','8044','0','0','0','0','','Only allow gossip option to be visible if quest The Rage of Mugamba is rewarded'),
('15','21264','4','0','0','2','0','19574','1','1','1','0','','Only allow gossip option to be visible if player does not have item Strength of Mugamba'),
('15','21264','4','0','0','8','0','8041','0','0','0','0','','Only allow gossip option to be visible if quest Strength of Mount Mugamba is rewarded'),
('15','21264','5','0','0','2','0','19575','1','1','1','0','','Only allow gossip option to be visible if player does not have item Strength of Mugamba'),
('15','21264','5','0','0','8','0','8042','0','0','0','0','','Only allow gossip option to be visible if quest Strength of Mount Mugamba is rewarded'),
('15','21264','6','0','0','2','0','19576','1','1','1','0','','Only allow gossip option to be visible if player does not have item Strength of Mugamba'),
('15','21264','6','0','0','8','0','8043','0','0','0','0','','Only allow gossip option to be visible if quest Strength of Mount Mugamba is rewarded'),
('15','21265','0','0','0','2','0','19842','1','1','1','0','','Only allow gossip option to be visible if player does not have item  Zandalar Confessor\'s Bindings'),
('15','21265','0','0','0','8','0','8070','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Confessor\'s Bindings is rewarded'),
('15','21265','1','0','0','2','0','19841','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Confessor\'s Mantle'),
('15','21265','1','0','0','8','0','8071','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Confessor\'s Mantle is rewarded'),
('15','21265','2','0','0','2','0','19843','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Confessor\'s Wraps'),
('15','21265','2','0','0','8','0','8061','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Confessor\'s Wraps is rewarded'),
('15','21265','3','0','0','2','0','19594','1','1','1','0','','Only allow gossip option to be visible if player does not have item The All-Seeing Eye of Zuldazar'),
('15','21265','3','0','0','8','0','8052','0','0','0','0','','Only allow gossip option to be visible if quest The All-Seeing Eye of Zuldazar is rewarded'),
('15','21265','4','0','0','2','0','19591','1','1','1','0','','Only allow gossip option to be visible if player does not have item The Eye of Zuldazar'),
('15','21265','4','0','0','8','0','8049','0','0','0','0','','Only allow gossip option to be visible if quest The Eye of Zuldazar is rewarded'),
('15','21265','5','0','0','2','0','19592','1','1','1','0','','Only allow gossip option to be visible if player does not have item The Eye of Zuldazar'),
('15','21265','5','0','0','8','0','8050','0','0','0','0','','Only allow gossip option to be visible if quest The Eye of Zuldazar is rewarded'),
('15','21265','6','0','0','2','0','19593','1','1','1','0','','Only allow gossip option to be visible if player does not have item The Eye of Zuldazar'),
('15','21265','6','0','0','8','0','8051','0','0','0','0','','Only allow gossip option to be visible if quest The Eye of Zuldazar is rewarded'),
('15','21266','0','0','0','2','0','19849','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Demoniac\'s Mantle'),
('15','21266','0','0','0','8','0','8076','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Demoniac\'s Mantle is rewarded'),
('15','21266','1','0','0','2','0','20033','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Demoniac\'s Robe'),
('15','21266','1','0','0','8','0','8077','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Demoniac\'s Robes is rewarded'),
('15','21266','2','0','0','2','0','19848','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Demoniac\'s Wraps'),
('15','21266','2','0','0','8','0','8059','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Demoniac\'s Wraps is rewarded'),
('15','21266','3','0','0','2','0','19605','1','1','1','0','','Only allow gossip option to be visible if player does not have item Kezan\'s Unstoppable Taint'),
('15','21266','3','0','0','8','0','8109','0','0','0','0','','Only allow gossip option to be visible if quest Kezan\'s Unstoppable Taint is rewarded'),
('15','21266','4','0','0','2','0','19602','1','1','1','0','','Only allow gossip option to be visible if player does not have item Kezan\'s Taint'),
('15','21266','4','0','0','8','0','8106','0','0','0','0','','Only allow gossip option to be visible if quest Kezan\'s Taint is rewarded'),
('15','21266','5','0','0','2','0','19603','1','1','1','0','','Only allow gossip option to be visible if player does not have item Kezan\'s Taint'),
('15','21266','5','0','0','8','0','8107','0','0','0','0','','Only allow gossip option to be visible if quest Kezan\'s Taint is rewarded'),
('15','21266','6','0','0','2','0','19604','1','1','1','0','','Only allow gossip option to be visible if player does not have item Kezan\'s Taint'),
('15','21266','6','0','0','8','0','8108','0','0','0','0','','Only allow gossip option to be visible if quest Kezan\'s Taint is rewarded'),
('15','21267','0','0','0','2','0','19845','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Illusionist\'s Mantle'),
('15','21267','0','0','0','8','0','8068','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Illusionist\'s Mantle is rewarded'),
('15','21267','1','0','0','2','0','20034','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Illusionist\'s Robe'),
('15','21267','1','0','0','8','0','8069','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Illusionist\'s Robes is rewarded'),
('15','21267','2','0','0','2','0','19846','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Illusionist\'s Wraps'),
('15','21267','2','0','0','8','0','8060','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Illusionist\'s Wraps is rewarded'),
('15','21267','3','0','0','2','0','19601','1','1','1','0','','Only allow gossip option to be visible if player does not have item Jewel of Kajaro'),
('15','21267','3','0','0','8','0','8104','0','0','0','0','','Only allow gossip option to be visible if quest The Jewel of Kajaro is rewarded'),
('15','21267','4','0','0','2','0','19598','1','1','1','0','','Only allow gossip option to be visible if player does not have item Pebble of Kajaro'),
('15','21267','4','0','0','8','0','8101','0','0','0','0','','Only allow gossip option to be visible if quest The Pebble of Kajaro is rewarded'),
('15','21267','5','0','0','2','0','19599','1','1','1','0','','Only allow gossip option to be visible if player does not have item Pebble of Kajaro'),
('15','21267','5','0','0','8','0','8102','0','0','0','0','','Only allow gossip option to be visible if quest The Pebble of Kajaro is rewarded'),
('15','21267','6','0','0','2','0','19600','1','1','1','0','','Only allow gossip option to be visible if player does not have item Pebble of Kajaro'),
('15','21267','6','0','0','8','0','8103','0','0','0','0','','Only allow gossip option to be visible if quest The Pebble of Kajaro is rewarded'),
('15','21268','0','0','0','2','0','19829','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Augur\'s Belt'),
('15','21268','0','0','0','8','0','8074','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Augur\'s Belt is rewarded'),
('15','21268','1','0','0','2','0','19830','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Augur\'s Bracers'),
('15','21268','1','0','0','8','0','8056','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Augur\'s Bracers is rewarded'),
('15','21268','2','0','0','2','0','19828','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Augur\'s Hauberk'),
('15','21268','2','0','0','8','0','8075','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Augur\'s Hauberk is rewarded'),
('15','21268','3','0','0','2','0','19609','1','1','1','0','','Only allow gossip option to be visible if player does not have item Unmarred Vision of Voodress'),
('15','21268','3','0','0','8','0','8119','0','0','0','0','','Only allow gossip option to be visible if quest The Unmarred Vision of Voodress is rewarded'),
('15','21268','4','0','0','2','0','19606','1','1','1','0','','Only allow gossip option to be visible if player does not have item Vision of Voodress'),
('15','21268','4','0','0','8','0','8116','0','0','0','0','','Only allow gossip option to be visible if quest Vision of Voodress is rewarded'),
('15','21268','5','0','0','2','0','19607','1','1','1','0','','Only allow gossip option to be visible if player does not have item Vision of Voodress'),
('15','21268','5','0','0','8','0','8117','0','0','0','0','','Only allow gossip option to be visible if quest Vision of Voodress is rewarded'),
('15','21268','6','0','0','2','0','19608','1','1','1','0','','Only allow gossip option to be visible if player does not have item Vision of Voodress'),
('15','21268','6','0','0','8','0','8118','0','0','0','0','','Only allow gossip option to be visible if quest Vision of Voodress is rewarded'),
('15','21269','0','0','0','2','0','19839','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Haruspex\'s Belt'),
('15','21269','0','0','0','8','0','8064','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Haruspex\'s Belt is rewarded'),
('15','21269','1','0','0','2','0','19840','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Haruspex\'s Bracers'),
('15','21269','1','0','0','8','0','8057','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Haruspex\'s Bracers is rewarded'),
('15','21269','2','0','0','2','0','19838','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Haruspex\'s Tunic'),
('15','21269','2','0','0','8','0','8065','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Haruspex\'s Tunic is rewarded'),
('15','21269','3','0','0','2','0','19613','1','1','1','0','','Only allow gossip option to be visible if player does not have item Pristine Enchanted South Seas Kelp'),
('15','21269','3','0','0','8','0','8113','0','0','0','0','','Only allow gossip option to be visible if quest Pristine Enchanted South Seas Kelp is rewarded'),
('15','21269','4','0','0','2','0','19610','1','1','1','0','','Only allow gossip option to be visible if player does not have item Enchanted South Seas Kelp'),
('15','21269','4','0','0','8','0','8110','0','0','0','0','','Only allow gossip option to be visible if quest Enchanted South Seas Kelp is rewarded'),
('15','21269','5','0','0','2','0','19611','1','1','1','0','','Only allow gossip option to be visible if player does not have item Enchanted South Seas Kelp'),
('15','21269','5','0','0','8','0','8111','0','0','0','0','','Only allow gossip option to be visible if quest Enchanted South Seas Kelp is rewarded'),
('15','21269','6','0','0','2','0','19612','1','1','1','0','','Only allow gossip option to be visible if player does not have item Enchanted South Seas Kelp'),
('15','21269','6','0','0','8','0','8112','0','0','0','0','','Only allow gossip option to be visible if quest Enchanted South Seas Kelp is rewarded'),
('15','21270','0','0','0','2','0','19836','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Madcap\'s Bracers'),
('15','21270','0','0','0','8','0','8063','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Madcap\'s Bracers is rewarded'),
('15','21270','1','0','0','2','0','19835','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Madcap\'s Mantle'),
('15','21270','1','0','0','8','0','8072','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Madcap\'s Mantle is rewarded'),
('15','21270','2','0','0','2','0','19834','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Madcap\'s Tunic'),
('15','21270','2','0','0','8','0','8073','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Madcap\'s Tunic is rewarded'),
('15','21270','3','0','0','2','0','19617','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalarian Shadow Mastery Talisman'),
('15','21270','3','0','0','8','0','8144','0','0','0','0','','Only allow gossip option to be visible if quest Zandalarian Shadow Mastery Talisman is rewarded'),
('15','21270','4','0','0','2','0','19614','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalarian Shadow Talisman'),
('15','21270','4','0','0','8','0','8141','0','0','0','0','','Only allow gossip option to be visible if quest Zandalarian Shadow Talisman is rewarded'),
('15','21270','5','0','0','2','0','19615','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalarian Shadow Talisman'),
('15','21270','5','0','0','8','0','8142','0','0','0','0','','Only allow gossip option to be visible if quest Zandalarian Shadow Talisman is rewarded'),
('15','21270','6','0','0','2','0','19616','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalarian Shadow Talisman'),
('15','21270','6','0','0','8','0','8143','0','0','0','0','','Only allow gossip option to be visible if quest Zandalarian Shadow Talisman is rewarded'),
('15','21271','0','0','0','2','0','19832','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Predator\'s Belt'),
('15','21271','0','0','0','8','0','8066','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Predator\'s Belt is rewarded'),
('15','21271','1','0','0','2','0','19833','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Predator\'s Bracers'),
('15','21271','1','0','0','8','0','8062','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Predator\'s Bracers is rewarded'),
('15','21271','2','0','0','2','0','19831','1','1','1','0','','Only allow gossip option to be visible if player does not have item Zandalar Predator\'s Mantle'),
('15','21271','2','0','0','8','0','8067','0','0','0','0','','Only allow gossip option to be visible if quest Paragons of Power: The Predator\'s Mantle is rewarded'),
('15','21271','3','0','0','2','0','19621','1','1','1','0','','Only allow gossip option to be visible if player does not have item Maelstrom\'s Wrath'),
('15','21271','3','0','0','8','0','8148','0','0','0','0','','Only allow gossip option to be visible if quest Maelstrom\'s Wrath is rewarded'),
('15','21271','4','0','0','2','0','19618','1','1','1','0','','Only allow gossip option to be visible if player does not have item Maelstrom\'s Tendril'),
('15','21271','4','0','0','8','0','8145','0','0','0','0','','Only allow gossip option to be visible if quest The Maelstrom\'s Tendril is rewarded'),
('15','21271','5','0','0','2','0','19619','1','1','1','0','','Only allow gossip option to be visible if player does not have item Maelstrom\'s Tendril'),
('15','21271','5','0','0','8','0','8146','0','0','0','0','','Only allow gossip option to be visible if quest The Maelstrom\'s Tendril is rewarded'),
('15','21271','6','0','0','2','0','19620','1','1','1','0','','Only allow gossip option to be visible if player does not have item Maelstrom\'s Tendril'),
('15','21271','6','0','0','8','0','8147','0','0','0','0','','Only allow gossip option to be visible if quest The Maelstrom\'s Tendril is rewarded'),
('14','21255','14192','0','0','4','0','4395','0','0','0','0','','Archmage Vargoth - Gossip: zone restriction to Dalaran'),
('15','21255','0','0','0','2','0','44738','1','1','1','0','','Archmage Vargoth - Gossip option: player should not have item 44738'),
('15','21255','0','0','0','4','0','4395','0','0','0','0','','Archmage Vargoth - Gossip option: zone restriction to Dalaran'),
('15','21255','0','0','0','17','0','1956','0','0','0','0','','Archmage Vargoth - Gossip option: player should have achiev 1956');

UPDATE `creature_template` SET AIName = 'SmartAI' WHERE `entry` IN ('19481', '15664', '26423', '10578', '14902', '14903', '14904', '14905', '6497', '27274', 
'27275', '28298', '28532', '28518', '23729', '26471', '26673', '26853', '26876', '27158', '29155', '29158', '29159', '29160', '29161', '29162', '29169', 
'28776', '28699', '22019', '28041');
DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN ('-98174', '15664', '26423', '10578', '14902', '14903', '14904', '14905', '6497', 
'27274', '27275', '28298', '28532', '28518', '23729', '26471', '26673', '26853', '26876', '27158', '29155', '29158', '29159', '29160', '29161', '29162', 
'29169', '28776', '28699', '22019', '28041');
DELETE FROM `smart_scripts` WHERE `source_type` = '9' AND `entryorguid` = '1057800';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('-98174','0','0','0','62','0','100','0','21256','0','0','0','11','61457','0','0','0','0','0','7','0','0','0','0','0','0','0',"Archmage Vargoth (Dalaran) - On gossip select cast Kirin Tor Familiar on invoker"),
('6497','0','0','0','62','0','100','0','125','0','0','0','2','21','0','0','0','0','0','1','0','0','0','0','0','0','0',"Astor Hadren - Make Hostile on Gossip Select"),
('10578','0','0','0','62','0','100','0','3062','0','0','0','80','1057800','0','0','0','0','0','1','0','0','0','0','0','0','0',"Bom'bay - On gossip select 0 run timed action list"),
('10578','0','1','0','62','0','100','0','3062','1','0','0','80','1057800','0','0','0','0','0','1','0','0','0','0','0','0','0',"Bom'bay - On gossip select 1 run timed action list"),
('10578','0','2','0','62','0','100','0','3062','2','0','0','80','1057800','0','0','0','0','0','1','0','0','0','0','0','0','0',"Bom'bay - On gossip select 2 run timed action list"),
('10578','0','3','0','62','0','100','0','3062','3','0','0','80','1057800','0','0','0','0','0','1','0','0','0','0','0','0','0',"Bom'bay - On gossip select 3 run timed action list"),
('10578','0','4','0','62','0','100','0','3062','4','0','0','80','1057800','0','0','0','0','0','1','0','0','0','0','0','0','0',"Bom'bay - On gossip select 4 run timed action list"),
('10578','0','5','0','62','0','100','0','3062','5','0','0','80','1057800','0','0','0','0','0','1','0','0','0','0','0','0','0',"Bom'bay - On gossip select 5 run timed action list"),
('10578','0','6','0','62','0','100','0','3062','6','0','0','80','1057800','0','0','0','0','0','1','0','0','0','0','0','0','0',"Bom'bay - On gossip select 6 run timed action list"),
('10578','0','7','0','1','0','100','0','1000','1000','20000','40000','10','153','15','0','0','0','0','1','0','0','0','0','0','0','0',"Bom'bay - Every 20-40 seconds do random emote"),
('1057800','9','0','0','0','0','100','0','0','0','0','0','72','0','0','0','0','0','0','0','0','0','0','0','0','0','0',"Bom'bay - Close gossip"),
('1057800','9','1','0','0','0','100','0','0','0','0','0','4','6482','0','0','0','0','0','0','0','0','0','0','0','0','0',"Bom'bay - Play a sound"),
('1057800','9','2','0','0','0','100','0','100','100','0','0','11','17009','0','0','0','0','0','0','0','0','0','0','0','0','0',"Bom'bay - Cast Voodoo"),
('14902','0','0','0','62','0','100','0','21263','0','0','0','56','19827','1','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker - On gossip select 0 give item Zandalar Freethinker's Armguards"),
('14902','0','1','0','62','0','100','0','21263','1','0','0','56','19826','1','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker - On gossip select 1 give item Zandalar Freethinker's Belt"),
('14902','0','2','0','62','0','100','0','21263','2','0','0','56','19825','1','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker - On gossip select 2 give item Zandalar Freethinker's Breastplate"),
('14902','0','3','0','62','0','100','0','21263','3','0','0','56','19588','1','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker - On gossip select 3 give item Hero's Brand"),
('14902','0','4','0','62','0','100','0','21263','4','0','0','56','19579','1','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker - On gossip select 4 give item Heathen's Brand (green)"),
('14902','0','5','0','62','0','100','0','21263','5','0','0','56','19585','1','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker - On gossip select 5 give item Heathen's Brand (blue (1))"),
('14902','0','6','0','62','0','100','0','21263','6','0','0','56','19586','1','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker - On gossip select 6 give item Heathen's Brand (blue (2))"),
('14902','0','7','0','62','0','100','0','21263','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker- On gossip option select - Close gossip"),
('14902','0','8','0','62','0','100','0','21263','1','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker- On gossip option select - Close gossip"),
('14902','0','9','0','62','0','100','0','21263','2','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker- On gossip option select - Close gossip"),
('14902','0','10','0','62','0','100','0','21263','3','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker- On gossip option select - Close gossip"),
('14902','0','11','0','62','0','100','0','21263','4','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker- On gossip option select - Close gossip"),
('14902','0','12','0','62','0','100','0','21263','5','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker- On gossip option select - Close gossip"),
('14902','0','13','0','62','0','100','0','21263','6','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker- On gossip option select - Close gossip"),
('14902','0','14','0','62','0','100','0','21264','0','0','0','56','19824','1','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker - On gossip select 0 give item Zandalar Vindicator's Armguards"),
('14902','0','15','0','62','0','100','0','21264','1','0','0','56','19823','1','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker - On gossip select 1 give item Zandalar Vindicator's Belt"),
('14902','0','16','0','62','0','100','0','21264','2','0','0','56','19822','1','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker - On gossip select 2 give item Zandalar Vindicator's Breastplate"),
('14902','0','17','0','62','0','100','0','21264','3','0','0','56','19577','1','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker - On gossip select 3 give item Rage of Mugamba"),
('14902','0','18','0','62','0','100','0','21264','4','0','0','56','19574','1','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker - On gossip select 4 give item Strength of Mugamba (green)"),
('14902','0','19','0','62','0','100','0','21264','5','0','0','56','19575','1','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker - On gossip select 5 give item Strength of Mugamba (blue (1))"),
('14902','0','20','0','62','0','100','0','21264','6','0','0','56','19576','1','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker - On gossip select 6 give item Strength of Mugamba (blue (2))"),
('14902','0','21','0','62','0','100','0','21264','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker - On gossip option select - Close gossip"),
('14902','0','22','0','62','0','100','0','21264','1','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker - On gossip option select - Close gossip"),
('14902','0','23','0','62','0','100','0','21264','2','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker - On gossip option select - Close gossip"),
('14902','0','24','0','62','0','100','0','21264','3','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker - On gossip option select - Close gossip"),
('14902','0','25','0','62','0','100','0','21264','4','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker - On gossip option select - Close gossip"),
('14902','0','26','0','62','0','100','0','21264','5','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker - On gossip option select - Close gossip"),
('14902','0','27','0','62','0','100','0','21264','6','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Jin'rokh the Breaker - On gossip option select - Close gossip"),
('14903','0','0','0','62','0','100','0','21265','0','0','0','56','19842','1','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip select 0 give item Zandalar Confessor's Bindings"),
('14903','0','1','0','62','0','100','0','21265','1','0','0','56','19841','1','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip select 1 give item Zandalar Confessor's Mantle"),
('14903','0','2','0','62','0','100','0','21265','2','0','0','56','19843','1','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip select 2 give item Zandalar Confessor's Wraps"),
('14903','0','3','0','62','0','100','0','21265','3','0','0','56','19594','1','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip select 3 give item The All-Seeing Eye of Zuldazar"),
('14903','0','4','0','62','0','100','0','21265','4','0','0','56','19591','1','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip select 4 give item The Eye of Zuldazar (green)"),
('14903','0','5','0','62','0','100','0','21265','5','0','0','56','19592','1','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip select 5 give item The Eye of Zuldazar (blue (1))"),
('14903','0','6','0','62','0','100','0','21265','6','0','0','56','19593','1','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip select 6 give item The Eye of Zuldazar (blue (2))"),
('14903','0','7','0','62','0','100','0','21265','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip option select - Close gossip"),
('14903','0','8','0','62','0','100','0','21265','1','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip option select - Close gossip"),
('14903','0','9','0','62','0','100','0','21265','2','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip option select - Close gossip"),
('14903','0','10','0','62','0','100','0','21265','3','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip option select - Close gossip"),
('14903','0','11','0','62','0','100','0','21265','4','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip option select - Close gossip"),
('14903','0','12','0','62','0','100','0','21265','5','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip option select - Close gossip"),
('14903','0','13','0','62','0','100','0','21265','6','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip option select - Close gossip"),
('14903','0','14','0','62','0','100','0','21266','0','0','0','56','19849','1','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip select 0 give item Zandalar Demoniac's Bindings"),
('14903','0','15','0','62','0','100','0','21266','1','0','0','56','20033','1','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip select 1 give item Zandalar Demoniac's Mantle"),
('14903','0','16','0','62','0','100','0','21266','2','0','0','56','19848','1','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip select 2 give item Zandalar Demoniac's Wraps"),
('14903','0','17','0','62','0','100','0','21266','3','0','0','56','19605','1','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip select 3 give item The All-Seeing Eye of Zuldazar"),
('14903','0','18','0','62','0','100','0','21266','4','0','0','56','19602','1','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip select 4 give item Kezan's Taint (green)"),
('14903','0','19','0','62','0','100','0','21266','5','0','0','56','19603','1','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip select 5 give item Kezan's Taint (blue (1))"),
('14903','0','20','0','62','0','100','0','21266','6','0','0','56','19604','1','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip select 6 give item Kezan's Taint (blue (2))"),
('14903','0','21','0','62','0','100','0','21266','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip option select - Close gossip"),
('14903','0','22','0','62','0','100','0','21266','1','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip option select - Close gossip"),
('14903','0','23','0','62','0','100','0','21266','2','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip option select - Close gossip"),
('14903','0','24','0','62','0','100','0','21266','3','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip option select - Close gossip"),
('14903','0','25','0','62','0','100','0','21266','4','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip option select - Close gossip"),
('14903','0','26','0','62','0','100','0','21266','5','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip option select - Close gossip"),
('14903','0','27','0','62','0','100','0','21266','6','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip option select - Close gossip"),
('14903','0','28','0','62','0','100','0','21267','0','0','0','56','19845','1','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip select 0 give item Zandalar Illusionist's Mantle"),
('14903','0','29','0','62','0','100','0','21267','1','0','0','56','20034','1','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip select 1 give item Zandalar Illusionist's Robes"),
('14903','0','30','0','62','0','100','0','21267','2','0','0','56','19846','1','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip select 2 give item Zandalar Illusionist's Wraps"),
('14903','0','31','0','62','0','100','0','21267','3','0','0','56','19601','1','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip select 3 give item Jewel of Kajaro"),
('14903','0','32','0','62','0','100','0','21267','4','0','0','56','19598','1','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip select 4 give item Pebble of Kajaro (green)"),
('14903','0','33','0','62','0','100','0','21267','5','0','0','56','19599','1','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip select 5 give item Pebble of Kajaro (blue (1))"),
('14903','0','34','0','62','0','100','0','21267','6','0','0','56','19600','1','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip select 6 give item Pebble of Kajaro (blue (2))"),
('14903','0','35','0','62','0','100','0','21267','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip option select - Close gossip"),
('14903','0','36','0','62','0','100','0','21267','1','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip option select - Close gossip"),
('14903','0','37','0','62','0','100','0','21267','2','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip option select - Close gossip"),
('14903','0','38','0','62','0','100','0','21267','3','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip option select - Close gossip"),
('14903','0','39','0','62','0','100','0','21267','4','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip option select - Close gossip"),
('14903','0','40','0','62','0','100','0','21267','5','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip option select - Close gossip"),
('14903','0','41','0','62','0','100','0','21267','6','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Al'tabim the All-Seeing - On gossip option select - Close gossip"),
('14904','0','0','0','62','0','100','0','21268','0','0','0','56','19829','1','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip select 0 give item Zandalar Augur's Belt"),
('14904','0','1','0','62','0','100','0','21268','1','0','0','56','19830','1','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip select 1 give item Zandalar Augur's Bracers"),
('14904','0','2','0','62','0','100','0','21268','2','0','0','56','19828','1','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip select 2 give item Zandalar Augur's Hauberk"),
('14904','0','3','0','62','0','100','0','21268','3','0','0','56','19609','1','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip select 3 give item Unmarred Vision of Voodress"),
('14904','0','4','0','62','0','100','0','21268','4','0','0','56','19606','1','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip select 4 give item Vision of Voodress (green)"),
('14904','0','5','0','62','0','100','0','21268','5','0','0','56','19607','1','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip select 5 give item Vision of Voodress (blue (1))"),
('14904','0','6','0','62','0','100','0','21268','6','0','0','56','19608','1','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip select 6 give item Vision of Voodress (blue (2))"),
('14904','0','7','0','62','0','100','0','21268','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip option select - Close gossip"),
('14904','0','8','0','62','0','100','0','21268','1','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip option select - Close gossip"),
('14904','0','9','0','62','0','100','0','21268','2','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip option select - Close gossip"),
('14904','0','10','0','62','0','100','0','21268','3','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip option select - Close gossip"),
('14904','0','11','0','62','0','100','0','21268','4','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip option select - Close gossip"),
('14904','0','12','0','62','0','100','0','21268','5','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip option select - Close gossip"),
('14904','0','13','0','62','0','100','0','21268','6','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip option select - Close gossip"),
('14904','0','14','0','62','0','100','0','21269','0','0','0','56','19839','1','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip select 0 give item Zandalar Haruspex's Belt"),
('14904','0','15','0','62','0','100','0','21269','1','0','0','56','19840','1','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip select 1 give item Zandalar Haruspex's Bracers"),
('14904','0','16','0','62','0','100','0','21269','2','0','0','56','19838','1','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip select 2 give item Zandalar Haruspex's Tunic"),
('14904','0','17','0','62','0','100','0','21269','3','0','0','56','19613','1','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip select 3 give item Pristine Enchanted South Seas Kelp"),
('14904','0','18','0','62','0','100','0','21269','4','0','0','56','19610','1','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip select 4 give item Enchanted South Seas Kelp (green)"),
('14904','0','19','0','62','0','100','0','21269','5','0','0','56','19611','1','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip select 5 give item Enchanted South Seas Kelp (blue (1))"),
('14904','0','20','0','62','0','100','0','21269','6','0','0','56','19612','1','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip select 6 give item Enchanted South Seas Kelp (blue (2))"),
('14904','0','21','0','62','0','100','0','21269','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip option select - Close gossip"),
('14904','0','22','0','62','0','100','0','21269','1','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip option select - Close gossip"),
('14904','0','23','0','62','0','100','0','21269','2','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip option select - Close gossip"),
('14904','0','24','0','62','0','100','0','21269','3','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip option select - Close gossip"),
('14904','0','25','0','62','0','100','0','21269','4','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip option select - Close gossip"),
('14904','0','26','0','62','0','100','0','21269','5','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip option select - Close gossip"),
('14904','0','27','0','62','0','100','0','21269','6','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Maywiki of Zuldazar - On gossip option select - Close gossip"),
('14905','0','0','0','62','0','100','0','21270','0','0','0','56','19836','1','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip select 0 give item Zandalar Madcap's Bracers"),
('14905','0','1','0','62','0','100','0','21270','1','0','0','56','19835','1','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip select 1 give item Zandalar Madcap's Tunic"),
('14905','0','2','0','62','0','100','0','21270','2','0','0','56','19834','1','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip select 2 give item Zandalar Madcap's Mantle"),
('14905','0','3','0','62','0','100','0','21270','3','0','0','56','19617','1','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip select 3 give item Zandalarian Shadow Mastery Talisman"),
('14905','0','4','0','62','0','100','0','21270','4','0','0','56','19614','1','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip select 4 give item Zandalarian Shadow Talisman (green)"),
('14905','0','5','0','62','0','100','0','21270','5','0','0','56','19615','1','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip select 5 give item Zandalarian Shadow Talisman (blue (1))"),
('14905','0','6','0','62','0','100','0','21270','6','0','0','56','19616','1','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip select 6 give item Zandalarian Shadow Talisman (blue (2))"),
('14905','0','7','0','62','0','100','0','21270','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip option select - Close gossip"),
('14905','0','8','0','62','0','100','0','21270','1','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip option select - Close gossip"),
('14905','0','9','0','62','0','100','0','21270','2','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip option select - Close gossip"),
('14905','0','10','0','62','0','100','0','21270','3','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip option select - Close gossip"),
('14905','0','11','0','62','0','100','0','21270','4','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip option select - Close gossip"),
('14905','0','12','0','62','0','100','0','21270','5','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip option select - Close gossip"),
('14905','0','13','0','62','0','100','0','21270','6','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip option select - Close gossip"),
('14905','0','14','0','62','0','100','0','21271','0','0','0','56','19832','1','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip select 0 give item Zandalar Predator's Belt"),
('14905','0','15','0','62','0','100','0','21271','1','0','0','56','19833','1','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip select 1 give item Zandalar Predator's Bracers"),
('14905','0','16','0','62','0','100','0','21271','2','0','0','56','19831','1','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip select 2 give item Zandalar Predator's Mantle"),
('14905','0','17','0','62','0','100','0','21271','3','0','0','56','19621','1','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip select 3 give item Maelstrom's Wrath"),
('14905','0','18','0','62','0','100','0','21271','4','0','0','56','19618','1','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip select 4 give item Maelstrom's Tendril (green)"),
('14905','0','19','0','62','0','100','0','21271','5','0','0','56','19619','1','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip select 5 give item Maelstrom's Tendril (blue (1))"),
('14905','0','20','0','62','0','100','0','21271','6','0','0','56','19620','1','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip select 6 give item Maelstrom's Tendril (blue (2))"),
('14905','0','21','0','62','0','100','0','21271','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip option select - Close gossip"),
('14905','0','22','0','62','0','100','0','21271','1','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip option select - Close gossip"),
('14905','0','23','0','62','0','100','0','21271','2','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip option select - Close gossip"),
('14905','0','24','0','62','0','100','0','21271','3','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip option select - Close gossip"),
('14905','0','25','0','62','0','100','0','21271','4','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip option select - Close gossip"),
('14905','0','26','0','62','0','100','0','21271','5','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip option select - Close gossip"),
('14905','0','27','0','62','0','100','0','21271','6','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Falthir the Sightless - On gossip option select - Close gossip"),
('15664','0','0','0','62','0','100','0','21251','0','0','0','80','1566400','0','0','0','0','0','1','0','0','0','0','0','0','0',"Metzen the Reindeer: Call action list on gossip select"),
('15664','0','1','0','62','0','100','0','21251','0','0','0','33','15664','0','0','0','0','0','7','0','0','0','0','0','0','0',"Metzen the Reindeer: Give kill credit on gossip select"),
('22019','0','0','0','62','0','100','0','8439','0','0','0','15','10722','0','0','0','0','0','7','0','0','0','0','0','0','0',"Kolphis Darkscale - On Gossip Select - Quest Credit"),
('22019','0','1','0','0','0','50','0','3000','3000','8000','8000','11','37704','0','0','0','0','0','2','0','0','0','0','0','0','0',"Kolphis Darkscale - Combat - Whirlwind"),
('22019','0','2','3','2','0','100','1','0','25','0','0','1','0','0','0','0','0','0','1','0','0','0','0','0','0','0',"Kolphis Darkscale - On Health level - Emote when below 25% HP"),
('22019','0','3','0','61','0','100','1','0','0','0','0','11','8599','0','0','0','0','0','1','0','0','0','0','0','0','0',"Kolphis Darkscale - On Health level - Cast Enrage when below 25% HP"),
('23729','0','0','1','62','0','100','0','9780','0','0','0','11','30719','0','0','0','0','0','7','0','0','0','0','0','0','0',"Baron Ulrik von Stromhearth - On gossip select - Spellcast"),
('23729','0','1','0','61','0','100','0','0','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Baron Ulrik von Stromhearth - On gossip select - Close gossip"),
('26423','0','0','1','62','0','100','0','9615','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Drakuru - On Gossip Select - Close Gossip"),
('26423','0','1','0','61','0','100','0','0','0','0','0','85','50016','2','0','0','0','0','7','0','0','0','0','0','0','0',"Drakuru - On Gossip Select - Give kill credit"),
('26471','0','0','1','62','0','100','0','9513','0','0','0','11','30719','0','0','0','0','0','7','0','0','0','0','0','0','0',"Image of Archmage Aethas Sunreaver - On gossip select - Spellcast"),
('26471','0','1','0','61','0','100','0','0','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Image of Archmage Aethas Sunreaver - On gossip select - Close gossip"),
('26673','0','0','1','62','0','100','0','9511','0','0','0','11','30719','0','0','0','0','0','7','0','0','0','0','0','0','0',"Image of Archmage Modera - On gossip select - Spellcast"),
('26673','0','1','0','61','0','100','0','0','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Image of Archmage Modera - On gossip select - Close gossip"),
('26853','0','0','1','4','0','100','0','0','0','0','0','12','9297','4','30000','0','0','0','1','0','0','0','0','0','0','0',"Makki Wintergale - On Aggro - Summon Enraged Wyvern"),
('26853','0','1','2','61','0','100','0','0','0','0','0','12','9297','4','30000','0','0','0','1','0','0','0','0','0','0','0',"Makki Wintergale - On Aggro - Summon Enraged Wyvern"),
('26853','0','2','0','61','0','100','0','0','0','0','0','1','0','0','0','0','0','0','1','0','0','0','0','0','0','0',"Makki Wintergale - On Aggro - Say Line 0"),
('26853','0','3','4','62','0','100','0','9785','1','0','0','11','53288','0','0','0','0','0','7','0','0','0','0','0','0','0',"Makki Wintergale - On gossip select - Close gossip"),
('26853','0','4','0','61','0','100','0','0','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Makki Wintergale - On gossip select - Close gossip"),
('26876','0','0','1','4','0','100','0','0','0','0','0','12','9526','4','30000','0','0','0','1','0','0','0','0','0','0','0',"Samuel Clearbook - On Aggro - Summon Enraged Gryphon"),
('26876','0','1','2','61','0','100','0','0','0','0','0','12','9526','4','30000','0','0','0','1','0','0','0','0','0','0','0',"Samuel Clearbook - On Aggro - Summon Enraged Gryphon"),
('26876','0','2','0','61','0','100','0','0','0','0','0','1','0','0','0','0','0','0','1','0','0','0','0','0','0','0',"Samuel Clearbook - On Aggro - Say Line 0"),
('26876','0','3','4','62','0','100','0','9784','1','0','0','11','53311','0','0','0','0','0','7','0','0','0','0','0','0','0',"Samuel Clearbook - On gossip select - Close gossip"),
('26876','0','4','0','61','0','100','0','0','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Samuel Clearbook - On gossip select - Close gossip"),
('27158','0','0','1','62','0','100','0','9780','0','0','0','11','30719','0','0','0','0','0','7','0','0','0','0','0','0','0',"Vas the Unstable - On gossip select - Spellcast"),
('27158','0','1','0','61','0','100','0','0','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Vas the Unstable - On gossip select - Close gossip"),
('27274','0','0','1','62','0','100','0','9503','0','0','0','33','27322','0','0','0','0','0','7','0','0','0','0','0','0','0',"Orsonn - On gossip select - Quest credit"),
('27274','0','1','0','61','0','100','0','0','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Orsonn - On gossip select - Close gossip"),
('27275','0','0','1','62','0','100','0','9505','0','0','0','33','27321','0','0','0','0','0','7','0','0','0','0','0','0','0',"Kodian - On gossip select - Quest credit"),
('27275','0','1','0','61','0','100','0','0','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Kodian - On gossip select - Close gossip"),
('28041','0','0','0','0','0','100','0','8000','10000','8000','12000','11','50370','0','0','0','0','0','2','0','0','0','0','0','0','0',"IC - Cast Sunder Armor - Victim"),
('28041','0','1','2','62','0','100','0','9640','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"On gossip select - Close Gossip - Invoker"),
('28041','0','2','3','61','0','100','0','0','0','0','0','11','50289','0','0','0','0','0','7','0','0','0','0','0','0','0',"On link - Cast credit spell - Invoker"),
('28041','0','3','4','61','0','100','0','0','0','0','0','1','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"On link - Whisper - Invoker"),
('28041','0','4','0','61','0','100','0','0','0','0','0','41','0','0','0','0','0','0','1','0','0','0','0','0','0','0',"On link - Despawn - Self"),
('28298','0','0','0','62','0','100','0','9674','0','0','0','11','51258','0','0','0','0','0','7','0','0','0','0','0','0','0',"On gossip select - cast spell 51258 - Captive Crocolisk"),
('28518','0','0','1','62','0','100','0','9709','0','0','0','11','51864','0','0','0','0','0','7','0','0','0','0','0','0','0',"Stefan Vadu - On gossip select - Spellcast"),
('28518','0','1','2','61','0','100','0','0','0','0','0','1','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Stefan Vadu - On gossip select - Say line"),
('28518','0','2','0','61','0','100','0','0','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Stefan Vadu - On gossip select - Close gossip"),
('28518','0','3','0','19','0','100','0','12630','0','0','0','11','51889','0','0','0','0','0','7','0','0','0','0','0','0','0',"Stefan Vadu - On quest accept - Spellcast"),
('28518','0','4','2','62','0','100','0','9709','1','0','0','85','53810','0','0','0','0','0','7','0','0','0','0','0','0','0',"Stefan Vadu - On gossip select - Invoker Spellcast"),
('28532','0','0','1','62','0','100','0','9714','0','0','0','11','51949','0','0','0','0','0','7','0','0','0','0','0','0','0',"Bloodrose Datura - On gossip select - Spellcast Margarita Kill Credit"),
('28532','0','1','2','61','0','100','0','0','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Bloodrose Datura - On gossip select - Close gossip"),
('28532','0','2','0','61','0','100','0','0','0','0','0','80','2853200','2','0','0','0','0','1','0','0','0','0','0','0','0',"Bloodrose Datura - On gossip select - Run script"),
('28699','0','0','2','62','0','100','0','10118','3','0','0','85','59817','2','0','0','0','0','7','0','0','0','0','0','0','0',"Charles Worth - On Gossip Select - Cast Spell Teach Wispcloak"),
('28699','0','1','2','62','0','100','0','10118','5','0','0','85','59841','2','0','0','0','0','7','0','0','0','0','0','0','0',"Charles Worth - On Gossip Select - Cast Spell Teach Deathchill Cloak"),
('28699','0','2','0','61','0','100','0','0','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Charles Worth - On Gossip Select - Close Gossip"),
('28776','0','0','10','62','0','100','0','9832','1','0','0','11','54974','2','0','0','0','0','7','0','0','0','0','0','0','0',"Elizabeth Ross - On Gossip Select - Cast Spell Create Blood Knight Tabard"),
('28776','0','1','10','62','0','100','0','9832','2','0','0','11','54976','2','0','0','0','0','7','0','0','0','0','0','0','0',"Elizabeth Ross - On Gossip Select - Cast Spell Create Tabard of the Hand"),
('28776','0','2','10','62','0','100','0','9832','3','0','0','11','55008','2','0','0','0','0','7','0','0','0','0','0','0','0',"Elizabeth Ross - On Gossip Select - Cast Spell Create Tabard of the Protector"),
('28776','0','3','10','62','0','100','0','9832','4','0','0','11','54977','2','0','0','0','0','7','0','0','0','0','0','0','0',"Elizabeth Ross - On Gossip Select - Cast Spell Create Green Trophy Tabard of the Illidari"),
('28776','0','4','10','62','0','100','0','9832','5','0','0','11','54982','2','0','0','0','0','7','0','0','0','0','0','0','0',"Elizabeth Ross - On Gossip Select - Cast Spell Create Purple Trophy Tabard of the Illidari"),
('28776','0','5','10','62','0','100','0','9832','6','0','0','11','62768','2','0','0','0','0','7','0','0','0','0','0','0','0',"Elizabeth Ross - On Gossip Select - Cast Spell Create Tabard of Summer Skies"),
('28776','0','6','10','62','0','100','0','9832','7','0','0','11','62769','2','0','0','0','0','7','0','0','0','0','0','0','0',"Elizabeth Ross - On Gossip Select - Cast Spell Create Tabard of Summer Flames"),
('28776','0','7','10','62','0','100','0','9832','8','0','0','11','58194','2','0','0','0','0','7','0','0','0','0','0','0','0',"Elizabeth Ross - On Gossip Select - Cast Spell Create Loremaster's Colors"),
('28776','0','8','10','62','0','100','0','9832','9','0','0','11','58224','2','0','0','0','0','7','0','0','0','0','0','0','0',"Elizabeth Ross - On Gossip Select - Cast Spell Create Tabard of the Explorer"),
('28776','0','9','10','62','0','100','0','9832','10','0','0','11','55006','2','0','0','0','0','7','0','0','0','0','0','0','0',"Elizabeth Ross - On Gossip Select - Cast Spell Create Tabard of the Achiever"),
('28776','0','10','0','61','0','100','0','0','0','0','0','72','0','0','0','0','0','0','0','0','0','0','0','0','0','0',"Elizabeth Ross - On Gossip Select - Close Gossip"),
('29155','0','0','1','62','0','100','0','9780','0','0','0','11','30719','0','0','0','0','0','7','0','0','0','0','0','0','0',"Magistrix Kaelana - On gossip select - Spellcast"),
('29155','0','1','0','61','0','100','0','0','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Magistrix Kaelana - On gossip select - Close gossip"),
('29158','0','0','1','62','0','100','0','9780','0','0','0','11','30719','0','0','0','0','0','7','0','0','0','0','0','0','0',"Magister Dath'omere - On gossip select - Spellcast"),
('29158','0','1','0','61','0','100','0','0','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Magister Dath'omere - On gossip select - Close gossip"),
('29159','0','0','1','62','0','100','0','9780','0','0','0','11','30719','0','0','0','0','0','7','0','0','0','0','0','0','0',"Magister Varenthas - On gossip select - Spellcast"),
('29159','0','1','0','61','0','100','0','0','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Magister Varenthas - On gossip select - Close gossip"),
('29160','0','0','1','62','0','100','0','9780','0','0','0','11','30719','0','0','0','0','0','7','0','0','0','0','0','0','0',"Magistrix Phaelista - On gossip select - Spellcast"),
('29160','0','1','0','61','0','100','0','0','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Magistrix Phaelista - On gossip select - Close gossip"),
('29161','0','0','1','62','0','100','0','9780','0','0','0','11','30719','0','0','0','0','0','7','0','0','0','0','0','0','0',"Magistrix Haelenai - On gossip select - Spellcast"),
('29161','0','1','0','61','0','100','0','0','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Magistrix Haelenai - On gossip select - Close gossip"),
('29162','0','0','1','62','0','100','0','9780','0','0','0','11','30719','0','0','0','0','0','7','0','0','0','0','0','0','0',"Magister Tyr'ganal - On gossip select - Spellcast"),
('29162','0','1','0','61','0','100','0','0','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Magister Tyr'ganal - On gossip select - Close gossip"),
('29169','0','0','1','62','0','100','0','9780','0','0','0','11','30719','0','0','0','0','0','7','0','0','0','0','0','0','0',"Magister Teronus III - On gossip select - Spellcast"),
('29169','0','1','0','61','0','100','0','0','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Magister Teronus III - On gossip select - Close gossip");

UPDATE `creature_template` SET `gossip_menu_id` = '125' WHERE `entry` = '6497';
UPDATE `creature_template` SET `gossip_menu_id` = '3062' WHERE `entry` = '10578';
UPDATE `creature_template` SET `gossip_menu_id` = '21263' WHERE `entry` = '14902';
UPDATE `creature_template` SET `gossip_menu_id` = '21264' WHERE `entry` = '14902';
UPDATE `creature_template` SET `gossip_menu_id` = '21265' WHERE `entry` = '14903';
UPDATE `creature_template` SET `gossip_menu_id` = '21266' WHERE `entry` = '14903';
UPDATE `creature_template` SET `gossip_menu_id` = '21267' WHERE `entry` = '14903';
UPDATE `creature_template` SET `gossip_menu_id` = '21268' WHERE `entry` = '14904';
UPDATE `creature_template` SET `gossip_menu_id` = '21269' WHERE `entry` = '14904';
UPDATE `creature_template` SET `gossip_menu_id` = '21270' WHERE `entry` = '14905';
UPDATE `creature_template` SET `gossip_menu_id` = '21271' WHERE `entry` = '14905';
UPDATE `creature_template` SET `gossip_menu_id` = '21251' WHERE `entry` = '15664';
UPDATE `creature_template` SET `gossip_menu_id` = '21255' WHERE `entry` = '19481';
UPDATE `creature_template` SET `gossip_menu_id` = '8439' WHERE `entry` = '22019';
UPDATE `creature_template` SET `gossip_menu_id` = '9780' WHERE `entry` = '23729';
UPDATE `creature_template` SET `gossip_menu_id` = '9615' WHERE `entry` = '26423';
UPDATE `creature_template` SET `gossip_menu_id` = '9513' WHERE `entry` = '26471';
UPDATE `creature_template` SET `gossip_menu_id` = '9511' WHERE `entry` = '26673';
UPDATE `creature_template` SET `gossip_menu_id` = '9785' WHERE `entry` = '26853';
UPDATE `creature_template` SET `gossip_menu_id` = '9784' WHERE `entry` = '26876';
UPDATE `creature_template` SET `gossip_menu_id` = '9780' WHERE `entry` = '27158';
UPDATE `creature_template` SET `gossip_menu_id` = '9503' WHERE `entry` = '27274';
UPDATE `creature_template` SET `gossip_menu_id` = '9505' WHERE `entry` = '27275';
UPDATE `creature_template` SET `gossip_menu_id` = '9640' WHERE `entry` = '28041';
UPDATE `creature_template` SET `gossip_menu_id` = '9674' WHERE `entry` = '28298';
UPDATE `creature_template` SET `gossip_menu_id` = '9709' WHERE `entry` = '28518';
UPDATE `creature_template` SET `gossip_menu_id` = '9714' WHERE `entry` = '28532';
UPDATE `creature_template` SET `gossip_menu_id` = '10118' WHERE `entry` = '28699';
UPDATE `creature_template` SET `gossip_menu_id` = '9832' WHERE `entry` = '28776';
UPDATE `creature_template` SET `gossip_menu_id` = '9780' WHERE `entry` = '29155';
UPDATE `creature_template` SET `gossip_menu_id` = '9780' WHERE `entry` = '29158';
UPDATE `creature_template` SET `gossip_menu_id` = '9780' WHERE `entry` = '29159';
UPDATE `creature_template` SET `gossip_menu_id` = '9780' WHERE `entry` = '29160';
UPDATE `creature_template` SET `gossip_menu_id` = '9780' WHERE `entry` = '29161';
UPDATE `creature_template` SET `gossip_menu_id` = '9780' WHERE `entry` = '29162';
UPDATE `creature_template` SET `gossip_menu_id` = '9780' WHERE `entry` = '29169';

DELETE FROM `gossip_menu_option` WHERE `menu_id` IN ('21205', '6321', '6322', '6341', '21249', '9500','27274','9504', '21231', '21232');





/*
-- Jean Pierre Poulain SAI
SET @ENTRY  := 34244;
SET @GOSSIP := 10478;
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,62,0,100,0,@GOSSIP,0,0,0,11,64795,1,0,0,0,0,7,0,0,0,0,0,0,0, 'Jean Pierre Poulain - On gossip option select - cast spell');
-- Cleanup gossip
UPDATE `gossip_menu_option` SET `action_script_id`=0 WHERE `menu_id`=@GOSSIP;
DELETE FROM `gossip_scripts` WHERE `id` IN (1047800);

-- Fizzcrank Fullthrottle SAI
SET @ENTRY  := 25590;
SET @GOSSIP := 9182;
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,1,62,0,100,0,@GOSSIP,0,0,0,15,11708,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Fizzcrank Fullthrottle - On gossip option select - quest complete'),
(@ENTRY,0,1,0,61,0,100,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Fizzcrank Fullthrottle - On gossip option select - close gossip');
-- Cleanup gossip
UPDATE `gossip_menu_option` SET `action_script_id`=0 WHERE `menu_id`=@GOSSIP;
DELETE FROM `gossip_scripts` WHERE `id` IN (918200);

-- Keeper Remulos SAI
SET @ENTRY  := 11832;
SET @GOSSIP := 10215;
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,62,0,100,0,@GOSSIP,0,0,0,11,57413,1,0,0,0,0,7,0,0,0,0,0,0,0, 'Keeper Remulos - On gossip option select - cast spell'),
(@ENTRY,0,1,2,62,0,100,0,@GOSSIP,1,0,0,11,57670,1,0,0,0,0,7,0,0,0,0,0,0,0, 'Keeper Remulos - On gossip option select - cast spell'),
(@ENTRY,0,2,0,61,0,100,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Keeper Remulos - On gossip option select - close gossip');
-- Cleanup gossip
UPDATE `gossip_menu_option` SET `action_script_id`=0 WHERE `menu_id`=@GOSSIP;
DELETE FROM `gossip_scripts` WHERE `id` IN (1021500,1021501);

-- Fizzcrank Recon Pilot SAI
SET @ENTRY  := 25841;
SET @GOSSIP := 21248;
SET @SCRIPT := 212481;
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,1,62,0,100,0,@GOSSIP,0,0,0,11,46362,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Fizzcrank Recon Pilot - On gossip option select - cast spell'),
(@ENTRY,0,1,0,61,0,100,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Fizzcrank Recon Pilot - On gossip option select - close gossip'),
(@ENTRY,0,2,0,11,0,100,0,0,0,0,0,81,2,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Fizzcrank Recon Pilot - On spawn - set gossip flag'),
(@ENTRY,0,3,4,8,0,100,0,46362,0,0,0,11,46362,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Fizzcrank Recon Pilot - On spellhit - cast spell on envoker'),
(@ENTRY,0,4,0,61,0,100,0,0,0,0,0,23,1,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Fizzcrank Recon Pilot - On spellhit - set phase 1'),
(@ENTRY,0,5,0,1,1,100,0,3000,3000,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Fizzcrank Recon Pilot - OOC - wait 3 sec despawn (Phase 1)');
-- Cleanup EAI
DELETE FROM `creature_ai_scripts` WHERE `creature_id`=@ENTRY;
-- Cleanup gossip
UPDATE `gossip_menu_option` SET `action_script_id`=0 WHERE `menu_id`=@GOSSIP AND `id`=0;
DELETE FROM `gossip_scripts` WHERE `id`=@SCRIPT;

-- Glodrak Huntsniper SAI
SET @ENTRY  := 24657;
SET @GOSSIP := 10603;
SET @SCRIPT := 1060400;
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,1,62,0,100,0,@GOSSIP,0,0,0,11,66592,1,0,0,0,0,7,0,0,0,0,0,0,0, 'Glodrak Huntsniper - On gossip option select - cast spell'),
(@ENTRY,0,1,0,61,0,100,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Glodrak Huntsniper - On gossip option select - close gossip');
-- Cleanup gossip
UPDATE `gossip_menu_option` SET `action_script_id`=0 WHERE `menu_id`=@GOSSIP AND `id`=0;
DELETE FROM `gossip_scripts` WHERE `id`=@SCRIPT;
-- Goldark Snipehunter SAI
SET @ENTRY  := 23486;
SET @GOSSIP := 10604;
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,1,62,0,100,0,@GOSSIP,0,0,0,11,66592,1,0,0,0,0,7,0,0,0,0,0,0,0, 'Goldark Snipehunter - On gossip option select - cast spell'),
(@ENTRY,0,1,0,61,0,100,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Goldark Snipehunter - On gossip option select - close gossip');
-- Cleanup gossip
UPDATE `gossip_menu_option` SET `action_script_id`=0 WHERE `menu_id`=@GOSSIP AND `id`=0;

-- Pol Amberstill & Driz Tumblequick SAI
SET @ENTRY   := 24468;
SET @ENTRY1  := 24510;
SET @GOSSIP  := 8958;
SET @GOSSIP1 := 8960;
SET @SCRIPT  := 895800;
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry` IN (@ENTRY,@ENTRY1);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@ENTRY,@ENTRY1);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
-- Pol Amberstill
(@ENTRY,0,0,1,62,0,100,0,@GOSSIP,6,0,0,11,44262,1,0,0,0,0,7,0,0,0,0,0,0,0, 'Pol Amberstill - On gossip option select - cast spell'),
(@ENTRY,0,1,0,61,0,100,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Pol Amberstill - On gossip option select - close gossip'),
(@ENTRY,0,2,3,62,0,100,0,@GOSSIP1,0,0,0,11,44262,1,0,0,0,0,7,0,0,0,0,0,0,0, 'Pol Amberstill - On gossip option select - cast spell'),
(@ENTRY,0,3,0,61,0,100,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Pol Amberstill - On gossip option select - close gossip'),
-- Driz Tumblequick
(@ENTRY1,0,0,1,62,0,100,0,@GOSSIP,6,0,0,11,44262,1,0,0,0,0,7,0,0,0,0,0,0,0, 'Driz Tumblequick - On gossip option select - cast spell'),
(@ENTRY1,0,1,0,61,0,100,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Driz Tumblequick - On gossip option select - close gossip'),
(@ENTRY1,0,2,3,62,0,100,0,@GOSSIP1,0,0,0,11,44262,1,0,0,0,0,7,0,0,0,0,0,0,0, 'Driz Tumblequick - On gossip option select - cast spell'),
(@ENTRY1,0,3,0,61,0,100,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Driz Tumblequick - On gossip option select - close gossip');
-- Ckeanup gossip
UPDATE `gossip_menu_option` SET `action_script_id`=0 WHERE `menu_id`=@GOSSIP AND `id`=6;
UPDATE `gossip_menu_option` SET `action_script_id`=0 WHERE `menu_id`=@GOSSIP1 AND `id`=0;
DELETE FROM `gossip_scripts` WHERE `id`=@SCRIPT;

-- Steel Gate Chief Archaeologist SAI
SET @ENTRY  := 24399;
SET @GOSSIP := 8953;
SET @SCRIPT := 895300;
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,1,62,0,100,0,@GOSSIP,0,0,0,11,43533,1,0,0,0,0,7,0,0,0,0,0,0,0, 'Steel Gate Chief Archaeologist - On gossip option select - cast spell'),
(@ENTRY,0,1,0,61,0,100,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Steel Gate Chief Archaeologist - On gossip option select - close gossip');
-- Cleanup gossip
UPDATE `gossip_menu_option` SET `action_script_id`=0 WHERE `menu_id`=@GOSSIP AND `id`=0;
DELETE FROM `gossip_scripts` WHERE `id`=@SCRIPT;

-- Drakuru SAI
SET @ENTRY := 26423;
SET @GOSSIP := 21249;
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,1,62,0,100,0,@GOSSIP,0,0,0,33,27921,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Drakuru - On gossip option select - killcredit'),
(@ENTRY,0,1,0,61,0,100,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Drakuru - On gossip option select - close gossip');
-- Cleanup gossip
UPDATE `gossip_menu_option` SET `action_script_id`=0 WHERE `menu_id`=@GOSSIP AND `id`=0;
DELETE FROM `gossip_scripts` WHERE `id`=@GOSSIP;

-- Dread Captain DeMeza SAI
SET @ENTRY := 28048;
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,1,62,0,100,0,9647,0,0,0,11,50517,1,0,0,0,0,7,0,0,0,0,0,0,0, 'Dread Captain DeMeza - On gossip option select - cast spell'),
(@ENTRY,0,1,0,61,0,100,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Dread Captain DeMeza - On gossip option select - close gossip');
-- Cleanup gossip
UPDATE `gossip_menu_option` SET `action_script_id`=0 WHERE `menu_id`=9647 AND `id`=0;
DELETE FROM `gossip_scripts` WHERE `id`=9647;

-- Zidormi SAI
SET @ENTRY  := 31848;
SET @GOSSIP := 10131;
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,62,0,100,0,@GOSSIP,0,0,0,85,46343,2,0,0,0,0,1,0,0,0,0,0,0,0, 'Zidormi - On gossip option select - Player Cast Teleport to Caverns of Time on self');
-- Cleanup gossip
UPDATE `gossip_menu_option` SET `action_script_id`=0 WHERE `menu_id`=@GOSSIP;
DELETE FROM `gossip_scripts` WHERE `id`=@GOSSIP;

-- Darrok SAI
SET @ENTRY  := 27425;
SET @GOSSIP := 21250;
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,1,62,0,100,0,@GOSSIP,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Darrok - On gossip option select - Close gossip'),
(@ENTRY,0,1,2,61,0,100,0,0,0,0,0,85,48960,3,0,0,0,0,1,0,0,0,0,0,0,0, 'Darrok - On gossip option select - Cast Horde Log Ride 01 Begin on player'),
(@ENTRY,0,2,0,61,0,100,0,0,0,0,0,85,48961,3,0,0,0,0,1,0,0,0,0,0,0,0, 'Darrok - On gossip option select - Cast Log Ride Horde 00 on player');
-- Cleanup gossip
UPDATE `gossip_menu_option` SET `action_script_id`=0 WHERE `menu_id`=@GOSSIP;
DELETE FROM `gossip_scripts` WHERE `id`=2125100;

-- Stabled Argent Hippogryph SAI
SET @ENTRY  := 35117;
SET @GOSSIP := 10616;
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,62,0,100,0,@GOSSIP,0,0,0,11,66777,2,0,0,0,0,7,0,0,0,0,0,0,0, 'Stabled Argent Hippogryph - On gossip option select - Cast Mount Up on player');
-- Cleanup gossip
UPDATE `gossip_menu_option` SET `action_script_id`=0 WHERE `menu_id`=@GOSSIP;
DELETE FROM `gossip_scripts` WHERE `id`=1061600;

-- Arch Druid Lilliandra SAI
SET @ENTRY  := 30630;
SET @GOSSIP := 9991;
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,62,0,100,0,@GOSSIP,0,0,0,85,57536,0,0,0,0,0,19,30630,0,0,0,0,0,0, 'Arch Druid Lilliandra - On gossip option select - Player Cast Forcecast Portal: Moonglade on Arch Druid Lilliandra');
-- Cleanup gossip
UPDATE `gossip_menu_option` SET `action_script_id`=0 WHERE `menu_id`=@GOSSIP;
DELETE FROM `gossip_scripts` WHERE `id`=999200;

-- Librarian Tiare SAI
SET @ENTRY  := 30051;
SET @GOSSIP := 9626;
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,62,0,100,0,@GOSSIP,0,0,0,11,50135,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Librarian Tiare - On gossip option select - Cast Teleport - Coldarra, Transitus Shield to Amber Ledge on player');
-- Cleanup gossip
UPDATE `gossip_menu_option` SET `action_script_id`=0 WHERE `menu_id`=@GOSSIP;
DELETE FROM `gossip_scripts` WHERE `id`=962600;

-- Surristrasz SAI
SET @ENTRY  := 24795;
SET @GOSSIP := 9472;
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,1,62,0,100,0,@GOSSIP,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Surristrasz - On gossip option select - Close gossip'),
(@ENTRY,0,1,0,61,0,100,0,@GOSSIP,0,0,0,85,46064,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Surristrasz - On gossip option select - Player Cast Amber Ledge to Coldarra on self');
-- Cleanup gossip
UPDATE `gossip_menu_option` SET `action_script_id`=0 WHERE `menu_id`=@GOSSIP;
DELETE FROM `gossip_scripts` WHERE `id`=947200;

-- Jero'me SAI
SET @ENTRY  := 19882;
SET @GOSSIP := 8060;
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,62,0,100,0,@GOSSIP,1,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Jero''me - On gossip option select - Close gossip');
-- Cleanup gossip
UPDATE `gossip_menu_option` SET `action_script_id`=0 WHERE `menu_id`=@GOSSIP;
DELETE FROM `gossip_scripts` WHERE `id`=806000;

-- Greer Orehammer SAI
SET @ENTRY  := 23859;
SET @GOSSIP := 9546;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,4,0,100,0,0,0,0,0,80,2385900,0,2,0,0,0,1,0,0,0,0,0,0,0, 'Greer Orehammer - On aggro - Run Script'),
(@ENTRY,0,1,2,62,0,100,0,@GOSSIP,1,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Greer Orehammer - On gossip option select - Close gossip'),
(@ENTRY,0,2,3,61,0,100,0,0,0,0,0,56,33634,10,0,0,0,0,7,0,0,0,0,0,0,0, 'Greer Orehammer - On gossip option select - give player 10 Orehammer''s Precision Bombs'),
(@ENTRY,0,3,0,61,0,100,0,0,0,0,0,52,745,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Greer Orehammer - On gossip option select - Plague This Taxi Start');
-- Cleanup gossip
UPDATE `gossip_menu_option` SET `action_script_id`=0 WHERE `menu_id`=@GOSSIP;
DELETE FROM `gossip_scripts` WHERE `id`=954601;

-- Handler Marnlek SAI
SET @ENTRY  := 40204;
SET @GOSSIP := 11345;
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,1,62,0,100,0,@GOSSIP,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Handler Marnlek - On gossip option 0 select - Close gossip'),
(@ENTRY,0,1,0,61,0,100,0,0,0,0,0,11,74978,3,0,0,0,0,7,0,0,0,0,0,0,0, 'Handler Marnlek - On gossip option 0 select - Cast Echo Isles: Unlearned Spy Frog Taxi on player'),
(@ENTRY,0,2,3,62,0,100,0,@GOSSIP,1,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Handler Marnlek - On gossip option 1 select - Close gossip'),
(@ENTRY,0,3,0,61,0,100,0,0,0,0,0,11,75421,3,0,0,0,0,7,0,0,0,0,0,0,0, 'Handler Marnlek - On gossip option 1 select - Cast Echo Isles: Unlearned Troll Recruit Taxi on player'),
(@ENTRY,0,4,5,62,0,100,0,@GOSSIP,2,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Handler Marnlek - On gossip option 2 select - Close gossip'),
(@ENTRY,0,5,0,61,0,100,0,0,0,0,0,11,75422,3,0,0,0,0,7,0,0,0,0,0,0,0, 'Handler Marnlek - On gossip option 2 select - Cast Echo Isles: Unlearned Troll Battle Taxi on player');
-- Cleanup gossip
UPDATE `gossip_menu_option` SET `action_script_id`=0 WHERE `menu_id`=@GOSSIP;
DELETE FROM `gossip_scripts` WHERE `id` IN (1134500,1134501,1134502);




-- Pathing for Ol' Sooty Entry: 1225
SET @NPC := 8877;
SET @PATH := @NPC * 10;
UPDATE `creature` SET `spawndist`=0,`MovementType`=2,`position_x`=-5679.014160,`position_y`=-3185.046875,`position_z`=319.508057 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`bytes2`,`mount`,`auras`) VALUES (@NPC,@PATH,1,0, '');
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`delay`,`move_flag`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-5716.181152,-3110.810791,316.686523,0,0,0,100,0),
(@PATH,2,-5716.187012,-3093.080078,325.600677,0,0,0,100,0),
(@PATH,3,-5712.214355,-3090.297607,327.738647,0,0,0,100,0),
(@PATH,4,-5705.484375,-3092.523438,329.362366,0,0,0,100,0),
(@PATH,5,-5681.826660,-3110.568848,338.121887,0,0,0,100,0),
(@PATH,6,-5659.498535,-3122.215576,344.336151,0,0,0,100,0),
(@PATH,7,-5639.585938,-3124.536133,348.404938,0,0,0,100,0),
(@PATH,8,-5618.112793,-3110.905762,360.618225,0,0,0,100,0),
(@PATH,9,-5621.486816,-3096.315918,368.247772,0,0,0,100,0),
(@PATH,10,-5632.212891,-3078.608398,374.990936,0,0,0,100,0),
(@PATH,11,-5629.793457,-3056.124023,384.465576,0,0,0,100,0),
(@PATH,12,-5642.278809,-3036.872314,385.471649,0,0,0,100,0),
(@PATH,13,-5609.369141,-3006.883301,386.288177,0,0,0,100,0),
(@PATH,14,-5643.634277,-3036.388672,385.531891,0,0,0,100,0),
(@PATH,15,-5630.174805,-3057.015869,384.385712,0,0,0,100,0),
(@PATH,16,-5629.840332,-3065.496338,381.129578,0,0,0,100,0),
(@PATH,17,-5634.866211,-3078.448975,374.489044,0,0,0,100,0),
(@PATH,18,-5620.416504,-3101.081543,364.819855,0,0,0,100,0),
(@PATH,19,-5624.629395,-3117.040527,354.493805,0,0,0,100,0),
(@PATH,20,-5644.949707,-3125.081787,347.271362,0,0,0,100,0),
(@PATH,21,-5660.741699,-3121.580566,343.975922,0,0,0,100,0),
(@PATH,22,-5676.210938,-3111.586914,340.021484,0,0,0,100,0),
(@PATH,23,-5691.895508,-3102.994385,333.646698,0,0,0,100,0),
(@PATH,24,-5711.662109,-3088.433594,328.761566,0,0,0,100,0),
(@PATH,25,-5717.663574,-3099.033691,321.686920,0,0,0,100,0),
(@PATH,26,-5705.214844,-3132.324219,315.837585,0,0,0,100,0),
(@PATH,27,-5679.014160,-3185.046875,319.508057,0,0,0,100,0);

-- Thargold Ironwing SAI
SET @ENTRY  := 29154;
SET @GOSSIP := 9776;
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,1,62,0,100,0,@GOSSIP,0,0,0,11,53335,1,0,0,0,0,7,0,0,0,0,0,0,0, 'Thargold Ironwing - On gossip option select - cast spell'),
(@ENTRY,0,1,0,61,0,100,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Thargold Ironwing - On gossip option select - close gossip');
-- Cleanup gossip
UPDATE `gossip_menu_option` SET `action_script_id`=0 WHERE `menu_id`=@GOSSIP;
DELETE FROM `gossip_scripts` WHERE `id` IN (977600);
*/
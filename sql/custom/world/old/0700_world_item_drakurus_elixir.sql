-- [SQL] Items - Drakuru's Elixir fixed and will now summon Image of Drakuru at each brazier if you have the right Mojo
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 47110;
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(47110, 47150, 0, "Summon Drakuru's Image - Zim'bo's Mojo"),
(47110, 47118, 0, "Summon Drakuru's Image - Frozen Mojo"),
(47110, 47317, 0, "Summon Drakuru's Image - Desperate Mojo"),
(47110, 47406, 0, "Summon Drakuru's Image - Sacred Mojo"),
(47110, 50440, 0, "Summon Drakuru's Image - Enduring Mojo");
DELETE FROM `conditions` WHERE `SourceEntry` IN (47150, 47118, 47317, 47406, 50440) AND `SourceTypeOrReferenceId` = 17;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 47150, 0, 2, 35836, 5, 0, 0, "", "Zim'bo's Mojo Reagent Check"),
(17, 0, 47118, 0, 2, 35799, 5, 0, 0, "", "Frozen Mojo Reagent Check"),
(17, 0, 47317, 0, 2, 36743, 5, 0, 0, "", "Desperate Mojo Reagent Check"),
(17, 0, 47406, 0, 2, 36758, 5, 0, 0, "", "Sacred Mojo Reagent Check"),
(17, 0, 50440, 0, 2, 38303, 5, 0, 0, "", "Enduring Mojo Reagent Check");
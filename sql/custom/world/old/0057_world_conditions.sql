UPDATE conditions SET `comment` = 'Forbidden rewarded quest for spellclick', NegativeCondition = 1 WHERE `comment` = 'Required quest rewarded for spellclick' AND ElseGroup <> 0;

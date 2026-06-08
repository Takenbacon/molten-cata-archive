delete from spell_linked_spell where spell_trigger = -37536;
insert into spell_linked_spell (spell_trigger, spell_effect, type, comment)
values
  (-37536, -58157, 0, 'Remove Improved Battle Shout bonus when trinket is unequipped');

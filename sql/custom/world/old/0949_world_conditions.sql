delete from conditions where SourceTypeOrReferenceId = 13 and SourceEntry in (24390, 24391);
insert into conditions (SourceTypeOrReferenceId, SourceGroup, SourceEntry, ElseGroup, ConditionTypeOrReference, ConditionValue1, ConditionValue2, Comment)
values
  (13, 2, 24390, 0, 31, 5, 208779, 'Battle for Gilneas - Opening - Lighthouse Banner'),
  (13, 2, 24390, 1, 31, 5, 208785, 'Battle for Gilneas - Opening - Waterworks Banner'),
  (13, 2, 24390, 2, 31, 5, 208782, 'Battle for Gilneas - Opening - Mine Banner'),
  (13, 1, 24391, 0, 31, 5, 208779, 'Battle for Gilneas - Opening (triggered) - Lighthouse Banner'),
  (13, 1, 24391, 1, 31, 5, 208785, 'Battle for Gilneas - Opening (triggered) - Waterworks Banner'),
  (13, 1, 24391, 2, 31, 5, 208782, 'Battle for Gilneas - Opening (triggered) - Mine Banner');

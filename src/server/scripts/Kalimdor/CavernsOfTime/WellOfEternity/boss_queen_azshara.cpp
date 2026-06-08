#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "CreatureTextMgr.h"
#include "well_of_eternity.h"

enum
{
    ACTION_TOTAL_OBEDIENCE      = -101,
    ACTION_ENGAGE               = -102,
    ACTION_MAGUS_DIED           = -103,
    ACTION_HAND_OF_THE_QUEEN    = -104,
    ACTION_FLY_AWAY             = -105,
    ACTION_BAT_ON_POSITION      = -106,
    ACTION_PLAYER_KILLED        = -107,

    TYPE_MAGUS_ID               = 101,
    TYPE_HANDMAIDEN_ID          = 102,

    MAGUS_WAVE_ID_1             = 1,
    MAGUS_WAVE_ID_2             = 2,
    MAGUS_WAVE_ID_3             = 3,
};

struct MagusEntrySpawn
{
    uint8 magusId;
    uint32 entry;
    Position pos;
};

const MagusEntrySpawn MagusSP[6] =
{
    { MAGUS_WAVE_ID_1, 54882, { 3453.032f, -5282.743f, 230.032f, 4.451f } },
    { MAGUS_WAVE_ID_1, 54883, { 3443.538f, -5280.365f, 230.032f, 4.660f } },
    { MAGUS_WAVE_ID_2, 54882, { 3435.587f, -5278.346f, 230.032f, 4.503f } },
    { MAGUS_WAVE_ID_2, 54884, { 3461.142f, -5283.172f, 230.032f, 4.311f } },
    { MAGUS_WAVE_ID_3, 54883, { 3469.728f, -5282.427f, 230.032f, 4.538f } },
    { MAGUS_WAVE_ID_3, 54884, { 3428.428f, -5274.594f, 230.032f, 4.206f } },
};

const Position HandmaidenSP[2] =
{
    { 3468.075f, -5231.182f, 230.658f, 4.485496f },
    { 3451.615f, -5226.769f, 230.658f, 4.485496f },
};

const Position ShadowbatSP = { 3401.393f, -5227.806f, 250.6169f, 5.741323f };

const G3D::Vector2 RoomCenter = { 3459.464f, -5239.582f };

class boss_queen_azshara : public CreatureScript
{
    public:
        boss_queen_azshara() : CreatureScript("boss_queen_azshara") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        class ExploiterCheck
        {
            public:
                bool operator()(Player* target) const
                {
                    return (target->GetExactDist2d(RoomCenter.x, RoomCenter.y) > 60.f);
                }
        };

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, TYPE_QUEEN_AZSHARA)
                , exploitersChecker(creature)
            { }

            enum
            {
                EVENT_TOTAL_OBEDIENCE           = 1,
                EVENT_TOTAL_OBEDIENCE_DONE      = 2,
                EVENT_SERVANT_OF_THE_QUEEN      = 3,
                EVENT_CALL_MAGI_WAVE_1          = 4,
                EVENT_CALL_MAGI_WAVE_2          = 5,
                EVENT_CALL_MAGI_WAVE_3          = 6,
                EVENT_MAGUS_ANSWER_1            = 7,
                EVENT_MAGUS_ANSWER_2            = 8,
                EVENT_MAGUS_ANSWER_3            = 9,
                EVENT_MAGI_GO_1                 = 10,
                EVENT_MAGI_GO_2                 = 11,
                EVENT_MAGI_GO_3                 = 12,

                ACTION_DONE                     = 1,
                ACTION_WALK_AWAY                = 2,
                ACTION_CALL_RIDERS              = 3,
                ACTION_ENTER_THE_BAT            = 4,
                ACTION_SAY_NOBLE_VAROTHEN       = 5,
                ACTION_FLY_AWAY                 = 6,

                SAY_INTRO                       = 1,
                SAY_CALL_MAGUS_1                = 2,
                SAY_CALL_MAGUS_2                = 3,
                SAY_CALL_MAGUS_3                = 4,
                SAY_SERVANT                     = 5,
                SAY_TOTAL_OBEDIENCE_1           = 6,
                SAY_TOTAL_OBEDIENCE_2           = 7,
                SAY_TOTAL_OBEDIENCE_INTERRUPT   = 8,
                SAY_ENOUGH                      = 9,
                SAY_RIDERS                      = 10,
                SAY_VAROTHEN                    = 11,
                SAY_WIPE                        = 12,
                SAY_KILL_PLAYER                 = 13,
            };

            ExploitersChecker<ExploiterCheck> exploitersChecker;
            ObjectGuid magusGUID[6];
            ObjectGuid shadowbatGUID;
            uint8 activeMagiCount;
            uint8 aliveMagiCount;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
                me->setActive(true);
            }

            void Reset()
            {
                _Reset();
                me->SetReactState(REACT_PASSIVE);
                aliveMagiCount = 6;
                activeMagiCount = 0;
                shadowbatGUID.Clear();
                me->CastSpell(me, 102915, false);
                exploitersChecker.Reset();

                for (uint8 i = 0; i < 6; ++i)
                {
                    if (Creature* magus = ObjectAccessor::GetCreature(*me, magusGUID[i]))
                    {
                        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, magus);
                        magus->DespawnOrUnsummon();
                    }
                }

                for (uint8 i = 0; i < 6; ++i)
                {
                    if (Creature* magus = me->SummonCreature(MagusSP[i].entry, MagusSP[i].pos))
                    {
                        magusGUID[i] = magus->GetGUID();

                        if (magus->IsAIEnabled())
                            magus->AI()->SetData(TYPE_MAGUS_ID, MagusSP[i].magusId);
                    }
                }
            }

            void EnterEvadeMode() override
            {
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                sCreatureTextMgr->SendChat(me, SAY_WIPE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                me->CastSpell((Unit*)NULL, 105560, true);
                ScriptedAI::EnterEvadeMode();
            }

            void JustSummoned(Creature* summoned)
            {
                if (summoned->GetEntry() == 54728)
                {
                    summons.Summon(summoned);

                    if (me->IsInCombat())
                        summoned->SetInCombatWithZone();
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_TOTAL_OBEDIENCE:
                        events.ScheduleEvent(EVENT_TOTAL_OBEDIENCE_DONE, 0);
                        break;
                    case ACTION_MAGUS_DIED:
                        {
                            if (aliveMagiCount)
                                --aliveMagiCount;

                            if (activeMagiCount)
                                --activeMagiCount;

                            if (!activeMagiCount)
                            {
                                switch (aliveMagiCount)
                                {
                                    case 4:
                                        me->CastStop();
                                        events.ScheduleEvent(EVENT_CALL_MAGI_WAVE_2, 0);
                                        events.RescheduleEvent(EVENT_SERVANT_OF_THE_QUEEN, urand(10000, 20000));
                                        events.RescheduleEvent(EVENT_TOTAL_OBEDIENCE, urand(15000, 30000));
                                        break;
                                    case 2:
                                        me->CastStop();
                                        events.ScheduleEvent(EVENT_CALL_MAGI_WAVE_3, 0);
                                        events.RescheduleEvent(EVENT_SERVANT_OF_THE_QUEEN, urand(10000, 20000));
                                        events.RescheduleEvent(EVENT_TOTAL_OBEDIENCE, urand(15000, 30000));
                                        break;
                                    case 0:
                                        events.Reset();
                                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DONE), me->m_Events.CalculateTime(0));
                                        break;
                                }
                            }
                        }
                        break;
                    case ACTION_HAND_OF_THE_QUEEN:
                        Talk(SAY_SERVANT);
                        break;
                    case ACTION_BAT_ON_POSITION:
                        instance->SetData(TYPE_QUEEN_AZSHARA, DONE);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENTER_THE_BAT), me->m_Events.CalculateTime(1500));
                        break;
                    case ACTION_PLAYER_KILLED:
                        sCreatureTextMgr->SendChat(me, SAY_KILL_PLAYER, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                        break;
                    case ACTION_DONE:
                        {
                            Talk(SAY_ENOUGH);
                            _JustDied();
                            me->CombatStop();
                            me->CastStop();
                            me->CastSpell((Unit*)NULL, 105560, false);
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                            exploitersChecker.Reset();
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_WALK_AWAY), me->m_Events.CalculateTime(8000));

                            for (uint8 i = 0; i < 2; ++i)
                                if (Creature* handmaiden = me->SummonCreature(54645, HandmaidenSP[i]))
                                    if (handmaiden->IsAIEnabled())
                                        handmaiden->AI()->SetData(TYPE_HANDMAIDEN_ID, i);
                        }
                        break;
                    case ACTION_WALK_AWAY:
                        me->RemoveAllAuras();
                        me->GetMotionMaster()->MoveSplinePoint(3455.07f, -5250.77f, 229.949f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CALL_RIDERS), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                    case ACTION_CALL_RIDERS:
                        {
                            if (Creature* bat = me->SummonCreature(57117, ShadowbatSP))
                                shadowbatGUID = bat->GetGUID();

                            Talk(SAY_RIDERS);
                        }
                        break;
                    case ACTION_ENTER_THE_BAT:
                        {
                            if (Creature* bat = ObjectAccessor::GetCreature(*me, shadowbatGUID))
                                me->CastSpell(bat, 93970 ,false);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_NOBLE_VAROTHEN), me->m_Events.CalculateTime(2000));
                        }
                        break;
                    case ACTION_SAY_NOBLE_VAROTHEN:
                        sCreatureTextMgr->SendChat(me, SAY_VAROTHEN, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FLY_AWAY), me->m_Events.CalculateTime(1000));
                        break;
                    case ACTION_FLY_AWAY:
                        {
                            if (Creature* bat = ObjectAccessor::GetCreature(*me, shadowbatGUID))
                                if (bat->IsAIEnabled())
                                    bat->AI()->DoAction(ACTION_FLY_AWAY);

                            me->DespawnOrUnsummon(10000);
                        }
                        break;
                }
            }

            bool IsImmunedToDamage(SpellInfo const* spellInfo) const
            {
                if ((spellInfo->Effects[EFFECT_0].Effect == SPELL_EFFECT_INTERRUPT_CAST ||
                    spellInfo->Effects[EFFECT_1].Effect == SPELL_EFFECT_INTERRUPT_CAST ||
                    spellInfo->Effects[EFFECT_2].Effect == SPELL_EFFECT_INTERRUPT_CAST))
                    if (Spell* spell = me->GetCurrentSpell(CURRENT_GENERIC_SPELL))
                        if (spell->GetSpellInfo()->Id == 103241)
                            return false;

                return CreatureAI::IsImmunedToDamage(spellInfo);
            }

            bool IsImmunedToSpell(SpellInfo const* spellInfo) const
            {
                if ((spellInfo->Effects[EFFECT_0].Effect == SPELL_EFFECT_INTERRUPT_CAST ||
                    spellInfo->Effects[EFFECT_1].Effect == SPELL_EFFECT_INTERRUPT_CAST ||
                    spellInfo->Effects[EFFECT_2].Effect == SPELL_EFFECT_INTERRUPT_CAST))
                {
                    if (Spell* spell = me->GetCurrentSpell(CURRENT_GENERIC_SPELL))
                    {
                        if (spell->GetSpellInfo()->Id == 103241)
                        {
                            Talk(SAY_TOTAL_OBEDIENCE_INTERRUPT);
                            return false;
                        }
                    }
                }

                return CreatureAI::IsImmunedToSpell(spellInfo);
            }

            bool IsImmunedToSpellEffect(SpellInfo const* spellInfo, uint32 index) const
            {
                if (spellInfo->Effects[index].Effect == SPELL_EFFECT_INTERRUPT_CAST)
                    if (Spell* spell = me->GetCurrentSpell(CURRENT_GENERIC_SPELL))
                        if (spell->GetSpellInfo()->Id == 103241)
                            return false;

                return CreatureAI::IsImmunedToSpellEffect(spellInfo, index);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                damage = 0;
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(SAY_INTRO);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                events.ScheduleEvent(EVENT_CALL_MAGI_WAVE_1, 10000);
                events.ScheduleEvent(EVENT_SERVANT_OF_THE_QUEEN, urand(15000, 30000));
                events.ScheduleEvent(EVENT_TOTAL_OBEDIENCE, urand(25000, 50000));
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

                for (uint8 i = 0; i < 6; ++i)
                    if (Creature* magus = ObjectAccessor::GetCreature(*me, magusGUID[i]))
                        magus->DespawnOrUnsummon();
            }

            bool UpdateAzsharaVictim()
            {
                if (!me->IsInCombat() || me->IsInEvadeMode())
                    return false;

                ThreatContainer::StorageType const& threatlist = me->getThreatManager().getThreatList();

                for (auto i = threatlist.begin(); i != threatlist.end(); ++i)
                    if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                        if (target->GetTypeId() == TYPEID_PLAYER
                            && target->IsAlive()
                            && (me->IsHostileTo(target) || !target->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PVP_ATTACKABLE)))
                            return true;

                EnterEvadeMode();
                return false;
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateAzsharaVictim())
                    return;

                exploitersChecker.Update(diff);

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_TOTAL_OBEDIENCE:
                            Talk(SAY_TOTAL_OBEDIENCE_1);
                            sCreatureTextMgr->SendChat(me, SAY_TOTAL_OBEDIENCE_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            me->CastSpell((Unit*)NULL, 103241, false);
                            events.ScheduleEvent(EVENT_TOTAL_OBEDIENCE, urand(25000, 50000));
                            break;
                        case EVENT_TOTAL_OBEDIENCE_DONE:
                            {
                                EntryCheckPredicate pred(54728);
                                summons.DoAction(ACTION_TOTAL_OBEDIENCE, pred);
                                events.Reset();
                            }
                            break;
                        case EVENT_SERVANT_OF_THE_QUEEN:
                            me->CastSpell((Unit*)NULL, 102334, false);
                            events.ScheduleEvent(EVENT_SERVANT_OF_THE_QUEEN, urand(15000, 30000));
                            break;
                        case EVENT_CALL_MAGI_WAVE_1:
                            Talk(SAY_CALL_MAGUS_1);
                            events.ScheduleEvent(EVENT_MAGUS_ANSWER_1, 6000);
                            break;
                        case EVENT_MAGUS_ANSWER_1:
                            me->CastSpell((Unit*)NULL, 102681, false);
                            events.ScheduleEvent(EVENT_MAGI_GO_1, 2000);
                            break;
                        case EVENT_MAGI_GO_1:
                            {
                                for (uint8 i = 0; i < 2; ++i)
                                    if (Creature* magus = ObjectAccessor::GetCreature(*me, magusGUID[i]))
                                        if (magus->IsAIEnabled())
                                            magus->AI()->DoAction(ACTION_ENGAGE);

                                activeMagiCount += 2;
                                events.ScheduleEvent(EVENT_CALL_MAGI_WAVE_2, 40000);
                            }
                            break;
                        case EVENT_CALL_MAGI_WAVE_2:
                            Talk(SAY_CALL_MAGUS_2);
                            events.ScheduleEvent(EVENT_MAGUS_ANSWER_2, 6000);
                            break;
                        case EVENT_MAGUS_ANSWER_2:
                            me->CastSpell((Unit*)NULL, 102684, false);
                            events.ScheduleEvent(EVENT_MAGI_GO_2, 2000);
                            break;
                        case EVENT_MAGI_GO_2:
                            {
                                for (uint8 i = 2; i < 4; ++i)
                                    if (Creature* magus = ObjectAccessor::GetCreature(*me, magusGUID[i]))
                                        if (magus->IsAIEnabled())
                                            magus->AI()->DoAction(ACTION_ENGAGE);

                                activeMagiCount += 2;
                                events.ScheduleEvent(EVENT_CALL_MAGI_WAVE_3, 40000);
                            }
                            break;
                        case EVENT_CALL_MAGI_WAVE_3:
                            Talk(SAY_CALL_MAGUS_3);
                            events.ScheduleEvent(EVENT_MAGUS_ANSWER_3, 6000);
                            break;
                        case EVENT_MAGUS_ANSWER_3:
                            me->CastSpell((Unit*)NULL, 102685, false);
                            events.ScheduleEvent(EVENT_MAGI_GO_3, 2000);
                            break;
                        case EVENT_MAGI_GO_3:
                            {
                                for (uint8 i = 4; i < 6; ++i)
                                    if (Creature* magus = ObjectAccessor::GetCreature(*me, magusGUID[i]))
                                        if (magus->IsAIEnabled())
                                            magus->AI()->DoAction(ACTION_ENGAGE);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_azshara_enchanted_magus_fire : public CreatureScript
{
    public:
        npc_azshara_enchanted_magus_fire() : CreatureScript("npc_azshara_enchanted_magus_fire") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , magusId(0)
            { }

            enum
            {
                EVENT_FIREBALL      = 1,
                EVENT_FIREBOMB      = 2,
                EVENT_BLAST_WAVE    = 3,
            };

            InstanceScript* instance;
            EventMap events;
            uint8 magusId;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                Reset();
                me->setActive(true);
            }

            void Reset()
            {
                events.Reset();
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->CastSpell(me, 110494, false);
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_MAGUS_ID)
                    magusId = data;
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_MAGUS_ID)
                    return magusId;

                return 0;
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ENGAGE)
                {
                    me->CastStop();
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetInCombatWithZone();
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                events.ScheduleEvent(EVENT_FIREBOMB, 250);
                events.ScheduleEvent(EVENT_FIREBALL, 500);
                events.ScheduleEvent(EVENT_BLAST_WAVE, urand(3500, 7000));
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACTION_PLAYER_KILLED);
            }

            void JustDied(Unit* /*killer*/)
            {
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                events.Reset();

                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->DoAction(ACTION_MAGUS_DIED);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FIREBALL:
                            me->CastSpell(me->GetVictim(), 102265, false);
                            events.ScheduleEvent(EVENT_FIREBALL, 3000);
                            break;
                        case EVENT_FIREBOMB:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 150.0f, true))
                                    me->CastSpell(target, 102482, false);

                                events.ScheduleEvent(EVENT_FIREBOMB, urand(5000, 10000));
                            }
                            break;
                        case EVENT_BLAST_WAVE:
                            me->CastSpell(me, 102483, true);
                            events.ScheduleEvent(EVENT_BLAST_WAVE, urand(7000, 14000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_azshara_enchanted_magus_frost : public CreatureScript
{
    public:
        npc_azshara_enchanted_magus_frost() : CreatureScript("npc_azshara_enchanted_magus_frost") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , magusId(0)
            { }

            enum
            {
                EVENT_BLADES_OF_ICE = 1,
                EVENT_ICE_FLING     = 2,
                EVENT_COLDFLAME     = 3,
            };

            InstanceScript* instance;
            EventMap events;
            uint8 magusId;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                Reset();
                me->setActive(true);
            }

            void Reset()
            {
                events.Reset();
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->CastSpell(me, 110492, false);
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_MAGUS_ID)
                    magusId = data;
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_MAGUS_ID)
                    return magusId;

                return 0;
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ENGAGE)
                {
                    me->CastStop();
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetInCombatWithZone();
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                events.ScheduleEvent(EVENT_ICE_FLING, urand(1500, 3000));
                events.ScheduleEvent(EVENT_COLDFLAME, urand(3500, 7000));
                events.ScheduleEvent(EVENT_BLADES_OF_ICE, urand(5000, 10000));
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACTION_PLAYER_KILLED);
            }

            void JustDied(Unit* /*killer*/)
            {
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                events.Reset();

                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->DoAction(ACTION_MAGUS_DIED);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ICE_FLING:
                            me->CastSpell((Unit*)NULL, 102478, false);
                            events.ScheduleEvent(EVENT_ICE_FLING, urand(3500, 7000));
                            break;
                        case EVENT_COLDFLAME:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f, true))
                                {
                                    me->StopMoving();
                                    me->SetFacingTo(me->GetAngle(target));
                                    me->CastSpell(target, 102465, false);
                                }

                                events.ScheduleEvent(EVENT_COLDFLAME, urand(10000, 20000));
                            }
                            break;
                        case EVENT_BLADES_OF_ICE:
                            me->CastSpell((Unit*)NULL, 102476, false);
                            events.ScheduleEvent(EVENT_BLADES_OF_ICE, urand(10000, 20000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_azshara_enchanted_magus_arcane : public CreatureScript
{
    public:
        npc_azshara_enchanted_magus_arcane() : CreatureScript("npc_azshara_enchanted_magus_arcane") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , magusId(0)
            { }

            enum
            {
                EVENT_ARCANE_BOMB   = 1,
                EVENT_ARCANE_SHOCK  = 2,
            };

            InstanceScript* instance;
            EventMap events;
            uint8 magusId;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                Reset();
                me->setActive(true);
            }

            void Reset()
            {
                events.Reset();
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->CastSpell(me, 110495, false);
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_MAGUS_ID)
                    magusId = data;
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_MAGUS_ID)
                    return magusId;

                return 0;
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ENGAGE)
                {
                    me->CastStop();
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetInCombatWithZone();
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                events.ScheduleEvent(EVENT_ARCANE_BOMB, urand(3500, 7000));
                events.ScheduleEvent(EVENT_ARCANE_SHOCK, urand(1500,3000));
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACTION_PLAYER_KILLED);
            }

            void JustDied(Unit* /*killer*/)
            {
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                events.Reset();

                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->DoAction(ACTION_MAGUS_DIED);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ARCANE_BOMB:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f, true))
                                {
                                    me->CastSpell(target, 102454, false);
                                    me->CastSpell(target, 102453, false);
                                }

                                events.ScheduleEvent(EVENT_ARCANE_BOMB, urand(10000, 20000));
                            }
                            break;
                        case EVENT_ARCANE_SHOCK:
                            me->CastSpell(me, 102463, true);
                            events.ScheduleEvent(EVENT_ARCANE_SHOCK, urand(7000, 14000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_azshara_arcane_bomb : public CreatureScript
{
    public:
        npc_azshara_arcane_bomb() : CreatureScript("npc_azshara_arcane_bomb") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_BOOM = 1,
            };

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->CastSpell(me, 109122, false);

                float x, y, z;
                me->GetPosition(x, y, z);
                z -= 15.f;

                Movement::MoveSplineInit init(me);
                init.MoveTo(x, y, z, false);
                init.SetWalk(false);
                init.SetFly();
                init.SetSmooth();
                init.SetVelocity(2.25f);
                init.Launch();

                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BOOM), me->m_Events.CalculateTime(me->GetSplineDuration()));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_BOOM)
                {
                    me->RemoveAllAuras();
                    me->CastSpell((Unit*)NULL, 102455, false);

                    if (Creature* bomb = me->FindNearestCreature(54865, 5.f))
                        bomb->RemoveAllAuras();
                }
            }
        };
};

const float AzsharaSP[3] = { 3459.464f, -5239.582f, 230.658f };

class npc_azshara_hand_of_the_queen : public CreatureScript
{
    public:
        npc_azshara_hand_of_the_queen() : CreatureScript("npc_azshara_hand_of_the_queen") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , totalObedience(false)
            { }

            enum
            {
                ACTION_KNEEL    = 1,
                ACTION_DIE      = 2,
            };

            bool totalObedience;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
            }

            void OnControlVehicle(Unit* base, int8 /*seatId*/, bool apply)
            {
                if (apply)
                    me->CastSpell(base, 102333, false);
            }

            void BeforeDied(Unit* /*killer*/)
            {
                me->CastSpell((Unit*)NULL, 102345, false);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_TOTAL_OBEDIENCE:
                        {
                            if (Unit* puppet = me->GetVehicleBase())
                            {
                                totalObedience = true;

                                if (Unit* victim = puppet->GetVictim())
                                    puppet->SendMeleeAttackStop(victim->GetGUID());

                                puppet->ClearUnitState(UNIT_STATE_MELEE_ATTACKING);
                                puppet->SetSheath(SHEATH_STATE_UNARMED);

                                float x, y, dist, speed, angle;
                                angle = puppet->GetAngle(AzsharaSP[0], AzsharaSP[1]);
                                angle += M_PI;
                                x = AzsharaSP[0] + 3.f * std::cos(angle);
                                y = AzsharaSP[1] + 3.f * std::sin(angle);
                                dist = puppet->GetExactDist2d(x, y);
                                speed = dist / 5;

                                puppet->GetMotionMaster()->MoveSplinePoint(x, y, AzsharaSP[2], speed);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_KNEEL), me->m_Events.CalculateTime(puppet->GetSplineDuration()));
                            }
                        }
                        break;
                    case ACTION_KNEEL:
                        {
                            if (Unit* puppet = me->GetVehicleBase())
                            {
                                puppet->RemoveAura(102312);
                                puppet->CastSpell(puppet, 101394, false);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DIE), me->m_Events.CalculateTime(1000));
                        }
                        break;
                    case ACTION_DIE:
                        {
                            if (Unit* puppet = me->GetVehicleBase())
                                me->Kill(puppet);

                            me->DespawnOrUnsummon();
                        }
                        break;
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (totalObedience)
                    damage = 0;
            }
        };
};

class npc_azshara_royal_handmaiden : public CreatureScript
{
    public:
        npc_azshara_royal_handmaiden() : CreatureScript("npc_azshara_royal_handmaiden") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , handmaidenId(0)
            { }

            enum
            {
                ACTION_START_MOVEMENT   = 1,
                ACTION_KNEEL            = 2,
            };

            uint8 handmaidenId;

            void Reset()
            {
                me->CastSpell(me, 102238, false);
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_HANDMAIDEN_ID && data < 2)
                {
                    handmaidenId = data;
                    me->SetReactState(REACT_PASSIVE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->CastSpell(me, 102415, false);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_MOVEMENT), me->m_Events.CalculateTime(1000));
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_MOVEMENT:
                        me->GetMotionMaster()->MoveSplinePath(handmaidenId, false, true, 0.f, false, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_KNEEL), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                        break;
                    case ACTION_KNEEL:
                        {
                            float facingAngle[2]=
                            {
                                4.380776f,
                                4.502949f,
                            };

                            me->SetFacingTo(facingAngle[handmaidenId]);
                            me->SetStandState(UNIT_STAND_STATE_KNEEL);
                        }
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
            }

            void BeforeDied(Unit* /*who*/)
            {
                ThreatContainer::StorageType const& threatList = me->getThreatManager().getThreatList();

                for (auto i = threatList.begin(); i != threatList.end(); ++i)
                    if (Player* player = ObjectAccessor::GetPlayer((*me), (*i)->getUnitGuid()))
                        if (player->GetQuestStatus(QUEST_DOCUMENTING_THE_TIMEWAYS) == QUEST_STATUS_INCOMPLETE)
                            player->m_Events.AddEvent(new DelayEventCastSpell(player, 109270, me->GetGUID()), me->m_Events.CalculateTime(1000));
            }

            void JustDied(Unit* /*killer*/)
            {
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_azshara_shadowbat : public CreatureScript
{
    public:
        npc_azshara_shadowbat() : CreatureScript("npc_azshara_shadowbat") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature): ScriptedAI(creature) { }

            enum
            {
                EVENT_INITIALIZE    = 1,
                EVENT_FLY_TO_QUUEN  = 2,
                EVENT_SET_FACING    = 3,

                SAY_QUEEN           = 1,
            };

            EventMap events;
            ObjectGuid varothenGUID;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->CastSpell(me, 103714, false);
                me->setActive(true);
                events.ScheduleEvent(EVENT_INITIALIZE, 250);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_FLY_AWAY)
                {
                    me->GetMotionMaster()->MoveSplinePath(2, true, false);
                    me->DespawnOrUnsummon(10000);

                    if (Creature* varothen = ObjectAccessor::GetCreature(*me, varothenGUID))
                        varothen->DespawnOrUnsummon(10000);
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_INITIALIZE:
                            {
                                if (Creature* varothen = me->SummonCreature(57118, *me))
                                {
                                    varothenGUID = varothen->GetGUID();
                                    varothen->EnterVehicle(me);
                                }

                                events.ScheduleEvent(EVENT_FLY_TO_QUUEN, 250);
                            }
                            break;
                        case EVENT_FLY_TO_QUUEN:
                            me->GetMotionMaster()->MoveSplinePath(1, true, false, 12.f);
                            events.ScheduleEvent(EVENT_SET_FACING, me->GetSplineDuration() + 250);
                            break;
                        case EVENT_SET_FACING:
                            {
                                Talk(SAY_QUEEN);
                                me->SetFacingTo(4.485496f);

                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    if (summoner->IsAIEnabled())
                                        summoner->GetAI()->DoAction(ACTION_BAT_ON_POSITION);
                            }
                            break;
                    }
                }
            }
        };
};

class spell_azshara_coldflame : public SpellScriptLoader
{
    public:
        spell_azshara_coldflame() : SpellScriptLoader("spell_azshara_coldflame") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            Position startPos;

            bool Load()
            {
                startPos.Relocate(GetCaster());
                return true;
            }

            void HandlePeriodicTick(AuraEffect const* aurEff)
            {
                float x, y, z;
                x = startPos.GetPositionX() + float(aurEff->GetTickNumber()) * 2 * std::cos(startPos.GetOrientation());
                y = startPos.GetPositionY() + float(aurEff->GetTickNumber()) * 2 * std::sin(startPos.GetOrientation());
                z = GetCaster()->GetMap()->GetHeight(GetCaster()->GetPhaseMask(), x, y, GetCaster()->GetPositionZ() + 25.f);
                GetCaster()->CastSpell(x, y, z, 102466, true);
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodicTick, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_azshara_blade_of_ice_selector : public SpellScriptLoader
{
    public:
        spell_azshara_blade_of_ice_selector() : SpellScriptLoader("spell_azshara_blade_of_ice_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                target->CastSpell(caster, GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_azshara_arcane_bomb : public SpellScriptLoader
{
    public:
        spell_azshara_arcane_bomb() : SpellScriptLoader("spell_azshara_arcane_bomb") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                static Position const offset = {0.0f, 0.0f, 15.0f, 0.0f};
                const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
                GetHitDest()->RelocateOffset(offset);
            }

            void Register()
            {
                OnEffectHit += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_azshara_puppet_string_init : public SpellScriptLoader
{
    public:
        spell_azshara_puppet_string_init() : SpellScriptLoader("spell_azshara_puppet_string_init") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                uint32 const puppetSpell[4]=
                {
                    102319,
                    102318,
                    102315,
                    102312,
                };

                for (uint8 i = 0; i < 4; ++i)
                    caster->CastSpell(target, puppetSpell[i], false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_azshara_clear_all_puppet_spells : public SpellScriptLoader
{
    public:
        spell_azshara_clear_all_puppet_spells() : SpellScriptLoader("spell_azshara_clear_all_puppet_spells") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                {
                    uint32 const puppetSpell[5] =
                    {
                        102319,
                        102318,
                        102315,
                        102312,
                        102334,
                    };

                    for (uint8 i = 0; i < 5; ++i)
                        target->RemoveAura(puppetSpell[i]);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_azshara_servant_of_the_queen : public SpellScriptLoader
{
    public:
        spell_azshara_servant_of_the_queen() : SpellScriptLoader("spell_azshara_servant_of_the_queen") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            WorldObjectList sharedTargets;

            class DamagerFilter
            {
                public:
                    DamagerFilter() { }

                    bool operator()(WorldObject* target)
                    {
                        if (Player* player = target->ToPlayer())
                            return !player->IsDamageSpec();

                        return true;
                    }
            };

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (targets.size() > 1)
                {
                    targets.remove_if(DamagerFilter());

                    if (targets.size() > 1)
                        Trinity::Containers::RandomResizeList(targets, 1);

                    sharedTargets = targets;
                }
                else
                    FinishCast(SPELL_FAILED_DONT_REPORT);
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets = sharedTargets;
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_2, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void ExtraEffect(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Unit* target = GetTarget();
                Unit* caster = GetCaster();

                if (!(target && caster))
                    return;

                if (caster->IsAIEnabled())
                    caster->GetAI()->DoAction(ACTION_HAND_OF_THE_QUEEN);

                if (Creature* hand = caster->SummonCreature(54728, *target, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                    hand->EnterVehicle(target);
            }

            void Register()
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::ExtraEffect, EFFECT_0, SPELL_AURA_SET_VEHICLE_ID, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_azshara_total_obedience : public SpellScriptLoader
{
    public:
        spell_azshara_total_obedience() : SpellScriptLoader("spell_azshara_total_obedience") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void ExtraEffect(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Unit* target = GetTarget();
                Unit* caster = GetCaster();

                if (!(target && caster))
                    return;

                if (Creature* hand = caster->SummonCreature(54728, *target, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                    hand->EnterVehicle(target);
            }

            void Register()
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::ExtraEffect, EFFECT_1, SPELL_AURA_SET_VEHICLE_ID, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void HandleAfterCast()
            {
                if (Unit* caster = GetCaster())
                {
                    caster->CastSpell((Unit*)NULL, 110096, false);

                    if (caster->IsAIEnabled())
                        caster->GetAI()->DoAction(ACTION_TOTAL_OBEDIENCE);
                }
            }

            void Register()
            {
                AfterCast += SpellCastFn(spell_script_impl::HandleAfterCast);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_azshara_magus_reply : public SpellScriptLoader
{
    public:
        spell_azshara_magus_reply(const char* scriptName, uint8 magusId, SpellEffIndex effectIndex)
            : SpellScriptLoader(scriptName)
            , m_magusId(magusId)
            , m_effectIndex(effectIndex)
        { }

    private:
        uint8 m_magusId;
        SpellEffIndex m_effectIndex;

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

        public:
            spell_script_impl(uint8 magusId, SpellEffIndex effectIndex)
                : m_magusId(magusId)
                , m_effectIndex(effectIndex)
            { }

        private:
            uint8 m_magusId;
            SpellEffIndex m_effectIndex;

            class TypeFilter
            {
                public:
                    TypeFilter(uint8 data)
                        : m_data(data)
                    { }

                    bool operator()(WorldObject* object)
                    {
                        if (Unit* target = object->ToUnit())
                            if (target->IsAIEnabled())
                                return target->GetAI()->GetData(TYPE_MAGUS_ID) != m_data;

                        return true;
                    }

                private:
                    uint8 m_data;
            };

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                targets.remove_if(TypeFilter(m_magusId));

                if (targets.size() > 1)
                    targets.resize(1);

                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets.swap(sharedTargets);
            }

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Creature* target = GetHitCreature())
                    if (target->IsAIEnabled())
                        target->AI()->Talk(m_magusId);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, m_effectIndex, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl(m_magusId, m_effectIndex);
        }
};

void AddSC_boss_queen_azshara()
{
    new boss_queen_azshara();
    new npc_azshara_enchanted_magus_fire();
    new npc_azshara_enchanted_magus_frost();
    new npc_azshara_enchanted_magus_arcane();
    new npc_azshara_arcane_bomb();
    new npc_azshara_hand_of_the_queen();
    new npc_azshara_royal_handmaiden();
    new npc_azshara_shadowbat();

    new spell_azshara_coldflame();
    new spell_azshara_arcane_bomb();
    new spell_azshara_puppet_string_init();
    new spell_azshara_clear_all_puppet_spells();
    new spell_azshara_servant_of_the_queen();
    new spell_azshara_total_obedience();
    new spell_azshara_magus_reply("spell_azshara_magus_reply_1", MAGUS_WAVE_ID_1, EFFECT_0);
    new spell_azshara_magus_reply("spell_azshara_magus_reply_2", MAGUS_WAVE_ID_2, EFFECT_0);
    new spell_azshara_magus_reply("spell_azshara_magus_reply_3", MAGUS_WAVE_ID_3, EFFECT_1);
}

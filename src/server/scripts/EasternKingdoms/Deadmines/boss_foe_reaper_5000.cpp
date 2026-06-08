#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "CreatureTextMgr.h"
#include "deadmines.h"

enum
{
    ACTION_ENERGIZE             = -1,
    ACTION_ACHIEVEMENT_FAILED   = -2,
    ACTION_ACTIVATE_PROTOTYPE   = -3,
    ACTION_DISABLE_PROTOTYPE    = -4,

    DATA_ACHIEVEMENT_PROGRESS   = 1,
};

struct BeamSpawnPos
{
    Position CasterPos;
    Position TargetPos;
};

const BeamSpawnPos BeamPos[8]=
{
    {{-208.258f, -567.291f, 21.06013f, 0.0f},{-205.199f, -561.354f, 21.06013f, 0.0f}},
    {{-208.552f, -568.121f, 25.20743f, 0.0f},{-202.276f, -571.060f, 21.06013f, 0.0f}},
    {{-211.880f, -568.484f, 23.04893f, 0.0f},{-216.793f, -571.972f, 21.06013f, 0.0f}},
    {{-209.265f, -569.715f, 27.31943f, 0.0f},{-208.491f, -576.697f, 27.95013f, 0.0f}},
    {{-212.121f, -570.392f, 26.43263f, 0.0f},{-218.965f, -565.441f, 21.06013f, 0.0f}},
    {{-206.163f, -568.848f, 24.63523f, 0.0f},{-200.029f, -565.434f, 21.06013f, 0.0f}},
    {{-204.349f, -596.536f, 22.56110f, 0.0f},{-208.445f, -581.790f, 27.86680f, 0.0f}},
    {{-202.342f, -595.708f, 21.80260f, 0.0f},{-203.113f, -581.688f, 27.86680f, 0.0f}},
};

const Position DefiasWatcherSP[2] =
{
    {-229.724f, -590.372f, 19.3898f, 0.71558f},
    {-205.535f, -552.747f, 19.3898f, 4.53786f},
};

const Position DefiasReaperSP[2]=
{
    {-182.743f, -565.969f, 19.3898f, 3.35103f},
    {-228.675f, -565.753f, 19.3898f, 5.98648f},
};

const Position ReaperSP = {-209.837f, -568.622f, 21.0601f, 1.97222f};

const Position PrototypeSP = {-202.923f, -595.974f, 20.9769f, 1.65336f};

const float SlagSummonPos[4][3]=
{
    {-205.750f, -584.432f, 21.4223f},
    {-210.822f, -579.180f, 21.4232f},
    {-200.573f, -579.406f, 21.4232f},
    {-205.583f, -574.135f, 21.4232f},
};

class boss_foe_reaper_5000 : public CreatureScript
{
    public:
        boss_foe_reaper_5000() : CreatureScript("boss_foe_reaper_5000") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, TYPE_FOE_REAPER_5000)
                , slagSummonerGUID()
            { }

            enum
            {
                EVENT_HARVEST                       = 1,
                EVENT_REAPER_STRIKE                 = 2,
                EVENT_OVERDRIVE_START               = 3,
                EVENT_OVERDRIVE_FINISH              = 4,

                ACTION_ENERGIZE_VISUAL_1            = 1,
                ACTION_ENERGIZE_VISUAL_2            = 2,
                ACTION_ENERGIZE_VISUAL_3            = 3,
                ACTION_RED_EYE                      = 4,
                ACTION_ONLINE                       = 5,
                ACTION_ACTIVATED                    = 6,
                ACTION_SUMMON_SLAG                  = 7,
                ACTION_OVERDRIVE_MOVEMENT           = 8,
                ACTION_GOOD_HARVEST                 = 9,

                SPELL_ZERO_POWER                            = 87239,
                SPELL_SAFETY_RESTRICTIONS_OFF_LINE          = 88522,
                SPELL_ELECTRIC_CHARGE                       = 89202,
                SPELL_ON_LINE                               = 89198,
                SPELL_RED_EYES                              = 24263,
                SPELL_OFF_LINE                              = 88348,
                SPELL_ON_LINE_VISUAL                        = 89121,
                SPELL_ENERGIZE                              = 91846,
                SPELL_ACQUIRING_TARGET                      = 88492,
                SPELL_HARVEST                               = 88497,
                SPELL_HARVEST_SWEEP                         = 88521,
                SPELL_REAPER_STRIKE                         = 88490,
                SPELL_OVERDRIVE                             = 88481,

                NPC_DEFIAS_WATCHER                          = 47404,
                NPC_DEFIAS_REAPER                           = 47403,
                NPC_PROTOTYPE_REAPER                        = 49208,
                NPC_GP_BUNNY_JMF_2                          = 47242,
                NPC_GP_BUNNY_JMF_1                          = 45979,
                NPC_HARVEST_TARGETING_BUNNY                 = 47468,

                YELL_ENABLED                                = 0,
                YELL_DIED                                   = 1,
                YELL_KILL_PLAYER                            = 2,
                YELL_SPELL_START_HARVEST                    = 3,
                YELL_SPELL_GO_HARVEST                       = 4,
                YELL_OVERDRIVE                              = 5,
                YELL_ENRAGE                                 = 6,
                EMOTE_ACTIVATE_PROTOTYPE                    = 7,
                EMOTE_OVERDRIVE                             = 8,
                EMOTE_ENRAGE                                = 9,

                SLAG_SUMMONER_EMOTE_SUMMON          = 1,
                SLAG_SUMMONER_EMOTE_SUMMONED        = 2,

                FOE_REAPER_DEFAULT_EVENT_ID         = 1000000,
                FOE_REAPER_MOVEMENT_EVENT_ID        = 1000001,

                ENCOUNTER_STATE_NONE                = 0x0,
                ENCOUNTER_STATE_HARVEST             = 0X1,
                ENCOUNTER_STATE_ENRAGE              = 0X2,
                ENCOUNTER_STATE_ACHIEVEMENT_DONE    = 0x4,
            };

            ObjectGuid slagSummonerGUID;
            ObjectGuid prototypeGUID;
            uint8 energizeCount;
            uint8 encounterState;

            void InitializeAI()
            {
                Reset();
                me->setPowerType(POWER_ENERGY);
            }

            void Reset()
            {
                _Reset();
                energizeCount = 0;
                encounterState = ENCOUNTER_STATE_NONE | ENCOUNTER_STATE_ACHIEVEMENT_DONE;
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                me->m_Events.DeleteEventId(FOE_REAPER_DEFAULT_EVENT_ID);
                me->m_Events.DeleteEventId(FOE_REAPER_MOVEMENT_EVENT_ID);

                if (Creature* summoner = Unit::GetCreature(*me, slagSummonerGUID))
                {
                    slagSummonerGUID.Clear();
                    summoner->DespawnOrUnsummon();
                }

                if (IsHeroic())
                {
                    if (Creature* prototype = Unit::GetCreature(*me, prototypeGUID))
                        prototype->DespawnOrUnsummon();

                    if (Creature* prototype = me->SummonCreature(NPC_PROTOTYPE_REAPER, PrototypeSP))
                        prototypeGUID = prototype->GetGUID();
                }

                me->SetPower(POWER_ENERGY, 0);
                me->CastSpell(me, SPELL_ZERO_POWER, false);
                me->CastSpell(me, SPELL_OFF_LINE, false);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_PASSIVE);

                for (int i = 0; i < 2; ++i)
                {
                    me->SummonCreature(NPC_DEFIAS_WATCHER, DefiasWatcherSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
                    me->SummonCreature(NPC_DEFIAS_REAPER, DefiasReaperSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
                }
            }

            void AddEncounterState(uint32 state)
            {
                encounterState |= state;
            }

            bool HasEncounterState(const uint32 state) const
            {
                return (encounterState & state);
            }

            void ClearEncounterState(uint32 state)
            {
                encounterState &= ~state;
            }

            uint32 GetData(uint32 type) const
            {
                if (type == DATA_ACHIEVEMENT_PROGRESS)
                    return HasEncounterState(ENCOUNTER_STATE_ACHIEVEMENT_DONE);

                return 0;
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ENERGIZE:
                        {
                            ++energizeCount;

                            if (energizeCount == 4)
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENERGIZE_VISUAL_1), me->m_Events.CalculateTime(1000), true, FOE_REAPER_DEFAULT_EVENT_ID);
                        }
                        break;
                    case ACTION_ENERGIZE_VISUAL_1:
                        SummonBeam(0, 0);
                        me->CastSpell(me, SPELL_ON_LINE, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENERGIZE_VISUAL_2), me->m_Events.CalculateTime(2000), true, FOE_REAPER_DEFAULT_EVENT_ID);
                        break;
                    case ACTION_ENERGIZE_VISUAL_2:
                        SummonBeam(1, 2);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENERGIZE_VISUAL_3), me->m_Events.CalculateTime(3000), true, FOE_REAPER_DEFAULT_EVENT_ID);
                        break;
                    case ACTION_ENERGIZE_VISUAL_3:
                        SummonBeam(3, 5);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RED_EYE), me->m_Events.CalculateTime(4000), true, FOE_REAPER_DEFAULT_EVENT_ID);
                        break;
                    case ACTION_RED_EYE:
                        me->CastSpell(me, SPELL_RED_EYES, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ONLINE), me->m_Events.CalculateTime(4000), true, FOE_REAPER_DEFAULT_EVENT_ID);
                        break;
                    case ACTION_ONLINE:
                        {
                            Talk(YELL_ENABLED);
                            SummonBeam(3, 5);
                            me->RemoveAura(SPELL_OFF_LINE);
                            me->CastSpell(me, SPELL_ON_LINE_VISUAL, false);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ACTIVATED), me->m_Events.CalculateTime(5000), true, FOE_REAPER_DEFAULT_EVENT_ID);

                            if (IsHeroic())
                            {
                                Talk(EMOTE_ACTIVATE_PROTOTYPE);
                                SummonBeam(6, 7);

                                if (Creature* prototype = Unit::GetCreature(*me, prototypeGUID))
                                    if (prototype->IsAIEnabled())
                                        prototype->AI()->DoAction(ACTION_ACTIVATE_PROTOTYPE);
                            }

                            if (Creature* beam = me->SummonCreature(NPC_GP_BUNNY_JMF_1, *me, TEMPSUMMON_TIMED_DESPAWN, 2000))
                                beam->CastSpell(me, SPELL_ENERGIZE, false);
                        }
                        break;
                    case ACTION_ACTIVATED:
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        break;
                    case ACTION_SUMMON_SLAG:
                        {
                            if (Creature* summoner = Unit::GetCreature(*me, slagSummonerGUID))
                            {
                                uint8 roll = urand(0, 3);
                                summoner->CastSpell(SlagSummonPos[roll][0], SlagSummonPos[roll][1], SlagSummonPos[roll][2], 91841, false, NULL, NULL, me->GetGUID());
                                sCreatureTextMgr->SendChat(summoner, SLAG_SUMMONER_EMOTE_SUMMON, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_SLAG), me->m_Events.CalculateTime(HasEncounterState(ENCOUNTER_STATE_ENRAGE) ? 12000 : urand(15000, 25000)), true, FOE_REAPER_DEFAULT_EVENT_ID);
                        }
                        break;
                    case ACTION_OVERDRIVE_MOVEMENT:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_FARTHEST, 0, 50.0f, true))
                            {
                                float x, y, z;
                                target->GetPosition(x, y, z);
                                me->GetMotionMaster()->MoveSplinePoint(x, y, z, 0.f, false);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OVERDRIVE_MOVEMENT), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, FOE_REAPER_MOVEMENT_EVENT_ID);
                        }
                        break;
                    case ACTION_GOOD_HARVEST:
                        ClearEncounterState(ENCOUNTER_STATE_HARVEST);
                        summons.DespawnEntry(NPC_HARVEST_TARGETING_BUNNY);
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->RemoveAura(SPELL_HARVEST);
                        me->CastSpell(me, SPELL_HARVEST_SWEEP, false);
                        break;
                    case ACTION_ACHIEVEMENT_FAILED:
                        ClearEncounterState(ENCOUNTER_STATE_ACHIEVEMENT_DONE);
                        break;
                }
            }

            void SummonBeam(uint8 first, uint8 last)
            {
                for (uint32 i = first; i <= last; ++i)
                {
                    Creature* caster = me->SummonCreature(NPC_GP_BUNNY_JMF_2, BeamPos[i].CasterPos, TEMPSUMMON_TIMED_DESPAWN, 2000);
                    Creature* target = me->SummonCreature(NPC_GP_BUNNY_JMF_2, BeamPos[i].TargetPos, TEMPSUMMON_TIMED_DESPAWN, 2000);

                    if (caster && target)
                        caster->CastSpell(target, SPELL_ELECTRIC_CHARGE, false);
                }
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case NPC_GP_BUNNY_JMF_1:
                    case NPC_GP_BUNNY_JMF_2:
                        return;
                    case NPC_HARVEST_TARGETING_BUNNY:
                        Talk(YELL_SPELL_GO_HARVEST);
                        AddEncounterState(ENCOUNTER_STATE_HARVEST);
                        me->GetMotionMaster()->MoveSplinePoint(*summoned, 0.f, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_GOOD_HARVEST), me->m_Events.CalculateTime(me->GetSplineDuration() + 2000), true, FOE_REAPER_DEFAULT_EVENT_ID);
                        break;
                }

                summons.Summon(summoned);
            }

            void SpellHitTarget(Unit* /*target*/, const SpellInfo* spell)
            {
                switch (spell->Id)
                {
                    case SPELL_OVERDRIVE:
                        Talk(YELL_OVERDRIVE);
                        break;
                    case SPELL_ACQUIRING_TARGET:
                        me->SetReactState(REACT_PASSIVE);
                        AttackStop();
                        Talk(YELL_SPELL_START_HARVEST);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                events.ScheduleEvent(EVENT_REAPER_STRIKE, 2500);
                events.ScheduleEvent(EVENT_OVERDRIVE_START, 3500);

                if (IsHeroic())
                {
                    if (Creature* summoner = me->SummonCreature(NPC_GP_BUNNY_JMF_1, ReaperSP))
                    {
                        slagSummonerGUID = summoner->GetGUID();
                        sCreatureTextMgr->SendChat(summoner, SLAG_SUMMONER_EMOTE_SUMMONED, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                    }

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_SLAG), me->m_Events.CalculateTime(5000), true, FOE_REAPER_DEFAULT_EVENT_ID);
                }
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(YELL_KILL_PLAYER);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->HealthBelowPctDamaged(40, damage) && !HasEncounterState(ENCOUNTER_STATE_ENRAGE))
                {
                    AddEncounterState(ENCOUNTER_STATE_ENRAGE);
                    Talk(EMOTE_ENRAGE);
                    Talk(YELL_ENRAGE);
                    me->CastSpell(me, SPELL_SAFETY_RESTRICTIONS_OFF_LINE, false);
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(YELL_DIED);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                me->m_Events.DeleteEventId(FOE_REAPER_DEFAULT_EVENT_ID);
                me->m_Events.DeleteEventId(FOE_REAPER_MOVEMENT_EVENT_ID);

                if (Creature* prototype = Unit::GetCreature(*me, prototypeGUID))
                    if (prototype->IsAIEnabled())
                        prototype->AI()->DoAction(ACTION_DISABLE_PROTOTYPE);

                if (Creature* summoner = Unit::GetCreature(*me, slagSummonerGUID))
                    summoner->DespawnOrUnsummon();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING) || HasEncounterState(ENCOUNTER_STATE_HARVEST))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_HARVEST:
                            me->CastSpell(me, SPELL_ACQUIRING_TARGET, true);
                            events.ScheduleEvent(EVENT_OVERDRIVE_START, urand(30000, 40000));
                            break;
                        case EVENT_REAPER_STRIKE:
                            me->CastSpell(me->GetVictim(), SPELL_REAPER_STRIKE, false);
                            events.ScheduleEvent(EVENT_REAPER_STRIKE, 2000);
                            break;
                        case EVENT_OVERDRIVE_START:
                            me->SetReactState(REACT_PASSIVE);
                            AttackStop();
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OVERDRIVE_MOVEMENT), me->m_Events.CalculateTime(3000), true, FOE_REAPER_MOVEMENT_EVENT_ID);
                            me->CastSpell(me, SPELL_OVERDRIVE, false);
                            Talk(EMOTE_OVERDRIVE);
                            events.ScheduleEvent(EVENT_OVERDRIVE_FINISH, 10000);
                            break;
                        case EVENT_OVERDRIVE_FINISH:
                            me->StopMoving();
                            me->m_Events.DeleteEventId(FOE_REAPER_MOVEMENT_EVENT_ID);
                            me->SetReactState(REACT_AGGRESSIVE);
                            events.ScheduleEvent(EVENT_HARVEST, urand(20000, 30000));
                            break;
                    }
                }
            }
        };
};

class npc_foe_reaper_5000_prototype_reaper : public CreatureScript
{
    public:
        npc_foe_reaper_5000_prototype_reaper() : CreatureScript("npc_foe_reaper_5000_prototype_reaper") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature)
                : VehicleAI(creature)
                , achievemet(true)
            { }

            enum
            {
                SPELL_ZERO_POWER        = 87239,
                SPELL_ON_LINE           = 89198,
                SPELL_OFF_LINE          = 88348,
                SPELL_ON_LINE_VISUAL    = 89121,
            };

            bool achievemet;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_FIRE, true);
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                me->CastSpell(me, SPELL_ZERO_POWER, false);
                me->CastSpell(me, SPELL_OFF_LINE, false);
                me->SetPower(POWER_ENERGY, 0);
                me->SetReactState(REACT_PASSIVE);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ACTIVATE_PROTOTYPE:
                        me->RemoveAura(SPELL_OFF_LINE);
                        me->SetPower(POWER_ENERGY, 100);
                        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                        me->CastSpell(me, SPELL_ON_LINE_VISUAL, false);
                        break;
                    case ACTION_DISABLE_PROTOTYPE:
                        me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                        me->RemoveAurasByType(SPELL_AURA_CONTROL_VEHICLE);
                        me->DespawnOrUnsummon(30000);
                        break;
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (achievemet && me->HealthBelowPctDamaged(90, damage))
                {
                    achievemet = false;

                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACTION_ACHIEVEMENT_FAILED);
                }
            }
        };
};

class npc_foe_reaper_5000_molten_slag : public CreatureScript
{
    public:
        npc_foe_reaper_5000_molten_slag() : CreatureScript("npc_foe_reaper_5000_molten_slag") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_FIXATE            = 1,

                ACTION_MOLTEN_SHIELD    = 1,
                ACTION_ENGAGE           = 2,

                SPELL_MOLTEN_SHIELD     = 91815,
                SPELL_FIXATE_TARGETING  = 91831,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }

            void Reset()
            {
                events.Reset();
            }

            void IsSummonedBy(Unit* /*summoner*/)
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOLTEN_SHIELD), me->m_Events.CalculateTime(500));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_MOLTEN_SHIELD:
                        me->CastSpell(me, SPELL_MOLTEN_SHIELD, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENGAGE), me->m_Events.CalculateTime(500));
                        break;
                    case ACTION_ENGAGE:
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->SetInCombatWithZone();
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_FIXATE, urand(2500, 5000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_FIXATE)
                {
                    me->CastSpell(me, SPELL_FIXATE_TARGETING, false);
                    events.ScheduleEvent(EVENT_FIXATE, urand(15000, 20000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

struct defiace_reaper_AI : public ScriptedAI
{
    defiace_reaper_AI(Creature* creature)
        : ScriptedAI(creature)
        , onFire(false)
    { }

    enum
    {
        SPELL_ENERGIZE_25       = 89132,
        SPELL_ON_FIRE           = 91737,
        SPELL_EXPLOSIVE_SUICIDE = 91738,

        ACTION_DIE              = 1,
    };

    EventMap events;
    bool onFire;

    void InitializeAI()
    {
        ASSERT(me->IsSummon());
        Reset();
    }

    void Reset()
    {
        events.Reset();
    }

    void OnCharmed(bool apply)
    {
        if (!apply)
            me->setFaction(35);
    }

    void EnterEvadeMode()
    {
        if (!onFire)
            ScriptedAI::EnterEvadeMode();
        else
        {
            me->DeleteThreatList();
            me->CombatStop(true);
        }
    }

    void AttackStart(Unit* who)
    {
        if (!onFire)
            ScriptedAI::AttackStart(who);
    }

    void DoAction(int32 action)
    {
        if (action == ACTION_DIE)
            me->Kill(me);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
    {
        if (!onFire && me->HealthBelowPctDamaged(29, damage))
        {
            onFire = true;
            me->RemoveAllAuras();
            me->CastSpell((Unit*)NULL, SPELL_ENERGIZE_25, true);
            me->CastSpell(me, SPELL_ON_FIRE, true);
            me->SetReactState(REACT_PASSIVE);
            me->DeleteThreatList();
            me->CombatStop(true);
            me->setFaction(35);
            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
            events.Reset();
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DIE), me->m_Events.CalculateTime(30500));
        }
    }

    void JustDied(Unit* /*killer*/)
    {
        if (Creature* summoner = me->ToTempSummon()->GetSummonerCreature())
            if (summoner->IsAIEnabled())
                summoner->AI()->DoAction(ACTION_ENERGIZE);

        me->CastSpell(me, SPELL_EXPLOSIVE_SUICIDE, false);
        events.Reset();
    }
};

class npc_foe_reaper_5000_defias_watcher : public CreatureScript
{
    public:
        npc_foe_reaper_5000_defias_watcher() : CreatureScript("npc_foe_reaper_5000_defias_watcher") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public defiace_reaper_AI
        {
            creature_script_impl(Creature* creature) : defiace_reaper_AI(creature) { }

            enum
            {
                SPELL_WATCH_TARGETING   = 90100,
                SPELL_CLEAVE            = 90980,

                EVENT_WATCHING_ENEMY    = 1,
                EVENT_CLEAVE            = 2,
            };

            void EnterCombat(Unit* /*who*/)
            {
                if (!onFire)
                {
                    events.ScheduleEvent(EVENT_WATCHING_ENEMY, urand(2000, 10000));
                    events.ScheduleEvent(EVENT_CLEAVE, 2000);
                }
            }

            void UpdateAI(uint32 diff)
            {
                if (onFire)
                    return;

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_WATCHING_ENEMY:
                            me->CastSpell(me, SPELL_WATCH_TARGETING, false);
                            events.ScheduleEvent(EVENT_WATCHING_ENEMY, 10000);
                            break;
                        case EVENT_CLEAVE:
                            me->CastSpell(me->GetVictim(), SPELL_CLEAVE, false);
                            DoMeleeAttackIfReady();
                            events.ScheduleEvent(EVENT_CLEAVE, 2000);
                            break;
                    }
                }
            }
        };
};

class npc_foe_reaper_5000_defias_reaper : public CreatureScript
{
    public:
        npc_foe_reaper_5000_defias_reaper() : CreatureScript("npc_foe_reaper_5000_defias_reaper") { }

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

    private:
        struct creature_script_impl : public defiace_reaper_AI
        {
            creature_script_impl(Creature* creature) : defiace_reaper_AI(creature) { }

            enum
            {
                EVENT_CLEAVE            = 1,
                EVENT_ENERGIZE          = 2,

                SPELL_ENERGIZE_ENRAGE   = 90978,
                SPELL_CLEAVE            = 90980,
            };

            void EnterCombat(Unit* /*who*/)
            {
                if (!onFire)
                {
                    events.ScheduleEvent(EVENT_ENERGIZE, urand(2000, 10000));
                    events.ScheduleEvent(EVENT_CLEAVE, 2000);
                }
            }

            void UpdateAI(uint32 diff)
            {
                if (onFire)
                    return;

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ENERGIZE:
                            me->CastSpell(me, SPELL_ENERGIZE_ENRAGE, false);
                            events.ScheduleEvent(EVENT_ENERGIZE, urand(10000, 20000));
                            break;
                        case EVENT_CLEAVE:
                            me->CastSpell(me->GetVictim(), SPELL_CLEAVE, false);
                            DoMeleeAttackIfReady();
                            events.ScheduleEvent(EVENT_CLEAVE, 2000);
                            break;
                    }
                }
            }
        };
};

class spell_foe_reaper_5000_watch_targeting : public SpellScriptLoader
{
    public:
        spell_foe_reaper_5000_watch_targeting() : SpellScriptLoader("spell_foe_reaper_5000_watch_targeting") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    caster->getThreatManager().resetAllAggro();
                    caster->AddThreat(target, std::numeric_limits<float>::max());
                    caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, false);
                }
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

class spell_foe_reaper_5000_dummy_trigger : public SpellScriptLoader
{
    public:
        spell_foe_reaper_5000_dummy_trigger() : SpellScriptLoader("spell_foe_reaper_5000_dummy_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, false);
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

class spell_foe_reaper_5000_fixate_targeting : public SpellScriptLoader
{
    public:
        spell_foe_reaper_5000_fixate_targeting() : SpellScriptLoader("spell_foe_reaper_5000_fixate_targeting") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            enum
            {
                SPELL_FIXATE_TAUNT = 91829,
            };

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, true);
                    target->CastSpell(caster, SPELL_FIXATE_TAUNT, true);
                }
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
class achievement_foe_reaper_5000_prototype_prodigy : public AchievementCriteriaScript
{
    public:
        achievement_foe_reaper_5000_prototype_prodigy() : AchievementCriteriaScript("achievement_foe_reaper_5000_prototype_prodigy") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target)
        {
            return target && target->IsAIEnabled() && target->GetAI()->GetData(DATA_ACHIEVEMENT_PROGRESS);
        }
};


void AddSC_boss_foe_reaper_5000()
{
    new boss_foe_reaper_5000();
    new npc_foe_reaper_5000_prototype_reaper();
    new npc_foe_reaper_5000_molten_slag();
    new npc_foe_reaper_5000_defias_watcher();
    new npc_foe_reaper_5000_defias_reaper();

    new spell_foe_reaper_5000_dummy_trigger();
    new spell_foe_reaper_5000_fixate_targeting();

    new achievement_foe_reaper_5000_prototype_prodigy();
}

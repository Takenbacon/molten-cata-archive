#include "throne_of_the_four_winds.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"

enum
{
    DATA_TARGET_FOUND,
    DATA_PLAYER_LEAVES,
    NPC_ANSHAL              = 45870,
    NPC_NEZIR               = 45871,
    NPC_ROHASH              = 45872,
    SPELL_ACHIEVEMENT       = 88835,

    SAY_AGGRO               = 0,
    SAY_FULL_POWER,
    SAY_LOW_ENERGY,
    SAY_SLAY,

    DATA_REGENERATING,
};


struct npc_djinn_ai : public ScriptedAI
{

    struct IsOnPlatform : public std::unary_function<Unit const *, bool>
    {
        IsOnPlatform(Creature const *source) : _source(source) { }

        bool operator()(Unit const* target) const
        {
            return !target->IsWithinDist2d(&_source->GetHomePosition(), 90.0f);
        }

    private:
        const Creature* _source;
    };

    InstanceScript * instance;


    npc_djinn_ai(Creature* creature, bool isController = false, bool combatMove = true) : ScriptedAI(creature), summons(me), _controller(isController), _combatMovement(combatMove)
    {
        DJINN_WIPE_SPELL = 0;
        DJINN_WIPE_CHECK_SPELL = 0;
        DJINN_ULTIMATE_SPELL = 0;

        me->SetDisableGravity(true);

        if (!combatMove)
            SetCombatMovement(false);

        instance = me->GetInstanceScript();
    }

    enum
    {
        SPELL_GATHER_STRENGTH           = 86307,
        SPELL_WINDS_DISTANCE_CHECKER    = 85763, // 90yd
        SPELL_WINDS_RESET_CHECKER       = 95816,
        SPELL_DISABLE_REGEN             = 72242,

        EVENT_ENERGY_GAIN               = 1,
        EVENT_FULL_ENERGY,
        EVENT_ENERGY_DROP,
        EVENT_ULTIMATE_END,
        EVENT_REGEN_FINISHED,
        EVENT_ENRAGE
    };

    void Reset()
    {
        _Reset();
    }

    void _Reset()
    {
        if (!me->IsAlive())
            return;

        if (_controller)
            instance->SetBossState(DATA_CONCLAVE_OF_WIND, NOT_STARTED);

        DoCast(me, SPELL_DISABLE_REGEN, false);
        me->SetPower(POWER_ENERGY, 0);
        me->SetMaxPower(POWER_ENERGY, 90);
        SetCombatMovement(_combatMovement);

        _ultimate = false;
        _regeneration = false;
        _platformEmpty = false;
        me->setActive(true);
        me->SetReactState(REACT_AGGRESSIVE);
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

        me->ResetLootMode();
        commonEvents.Reset();
        events.Reset();
        summons.DespawnAll();
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
    {
        //if (std::find(std::begin(_bossGUIDs), std::end(_bossGUIDs), attacker->GetGUID()) == std::end(_bossGUIDs))
        if (attacker != me)
        {
            if (_regeneration)
                damage = 0;

            if (damage >= me->GetHealth())
            {
                bool alive = false;
                for (int i = 0; i < 3; ++i)
                    if (_bossGUIDs[i] != me->GetGUID())
                        if (Creature* boss = me->GetCreature(*me, _bossGUIDs[i]))
                            if (!boss->AI()->GetData(DATA_REGENERATING))
                                alive = true;

                if (!alive)
                {
                    DoCast(me, SPELL_ACHIEVEMENT, true);

                    // no one is regenerating atm - kill them all
                    for (int i = 0; i < 3; ++i)
                        if (Creature* boss = me->GetCreature(*me, _bossGUIDs[i]))
                        {
                            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, boss, i, i);
                            boss->DealDamage(boss, boss->GetHealth());
                        }
                }
                else
                {
                    _regeneration = true;
                    damage = 0;
                    me->SetHealth(1);
                    me->InterruptNonMeleeSpells(true);
                    me->SetReactState(REACT_PASSIVE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    SetCombatMovement(false);
                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MoveIdle();

                    DoCast(me, SPELL_GATHER_STRENGTH, false);

                    events.DelayEvents(RAID_MODE(122000, 122000, 62000, 62000));
                    commonEvents.ScheduleEvent(EVENT_REGEN_FINISHED, 61000);
                }
            }
        }

    }

    uint32 GetData(uint32 data) const
    {
        if (data == DATA_REGENERATING)
            return (uint32) _regeneration;

        return 0;
    }

    void EnterCombat(Unit* who)
    {
        _EnterCombat(who);
    }

    void EnterEvadeMode()
    {
        if (_controller)
            instance->SetBossState(DATA_CONCLAVE_OF_WIND, FAIL);

        ScriptedAI::EnterEvadeMode();
    }

    void _EnterCombat(Unit* who)
    {
        if (_controller)
            instance->SetBossState(DATA_CONCLAVE_OF_WIND, IN_PROGRESS);

        for (int i = 0; i < 3; ++i)
        {
            uint32 entry = 0;
            switch (i)
            {
                case 0: entry = NPC_ANSHAL; break;
                case 1: entry = NPC_NEZIR; break;
                case 2: entry = NPC_ROHASH; break;
            }

            if (Creature* boss = me->FindNearestCreature(entry, 500.0f, true))
            {
                _bossGUIDs[i] = boss->GetGUID();

                if (_controller)
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, boss, i, i);

                if (!boss->IsInCombat())
                {
                    if (boss != me)
                    {

                        boss->AddThreat(who, 1.0f);
                        boss->SetInCombatWith(who);
                        who->SetInCombatWith(boss);
                    }
                }
            }
        }

        Talk(SAY_AGGRO);

        me->SetPower(POWER_ENERGY, 0);
        commonEvents.ScheduleEvent(EVENT_ENERGY_GAIN, 1000);
        commonEvents.ScheduleEvent(EVENT_FULL_ENERGY, 90000);
        commonEvents.ScheduleEvent(EVENT_ENRAGE, 480000);
        ScriptedAI::EnterCombat(who);
    }

    void JustDied(Unit* killer)
    {
        _JustDied();
    }

    void _JustDied()
    {
        commonEvents.Reset();
        events.Reset();
        summons.DespawnAll();
        
        if (_controller)
            instance->SetBossState(DATA_CONCLAVE_OF_WIND, DONE);
    }

    void JustSummoned(Creature* summon)
    {
        if (me->IsInCombat())
            DoZoneInCombat(summon, 90.0f);
        //if (summon->CanStartAttack(me->GetVictim(), false))
        //    if (Unit* victim = SelectTarget(SELECT_TARGET_RANDOM, 0, 200.0f, true))
        //    {
        //        summon->AddThreat(victim, 1.0f);
        //        summon->SetInCombatWith(victim);
        //        victim->SetInCombatWith(summon);
        //        summon->GetMotionMaster()->MoveChase(victim, 0.0f);
        //    }

        summons.Summon(summon);
    }

    void SetGUID(ObjectGuid guid, int32 id)
    {
        if (id == DATA_TARGET_FOUND)
        {
            if (Player * victim = me->GetPlayer(*me, guid))
            {
                me->InterruptNonMeleeSpells(true);
                me->SetReactState(REACT_AGGRESSIVE);
                me->getThreatManager().resetAllAggro();
                me->AddThreat(victim, 5.0f);

                if (_combatMovement)
                {
                    TC_LOG_FATAL("GENERAL", "Tot4W: Bosss %s resumes attack", me->GetName().c_str());
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
                    SetCombatMovement(false);
                    DoStartMovement(victim);
                } else
                    DoStartNoMovement(victim);
            }
        }
        else if (id == DATA_PLAYER_LEAVES)
        {
            if (!me->IsInCombat())
                return;

            if (me->getThreatManager().getThreatList().size() == 1)
                PlatformStatusChanged(true);
            else
            {
                if (Player * player = me->GetPlayer(*me, guid))
                    me->getThreatManager().modifyThreatPercent(player, -100);
            }
        }
    }

    void PlatformStatusChanged(bool empty, bool forced = false)
    {
        if (!forced && (_platformEmpty == empty || _ultimate))
            return;

        _platformEmpty = empty;

        TC_LOG_FATAL("GENERAL", "TOT4W: Boss %s status changed to %s", me->GetName().c_str(), empty ? "platform is empty" : "platform not empty");

        if (empty)
        {
            if (_regeneration)
                return;

            me->InterruptNonMeleeSpells(true);

            me->SetReactState(REACT_PASSIVE);

            DoCast(me, DJINN_WIPE_CHECK_SPELL, true);
            DoCast(me, DJINN_WIPE_SPELL, true);

            SetCombatMovement(false);
            //me->StopMoving();
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveIdle();

        }
        else
        {
            me->SetReactState(REACT_AGGRESSIVE);
            if (_combatMovement)
                SetCombatMovement(true);
        }
    }

    bool FindVictim()
    {
        if (!me->IsInCombat())
            return false;

        Unit* victim = NULL;

        if (!_platformEmpty || !me->HasReactState(REACT_PASSIVE))
        {
            me->getThreatManager().resetAggro(IsOnPlatform(me));

            victim = me->SelectVictim();

        } else if (me->getThreatManager().isThreatListEmpty())
        {
            EnterEvadeMode();
            return false;
        }

        if (!me->IsInEvadeMode() && !me->HasReactState(REACT_PASSIVE))
        {
            if (!_platformEmpty && (!victim || !victim->IsWithinDist2d(&me->GetHomePosition(), 90.0f)))
            {
                PlatformStatusChanged(true);
                return false;
            }
            else if (_platformEmpty)
                PlatformStatusChanged(false);
            else
                AttackStart(victim);

        }

        return true;
    }

    bool PlatformIsEmpty()
    {
        return _platformEmpty;
    }

    void _UpdateAI(uint32 diff)
    {
        commonEvents.Update(diff);
        events.Update(diff);

        if (uint32 eventId = commonEvents.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ENERGY_GAIN:
                    me->ModifyPower(POWER_ENERGY, 1);
                    commonEvents.ScheduleEvent(EVENT_ENERGY_GAIN, 1000);
                    break;
                case EVENT_FULL_ENERGY:
                    me->SetPower(POWER_ENERGY, 90);
                    commonEvents.CancelEvent(EVENT_ENERGY_GAIN);
                    events.DelayEvents(18000);

                    _ultimate = true;
                    Talk(SAY_FULL_POWER);
                    DoCast(me, DJINN_ULTIMATE_SPELL, false);

                    commonEvents.ScheduleEvent(EVENT_ENERGY_DROP, 0);
                    commonEvents.ScheduleEvent(EVENT_ULTIMATE_END, 15000);
                    break;
                case EVENT_ENERGY_DROP:
                    me->ModifyPower(POWER_ENERGY, -6);
                    commonEvents.ScheduleEvent(EVENT_ENERGY_DROP, 1000);
                    break;
                case EVENT_ULTIMATE_END:
                    me->SetPower(POWER_ENERGY, 0);
                    _ultimate = false;
                    commonEvents.CancelEvent(EVENT_ENERGY_DROP);
                    commonEvents.ScheduleEvent(EVENT_ENERGY_GAIN, 1000);
                    commonEvents.ScheduleEvent(EVENT_FULL_ENERGY, 90000);
                    break;
                case EVENT_REGEN_FINISHED:
                    _regeneration = false;
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    if (_platformEmpty)
                        PlatformStatusChanged(_platformEmpty, true);
                    break;
                case EVENT_ENRAGE:
                    break;
                default:
                    break;

            }
        }
    }

    void ExecuteEvent(uint32 eventId)
    {
    }

    bool CanUpdateAI()
    {
        if (me->HasUnitState(UNIT_STATE_CASTING) || _platformEmpty)
            return false;

        return true;
    }

    protected:
    uint32 DJINN_WIPE_SPELL;
    uint32 DJINN_ULTIMATE_SPELL;
    uint32 DJINN_WIPE_CHECK_SPELL;
    EventMap events;
    EventMap commonEvents;
    SummonList summons;

    private:
        bool _ultimate;
        bool _platformEmpty;
        ObjectGuid _bossGUIDs[3];
        bool _controller;
        bool _combatMovement;
        bool _regeneration;
};


class spell_conclave_winds_distance_checker : public SpellScriptLoader
{
    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void HandleScript(SpellEffIndex effIndex)
        {
            PreventHitDefaultEffect(effIndex);

            Creature* caster = GetCaster()->ToCreature();
            Unit* target = GetHitPlayer();
            if (!caster || !target)
                return;

            if (!target->IsWithinDist2d(&caster->GetHomePosition(), 90.0f))
                return;

            caster->RemoveAurasDueToSpell(GetSpell()->GetTriggeredBySpellInfo()->Id);
            caster->AI()->SetGUID(target->GetGUID(), DATA_TARGET_FOUND);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

public:
    spell_conclave_winds_distance_checker() : SpellScriptLoader("spell_conclave_winds_distance_checker") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_impl();
    }
};

class spell_conclave_winds_damage : public SpellScriptLoader
{
    enum
    {
        DIFF_DEAFENING_WINDS        = 3312,
        DIFF_WITHERING_WINDS        = 3309,
        DIFF_CHILLING_WINDS         = 3301
    };

    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl);

        void HandleEffectPeriodic(AuraEffect const* aurEff)
        {
            Unit* caster = GetCaster();
            if (!caster)
                return;

            int32 damage = 500 * aurEff->GetTickNumber();
            uint32 damageSpell = 0;

            switch (aurEff->GetSpellInfo()->SpellDifficultyId)
            {
                case DIFF_DEAFENING_WINDS: damageSpell = 93166; break;
                case DIFF_WITHERING_WINDS: damageSpell = 93168; break;
                case DIFF_CHILLING_WINDS: damageSpell = 93163; break;
                default:
                    return;
            }

            caster->CastCustomSpell(caster, damageSpell, &damage, NULL, NULL, true);

        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_impl::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        }
    };
public:
    spell_conclave_winds_damage() : SpellScriptLoader("spell_conclave_winds_damage") { }

    AuraScript* GetAuraScript() const
    {
        return new aura_impl();
    }
};

#pragma region Anshal

class boss_anshal : public CreatureScript
{
    enum
    {
        SPELL_SOOTHING_BREEZE           = 86205,
        SPELL_NURTURE                   = 85422,
        SPELL_NURTURE_TRIGGER           = 85429,
        SPELL_TOXIC_SPORES              = 86290,
        SPELL_WITHERING_WINDS_CHECK     = 89137,
        SPELL_WITHERING_WINDS           = 85576,
        SPELL_ZEPHYR                    = 84638,

        EVENT_SOOTHING_BREEZE           = 100,
        EVENT_NURTURE,
        EVENT_TOXIC_SPORES,

        NPC_RAVENOUS_CREEPER            = 45812,
        NPC_RAVENOUS_CREEPER_TRIGGER,
        NPC_SOOTHING_BREEZE             = 46246

    };

    struct boss_anshalAI : public npc_djinn_ai
    {
        boss_anshalAI(Creature* creature) : npc_djinn_ai(creature, true)
        {
            DJINN_WIPE_SPELL = SPELL_WITHERING_WINDS;
            DJINN_WIPE_CHECK_SPELL = SPELL_WITHERING_WINDS_CHECK;
            DJINN_ULTIMATE_SPELL = SPELL_ZEPHYR;
        }

        void Reset()
        {
            npc_djinn_ai::Reset();
        }

        void EnterCombat(Unit* who)
        {
            events.ScheduleEvent(EVENT_SOOTHING_BREEZE, 5000);
            events.ScheduleEvent(EVENT_NURTURE, 10000);
            npc_djinn_ai::EnterCombat(who);
        }

        void JustSummoned(Creature* summon)
        {
            if (summon->GetEntry() == NPC_SOOTHING_BREEZE)
                summon->DespawnOrUnsummon(30000);

            npc_djinn_ai::JustSummoned(summon);
        }

        void SetGUID(ObjectGuid guid, int32 id)
        {
            if (id == DATA_PLAYER_LEAVES)
            {
                Player * player = me->GetPlayer(*me, guid);

                if (player)
                    for (auto itr = summons.begin(); itr != summons.end(); ++itr)
                    {
                        Creature* summon = Unit::GetCreature(*me, *itr);

                        if (!summon || summon->GetEntry() != NPC_RAVENOUS_CREEPER)
                            continue;

                        if (!summon->IsInCombat())
                            continue;

                        if (summon->getThreatManager().getThreatList().size() == 1)
                            summon->AI()->EnterEvadeMode();
                        else
                        {
                            summon->getThreatManager().modifyThreatPercent(player, -100);
                        }
                    }
            }

            npc_djinn_ai::SetGUID(guid, id);
        }

        void KilledUnit(Unit* victim)
        {
            if (victim->GetTypeId() == TYPEID_PLAYER)
                Talk(SAY_SLAY);

            npc_djinn_ai::KilledUnit(victim);
        }

        void UpdateAI(uint32 diff)
        {
            if (!FindVictim())
                return;

            _UpdateAI(diff);

            if (!CanUpdateAI())
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_SOOTHING_BREEZE:
                    {
                        CreatureList cList;
                        me->GetCreatureListWithEntryInGrid(cList, NPC_RAVENOUS_CREEPER, 50.0f);

                        if (!cList.empty())
                        {
                            CreatureList::iterator itr = cList.begin();
                            std::advance(itr, urand(0, cList.size() - 1));
                            DoCast(*itr, SPELL_SOOTHING_BREEZE, false);
                        } else
                            DoCast(me, SPELL_SOOTHING_BREEZE, false);
                        events.ScheduleEvent(EVENT_SOOTHING_BREEZE, urand(32500, 35000));
                        break;
                    }
                    case EVENT_NURTURE:
                        DoCast(me, SPELL_NURTURE, false);
                        events.ScheduleEvent(EVENT_TOXIC_SPORES, 15000);
                        events.ScheduleEvent(EVENT_NURTURE, 35000);
                        break;
                    case EVENT_TOXIC_SPORES:
                        DoCast(me, SPELL_TOXIC_SPORES, false);
                        events.ScheduleEvent(EVENT_TOXIC_SPORES, 20000);
                        break;
                    default:
                        ExecuteEvent(eventId);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
public:

    boss_anshal() : CreatureScript("boss_anshal") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new boss_anshalAI(creature);
    }
};

class npc_nurture_stalker : CreatureScript
{
    enum
    {
        SPELL_NURTURE_SUMMON        = 85429,
        SPELL_NURTURE_VISUAL        = 85428,

    };

    struct npc_ai : ScriptedAI
    {
        npc_ai(Creature* creature) : ScriptedAI(creature)
        {
        }

        void Reset()
        {
            castTimer = 8000;
        }

        void IsSummonedBy(Unit* summoner)
        {
            summonerGUID = summoner->GetGUID();
        }

        void JustSummoned(Creature* creature)
        {
            if (Creature* summoner = me->GetCreature(*me, summonerGUID))
                summoner->AI()->JustSummoned(creature);
        }

        void UpdateAI(uint32 diff)
        {
            if (castTimer)
            {
                if (castTimer <= diff)
                {
                    me->CastSpell(me, SPELL_NURTURE_SUMMON, true, NULL, NULL, summonerGUID);
                    castTimer = 0;
                } else castTimer -= diff;
            }
        }

    private:
        uint32 castTimer;
        ObjectGuid summonerGUID;
    };
public:
    npc_nurture_stalker() : CreatureScript("npc_nurture_stalker") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_ai(creature);
    }
};

#pragma endregion

#pragma region Nezir

class boss_nezir : public CreatureScript
{
    enum
    {
        SPELL_WIND_CHILL        = 84645,
        SPELL_PERMAFROST        = 86082,
        SPELL_ICE_PATCH         = 86122,
        SPELL_SLEET_STORM       = 84644,
        SPELL_CHILLING_WINDS    = 85578,
        SPELL_CHILLING_CHECK    = 89135,

        EVENT_WIND_CHILL        = 100,
        EVENT_PERMAFROST,
        EVENT_ICE_PATCH
    };

    struct boss_nezirAI : public npc_djinn_ai
    {
        boss_nezirAI(Creature* creature) : npc_djinn_ai(creature)
        {
            DJINN_WIPE_SPELL = SPELL_CHILLING_WINDS;
            DJINN_WIPE_CHECK_SPELL = SPELL_CHILLING_CHECK;
            DJINN_ULTIMATE_SPELL = SPELL_SLEET_STORM;
        }

        void Reset()
        {
            npc_djinn_ai::Reset();
        }

        void EnterCombat(Unit* who)
        {
            events.ScheduleEvent(EVENT_WIND_CHILL, 5000);
            events.ScheduleEvent(EVENT_ICE_PATCH, 10000);
            events.ScheduleEvent(EVENT_PERMAFROST, 15000);
            npc_djinn_ai::EnterCombat(who);
        }

        void UpdateAI(uint32 diff)
        {
            if (!FindVictim())
                return;

            _UpdateAI(diff);

            if (!CanUpdateAI())
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_WIND_CHILL:
                        DoCast(me, SPELL_WIND_CHILL, false);
                        events.ScheduleEvent(EVENT_WIND_CHILL, 20000);
                        break;
                    case EVENT_ICE_PATCH:
                    {
                        UnitList targets;
                        //SelectTargetList(targets, [](const Unit* unit) { return true; }, 0, SELECT_TARGET_RANDOM))
                        const Position pos = me->GetHomePosition();

                        SelectTarget(SELECT_TARGET_RANDOM, 0, [pos](const Unit* unit) -> bool 
                        {
                            if (unit->GetTypeId() != TYPEID_PLAYER)
                                return false;
                            if (!unit->IsWithinDist2d(&pos, 90.0f))
                                return false;
                            return true; 
                        });

                        DoCast(SELECT_TARGET_RANDOM, SPELL_ICE_PATCH, false);
                        events.ScheduleEvent(EVENT_ICE_PATCH, 20000);
                    }
                        break;
                    case EVENT_PERMAFROST:
                        DoCastVictim(SPELL_PERMAFROST, false);
                        events.ScheduleEvent(EVENT_PERMAFROST, 20000);
                        break;
                    default:
                        ExecuteEvent(eventId);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
public:

    boss_nezir() : CreatureScript("boss_nezir") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new boss_nezirAI(creature);
    }
};

#pragma endregion

#pragma region Rohash

class boss_rohash : public CreatureScript
{
    enum
    {
        SPELL_SLICING_GALE          = 86182,
        SPELL_WIND_BLAST            = 86193,
        SPELL_TORNADO               = 86192,
        SPELL_HURRICANE             = 84643,
        SPELL_HURRICANE_EFFECT      = 86498,
        SPELL_HURRICANE_VEHICLE     = 86481,
        SPELL_DEAFENING_WINDS       = 85573,
        SPELL_DEAFENING_CHECK       = 89136,
        SPELL_STORMSHIELD           = 93059,

        EVENT_SLICING_GALE          = 100,
        EVENT_WIND_BLAST_SUMMON,
        EVENT_WIND_BLAST,
        EVENT_WIND_BLAST_ROTATE,
        EVENT_WIND_BLAST_END,
        EVENT_TORNADO,
        EVENT_STORMSHIELD,

        EVENT_GROUP_NORMAL          = 1,

        NPC_TORNADO                 = 46207,
        NPC_HURRICANE               = 46419
    };

    struct boss_rohashAI : public npc_djinn_ai
    {
        boss_rohashAI(Creature* creature) : npc_djinn_ai(creature, false, false)
        {
            DJINN_WIPE_SPELL = SPELL_DEAFENING_WINDS;
            DJINN_WIPE_CHECK_SPELL = SPELL_DEAFENING_CHECK;
            DJINN_ULTIMATE_SPELL = SPELL_HURRICANE;
        }

        void Reset()
        {
            _windBlast = false;
            direction = 0.0f;
            rotateTimer = 0;
            npc_djinn_ai::Reset();
        }

        void EnterCombat(Unit* who)
        {
            events.ScheduleEvent(EVENT_SLICING_GALE, 1000, EVENT_GROUP_NORMAL);
            events.ScheduleEvent(EVENT_WIND_BLAST_SUMMON, 30000);
            events.ScheduleEvent(EVENT_TORNADO, 15000, EVENT_GROUP_NORMAL);
            if (IsHeroic())
                events.ScheduleEvent(EVENT_STORMSHIELD, 30000);
            npc_djinn_ai::EnterCombat(who);
        }

        void SpellHitTarget(Unit* target, SpellInfo const* spell)
        {
            if (spell->Id == SPELL_HURRICANE_EFFECT)
            {
                Position pos = *me;
                pos.m_positionZ += urand(15.0f, 35.0f);
                target->CastSpell(target, SPELL_HURRICANE_VEHICLE, true);
            }
            else if (spell->Id == 85480)
            {
                if (Creature* stalker = me->FindNearestCreature(46985, 100.0f))
                {
                    me->SetUInt64Value(UNIT_FIELD_CHANNEL_OBJECT, stalker->GetGUID());
                }
            }
        }

        void JustSummoned(Creature* summon)
        {
            if (summon->GetEntry() == NPC_TORNADO)
                summon->GetMotionMaster()->MoveRandom(20.0f);

            npc_djinn_ai::JustSummoned(summon);
        }

        void UpdateAI(uint32 diff)
        {
            if (!_windBlast && !FindVictim())
                return;

            _UpdateAI(diff);

            if (!_windBlast && !CanUpdateAI())
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_STORMSHIELD:
                        DoCast(me, SPELL_STORMSHIELD, false);
                        events.ScheduleEvent(EVENT_STORMSHIELD, 75000);
                        break;
                    case EVENT_SLICING_GALE:
                        DoCast(SELECT_TARGET_RANDOM, SPELL_SLICING_GALE);
                        events.ScheduleEvent(EVENT_SLICING_GALE, urand(2000, 2250), EVENT_GROUP_NORMAL);
                        break;
                    case EVENT_WIND_BLAST_SUMMON:
                    {
                        Position summonPos;
                        float angle = 0.0f;

                        if (Unit* victim = me->GetVictim())
                            angle = me->GetRelativeAngle(victim);

                        me->GetNearPosition(summonPos, 35.0f, angle);
                        me->SetReactState(REACT_PASSIVE);
                        me->StopMoving();
                        Creature* stalker = me->SummonCreature(46985, summonPos, TEMPSUMMON_TIMED_DESPAWN, 20000);
                        //if (Creature* stalker = me->SummonCreature(46985, summonPos, TEMPSUMMON_TIMED_DESPAWN, 20000))
                        //{
                        //    stalker->CastSpell(stalker, 76714, true);
                        //}

                        events.DelayEvents(20000, EVENT_GROUP_NORMAL);
                        events.ScheduleEvent(EVENT_WIND_BLAST_SUMMON, 22000);
                        events.ScheduleEvent(EVENT_WIND_BLAST, 200);
                        events.ScheduleEvent(EVENT_WIND_BLAST_ROTATE, 5500);
                        break;
                    }
                    case EVENT_WIND_BLAST:
                    {
                        if (Unit* victim = me->GetVictim())
                            if (Creature* stalker = me->FindNearestCreature(46985, 100.0f))
                            {
                                me->SetReactState(REACT_AGGRESSIVE);
                                me->AddThreat(stalker, 500000000.0f);
                                DoModifyThreatPercent(victim, 1.0f);
                                AttackStart(stalker);

                                me->Attack(stalker, true);
                                me->SetTarget(stalker->GetGUID());
                            }

                        DoCast(me, SPELL_WIND_BLAST, false);
                        _windBlast = true;
                        events.ScheduleEvent(EVENT_WIND_BLAST_END, 12000);
                        break;
                    }
                    case EVENT_WIND_BLAST_ROTATE:
                    {
                        if (Creature* stalker = me->FindNearestCreature(46985, 100.0f))
                        {
                            me->SetUInt64Value(UNIT_FIELD_CHANNEL_OBJECT, stalker->GetGUID());
                        
                            stalker->GetMotionMaster()->MoveOrbit(me, 35.0f,  ROTATE_DIRECTION_RIGHT, 180, false, true);
                        }
                        break;
                    }
                    case EVENT_WIND_BLAST_END:
                        _windBlast = false;
                        me->SetReactState(REACT_AGGRESSIVE);
                        if (Unit* victim = me->GetVictim())
                            DoStartNoMovement(victim);
                        break;
                    case EVENT_TORNADO:
                        DoCast(me, SPELL_TORNADO, false);
                        events.ScheduleEvent(EVENT_TORNADO, 20000, EVENT_GROUP_NORMAL);
                        break;
                    default:
                        ExecuteEvent(eventId);
                        break;
                }
            }
        }

        private:
            bool _windBlast;
            int8 direction;
            uint32 rotateTimer;

    };
public:

    boss_rohash() : CreatureScript("boss_rohash") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new boss_rohashAI(creature);
    }
};

class spell_rohash_wind_blast_periodic : public SpellScriptLoader
{
public:
    spell_rohash_wind_blast_periodic() : SpellScriptLoader("spell_rohash_wind_blast_periodic") {}

    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl)

        void HandleEffectPeriodicUpdate(AuraEffect* aurEff)
        {
            if (Unit * caster = GetCaster())
                if (Unit * stalker = Unit::GetUnit(*caster, caster->GetGuidValue(UNIT_FIELD_CHANNEL_OBJECT)))
                    caster->SetInFront(stalker);
        }

        void Register()
        {
            OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(aura_impl::HandleEffectPeriodicUpdate, EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new aura_impl();
    }
};

#pragma endregion

class at_slipstream_tot4w : public AreaTriggerScript
{
    enum
    {
        SPELL_SAFE_FALL         = 87740,

        AT_ENTRANCE_ANSHAL      = 6274,
        AT_ANSHAL_ENTRANCE      = 6275,
        AT_ANSHAL_NEZIR         = 6276,
        AT_NEZIR_ANSHAL         = 6277,
        AT_NEZIR_ROHASH         = 6278,
        AT_ROHASH_NEZIR         = 6279,
        AT_ROHASH_ENTRANCE      = 6280,
        AT_ENTRANCE_ROHASH      = 6290,
    };

    bool OnTrigger(Player* player, AreaTriggerEntry const* trigger)
    {

        // Relocate the player to the Areatrigger on the opposite platform
        if (player->HasAura(SPELL_SAFE_FALL))
            return false;

        uint32 targetTrigger = 0;
        uint32 bossEntry = 0;

        switch (trigger->id)
        {
            case AT_ENTRANCE_ANSHAL: targetTrigger = AT_ANSHAL_ENTRANCE; break;
            case AT_ANSHAL_ENTRANCE: bossEntry = NPC_ANSHAL;  targetTrigger = AT_ENTRANCE_ANSHAL; break;
            case AT_ANSHAL_NEZIR:    bossEntry = NPC_ANSHAL;  targetTrigger = AT_NEZIR_ANSHAL; break;
            case AT_NEZIR_ANSHAL:    bossEntry = NPC_NEZIR;   targetTrigger = AT_ANSHAL_NEZIR; break;
            case AT_NEZIR_ROHASH:    bossEntry = NPC_NEZIR;   targetTrigger = AT_ROHASH_NEZIR; break;
            case AT_ROHASH_NEZIR:    bossEntry = NPC_ROHASH;  targetTrigger = AT_NEZIR_ROHASH; break;
            case AT_ROHASH_ENTRANCE: bossEntry = NPC_ROHASH;  targetTrigger = AT_ENTRANCE_ROHASH; break;
            case AT_ENTRANCE_ROHASH: targetTrigger = AT_ROHASH_ENTRANCE; break;
            default:
                    return false;
        }

        const AreaTriggerEntry * target = sAreaTriggerStore.LookupEntry(targetTrigger);

        if (!target)
            return false;

        const Position srcPos = { trigger->x, trigger->y, trigger->z, 0.0f };
        Position dest = srcPos;

        // Trigger position is right at the edge. Advance few feet further

        float angle = srcPos.GetAngle(target->x, target->y);
        float dist = srcPos.GetExactDist2d(target->x, target->y) + frand(10.0f, 15.0f);

        dest.m_positionX += dist * cos(angle);
        dest.m_positionY += dist * sin(angle);
        player->UpdateAllowedPositionZ(dest.m_positionX, dest.m_positionY, dest.m_positionZ);

        player->CastSpell(player, SPELL_SAFE_FALL, true);

        if (bossEntry != 0)
            if (Creature* boss = player->FindNearestCreature(bossEntry, 300.0f))
                boss->AI()->SetGUID(player->GetGUID(), DATA_PLAYER_LEAVES);

        Movement::MoveSplineInit init(player);
        init.MoveTo(dest.m_positionX, dest.m_positionY, dest.m_positionZ);
        init.SetParabolic(30.0f, 0);
        init.SetOrientationFixed(true);
        init.SetVelocity(40.0f);
        init.Launch();

        return true;
    }

public:
    at_slipstream_tot4w() : AreaTriggerScript("at_slipstream_tot4w") {}
};

void AddSC_boss_conclave_of_wind()
{
    new spell_conclave_winds_distance_checker();
    new spell_conclave_winds_damage();
    new boss_anshal();
    new npc_nurture_stalker();
    new boss_nezir();
    new boss_rohash();
    new spell_rohash_wind_blast_periodic();
    new at_slipstream_tot4w();
};

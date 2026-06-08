#include "bastion_of_twilight.h"
#include "SpellAuraEffects.h"
#include "ScriptPCH.h"
#include "Spell.h"

enum Spells
{
    // Feludius
    SPELL_HEART_OF_ICE              = 82665, // increasing dmg
    SPELL_FROST_IMBUED              = 82666,
    SPELL_HYDRO_LANCE               = 82752,
    SPELL_WATER_BOMB                = 82699,
    SPELL_WATERLOGGED               = 82762,
    SPELL_GLACIATE                  = 82746, // trigger frozen if Waterlogged, EFF_1
    SPELL_FROZEN                    = 82772,
    SPELL_FROST_BEACON              = 92307,
    SPELL_SUMMON_FROST_ORB          = 92267,
    // Ignacious
    SPELL_BURNING_BLOOD             = 82660, // increasing dmg
    SPELL_FLAME_IMBUED              = 82663,
    SPELL_AEGIS_OF_FLAME            = 82631,
    SPELL_RISING_FLAMES             = 82636, // triggers 82639 on tick (82643
    SPELL_FLAME_TORRENT             = 82777,
    SPELL_INFERNO_LEAP              = 82856,
    SPELL_INFERNO_LEAP_DMG          = 82857,
    SPELL_INFERNO_RUSH              = 82859,
    SPELL_INFERNO_RUSH_PERIODIC     = 88579,
    SPELL_FLAME_STRIKE_CAST         = 92212,
    SPELL_FLAME_STRIKE_VISUAL       = 92211,
    // Arion
    SPELL_CALL_WINDS                = 83491, // check if position is in los?
    SPELL_LIGHTNING_ROD             = 83099, // limit to 1, 15 sec duration
    SPELL_CHAIN_LIGHTNING_TARGET    = 83300,
    SPELL_CHAIN_LIGHTNING           = 83282,
    SPELL_DISPERSE_TARGET           = 83087,
    SPELL_DISPERSE                  = 83078,
    SPELL_LIGHTNING_BLAST           = 83070,
    SPELL_THUNDERSHOCK              = 83067, // less effective against grounded
    SPELL_STATIC_OVERLOAD           = 92067,
    SPELL_ELEMENTAL_STASIS          = 82285,
    // Terrastra
    SPELL_GRAVITY_WELL              = 83572,
    SPELL_HARDEN_SKIN               = 83718,
    SPELL_SHATTER                   = 83760,
    SPELL_ERUPTION_DUMMY            = 83675,
    SPELL_ERUPTION_SUMMON           = 83661, // 83662 on npc
    SPELL_ERUPTION_DMG              = 83692,
    SPELL_QUAKE                     = 83565, // more effective against grounded
    SPELL_GRAVITY_CORE              = 92075,
    // Elementium Monstrosity
    SPELL_TWILIGHT_XPLOSION         = 95789,
    SPELL_MERGE_HEALTH              = 82344, // cond
    SPELL_LAVA_SEED_TARGET          = 84913, // triggers 84911 on npc + 84912
    SPELL_LIQUID_ICE_PERIODIC       = 84914,
    SPELL_LIQUID_ICE_EFFECT         = 84915,
    SPELL_LIQUID_ICE_GROW           = 84917,
    SPELL_ELECTRIC_INSTABILITY      = 84526, // _Addon
    SPELL_ELECTRIC_INSTABILITY_EFF  = 84527,
    SPELL_ELECTRIC_INSTABILITY_DMG  = 84529,
    SPELL_CRYOGENIC_AURA            = 84918, // _addon, summon on tick
    SPELL_GRAVITY_CRUSH             = 84948,
    SPELL_GROUNDED                  = 83581,
    SPELL_SWIRLING_WINDS            = 83500
    // Serverside spells
    // Gravity Crash Vehicle Summon - 84947 - summons 45476
    // Liquid Ice summon - 84916 - summons 45452
    // Water Bomb Summon - 82675 - summons 44201 15x
};

enum Entities
{
    NPC_CONTROLLER                  = 43691,
    NPC_GRAVITY_CRUSH               = 45476,
    NPC_LIQUID_ICE                  = 45452,
    NPC_WATER_BOMB                  = 44201,
    NPC_INFERNO_RUSH                = 47501,
    NPC_VIOLENT_CYCLONE             = 44747,
    NPC_ERUPTION_STALKER            = 44845,
    NPC_TARGET_STALKER              = 44553,
    NPC_FLAME_STRIKE                = 49432
};

enum Misc
{
    ACTION_DESPAWN_SUMMONS          = 1,
    ACTION_ORB_DIED
};

static const Position centerPos = {-1009.010010f, -582.466980f, 831.984009f, 0.0f};
static const uint32 TELEPORT_HELPER_P1[MAX_ASCENDANTS] = {81799,81800,81796,81798};
static const uint32 TELEPORT_HELPER_P2[MAX_ASCENDANTS] = {82332,82331,82330,82329};
static const uint32 AEGIS_OF_FLAME_HELPER[MAX_DIFFICULTY] = {82631,92512,92513,92514};
static const uint8 PHASE_3_TALK[MAX_ASCENDANTS] = {DATA_ARION, DATA_TERRASTRA, DATA_FELUDIUS, DATA_IGNACIOUS};

#pragma region GenericAI

struct boss_twilight_ascendantAI : public ScriptedAI
{
    enum
    {
        ACTION_PHASE_2          = 1,
        ACTION_PHASE_3          = 2,
        MAX_ASCENDANTS          = 4
    };

    boss_twilight_ascendantAI(Creature* creature) : ScriptedAI(creature), summons(me)
    {
        for(uint8 i=0; i < MAX_ASCENDANTS; ++i)
            ascendantGUIDs[i] = 0;
        instance = me->GetInstanceScript();
    }

    InstanceScript * instance;
    EventMap events;
    SummonList summons;

    void Reset() { _Reset(); }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override { _DamageTaken(attacker, damage); }

    void JustSummoned(Creature* summon) { _JustSummoned(summon); }

    void EnterCombat(Unit* who) { _EnterCombat(who); }

    void _Reset()
    {
        events.Reset();
        phase = 0;
        phaseSwitch = false;
        summons.DespawnAll();
        me->SetVisible(true);
        //me->AddUnitState(UNIT_STATE_MELEE_ATTACKING);
    }

    void DoAction(int32 action)
    {
        switch (action)
        {
        case DATA_AC_PHASE_2_PASSIVE:
            SetCombatMovement(false);
        case DATA_AC_PHASE_2:
            phase = 1;
            events.Reset();
            phaseSwitch = false;
            break;
        case DATA_AC_PHASE_3:
            phase = 2;
            events.Reset();
            summons.DespawnAll();
            phaseSwitch = false;
            break;
        default:
            break;
        }
    }

    void _DamageTaken(Unit* /*attacker*/, uint32 damage)
    {
        if (!phaseSwitch && me->HealthBelowPctDamaged(25, damage))
        {
            switch(me->GetEntry())
            {
                case NPC_FELUDIUS:
                case NPC_IGNACIOUS:
                    if (phase == 0)
                    {
                        if (Creature * controller = me->GetCreature(*me, instance->GetGuidData(DATA_AC_CONTROLLER)))
                            controller->AI()->DoAction(DATA_AC_PHASE_2);
                        phaseSwitch = true;
                    }
                    break;
                case NPC_ARION:
                case NPC_TERRASTRA:
                    if (phase == 1)
                    {
                        if (Creature * controller = me->GetCreature(*me, instance->GetGuidData(DATA_AC_CONTROLLER)))
                            controller->AI()->DoAction(DATA_AC_PHASE_3);
                        phaseSwitch = true;
                    }
                    break;
            }
        }
    }

    void _JustSummoned(Creature* summon)
    {
        summons.Summon(summon);
    }

    void _EnterCombat(Unit* who)
    {
        DoZoneInCombat();
        me->setActive(true);

        if (Creature * controller = me->GetCreature(*me, instance->GetGuidData(DATA_AC_CONTROLLER)))
            controller->AI()->AttackStart(who);
    }

private:
    uint64 ascendantGUIDs[MAX_ASCENDANTS];
    uint8 phase;
    bool phaseSwitch;
};

class boss_ascendant_council_controller : public CreatureScript
{
    enum
    {
        EVENT_P3_MOVE               = 1,
        EVENT_SUMMON_MONSTROSITY,
        EVENT_ASCENDANTS_TURN,
        EVENT_PLAYER_CHECK,
        EVENT_P2_START,
        SAY_PHASE_3                 = 4
    };

    struct boss_ascendant_council_controllerAI : public BossAI
    {
        boss_ascendant_council_controllerAI(Creature* creature) : BossAI(creature, DATA_ASCENDANT_COUNCIL)
        {
            for(int i=0; i<4; ++i)
                councilGUIDs[i].Clear();
        }

        void Reset()
        {
            moveCount = 0;
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            instance->SetData(DATA_ELEMENTARY, DATA_ACCUMULATE);
            me->SetDisplayId(11686);
            _Reset();
        }

        void MoveInLineOfSight(Unit *)
        {
        }

        void SummonedCreatureDies(Creature* summon, Unit* /*killer*/)
        {
            if (summon->GetEntry() == NPC_MONSTROSITY)
            {
                for(int i=DATA_FELUDIUS; i<MAX_ASCENDANTS; ++i)
                    if (Creature* creature = me->GetCreature(*me, councilGUIDs[i]))
                        creature->DisappearAndDie();
                summons.Despawn(summon);
                me->Kill(me);
            }
        }

        void EnterEvadeMode()
        {
            for(int i=DATA_FELUDIUS; i<MAX_ASCENDANTS; ++i)
                if (Creature* creature = me->GetCreature(*me, councilGUIDs[i]))
                    creature->AI()->EnterEvadeMode();

            EntryCheckPredicate pred(NPC_MONSTROSITY);
            summons.DoAction(ACTION_DESPAWN_SUMMONS, pred);
            BossAI::EnterEvadeMode();
        }

        void AttackStart(Unit* target)
        {
            if (!target)
                return;

            if (me->Attack(target, true))
                DoStartNoMovement(target);
        }

        void EnterCombat(Unit* /*who*/)
        {
            _EnterCombat();
            instance->SetData(DATA_AC_CONTROLLER, 0);
            events.ScheduleEvent(EVENT_PLAYER_CHECK, 5000);
        }

        void SetGUID(ObjectGuid guid, int32 id)
        {
            councilGUIDs[id] = guid;
            if (me->IsInCombat() && id == DATA_TERRASTRA)
                for(int i=DATA_FELUDIUS; i<= DATA_IGNACIOUS; ++i)
                    if (Creature* creature = me->GetCreature(*me, councilGUIDs[i]))
                        creature->AI()->AttackStart(me->GetVictim());
        }

        void SetInactive(Creature* creature)
        {
            creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            creature->SetReactState(REACT_PASSIVE);
            creature->SetTarget(ObjectGuid::Empty);
            creature->RemoveAllAuras();
            creature->AttackStop();
        }

        void DoAction(int32 action)
        {
            if (action == DATA_AC_PHASE_2)
            {
                for(int i=DATA_FELUDIUS; i<= DATA_IGNACIOUS; ++i)
                {
                    if (Creature* creature = me->GetCreature(*me, councilGUIDs[i]))
                    {
                        creature->AI()->DoAction(DATA_AC_PHASE_2_PASSIVE);
                        SetInactive(creature);
                        creature->CastSpell(creature, TELEPORT_HELPER_P1[i], true);
                    }
                }
                for(int i=DATA_ARION; i<= DATA_TERRASTRA; ++i)
                {
                    if (Creature* creature = me->GetCreature(*me, councilGUIDs[i]))
                    {
                        creature->AI()->DoAction(DATA_AC_PHASE_2);
                        creature->CastSpell(creature, TELEPORT_HELPER_P1[i], true);
                        events.ScheduleEvent(EVENT_P2_START, 3000);
                    }
                }
            }
            else if (action == DATA_AC_PHASE_3)
            {
                for(int i=DATA_FELUDIUS; i<MAX_ASCENDANTS; ++i)
                {
                    if (Creature* creature = me->GetCreature(*me, councilGUIDs[i]))
                    {
                        if (i == DATA_ARION)
                            creature->CastSpell(creature, SPELL_ELEMENTAL_STASIS, true);

                        creature->AI()->DoAction(DATA_AC_PHASE_3);
                        SetInactive(creature);
                        creature->CastSpell(creature, TELEPORT_HELPER_P2[i], false);
                    }
                }

                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_SWIRLING_WINDS);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_GROUNDED);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_LIGHTNING_ROD);

                events.ScheduleEvent(EVENT_ASCENDANTS_TURN, 500);
                events.ScheduleEvent(EVENT_P3_MOVE, 3500);
                events.ScheduleEvent(EVENT_P3_MOVE, 7000);
                events.ScheduleEvent(EVENT_P3_MOVE, 10500);
                events.ScheduleEvent(EVENT_P3_MOVE, 14000);
                events.ScheduleEvent(EVENT_SUMMON_MONSTROSITY, 19000);
            }
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch(eventId)
                {
                case EVENT_P2_START:
                    if (Creature* creature = me->GetCreature(*me, councilGUIDs[DATA_ARION]))
                    {
                        creature->SetReactState(REACT_AGGRESSIVE);
                        creature->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        creature->AI()->AttackStart(me->GetVictim());
                        creature->SetInCombatWithZone();
                    }
                    if (Creature* creature = me->GetCreature(*me, councilGUIDs[DATA_TERRASTRA]))
                    {
                        creature->SetReactState(REACT_AGGRESSIVE);
                        creature->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        creature->AI()->AttackStart(me->GetVictim());
                        creature->SetInCombatWithZone();
                    }
                    break;
                case EVENT_ASCENDANTS_TURN:
                    for(int i=DATA_FELUDIUS; i<MAX_ASCENDANTS; ++i)
                        if (Creature* creature = me->GetCreature(*me, councilGUIDs[i]))
                            creature->SetFacingToObject(me);
                    break;
                case EVENT_P3_MOVE:
                    if (Creature* creature = me->GetCreature(*me, councilGUIDs[PHASE_3_TALK[moveCount]]))
                    {
                        Position pos = centerPos;
                        me->MovePosition(pos, 2.0f, creature->GetAngle(&centerPos));
                        creature->GetMotionMaster()->MovePoint(0, pos);
                        creature->AI()->Talk(SAY_PHASE_3);
                    }
                    ++moveCount;
                    break;
                case EVENT_SUMMON_MONSTROSITY:
                    {
                        uint64 healthPool = 0;
                        for(int i=DATA_FELUDIUS; i<MAX_ASCENDANTS; ++i)
                        {
                            if (Creature* creature = me->GetCreature(*me, councilGUIDs[i]))
                            {
                                creature->SetVisible(false);
                                healthPool += creature->GetHealth();
                            }
                        }
                        if (Creature* creature = me->SummonCreature(NPC_MONSTROSITY, centerPos, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 5000))
                        {
                            creature->CastSpell(creature, SPELL_TWILIGHT_XPLOSION, true);
                            creature->AI()->AttackStart(me->GetVictim());
                            creature->SetInCombatWithZone();
                            creature->SetHealth(healthPool);
                            creature->ResetPlayerDamageReq();
                        }
                        break;
                    }
                case EVENT_PLAYER_CHECK:
                    if (!SelectTarget(SELECT_TARGET_RANDOM, 0, 60.0f, true))
                        EnterEvadeMode();
                    else
                    {
                        DoZoneInCombat(); // Make sure all alive players are in the threatlist
                        events.ScheduleEvent(EVENT_PLAYER_CHECK, 5000);
                    }
                    break;
                default:
                    break;
                }
            }
        }

        ObjectGuid councilGUIDs[4];
        uint8 moveCount;
    };
public:
    boss_ascendant_council_controller() : CreatureScript("boss_ascendant_council_controller") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new boss_ascendant_council_controllerAI(creature);
    }
};

#pragma endregion GenericAI

#pragma region Feludius

class boss_feludius : public CreatureScript
{
    enum
    {
        EVENT_HEART_OF_ICE          = 1,
        EVENT_HYDRO_LANCE,
        EVENT_WATER_BOMB,
        EVENT_GLACIATE,
        EVENT_STATIC_OVERLOAD,
        EVENT_GRAVITY_CORE,

        SAY_AGGRO                   = 0,
        SAY_SLAY,
        EMOTE_GLACIATE,
        SAY_GLACIATE
    };

    struct boss_feludiusAI : public boss_twilight_ascendantAI
    {
        boss_feludiusAI(Creature* creature) : boss_twilight_ascendantAI(creature) { }

        void Reset()
        {
            me->SetReactState(REACT_AGGRESSIVE);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            _Reset();
        }

        void EnterCombat(Unit* who)
        {
            Talk(SAY_AGGRO);
            events.ScheduleEvent(EVENT_HEART_OF_ICE, urand(25000, 28000));
            events.ScheduleEvent(EVENT_HYDRO_LANCE, urand(10000, 12000));
            events.ScheduleEvent(EVENT_WATER_BOMB, urand(12000, 15000));
            if (IsHeroic())
                events.ScheduleEvent(EVENT_STATIC_OVERLOAD, urand(20000, 22000));
            _EnterCombat(who);
        }

        void KilledUnit(Unit* victim)
        {
            if (victim->GetTypeId() == TYPEID_PLAYER)
                Talk(SAY_SLAY);
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (attacker->HasAura(SPELL_FLAME_IMBUED))
                damage *= 2; // TODO: Find out the real bonus
            _DamageTaken(attacker, damage);
        }

        void SpellHit(Unit* /*caster*/, const SpellInfo *spell)
        {
            Spell * curSpell = me->GetCurrentSpell(CURRENT_GENERIC_SPELL);
            if (curSpell && (curSpell->m_spellInfo->Id == sSpellMgr->GetSpellForDifficultyFromSpellId(SPELL_HYDRO_LANCE, me)))
                for (uint8 i = 0; i < 3; ++i)
                    if (spell->Effects[i].Effect == SPELL_EFFECT_INTERRUPT_CAST)
                        me->InterruptSpell(CURRENT_GENERIC_SPELL, false);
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
                switch(eventId)
                {
                case EVENT_HEART_OF_ICE:
                    DoCast(SELECT_TARGET_RANDOM, SPELL_HEART_OF_ICE, true, 1, 0.0f, true, -SPELL_HEART_OF_ICE);
                    events.ScheduleEvent(EVENT_HEART_OF_ICE, urand(25000, 28000));
                    break;
                case EVENT_HYDRO_LANCE:
                    DoCast(SELECT_TARGET_RANDOM, SPELL_HYDRO_LANCE, false);
                    events.ScheduleEvent(EVENT_HYDRO_LANCE, urand(10000, 12000));
                    break;
                case EVENT_WATER_BOMB:
                    DoCast(me, SPELL_WATER_BOMB, false);
                    events.ScheduleEvent(EVENT_WATER_BOMB, urand(33000, 35000));
                    events.ScheduleEvent(EVENT_GLACIATE, urand(8000, 10000));
                    break;
                case EVENT_GLACIATE:
                    DoCast(me, SPELL_GLACIATE, false);
                    Talk(EMOTE_GLACIATE);
                    Talk(SAY_GLACIATE);
                    break;
                case EVENT_STATIC_OVERLOAD:
                    if (Creature* creature = me->FindNearestCreature(NPC_ARION, 300.0f))
                        creature->CastSpell(creature, SPELL_STATIC_OVERLOAD, false);
                    events.ScheduleEvent(EVENT_GRAVITY_CORE, 5000);
                    break;
                case EVENT_GRAVITY_CORE:
                    if (Creature* creature = me->FindNearestCreature(NPC_TERRASTRA, 300.0f))
                        creature->CastSpell(creature, SPELL_GRAVITY_CORE, false);
                    events.ScheduleEvent(EVENT_STATIC_OVERLOAD, 20000);
                    break;
                default:
                    break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
public:
    boss_feludius() : CreatureScript("boss_feludius") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new boss_feludiusAI(creature);
    }
};

class spell_council_glaciate : public SpellScriptLoader
{
public:
    spell_council_glaciate() : SpellScriptLoader("spell_council_glaciate") { }

    class spell_council_glaciate_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_council_glaciate_SpellScript)

        void HandleDamage(SpellEffIndex /*effIndex*/)
        {
            Unit* target = GetHitUnit();
            Unit* caster = GetCaster();
            if (!target || !caster)
                return;
            float dist = std::max(caster->GetDistance(target), 1.0f);
            SetHitDamage(int32(float(GetHitDamage()) / dist));
        }

        void HandleScript(SpellEffIndex /*effIndex*/)
        {
            Unit* target = GetHitUnit();
            Unit* caster = GetCaster();
            if (!target || !caster)
                return;

            if (target->HasAura(SPELL_WATERLOGGED))
                caster->CastSpell(target, SPELL_FROZEN, true);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_council_glaciate_SpellScript::HandleDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            OnEffectHitTarget += SpellEffectFn(spell_council_glaciate_SpellScript::HandleScript, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_council_glaciate_SpellScript();
    }
};

#pragma endregion Feludius

#pragma region Ignacious

class boss_ignacious : public CreatureScript
{
    enum
    {
        EVENT_BURNING_BLOOD         = 1,
        EVENT_AEGIS_OF_FLAME,
        EVENT_FLAME_TORRENT,
        EVENT_INFERNO_LEAP,
        EVENT_SUMMON_PERIODIC,
        EVENT_AGGRO_QUOTE,
        EVENT_RUSH,

        SAY_AGGRO                   = 0,
        SAY_SLAY,
        SAY_RISING_FLAMES,
        EMOTE_RISING_FLAMES
    };

    struct boss_ignaciousAI : public boss_twilight_ascendantAI
    {
        boss_ignaciousAI(Creature* creature) : boss_twilight_ascendantAI(creature) { }

        void Reset()
        {
            me->SetReactState(REACT_AGGRESSIVE);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            _Reset();
            victimGUID.Clear();
        }

        void EnterCombat(Unit* who)
        {
            events.ScheduleEvent(EVENT_AGGRO_QUOTE, 5000);
            events.ScheduleEvent(EVENT_BURNING_BLOOD, urand(28000, 30000));
            events.ScheduleEvent(EVENT_AEGIS_OF_FLAME, 30000);
            events.ScheduleEvent(EVENT_INFERNO_LEAP, urand(8000, 10000));
            events.ScheduleEvent(EVENT_FLAME_TORRENT, 5000);
            DoZoneInCombat();
            _EnterCombat(who);
        }

        void SpellHit(Unit* /*caster*/, const SpellInfo *spell)
        {
            if (me->HasAura(SPELL_RISING_FLAMES) && !me->HasAura(AEGIS_OF_FLAME_HELPER[GetDifficulty()]))
                for (uint8 i = 0; i < 3; ++i)
                    if (spell->Effects[i].Effect == SPELL_EFFECT_INTERRUPT_CAST)
                        me->RemoveAurasDueToSpell(SPELL_RISING_FLAMES);
        }

        void KilledUnit(Unit* victim)
        {
            if (victim->GetTypeId() == TYPEID_PLAYER)
                Talk(SAY_SLAY);
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (attacker->HasAura(SPELL_FROST_IMBUED))
                damage *= 2; // TODO: Find out the real bonus
            _DamageTaken(attacker, damage);
        }

        void MovementInform(uint32 type, uint32 id)
        {
            if (type == EFFECT_MOTION_TYPE && id == EVENT_JUMP)
            {
                me->SetReactState(REACT_AGGRESSIVE);
                DoCast(me, SPELL_INFERNO_LEAP_DMG, true);

                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MoveIdle();
                events.ScheduleEvent(EVENT_RUSH, 1000);
            }
            if (type == POINT_MOTION_TYPE)
            {
                if (id == EVENT_CHARGE) // Infernal Rush
                {
                    if (Unit* victim = me->GetVictim())
                    {
                        me->SetTarget(victim->GetGUID());
                        DoStartMovement(victim);
                    }

                    Position pos;
                    me->GetPosition(&pos);
                    for(int i=0; i<me->GetDistance2d(leapPos.GetPositionX(), leapPos.GetPositionY()); i+=5)
                    {
                        float angle = me->GetAngle(leapPos.GetPositionX(), leapPos.GetPositionY());
                        pos.m_positionX += 5.0f * std::cos(angle);
                        pos.m_positionY += 5.0f * std::sin(angle);
                        me->UpdateGroundPositionZ(pos.m_positionX, pos.m_positionY, pos.m_positionZ);
                        me->SummonCreature(NPC_INFERNO_RUSH, pos, TEMPSUMMON_TIMED_DESPAWN, 30000);
                    }
                }
            }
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
                switch(eventId)
                {
                case EVENT_AGGRO_QUOTE:
                    Talk(SAY_AGGRO);
                    break;
                case EVENT_BURNING_BLOOD:
                    DoCast(SELECT_TARGET_RANDOM, SPELL_BURNING_BLOOD, true, 1, 0.0f, true, -SPELL_BURNING_BLOOD);
                    events.ScheduleEvent(EVENT_BURNING_BLOOD, urand(25000, 28000));
                    break;
                case EVENT_AEGIS_OF_FLAME:
                    DoCast(me, SPELL_AEGIS_OF_FLAME, true);
                    DoCast(me, SPELL_RISING_FLAMES, false);
                    Talk(EMOTE_RISING_FLAMES);
                    Talk(SAY_RISING_FLAMES);
                    events.ScheduleEvent(EVENT_AEGIS_OF_FLAME, 60000);
                    break;
                case EVENT_FLAME_TORRENT:
                    DoCast(me, SPELL_FLAME_TORRENT, false);
                    events.ScheduleEvent(EVENT_FLAME_TORRENT, urand(8000, 16000));
                    break;
                case EVENT_INFERNO_LEAP:
                    if (Unit* victim = me->GetVictim())
                        victimGUID = victim->GetGUID();
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, -10.0f, true))
                    {
                        me->SetReactState(REACT_PASSIVE);
                        me->SetTarget(target->GetGUID());
                        me->GetMotionMaster()->Clear();
                        me->GetMotionMaster()->MoveIdle();
                        target->GetPosition(&leapPos);
                        me->GetMotionMaster()->MoveJump(leapPos, 20.0f, 15.0f);
                        //DoCast(target, SPELL_INFERNO_LEAP, false); // Jump speeds or time does not match the animation
                        events.DelayEvents(4000);
                    }
                    events.ScheduleEvent(EVENT_INFERNO_LEAP, 15000);
                    break;
                case EVENT_RUSH:
                    {
                        Unit* target = Unit::GetUnit(*me, victimGUID);
                        if (!target)
                            target = me->GetVictim();
                        if (target)
                            DoCast(target, SPELL_INFERNO_RUSH, true);
                    }
                    break;
                default:
                    break;
                }
            }

            DoMeleeAttackIfReady();
        }

    private:
        Position leapPos;
        ObjectGuid victimGUID;
    };
public:
    boss_ignacious() : CreatureScript("boss_ignacious") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new boss_ignaciousAI(creature);
    }
};

class spell_council_stacking_damage_dot : public SpellScriptLoader
{
public:
    spell_council_stacking_damage_dot() : SpellScriptLoader("spell_council_stacking_damage_dot") { }

    class spell_council_stacking_damage_dot_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_council_stacking_damage_dot_AuraScript)

        void HandleEffectPeriodicUpdate(AuraEffect* aurEff)
        {
            if (aurEff->GetTickNumber() > 1)
                aurEff->SetAmount(aurEff->GetAmount() * 2); // baseAmt^tickCnt
        }

        void Register()
        {
            OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(spell_council_stacking_damage_dot_AuraScript::HandleEffectPeriodicUpdate, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL_WITH_VALUE);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_council_stacking_damage_dot_AuraScript();
    }
};

#pragma endregion Ignacious

#pragma region Arion

class boss_arion : public CreatureScript
{
    enum
    {
        EVENT_CALL_WINDS        = 1,
        EVENT_LIGHTNING_ROD,
        EVENT_CHAIN_LIGHTNING,
        EVENT_DISPERSE,
        EVENT_LIGHTNING_BLAST,
        EVENT_THUNDERSHOCK,
        EVENT_THUNDERSHOCK_WARN,
        EVENT_RESUME_MOVEMENT,
        EVENT_FROZEN_ORB,
        EVENT_FLAME_STRIKE,

        SAY_AGGRO               = 0,
        SAY_SLAY,
        SAY_CALL_WINDS,
        EMOTE_THUNDERSHOCK,
        EMOTE_THUNDERSHOCK_WARN      = 5
    };

    struct boss_arionAI : public boss_twilight_ascendantAI
    {
        boss_arionAI(Creature* creature) : boss_twilight_ascendantAI(creature) { }

        void Reset()
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            orbCD = false;
            _Reset();
        }

        void EnterCombat(Unit* who)
        {
            Talk(SAY_AGGRO);
            events.ScheduleEvent(EVENT_CALL_WINDS, 8000);
            events.ScheduleEvent(EVENT_LIGHTNING_ROD, urand(15000, 18000));
            events.ScheduleEvent(EVENT_DISPERSE, urand(15000, 20000));
            events.ScheduleEvent(EVENT_THUNDERSHOCK, 70000);
            events.ScheduleEvent(EVENT_THUNDERSHOCK_WARN, 65000);
            if (IsHeroic())
                events.ScheduleEvent(EVENT_FROZEN_ORB, 20000);
            _EnterCombat(who);
        }

        void DoAction(int32 action)
        {
            if (action == ACTION_ORB_DIED && !orbCD)
                events.RescheduleEvent(EVENT_FROZEN_ORB, 500);
            boss_twilight_ascendantAI::DoAction(action);
        }

        void SpellHitTarget(Unit* target, const SpellInfo * spell)
        {
            if (spell->Id == SPELL_CHAIN_LIGHTNING_TARGET)
            {
                if (target->HasAura(SPELL_LIGHTNING_ROD))
                {
                    DoCast(target, SPELL_CHAIN_LIGHTNING, true);
                    target->RemoveAurasDueToSpell(SPELL_LIGHTNING_ROD);
                }
            }
            else if (spell->Id == SPELL_DISPERSE_TARGET)
                DoCast(target, SPELL_DISPERSE, true);
        }

        void SpellHit(Unit* /*caster*/, const SpellInfo *spell)
        {
            Spell * curSpell = me->GetCurrentSpell(CURRENT_GENERIC_SPELL);
            if (curSpell && (curSpell->m_spellInfo->Id == sSpellMgr->GetSpellForDifficultyFromSpellId(SPELL_LIGHTNING_BLAST, me)))
                for (uint8 i = 0; i < 3; ++i)
                    if (spell->Effects[i].Effect == SPELL_EFFECT_INTERRUPT_CAST)
                        me->InterruptSpell(CURRENT_GENERIC_SPELL, false);
        }

        void KilledUnit(Unit* victim)
        {
            if (victim->GetTypeId() == TYPEID_PLAYER)
                Talk(SAY_SLAY);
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
                switch(eventId)
                {
                case EVENT_CALL_WINDS:
                    Talk(SAY_CALL_WINDS);
                    DoCast(me, SPELL_CALL_WINDS);
                    events.ScheduleEvent(EVENT_CALL_WINDS, urand(30000, 35000));
                    break;
                case EVENT_LIGHTNING_ROD:
                    DoCast(me, SPELL_LIGHTNING_ROD, true);
                    events.ScheduleEvent(EVENT_LIGHTNING_ROD, 14000);
                    events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(8000, 10000));
                    break;
                case EVENT_CHAIN_LIGHTNING:
                    DoCast(me, SPELL_CHAIN_LIGHTNING_TARGET, true);
                    break;
                case EVENT_DISPERSE:
                    {
                        Position pos = centerPos;
                        me->MovePositionToFirstCollision(pos, (float)urand(40, 55), (float)rand_norm() * static_cast<float>(2 * M_PI), me->GetObjectSize());
                        me->SummonCreature(NPC_TARGET_STALKER, pos, TEMPSUMMON_TIMED_DESPAWN, 5000);
                        me->GetMotionMaster()->Clear();
                        me->GetMotionMaster()->MoveIdle();
                        DoCast(me, SPELL_DISPERSE_TARGET, true);
                        events.ScheduleEvent(EVENT_DISPERSE, urand(30000, 33000));
                        events.ScheduleEvent(EVENT_LIGHTNING_BLAST, 200);
                        events.ScheduleEvent(EVENT_RESUME_MOVEMENT, 2000);
                    }
                    break;
                case EVENT_LIGHTNING_BLAST:
                    DoCastVictim(SPELL_LIGHTNING_BLAST);
                    break;
                case EVENT_THUNDERSHOCK:
                    DoCast(me, SPELL_THUNDERSHOCK, false);
                    Talk(EMOTE_THUNDERSHOCK);
                    events.ScheduleEvent(EVENT_THUNDERSHOCK, 70000);
                    break;
                case EVENT_THUNDERSHOCK_WARN:
                    Talk(EMOTE_THUNDERSHOCK_WARN);
                    events.ScheduleEvent(EVENT_THUNDERSHOCK_WARN, 70000);
                    break;
                case EVENT_RESUME_MOVEMENT:
                    if (Unit* victim = me->GetVictim())
                        DoStartMovement(victim);
                    break;
                case EVENT_FROZEN_ORB:
                    if (Creature* creature = me->FindNearestCreature(NPC_FELUDIUS, 300.0f))
                        if (Unit* victim = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                            creature->CastSpell(victim, SPELL_SUMMON_FROST_ORB, false);
                    orbCD = true;
                    events.ScheduleEvent(EVENT_FLAME_STRIKE, 10000);
                    break;
                case EVENT_FLAME_STRIKE:
                    if (Creature* creature = me->FindNearestCreature(NPC_IGNACIOUS, 300.0f))
                        if (Unit* victim = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                            if (Creature* stalker = me->SummonCreature(NPC_FLAME_STRIKE, *victim))
                            {
                                creature->CastSpell(stalker, SPELL_FLAME_STRIKE_CAST, false);
                                stalker->CastSpell(stalker, SPELL_FLAME_STRIKE_VISUAL, true);
                            }
                    orbCD = false;
                    events.ScheduleEvent(EVENT_FROZEN_ORB, 10000);
                    break;
                default:
                    break;
                }
            }

            DoMeleeAttackIfReady();
        }
        private:
            bool orbCD;
    };
public:
    boss_arion() : CreatureScript("boss_arion") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new boss_arionAI(creature);
    }
};

class npc_violent_cyclone : public CreatureScript
{
    struct npc_violent_cycloneAI : public ScriptedAI
    {
        npc_violent_cycloneAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            moving = true;
            moveTimer = 500;
            me->AddUnitMovementFlag(MOVEMENTFLAG_WALKING);
            NextPoint();
        }

        void MovementInform(uint32 type, uint32 /*id*/)
        {
            if (type == POINT_MOTION_TYPE)
            {
                moveTimer = 500;
                moving = false;
            }
        }

        void NextPoint()
        {
            Position pos = centerPos;
            me->MovePosition(pos, 30.0f * (float)rand_norm(), (float)rand_norm() * static_cast<float>(2 * M_PI));
            me->GetMotionMaster()->MovePoint(0, pos);
        }

        void UpdateAI(uint32 diff)
        {
            if (moving)
                return;

            if (moveTimer <= diff)
            {
                NextPoint();
                moving = true;
            }else moveTimer -= diff;
        }
    private:
        bool moving;
        uint32 moveTimer;
    };
public:
    npc_violent_cyclone() : CreatureScript("npc_violent_cyclone") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_violent_cycloneAI(creature);
    }
};

class spell_lightning_rod : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        void FilterTargets(WorldObjectList& unitList)
        {
            Unit* caster = GetCaster();
            if (caster->GetTypeId() != TYPEID_UNIT)
                return;
            uint32 size = ((ScriptedAI*)caster->GetAI())->Is25ManRaid() ? 3 : 1;
            Trinity::Containers::RandomResizeList(unitList, size);
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        }
    };

public:
    spell_lightning_rod() : SpellScriptLoader("spell_lightning_rod") { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl();
    }
};

class spell_council_thundershock : public SpellScriptLoader
{
    class spell_council_thundershock_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_council_thundershock_SpellScript)

        void HandleDamage(SpellEffIndex /*effIndex*/)
        {
            Unit* target = GetHitUnit();
            Unit* caster = GetCaster();
            if (!target || !caster)
                return;

            if (target->HasAura(SPELL_GROUNDED))
                SetHitDamage(GetHitDamage() / 2);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_council_thundershock_SpellScript::HandleDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };
public:
    spell_council_thundershock() : SpellScriptLoader("spell_council_thundershock") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_council_thundershock_SpellScript();
    }
};

#pragma endregion Arion

#pragma region Terrastra

class boss_terrastra : public CreatureScript
{
    enum
    {
        EVENT_GRAVITY_WELL          = 1,
        EVENT_HARDEN_SKIN,
        EVENT_ERUPTION,
        EVENT_QUAKE,
        EVENT_QUAKE_WARN,
        EVENT_AGGRO_QUOTE,

        SAY_SLAY                    = 0,
        SAY_AGGRO,
        EMOTE_QUAKE,
        SAY_QUAKE,
        EMOTE_QUAKE_WARN            = 5,
    };

    struct boss_terrastraAI : public boss_twilight_ascendantAI
    {
        boss_terrastraAI(Creature* creature) : boss_twilight_ascendantAI(creature) { }

        void Reset()
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            _Reset();
        }

        void EnterCombat(Unit* who)
        {
            events.ScheduleEvent(EVENT_AGGRO_QUOTE, 4000);
            events.ScheduleEvent(EVENT_QUAKE, 35000);
            events.ScheduleEvent(EVENT_QUAKE_WARN, 30000);
            events.ScheduleEvent(EVENT_GRAVITY_WELL, urand(5000, 8000));
            events.ScheduleEvent(EVENT_HARDEN_SKIN, urand(15000, 18000));
            events.ScheduleEvent(EVENT_ERUPTION, urand(8000, 10000));
            _EnterCombat(who);
        }

        void SpellHitTarget(Unit* /*target*/, const SpellInfo * spell)
        {
            if (spell->Id == SPELL_ERUPTION_DUMMY)
            {
                Position pos;
                for(int i=0; i<5; ++i)
                {
                    me->GetNearPosition(pos, 5.0f, M_PI / 2 * i);
                    me->CastSpell(pos, SPELL_ERUPTION_SUMMON, true);
                }
            }
        }

        void KilledUnit(Unit* victim)
        {
            if (victim->GetTypeId() == TYPEID_PLAYER)
                Talk(SAY_SLAY);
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
                switch(eventId)
                {
                case EVENT_AGGRO_QUOTE:
                    Talk(SAY_AGGRO);
                    break;
                case EVENT_GRAVITY_WELL:
                    DoCast(SELECT_TARGET_RANDOM, SPELL_GRAVITY_WELL, false);
                    events.ScheduleEvent(EVENT_GRAVITY_WELL, urand(15000, 17000));
                    break;
                case EVENT_HARDEN_SKIN:
                    DoCast(me, SPELL_HARDEN_SKIN, false);
                    events.ScheduleEvent(EVENT_HARDEN_SKIN, urand(30000, 35000));
                    break;
                case EVENT_ERUPTION:
                    DoCast(me, SPELL_ERUPTION_DUMMY, false);
                    events.ScheduleEvent(EVENT_ERUPTION, urand(15000, 17000));
                    break;
                case EVENT_QUAKE:
                    DoCast(me, SPELL_QUAKE, false);
                    events.ScheduleEvent(EVENT_QUAKE, 70000);
                    break;
                case EVENT_QUAKE_WARN:
                    Talk(EMOTE_QUAKE_WARN);
                    events.ScheduleEvent(EVENT_QUAKE_WARN, 70000);
                    break;
                default:
                    break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
public:
    boss_terrastra() : CreatureScript("boss_terrastra") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new boss_terrastraAI(creature);
    }
};

class spell_harden_skin : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        void OnRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
        {
            Unit* caster = GetCaster();
            if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_ENEMY_SPELL || !caster)
                return;

            int32 bp0 = aurEff->GetBaseAmount();
            caster->CastCustomSpell(caster, SPELL_SHATTER, &bp0, NULL, NULL, true);
        }

        void Absorb(AuraEffect * , DamageInfo &dmgInfo, uint32& absorbAmount)
        {
            absorbAmount = dmgInfo.GetDamage() / 2;
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(script_impl::OnRemove, EFFECT_1, SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL);
            OnEffectAbsorb += AuraEffectAbsorbFn(script_impl::Absorb, EFFECT_1);
        }
    };

public:
    spell_harden_skin() : SpellScriptLoader("spell_harden_skin") { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl();
    }
};

class npc_bot_gravity_well : public CreatureScript
{
    enum
    {
        SPELL_GRAVITY_WELL_PRESPAWN     = 95760,
        SPELL_MAGNETIC_PULL_SLOW        = 83587,
        SPELL_MAGNETIC_PULL_DOT         = 83579
    };

    struct npc_gravity_wellAI : public ScriptedAI
    {
        npc_gravity_wellAI(Creature* creature) : ScriptedAI(creature)
        {
            activeTimer = 3000;
        }

        void UpdateAI(uint32 diff)
        {
            if (activeTimer)
            {
                if (activeTimer <= diff)
                {
                    me->RemoveAurasDueToSpell(SPELL_GRAVITY_WELL_PRESPAWN);
                    DoCast(me, SPELL_MAGNETIC_PULL_DOT, true);
                    DoCast(me, SPELL_MAGNETIC_PULL_SLOW, true);
                    activeTimer = 0;
                }else activeTimer -= diff;
            }
        }

    private:
        uint32 activeTimer;
    };
public:
    npc_bot_gravity_well() : CreatureScript("npc_bot_gravity_well") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_gravity_wellAI(creature);
    }
};

#pragma endregion Terrastra

#pragma region ElementiumMonstrosity

class boss_elementium_monstrosity : public CreatureScript
{
    enum
    {
        EVENT_LIQUID_ICE            = 1,
        EVENT_GRAVITY_CRUSH,
        EVENT_LAVA_PLUME,

        SAY_AGGRO                   = 0,
        SAY_SLAY,
        SAY_GRAVITY_CRUSH,
        SAY_DEATH,

        SPELL_BOSS_HITTIN_YA        = 88520,
    };

    struct boss_elementium_monstrosityAI : public ScriptedAI
    {
        boss_elementium_monstrosityAI(Creature* creature) : ScriptedAI(creature), summons(me) { }

        void Reset()
        {
            elementaryStatus = -1;
            events.Reset();
            summons.DespawnAll();
            activeTimer = 0;

            SetCombatMovement(false);
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
        }

        void EnterCombat(Unit* /*who*/)
        {
            Talk(SAY_AGGRO);
            DoCast(me, SPELL_ELECTRIC_INSTABILITY, true);
            DoCast(me, SPELL_CRYOGENIC_AURA, true);
            DoCast(me, SPELL_BOSS_HITTIN_YA, true);
            events.ScheduleEvent(EVENT_LIQUID_ICE, 2000);
            events.ScheduleEvent(EVENT_GRAVITY_CRUSH, urand(30000, 32000));
            events.ScheduleEvent(EVENT_LAVA_PLUME, 18000);
        }

        void SpellHitTarget(Unit* victim, const SpellInfo * spell)
        {
            if (spell->Id == SPELL_ELECTRIC_INSTABILITY_EFF)
                DoCast(victim, SPELL_ELECTRIC_INSTABILITY_DMG, true);
        }

        void DoAction(int32 action)
        {
            if (action == ACTION_DESPAWN_SUMMONS)
                summons.DespawnAll();
        }

        void IsSummonedBy(Unit* )
        {
            activeTimer = 4000;
        }

        void JustSummoned(Creature* creature)
        {
            summons.Summon(creature);
        }

        void KilledUnit(Unit* victim)
        {
            if (victim->GetTypeId() == TYPEID_PLAYER)
                Talk(SAY_SLAY);
        }

        void JustDied(Unit* /*killer*/)
        {
            me->ToTempSummon()->SetTempSummonType(TEMPSUMMON_MANUAL_DESPAWN);
            me->SetCorpseDelay(3600);
            Talk(SAY_DEATH);
            summons.DespawnAll();
        }

        void UpdateAI(uint32 diff)
        {
            if (activeTimer)
            {
                if (activeTimer <= diff)
                {
                    activeTimer = 0;
                    SetCombatMovement(true);
                    if (Unit* victim = me->GetVictim())
                        DoStartMovement(victim);
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                }else activeTimer -= diff;
                return;
            }

            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch(eventId)
                {
                case EVENT_LIQUID_ICE:
                    if (Aura * aur = me->GetAura(sSpellMgr->GetSpellForDifficultyFromSpellId(SPELL_LIQUID_ICE_EFFECT, me)))
                    {
                        if (Unit* caster = aur->GetCaster())
                            DoCast(caster, SPELL_LIQUID_ICE_GROW, true);
                    }else
                    {
                        me->SummonCreature(NPC_LIQUID_ICE, *me);
                        if (elementaryStatus == 0)
                            me->GetInstanceScript()->SetData(DATA_ELEMENTARY, DATA_ACCUMULATE);

                        ++elementaryStatus;
                    }
                    events.ScheduleEvent(EVENT_LIQUID_ICE, 5000);
                    break;
                case EVENT_GRAVITY_CRUSH:
                    DoCast(me, SPELL_GRAVITY_CRUSH, false);
                    Talk(SAY_GRAVITY_CRUSH);
                    events.ScheduleEvent(EVENT_GRAVITY_CRUSH, 30000);
                    break;
                case EVENT_LAVA_PLUME:
                    events.DelayEvents(2000);
                    DoCast(me, SPELL_LAVA_SEED_TARGET, false);
                    me->ClearUnitState(UNIT_STATE_CASTING);
                    events.ScheduleEvent(EVENT_LAVA_PLUME, 20000);
                    break;
                default:
                    break;
                }
            }
            DoMeleeAttackIfReady();
        }

    private:
        uint32 activeTimer;
        EventMap events;
        SummonList summons;
        int8 elementaryStatus;
    };
public:
    boss_elementium_monstrosity() : CreatureScript("boss_elementium_monstrosity") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new boss_elementium_monstrosityAI(creature);
    }
};

class spell_liquid_ice : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        void FilterTargets(WorldObjectList& unitList)
        {
            Unit* caster = GetCaster();
            if (!caster || unitList.empty())
                return;

            float radius = INTERACTION_DISTANCE * caster->GetFloatValue(OBJECT_FIELD_SCALE_X);

            for(WorldObjectList::iterator itr = unitList.begin(); itr != unitList.end();)
            {
                Unit* unit = (*itr)->ToUnit();
                if (unit->GetExactDist2d(caster) > radius)
                    itr = unitList.erase(itr);
                else
                     ++itr;
            }
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(script_impl::FilterTargets, EFFECT_1, TARGET_UNIT_SRC_AREA_ENTRY);
        }
    };

public:
    spell_liquid_ice() : SpellScriptLoader("spell_liquid_ice") { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl();
    }
};

class spell_council_gravity_crush : public SpellScriptLoader
{
    enum
    {
        SPELL_ENTER_VEHICLE             = 84952,
        SPELL_HITTIN_YA_EFFECT          = 88519
    };

    class spell_council_gravity_crush_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_council_gravity_crush_SpellScript)

        WorldObjectList targetList;

        void HandleEffect(SpellEffIndex /*effIndex*/)
        {
            PreventHitDefaultEffect(EFFECT_2);
            Unit* target = GetHitUnit();
            Unit* caster = GetCaster();
            if (!target || !caster)
                return;

            Position targetPos;
            target->GetPosition(&targetPos);
            const Position offset = {0.0f, 0.0f, 30.0f, 0.0f};

            if (Creature* summon = caster->SummonCreature(NPC_GRAVITY_CRUSH, targetPos, TEMPSUMMON_TIMED_DESPAWN, 6500))
            {
                target->CastSpell(summon, SPELL_ENTER_VEHICLE, true);
                targetPos.RelocateOffset(offset);
                summon->GetMotionMaster()->MovePoint(0, targetPos);
            }
        }

        void FilterTargets(WorldObjectList& unitList)
        {
            if (!targetList.empty())
            {
                unitList = targetList;
                return;
            }

            Unit* caster = GetCaster();
            if (!caster)
                return;
            uint32 targetCnt = 1;
            if (Difficulty diff = caster->GetMap()->GetDifficulty())
                if (diff == RAID_DIFFICULTY_25MAN_NORMAL || diff == RAID_DIFFICULTY_25MAN_HEROIC)
                    targetCnt = 3;

            for(WorldObjectList::iterator itr = unitList.begin(); itr != unitList.end();)
            {
                Unit* unit = (*itr)->ToUnit();
                if (unit->HasAura(SPELL_HITTIN_YA_EFFECT))
                    itr = unitList.erase(itr);
                else
                    ++itr;
            }

            Trinity::Containers::RandomResizeList(unitList, targetCnt);
            targetList = unitList;
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_council_gravity_crush_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_council_gravity_crush_SpellScript::FilterTargets, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_council_gravity_crush_SpellScript::FilterTargets, EFFECT_2, TARGET_UNIT_SRC_AREA_ENEMY);
            OnEffectHitTarget += SpellEffectFn(spell_council_gravity_crush_SpellScript::HandleEffect, EFFECT_2, SPELL_EFFECT_FORCE_CAST);
        }
    };
public:
    spell_council_gravity_crush() : SpellScriptLoader("spell_council_gravity_crush") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_council_gravity_crush_SpellScript();
    }
};

class npc_plume_stalker : public CreatureScript
{
    enum
    {
        SPELL_LAVA_SEED_VIS         = 84911,
        SPELL_LAVA_PLUME            = 84912
    };

    struct npc_plume_stalkerAI : public ScriptedAI
    {
        npc_plume_stalkerAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            me->SetReactState(REACT_PASSIVE);
            lavaSeed = false;
            move = false;
            actionTimer = 2000;
            moveTimer = 6000;
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveIdle();
        }

        void SpellHit(Unit* /*caster*/, const SpellInfo * spell)
        {
            if (spell->Id == SPELL_LAVA_SEED_TARGET)
            {
                lavaSeed = true;
            }
        }

        void UpdateAI(uint32 diff)
        {
            if (lavaSeed)
            {
                if (actionTimer <= diff)
                {
                    lavaSeed = false;
                    actionTimer = 2000;
                    DoCast(me, SPELL_LAVA_PLUME, true);
                    me->RemoveAurasDueToSpell(SPELL_LAVA_SEED_VIS);

                    moveTimer = 6000;
                    move = true;
                }else actionTimer -= diff;
            }

            if (move)
            {
                if (moveTimer <= diff)
                {
                    move = false;
                    //me->GetMotionMaster()->Clear();
                    //me->GetMotionMaster()->MoveRandom(10.0f);
                    moveTimer = 1000;
                    Position pos;
                    me->GetRandomNearPosition(pos, 10.0f);
                    me->GetMotionMaster()->MovePoint(0, pos);
                }else moveTimer -= diff;
            }
        }

    private:
        bool lavaSeed;
        bool move;
        uint32 moveTimer;
        uint32 actionTimer;
    };
public:
    npc_plume_stalker() : CreatureScript("npc_plume_stalker") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_plume_stalkerAI(creature);
    }
};

class spell_council_electric_instability : public SpellScriptLoader
{
    class spell_council_electric_instability_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_council_electric_instability_SpellScript)

        void HandleDamage(SpellEffIndex /*effIndex*/)
        {
            Unit* target = GetHitUnit();
            Unit* caster = GetCaster();
            if (!target || !caster)
                return;

            if (AuraEffect * aur = caster->GetAuraEffect(SPELL_ELECTRIC_INSTABILITY, EFFECT_0))
                if (int32 bonus = aur->GetTickNumber() * 10)
                    SetHitDamage( GetHitDamage() + CalculatePct(GetHitDamage(), bonus));
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_council_electric_instability_SpellScript::HandleDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };
public:
    spell_council_electric_instability() : SpellScriptLoader("spell_council_electric_instability") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_council_electric_instability_SpellScript();
    }
};

#pragma endregion ElementiumMonstrosity

class npc_bot_frozen_orb : public CreatureScript
{
    enum
    {
        SPELL_FROZEN_ORB_PERIODIC           = 92302,
        SPELL_FROZEN_ORB_PERIODIC_EFF       = 92303,
        SPELL_GLACIATE_ORB                  = 92548,
        SPELL_FLAME_STRIKE_EFF              = 92214,
        SPELL_FROST_XPLOSION                = 94739,
        SPELL_SPEED_STACK                   = 99250
    };

    struct npc_bot_frozen_orbAI : public ScriptedAI
    {
        npc_bot_frozen_orbAI(Creature* creature) : ScriptedAI(creature)
        {
            done = false;
            SetCombatMovement(false);
        }

        void Reset() override
        {
            me->SetInCombatWithZone();
            speedTimer = 1000;
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            damage = 0;
        }

        void IsSummonedBy(Unit* /*summoner*/) override
        {
            if (Creature* summoner = me->FindNearestCreature(NPC_TERRASTRA, 500.0f))
                summoner->AI()->JustSummoned(me);
            DoCast(me, SPELL_FROZEN_ORB_PERIODIC, true);
            Unit* victim = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true, SPELL_SUMMON_FROST_ORB);
            if (!victim)
                victim = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true);
            if (victim)
            {
                DoCast(victim, SPELL_FROST_BEACON, true);
                me->GetMotionMaster()->MoveFollow(victim, 0.0f, 0.0f);
                me->DespawnOrUnsummon(60000);
            }
        }

        void SpellHit(Unit* caster, const SpellInfo * spell) override
        {
            if (!done && spell->Id == SPELL_FLAME_STRIKE_EFF)
            {
                done = true;
                me->RemoveAllAuras();
                DoCast(me, SPELL_FROST_XPLOSION, true);
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MoveIdle();
                me->DespawnOrUnsummon(500);
                caster->ToCreature()->DespawnOrUnsummon(500);
                if (Creature* creature = me->FindNearestCreature(NPC_ARION, 500.0f))
                    creature->AI()->DoAction(ACTION_ORB_DIED);
            }
        }

        void SpellHitTarget(Unit* target, const SpellInfo * spell) override
        {
            if (!done && spell->Id == SPELL_FROZEN_ORB_PERIODIC_EFF)
                if (target->HasAura(SPELL_FROST_BEACON))
                {
                    done = true;
                    DoCast(me, SPELL_FROST_XPLOSION, true);
                    DoCast(me, SPELL_GLACIATE_ORB, true);
                    me->DespawnOrUnsummon(500);
                }
        }

        void UpdateAI(uint32 diff)
        {
            if (speedTimer <= diff)
            {
                DoCast(me, SPELL_SPEED_STACK, true);
                speedTimer = 1000;
            }else speedTimer -= diff;
        }
    private:
        bool done;
        uint32 speedTimer;
    };
public:
    npc_bot_frozen_orb() : CreatureScript("npc_bot_frozen_orb") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_bot_frozen_orbAI(creature);
    }
};

class npc_bot_flame_strike : public CreatureScript
{
    enum
    {
        SPELL_FLAME_STRIKE_VISUAL           = 92211,
        SPELL_FLAME_STRIKE_DAMAGE           = 92215,
    };

    struct npc_bot_flame_strikeAI : public ScriptedAI
    {
        npc_bot_flame_strikeAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            DoCast(me, SPELL_FLAME_STRIKE_VISUAL, true);
        }

        void SpellHit(Unit* /*caster*/, const SpellInfo * spell)
        {
            if (spell->Id == SPELL_FLAME_STRIKE_CAST)
                DoCast(me, SPELL_FLAME_STRIKE_DAMAGE, true);
        }

        void JustDied(Unit* )
        {
        }

        void UpdateAI(uint32 /*diff*/) { }
    };
public:
    npc_bot_flame_strike() : CreatureScript("npc_bot_flame_strike") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_bot_flame_strikeAI(creature);
    }
};

class spell_bot_static_overload : public SpellScriptLoader
{
    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl)

        void HandlePeriodic(AuraEffect const * /*aurEff*/)
        {
            Unit* target = GetTarget();
            Unit* caster = GetCaster();
            if (!target || !caster)
                return;

            if (target->HasAura(SPELL_GRAVITY_CORE))
            {
                caster->RemoveAurasDueToSpell(SPELL_STATIC_OVERLOAD);
                target->RemoveAurasDueToSpell(SPELL_GRAVITY_CORE);
            }
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_impl::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
        }
    };

public:
    spell_bot_static_overload() : SpellScriptLoader("spell_bot_static_overload") { }

    AuraScript * GetAuraScript() const
    {
        return new aura_impl();
    }
};

class spell_bot_ascendant_debuff_2 : public SpellScriptLoader
{
    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl)

        void HandlePeriodic(AuraEffect const * aurEff)
        {
            PreventDefaultAction();
            if (Unit* target = GetTarget())
                target->CastSpell(target, aurEff->spellEffectInfo().TriggerSpell, true);
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_impl::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };

public:
    spell_bot_ascendant_debuff_2() : SpellScriptLoader("spell_bot_ascendant_debuff") { }

    AuraScript * GetAuraScript() const
    {
        return new aura_impl();
    }
};

class npc_terrastra_eruption_trigger : public CreatureScript
{
    struct npc_terrastra_eruption_triggerAI : public ScriptedAI
    {
        npc_terrastra_eruption_triggerAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            spikeTimer = 3000;
        }

        void UpdateAI(uint32 diff)
        {
            if (spikeTimer)
            {
                if (spikeTimer <= diff)
                {
                    me->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, 0.0f);
                    me->SetFloatValue(UNIT_FIELD_COMBATREACH, 0.0f);
                    DoCast(me, SPELL_ERUPTION_DMG, true);
                    spikeTimer = 0;
                    me->DespawnOrUnsummon(1000);
                }else spikeTimer -= diff;
            }
        }
    private:
        uint32 spikeTimer;
    };
public:
    npc_terrastra_eruption_trigger() : CreatureScript("npc_terrastra_eruption_trigger") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_terrastra_eruption_triggerAI(creature);
    }
};

void AddSC_boss_ascendant_council()
{
    new boss_feludius();
    new boss_ignacious();
    new boss_arion();
    new boss_terrastra();
    new boss_elementium_monstrosity();
    new boss_ascendant_council_controller();
    new npc_plume_stalker();
    new spell_council_stacking_damage_dot();
    new spell_council_glaciate();
    new npc_violent_cyclone();
    new spell_harden_skin();
    new spell_lightning_rod();
    new spell_council_thundershock();
    new spell_council_gravity_crush();
    new spell_liquid_ice();
    new spell_council_electric_instability();
    new npc_bot_frozen_orb();
    new npc_bot_flame_strike();
    new spell_bot_static_overload();
    new spell_bot_ascendant_debuff_2();
    new npc_bot_gravity_well();
    new npc_terrastra_eruption_trigger();
}

#include "ScriptPCH.h"
#include "blackwing_descent.h"
#include "SpellAuraEffects.h"
#include "Spell.h"

/*
TODO:
-   missing sniffs -> Aberrations should jump out of small "cells" above the ground (left and right side),
    which are destroyed afterwards. GO entries and position need to be taken from sniffs
*/

enum Spells
{
    SPELL_BERSERK                   = 26662,
    SPELL_ARCANE_STORM              = 77896,
    SPELL_RELEASE_ABERRATIONS       = 77569,
    // Red Vial
    SPELL_CONSUMING_FLAMES          = 77786,
    SPELL_SCORCHING_BLAST           = 77679,
    // Blue Vial
    SPELL_BITING_CHILL              = 77760,
    SPELL_FLASH_FREEZE              = 77699,
    // Green Vial
    SPELL_REMEDY                    = 77912,
    SPELL_DEBILITATING_SLIME_VIS    = 77602,
    SPELL_DEBILITATING_SLIME_DMG    = 77615,
    SPELL_DEBILITATING_SLIME_DMG_2  = 92910,
    SPELL_DEBILITATING_SLIME_KNK    = 77948,
    // 25%
    SPELL_RELEASE_ALL,
    SPELL_MAGMA_JETS                = 78194,
    SPELL_MAGMA_JETS_EFF            = 78095,
    SPELL_MAGMA_JETS_PERIODIC       = 93018,
    SPELL_ABSOLUTE_ZERO             = 78223,
    SPELL_ACID_NOVA                 = 78225,

    SPELL_DRINK_BLUE                = 88700,
    SPELL_DRINK_RED                 = 88699,

    SPELL_THROW_RED                 = 77925,
    SPELL_THROW_BLUE                = 77932,
    SPELL_THROW_GREEN               = 77937,
    SPELL_SHATTER                   = 77715,
    SPELL_FLASH_FREEZE_VIS          = 77712,
};

enum Entities
{
    NPC_ABERRATION                  = 41440,
    NPC_FLASH_FREEZE                = 41576,
    NPC_CAULDRON_STALKER            = 41505,
    NPC_MAGMA_JETS_CONTROLLER       = 50030,
    NPC_PRIME_SUBJECT               = 41841,
    GO_CAULDRON                     = 401904
};

enum Events
{
    EVENT_ARCANE_STORM              = 1,
    EVENT_RELEASE_ABERRATIONS,
    EVENT_CONSUMING_FLAMES,
    EVENT_SCORCHING_BLAST,
    EVENT_BITING_CHILL,
    EVENT_FLASH_FREEZE,
    EVENT_REMEDY,
    EVENT_DEBILITATING_SLIME,
    EVENT_MAGMA_JETS,
    EVENT_ABSOLUTE_ZERO,
    EVENT_ACID_NOVA,
    EVENT_NEXT_VIAL,
    EVENT_RESUME_COMBAT,
    EVENT_CAULDRON_THROW,
    EVENT_CAULDRON_MOVE,
    EVENT_CAULDRON_DRINK
};

enum EventGroups
{
    EVENT_GROUP_RED             = 1,
    EVENT_GROUP_BLUE,
    EVENT_GROUP_GREEN
};

enum Misc
{
    MAX_ABERRATIONS             = 18,
    GOBJ_ANIM_RED               = 0,
    GOBJ_ANIM_BLUE,
    GOBJ_ANIM_GREEN,
    GOBJ_ANIM_BLACK,
    POINT_CAULDRON              = 1
};

enum Phases
{
    PHASE_NORMAL,
    PHASE_RED,
    PHASE_BLUE,
    PHASE_GREEN,
    PHASE_25
};

enum Texts
{
    EMOTE_RED_BOTTLE,
    EMOTE_GREEN_BOTTLE,
    EMOTE_BLUE_BOTTLE,
    SAY_AGGRO,
    SAY_SLAY,
    SAY_RED_PHASE,
    SAY_BLUE_PHASE,
    SAY_GREEN_PHASE,
    SAY_25,
    SAY_DEATH
};

static const Position cauldronPos = {-106.330498f, -470.160492f, 73.454094f, 0.0f};
static const Position spawn1 = {-67.947990f, -497.436676f, 74.215050f, 0.0f};
static const Position spawn2 = {-146.541443f, -461.949677f, 73.268913f, 0.0f};

class boss_maloriak : public CreatureScript
{
    struct boss_maloriakAI : public BossAI
    {
        boss_maloriakAI(Creature* c) : BossAI(c, DATA_MALORIAK) { }

        void Reset()
        {
            bluePhase = urand(0, 1);
            aberrationsCnt = 0;
            phase = PHASE_NORMAL;
            moving = false;
            enrageTimer = 420000;
            me->SetReactState(REACT_AGGRESSIVE);
            _Reset();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (me->HealthBelowPctDamaged(25, damage) && phase != PHASE_25)
            {
                phase = PHASE_25;
                Talk(SAY_25);
                events.Reset();
                events.ScheduleEvent(EVENT_ARCANE_STORM, 5000);
                events.ScheduleEvent(EVENT_ACID_NOVA, 8000);
                events.ScheduleEvent(EVENT_ABSOLUTE_ZERO, 10000);
                events.ScheduleEvent(EVENT_MAGMA_JETS, 15000);
                uint8 toSummon = MAX_ABERRATIONS - aberrationsCnt;
                for (uint8 i = 0; i < toSummon; ++i)
                    me->SummonCreature(NPC_ABERRATION, i%2 ? spawn1 : spawn2);
                me->SummonCreature(NPC_PRIME_SUBJECT, -144.514420f, -438.325470f, 73.322784f);
                me->SummonCreature(NPC_PRIME_SUBJECT, -71.038322f, -432.436676f, 74.161919f);
            }
        }

        void SpellHit(Unit* /*caster*/, const SpellInfo *spell)
        {
            Spell * curSpell = me->GetCurrentSpell(CURRENT_GENERIC_SPELL);
            if (me->HasAura(SPELL_ARCANE_STORM) || (curSpell && curSpell->m_spellInfo->Id == sSpellMgr->GetSpellForDifficultyFromSpellId(SPELL_RELEASE_ABERRATIONS, me)))
            {
                for (uint8 i = 0; i < 3; ++i)
                {
                    if (spell->Effects[i].Effect == SPELL_EFFECT_INTERRUPT_CAST)
                    {
                        me->InterruptSpell(CURRENT_GENERIC_SPELL, false);
                        me->RemoveAurasDueToSpell(SPELL_ARCANE_STORM);
                    }
                }
            }
        }

        void JustDied(Unit *)
        {
            Talk(SAY_DEATH);
            _JustDied();
        }

        void KilledUnit(Unit* victim)
        {
            if (victim->GetTypeId() == TYPEID_PLAYER)
                Talk(SAY_SLAY);
        }

        void JustSummoned(Creature* summon)
        {
            if (summon->GetEntry() == NPC_ABERRATION)
                ++aberrationsCnt;
            else if (summon->GetEntry() == NPC_FLASH_FREEZE)
                summon->CastSpell(summon, SPELL_FLASH_FREEZE_VIS, true);
            else if (summon->GetEntry() == NPC_MAGMA_JETS_CONTROLLER)
            {
                summon->SetOrientation(me->GetAngle(me->GetVictim()));
                summon->SetReactState(REACT_PASSIVE);
                summon->CastSpell(summon, SPELL_MAGMA_JETS_PERIODIC, true);
                summon->DespawnOrUnsummon(5000);
            }
            BossAI::JustSummoned(summon);
        }

        void SummonedCreatureDies(Creature* summon, Unit* )
        {
            if (summon->GetEntry() == NPC_FLASH_FREEZE)
                summon->CastSpell(summon, SPELL_SHATTER, true);
        }

        void EnterCombat(Unit* /*who*/)
        {
            Talk(SAY_AGGRO);
            events.ScheduleEvent(EVENT_ARCANE_STORM, 10000);
            events.ScheduleEvent(EVENT_RELEASE_ABERRATIONS, 15000);
            events.ScheduleEvent(EVENT_NEXT_VIAL, 20000);
            _EnterCombat();
        }

        void MovementInform(uint32 type, uint32 id)
        {
            if (type == POINT_MOTION_TYPE && id == POINT_CAULDRON)
            {
                events.DelayEvents(7500);
                events.ScheduleEvent(EVENT_CAULDRON_DRINK, 3000);
                moving = false;
            }
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim() || moving)
                return;

            if (enrageTimer <= diff)
            {
                DoCast(me, SPELL_BERSERK, true);
                enrageTimer = 420000;
            }else enrageTimer -= diff;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch(eventId)
                {
                case EVENT_ARCANE_STORM:
                    DoCast(me, SPELL_ARCANE_STORM);
                    events.ScheduleEvent(EVENT_ARCANE_STORM, 15000);
                    break;
                case EVENT_RELEASE_ABERRATIONS:
                    if (aberrationsCnt < MAX_ABERRATIONS)
                    {
                        DoCast(me, SPELL_RELEASE_ABERRATIONS);
                        events.ScheduleEvent(EVENT_RELEASE_ABERRATIONS, 15000);
                    }
                    break;
                case EVENT_CONSUMING_FLAMES:
                    DoCast(SELECT_TARGET_RANDOM, SPELL_CONSUMING_FLAMES, true, 0);
                    events.ScheduleEvent(EVENT_CONSUMING_FLAMES, 15000, EVENT_GROUP_RED);
                    break;
                case EVENT_SCORCHING_BLAST:
                    DoCastVictim(SPELL_SCORCHING_BLAST);
                    events.ScheduleEvent(EVENT_SCORCHING_BLAST, 10000, EVENT_GROUP_RED);
                    break;
                case EVENT_BITING_CHILL:
                    DoCast(SELECT_TARGET_RANDOM, SPELL_BITING_CHILL, true, 0);
                    events.ScheduleEvent(EVENT_BITING_CHILL, 15000, EVENT_GROUP_BLUE);
                    break;
                case EVENT_FLASH_FREEZE:
                    DoCast(SELECT_TARGET_RANDOM, SPELL_FLASH_FREEZE, true, 0);
                    events.ScheduleEvent(EVENT_FLASH_FREEZE, 15000, EVENT_GROUP_BLUE);
                    break;
                case EVENT_REMEDY:
                    DoCast(me, SPELL_REMEDY, true);
                    events.ScheduleEvent(EVENT_REMEDY, 15000, EVENT_GROUP_GREEN);
                    break;
                case EVENT_NEXT_VIAL:
                    if (phase == PHASE_GREEN)
                    {
                        phase = PHASE_NORMAL;
                        bluePhase = urand(0,1);
                    }

                    switch(phase)
                    {
                    case PHASE_NORMAL:
                        phase = bluePhase ? PHASE_BLUE : PHASE_RED;
                        break;
                    case PHASE_RED:
                        events.CancelEventGroup(EVENT_GROUP_RED);
                        phase = !bluePhase ? PHASE_BLUE : PHASE_GREEN;
                        break;
                    case PHASE_BLUE:
                        events.CancelEventGroup(EVENT_GROUP_BLUE);
                        phase = bluePhase ? PHASE_RED : PHASE_GREEN;
                        break;
                    case PHASE_GREEN:
                        events.CancelEventGroup(EVENT_GROUP_GREEN);
                        bluePhase = urand(0,1);
                        phase = bluePhase ? PHASE_BLUE : PHASE_RED;
                        break;
                    }

                    me->SetReactState(REACT_PASSIVE);
                    me->SetTarget(ObjectGuid::Empty);
                    me->StopMoving();
                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MoveIdle();
                    events.DelayEvents(6000);

                    if (Creature* stalker = me->FindNearestCreature(NPC_CAULDRON_STALKER, 100.0f))
                        me->SetFacingToObject(stalker);

                    events.ScheduleEvent(EVENT_CAULDRON_THROW, 1000);
                    events.ScheduleEvent(EVENT_CAULDRON_MOVE, 3000);
                    break;
                case EVENT_CAULDRON_THROW:
                    if (phase == PHASE_BLUE)
                        DoCast(me, SPELL_THROW_BLUE, false);
                    else if (phase == PHASE_RED)
                        DoCast(me, SPELL_THROW_RED, false);
                    break;
                case EVENT_RESUME_COMBAT:
                    me->SetReactState(REACT_AGGRESSIVE);
                    if (GameObject * go = me->FindNearestGameObject(GO_CAULDRON, 20.0f))
                    {
                        switch(phase)
                        {
                        case PHASE_BLUE: go->SendCustomAnim(GOBJ_ANIM_BLUE); break;
                        case PHASE_RED: go->SendCustomAnim(GOBJ_ANIM_RED); break;
                        case PHASE_GREEN: go->SendCustomAnim(GOBJ_ANIM_GREEN); break;
                        }
                    }
                    events.ScheduleEvent(EVENT_NEXT_VIAL, 50000);
                    if (Unit* victim = me->GetVictim())
                    {
                        me->SetTarget(victim->GetGUID());
                        DoStartMovement(victim);
                    }
                    break;
                case EVENT_MAGMA_JETS:
                    DoCastVictim(SPELL_MAGMA_JETS);
                    events.ScheduleEvent(EVENT_MAGMA_JETS, urand(10000, 15000));
                    break;
                case EVENT_ABSOLUTE_ZERO:
                    DoCast(SELECT_TARGET_RANDOM, SPELL_ABSOLUTE_ZERO, true, 0);
                    events.ScheduleEvent(EVENT_ABSOLUTE_ZERO, urand(7000, 10000));
                    break;
                case EVENT_ACID_NOVA:
                    DoCast(me, SPELL_ACID_NOVA);
                    events.ScheduleEvent(EVENT_ACID_NOVA, 20000);
                    break;
                case EVENT_CAULDRON_DRINK:
                    switch(phase)
                    {
                    case PHASE_BLUE:
                        DoCast(me, SPELL_DRINK_BLUE);
                        break;
                    case PHASE_RED:
                        DoCast(me, SPELL_DRINK_RED);
                        break;
                    case PHASE_GREEN:
                        DoCast(me, SPELL_THROW_GREEN);
                        if (Creature* stalker = me->FindNearestCreature(NPC_CAULDRON_STALKER, 30.0f))
                        {
                            stalker->CastSpell(stalker, SPELL_DEBILITATING_SLIME_VIS, false);
                            stalker->CastSpell(stalker, SPELL_DEBILITATING_SLIME_DMG, true);
                            stalker->CastSpell(stalker, SPELL_DEBILITATING_SLIME_DMG_2, true);
                            stalker->CastSpell(stalker, SPELL_DEBILITATING_SLIME_KNK, true);
                            me->KnockbackFrom(stalker->GetPositionX(), stalker->GetPositionY(), 20.0f, 20.0f);
                            moving = false;
                            events.DelayEvents(6000);
                            events.ScheduleEvent(EVENT_RESUME_COMBAT, 4000);
                            return;
                        }
                    }
                    moving = false;
                    events.DelayEvents(6000);
                    events.ScheduleEvent(EVENT_RESUME_COMBAT, 3000);
                    break;
                case EVENT_CAULDRON_MOVE:
                    moving = true;
                    // schedule events
                    switch(phase)
                    {
                    case PHASE_RED:
                        Talk(EMOTE_RED_BOTTLE);
                        Talk(SAY_RED_PHASE);
                        events.ScheduleEvent(EVENT_CONSUMING_FLAMES, 10000, EVENT_GROUP_RED);
                        events.ScheduleEvent(EVENT_SCORCHING_BLAST, 20000, EVENT_GROUP_RED);
                        break;
                    case PHASE_BLUE:
                        Talk(EMOTE_BLUE_BOTTLE);
                        Talk(SAY_BLUE_PHASE);
                        events.ScheduleEvent(EVENT_BITING_CHILL, 20000, EVENT_GROUP_BLUE);
                        events.ScheduleEvent(EVENT_FLASH_FREEZE, 15000, EVENT_GROUP_BLUE);
                        break;
                    case PHASE_GREEN:
                        Talk(EMOTE_GREEN_BOTTLE);
                        Talk(SAY_GREEN_PHASE);
                        events.ScheduleEvent(EVENT_REMEDY, 20000, EVENT_GROUP_GREEN);
                        events.ScheduleEvent(EVENT_DEBILITATING_SLIME, 10000, EVENT_GROUP_GREEN);
                        break;
                    }
                    me->GetMotionMaster()->MovePoint(POINT_CAULDRON, cauldronPos);
                    break;
                default:
                    break;
                }
            }

            DoMeleeAttackIfReady();
        }
    private:
        uint32 aberrationsCnt;
        uint32 enrageTimer;
        uint8 phase;
        bool bluePhase;
        bool moving;
    };

public:
    boss_maloriak() : CreatureScript("boss_maloriak") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new boss_maloriakAI(creature);
    }
};

class spell_remedy : public SpellScriptLoader
{

    class spell_remedy_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_remedy_AuraScript)
        void HandleEffectPeriodicUpdate(AuraEffect* aurEff)
        {
            uint32 baseAmt = aurEff->GetBaseAmount();
            aurEff->SetAmount(aurEff->GetAmount() + baseAmt);
        }

        void Register()
        {
            OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(spell_remedy_AuraScript::HandleEffectPeriodicUpdate, EFFECT_0, SPELL_AURA_PERIODIC_HEAL);
        }
    };

public:
    spell_remedy() : SpellScriptLoader("spell_remedy") { }

    AuraScript* GetAuraScript() const
    {
        return new spell_remedy_AuraScript();
    }
};

class spell_magma_jets_periodic : public SpellScriptLoader
{
    enum
    {
        NPC_MAGMA_JET       = 41901
    };

    class spell_magma_jets_periodic_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_magma_jets_periodic_AuraScript)

        void HandleEffectPeriodic(AuraEffect const* aurEff)
        {
            float dist = aurEff->GetTickNumber() * 5.0f;
            Position pos;

            if (Unit* caster = GetCaster())
            {
                caster->GetNearPosition(pos, dist, caster->GetOrientation());
                if (Creature* summon = caster->SummonCreature(NPC_MAGMA_JET, pos, TEMPSUMMON_TIMED_DESPAWN, 20000))
                    summon->CastSpell(summon, SPELL_MAGMA_JETS_EFF, true);
            }
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(spell_magma_jets_periodic_AuraScript::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };

public:
    spell_magma_jets_periodic() : SpellScriptLoader("spell_magma_jets_periodic") { }

    AuraScript* GetAuraScript() const
    {
        return new spell_magma_jets_periodic_AuraScript();
    }
};

class npc_absolute_zero : public CreatureScript
{
    enum
    {
        SPELL_ABSOLUTE_ZERO_CAST            = 78201,
        SPELL_ABSOLUTE_ZERO_PERIODIC        = 78206,
        SPELL_ABSOLUTE_ZERO_DMG             = 78208,
        POINT_NEW_TARGET                    = 1
    };

    struct npc_absolute_zeroAI : public ScriptedAI
    {
        npc_absolute_zeroAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetDisplayId(11686);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            me->SetSpeed(MOVE_RUN, 1.0f);
            me->SetSpeed(MOVE_WALK, 1.0f);
        }

        void Reset()
        {
            targetTimer = 5000;
            newTarget = false;
        }

        void MovementInform(uint32 type, uint32 id)
        {
            if (type == POINT_MOTION_TYPE && id == POINT_NEW_TARGET)
                newTarget = true;
        }

        void IsSummonedBy(Unit* /*summoner*/)
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetInCombatWithZone();
            DoCast(me, SPELL_ABSOLUTE_ZERO_CAST);
            newTarget = true;
        }

        void SpellHitTarget(Unit* /*victim*/, const SpellInfo * spell)
        {
            if (spell->Id == SPELL_ABSOLUTE_ZERO_PERIODIC)
            {
                me->RemoveAllAuras();
                DoCast(me, SPELL_ABSOLUTE_ZERO_DMG);
                me->DespawnOrUnsummon(2000);
            }
        }

        void UpdateAI(uint32 diff)
        {
            if (!newTarget)
                return;

            if (targetTimer <= diff)
            {
                Unit* victim = SelectTarget(SELECT_TARGET_RANDOM, 0, -10.0f, true);
                if (!victim)
                    victim = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true);
                if (victim)
                {
                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MovePoint(POINT_NEW_TARGET, *victim);
                }
                targetTimer = 1000;
                newTarget = false;
            }else targetTimer -= diff;
        }
    private:
        bool newTarget;
        uint32 targetTimer;
    };
public:
    npc_absolute_zero() : CreatureScript("npc_absolute_zero") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_absolute_zeroAI(creature);
    }
};

class npc_prime_subject : public CreatureScript
{
    enum
    {
        SPELL_FIXATE                = 78618,
        SPELL_REND                  = 78034
    };

    struct npc_prime_subjectAI : public ScriptedAI
    {
        npc_prime_subjectAI(Creature* creature) : ScriptedAI(creature)  { }

        void Reset()
        {
            tauntTimer = 12000;
            rendTimer = urand(7000, 10000);
        }

        void SpellHit(Unit* , const SpellInfo * spell)
        {
            if (spell->Id == SPELL_FIXATE)
            {
                me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
                me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
            }
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            if (tauntTimer <= diff)
            {
                if (!me->HasAura(SPELL_FIXATE))
                {
                    me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, false);
                    me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, false);
                    me->GetVictim()->CastSpell(me, SPELL_FIXATE, true);
                }
                tauntTimer = 5000;
            }else tauntTimer -= diff;

            if (rendTimer <= diff)
            {
                DoCastVictim(SPELL_REND);
                rendTimer = urand(6000, 7000);
            }else rendTimer -= diff;

            DoMeleeAttackIfReady();
        }
    private:
        uint32 tauntTimer;
        uint32 rendTimer;
    };
public:
    npc_prime_subject() : CreatureScript("npc_prime_subject") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_prime_subjectAI(creature);
    }
};

void AddSC_boss_maloriak()
{
    new boss_maloriak();
    new spell_remedy();
    new spell_magma_jets_periodic();
    new npc_absolute_zero();
    new npc_prime_subject();
}

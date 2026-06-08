//#include "ScriptPCH.h"
#include "blackwing_descent.h"
#include "Map.h"
#include "Vehicle.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellScript.h"

enum Spells
{
    SPELL_LAVA_SPEW                 = 77839,
    SPELL_MAGMA_SPIT                = 78068,
    SPELL_PILLAR_OF_FLAME           = 78006,
    SPELL_PILLAR_OF_FLAME_SUMMON    = 77998,
    SPELL_BERSERK                   = 26662,
    SPELL_MANGLE                    = 89773,
    SPELL_MANGLE_PERIODIC           = 78412,
    SPELL_IMPALE_SELF               = 77907,
    SPELL_MASSIVE_CRASH             = 88253,
    SPELL_QUEST_INVIS_5             = 95478,
    SPELL_POINT_OF_VULNERABILITY    = 79010,
    SPELL_POINT_OF_VULNERABILITY2   = 79011,
    SPELL_LOCATION_MARKER           = 88458,
    SPELL_CHAIN_R                   = 77929,
    SPELL_CHAIN_L                   = 77940,
    SPELL_BLAZING_INFERNO           = 92153,
    SPELL_SHADOWFLAME_BARRAGE       = 78621,
};

enum Events
{
    EVENT_LAVA_SPEW                 = 1,
    EVENT_MAGMA_SPIT,
    EVENT_PILLAR_OF_FLAME,
    EVENT_MANGLE,
    EVENT_IGNITION,
    EVENT_MASSIVE_CRASH,
    EVENT_MASSIVE_CRASH_END,
    EVENT_IMPALE_END,
    EVENT_EJECT,
    EVENT_BLAZING_INFERNO,
    EVENT_SHADOWFLAME_BARRAGE,
    EVENT_DISABLE_PINCERS
};

enum Phases
{
    PHASE_NORMAL                    = 1,
    PHASE_HEAD,
};

enum Quotes
{
    EMOTE_CRASH,
    EMOTE_IMPALE,
    EMOTE_PILLAR
};

enum Misc
{
    DATA_CHAINS                     = 1,
    DATA_BELOW_30                   = 2,
    NPC_HEROIC_NEFARIAN             = 49427
};

static const Position polygonPts[2][4] =
{
    {
        {-352.638092f, -26.385580f, 212.051483f, 0.0f}, // pt1
        {-352.118378f, -93.673981f, 214.040604f, 0.0f}, // pt2
        {-307.451660f, -37.038906f, 211.607224f, 0.0f}, // start
        {-356.105591f, -58.072796f, 216.568405f, 0.0f}, // center
    },
    {
        {-291.826904f, -50.995594f, 212.465195f, 0.0f}, // pt1
        {-352.118378f, -93.673981f, 214.040604f, 0.0f}, // pt2
        {-307.451660f, -37.038906f, 211.607224f, 0.0f}, // start
        {-295.610260f, -92.390831f, 213.878601f, 0.0f}, // center
    }
};

static const Position ejectPos = {-308.678864f, -49.815826f, 212.160492f, 0.0f};
static const Position nefarianPos = {-419.323914f, 13.946201f, 231.422546f, 0.0f};
static const Position movePos = {-286.590424f, 0.089617f, 245.260162f, 4.6f};

class boss_magmaw : public CreatureScript
{
    struct boss_magmawAI : public BossAI
    {
        boss_magmawAI(Creature* c) : BossAI(c, DATA_MAGMAW)
        {
            me->AddUnitMovementFlag(MOVEMENTFLAG_DISABLE_GRAVITY);
        }

        void Reset()
        {
            below30 = false;
            enrageTimer = 600000;
            me->SetReactState(REACT_AGGRESSIVE);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            instance->SetData(CRITERIA_PARASITE_EVENING, CRITERIA_RESET);
            SetPincers(false);
            veh = me->GetVehicleKit();
            if(Unit* head = veh->GetPassenger(4))
            {
                head->ToCreature()->AI()->EnterEvadeMode();
                me->CastSpell(head, SPELL_POINT_OF_VULNERABILITY, true);
            }
            if(IsHeroic())
                if(Creature* nefarian = me->GetCreature(*me, nefarianGUID))
                    nefarian->DespawnOrUnsummon();
            _Reset();
        }

        void PassengerBoarded(Unit* /*who*/, int8 /*seatId*/, bool /*apply*/)
        {
            /* FIXME - MERGE
            if(seatId == 2 && apply)
                who->ClearUnitState(UNIT_STATE_ONVEHICLE);
            */
        }

        void JustDied(Unit* /*killer*/)
        {
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            me->SetFlag(UNIT_DYNAMIC_FLAGS, UNIT_DYNFLAG_LOOTABLE);
            _JustDied();
        }

        void SetIdle()
        {
            me->SetReactState(REACT_PASSIVE);
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveIdle();
            me->SetTarget(ObjectGuid::Empty);
        }

        void DoAction(int32 action)
        {
            if(action == DATA_CHAINS)
            {
                SetIdle();
                SetPincers(false);
                Talk(EMOTE_IMPALE);
                events.SetPhase(PHASE_HEAD);
                me->SetFacingTo(me->GetHomePosition().GetOrientation());
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

                if(Unit* passenger = veh->GetPassenger(2)) // Eject the tank
                {
                    passenger->ExitVehicle(&ejectPos);
                    passenger->RemoveAurasDueToSpell(SPELL_MANGLE);
                    passenger->RemoveAurasDueToSpell(SPELL_MANGLE_PERIODIC);
                }
                if(Unit* head = veh->GetPassenger(4)) // Make the head Visible
                {
                    head->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                    head->RemoveAurasDueToSpell(SPELL_QUEST_INVIS_5);
                    if(!head->IsInCombat())
                        if(Unit* victim = me->GetVictim())
                            head->SetInCombatWith(victim);
                    me->CastSpell(head, SPELL_POINT_OF_VULNERABILITY, true);
                    head->SetHealth(me->GetHealth());
                }
                if(Unit* stalker = me->FindNearestCreature(NPC_SPIKE_STALKER, 100.0f)) // Cast Arrow Visual
                    me->CastSpell(stalker, SPELL_LOCATION_MARKER, true);

                DoCast(me, SPELL_IMPALE_SELF, false);
                events.CancelEvent(EVENT_EJECT);
                events.DelayEvents(36000);
                events.ScheduleEvent(EVENT_IMPALE_END, 36000);
            }
        }

        void JustSummoned(Creature* summon)
        {
            switch(summon->GetEntry())
            {
            case NPC_HEROIC_NEFARIAN:
                nefarianGUID = summon->GetGUID();
                return;
            case NPC_MAGMAWS_HEAD2:
                me->CastSpell(summon, SPELL_POINT_OF_VULNERABILITY, true);
                summon->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, 50.0f);
                summon->SetFloatValue(UNIT_FIELD_COMBATREACH, 50.0f);
                break;
            case NPC_MAGMAWS_HEAD:
                summon->SetReactState(REACT_PASSIVE);
            case NPC_MAGMAWS_PINCER:
            case NPC_MAGMAWS_PINCER2:
                break;
            default:
                BossAI::JustSummoned(summon);
                break;
            }
        }

        void EnterCombat(Unit* who)
        {
            events.SetPhase(PHASE_NORMAL);
            events.ScheduleEvent(EVENT_LAVA_SPEW, urand(5000, 8000));
            events.ScheduleEvent(EVENT_MAGMA_SPIT, urand(8000, 10000));
            events.ScheduleEvent(EVENT_PILLAR_OF_FLAME, urand(12000, 15000));
            events.ScheduleEvent(EVENT_MANGLE, urand(25000, 30000));

            if(IsHeroic())
            {
                if(Creature* nefarian = me->SummonCreature(NPC_HEROIC_NEFARIAN, nefarianPos))
                {
                    nefarian->SetCanFly(true);
                    nefarian->SetReactState(REACT_PASSIVE);
                    nefarian->SetHomePosition(movePos);
                    nefarian->AI()->EnterEvadeMode();
                }
                events.ScheduleEvent(EVENT_BLAZING_INFERNO, 15000);
            }

            BossAI::EnterCombat(who);
        }

        void MoveInLineOfSight(Unit* /*who*/) { }

        void AttackStart(Unit* target)
        {
            if (me->Attack(target, true))
                DoStartNoMovement(target);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if(!below30 && me->HealthBelowPctDamaged(30, damage))
            {
                below30 = true;
                events.CancelEvent(EVENT_BLAZING_INFERNO);
                events.ScheduleEvent(EVENT_SHADOWFLAME_BARRAGE, 2000);
            }
        }

        void SetPincers(bool on)
        {
            if(Vehicle * veh = me->GetVehicleKit())
            {
                for(int8 i=0; i<=1; ++i)
                {
                    Unit* pincer = veh->GetPassenger(i);
                    if(pincer && on)
                    {
                        pincer->SetDisplayId(34532);
                        pincer->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, 50.0f);
                        pincer->SetFloatValue(UNIT_FIELD_COMBATREACH, 50.0f);
                        pincer->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                    }
                    else if(pincer)
                    {
                        if(Unit* passenger = pincer->GetVehicleKit()->GetPassenger(0))
                            passenger->ExitVehicle(&ejectPos);
                        pincer->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                    }
                }
            }
        }

        void UpdateAI(uint32 diff)
        {
            if(!UpdateVictim())
                return;

            events.Update(diff);

            if(enrageTimer <= diff)
            {
                DoCast(me, SPELL_BERSERK, false);
                enrageTimer = 600000;
            }else enrageTimer -= diff;

            if(uint32 eventId = events.ExecuteEvent())
            {
                switch(eventId)
                {
                    case EVENT_LAVA_SPEW:
                        DoCast(me, SPELL_LAVA_SPEW);
                        events.ScheduleEvent(EVENT_LAVA_SPEW, urand(15000, 20000), 0, PHASE_NORMAL);
                        break;
                    case EVENT_MAGMA_SPIT:
                        if(Unit* victim = me->GetVictim())
                        {
                            float dist = me->GetDistance(victim);
                            if(dist >= 60.0f)
                                EnterEvadeMode();
                            else if(!me->IsWithinMeleeRange(victim))
                                DoCast(victim, SPELL_MAGMA_SPIT, true);
                        }
                        events.ScheduleEvent(EVENT_MAGMA_SPIT, 1600, 0, PHASE_NORMAL);
                        break;
                    case EVENT_PILLAR_OF_FLAME:
                        {
                            Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, -15.0f, true);
                            if(!target)
                                target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true);
                            if(target)
                                me->SummonCreature(NPC_PILLAR_OF_FLAME, target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(), 0.0f, TEMPSUMMON_TIMED_DESPAWN, 20000);
                            Talk(EMOTE_PILLAR);
                            DoCast(me, SPELL_PILLAR_OF_FLAME);
                            events.ScheduleEvent(EVENT_PILLAR_OF_FLAME, 30000, 0, PHASE_NORMAL);
                        }
                        break;
                    case EVENT_MANGLE:
                        DoCastVictim(SPELL_MANGLE, true);
                        SetIdle();

                        events.ScheduleEvent(EVENT_MANGLE, 95000);
                        events.ScheduleEvent(EVENT_IGNITION, 2000);
                        events.SetPhase(PHASE_HEAD);
                        break;
                    case EVENT_IGNITION:
                        {
                            bool pos = urand(0, 1);
                            me->SetFacingTo(pos ? 4.9f : 3.07f);

                            std::list<Position> summonPos;
                            for(int i=0; i<=1; ++i)
                            {
                                me->GetMap()->GetRandomPointsInTriangle(summonPos, 50, polygonPts[pos][2], polygonPts[pos][3], polygonPts[pos][i]);
                                if(!summonPos.empty())
                                    for(std::list<Position>::const_iterator itr = summonPos.begin(); itr != summonPos.end(); ++itr)
                                        me->SummonCreature(NPC_IGNITION, (*itr), TEMPSUMMON_TIMED_DESPAWN, 5000);
                                summonPos.clear();
                            }
                            events.DelayEvents(10000);
                            events.ScheduleEvent(EVENT_MASSIVE_CRASH, 3000);
                            events.ScheduleEvent(EVENT_EJECT, 40000);
                        }
                        break;
                    case EVENT_MASSIVE_CRASH:
                        Talk(EMOTE_CRASH);
                        DoCast(me, SPELL_MASSIVE_CRASH, false);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                        SetPincers(true);
                        events.ScheduleEvent(EVENT_MASSIVE_CRASH_END, 10000);
                        break;
                    case EVENT_IMPALE_END:
                        if(Unit* head = veh->GetPassenger(4)) // make the head unattackable
                        {
                            head->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                            head->CastSpell(head, SPELL_QUEST_INVIS_5, true);
                        }
                        me->RemoveAurasDueToSpell(SPELL_CHAIN_R);
                        me->RemoveAurasDueToSpell(SPELL_CHAIN_L);
                        events.RescheduleEvent(EVENT_MAGMA_SPIT, 5000);
                        events.RescheduleEvent(EVENT_LAVA_SPEW, 8000);
                        events.RescheduleEvent(EVENT_PILLAR_OF_FLAME, urand(8000, 12000));
                        events.RescheduleEvent(EVENT_MANGLE, urand(25000, 30000));
                    case EVENT_MASSIVE_CRASH_END:
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                        me->SetReactState(REACT_AGGRESSIVE);
                        events.SetPhase(PHASE_NORMAL);
                        if(Unit* victim = me->GetVictim()) // resume combat
                        {
                            DoStartNoMovement(victim);
                            me->SetTarget(victim->GetGUID());
                        }

                        events.RescheduleEvent(EVENT_MAGMA_SPIT, 15000);
                        events.RescheduleEvent(EVENT_LAVA_SPEW, 18000);
                        events.RescheduleEvent(EVENT_PILLAR_OF_FLAME, urand(18000, 22000));
                        events.RescheduleEvent(EVENT_MANGLE, urand(35000, 40000));
                        events.ScheduleEvent(EVENT_DISABLE_PINCERS, 2000);
                        break;
                    case EVENT_DISABLE_PINCERS:
                        if(Vehicle * veh = me->GetVehicleKit())
                            for(int8 i=0; i<=1; ++i)
                                if(Unit* pincer = veh->GetPassenger(i))
                                    pincer->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                        break;
                    case EVENT_EJECT:
                        // Tank in seat 3 will be dead by then
                        SetPincers(false);
                        break;
                    case EVENT_BLAZING_INFERNO:
                        if(Creature* nefarian = me->GetCreature(*me, nefarianGUID))
                            if(Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, -5.0f, true))
                                nefarian->CastSpell(target, SPELL_BLAZING_INFERNO, true);
                        events.ScheduleEvent(EVENT_BLAZING_INFERNO, urand(20000, 25000));
                        break;
                    case EVENT_SHADOWFLAME_BARRAGE:
                        if(Creature* nefarian = me->GetCreature(*me, nefarianGUID))
                        {
                            if(nefarian->HasUnitState(UNIT_STATE_CASTING))
                                events.ScheduleEvent(EVENT_SHADOWFLAME_BARRAGE, 200);
                            else
                            {
                                nefarian->CastSpell(nefarian, SPELL_SHADOWFLAME_BARRAGE, false);
                                events.ScheduleEvent(EVENT_SHADOWFLAME_BARRAGE, 2100);
                            }
                        }
                        break;
                    default:
                        break;
                }
            }
            DoMeleeAttackIfReady();
        }
        private:
            bool below30;
            ObjectGuid nefarianGUID;
            Vehicle * veh;
            uint32 enrageTimer;
    };
public:
    boss_magmaw() : CreatureScript("boss_magmaw") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new boss_magmawAI(creature);
    }
};

class npc_spike_stalker : public CreatureScript
{
    enum
    {
        SPELL_LAUNCH_HOOK_R         = 77917,
        SPELL_LAUNCH_HOOK_L         = 77941,
    };

    struct npc_spike_stalkerAI : public ScriptedAI
    {
        npc_spike_stalkerAI(Creature* creature) : ScriptedAI(creature) { }

        void SpellHit(Unit* /*caster*/, const SpellInfo * spell)
        {
            if((spell->Id == SPELL_LAUNCH_HOOK_R && me->HasAura(SPELL_LAUNCH_HOOK_L)) ||
                (spell->Id == SPELL_LAUNCH_HOOK_L && me->HasAura(SPELL_LAUNCH_HOOK_R)))
            {
                if(Creature* magmaw = me->FindNearestCreature(NPC_MAGMAW, 100.0f))
                {
                    magmaw->AI()->DoAction(DATA_CHAINS);
                    DoCast(me, SPELL_CHAIN_R, true);
                    DoCast(me, SPELL_CHAIN_L, true);
                }
            }
        }

        void UpdateAI(uint32 /*diff*/)
        {
        }
    };

public:
    npc_spike_stalker() : CreatureScript("npc_spike_stalker") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_spike_stalkerAI(creature);
    }
};

class npc_pillar_of_flame : public CreatureScript
{
    enum
    {
        SPELL_PILLAR_OF_FLAME_PRE       = 78017,
        SPELL_PILLAR_OF_FLAME_PERIODIC  = 77970,
        NPC_LAVA_PARASITE               = 41806,
    };

    struct npc_pillar_of_flameAI : public ScriptedAI
    {
        npc_pillar_of_flameAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            DoCast(me, SPELL_PILLAR_OF_FLAME_PRE, false);
            done = false;
            actionTimer = 3000;
        }

        void UpdateAI(uint32 diff)
        {
            if(!done)
            {
                if(actionTimer <= diff)
                {
                    done = true;
                    DoCast(me, SPELL_PILLAR_OF_FLAME_PERIODIC, false);
                }else actionTimer -= diff;
            }
        }

    private:
        bool done;
        uint32 actionTimer;
    };

public:
    npc_pillar_of_flame() : CreatureScript("npc_pillar_of_flame") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_pillar_of_flameAI(creature);
    }
};

class npc_lava_parasite : public CreatureScript
{
    enum
    {
        SPELL_PARASITIC_INFECTION       = 78097,
        SPELL_ENTER_VEHICLE             = 78020,
        SPELL_PARASITIC_INFECTION_DOT   = 78941,
        SPELL_PROC_AURA                 = 78019,
    };

    struct npc_lava_parasiteAI : public ScriptedAI
    {
        npc_lava_parasiteAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
            init = false;
            attackTimer = 2000;

        }

        void Reset()
        {
            checkTimer = 3000;
        }

        void IsSummonedBy(Unit* /*summoner*/)
        {
            //DoZoneInCombat();
            if(Creature* magmaw = me->FindNearestCreature(NPC_MAGMAW, 200.0f))
                magmaw->AI()->JustSummoned(me);
        }

        void SpellHitTarget(Unit* target, const SpellInfo * spell)
        {
            if(spell->Id == SPELL_ENTER_VEHICLE)
            {
                if (target->HasAura(SPELL_PARASITIC_INFECTION_DOT))
                    return;

                me->SetReactState(REACT_PASSIVE);
                AttackStop();
                attackTimer = 8000;
                init = false;

                if(Unit* victim = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true, -SPELL_PARASITIC_INFECTION))
                {
                    me->getThreatManager().modifyThreatPercent(target, -100);
                    me->AddThreat(victim, 5000.0f);
                    AttackStart(victim);
                }
            }
        }

        void UpdateAI(uint32 diff)
        {
            if (!init)
            {
                if (attackTimer <= diff)
                {
                    init = true;
                    me->SetReactState(REACT_AGGRESSIVE);
                    DoZoneInCombat();

                    if (!me->HasAura(SPELL_PROC_AURA))
                        DoCast(me, SPELL_PROC_AURA, true);

                }else attackTimer -= diff;
            }

            if (!UpdateVictim() || me->GetVehicle())
                return;


            DoMeleeAttackIfReady();
        }
    private:
        uint32 checkTimer;
        bool init;
        uint32 attackTimer;
    };

public:
    npc_lava_parasite() : CreatureScript("npc_lava_parasite") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_lava_parasiteAI(creature);
    }
};

class npc_drakonid_drudge : public CreatureScript
{
    enum
    {
        EMOTE_CHANNEL               = 468,
        SPELL_CHAIN_VISUAL          = 79025,
        SPELL_WHIRLWIND             = 79973,
        SPELL_THUNDERCLAP           = 79604,
        SPELL_DRAKONID_RUSH         = 79630,
        SPELL_VENGEFUL_RAGE         = 80035,
    };

    struct npc_drakonid_drudgeAI : public ScriptedAI
    {
        npc_drakonid_drudgeAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            DoCast(me, SPELL_CHAIN_VISUAL, false);
            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_CHANNEL);
            chargeTimer = 20000;
            thunderclapTimer = 10000;
            whirlwindTimer = 30000;
            whirlwind = false;
        }

        void JustDied(Unit* /*killer*/)
        {
            if(Unit* drudge = me->FindNearestCreature(me->GetEntry(), 100.0f))
                me->CastSpell(drudge, SPELL_VENGEFUL_RAGE, true);
            if(InstanceScript * instance = me->GetInstanceScript())
                instance->SetData(DATA_DRAKONID, 0);
        }

        void EnterCombat(Unit* who)
        {
            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
            if(Unit* magmaw = me->FindNearestCreature(NPC_MAGMAW, 100.0f))
                magmaw->RemoveAurasDueToSpell(SPELL_CHAIN_VISUAL);
            DoStartMovement(who);
        }

        void UpdateAI(uint32 diff)
        {
            if(!UpdateVictim())
                return;

            if(chargeTimer <= diff)
            {
                if(Unit* target = SelectTarget(SELECT_TARGET_FARTHEST, 0, 80.0f, true))
                {
                    me->getThreatManager().resetAllAggro();
                    me->TauntApply(target);
                    me->AddThreat(target, 20000.0f);
                    DoCast(target, SPELL_DRAKONID_RUSH, true);
                    whirlwindTimer = 6000;
                    whirlwind = true;
                }
                chargeTimer = 20000;
            }else chargeTimer -= diff;

            if(whirlwind)
            {
                if(whirlwindTimer <= diff)
                {
                    DoCast(me, SPELL_WHIRLWIND);
                    whirlwind = false;
                }else whirlwindTimer -= diff;
            }

            if(thunderclapTimer <= diff)
            {
                DoCast(me, SPELL_THUNDERCLAP);
                thunderclapTimer = urand(10000, 12000);
            }else thunderclapTimer -= diff;

            DoMeleeAttackIfReady();
        }
    private:
        uint32 chargeTimer;
        uint32 thunderclapTimer;
        bool whirlwind;
        uint32 whirlwindTimer;
    };

public:
    npc_drakonid_drudge() : CreatureScript("npc_drakonid_drudge") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_drakonid_drudgeAI(creature);
    }
};

class npc_magmaws_pincer : public CreatureScript
{
    struct npc_magmaws_pincerAI : public ScriptedAI
    {
        npc_magmaws_pincerAI(Creature* creature) : ScriptedAI(creature) { }

        void OnCharmed(bool )
        {
            me->SetDisplayId(11686);
            me->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, 0.5f);
            me->SetFloatValue(UNIT_FIELD_COMBATREACH, 0.5f);
        }

        //void PassengerBoarded(Unit* who, int8 seatId, bool apply)
        //{
        //    me->SetDisplayId(11686);
        //    me->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, 0.5f);
        //    me->SetFloatValue(UNIT_FIELD_COMBATREACH, 0.5f);
        //}
    };


public:
    npc_magmaws_pincer() : CreatureScript("npc_magmaws_pincer") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_magmaws_pincerAI(creature);
    }
};

class npc_blazing_bone_construct : public CreatureScript
{
    enum
    {
        SPELL_FIERY_SLASH           = 92144,
        SPELL_ARMAGEDDON            = 92177,
        SPELL_IGNITION_AURA         = 92131,
    };

    struct npc_blazing_bone_constructAI : public ScriptedAI
    {
        npc_blazing_bone_constructAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            armageddon = false;
            slashTimer = 5000;
        }

        void IsSummonedBy(Unit* /*summoner*/)
        {
            if(Creature* magmaw = me->FindNearestCreature(NPC_MAGMAW, 200.0f))
                magmaw->AI()->JustSummoned(me);
            Position pos;
            for(int i=0; i<=7; ++i)
            {
                me->GetRandomNearPosition(pos, 5.0f);
                me->SummonCreature(NPC_IGNITION, pos, TEMPSUMMON_TIMED_DESPAWN, 45000);
            }
        }

        void JustSummoned(Creature* summon)
        {
            if(summon->GetEntry() == NPC_IGNITION)
            {
                summon->RemoveAllAuras();
                summon->CastSpell(summon, SPELL_IGNITION_AURA, true);
                summon->GetMotionMaster()->MoveRandom(20.0f);
            }

            if(Creature* magmaw = me->FindNearestCreature(NPC_MAGMAW, 200.0f))
                magmaw->AI()->JustSummoned(summon);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if(!armageddon && me->HealthBelowPctDamaged(20, damage))
            {
                armageddon = true;
                DoCast(me, SPELL_ARMAGEDDON, false);
            }
        }

        void UpdateAI(uint32 diff)
        {
            if(!UpdateVictim() || me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if(slashTimer <= diff)
            {
                DoCast(me, SPELL_FIERY_SLASH, true);
                slashTimer = urand(8000, 10000);
            }else slashTimer -= diff;

            DoMeleeAttackIfReady();
        }
    private:
        uint32 slashTimer;
        bool armageddon;
    };

public:
    npc_blazing_bone_construct() : CreatureScript("npc_blazing_bone_construct") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_blazing_bone_constructAI(creature);
    }
};

// 78019
class spell_lava_parasite_aur : public SpellScriptLoader
{
    enum
    {
        SPELL_PARASITIC_INFECTION       = 78097,
        SPELL_ENTER_VEHICLE             = 78020,
        SPELL_PROC_AURA                 = 78019,
        SPELL_PARASITIC_INFECTION_DOT   = 78941
    };

    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl);

        void OnProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
        {
            Unit* caster = eventInfo.GetActor();
            Unit* target = eventInfo.GetActionTarget();

            if (!caster || caster->GetTypeId() != TYPEID_UNIT ||
                !target || target->HasAura(SPELL_PARASITIC_INFECTION) || target->HasAura(SPELL_PARASITIC_INFECTION_DOT))
                return;

            if (InstanceScript * instance = target->GetInstanceScript())
                instance->SetData(CRITERIA_PARASITE_EVENING, CRITERIA_FAILED);

            target->CastSpell(target, SPELL_PARASITIC_INFECTION, true, NULL, NULL, caster->GetGUID());
            if (urand(0, 1))
                target->CastSpell(target, SPELL_PARASITIC_INFECTION, true);
            target->CastSpell(target, SPELL_PARASITIC_INFECTION_DOT, true, NULL, NULL, caster->GetGUID());

            caster->RemoveAurasDueToSpell(SPELL_PROC_AURA);

            if (!target->GetVehicleKit())
                target->SetVehicleId(1941); // 1672
            if (Vehicle * veh = target->GetVehicleKit())
            {
                if (veh->GetPassenger(0))
                    return;
            }else
                target->SetVehicleId(1941); // 1672

            caster->CastSpell(target, SPELL_ENTER_VEHICLE, true);
        }

        void Register()
        {
            OnEffectProc += AuraEffectProcFn(aura_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_lava_parasite_aur() : SpellScriptLoader("spell_lava_parasite_aur") { }

    AuraScript* GetAuraScript() const
    {
        return new aura_impl();
    }
};

void AddSC_boss_magmaw()
{
    new boss_magmaw();
    new npc_pillar_of_flame();
    new npc_lava_parasite();
    new npc_spike_stalker();
    new npc_drakonid_drudge();
    new npc_magmaws_pincer();
    new npc_blazing_bone_construct();
    new spell_lava_parasite_aur();
}

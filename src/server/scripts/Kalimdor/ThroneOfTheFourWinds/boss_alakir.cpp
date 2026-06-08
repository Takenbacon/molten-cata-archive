#include "throne_of_the_four_winds.h"
#include "MoveSplineInit.h"
#include "Vehicle.h"
#include "ScriptedCreature.h"
#include "Weather.h"
#include "Spell.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "GridNotifiers.h"
#include "ObjectVisitors.hpp"

static const Position alakirPos = { -50.491001f, 815.867981f, 189.983994f, 0.0f };

#define SPELL_ACID_RAIN_HELPER       RAID_MODE<uint32>(88290, 101451, 101452, 101453)

enum
{
    SPELL_WIND_BURST                = 87770,
    SPELL_WIND_BURST_P2             = 89638,
    SPELL_SQUALL_LINE_LEFT          = 88781,
    SPELL_SQUALL_LINE_RIGHT         = 91104,
    SPELL_ICE_STORM                 = 88239,
    SPELL_LIGHTNING_STRIKE          = 88214,
    SPELL_ELECTROCUTE               = 88427,
    SPELL_ACID_RAIN                 = 88290,
    SPELL_ACID_RAIN_EFF             = 88301,
    SPELL_STORMLING_PRE             = 87919,
    SPELL_FEEDBACK                  = 87904,
    SPELL_SUMMON_CLOUD              = 89565,
    SPELL_LIGHTNING_ROD             = 89690,
    SPELL_EYE_OF_THE_STORM          = 82724,
    SPELL_RELENTLESS_STORM_TRANS    = 88875,
    SPELL_RELENTLESS_STORM_EFF      = 89104,
    SPELL_RELENTLESS_STORM_GUARD    = 89112,

    SPELL_STATIC_SHOCK              = 87873, // Heroic only

    SPELL_BERSERK                   = 47008,
    SPELL_TOO_CLOSE_KNOCKBACK       = 90658,
    SPELL_LIGHTNING                 = 89641,

    EVENT_WIND_BURST            = 1,
    EVENT_SQUALL_LINE,
    EVENT_ICE_STORM,
    EVENT_LIGHTNING_STRIKE,
    EVENT_ELECTROCUTE,
    EVENT_STATIC_SHOCK,
    EVENT_BERSERK,
    EVENT_SUMMON_STORMLING,
    EVENT_LIGHTNING_CLOUD,
    EVENT_ACID_RAIN,
    EVENT_RELENTLESS_STORM,
    EVENT_PHASE_SWITCH,
    EVENT_LIGHTNING

};

enum Entities
{
    NPC_SQUALL_VEHICLE_SE       = 48852,
    NPC_SQUALL_VEHICLE_SW       = 47034,
    NPC_STORMLING               = 47175,
    NPC_LIGHTNING_CLOUD         = 48190,
    NPC_RELENTLESS_STORM        = 47806,
};

enum Phases
{
    PHASE_ONE                   = 1,
    PHASE_TWO,
    PHASE_THREE,
    PHASE_MAX,

    EVENT_GROUP_P1              = 1,
    EVENT_GROUP_P1_2,
};

enum Quotes
{
    SAY_INTRO,
    SAY_AGGRO,
    SAY_SLAY,
    SAY_SQUALL_LINE,
    SAY_WIND_BURST,
    SAY_PHASE_3,
    SAY_DEATH
};

class boss_alakir : public CreatureScript
{
    struct npc_ai : public BossAI
    {
        npc_ai(Creature* creature) : BossAI(creature, DATA_ALAKIR)
        {
        }

        void Reset()
        {
            me->SetReactState(REACT_DEFENSIVE);
            SetCombatMovement(false);
            _Reset();
            squallOrder = false;
            phase = 0;
            firstCloud = false;
            phaseSwitch = true;
            SetWeather(WEATHER_STATE_FINE, 0.0f);

            if (GameObject * go = GameObject::GetGameObject(*me, instance->GetGuidData(GO_ALAKIR_PLATFORM)))
                go->SetDestructibleState(GO_DESTRUCTIBLE_REBUILDING);

            DespawnStormlings();

        }

        void DespawnStormlings()
        {
            CreatureList cList;
            me->GetCreatureListWithEntryInGrid(cList, NPC_STORMLING, 500.0f);
            if (!cList.empty())
                for (auto itr : cList)
                    itr->DespawnOrUnsummon();
        }

        void EnterCombat(Unit* who)
        {
            Talk(SAY_AGGRO);

            phase = PHASE_ONE;
            events.ScheduleEvent(EVENT_SQUALL_LINE, 15000, EVENT_GROUP_P1_2);
            events.ScheduleEvent(EVENT_ICE_STORM, 6000, EVENT_GROUP_P1);
            events.ScheduleEvent(EVENT_WIND_BURST, 25000, EVENT_GROUP_P1);
            events.ScheduleEvent(EVENT_LIGHTNING_STRIKE, urand(10000, 12000), EVENT_GROUP_P1_2);
            events.ScheduleEvent(EVENT_BERSERK, 500000);
            events.ScheduleEvent(EVENT_PHASE_SWITCH, 5000);
            events.ScheduleEvent(EVENT_ELECTROCUTE, 5000);

            if (IsHeroic())
                events.ScheduleEvent(EVENT_STATIC_SHOCK, 18000);

            _EnterCombat();
        }

        void SetWeather(WeatherState weather, float grade)
        {

            WorldPacket data(SMSG_WEATHER, (4 + 4 + 4));
            data << uint32(weather) << (float)grade << uint8(0);
            me->GetMap()->SendToPlayers(&data);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            uint8 threshold = 0;

            switch (phase)
            {
                case PHASE_ONE:
                    threshold = 81;
                    break;
                case PHASE_TWO:
                    threshold = 26;
                    break;
                case PHASE_THREE:
                default:
                    return;
            }

            if (!me->HealthBelowPctDamaged(threshold, damage))
                return;

            phaseSwitch = true;
            me->InterruptNonMeleeSpells(true);
            events.RescheduleEvent(EVENT_ELECTROCUTE, 5000);
            me->InterruptSpell(CURRENT_CHANNELED_SPELL);

            switch (++phase)
            {
                case PHASE_TWO:
                    events.ScheduleEvent(EVENT_SUMMON_STORMLING, 15000, EVENT_GROUP_P1_2);
                    events.ScheduleEvent(EVENT_ACID_RAIN, 1000, EVENT_GROUP_P1_2);
                    events.CancelEventGroup(EVENT_GROUP_P1);
                    SetWeather(WEATHER_STATE_HEAVY_RAIN, 0.99f);
                    break;
                case PHASE_THREE:
                    Talk(SAY_PHASE_3);
                    if (GameObject * go = GameObject::GetGameObject(*me, instance->GetGuidData(GO_ALAKIR_PLATFORM)))
                        go->SetDestructibleState(GO_DESTRUCTIBLE_DESTROYED);

                    DoCast(me, SPELL_RELENTLESS_STORM_TRANS, true);
                    instance->DoCastSpellOnPlayers(SPELL_EYE_OF_THE_STORM);
                    me->ClearUnitState(UNIT_STATE_CASTING);


                    summons.DespawnAll();
                    me->SummonCreature(NPC_RELENTLESS_STORM, *me);

                    me->RemoveAurasDueToSpell(SPELL_ACID_RAIN_HELPER);
                    instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_ACID_RAIN_EFF);
                    DoCast(me, SPELL_LIGHTNING_ROD, true);
                    DoCast(me, SPELL_TOO_CLOSE_KNOCKBACK, true);
                    DoCast(me, SPELL_WIND_BURST_P2, true);
                    events.CancelEventGroup(EVENT_GROUP_P1_2);
                    events.ScheduleEvent(EVENT_LIGHTNING_CLOUD, 20000);
                    events.ScheduleEvent(EVENT_RELENTLESS_STORM, 3000);
                    if (IsHeroic())
                        events.ScheduleEvent(EVENT_LIGHTNING, 8000);
                    break;
                default:
                    break;
            }


        }

        void SummonedCreatureDies(Creature* creature, Unit* )
        {
            if (creature->GetEntry() == NPC_STORMLING)
                DoCast(me, SPELL_FEEDBACK, true);
        }

        void JustSummoned(Creature* summon)
        {

            if (summon->GetEntry() == NPC_LIGHTNING_CLOUD)
                if (firstCloud)
                {
                    firstCloud = false;
                    summon->AI()->SetData(0, 1); // first one will deal damage
                }

            BossAI::JustSummoned(summon);
        }

        void KilledUnit(Unit* victim)
        {
            if (victim->GetTypeId() == TYPEID_PLAYER)
                Talk(SAY_SLAY);
        }

        void JustDied(Unit* )
        {
            instance->DoRespawnGameObject(instance->GetGuidData(DATA_ALAKIR_CHEST), DAY);
            Talk(SAY_DEATH);
            DespawnStormlings();
            _JustDied();
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
            {
                Spell * spell = me->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
                if (!spell || spell->GetSpellInfo()->Id != SPELL_ELECTROCUTE)
                    return;
            }

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_BERSERK:
                        DoCast(me, SPELL_BERSERK, true);
                        events.ScheduleEvent(EVENT_BERSERK, 1800000);
                        break;
                    case EVENT_ELECTROCUTE:
                    {
                        Spell * spell = me->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
                        if (Unit* victim = me->GetVictim())
                        {
                            bool withinRange = me->IsWithinMeleeRange(victim);
                            if (!withinRange && !spell)
                            {
                                if (!me->HasUnitState(UNIT_STATE_CASTING))
                                    DoCast(victim, SPELL_ELECTROCUTE, false);
                            } else if (withinRange && spell)
                                me->InterruptSpell(CURRENT_CHANNELED_SPELL);
                        }
                        events.ScheduleEvent(EVENT_ELECTROCUTE, 500);
                        break;
                    }
                    case EVENT_ICE_STORM:
                        DoCast(SELECT_TARGET_RANDOM, SPELL_ICE_STORM, false, 0);
                        events.ScheduleEvent(EVENT_ICE_STORM, 25000, EVENT_GROUP_P1);
                        break;
                    case EVENT_LIGHTNING_STRIKE:
                        DoCast(SELECT_TARGET_RANDOM, SPELL_LIGHTNING_STRIKE, false, 0);
                        events.ScheduleEvent(EVENT_LIGHTNING_STRIKE, urand(10000, 12000), EVENT_GROUP_P1_2);
                        break;
                    case EVENT_SQUALL_LINE:
                        Talk(SAY_SQUALL_LINE);
                        DoCast(me, squallOrder ? SPELL_SQUALL_LINE_RIGHT : SPELL_SQUALL_LINE_LEFT, true);
                        squallOrder = !squallOrder;
                        events.ScheduleEvent(EVENT_SQUALL_LINE, 30000, EVENT_GROUP_P1_2);
                        break;
                    case EVENT_STATIC_SHOCK:
                        DoCast(me, SPELL_STATIC_SHOCK, false);
                        events.ScheduleEvent(EVENT_STATIC_SHOCK, 20000);
                        break;
                    case EVENT_WIND_BURST:
                        Talk(SAY_WIND_BURST);
                        DoCast(me, SPELL_WIND_BURST, false);
                        events.ScheduleEvent(EVENT_WIND_BURST, 25000, EVENT_GROUP_P1);
                        break;
                    case EVENT_SUMMON_STORMLING:
                        DoCast(SELECT_TARGET_RANDOM, SPELL_STORMLING_PRE, true);
                        events.ScheduleEvent(EVENT_SUMMON_STORMLING, 20000, EVENT_GROUP_P1_2);
                        break;
                    case EVENT_LIGHTNING_CLOUD:
                    {
                        std::list<Player*> targets;
                        Trinity::AnyPlayerInObjectRangeCheck check(me, 200.0f, true, false);
                        Trinity::PlayerListSearcher<Trinity::AnyPlayerInObjectRangeCheck> searcher(me, targets, check);
                        Trinity::VisitNearbyWorldObjects(me, 200.0f, searcher);
                        events.ScheduleEvent(EVENT_LIGHTNING_CLOUD, 20000);

                        if (targets.empty())
                            return;

                        targets.sort([](const Player * a, const Player * b) { return a->GetPositionZ() < b->GetPositionZ(); });

                        float targetZ = targets.front()->GetPositionZ();
                        float x, y, z;
                        float angle = 0.0f;

                        firstCloud = true;
                        for (int i = 0; i < 24; ++i)
                        {
                            me->GetPosition(x, y, z);
                            angle += 15 * M_PI / 180;
                            angle = me->NormalizeOrientation(angle);

                            float dist = 0;
                            if (i % 2)
                                dist = frand(45.0f, 50.0f);
                            else
                                dist =  frand(60.0f, 70.0f);

                            x += dist * cos(angle);
                            y += dist * sin(angle);

                            me->SummonCreature(NPC_LIGHTNING_CLOUD, x, y, targetZ);
                            //me->CastSpell(x, y, targetZ, SPELL_SUMMON_CLOUD, true);
                        }
                        break;
                    }
                    case EVENT_RELENTLESS_STORM:
                    {
                         Creature* creature = me;
                        UnitList pList;
                        SelectTargetList(pList, 25, SELECT_TARGET_RANDOM, -150.0f, true, -SPELL_RELENTLESS_STORM_GUARD);

                        if (Creature* storm = me->FindNearestCreature(NPC_RELENTLESS_STORM, 150.0f))
                            for (auto itr : pList)
                                if (ObjectGuid guid = storm->AI()->GetGUID())
                                    if (Creature * target = Creature::GetCreature(*me, guid))
                                        itr->CastSpell(target, SPELL_RELENTLESS_STORM_EFF, true);

                        events.ScheduleEvent(EVENT_RELENTLESS_STORM, 1000);
                        break;
                    }
                    case EVENT_ACID_RAIN:
                        DoCast(me, SPELL_ACID_RAIN, false);
                        break;
                    case EVENT_LIGHTNING:
                        DoCast(SELECT_TARGET_RANDOM, SPELL_LIGHTNING, true);
                        events.ScheduleEvent(EVENT_LIGHTNING, 2000);
                        break;
                    default:
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    private:
        bool squallOrder;
        bool firstCloud;
        uint8 phase;
        bool phaseSwitch;
    };
public:
    boss_alakir() : CreatureScript("boss_alakir") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_ai(creature);
    }
};

class npc_squall_line_vehicle : public CreatureScript
{
    enum
    {
        NPC_SQUALL_LINE_SE      = 48855,
        NPC_SQUALL_LINE_SW      = 48854,

        SPELL_SQUALL_LINE_VIS   = 87652 // orig 88779

    };

    struct npc_ai : public ScriptedAI
    {
        npc_ai(Creature* creature ) : ScriptedAI(creature) { }

        void Reset()
        {
            moveTimer = 0;
        }

        void IsSummonedBy(Unit* summoner)
        {
            const uint32 entry = (me->GetEntry() == NPC_SQUALL_VEHICLE_SE) ? NPC_SQUALL_LINE_SE : NPC_SQUALL_LINE_SW;

            static const uint8 order[8] = { 5, 3, 1, 0, 2, 4, 6, 7 };

            uint8 gap = urand(0, 6); // 2 empty seats

            for (int i = 0; i < 8; ++i)
                if (i != order[gap] && i != order[gap + 1])
                    if (Creature* squall = summoner->SummonCreature(entry, *me, TEMPSUMMON_TIMED_DESPAWN, 60000))
                        squall->EnterVehicle(me, i);

            moveTimer = 5000;
        }

        void UpdateAI(uint32 diff)
        {
            if (!moveTimer)
                return;

            if (moveTimer <= diff)
            {

                Unit* summoner = me->ToTempSummon()->GetSummoner();

                me->GetMotionMaster()->MoveOrbit(summoner, 50.0f, (me->GetEntry() == NPC_SQUALL_VEHICLE_SE) ? ROTATE_DIRECTION_LEFT : ROTATE_DIRECTION_RIGHT, 360, false, true);
                DoCast(me, SPELL_SQUALL_LINE_VIS, true);
                moveTimer = 0;
            } else moveTimer -= diff;
        }

    private:
        uint32 moveTimer;
    };

public:
    npc_squall_line_vehicle() : CreatureScript("npc_squall_line_vehicle") { }

    CreatureAI * GetAI(Creature*  creature) const
    {
        return new npc_ai(creature);
    }
};



class npc_squall_line_tornado : public CreatureScript
{
    class TornadoKnockbackEvent : public BasicEvent
    {
    public:
        TornadoKnockbackEvent(Player * player, const Position * pos) : target(player), _pos(*pos) {}

        bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
        {
            target->KnockbackFrom(_pos.GetPositionX(), _pos.GetPositionY(), 20.0f, 15.0f);
            return true;
        }

    private:
        Player* target;
        Position _pos;
    };
    enum
    {
        SPELL_SQUALL_LINE_EFFECT        = 87855,
        SPELL_SQUALL_LINE_DMG           = 87856
    };

    struct npc_ai : public ScriptedAI
    {
        npc_ai(Creature* creature) : ScriptedAI(creature) {}

        void SpellHitTarget(Unit* target, SpellInfo const * spell)
        {
            if (std::find(ignoreGUIDs.begin(), ignoreGUIDs.end(), target->GetGUID()) == ignoreGUIDs.end())
                if (target->GetTypeId() == TYPEID_PLAYER)
                    if (spell->Id == SPELL_SQUALL_LINE_EFFECT && !target->HasAura(RAID_MODE<uint32>(SPELL_SQUALL_LINE_DMG, 93283, 93284, 93285)))
                        target->CastSpell(me, SPELL_SQUALL_LINE_DMG, true);
        }

        void SetGUID(ObjectGuid guid, int32 /* = 0 */)
        {
            targetTimer = 5000;
            ignoreGUIDs.push_back(guid);
        }

        void PassengerBoarded(Unit* passenger, int8, bool apply )
        {
            if (apply)
                return;

            CreatureList cList;
            me->GetCreatureListWithEntryInGrid(cList, me->GetEntry(), 100.0f);

            if (cList.empty())
                return;

            ObjectGuid guid = passenger->GetGUID();

            for (auto itr : cList)
                itr->AI()->SetGUID(guid);

            passenger->m_Events.AddEvent(new TornadoKnockbackEvent(passenger->ToPlayer(), me), passenger->m_Events.CalculateTime(100));
        }

        void UpdateAI(uint32 diff)
        {
            if (targetTimer <= diff)
            {
                if (!ignoreGUIDs.empty())
                    ignoreGUIDs.clear();
                targetTimer = 5000;
            } else targetTimer -= diff;
        }

    private:
        GuidDeque ignoreGUIDs;
        uint32 targetTimer;
    };

public:
    npc_squall_line_tornado() : CreatureScript("npc_squall_line_tornado") {}

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_ai(creature);
    }
};

class npc_relentless_storm : public CreatureScript
{
    struct npc_ai : public ScriptedAI
    {
        npc_ai(Creature* creature) : ScriptedAI(creature) {}

        ObjectGuid GetGUID(int32 ) const
        {
            // returns guid of the first accessory with free seats

            if (Vehicle * veh = me->GetVehicleKit())
                for (auto itr = veh->Seats.begin(); itr != veh->Seats.end(); ++itr)
                    if (ObjectGuid passengerGUID = itr->second.Passenger.Guid)
                        if (Unit * passenger = Unit::GetUnit(*me, passengerGUID))
                            if (passenger->GetVehicleKit()->GetAvailableSeatCount())
                                return passengerGUID;
            return ObjectGuid::Empty;

        }
    };

public:
    npc_relentless_storm() : CreatureScript("npc_relentless_storm") {}

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_ai(creature);
    }
};

class npc_ice_storm_main : public CreatureScript
{

    enum
    {
        SPELL_ICE_STORM_SUMMON      = 87053,
    };

    class DMGCastEffect : public BasicEvent
    {
    public:
        DMGCastEffect(Unit* caster) : _caster(caster) { }

        bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
        {
            _caster->CastSpell(_caster, 87469, false); // dmg
            return true;
        }

    private:
        Unit* _caster;
    };

    struct npc_ai : public ScriptedAI
    {
        npc_ai(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            moveTimer = 0;
        }

        void IsSummonedBy(Unit* summoner)
        {

            std::vector<G3D::Vector3> points;
            float angle = summoner->GetAngle(me);
            int direction = urand(0, 1) ? 1.0f : -1.0f;
            float dist = urand(40.0f, 60.0f);

            float x, y, z;

            for (int i = 0; i < 12; ++i)
            {
                summoner->GetPosition(x, y, z);
                angle += 15 * direction * M_PI / 180;
                angle = summoner->NormalizeOrientation(angle);
                float rand = frand(2.0f, 8.0f);
                if (!urand(0, 4))
                    rand -= 5.0f;

                x += (dist + rand) * cos(angle);
                y += (dist + rand) * sin(angle);
                summoner->UpdateGroundPositionZ(x, y, z);
                points.push_back(G3D::Vector3(x, y, z));
            }

            Movement::MoveSplineInit init(me);
            init.Path() = points;
            init.SetSmooth();
            init.Launch();

            DoCast(me, SPELL_ICE_STORM_SUMMON, true);
        }

        void JustSummoned(Creature* creature)
        {
            if (creature->GetEntry() != 46973)
                return;

            if (TempSummon * ts = creature->ToTempSummon())
            {
                ts->InitStats(30000);
            }

            creature->m_Events.AddEvent(new DMGCastEffect(creature), 2000);

            creature->CastSpell(creature, 87472, true); // visual


        }

        void UpdateAI(uint32 diff)
        {
        }

    private:
        uint32 moveTimer;
    };

public:
    npc_ice_storm_main() : CreatureScript("npc_ice_storm_main") { }

    CreatureAI * GetAI(Creature*  creature) const
    {
        return new npc_ai(creature);
    }
};

class npc_stormling_pre_effect : CreatureScript
{
    enum
    {
        SPELL_SUMMON_STORMLING      = 87914
    };

    struct npc_ai : public ScriptedAI
    {
        npc_ai(Creature* creature) : ScriptedAI(creature)
        {
            summonTimer = 5000;
        }

        void JustSummoned(Creature* summon)
        {
            me->DespawnOrUnsummon(500);
        }

        void UpdateAI(uint32 diff)
        {
            if (!summonTimer)
                return;

            if (summonTimer <= diff)
            {
                me->CastSpell(me, SPELL_SUMMON_STORMLING, true);
                summonTimer = 0;
            } else summonTimer -= diff;
        }

    private:
        uint32 summonTimer;
    };
public:
    npc_stormling_pre_effect() : CreatureScript("npc_stormling_pre_effect") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_ai(creature);
    }
};

class spell_electrocute : public SpellScriptLoader
{
    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl)

        void UpdatePeriodic(AuraEffect* aurEff)
        {
            aurEff->SetAmount(4000 * aurEff->GetTickNumber());
        }

        void Register()
        {
            OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(aura_impl::UpdatePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
        }
    };

public:
    spell_electrocute() : SpellScriptLoader("spell_electrocute") { }

    AuraScript* GetAuraScript() const
    {
        return new aura_impl();
    }
};

class npc_lightning_cloud : CreatureScript
{
    enum
    {
        SPELL_CLOUD_DAMAGE      = 89587,
        SPELL_DUMMY_VISUAL      = 89569,
        //SPELL_SUMMON_VISUALS    = 89577,
        SPELL_CLOUD_PERIODIC    = 89567,

        NPC_EXTRA_VISUAL        = 48196
    };

    struct npc_ai : public ScriptedAI
    {
        npc_ai(Creature* creature) : ScriptedAI(creature)
        {
            mainCloud = false;
        }

        void SetData(uint32 , uint32 data)
        {
            mainCloud = (bool)data;
        }

        void IsSummonedBy(Unit* summoner)
        {
            Position pos;

            for (uint32 i = 0; i < urand(5, 7); ++i)
            {
                me->GetPosition(&pos);
                float dist = frand(5.0f, 10.0f);
                float angle = (float)rand_norm() * static_cast<float>(2 * M_PI);
                pos.m_positionX += dist * cos(angle);
                pos.m_positionY += dist * sin(angle);
                pos.m_positionZ = me->GetPositionZ() + frand(-5.0f, 5.0f);

                summoner->SummonCreature(NPC_EXTRA_VISUAL, pos);
                //summoner->CastSpell(pos, SPELL_SUMMON_VISUALS, true);
            }
        }

        void SpellHit(Unit* , SpellInfo const* spell)
        {
            if (mainCloud && spell->Id == SPELL_CLOUD_PERIODIC)
                DoCast(me, SPELL_CLOUD_DAMAGE, true);
        }
    private:
        bool mainCloud;
    };
public:
    npc_lightning_cloud() : CreatureScript("npc_lightning_cloud") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_ai(creature);
    }
};

class spell_lightning_cloud_visual : public SpellScriptLoader
{

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void FilterTargets(WorldObjectList& targets)
        {
            if (targets.empty())
                return;

            Trinity::Containers::RandomResizeList(targets, 3);
        }

        void Register() override
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
        }
    };

public:
    spell_lightning_cloud_visual() : SpellScriptLoader("spell_lightning_cloud_visual") { }

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

class spell_lightning_cloud_damage : public SpellScriptLoader
{

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        struct HeightDiffFilter
        {
            HeightDiffFilter(float height) : _height(height) { }

            bool operator()(WorldObject* target)
            {
                return fabs(target->GetPositionZ() - _height) > 10.0f;
            }
        private:
            float _height;
        };

        void FilterTargets(WorldObjectList& targets)
        {
            if (targets.empty())
                return;

            float height = GetCaster()->GetPositionZ();

            targets.remove_if( [&height](const WorldObject * obj) { return fabs(obj->GetPositionZ() - height) > 10.0f; });
        }

        void Register() override
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        }
    };

public:
    spell_lightning_cloud_damage() : SpellScriptLoader("spell_lightning_cloud_damage") { }

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

static const Position conclavePos[3] =
{
    {-48.5569f, 1054.37f, 198.456f, 4.70171f},      // Anshal
    {188.114f, 813.822f, 198.456f, 3.12542f},       // Nezir
    {-52.8208f, 577.173f, 198.456f, 1.56596f}       // Rohash
};

class npc_fall_catcher : public CreatureScript
{
    enum
    {
        SPELL_CATCH_FALL_AURA   = 85269,
        NPC_FALL_CATCHER = 45710
    };

    struct npc_ai : public ScriptedAI
    {
        npc_ai(Creature* creature) : ScriptedAI(creature)
        {
            removeTimer = 0;
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
        }

        void Reset()
        {

        }

        void IsSummonedBy(Unit* summoner)
        {
            summonerGUID = summoner->GetGUID();

            float x, y, z;

            InstanceScript * instance = me->GetInstanceScript();

            float dist = 0.0f;

            if (instance->GetBossState(DATA_CONCLAVE_OF_WIND) == IN_PROGRESS)
            {
                dist = 30.0f;

                int closest = -1;
                float closestDist = std::numeric_limits<float>::max();

                for (int i = 0; i < 3; ++i)
                {
                    float dist = conclavePos[i].GetExactDist2d(me);

                    if (dist < closestDist)
                    {
                        closest = i;
                        closestDist = dist;
                    }
                }

                if (closest >= 0)
                {
                    conclavePos[closest].GetPosition(x, y, z);
                } else
                    return;
            }
            else if (instance->GetBossState(DATA_ALAKIR) == IN_PROGRESS)
            {
                alakirPos.GetPosition(x, y, z);
                dist = 60.0f;
            }
            else
            {
                // is it possible?
                return;
            }

            float angle = alakirPos.GetRelativeAngle(me);

            dist += frand(1.0f, 5.0f);

            x += dist * cos(angle);
            y += dist * sin(angle);

            Movement::MoveSplineInit init(me);
            init.MoveTo(x, y, z, false, true);
            init.SetParabolic(10.0f, 0);
            init.SetVelocity(me->GetExactDist2d(x, y) / 2.0f);
            init.Launch();

            removeTimer = me->GetSplineDuration();

           //float speedZ = 10.0f;
           //float speedXY = summoner->GetExactDist2d(x, y) * 10.0f / speedZ;
           //
           //me->GetMotionMaster()->MoveJump(x, y, z, speedXY, speedZ);
        }

        //void MovementInform(uint32 type, uint32 )
        //{
        //    if (type == EFFECT_MOTION_TYPE)
        //    {
        //        if (Player * player = Player::GetPlayer(*me, summonerGUID))
        //            player->RemoveAurasDueToSpell(SPELL_CATCH_FALL_AURA);
        //
        //        me->DespawnOrUnsummon(100);
        //    }
        //}

        void UpdateAI(uint32 diff)
        {
            if (removeTimer)
            {
                if (removeTimer <= diff)
                {
                    if (Player * player = Player::GetPlayer(*me, summonerGUID))
                        player->RemoveAurasDueToSpell(SPELL_CATCH_FALL_AURA);

                    me->DespawnOrUnsummon(100);

                    removeTimer = 0;
                } else removeTimer -= diff;
            }
        }

    private:
        ObjectGuid summonerGUID;
        uint32 removeTimer;

    };

public:

    npc_fall_catcher() : CreatureScript("npc_fall_catcher") {}

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_ai(creature);
    }
};


class at_alakir_fall : public AreaTriggerScript
{
    enum
    {
        SPELL_CATCH_FALL_SUMMON     = 85268
    };

    bool OnTrigger(Player* player, AreaTriggerEntry const* )
    {
        if (InstanceScript * instance = player->GetInstanceScript())
            if (instance->GetBossState(DATA_ALAKIR) == IN_PROGRESS || instance->GetBossState(DATA_CONCLAVE_OF_WIND) == IN_PROGRESS)
            {
                player->CastSpell(player, SPELL_CATCH_FALL_SUMMON, true);

                //Position centerPos = alakirPos;
                //
                //float angle = centerPos.GetRelativeAngle(player);
                //float speedZ = 50.0f;
                //
                //centerPos.m_positionX += 65.0f * cos(angle);
                //centerPos.m_positionY += 65.0f * sin(angle);
                //
                //float speedXY = player->GetExactDist2d(&centerPos) * 10.0f /speedZ;
                //
                //Movement::MoveSplineInit init(player);
                //init.MoveTo(centerPos.m_positionX, centerPos.m_positionY, centerPos.m_positionZ, false);
                //init.SetParabolic(10.0f, 0);
                //init.SetVelocity(speedXY);
                //init.Launch();
            }
        return true;
    }

public:
    at_alakir_fall() : AreaTriggerScript("at_alakir_fall") {}
};


class npc_slipstream_tot4w : CreatureScript
{
    class PlayerLeapEvent : public BasicEvent
    {
    public:
        PlayerLeapEvent(Player * player, const Position * pos) : target(player), _pos(*pos) {}

        bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
        {
            Movement::MoveSplineInit init(target);
            init.MoveTo(_pos.m_positionX, _pos.m_positionY, _pos.m_positionZ, false);
            init.SetParabolic(30.0f, 0);
            init.SetVelocity(40.0f);
            init.Launch();
            return true;
        }

    private:
        Player* target;
        Position _pos;
    };

    struct npc_ai : public ScriptedAI
    {
        npc_ai(Creature* creature) : ScriptedAI(creature) { }


        void Reset()
        {
            ejectPos = *me;
            ejectPos.m_positionZ += 143.0f;
        }

        void PassengerBoarded(Unit* passenger, int8 , bool apply)
        {
            if (apply || passenger->GetTypeId() != TYPEID_PLAYER)
                return;

            passenger->setVehicleEjectPos(&ejectPos);

            if (!passenger->ToPlayer()->IsGameMaster())
                if (InstanceScript * instance = me->GetInstanceScript())
                    if (instance->GetBossState(DATA_CONCLAVE_OF_WIND) != DONE)
                        return;

            Position centerPos = alakirPos;

            float angle = centerPos.GetRelativeAngle(passenger);

            centerPos.m_positionX += 65.0f * cos(angle);
            centerPos.m_positionY += 65.0f * sin(angle);

            passenger->m_Events.AddEvent(new PlayerLeapEvent(passenger->ToPlayer(), &centerPos), passenger->m_Events.CalculateTime(100));
        }

        Position ejectPos;
    };
public:
    npc_slipstream_tot4w() : CreatureScript("npc_slipstream_tot4w") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_ai(creature);
    }
};


class spell_alakir_ice_storm : public SpellScriptLoader
{
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl)

        void HandleEffect(SpellEffIndex effIndex)
        {
            // Do nothing if target has aura from another caster
            Creature* caster = GetCaster()->ToCreature();
            Unit* target = GetHitUnit();
            if (!target || !caster)
                return;

            uint32 spell = 0;

            switch (caster->GetMap()->GetDifficulty())
            {
                case RAID_DIFFICULTY_10MAN_NORMAL: spell = 91020; break;
                case RAID_DIFFICULTY_25MAN_NORMAL: spell = 93258; break;
                case RAID_DIFFICULTY_10MAN_HEROIC: spell = 93259; break;
                case RAID_DIFFICULTY_25MAN_HEROIC: spell = 93260; break;
            }

            if (target->HasAura(spell))
                PreventHitDefaultEffect(effIndex);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleEffect, EFFECT_0, SPELL_EFFECT_FORCE_CAST);
        }
    };

public:
    spell_alakir_ice_storm() : SpellScriptLoader("spell_alakir_ice_storm") {}

    SpellScript *GetSpellScript() const
    {
        return new spell_script_impl();
    }
};

/*class npc_stormling_pre_effect : CreatureScript
{
    struct npc_ai : public ScriptedAI
    {
        npc_ai(Creature* creature) : ScriptedAI(creature) { }


    };
public:
    npc_stormling_pre_effect() : CreatureScript("npc_stormling_pre_effect") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_ai(creature);
    }
};*/

void AddSC_boss_alakir()
{
    new boss_alakir();
    new npc_squall_line_vehicle();
    new npc_ice_storm_main();
    new npc_stormling_pre_effect();
    new spell_electrocute();
    new npc_lightning_cloud();
    new spell_lightning_cloud_visual();
    new spell_lightning_cloud_damage();
    new at_alakir_fall();
    new npc_squall_line_tornado();
    new npc_relentless_storm();
    new npc_slipstream_tot4w();
    new spell_alakir_ice_storm();
    new npc_fall_catcher();
}

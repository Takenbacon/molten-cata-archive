#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "MoveSplineInit.h"
#include "Vehicle.h"
#include "deadmines.h"
#include "Util.h"

const Position ArcanePowerPos = { -193.403f, -441.51f, 53.61f, 1.710423f };

const Position WallSP = { -193.4514f, -441.0169f, 55.70924f, 0.f };

class boss_glubtok : public CreatureScript
{
    public:
        boss_glubtok() : CreatureScript("boss_glubtok") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

    public:
        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_GLUBTOK) { }

        public:
            bool IsPlayerWasInFire(ObjectGuid guid) const
            {
                return playersInFire.find(guid) == playersInFire.end();
            }

        private:
            enum
            {
                EVENT_YELL_READY                = 1,
                EVENT_LETS_DO_IT                = 2,
                EVENT_ARCANE_POWER              = 3,
                EVENT_SUMMON_FIRE_WALL          = 4,
                EVENT_BLOSSOM                   = 5,
                EVENT_FIRE_FISTS                = 6,
                EVENT_FROST_FISTS               = 7,
                EVENT_BLINK                     = 8,

                ACTION_DYING_1                  = 1,
                ACTION_DYING_2                  = 2,

                SPELL_ARCANE_POWER              = 88009,
                SPELL_BLINK                     = 87925,
                SPELL_ARCANE_OVERLOAD_VISUAL    = 88183,
                SPELL_FIRE_BLOSSOM_VISUAL       = 88164,
                SPELL_FIRE_BLOSSOM              = 88129,
                SPELL_FROST_BLOSSOM_VISUAL      = 88165,
                SPELL_FROST_BLOSSOM             = 88169,
                SPELL_TELEPORT                  = 88002,
                SPELL_FISTS_OF_FLAME            = 87859,
                SPELL_FISTS_OF_FROST            = 87861,
                SPELL_EMOTE_TALK                = 79506,
                SPELL_EMOTE_ROAR                = 48350,
                SPELL_ARCANE_FROST_BEAM         = 88093,
                SPELL_ARCANE_FIRE_BEAM          = 88072,
                SPELL_BLOSSOM_TARGETTING        = 88140,
                SPELL_ARCANE_OVERLOAD           = 90520,
                SPELL_GLUBTOK_INVISIBILITY      = 90424,
                SPELL_ARCANE_OVERLOAD_KILL_SELF = 88185,
                SPELL_FIREWALL_DAMAGE           = 91397,

                GLUBTOK_YELL_START              = 0,
                GLUBTOK_YELL_DYING              = 1,
                GLUBTOK_YELL_KILL_PLAYER        = 2,
                GLUBTOK_YELL_FIRE_FISTS         = 3,
                GLUBTOK_YELL_FROST_FISTS        = 4,
                GLUBTOK_YELL_EVENT_1            = 5,
                GLUBTOK_YELL_EVENT_2            = 6,
                GLUBTOK_YELL_EVENT_3            = 7,
                GLUBTOK_EMOTE_FIRE_WALL         = 8,

                NPC_GLUBTOK_FIREWALL_PLATTER    = 48974,
                GP_BUNNY_LOOK_1                 = 45979,
                GP_BUNNY_LOOK_2                 = 47242,
                FIRE_BLOSSOM_BUNNY              = 47282,
                FROST_BLOSSOM_BUNNY             = 47284,

                ENCOUNTER_STATE_NONE            = 0x0,
                ENCOUNTER_STATE_FIRE_WALL       = 0x1,
                ENCOUNTER_STATE_DYING           = 0x2,
                ENCOUNTER_STATE_DIED            = 0x4,
            };

            GuidSet playersInFire;
            uint8 encounterState;

            void Reset()
            {
                _Reset();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                me->CancelMissile(91286);
                me->CancelMissile(91287);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_AGGRESSIVE);
                me->SetCanFly(false);
                me->SetDisableGravity(false);
                me->SendSetPlayHoverAnim(false);
                me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0);
                me->SendMovementSetSplineAnim(Movement::ToGround);
                me->SendMovementUpdate();
                playersInFire.clear();
                encounterState = ENCOUNTER_STATE_NONE;
            }

            void AddEncounterState(uint32 state)
            {
                encounterState |= state;
            }

            bool HasEncounterState(const uint32 state) const
            {
                return (encounterState & state);
            }

            void SummonBeam(uint32 spellId, bool clockwise)
            {
                float x, y, z, angle, dist, radius, multiplier;

                for (uint8 i = 0; i < 4; ++i)
                {
                    dist = frand(5.0f, 12.0f);
                    angle = frand(M_PI / 4, 3 * M_PI / 4);
                    me->GetNearPoint2D(x, y, dist, me->GetOrientation() + (clockwise ? angle : -angle));
                    z = me->GetPositionZ() + frand(3.0f, 7.f);

                    if (Creature* beam = me->SummonCreature(GP_BUNNY_LOOK_2, x, y, z, 0.0f, TEMPSUMMON_TIMED_DESPAWN, 8000))
                    {
                        beam->CastSpell(me, spellId, true);

                        angle = frand(0, M_PI);
                        z = beam->GetPositionZ();
                        radius = frand(2.0f, 4.0f);
                        beam->GetNearPoint2D(x, y, radius, beam->GetOrientation() + angle);
                        Position pos;
                        pos.Relocate(x, y, z);
                        angle = pos.GetAngle(beam);
                        multiplier = RAND(-1, 1) * M_PI / 4;

                        Movement::MoveSplineInit init(beam);
                        G3D::Vector3 vertice(0, 0, 0);
                        init.Path().push_back(vertice);

                        for (uint8 i = 0; i < 8; ++i)
                        {
                            x = pos.m_positionX + radius * sin(angle);
                            y = pos.m_positionY + radius * cos(angle);
                            z = pos.m_positionZ + frand(-4.0f, 4.0f);
                            angle += multiplier;
                            G3D::Vector3 vertice(x, y, z);
                            init.Path().push_back(vertice);

                        }

                        init.SetFly();
                        init.SetSmooth();
                        init.SetCyclic();
                        init.SetEnterCycle();
                        init.SetUncompressed();
                        init.SetVelocity(5.0f);
                        init.Launch();
                    }
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_DYING_1:
                        {
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DYING_2), me->m_Events.CalculateTime(250));
                            me->CastSpell(me, SPELL_GLUBTOK_INVISIBILITY, false);

                            if (Creature* boom = me->SummonCreature(GP_BUNNY_LOOK_1, *me, TEMPSUMMON_TIMED_DESPAWN, 3000))
                                boom->CastSpell(boom, SPELL_ARCANE_OVERLOAD, false);
                        }
                        break;
                    case ACTION_DYING_2:
                        {
                            AddEncounterState(ENCOUNTER_STATE_DIED);
                            me->CastSpell(me, SPELL_ARCANE_OVERLOAD_KILL_SELF, false);

                            if (Player* player = instance->GetValidLootRecipient())
                                me->SetLootRecipient(player);
                        }
                        break;
                }
            }

            void JustSummoned(Creature* summoned)
            {
                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void SpellHitTarget(Unit* target, SpellInfo const* spell)
            {
                switch (spell->Id)
                {
                    case SPELL_BLOSSOM_TARGETTING:
                        {
                            switch (target->GetEntry())
                            {
                                case FIRE_BLOSSOM_BUNNY:
                                    target->CastSpell(target, SPELL_FIRE_BLOSSOM_VISUAL, false);
                                    me->CastSpell(target, SPELL_FIRE_BLOSSOM, false);
                                    break;
                                case FROST_BLOSSOM_BUNNY:
                                    target->CastSpell(target, SPELL_FROST_BLOSSOM_VISUAL, false);
                                    me->CastSpell(target, SPELL_FROST_BLOSSOM, false);
                                    break;
                            }
                        }
                        break;
                    case SPELL_FIREWALL_DAMAGE:
                        playersInFire.insert(target->GetGUID());
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(GLUBTOK_YELL_START);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                events.ScheduleEvent(EVENT_FIRE_FISTS, urand(2000, 7000));
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(GLUBTOK_YELL_KILL_PLAYER);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage < me->GetHealth())
                {
                    if (!HasEncounterState(ENCOUNTER_STATE_FIRE_WALL) && me->HealthBelowPctDamaged(50, damage))
                    {
                        AddEncounterState(ENCOUNTER_STATE_FIRE_WALL);
                        me->SetReactState(REACT_PASSIVE);
                        AttackStop();
                        me->CastSpell(me, SPELL_TELEPORT, false);
                        events.Reset();
                        events.ScheduleEvent(EVENT_YELL_READY, 2000);
                    }
                }
                else if (!HasEncounterState(ENCOUNTER_STATE_DIED))
                {
                    if (!HasEncounterState(ENCOUNTER_STATE_DYING))
                    {
                        Talk(GLUBTOK_YELL_DYING);
                        damage = me->GetHealth() - 1;
                        AddEncounterState(ENCOUNTER_STATE_DYING);
                        summons.DespawnEntry(GP_BUNNY_LOOK_2);
                        me->SetReactState(REACT_PASSIVE);
                        AttackStop();
                        me->CancelMissile(91286);
                        me->CancelMissile(91287);
                        me->CastSpell(me, SPELL_ARCANE_OVERLOAD_VISUAL, false);
                        SummonBeam(SPELL_ARCANE_FROST_BEAM, true);
                        SummonBeam(SPELL_ARCANE_FIRE_BEAM, false);
                        events.Reset();
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DYING_1), me->m_Events.CalculateTime(6000));
                    }
                    else
                        damage = 0;
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdatePlayerVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FIRE_FISTS:
                            Talk(GLUBTOK_YELL_FIRE_FISTS);
                            me->CastSpell(me, SPELL_FISTS_OF_FLAME, false);
                            events.ScheduleEvent(EVENT_BLINK, 11000);
                            events.ScheduleEvent(EVENT_FROST_FISTS, 14500);
                            break;
                        case EVENT_FROST_FISTS:
                            Talk(GLUBTOK_YELL_FROST_FISTS);
                            me->CastSpell(me, SPELL_FISTS_OF_FROST, false);
                            events.ScheduleEvent(EVENT_BLINK, 11000);
                            events.ScheduleEvent(EVENT_FIRE_FISTS, 14500);
                            break;
                        case EVENT_BLINK:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 50.0f))
                                {
                                    if (IsHeroic())
                                        me->getThreatManager().resetAllAggro();

                                    me->CastSpell(target, SPELL_BLINK, false);
                                    AttackStart(target);
                                }
                            }
                            break;
                        case EVENT_YELL_READY:
                            me->CastSpell(me, SPELL_EMOTE_TALK, false);
                            Talk(GLUBTOK_YELL_EVENT_1);
                            events.ScheduleEvent(EVENT_LETS_DO_IT, 3000);
                            break;
                        case EVENT_LETS_DO_IT:
                            me->CastSpell(me, SPELL_EMOTE_ROAR, false);
                            Talk(GLUBTOK_YELL_EVENT_2);
                            events.ScheduleEvent(EVENT_ARCANE_POWER, 2000);
                            break;
                        case EVENT_ARCANE_POWER:
                            {
                                me->SetCanFly(true);
                                me->SetDisableGravity(true);
                                me->SendSetPlayHoverAnim(true);
                                me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                                me->SendMovementSetSplineAnim(Movement::FlyToGround);
                                me->SendMovementUpdate();
                                float x, y, z;
                                me->GetPosition(x, y, z);
                                me->GetMotionMaster()->MoveTakeoff(0, x, y, z + 2.f, 1.f);
                                Talk(GLUBTOK_YELL_EVENT_3);
                                SummonBeam(SPELL_ARCANE_FROST_BEAM, true);
                                SummonBeam(SPELL_ARCANE_FIRE_BEAM, false);
                                me->CastSpell(me, SPELL_ARCANE_POWER, false);

                                if (IsHeroic())
                                    events.ScheduleEvent(EVENT_SUMMON_FIRE_WALL, 1500);
                            }
                            break;
                        case EVENT_SUMMON_FIRE_WALL:
                            Talk(GLUBTOK_EMOTE_FIRE_WALL);
                            me->SummonCreature(NPC_GLUBTOK_FIREWALL_PLATTER, WallSP);
                            events.ScheduleEvent(EVENT_BLOSSOM, 4000);
                            break;
                        case EVENT_BLOSSOM:
                            me->CastSpell(me, SPELL_BLOSSOM_TARGETTING, true);
                            events.ScheduleEvent(EVENT_BLOSSOM, 4000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

enum
{
    GFPC_LEVEL_1_A = 48975,
    GFPC_LEVEL_1_B = 49039,
    GFPC_LEVEL_1_C = 49040,
    GFPC_LEVEL_2_A = 48976,
    GFPC_LEVEL_2_B = 49041,
    GFPC_LEVEL_2_C = 49042,
};

const uint32 WallLevelOneEntry[8] =
{
    GFPC_LEVEL_1_A,
    GFPC_LEVEL_1_B,
    GFPC_LEVEL_1_C,
    GFPC_LEVEL_1_C,
    GFPC_LEVEL_1_A,
    GFPC_LEVEL_1_B,
    GFPC_LEVEL_1_C,
    GFPC_LEVEL_1_C,
};

class npc_glubtok_firewall_platter_master : public CreatureScript
{
    public:
        npc_glubtok_firewall_platter_master() : CreatureScript("npc_glubtok_firewall_platter_master") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) { }

            enum
            {
                ACTION_INSTALL_LEVEL_ONE    = 1,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void IsSummonedBy(Unit* /*summoner*/)
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INSTALL_LEVEL_ONE), me->m_Events.CalculateTime(250));
                me->GetMotionMaster()->MoveSplinePath(1, true, false, 0.2f, true, true, true, true);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_INSTALL_LEVEL_ONE)
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        for (uint8 i = 0; i < 8; ++i)
                            if (Creature* wall = summoner->SummonCreature(WallLevelOneEntry[i], *me))
                                wall->EnterVehicle(me, i);
            }
        };
};

class npc_glubtok_firewall_platter_level_one : public CreatureScript
{
    public:
        npc_glubtok_firewall_platter_level_one(const char* scriptName, uint32 levelTwoEntry)
            : CreatureScript(scriptName)
            , m_levelTwoEntry(levelTwoEntry)
        { }

    private:
        uint32 m_levelTwoEntry;

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature, m_levelTwoEntry);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature, uint32 levelTwoEntry)
                : VehicleAI(creature)
                , m_levelTwoEntry(levelTwoEntry)
            { }

            enum
            {
                ACTION_INSTALL_LEVEL_TWO    = 1,
                ACTION_ENABLE_LEVEL_TWO     = 2,

                SPELL_FIRE_WALL             = 91398,
            };

            uint32 m_levelTwoEntry;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void IsSummonedBy(Unit* /*summoner*/)
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INSTALL_LEVEL_TWO), me->m_Events.CalculateTime(1000));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_INSTALL_LEVEL_TWO:
                        {
                            if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            {
                                int8 seatId[4] = { 0, 1, 4, 5 };

                                for (uint8 i = 0; i < 4; ++i)
                                    if (Creature* wall = summoner->SummonCreature(m_levelTwoEntry, *me))
                                        wall->EnterVehicle(me, seatId[i]);

                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENABLE_LEVEL_TWO), me->m_Events.CalculateTime(1000));
                            }
                        }
                        break;
                    case ACTION_ENABLE_LEVEL_TWO:
                        {
                            if (Vehicle* vehicle = me->GetVehicleKit())
                            {
                                int8 seatId[4] = { 0, 1, 4, 5 };

                                for (uint8 i = 0; i < 4; ++i)
                                    if (Unit* wall = vehicle->GetPassenger(seatId[i]))
                                        wall->CastSpell(wall, SPELL_FIRE_WALL, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                            }
                        }
                        break;
                }
            }
        };
};

class spell_glubtok_teleport : public SpellScriptLoader
{
    public:
        spell_glubtok_teleport() : SpellScriptLoader("spell_glubtok_teleport") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void Teleport(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                {
                    float x, y, z, o;
                    ArcanePowerPos.GetPosition(x, y, z, o);
                    caster->StopMoving();
                    caster->NearTeleportTo(x, y, z, o);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::Teleport, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

typedef boss_glubtok::creature_script_impl GlubtokAI;

class achievement_glubtok_ready_for_raiding : public AchievementCriteriaScript
{
    public:
        achievement_glubtok_ready_for_raiding() : AchievementCriteriaScript("achievement_glubtok_ready_for_raiding") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* source, Unit* target)
        {
            if (!target)
                return false;

            GlubtokAI* glubtokAI = dynamic_cast<GlubtokAI*>(target->GetAI());
            return glubtokAI && glubtokAI->IsPlayerWasInFire(source->GetGUID());
        }
};

void AddSC_boss_glubtok()
{
    new boss_glubtok();
    new npc_glubtok_firewall_platter_master();
    new npc_glubtok_firewall_platter_level_one("npc_glubtok_firewall_platter_level_one_a", 48976);
    new npc_glubtok_firewall_platter_level_one("npc_glubtok_firewall_platter_level_one_b", 49041);
    new npc_glubtok_firewall_platter_level_one("npc_glubtok_firewall_platter_level_one_c", 49042);

    new spell_glubtok_teleport();

    new achievement_glubtok_ready_for_raiding();
}

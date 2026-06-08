#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "MoveSpline.h"
#include "end_time.h"

const float PlatformSP[4][4]=
{
    {4380.49f, 1410.17f, 126.842f, 0.410151f},
    {4399.57f, 1446.98f, 127.268f, 3.508120f},
    {4376.02f, 1481.99f, 127.282f, 4.764750f},
    {4357.86f, 1446.64f, 126.746f, 0.322884f},
};

const uint32 PlatformEntry[4]=
{
    209670,
    209693,
    209694,
    209695,
};

#define MAGMA_LEVEL_Z 129.f

class boss_echo_of_baine : public CreatureScript
{
    public:
        boss_echo_of_baine() : CreatureScript("boss_echo_of_baine") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        class ExploiterCheck
        {
            public:
                bool operator()(Player* target) const
                {
                    Map* map = target->GetMap();

                    ASSERT(map);

                    float x, y, z;
                    target->GetPosition(x, y);
                    z = map->GetHeight(x, y, target->GetPositionZ(), false);

                    if (IsInMagma(map, x, y, z))
                    {
                        z = map->GetHeight(target->GetPhaseMask(), x, y, target->GetPositionZ());
                        return !(z >= MAGMA_LEVEL_Z || target->HasAura(101619));
                    }

                    return true;
                }

            private:
                bool IsInMagma(Map* map, float x, float y, float z) const
                {
                    LiquidData liquid_status;
                    ZLiquidStatus res = map->getLiquidStatus(x, y, z, MAP_ALL_LIQUIDS, &liquid_status);

                    if (!res)
                        return false;

                    if (liquid_status.type_flags & MAP_LIQUID_TYPE_MAGMA)
                        return true;

                    return false;
                }
        };

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, TYPE_ECHO_OF_BAINE)
                , m_x(0.f)
                , m_y(0.f)
                , exploitersChecker(creature)
            { }

            enum
            {
                EVENT_PULVERIZE                 = 1,
                EVENT_THROW_TOTEM               = 2,
                EVENT_CHASE_VICTIM              = 3,

                BAIN_SAY_INTRO                  = 0,
                BAIN_SAY_AGGRO                  = 1,
                BAIN_EMOTE_PULVERIZE            = 2,
                BAIN_SAY_PULVERIZE              = 3,
                BAIN_SAY_KILL_PLAYER            = 4,
                BAIN_SAY_DIED                   = 5,
            };

            ExploitersChecker<ExploiterCheck> exploitersChecker;
            ObjectGuid PlatformGUID[4];
            float m_x, m_y;

            void InitializeAI()
            {
                Reset();
                SetCombatMovement(false);
                me->setActive(true);
            }

            void Reset()
            {
                _Reset();
                exploitersChecker.Reset();

                for (int i = 0; i < 4; ++i)
                {
                    if (GameObject* platform = ObjectAccessor::GetGameObject(*me, PlatformGUID[i]))
                        platform->Delete();

                    if (GameObject* platform = me->SummonGameObject(PlatformEntry[i], PlatformSP[i][0], PlatformSP[i][1], PlatformSP[i][2], PlatformSP[i][3], 0.0f, 0.0f, 0.0f, 0.0f, 0))
                        PlatformGUID[i] = platform->GetGUID();
                }

                if (instance->GetData(TYPE_ECHO_OF_BAINE_LOCK) == DATA_LOCKED)
                {
                    me->SetReactState(REACT_PASSIVE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                }
                else
                {
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_BOSS_UNLOCKED)
                {
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                }
            }

            void MovePointSmooth(float x, float y)
            {
                // Creature current(start) position
                Movement::Location real_position(me->GetPositionX(), me->GetPositionY(), me->GetPositionZMinusOffset(), me->GetOrientation());

                // Current position may differ if creature is moving
                if (!me->movespline->Finalized())
                    real_position = me->movespline->ComputePosition();

                Movement::MoveSplineInit init(me);

                float diffDist = 5.f;
                float dist_ = 5.f;
                float angle_ = me->GetAngle(x, y);
                float controllZ_ = me->GetPositionZ() + 5.f;
                float controllMinZ_ = controllZ_;
                float controllMaxZ_ = controllZ_;
                float x_, y_, z_;

                // Total travel distance based on real creature position
                float dx = real_position.x - x;
                float dy = real_position.y - y;

                // dist between 2 last waypoints must be >= 5diffDistf
                float controllDist = sqrt(dx*dx + dy*dy) - diffDist;

                // Fake waypoint for spline system
                G3D::Vector3 fake_vertice(0.f, 0.f, 0.f);
                init.Path().push_back(fake_vertice);

                // Generate intermediate waypoints
                while (dist_ < controllDist)
                {
                    x_ = real_position.x + dist_ * std::cos(angle_);
                    y_ = real_position.y + dist_ * std::sin(angle_);

                    z_ = me->GetMap()->GetHeight(me->GetPhaseMask(), x_, y_, controllZ_ + diffDist);

                    dist_ += diffDist;
                    controllZ_ = z_;

                    if (controllZ_ > controllMaxZ_)
                    {
                        controllMaxZ_ = controllZ_;
                        controllMinZ_ = controllZ_;
                    }
                    else
                    {
                        if (controllMaxZ_ - controllMinZ_ > 250.f)
                            controllMinZ_ = controllMaxZ_;

                        if (controllMinZ_ - controllZ_ > diffDist * 2)
                            controllZ_ = controllMinZ_;
                        else
                            controllMinZ_ = controllZ_;
                    }

                    G3D::Vector3 vertice(x_, y_, z_);
                    init.Path().push_back(vertice);
                }

                // Add last waypoint
                x_ = x;
                y_ = y;
                z_ = me->GetMap()->GetHeight(me->GetPhaseMask(), x_, y_, controllZ_, true);
                G3D::Vector3 last_vertice(x_, y_, z_);
                init.Path().push_back(last_vertice);
                init.SetWalk(false);
                init.SetUncompressed();
                init.Launch();
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(BAIN_SAY_AGGRO);
                events.ScheduleEvent(EVENT_CHASE_VICTIM, 0);
                events.ScheduleEvent(EVENT_PULVERIZE, 4000);
                events.ScheduleEvent(EVENT_THROW_TOTEM, urand(15000, 30000));
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(BAIN_SAY_KILL_PLAYER);
            }

            void BeforeDied(Unit* /*who*/)
            {
                ThreatContainer::StorageType const& threatList = me->getThreatManager().getThreatList();

                for (auto i = threatList.begin(); i != threatList.end(); ++i)
                    if (Player* player = ObjectAccessor::GetPlayer((*me), (*i)->getUnitGuid()))
                        if (player->GetQuestStatus(QUEST_ARCHIVAL_PURPOSES) == QUEST_STATUS_INCOMPLETE)
                            player->m_Events.AddEvent(new DelayEventCastSpell(player, 109287, me->GetGUID()), me->m_Events.CalculateTime(1000));
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(BAIN_SAY_DIED);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                exploitersChecker.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                exploitersChecker.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_PULVERIZE:
                            Talk(BAIN_EMOTE_PULVERIZE);
                            Talk(BAIN_SAY_PULVERIZE);
                            me->CastSpell((Unit*)NULL, 101625, false);
                            events.ScheduleEvent(EVENT_PULVERIZE, 40000);
                            break;
                        case EVENT_THROW_TOTEM:
                            me->StopMoving();
                            me->CastSpell((Unit*)NULL, 101613, false);
                            events.ScheduleEvent(EVENT_THROW_TOTEM, urand(15000, 30000));
                            break;
                        case EVENT_CHASE_VICTIM:
                            {
                                events.ScheduleEvent(EVENT_CHASE_VICTIM, 250);

                                if (!me->CanFreeMove())
                                    return;

                                if (Unit* target = me->GetVictim())
                                {
                                    if (me->IsWithinMeleeRange(target))
                                    {
                                        if (me->isMoving())
                                            me->StopMoving();

                                        return;
                                    }

                                    float sizefactor = me->GetMeleeReach();
                                    float dist = target->GetExactDist2d(m_x, m_y);

                                    if (dist > sizefactor || !me->isMoving())
                                    {
                                        float x, y;
                                        float angle = target->GetAngle(me);
                                        x = target->GetPositionX() + sizefactor * std::cos(angle);
                                        y = target->GetPositionY() + sizefactor * std::sin(angle);
                                        m_x = x;
                                        m_y = y;
                                        MovePointSmooth(x, y);
                                    }
                                }
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_baine_baines_totem : public CreatureScript
{
    public:
        npc_baine_baines_totem() : CreatureScript("npc_baine_baines_totem") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GeEndTimeAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_INSTALL = 1,
            };

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->CastSpell(me, 101594, false);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INSTALL), me->m_Events.CalculateTime(250));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_INSTALL)
                {
                    if (Creature* totem = me->SummonCreature(54433, *me, TEMPSUMMON_TIMED_DESPAWN, 25000))
                        totem->EnterVehicle(me, 0);

                    me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                }
            }

            void OnSpellClick(Unit* clicker, bool & /*result*/)
            {
                me->RemoveAllAuras();
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                clicker->CastSpell(clicker, 107837, false);
            }
        };
};

class spell_baine_dummy_selector : public SpellScriptLoader
{
    public:
        spell_baine_dummy_selector() : SpellScriptLoader("spell_baine_dummy_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* target = GetHitUnit();
                Unit* caster = GetCaster();

                if (target && caster)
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

class spell_baine_throw_totem_remove_aura : public SpellScriptLoader
{
    public:
        spell_baine_throw_totem_remove_aura() : SpellScriptLoader("spell_baine_throw_totem_remove_aura") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void Function(SpellEffIndex /*effIndex*/)
            {
                if (Unit* caster = GetCaster())
                {
                    caster->RemoveAura(107837);
                    caster->RemoveAura(101601);
                }
            }

            void Register()
            {
                OnEffectLaunch += SpellEffectFn(spell_script_impl::Function, EFFECT_0, SPELL_EFFECT_TRIGGER_MISSILE);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_baine_molten_axe : public SpellScriptLoader
{
    public:
        spell_baine_molten_axe() : SpellScriptLoader("spell_baine_molten_axe") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void HandleTick(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                    if (target->GetPositionZ() <= MAGMA_LEVEL_Z)
                        target->CastSpell(target, 101836, true);
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_baine_molten_axe_proc : public SpellScriptLoader
{
    public:
        spell_baine_molten_axe_proc() : SpellScriptLoader("spell_baine_molten_axe_proc") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void OnProc(AuraEffect const *, ProcEventInfo & /*eventInfo*/)
            {
                PreventDefaultAction();

                if (Unit* caster = GetCaster())
                    caster->CastSpell(caster->GetVictim(), GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, true);
            }

            void Register()
            {
                OnEffectProc += AuraEffectProcFn(aura_script_impl::OnProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
            }
        };

        AuraScript * GetAuraScript() const
        {
            return new aura_script_impl;
        }
};

class spell_baine_magma : public SpellScriptLoader
{
    public:
        spell_baine_magma() : SpellScriptLoader("spell_baine_magma") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void HandleAfterCast()
            {
                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, 101866, true);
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

void AddSC_boss_echo_of_baine()
{
    new boss_echo_of_baine();
    new npc_baine_baines_totem();

    new spell_baine_dummy_selector();
    new spell_baine_throw_totem_remove_aura();
    new spell_baine_molten_axe();
    new spell_baine_molten_axe_proc();
    new spell_baine_magma();
}

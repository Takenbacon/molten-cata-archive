#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellAuras.h"
#include "MoveSplineInit.h"
#include "MoveSpline.h"
#include "vortex_pinnacle.h"

enum eSpells
{
    SPELL_STORMS_EDGE_ERTAN_VISUAL                   = 86329,
    SPELL_STORMS_EDGE_ERTAN_PERIODIC_KNOCK_BACK      = 86310,
    SPELL_STORMS_EDGE_ERTAN_CHECK_PLAYER_POSITION    = 86284,
    SPELL_STORMS_EDGE_LIGHTNING                      = 86309,
    SPELL_ERTAN_LIGHTNING_BOLT                       = 86331,
    SPELL_STORMS_EDGE_VORTEX_PERIODIC_DAMAGE         = 86295,
    SPELL_LURK_SEARCH_VISUAL                         = 85294,
    SPELL_SUMMON_TEMPEST                             = 86340,
    SPELL_LURK                                       = 85467,
    SPELL_LURK_RESURRECT                             = 85281,
    SPELL_FEIGN_DEATH                                = 85267,
    SPELL_LURK_LIGHTNING_BOLT                        = 89105,
};

enum eCreatures
{
    NPC_ERTANS_VORTEX                                = 46007,
    NPC_LURKING_TEMPEST                              = 45704,
};

enum eData
{
    TYPE_POINT_REACHED                               = 7,
    TYPE_READY_AROUND                                = 8,
    TYPE_VORTEXT_AT_POSITION                         = 9,
    TYPE_CURRENT_POINT                               = 10,
};

enum eEvents
{
    EVENT_MOVE_TO_ERTAN                              = 1,
    EVENT_MOVE_AROUND                                = 2,
    EVENT_MOVE_AROUND_DONE                           = 7,
    EVENT_LIGHTNING_BOLT                             = 3,
    EVENT_SUMMON_LURKING_TEMPEST                     = 4,
};

enum eActions
{
    ACTION_MOVE_TO_ERTAN                             = 1,
    ACTION_MOVE_AROUND                               = 2,
    ACTION_START_MOVE                                = 3,
};

enum ePoints
{
    POINT_MOVE_TO_ERTAN                              = 777,
    POINT_MOVE_AROUND                                = 778,
};

enum eScriptTexts
{
    WARRNING_VORTEX_MOVE_TO_ERTAN                    = 0,
    ERTAN_YELL_ENTER_COMBAT                          = 1,
    ERTAN_YELL_KILLED_UNIT                           = 2,
    ERTAN_YELL_DIED                                  = 3,

    LURKING_TEMPEST_EMOTE_HIDE                       = 0,
};

const float VortexPos[32][2]=
{
    {-737.665344f, -13.453156f},{-740.787292f, -9.5845460f},{-743.094482f, -5.1812140f},{-744.498291f, -0.4123760f},
    {-744.944824f, 4.53870300f},{-744.416809f, 9.48175600f},{-742.934631f, 14.2268260f},{-740.555237f, 18.5915600f},
    {-737.369995f, 22.4082240f},{-733.501404f, 25.5301480f},{-729.098022f, 27.8373570f},{-724.329224f, 29.2411840f},
    {-719.378113f, 29.6876850f},{-714.435059f, 29.1596980f},{-709.690002f, 27.6775150f},{-705.325256f, 25.2980940f},
    {-701.508606f, 22.1128750f},{-698.386658f, 18.2442650f},{-696.079468f, 13.8409320f},{-694.675659f, 9.07209400f},
    {-694.229126f, 4.12101500f},{-694.757141f, -0.8220380f},{-696.239319f, -5.5671070f},{-698.618713f, -9.9318410f},
    {-701.803955f, -13.748506f},{-705.672546f, -16.870428f},{-710.075928f, -19.177637f},{-714.844727f, -20.581465f},
    {-719.795837f, -21.027964f},{-724.738892f, -20.499977f},{-729.483948f, -19.017794f},{-733.848694f, -16.638371f},
};

#define    FLOOR_Z    635.755981f

#define DATA_POINT_ID   1

class boss_grand_vizier_ertan : public CreatureScript
{
    public:
        boss_grand_vizier_ertan() : CreatureScript("boss_grand_vizier_ertan") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_GRAND_VIZIER_ERTAN) { }

            uint8 currentWP;
            uint8 vortexCount;
            bool checkMove;

            void InitializeAI()
            {
                SetCombatMovement(false);
                Reset();
            }

            void Reset()
            {
                _Reset();
                currentWP = 0;
                vortexCount = 0;
                checkMove = false;
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_CURRENT_POINT)
                    return currentWP;

                return 0;
            }

            void SetData(uint32 type, uint32 /*data*/)
            {
                switch (type)
                {
                    case TYPE_VORTEXT_AT_POSITION:
                        {
                            ++vortexCount;

                            if (vortexCount == 8)
                            {
                                vortexCount = 0;
                                me->RemoveAura(SPELL_STORMS_EDGE_ERTAN_VISUAL);
                                me->CastSpell(me, SPELL_STORMS_EDGE_ERTAN_PERIODIC_KNOCK_BACK, false);
                            }
                        }
                        break;
                    case TYPE_READY_AROUND:
                        {
                            ++vortexCount;

                            if (vortexCount == 8)
                            {
                                vortexCount = 0;
                                events.ScheduleEvent(EVENT_MOVE_AROUND_DONE, 250);
                            }
                        }
                        break;
                }
            }

            void EnterCombat(Unit* who)
            {
                _EnterCombat();
                Talk(ERTAN_YELL_ENTER_COMBAT);
                me->CastSpell(me, SPELL_STORMS_EDGE_VORTEX_PERIODIC_DAMAGE, true);
                me->CastSpell(who, SPELL_ERTAN_LIGHTNING_BOLT, false);

                for (int i = 0; i < 8; ++i)
                    if (Creature* vortex = me->SummonCreature(NPC_ERTANS_VORTEX, VortexPos[i * 4][0], VortexPos[i * 4][1], FLOOR_Z))
                        if (vortex->IsAIEnabled())
                            vortex->AI()->SetData(DATA_POINT_ID, i * 4);

                if (IsHeroic())
                    events.ScheduleEvent(EVENT_SUMMON_LURKING_TEMPEST, urand(25000, 30000));

                events.ScheduleEvent(EVENT_MOVE_TO_ERTAN, 30000);
                events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 1500);
            }

            void JustSummoned(Creature* summoned)
            {
                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                if (summoned->GetEntry() == NPC_LURKING_TEMPEST)
                    summoned->CastSpell(summoned, SPELL_LURK_SEARCH_VISUAL, false);

                summons.Summon(summoned);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(ERTAN_YELL_KILLED_UNIT);
            }

            void JustDied(Unit* /*Killer*/)
            {
                _JustDied();
                Talk(ERTAN_YELL_DIED);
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
                        case EVENT_SUMMON_LURKING_TEMPEST:
                            events.ScheduleEvent(EVENT_SUMMON_LURKING_TEMPEST, urand(15000, 45000));
                            me->CastSpell(me, SPELL_SUMMON_TEMPEST, false);
                            break;
                        case EVENT_LIGHTNING_BOLT:
                            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 1500);
                            me->CastSpell(me->GetVictim(), SPELL_ERTAN_LIGHTNING_BOLT, false);
                            break;
                        case EVENT_MOVE_TO_ERTAN:
                            {
                                Talk(WARRNING_VORTEX_MOVE_TO_ERTAN);
                                me->CastSpell(me, SPELL_STORMS_EDGE_ERTAN_VISUAL, false);
                                EntryCheckPredicate pred(NPC_ERTANS_VORTEX);
                                summons.DoAction(ACTION_MOVE_TO_ERTAN, pred);
                                events.ScheduleEvent(EVENT_MOVE_AROUND, 12000);
                            }
                            break;
                        case EVENT_MOVE_AROUND:
                            {
                                EntryCheckPredicate pred(NPC_ERTANS_VORTEX);
                                summons.DoAction(ACTION_MOVE_AROUND, pred);
                            }
                            break;
                        case EVENT_MOVE_AROUND_DONE:
                            {
                                events.ScheduleEvent(EVENT_MOVE_TO_ERTAN, me->HealthBelowPct(50) ? 15000: 30000);
                                EntryCheckPredicate pred(NPC_ERTANS_VORTEX);
                                summons.DoAction(ACTION_START_MOVE, pred);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_ertans_vortex : public CreatureScript
{
    public:
        npc_ertans_vortex() : CreatureScript("npc_ertans_vortex") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            InstanceScript* instance;
            G3D::Vector3 currWaypoint;
            G3D::Vector3 path[32];
            uint8 waypointId;

            void Reset()
            {
                waypointId = 0;
                currWaypoint = G3D::Vector3(0, 0, 0);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == DATA_POINT_ID)
                {
                    for (int i = 0; i < 32; ++i)
                    {
                        int j = i + data;

                        if (j >= 32)
                            j -= 32;

                        G3D::Vector3 vertice(VortexPos[j][0], VortexPos[j][1], FLOOR_Z);
                        path[i] = vertice;
                    }

                    StartMove(0);
                }
            }

            void StartMove(uint8 CurrPointId)
            {
                if (!me->IsStopped())
                    me->StopMoving();

                Movement::MoveSplineInit init(me);
                init.Path().push_back(currWaypoint);

                for (int i = 0; i < 32; ++i)
                {
                    int j = i + CurrPointId;

                    if (j >= 32)
                        j -= 32;

                    G3D::Vector3 vertice(path[j]);
                    init.Path().push_back(vertice);
                }

                init.SetCyclic();
                init.SetUncompressed();
                init.SetVelocity(5);
                init.Launch();
            }

            void MovementInform(uint32 type, uint32 id)
            {
                if (type != POINT_MOTION_TYPE || !instance)
                    return;

                switch (id)
                {
                    case POINT_MOVE_TO_ERTAN:
                        {
                            if (Creature* ertan = Unit::GetCreature(*me, instance->GetGuidData(DATA_GRAND_VIZIER_ERTAN)))
                                if (ertan->IsAIEnabled())
                                    ertan->AI()->SetData(TYPE_VORTEXT_AT_POSITION, 0);
                        }
                        break;
                    case POINT_MOVE_AROUND:
                        {
                            if (Creature* ertan = Unit::GetCreature(*me, instance->GetGuidData(DATA_GRAND_VIZIER_ERTAN)))
                                if (ertan->IsAIEnabled())
                                    ertan->AI()->SetData(TYPE_READY_AROUND, 0);
                        }
                        break;
                }
            }

            void DoAction(int32 action)
            {
                switch(action)
                {
                    case ACTION_MOVE_TO_ERTAN:
                        {
                            if (Creature* ertan = Unit::GetCreature(*me, instance->GetGuidData(DATA_GRAND_VIZIER_ERTAN)))
                            {
                                waypointId = (uint8)me->movespline->currentPathIdx() + 1;

                                if (waypointId >= 32)
                                    waypointId = 0;

                                float x, y, z;
                                me->GetPosition(x, y, z);
                                currWaypoint = G3D::Vector3(x, y, z);
                                me->GetNearPoint2D(x, y, me->GetDistance2d(ertan) - 2.0f, me->GetAngle(ertan));
                                me->GetMotionMaster()->MovePoint(POINT_MOVE_TO_ERTAN, x, y, z);
                            }
                        }
                        break;
                    case ACTION_MOVE_AROUND:
                        me->GetMotionMaster()->MovePoint(POINT_MOVE_AROUND, currWaypoint.x, currWaypoint.y, currWaypoint.z);
                        break;
                    case ACTION_START_MOVE:
                        StartMove(waypointId);
                        break;
                }
            }
        };
};

class npc_lurking_tempest : public CreatureScript
{
    public:
        npc_lurking_tempest() : CreatureScript("npc_lurking_tempest") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_WATCHER           = 1,
                EVENT_LIGHTNING_BOLT    = 2,
                EVENT_CLEAR_FEIGN_DEATH = 3,
                EVENT_EVADE             = 4,
            };

            EventMap events;
            bool isHide;

            void InitializeAI()
            {
                SetCombatMovement(false);
                Reset();
            }

            void Reset()
            {
                isHide = false;
                events.Reset();
                me->CastSpell(me, SPELL_LURK, false);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_WATCHER, 500);
                events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 1500);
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
                        case EVENT_WATCHER:
                            {
                                bool evade = true;
                                bool inFront = false;

                                ThreatContainer::StorageType const threatlist = me->getThreatManager().getThreatList();

                                for (ThreatContainer::StorageType::const_iterator i = threatlist.begin(); i != threatlist.end(); ++i)
                                {
                                    if (Player* player = ObjectAccessor::GetPlayer((*me), (*i)->getUnitGuid()))
                                    {
                                        if (me->GetDistance2d(player) < 45.f)
                                        {
                                            evade = false;

                                            if (player->isInFront(me))
                                            {
                                                inFront = true;
                                                break;
                                            }
                                        }
                                    }
                                }

                                if (!evade)
                                {
                                    if (inFront)
                                    {
                                        if (!isHide)
                                        {
                                            Talk(LURKING_TEMPEST_EMOTE_HIDE);
                                            isHide = true;
                                            me->SetReactState(REACT_PASSIVE);
                                            AttackStop();
                                            me->CastStop();
                                            me->RemoveAura(SPELL_LURK);
                                            me->RemoveAura(SPELL_LURK_RESURRECT);
                                            me->CastSpell(me, SPELL_FEIGN_DEATH, false);
                                            events.Reset();
                                        }
                                    }
                                    else
                                    {
                                        if (isHide)
                                        {
                                            isHide = false;
                                            me->SetReactState(REACT_AGGRESSIVE);
                                            me->CastSpell(me, SPELL_LURK_RESURRECT, false);
                                            me->CastSpell(me, SPELL_LURK, false);
                                            events.ScheduleEvent(EVENT_CLEAR_FEIGN_DEATH, 1000);
                                            events.ScheduleEvent(EVENT_WATCHER, 1500);
                                            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 2000);
                                            return;
                                        }
                                    }
                                }
                                else
                                {
                                    me->CastSpell(me, SPELL_LURK_RESURRECT, false);
                                    me->CastSpell(me, SPELL_LURK, false);
                                    events.Reset();
                                    events.ScheduleEvent(EVENT_EVADE, 1000);
                                    return;
                                }

                                events.ScheduleEvent(EVENT_WATCHER, 500);
                            }
                            break;
                        case EVENT_EVADE:
                            ScriptedAI::EnterEvadeMode();
                            break;
                        case EVENT_CLEAR_FEIGN_DEATH:
                            me->RemoveAura(SPELL_FEIGN_DEATH);
                            break;
                        case EVENT_LIGHTNING_BOLT:
                            me->CastSpell(me->GetVictim(), SPELL_LURK_LIGHTNING_BOLT, false);
                            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 1500);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_ertan_vortex_storms_edge_check_player : public SpellScriptLoader
{
    public:
        spell_ertan_vortex_storms_edge_check_player() : SpellScriptLoader("spell_ertan_vortex_storms_edge_check_player") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                if (Creature* vortex = target->FindNearestCreature(NPC_ERTANS_VORTEX, 30.0f))
                {
                    float dist, _dist;
                    dist = caster->GetExactDist2d(target);
                    _dist = caster->GetExactDist2d(vortex);

                    if (dist > _dist)
                        vortex->CastSpell(target, SPELL_STORMS_EDGE_LIGHTNING, false);
                }
                else target->Kill(target);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_grand_vizier_ertan()
{
    new boss_grand_vizier_ertan();
    new npc_ertans_vortex();
    new npc_lurking_tempest();

    new spell_ertan_vortex_storms_edge_check_player();
}

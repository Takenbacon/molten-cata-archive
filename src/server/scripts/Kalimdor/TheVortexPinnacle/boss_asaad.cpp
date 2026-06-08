#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "G3D/CollisionDetection.h"
#include "vortex_pinnacle.h"

enum Shared
{
    SPELL_GROUNDING_FIELD_VISUAL_BEAMS    = 87517,

    TYPE_VERTEX_ID                        = 1,
    DATA_TRIANGLE_ID                      = 2,
    DATA_PLAYER_ACHIEV                    = 3,

    TYPE_TRIANGLE_ID                      = 1,
};

struct TriangleCoord
{
    float x;
    float y;
};

const TriangleCoord Triangle[13][3]=
{
    {{-640.717f, 480.623f},{-627.049f, 486.917f},{-623.059f, 476.104f}},
    {{-633.771f, 490.976f},{-625.688f, 501.934f},{-620.226f, 490.892f}},
    {{-649.906f, 494.905f},{-643.214f, 503.953f},{-640.542f, 487.474f}},
    {{-637.839f, 516.186f},{-634.068f, 507.510f},{-650.894f, 509.323f}},
    {{-637.010f, 530.090f},{-632.167f, 521.153f},{-646.939f, 519.566f}},
    {{-628.512f, 516.988f},{-622.184f, 507.908f},{-633.148f, 499.762f}},
    {{-615.528f, 515.944f},{-609.410f, 504.675f},{-618.748f, 501.946f}},
    {{-600.986f, 522.576f},{-594.960f, 507.582f},{-605.094f, 509.141f}},
    {{-617.269f, 521.168f},{-606.750f, 530.002f},{-608.832f, 515.175f}},
    {{-604.839f, 485.186f},{-616.885f, 496.186f},{-606.833f, 500.078f}},
    {{-600.387f, 482.604f},{-602.899f, 497.245f},{-592.599f, 500.392f}},
    {{-622.946f, 483.113f},{-613.104f, 488.776f},{-606.915f, 477.097f}},
    {{-627.957f, 529.927f},{-616.997f, 530.564f},{-621.910f, 517.644f}},
};

#define GROUND_POS_Z    646.714f

class boss_asaad : public CreatureScript
{
    public:
        boss_asaad() : CreatureScript("boss_asaad") { }

        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_ASAAD) { }

        public:
            bool IsAchievementFailed(ObjectGuid guid)
            {
                GuidSet::const_iterator itr = failedPlayers.find(guid);
                return itr == failedPlayers.end();
            }

        private:

            enum eScriptTexts
            {
                EVENT_SOTS                            = 1,
                EVENT_DESPAWN_SOTS                    = 2,
                EVENT_CHAIN_LIGHTNING                 = 3,
                EVENT_SUMMON_SKYFALL_STAR             = 4,
                EVENT_STATIC_CLING                    = 5,

                EMOTE_SOTS                            = 0,
                YELL_START                            = 1,
                YELL_SOTS                             = 2,
                YELL_DIED                             = 3,
                YELL_KILL_PLAYER                      = 4,

                NPC_STORM_TARGET                      = 46387,
                NPC_UNSTABLE_GROUNDING_FIELD          = 46492,
                NPC_GROUNDING_FIELD                   = 47085,

                SPELL_STORM_RUNE_BEAM_C               = 86925,
                SPELL_STORM_RUNE_BEAM_A               = 86921,
                SPELL_STORM_RUNE_BEAM_B               = 86923,
                SPELL_SUPREMACY_OF_THE_STORM          = 87328,
                SPELL_STORM_RUNE_BEAM_AA              = 86981,
                SPELL_SUPREMACY_OF_THE_STORM_AURA     = 86930,
                SPELL_STATIC_CLING                    = 87618,
                SPELL_CHAIN_LIGHTNING                 = 87622,
                SPELL_SUMMON_SKYFALL_STAR             = 96260,
                SPELL_GROUNDING_FIELD                 = 87474,
                SPELL_UNSTABLE_GROUNDING_FIELD        = 86911,
            };

            GuidSet failedPlayers;
            ObjectGuid triangleGUID[13][3];
            ObjectGuid fieldGUID;
            uint8 currentTriangleId;

            void Reset()
            {
                _Reset();
                me->SetDisableGravity(false);
                me->SetCanFly(false);
                me->SetReactState(REACT_AGGRESSIVE);
                DespawnTriangle();
                fieldGUID.Clear();
                failedPlayers.clear();
            }

            void DespawnTriangle()
            {
                for (int i = 0; i < 13; ++i)
                {
                    for (int j = 0; j < 3; ++j)
                    {
                        if (Creature* vertex = Unit::GetCreature(*me, triangleGUID[i][j]))
                            vertex->DespawnOrUnsummon();

                        triangleGUID[i][j].Clear();
                    }
                }
            }

            void JustSummoned(Creature* summoned)
            {
                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            uint32 GetData(uint32 type) const
            {
                if (type == DATA_TRIANGLE_ID)
                    return currentTriangleId;

                return 0;
            }

            void ActivateVertex(uint8 vertexId)
            {
                uint8 prevVertexId = 0;
                uint8 nextVertexId = 0;
                uint32 beamSpellId = 0;

                switch (vertexId)
                {
                    case 0:
                        beamSpellId = SPELL_STORM_RUNE_BEAM_C;
                        prevVertexId = 2;
                        nextVertexId = 0;
                        break;
                    case 1:
                        beamSpellId = SPELL_STORM_RUNE_BEAM_A;
                        prevVertexId = 0;
                        nextVertexId = 2;
                        break;
                    case 2:
                        beamSpellId = SPELL_STORM_RUNE_BEAM_B;
                        prevVertexId = 1;
                        nextVertexId = 0;
                        break;
                }

                Creature* vertex1 = Unit::GetCreature(*me, triangleGUID[currentTriangleId][prevVertexId]);
                Creature* vertex2 = Unit::GetCreature(*me, triangleGUID[currentTriangleId][vertexId]);

                if (!(vertex1 && vertex2))
                    return;

                vertex1->CastSpell(vertex2, beamSpellId, true);

                if (nextVertexId == vertexId)
                {
                    float x, y, z;
                    x = (Triangle[currentTriangleId][0].x + Triangle[currentTriangleId][1].x + Triangle[currentTriangleId][2].x) / 3;
                    y = (Triangle[currentTriangleId][0].y + Triangle[currentTriangleId][1].y + Triangle[currentTriangleId][2].y) / 3;
                    z = GROUND_POS_Z + 5.0f;

                    if (Creature* field = me->SummonCreature(NPC_GROUNDING_FIELD, x, y, z))
                        field->CastSpell((Unit*)NULL, SPELL_GROUNDING_FIELD_VISUAL_BEAMS, false);

                    z += 2.5f;
                    me->SetDisableGravity(true);
                    me->SetCanFly(true);
                    me->CastSpell(x, y, z, SPELL_SUPREMACY_OF_THE_STORM, false);
                    me->CastSpell(me, SPELL_SUPREMACY_OF_THE_STORM_AURA, false);
                    events.RescheduleEvent(EVENT_CHAIN_LIGHTNING, urand(7000, 12000));
                    events.RescheduleEvent(EVENT_DESPAWN_SOTS, 6000);
                }
                else if (Creature* field = Unit::GetCreature(*me, fieldGUID))
                    field->CastSpell(vertex2, SPELL_STORM_RUNE_BEAM_AA, true);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_VERTEX_ID)
                    ActivateVertex(data);
            }

            void SetGUID(ObjectGuid guid, int32 type)
            {
                if (type == DATA_PLAYER_ACHIEV)
                    failedPlayers.insert(guid);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(YELL_KILL_PLAYER, victim->GetGUID());
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(YELL_START);
                events.ScheduleEvent(EVENT_SUMMON_SKYFALL_STAR, 3000);
                events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(5000, 10000));
                events.ScheduleEvent(EVENT_SOTS, urand(30000, 40000));

                for (int i = 0; i < 13; ++i)
                    for (int j = 0; j < 3; ++j)
                        if (Creature* vertex = me->SummonCreature(NPC_STORM_TARGET, Triangle[i][j].x, Triangle[i][j].y, GROUND_POS_Z))
                            triangleGUID[i][j] = vertex->GetGUID();
            }

            void JustDied(Unit* /*Killer*/)
            {
                _JustDied();
                Talk(YELL_DIED);
                DespawnTriangle();
                failedPlayers.clear();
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
                        case EVENT_STATIC_CLING:
                            me->CastSpell((Unit*)NULL, SPELL_STATIC_CLING, false);
                            break;
                        case EVENT_CHAIN_LIGHTNING:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f, true))
                                    me->CastSpell(target, SPELL_CHAIN_LIGHTNING, false);

                                if (IsHeroic())
                                    events.ScheduleEvent(EVENT_STATIC_CLING, 3500);

                                events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(10000, 15000));
                            }
                            break;
                        case EVENT_SUMMON_SKYFALL_STAR:
                            events.ScheduleEvent(EVENT_SUMMON_SKYFALL_STAR, urand(15000, 20000));
                            me->CastSpell(me, SPELL_SUMMON_SKYFALL_STAR, false);
                            break;
                        case EVENT_DESPAWN_SOTS:
                            {
                                for (int i = 0; i < 3; ++i)
                                    if (Creature* vertex = Unit::GetCreature(*me, triangleGUID[currentTriangleId][i]))
                                        vertex->RemoveAllAuras();

                                me->SetReactState(REACT_AGGRESSIVE);
                                me->SetDisableGravity(false);
                                me->SetCanFly(false);
                                me->GetMotionMaster()->MoveFall();
                                summons.DespawnAll();
                                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_GROUNDING_FIELD);
                                events.ScheduleEvent(EVENT_SOTS, urand(30000, 40000));
                            }
                            break;
                        case EVENT_SOTS:
                            {
                                Talk(EMOTE_SOTS);
                                Talk(YELL_SOTS);
                                me->SetReactState(REACT_PASSIVE);
                                AttackStop();

                                uint8 triangleId = urand(0, 12);

                                if (Creature* vertexA = Unit::GetCreature(*me, triangleGUID[triangleId][0]))
                                {
                                    currentTriangleId = triangleId;

                                    if (Creature* field = me->SummonCreature(NPC_UNSTABLE_GROUNDING_FIELD, Triangle[triangleId][0].x, Triangle[triangleId][0].y, GROUND_POS_Z))
                                    {
                                        fieldGUID = field->GetGUID();
                                        field->CastSpell(vertexA, SPELL_STORM_RUNE_BEAM_AA, true);
                                        me->CastSpell(field, SPELL_UNSTABLE_GROUNDING_FIELD, false);

                                        if (field->IsAIEnabled())
                                            field->GetAI()->SetData(TYPE_TRIANGLE_ID, currentTriangleId);
                                    }
                                }

                                events.ScheduleEvent(EVENT_DESPAWN_SOTS, 20000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_assad_storm_target : public CreatureScript
{
    public:
        npc_assad_storm_target() : CreatureScript("npc_assad_storm_target") { }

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
                EVENT_MOVE_TO_VERTEX      = 1,
            };

            EventMap events;
            uint8 triangleId;
            uint8 vertexId;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_TRIANGLE_ID)
                {
                    triangleId = data;
                    vertexId = 1;
                    float dist = me->GetExactDist2d(Triangle[triangleId][vertexId].x, Triangle[triangleId][vertexId].y);
                    float speed = dist / 5;
                    Movement::MoveSplineInit init(me);
                    init.MoveTo(Triangle[triangleId][vertexId].x, Triangle[triangleId][vertexId].y, GROUND_POS_Z);
                    init.SetVelocity(speed);
                    init.Launch();
                    events.ScheduleEvent(EVENT_MOVE_TO_VERTEX, me->GetSplineDuration());
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MOVE_TO_VERTEX:
                            {
                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    if (summoner->IsAIEnabled())
                                        summoner->GetAI()->SetData(TYPE_VERTEX_ID, vertexId);

                                switch (vertexId)
                                {
                                    case 1: vertexId = 2; break;
                                    case 2: vertexId = 0; break;
                                    case 0: return;
                                }

                                float dist = me->GetExactDist2d(Triangle[triangleId][vertexId].x, Triangle[triangleId][vertexId].y);
                                float speed = dist / 5;
                                Movement::MoveSplineInit init(me);
                                init.MoveTo(Triangle[triangleId][vertexId].x, Triangle[triangleId][vertexId].y, GROUND_POS_Z);
                                init.SetVelocity(speed);
                                init.Launch();
                                events.ScheduleEvent(EVENT_MOVE_TO_VERTEX, me->GetSplineDuration());
                            }
                            break;
                    }
                }
            }
        };
};

class spell_asaad_sots_damage : public SpellScriptLoader
{
    struct SotsCheck : public std::unary_function<WorldObject const *, bool>
    {
        explicit SotsCheck(G3D::Triangle const &triangle) : _triangle(triangle) { }

        bool operator()(WorldObject const * object) const
        {
            float x, y, z;
            object->GetPosition(x, y, z);
            G3D::Vector3 point(x, y, z);
            return G3D::CollisionDetection::isPointInsideTriangle(_triangle.vertex(0), _triangle.vertex(1), _triangle.vertex(2), _triangle.normal(), point);
        }

    private:
        G3D::Triangle _triangle;
    };

    public:
        spell_asaad_sots_damage() : SpellScriptLoader("spell_asaad_sots_damage") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    return;

                if (Unit* caster = GetCaster())
                {
                    if (!caster->IsAIEnabled())
                        return;

                    if (Creature* asaad = caster->ToCreature())
                    {
                        uint8 triagleId = asaad->AI()->GetData(DATA_TRIANGLE_ID);
                        G3D::Vector3 vertice0(Triangle[triagleId][0].x, Triangle[triagleId][0].y, GROUND_POS_Z);
                        G3D::Vector3 vertice1(Triangle[triagleId][1].x, Triangle[triagleId][1].y, GROUND_POS_Z);
                        G3D::Vector3 vertice2(Triangle[triagleId][2].x, Triangle[triagleId][2].y, GROUND_POS_Z);
                        G3D::Triangle triangle(vertice0, vertice1, vertice2);
                        targets.remove_if(SotsCheck(triangle));
                    }
                }
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_asaad_static_cling : public SpellScriptLoader
{
    struct JumpCheck : public std::unary_function<WorldObject const *, bool>
    {
        explicit JumpCheck() { }

        bool operator()(WorldObject * object) const
        {
            if (Unit* unit = object->ToUnit())
                return (unit->IsFalling() || unit->HasUnitState(UNIT_STATE_JUMPING));

            return false;
        }
    };

    public:
        spell_asaad_static_cling() : SpellScriptLoader("spell_asaad_static_cling") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                targets.remove_if(JumpCheck());
                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets.swap(sharedTargets);
            }

            void ExtraEffect(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();


                if (!(target && caster && caster->IsAIEnabled()))
                    return;

                caster->GetAI()->SetGUID(target->GetGUID(), DATA_PLAYER_ACHIEV);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_APPLY_AURA);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_asaad_supremacy_of_the_storm_visual : public SpellScriptLoader
{
    struct SupremacyCheck : public std::unary_function<WorldObject const *, bool>
    {
        explicit SupremacyCheck() { }

        bool operator()(WorldObject * object) const
        {
            if (Unit* target = object->ToUnit())
                return target->HasAura(SPELL_GROUNDING_FIELD_VISUAL_BEAMS);

            return true;
        }
    };

    public:
        spell_asaad_supremacy_of_the_storm_visual() : SpellScriptLoader("spell_asaad_supremacy_of_the_storm_visual") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove_if(SupremacyCheck());
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class achievement_asaad_no_static_at_all : public AchievementCriteriaScript
{
    public:
        achievement_asaad_no_static_at_all() : AchievementCriteriaScript("achievement_asaad_no_static_at_all") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* source, Unit* target)
        {
            if (!(source && target && target->IsAIEnabled()))
                return false;

            if (boss_asaad::creature_script_impl* asaadAI = CAST_AI(boss_asaad::creature_script_impl, target->GetAI()))
                return asaadAI->IsAchievementFailed(source->GetGUID());

            return false;
        }
};

void AddSC_boss_asaad()
{
    new boss_asaad();
    new npc_assad_storm_target();

    new spell_asaad_sots_damage();
    new spell_asaad_static_cling();
    new spell_asaad_supremacy_of_the_storm_visual();

    new achievement_asaad_no_static_at_all();
}

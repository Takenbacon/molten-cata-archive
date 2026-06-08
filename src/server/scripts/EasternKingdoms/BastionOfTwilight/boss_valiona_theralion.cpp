#include "bastion_of_twilight.h"
#include "CellVisitors.hpp"
#include "ScriptPCH.h"

enum Spells
{
    SPELL_TWILIGHT_SHIFT                = 85556,
    SPELL_TWILIGHT_SHIFT_PLAYER         = 86202,
    SPELL_SHARE_HEALTH_VALIONA          = 90345,
    SPELL_SHARE_HEALTH_THERALION        = 90346,
    SPELL_SPEED_BURST                   = 86077,
    SPELL_SUMMON_PORTAL                 = 86288,
    // Valiona
    SPELL_BLACKOUT                      = 86788,
    SPELL_DEEP_BREATH                   = 86059, // Script Eff
    SPELL_CONVECTIVE_FLAMES_SUMMON      = 86832, // Moving npc
    SPELL_DEVOURING_FLAMES              = 86840,
    SPELL_TWILIGHT_METEORITE            = 86013,
    SPELL_TWILIGHT_METEORITE_MARKER     = 88518,
    SPELL_TWILIGHT_FLAMES               = 86194,
    // Theralion
    SPELL_DAZZLING_DESTRUCTION_SUMMON   = 86380,
    SPELL_DAZZLING_DESTRUCTION_DUMMY    = 86408, // Targets Stalker - not triggered
    SPELL_DAZZLING_DESTRUCTION_MISSILE  = 86386,
    SPELL_ENGULFING_MAGIC               = 86607,
    SPELL_FABULOUS_FLAMES               = 86497, // Check Twilight Shift
    SPELL_TWILIGHT_BLAST                = 86369,
    SPELL_SHIFTING_REALITY              = 93055,
    SPELL_SHIFTING_REALITY_PHASE        = 93064,
    SPELL_TWILIGHT_SHIFT_PROC           = 93053
};

enum Entities
{
    NPC_VALIONA_TRIGGER         = 46147,
    NPC_DAZZLING_DESTRUCTION    = 46374,
    NPC_COLLAPSING_PORTAL       = 46301,
    NPC_CONVECTIVE_FLAMES       = 46588,
    NPC_TWILIGHT_SENTRY         = 50008,
    NPC_TWILIGHT_RIFT           = 50014
};

enum Misc
{
    POINT_BREATH,
    POINT_BREATH_TARGET,
    POINT_AIR_PHASE,
    POINT_LAND,

    EVENT_GROUP_GROUND          = 1,
    EVENT_GROUP_AIR,

    ACTION_THERALION_TAKEOFF    = 1,
    ACTION_THERALION_LAND,

    WMO_AREA_TWILIGHT_ENCLAVE   = 50984,

    PHASE_NORMAL                = 0x1,
    PHASE_TWILIGHT              = 0x10,
    PHASE_MASK_ALL              = PHASE_NORMAL | PHASE_TWILIGHT
};

enum BreathPos
{
    BREATH_POS_LEFT,
    BREATH_POS_MID,
    BREATH_POS_RIGHT,
    BREATH_POS_MAX
};

struct BreathBoundary
{
    float xMin;
    float xMax;
};

static const BreathBoundary BREATH_BOUNDARIES[BREATH_POS_MAX] =
{
    {-795.725464f, -754.973999f},
    {-745.089172f, -736.978577f},
    {-728.798035f, -685.444824f}
};

static const Position VALIONA_W[BREATH_POS_MAX] =
{
    {-759.226990f, -603.424011f, 851.034973f, 4.747290f}, // left
    {-740.937988f, -601.679016f, 851.031982f, 4.747290f},
    {-725.369995f, -600.206970f, 850.841980f, 4.747290f}
};

static const Position VALIONA_E[BREATH_POS_MAX] =
{
    {-757.414978f, -767.221008f, 849.921997f, 4.729840f}, // right
    {-740.481018f, -770.554016f, 851.146973f, 4.729840f},
    {-724.299988f, -769.867981f, 850.046997f, 4.729840f}
};

static const Position FLIGHT_POS = {-740.804016f, -683.642029f, 858.656006f, 0.0f};
static const Position stalkerPos = {-740.724f, -684.797f, 831.984f, 4.747f};

class boss_valiona : public CreatureScript
{
    enum
    {
        EVENT_BLACKOUT              = 1,
        EVENT_DEVOURING_FLAMES_PRECAST,
        EVENT_DEVOURING_FLAMES,
        EVENT_DEVOURING_FLAMES_RESTORE_TARGET,
        // Flying
        EVENT_TWILIGHT_METEORITE,
        EVENT_DEEP_BREATH,
        EVENT_BREATH_PREPARE,
        EVENT_TWILIGHT_FLAMES,
        EVENT_AIR_PHASE,
        EVENT_AIR_PHASE_END,
        EVENT_PLAYER_CHECK,

        SAY_INTRO_1                 = 0,
        SAY_INTRO_2,
        SAY_SLAY,
        SAY_DEATH,
        SAY_BREATH,
        EMOTE_BREATH,
        SAY_BLACKOUT,
        EMOTE_BLACKOUT
    };

    struct boss_valionaAI : public BossAI
    {
        boss_valionaAI(Creature* creature) : BossAI(creature, DATA_VALIONA) { }

        void Reset()
        {
            me->SetSpeed(MOVE_FLIGHT, 4.5f, true);
            breathCnt = 0;
            nextBreath = BREATH_POS_LEFT;
            me->SetReactState(REACT_AGGRESSIVE);
            //me->RemoveUnitMovementFlag(/*MOVEMENTFLAG_ONTRANSPORT |*/ MOVEMENTFLAG_DISABLE_GRAVITY);
            me->SetDisableGravity(false);
            SetCombatMovement(true);
            me->RemoveByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_GRIP, true);
            me->SetCanFly(false);
            instance->SetData(DATA_DOUBLE_DRAGON, DATA_RESET);
            //me->SetSpeed(MOVE_FLIGHT, 2.25f, true);
            me->SetTarget(ObjectGuid::Empty);
            for(uint8 i=0; i<3; ++i)
                breathOrder[i] = i;
            _Reset();
            RemoveSummons();
        }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(EVENT_AIR_PHASE, 100000);
            events.ScheduleEvent(EVENT_DEVOURING_FLAMES_PRECAST, 24000, EVENT_GROUP_GROUND);
            events.ScheduleEvent(EVENT_DEVOURING_FLAMES, 25000, EVENT_GROUP_GROUND);
            events.ScheduleEvent(EVENT_BLACKOUT, 10000, EVENT_GROUP_GROUND);
            events.ScheduleEvent(EVENT_PLAYER_CHECK, 5000);
            berserkTimer = 600000;
            DoCast(me, SPELL_SHARE_HEALTH_VALIONA);
            if (IsHeroic())
                DoCast(me, SPELL_TWILIGHT_SHIFT_PROC, true);

            if (Creature* stalker = me->SummonCreature(NPC_VALIONA_TRIGGER, stalkerPos))
            {
                stalkerGUID = stalker->GetGUID();
                stalker->SetPhaseMask(PHASE_TWILIGHT, true);
            }

            _EnterCombat();
        }

        void JustDied(Unit* /*killer*/)
        {
            Talk(SAY_DEATH);
            me->GetMotionMaster()->MoveFall(me->GetMap()->GetHeight(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), true, 30.0f));
            RemoveSummons();
            _JustDied();
        }

        void RemoveSummons()
        {
            std::list<Creature *> cList;
            me->GetCreatureListWithEntryInGrid(cList, NPC_TWILIGHT_SENTRY, 300.0f);
            if (cList.empty())
                return;
            for (std::list<Creature *>::const_iterator itr = cList.begin(); itr != cList.end(); ++itr)
                (*itr)->DealDamage(*itr, (*itr)->GetMaxHealth());
        }

        void KilledUnit(Unit* victim)
        {
            if (victim->GetTypeId() == TYPEID_PLAYER)
                Talk(SAY_SLAY);
        }

        void SpellHit(Unit* caster, const SpellInfo * spell)
        {
            if (spell->Id == SPELL_SHARE_HEALTH_THERALION && !me->IsInCombat())
                if (Unit* victim = caster->GetVictim())
                    AttackStart(victim);
        }

        void JustSummoned(Creature* summon)
        {
            if (summon->GetEntry() == NPC_CONVECTIVE_FLAMES)
            {
                me->SetFacingToObject(summon);
            }
            BossAI::JustSummoned(summon);
        }

        void EnterEvadeMode()
        {
            if (Creature * theralion = me->GetCreature(*me, instance->GetGuidData(NPC_THERALION)))
            {
                if (Unit* victim = theralion->GetVictim())
                    AttackStart(victim);
                else if (theralion->IsInCombat())
                    theralion->AI()->EnterEvadeMode();
            }
            BossAI::EnterEvadeMode();
        }

        void MovementInform(uint32 type, uint32 id)
        {
            if (type == POINT_MOTION_TYPE)
            {
                if (id == POINT_BREATH)
                {
                    events.ScheduleEvent(EVENT_DEEP_BREATH, 1000, EVENT_GROUP_AIR);
                    me->SetFacingTo(breathCnt%2 ? 1.646989f : 4.723450f);
                    Talk(EMOTE_BREATH);
                }
                else if (id == POINT_BREATH_TARGET/* && breathCnt < BREATH_POS_MAX*/)
                {
                    me->RemoveAurasDueToSpell(SPELL_SPEED_BURST);
                    //me->SetSpeed(MOVE_FLIGHT, 2.25f, true);
                    events.CancelEvent(EVENT_TWILIGHT_FLAMES);
                    events.ScheduleEvent(EVENT_BREATH_PREPARE, 1000, EVENT_GROUP_AIR);
                    ++breathCnt;
                }
            }
            else if (type == EFFECT_MOTION_TYPE)
                if (id == POINT_LAND)
                {
                    me->SetDisableGravity(false);
                    me->SetCanFly(false);
                }
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim() || !CheckInRoom())
                return;

            if (berserkTimer)
            {
                if (berserkTimer <= diff)
                {
                    if (Creature * theralion = me->GetCreature(*me, instance->GetGuidData(NPC_THERALION)))
                        theralion->CastSpell(theralion, SPELL_BERSERK, true);
                    DoCast(me, SPELL_BERSERK, true);
                    berserkTimer = 0;
                }else berserkTimer -= diff;
            }

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch(eventId)
                {
                    case EVENT_BLACKOUT:
                        Talk(SAY_BLACKOUT);
                        Talk(EMOTE_BLACKOUT);
                        DoCast(SELECT_TARGET_RANDOM, SPELL_BLACKOUT, true);
                        events.ScheduleEvent(EVENT_BLACKOUT, urand(40000, 45000), EVENT_GROUP_GROUND);
                        break;
                    case EVENT_DEVOURING_FLAMES_PRECAST:
                        me->SetReactState(REACT_PASSIVE);
                        me->GetMotionMaster()->Clear();
                        me->GetMotionMaster()->MoveIdle();
                        me->SetTarget(ObjectGuid::Empty);
                        DoCast(me, SPELL_CONVECTIVE_FLAMES_SUMMON, true);
                        break;
                    case EVENT_DEVOURING_FLAMES:
                        DoCast(me, SPELL_DEVOURING_FLAMES);
                        events.ScheduleEvent(EVENT_DEVOURING_FLAMES_RESTORE_TARGET, 8000);
                        events.ScheduleEvent(EVENT_DEVOURING_FLAMES_PRECAST, 39000, EVENT_GROUP_GROUND);
                        events.ScheduleEvent(EVENT_DEVOURING_FLAMES, 40000, EVENT_GROUP_GROUND);
                        break;
                    case EVENT_DEVOURING_FLAMES_RESTORE_TARGET:
                        me->SetReactState(REACT_AGGRESSIVE);
                        if(Unit* victim = me->GetVictim())
                        {
                            me->SetTarget(victim->GetGUID());
                            DoStartMovement(victim);
                        }
                        else
                            EnterEvadeMode();
                        break;
                    case EVENT_TWILIGHT_METEORITE:
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                        {
                            me->SetTarget(target->GetGUID());
                            DoCast(target, SPELL_TWILIGHT_METEORITE_MARKER, true);
                            DoCast(target, SPELL_TWILIGHT_METEORITE);
                        }
                        events.ScheduleEvent(EVENT_TWILIGHT_METEORITE, urand(10000, 12000), EVENT_GROUP_AIR);
                        break;
                    case EVENT_AIR_PHASE:
                        {
                            breathCnt = 0;
                            SetCombatMovement(false);
                            me->GetMotionMaster()->Clear();
                            me->GetMotionMaster()->MoveIdle();
                            me->SetDisableGravity(true);
                            me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                            me->SetCanFly(true);
                            me->SetReactState(REACT_PASSIVE);
                            me->SetTarget(ObjectGuid::Empty);

                            Movement::MoveSplineInit init(me);
                            init.MoveTo(FLIGHT_POS.GetPositionX(), FLIGHT_POS.GetPositionY(), FLIGHT_POS.GetPositionZ(), false, true);
                            init.SetAnimation(Movement::FlyToGround);
                            init.SetSmooth();
                            init.SetWalk(false);
                            init.SetFly();
                            init.Launch();

                            events.CancelEventGroup(EVENT_GROUP_GROUND);
                            //events.ScheduleEvent(EVENT_AIR_PHASE_END, 140000);
                            events.ScheduleEvent(EVENT_BREATH_PREPARE, 95000, EVENT_GROUP_AIR);
                            events.ScheduleEvent(EVENT_TWILIGHT_METEORITE, urand(5000, 10000), EVENT_GROUP_AIR);
                        }
                        break;
                    case EVENT_AIR_PHASE_END:
                        {
                            SetCombatMovement(true);
                            me->RemoveByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                            me->SetCanFly(false);
                            me->SetReactState(REACT_AGGRESSIVE);
                            Position pos = *me;
                            pos.m_positionZ = me->GetMap()->GetHeight(me->GetPhaseMask(), me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
                            me->GetMotionMaster()->MoveLand(POINT_LAND, pos);
                            if (Unit* victim = me->GetVictim())
                                me->SetTarget(victim->GetGUID());

                            events.CancelEventGroup(EVENT_GROUP_AIR);
                            events.ScheduleEvent(EVENT_AIR_PHASE, 100000);
                            events.ScheduleEvent(EVENT_DEVOURING_FLAMES, 25000, EVENT_GROUP_GROUND);
                            events.ScheduleEvent(EVENT_BLACKOUT, 10000, EVENT_GROUP_GROUND);
                        }
                        break;
                    case EVENT_BREATH_PREPARE:
                        if (!breathCnt)
                        {
                            Talk(SAY_BREATH);
                            std::random_shuffle(breathOrder, breathOrder + BREATH_POS_MAX);
                            me->SetTarget(ObjectGuid::Empty);
                            events.CancelEvent(EVENT_TWILIGHT_METEORITE);
                        }
                        if (breathCnt < BREATH_POS_MAX)
                        {
                            nextBreath = (BreathPos)breathOrder[breathCnt];
                            me->GetMotionMaster()->MovePoint(POINT_BREATH, breathCnt%2 ? VALIONA_E[nextBreath] : VALIONA_W[nextBreath]);
                        }
                        else
                            events.ScheduleEvent(EVENT_AIR_PHASE_END, 500);
                        break;
                    case EVENT_DEEP_BREATH:
                        DoCast(me, SPELL_SPEED_BURST, true);
                        me->GetMotionMaster()->MovePoint(POINT_BREATH_TARGET, breathCnt%2 ? VALIONA_W[nextBreath] : VALIONA_E[nextBreath]);
                        events.ScheduleEvent(EVENT_TWILIGHT_FLAMES, 0, EVENT_GROUP_AIR);
                        break;
                    case EVENT_TWILIGHT_FLAMES:
                        {
                            std::list<Creature*> cList;
                            me->GetCreatureListWithEntryInGrid(cList, NPC_VALIONA_TRIGGER, 30.0f);
                            for(std::list<Creature*>::const_iterator itr = cList.begin(); itr != cList.end(); ++itr)
                                if ((*itr)->GetPositionX() > BREATH_BOUNDARIES[nextBreath].xMin && (*itr)->GetPositionX() < BREATH_BOUNDARIES[nextBreath].xMax && !(*itr)->HasAura(SPELL_TWILIGHT_FLAMES))
                                    (*itr)->CastSpell(*itr, SPELL_TWILIGHT_FLAMES, true);
                            events.ScheduleEvent(EVENT_TWILIGHT_FLAMES, 500, EVENT_GROUP_AIR);
                        }
                    case EVENT_PLAYER_CHECK:
                        {
                            const Map::PlayerList &players = me->GetMap()->GetPlayers();
                            const uint32 totalCnt = me->GetMap()->GetPlayersCountExceptGMs();

                            uint32 inRoomCnt = totalCnt;

                            for(Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                            {
                                Player * player = itr->GetSource();
                                if(!player->IsGameMaster() && player->GetWMOAreaId() != WMO_AREA_TWILIGHT_ENCLAVE)
                                    --inRoomCnt;
                            }

                            if(totalCnt != inRoomCnt)
                                EnterEvadeMode();
                            else
                                events.ScheduleEvent(EVENT_PLAYER_CHECK, 5000);
                        }
                        break;
                    default:
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    private:
        uint8 breathCnt; // West(0), East(1), West(2)...
        uint8 breathOrder[BREATH_POS_MAX];
        BreathPos nextBreath;
        uint32 berserkTimer;
        ObjectGuid stalkerGUID;
    };

public:
    boss_valiona() : CreatureScript("boss_valiona") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new boss_valionaAI(creature);
    }
};

class boss_theralion : public CreatureScript
{
    enum
    {
        EVENT_ENGULFING_MAGIC       = 1,
        EVENT_FABULOUS_FLAMES,
        // Flying
        EVENT_DAZZLING_DESTRUCTION,
        EVENT_TWILIGHT_BLAST,
        EVENT_AIR_PHASE,
        EVENT_AIR_PHASE_END,
        EVENT_PLAYER_CHECK,

        SAY_INTRO_1                 = 0,
        SAY_INTRO_2,
        SAY_ENGULFING_MAGIC,
        EMOTE_ENGULFING_MAGIC,
        SAY_DEATH,
        SAY_DAZZLING_DESTRUCTION,
        EMOTE_DAZZLING_DESTRUCTION,
        SAY_SLAY,

        NPC_FABULOUS_FLAMES         = 46448
    };

    struct boss_theralionAI : public ScriptedAI
    {
        boss_theralionAI(Creature* creature) : ScriptedAI(creature), summons(me) { }

        void Reset()
        {
            me->SetReactState(REACT_AGGRESSIVE);
            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_GRIP, true);
            me->RemoveByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
            me->SetDisableGravity(true);
            me->SetCanFly(false);
            SetCombatMovement(true);
            me->SetSpeed(MOVE_FLIGHT, 2.25f, true);
            me->SetTarget(ObjectGuid::Empty);
            destructionCnt = 0;
            events.Reset();
        }

        void EnterCombat(Unit* /*who*/)
        {
            DoZoneInCombat();
            DoCast(me, SPELL_SHARE_HEALTH_THERALION);
            events.ScheduleEvent(EVENT_AIR_PHASE, 0);
            events.ScheduleEvent(EVENT_PLAYER_CHECK, 5000);
            if (IsHeroic())
                DoCast(me, SPELL_TWILIGHT_SHIFT_PROC, true);
        }

        void JustDied(Unit* /*killer*/)
        {
            Talk(SAY_DEATH);
        }

        void KilledUnit(Unit* /*victim*/)
        {
            Talk(SAY_SLAY);
        }

        void SpellHitTarget(Unit* victim, const SpellInfo * spell)
        {
            if (spell->Id == SPELL_DAZZLING_DESTRUCTION_DUMMY)
                DoCast(victim, SPELL_DAZZLING_DESTRUCTION_MISSILE, true);
        }

        void SpellHit(Unit* caster, const SpellInfo * spell)
        {
            if (spell->Id == SPELL_SHARE_HEALTH_VALIONA && !me->IsInCombat())
                if (Unit* victim = caster->GetVictim())
                    AttackStart(victim);
        }

        void EnterEvadeMode()
        {
            if (InstanceScript * instance = me->GetInstanceScript())
                if (Creature * valiona = me->GetCreature(*me, instance->GetGuidData(NPC_VALIONA)))
                    if (Unit * victim = valiona->GetVictim())
                        AttackStart(victim);
            ScriptedAI::EnterEvadeMode();
            summons.DespawnAll();
        }

        void MovementInform(uint32 type, uint32 id)
        {
            if (type == EFFECT_MOTION_TYPE)
                if (id == POINT_LAND)
                {
                    me->SetDisableGravity(false);
                    me->SetCanFly(false);
                }
        }

        void JustSummoned(Creature* creature)
        {
            if (creature->GetEntry() == NPC_FABULOUS_FLAMES)
            {
                creature->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, 0.0f);
                creature->SetFloatValue(UNIT_FIELD_COMBATREACH, 0.0f);
            }
            summons.Summon(creature);
        }

        void SummonedCreatureDespawn(Creature* summon)
        {
            summons.Despawn(summon);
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
                    case EVENT_AIR_PHASE:
                        {
                            destructionCnt = 0;
                            SetCombatMovement(false);
                            me->GetMotionMaster()->Clear();
                            me->GetMotionMaster()->MoveIdle();
                            me->SetDisableGravity(true);
                            me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                            me->SetCanFly(true);
                            me->SetReactState(REACT_PASSIVE);
                            me->SetTarget(ObjectGuid::Empty);

                            Movement::MoveSplineInit init(me);
                            init.MoveTo(FLIGHT_POS.GetPositionX(), FLIGHT_POS.GetPositionY(), FLIGHT_POS.GetPositionZ(), false, true);
                            init.SetAnimation(Movement::FlyToGround);
                            init.SetSmooth();
                            init.SetWalk(false);
                            init.SetFly();
                            init.Launch();

                            //me->GetMotionMaster()->MovePoint(POINT_AIR_PHASE, FLIGHT_POS);
                            events.CancelEventGroup(EVENT_GROUP_GROUND);
                            events.ScheduleEvent(EVENT_AIR_PHASE_END, 98000);
                            events.ScheduleEvent(EVENT_DAZZLING_DESTRUCTION, 85000);
                            events.ScheduleEvent(EVENT_TWILIGHT_BLAST, urand(8000, 10000));
                        }
                        break;
                    case EVENT_AIR_PHASE_END:
                        {
                            SetCombatMovement(true);
                            //me->SetDisableGravity(false);
                            me->RemoveByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                            me->SetCanFly(false);
                            me->SetReactState(REACT_AGGRESSIVE);
                            Position pos = *me;
                            pos.m_positionZ = me->GetMap()->GetHeight(me->GetPhaseMask(), me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
                            me->GetMotionMaster()->Clear();
                            me->GetMotionMaster()->MoveLand(POINT_LAND, pos);

                            events.CancelEventGroup(EVENT_GROUP_AIR);
                            events.ScheduleEvent(EVENT_AIR_PHASE, 142000);
                            events.ScheduleEvent(EVENT_ENGULFING_MAGIC, urand(8000, 10000), EVENT_GROUP_GROUND);
                            events.ScheduleEvent(EVENT_FABULOUS_FLAMES, urand(10000, 12000), EVENT_GROUP_GROUND);
                        }
                        break;
                    case EVENT_ENGULFING_MAGIC:
                        Talk(SAY_ENGULFING_MAGIC);
                        Talk(EMOTE_ENGULFING_MAGIC);
                        DoCast(me, SPELL_ENGULFING_MAGIC, true);
                        events.ScheduleEvent(EVENT_ENGULFING_MAGIC, urand(15000, 18000), EVENT_GROUP_GROUND);
                        break;
                    case EVENT_FABULOUS_FLAMES:
                        DoCast(SELECT_TARGET_RANDOM, SPELL_FABULOUS_FLAMES, true, 0, 0.0f, true, -SPELL_TWILIGHT_SHIFT_PLAYER);
                        events.ScheduleEvent(EVENT_FABULOUS_FLAMES, urand(13000, 16000), EVENT_GROUP_GROUND);
                        break;
                    case EVENT_DAZZLING_DESTRUCTION:
                        summons.DespawnEntry(NPC_DAZZLING_DESTRUCTION);
                        if (!destructionCnt)
                            Talk(SAY_DAZZLING_DESTRUCTION);
                        if (destructionCnt < 3)
                        {
                            Talk(EMOTE_DAZZLING_DESTRUCTION);
                            DoCast(me, SPELL_DAZZLING_DESTRUCTION_SUMMON, true);
                            DoCast(me, SPELL_DAZZLING_DESTRUCTION_DUMMY);
                            events.ScheduleEvent(EVENT_DAZZLING_DESTRUCTION, 4500, EVENT_GROUP_AIR);
                            ++destructionCnt;
                        }
                        break;
                    case EVENT_TWILIGHT_BLAST:
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM))
                        {
                            me->SetTarget(target->GetGUID());
                            DoCast(target, SPELL_TWILIGHT_BLAST);
                        }
                        events.ScheduleEvent(EVENT_TWILIGHT_BLAST, urand(2000, 4000), EVENT_GROUP_AIR);
                        break;
                    case EVENT_PLAYER_CHECK:
                        {
                            const Map::PlayerList &players = me->GetMap()->GetPlayers();
                            const uint32 totalCnt = me->GetMap()->GetPlayersCountExceptGMs();

                            uint32 inRoomCnt = totalCnt;

                            for(Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                            {
                                Player * player = itr->GetSource();
                                if(!player->IsGameMaster() && player->GetWMOAreaId() != WMO_AREA_TWILIGHT_ENCLAVE)
                                    --inRoomCnt;
                            }

                            if(totalCnt != inRoomCnt)
                                EnterEvadeMode();
                            else
                                events.ScheduleEvent(EVENT_PLAYER_CHECK, 5000);
                        }
                        break;
                    default:
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    private:
        EventMap events;
        uint8 destructionCnt;
        SummonList summons;
    };

public:
    boss_theralion() : CreatureScript("boss_theralion") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new boss_theralionAI(creature);
    }
};

class npc_unstable_twilight : public CreatureScript
{
    enum
    {
        SPELL_UNSTABLE_TWILIGHT_DUMMY       = 86301,
        SPELL_UNSTABLE_TWILIGHT_DMG         = 86305
    };

    struct npc_unstable_twilightAI : public ScriptedAI
    {
        npc_unstable_twilightAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            me->SetFloatValue(UNIT_FIELD_HOVERHEIGHT, 2.0f);
            me->SetHover(true);
            me->GetMotionMaster()->MoveRandom(5.0f);
            me->SetReactState(REACT_PASSIVE);
        }

        void SpellHitTarget(Unit* /*victim*/, const SpellInfo * spell)
        {
            if (spell->Id == SPELL_UNSTABLE_TWILIGHT_DUMMY)
            {
                DoCast(me, SPELL_UNSTABLE_TWILIGHT_DMG, true);
                me->RemoveAllAuras();
                me->DespawnOrUnsummon(500);
            }
        }

        void UpdateAI(uint32 /*diff*/) { }
    };

public:
    npc_unstable_twilight() : CreatureScript("npc_unstable_twilight") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_unstable_twilightAI(creature);
    }
};

class npc_twilight_fiend : public CreatureScript
{
    struct npc_twilight_fiendAI : public ScriptedAI
    {
        npc_twilight_fiendAI(Creature* creature) : ScriptedAI(creature) { }

        void JustDied(Unit* /*killer*/)
        {
            if (InstanceScript * instance = me->GetInstanceScript())
                instance->SetData(DATA_DOUBLE_DRAGON, DATA_ACCUMULATE);
        }
    };

public:
    npc_twilight_fiend() : CreatureScript("npc_twilight_fiend") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_twilight_fiendAI(creature);
    }
};

class npc_valiona_center_trigger : public CreatureScript
{
    enum
    {
        NPC_TWILIGHT_FIEND          = 49864
    };

    class AllCreaturesOfEntryInSegment
    {
    public:
        AllCreaturesOfEntryInSegment(const WorldObject* object, uint32 entry, float minRange, float maxRange) : m_pObject(object), m_uiEntry(entry), _minRange(minRange), _maxRange(maxRange) { }
        bool operator() (Unit* unit)
        {
            if (unit->GetEntry() == m_uiEntry && !m_pObject->IsWithinDist(unit, _minRange, false) && m_pObject->IsWithinDist(unit, _maxRange, false))
                return true;

            return false;
        }

    private:
        const WorldObject* m_pObject;
        uint32 m_uiEntry;
        float _minRange, _maxRange;
    };

    class AngleOrderPred
    {
        public:
            AngleOrderPred(WorldObject const* pRefObj) : m_refObj(pRefObj) { }
            bool operator()(WorldObject const* pLeft, WorldObject const* pRight) const
            {
                return m_refObj->GetAngle(pLeft) < m_refObj->GetAngle(pRight);
            }
        private:
            WorldObject const* m_refObj;
    };

    struct npc_valiona_center_triggerAI : public ScriptedAI
    {
        enum
        {
            SPELL_TWILIGHT_FIEND_PERIODIC       = 94150,
            SPELL_TWILIGHT_SENTRY_PERIODIC      = 93029,
            SPELL_TWILIGHT_ZONE                 = 86210,
            NPC_UNSTABLE_TWILIGHT               = 46304
        };

        npc_valiona_center_triggerAI(Creature* creature) : ScriptedAI(creature)
        {
            portalTimer = 0;
            summonTimer = 0;
            first = true;
            canSummon = false;
            valiona = NULL;
        }

        void Reset()
        {
            me->SetReactState(REACT_PASSIVE);
        }

        void IsSummonedBy(Unit* /*summoner*/)
        {
            DoCast(me, SPELL_TWILIGHT_ZONE, true);
            DoCast(me, SPELL_TWILIGHT_FIEND_PERIODIC, true);
            if (IsHeroic())
                DoCast(me, SPELL_TWILIGHT_SENTRY_PERIODIC, true);
            portalTimer = 5000;

            canSummon = true;
            summonTimer= 500;

            bool summon = false;
            CellCoord pair(Trinity::ComputeCellCoord(me->GetPositionX(), me->GetPositionY()));
            Cell cell(pair);
            cell.SetNoCreate();
            for (int i = 0; i < 100; i += 10)
            {
                std::list<Creature*> cList;
                AllCreaturesOfEntryInSegment check(me, NPC_VALIONA_TRIGGER, float(i), float(i + 10));
                Trinity::CreatureListSearcher<AllCreaturesOfEntryInSegment> searcher(me, cList, check);

                Trinity::VisitCell(cell, pair, Trinity::makeGridVisitor(searcher), *me->GetMap(), *me, float(i + 10));

                for (std::list<Creature*>::const_iterator itr = cList.begin(); itr != cList.end(); ++itr)
                {
                    if (summon)
                        (*itr)->AI()->DoAction(1);
                    summon = !summon;
                }
            }
        }

        void DoAction(int32 /*action*/)
        {
            if (first && !canSummon)
            {
                canSummon = true;
                summonTimer= 500;
            }

            first = false;
        }

        void JustSummoned(Creature* creature)
        {
            creature->SetPhaseMask(PHASE_TWILIGHT, true);

            if (Creature * valiona = me->GetCreature(*me, me->GetInstanceScript()->GetGuidData(NPC_VALIONA)))
                valiona->AI()->JustSummoned(creature);

            if (creature->GetEntry() == NPC_COLLAPSING_PORTAL)
                if (Creature* target = creature->FindNearestCreature(me->GetEntry(), 20.0f))
                    creature->AddThreat(target, 1.0f);
        }

        void SummonedCreatureDies(Creature* creature, Unit* /*killer*/)
        {
            if (creature->GetEntry() == NPC_UNSTABLE_TWILIGHT)
                summonTimer = urand(5000, 10000);
        }

        void UpdateAI(uint32 diff)
        {
            if (portalTimer)
            {
                if (portalTimer <= diff)
                {
                    DoCast(me, SPELL_SUMMON_PORTAL, true);
                    portalTimer = 25000;
                }else portalTimer -= diff;
            }

            if (summonTimer)
            {
                if (summonTimer <= diff)
                {
                    if (canSummon)
                        me->SummonCreature(NPC_UNSTABLE_TWILIGHT, *me);
                    summonTimer = 0;
                    first = false;
                }else summonTimer -= diff;
            }
        }

    private:
        Creature* valiona;
        uint32 portalTimer;
        uint32 summonTimer;
        bool canSummon;
        bool first;
    };

public:
    npc_valiona_center_trigger() : CreatureScript("npc_valiona_center_trigger") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_valiona_center_triggerAI(creature);
    }
};

class spell_devouring_flames_valiona : public SpellScriptLoader
{
    class spell_devouring_flames_valiona_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_devouring_flames_valiona_SpellScript)

        void HandleScript(SpellEffIndex /*effIndex*/)
        {
            Unit* target = GetHitUnit();
            Unit* caster = GetCaster();
            if (!target || !caster)
                return;

            float dist = 1.0f - caster->GetDistance(target) / 100.0f;
            SetHitDamage(int32(GetHitDamage() * dist));
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_devouring_flames_valiona_SpellScript::HandleScript, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };
public:
    spell_devouring_flames_valiona() : SpellScriptLoader("spell_devouring_flames_valiona") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_devouring_flames_valiona_SpellScript();
    }
};

class spell_twilight_shift_proc : public SpellScriptLoader
{
    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl)

        void RecalculateHook(AuraEffect const* aurEff, int32& /*amount*/, bool& /*canBeRecalculated*/)
        {
            Unit* target = GetUnitOwner();
            if (!target)
                return;

            if (aurEff->GetBase()->GetStackAmount() >= 5)
            {
                target->CastSpell(target, SPELL_SHIFTING_REALITY, true);
                target->CastSpell(target, SPELL_SHIFTING_REALITY_PHASE, true);
                target->RemoveAurasDueToSpell(aurEff->GetId());
            }
        }
        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(aura_impl::RecalculateHook, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };
public:
    spell_twilight_shift_proc() : SpellScriptLoader("spell_twilight_shift_proc") { }

    AuraScript* GetAuraScript() const
    {
        return new aura_impl();
    }
};

class spell_dazzling_destruction : public SpellScriptLoader
{
    enum
    {
        SPELL_DAZZLING_DESTRUCTION_KILL         = 93063
    };

    class spell_impl : public SpellScript
    {
        class PhaseFilter
        {
        public:
            bool operator()(WorldObject* target) const
            {
                return target->GetTypeId() == TYPEID_PLAYER && (target->GetPhaseMask() & 16);
            }
        };

        PrepareSpellScript(spell_impl);

        void FilterTargets(WorldObjectList& targets)
        {
            targets.remove_if(PhaseFilter());
        }

        void OnHit(SpellEffIndex /*effIndex*/)
        {
            Unit* caster = GetCaster();
            Unit* target = GetHitUnit();
            if (!caster || !target)
                return;

            target->CastSpell(target, SPELL_DAZZLING_DESTRUCTION_KILL, true);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_impl::OnHit, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        }
    };

public:
    spell_dazzling_destruction() : SpellScriptLoader("spell_dazzling_destruction") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_impl();
    }
};

class spell_dazzling_destruction_kill : public SpellScriptLoader
{
    class spell_impl : public SpellScript
    {
        class PhaseFilter
        {
        public:
            bool operator()(WorldObject* target) const
            {
                return !(target->GetPhaseMask() & 16);
            }
        };

        PrepareSpellScript(spell_impl);

        void FilterTargets(WorldObjectList& targets)
        {
            targets.remove_if(PhaseFilter());
        }

        void Register() override
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        }
    };

public:
    spell_dazzling_destruction_kill() : SpellScriptLoader("spell_dazzling_destruction_kill") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_impl();
    }
};

class npc_twilight_sentry : public CreatureScript
{
    enum
    {
        SPELL_SUMMON_RIFT       = 93017
    };

    struct npc_twilight_sentryAI : public ScriptedAI
    {
        npc_twilight_sentryAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
            riftGUID.Clear();
        }

        void IsSummonedBy(Unit *)
        {
            DoCast(me, SPELL_SUMMON_RIFT, false);
        }

        void JustDied(Unit *)
        {
            if (Creature* rift = me->GetCreature(*me, riftGUID))
                rift->DespawnOrUnsummon();
        }

        void JustSummoned(Creature* summon)
        {
            riftGUID = summon->GetGUID();
            summon->SetPhaseMask(PHASE_NORMAL, true);

            if (Creature * valiona = me->GetCreature(*me, me->GetInstanceScript()->GetGuidData(NPC_VALIONA)))
                valiona->AI()->JustSummoned(summon);
        }
    private:
        ObjectGuid riftGUID;
    };

public:
    npc_twilight_sentry() : CreatureScript("npc_twilight_sentry") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_twilight_sentryAI(creature);
    }
};

class PhaseFilter
{
    const SpellInfo * _spell;
public:
    PhaseFilter(const SpellInfo * spell) : _spell(spell) { }
    bool operator()(WorldObject* target) const
    {
        if (target->GetPhaseMask() & 16)
            TC_LOG_FATAL("misc", "Valiona: Normal only Spell %u (%s), skipped target %s", _spell->Id, _spell->SpellName, target->GetName().c_str());
        return target->GetPhaseMask() & 16;
    }
};

class spell_valiona_normal_only_type_1 : public SpellScriptLoader
{
    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void FilterTargets(WorldObjectList& targets)
        {
            targets.remove_if(PhaseFilter(GetSpellInfo()));
        }

        void Register() override
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        }
    };

public:
    spell_valiona_normal_only_type_1() : SpellScriptLoader("spell_valiona_normal_only_type_1") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_impl();
    }
};

class spell_valiona_normal_only_type_2 : public SpellScriptLoader
{
    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void FilterTargets(WorldObjectList& targets)
        {
            targets.remove_if(PhaseFilter(GetSpellInfo()));
        }

        void Register() override
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::FilterTargets, EFFECT_2, TARGET_UNIT_SRC_AREA_ENEMY);
        }
    };

public:
    spell_valiona_normal_only_type_2() : SpellScriptLoader("spell_valiona_normal_only_type_2") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_impl();
    }
};

class spell_valiona_normal_only_type_3 : public SpellScriptLoader
{
    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void FilterTargets(WorldObjectList& targets)
        {
            targets.remove_if(PhaseFilter(GetSpellInfo()));
        }

        void Register() override
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::FilterTargets, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::FilterTargets, EFFECT_2, TARGET_UNIT_SRC_AREA_ENEMY);
        }
    };

public:
    spell_valiona_normal_only_type_3() : SpellScriptLoader("spell_valiona_normal_only_type_3") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_impl();
    }
};

class spell_valiona_twilight_only : public SpellScriptLoader
{
    class spell_impl : public SpellScript
    {
        class PhaseFilterT
        {
            const SpellInfo * _spell;
        public:
            PhaseFilterT(const SpellInfo * spell) : _spell(spell) { }
            bool operator()(WorldObject* target) const
            {
                if (target->GetPhaseMask() & 1)
                    TC_LOG_FATAL("misc", "Valiona: Twilight only Spell %u (%s), skipped target %s", _spell->Id, _spell->SpellName, target->GetName().c_str());
                return target->GetPhaseMask() & 1;
            }
        };

        PrepareSpellScript(spell_impl);

        void FilterTargets(WorldObjectList& targets)
        {
            targets.remove_if(PhaseFilterT(GetSpellInfo()));
        }

        void Register() override
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        }
    };

public:
    spell_valiona_twilight_only() : SpellScriptLoader("spell_valiona_twilight_only") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_impl();
    }
};

void AddSC_boss_valiona_theralion()
{
    new boss_valiona();
    new boss_theralion();
    new npc_unstable_twilight();
    new npc_twilight_fiend();
    new spell_devouring_flames_valiona();
    new npc_valiona_center_trigger();
    new spell_twilight_shift_proc();
    new spell_dazzling_destruction();
    new spell_dazzling_destruction_kill();
    new npc_twilight_sentry();
    new spell_valiona_normal_only_type_1();
    new spell_valiona_normal_only_type_2();
    new spell_valiona_normal_only_type_3();
    new spell_valiona_twilight_only();
}

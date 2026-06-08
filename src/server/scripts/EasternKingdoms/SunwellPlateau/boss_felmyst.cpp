/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "MoveSplineInit.h"
#include "sunwell_plateau.h"

enum Yells
{
    YELL_BIRTH                                    = 0,
    YELL_KILL                                     = 1,
    YELL_BREATH                                   = 2,
    YELL_TAKEOFF                                  = 3,
    YELL_BERSERK                                  = 4,
    YELL_DEATH                                    = 5,
  //YELL_KALECGOS                                 = 6, Not used. After felmyst's death spawned and say this
    YELL_DEEPBREATH                               = 7,

    //Aura
    AURA_SUNWELL_RADIANCE                         = 45769,
    AURA_NOXIOUS_FUMES                            = 47002,

    //Land phase
    SPELL_CLEAVE                                  = 19983,
    SPELL_CORROSION                               = 45866,
    SPELL_GAS_NOVA                                = 45855,
    SPELL_ENCAPSULATE_CHANNEL                     = 45661,
    SPELL_ENCAPSULATE_EFFECT                      = 45665,
    // SPELL_ENCAPSULATE_AOE                         = 45662,

    //Flight phase
    SPELL_VAPOR_SELECT                            = 45391,   // fel to player, force cast 45392, 50000y selete target
    SPELL_VAPOR_SUMMON                            = 45392,   // player summon vapor, radius around caster, 5y,
    SPELL_VAPOR_FORCE                             = 45388,   // vapor to fel, force cast 45389
    SPELL_VAPOR_CHANNEL                           = 45389,   // fel to vapor, green beam channel
    SPELL_VAPOR_TRIGGER                           = 45411,   // linked to 45389, vapor to self, trigger 45410 and 46931
    SPELL_VAPOR_DAMAGE                            = 46931,   // vapor damage, 4000
    SPELL_TRAIL_SUMMON                            = 45410,   // vapor summon trail
    SPELL_TRAIL_TRIGGER                           = 45399,   // trail to self, trigger 45402
    SPELL_TRAIL_DAMAGE                            = 45402,   // trail damage, 2000 + 2000 dot
    SPELL_DEAD_SUMMON                             = 45400,   // summon blazing dead, 5min
    SPELL_DEAD_PASSIVE                            = 45415,
    SPELL_FOG_BREATH                              = 45495,   // fel to self, speed burst
    SPELL_FOG_TRIGGER                             = 45582,   // fog to self, trigger 45782
    SPELL_FOG_FORCE                               = 45782,   // fog to player, force cast 45714
    SPELL_FOG_INFORM                              = 45714,   // player let fel cast 45717, script effect
    SPELL_FOG_CHARM                               = 45717,   // fel to player
    SPELL_FOG_CHARM2                              = 45726,   // link to 45717

    SPELL_TRANSFORM_TRIGGER                       = 44885,   // madrigosa to self, trigger 46350
    SPELL_TRANSFORM_VISUAL                        = 46350,   // 46411stun?
    SPELL_TRANSFORM_FELMYST                       = 45068,   // become fel
    SPELL_FELMYST_SUMMON                          = 45069,

    //Other
    SPELL_BERSERK                                 = 45078,
    SPELL_CLOUD_VISUAL                            = 45212,
    SPELL_CLOUD_SUMMON                            = 45884,
};

enum PhaseFelmyst
{
    PHASE_NONE,
    PHASE_GROUND,
    PHASE_FLIGHT,
};

enum EventFelmyst
{
    EVENT_NONE,
    EVENT_INTRO_FLIGHT,
    EVENT_ATTACK_RAID,
    EVENT_GAS_NOVA,
    EVENT_ENCAPSULATE,
    EVENT_CORROSION,
    EVENT_PHASE_SWITCH,
    EVENT_ASCEND,
    EVENT_DEMONIC_VAPOR,
    EVENT_POSITION_BREATH,
    EVENT_START_BREATH,
    EVENT_INITIALIZE_BREATH,
    EVENT_CLEAVE
};

enum iAction : int32
{
    ACTION_START_INTRO,
    ACTION_START_SPLINEFLIGHT,
    ACTION_LIFT_OFF,
    ACTION_MOVE_FLIGHT
};

enum eLanes : uint8
{
    LANE_TOP,
    LANE_MIDDLE,
    LANE_BOTTOM
};

static const Position aFelmystIntroFlightPos = { 1489.443f, 652.0656f, 44.65125f };

static const float aFelmystFlightPos[21][3] =
{
    { 1469.842f, 617.6385f, 43.10904f },
    { 1457.057f, 601.483f, 45.94235f },
    { 1441.812f, 579.3153f, 47.88678f },
    { 1436.958f, 553.7235f, 48.13685f },
    { 1445.199f, 530.0166f, 47.60915f },
    { 1466.545f, 511.7406f, 46.94242f },
    { 1495.123f, 512.1063f, 47.05638f },
    { 1508.432f, 531.7451f, 46.67483f },
    { 1511.305f, 556.9556f, 46.87133f },
    { 1507.677f, 580.3293f, 47.01016f },
    { 1497.413f, 601.9794f, 47.37127f },
    { 1479.373f, 624.2075f, 47.28791f },
    { 1467.832f, 637.9189f, 46.56567f },
    { 1449.877f, 658.8798f, 46.03787f },
    { 1442.151f, 681.6245f, 45.26012f },
    { 1438.888f, 713.9516f, 44.95452f },
    { 1452.218f, 737.7316f, 44.23236f },
    { 1476.132f, 743.0824f, 43.84342f },
    { 1498.357f, 726.6184f, 43.84344f },
    { 1503.419f, 693.7859f, 44.26011f },
    { 1496.346f, 664.36f, 43.03789f },
};

static Position const aFelmystLandPos[2] = 
{
    { 1481.203f, 637.4641f, 21.692646f, 5.117549f },
    { 1495.809f, 553.8616f, 25.693512f, 1.693213f } // right
};

static Position const aFelmystLanes[3][2] =
{
    {
        { 1494.760f, 705.0000f, 50.083302f },
        { 1492.819f, 515.6680f, 50.083302f },
    },

    {
        { 1469.939f, 704.2390f, 50.083302f },
        { 1467.219f, 516.3189f, 50.083302f },
    },

    {
        { 1446.540f, 702.5700f, 50.083302f },
        { 1441.640f, 520.5200f, 50.083302f }
    } 
};

class FelmystBreathPredicate
{
public:
    FelmystBreathPredicate(uint8 _breath_lane) : breath_lane(_breath_lane) { }

    bool operator()(Creature* pTrigger) const
    {
        switch (breath_lane)
        {
        case LANE_TOP:
            return pTrigger->GetPositionX() < 1489.32f;
        case LANE_MIDDLE:
            return (pTrigger->GetPositionX() > 1500.44f || pTrigger->GetPositionX() < 1464.57f);
        case LANE_BOTTOM:
            return pTrigger->GetPositionX() > 1484.05f;
            break;
        }
        return true;
    }

private:
    uint8 breath_lane;
};

class FelmystLane
{
private:
    Position leftPos;
    Position rightPos;
    uint8 laneNumber;

public:
    FelmystLane(Position _leftPos, Position _rightPos, uint8 _laneNumber) : leftPos(_leftPos), rightPos(_rightPos), laneNumber(_laneNumber) {}

    Position GetStartPos(bool m_bLeft) const { return (m_bLeft ? leftPos : rightPos); }
    Position GetEndPos(bool m_bLeft) const { return (m_bLeft ? rightPos : leftPos); }
    uint8 GetLaneNumber() const { return laneNumber; }
};

class DeepBreathEvent : public BasicEvent
{
private:
    float m_fOri;
    Creature* me;

public:
    DeepBreathEvent(Creature* _me, float ori) : me(_me), m_fOri(ori), BasicEvent() { }

    bool Execute(uint64, uint32) override
    {
        me->SetOrientation(m_fOri);
        me->SetFacingTo(m_fOri);

        if (me->IsAIEnabled())
            me->AI()->Talk(YELL_DEEPBREATH, ObjectGuid::Empty, false, 200.f);

        return true;
    }
};

class CorruptionFogEvent : public BasicEvent
{
private:
    Creature* me;

public:
    CorruptionFogEvent(Creature* _me) : me(_me), BasicEvent() { }

    bool Execute(uint64, uint32) override
    {
        me->AddAura(SPELL_FOG_TRIGGER, me);
        return true;
    }
};

// (MovementMonsterSpline) (MovementSpline) [0] Points: X: 1447.152 Y: 703.3127 Z: 50.3547 - > (MovementMonsterSpline) (MovementSpline) [0] Points: X: 1441.67 Y: 521.5215 Z: 50.08482
// trigger middle strafe 45622 -> 23472
// (MovementMonsterSpline) (MovementSpline) FaceDirection: 4.747295
// Speed: 60


// 45495
// Trigger top strafe 45586
// trigger bottom strafe 45623

// 1468.576 Y: 729.3137 Z: 59.85481
// (MovementMonsterSpline) (MovementSpline) FaceDirection: 4.590216
class boss_felmyst : public CreatureScript
{
    public:
        boss_felmyst() : CreatureScript("boss_felmyst") { }

        class ai_impl : public BossAI
        {
        public:
            ai_impl(Creature* creature) : BossAI(creature, DATA_FELMYST), m_uiPhase(PHASE_GROUND), m_vaporCount(0), m_bLeft(false) {}

            void Reset() override
            {
                _Reset();

                me->SetReactState(REACT_DEFENSIVE);
                me->AddAura(SPELL_TRANSFORM_FELMYST, me);
                me->SetFloatValue(UNIT_FIELD_COMBATREACH, 12.f);
                me->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, 10.f);

                if (instance->GetData(DATA_FELMYST_INTRO) == DONE)
                    DoAction(ACTION_START_SPLINEFLIGHT);
                else
                {
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                    me->SetStandState(UNIT_STAND_STATE_SLEEP);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_INTRO), me->m_Events.CalculateTime(5000));
                    
                    instance->SetData(DATA_FELMYST_INTRO, DONE);
                }

                m_uiPhase = PHASE_GROUND;
                m_vaporCount = 0;

                me->SetSpeed(MOVE_WALK, 1.76f, true);

                DespawnSkellies();
                ClearFog();
            }

            void JustDied(Unit*) override
            {
                _JustDied();

                Talk(YELL_DEATH);
                DespawnSkellies();
                ClearFog();

                if (Creature* pKalec = me->SummonCreature(24844, aKalecWps[0]))
                {
                    pKalec->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    pKalec->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                }
            }

            void EnterCombat(Unit*)
            {
                _EnterCombat();

                me->SetReactState(REACT_PASSIVE);
                me->StopMoving();
                me->AttackStop();
                me->GetMotionMaster()->MoveSplinePoint(aFelmystLandPos[GetLandPosition()], 20.3f, false, true);
                me->AddAura(AURA_NOXIOUS_FUMES, me);

                events.ScheduleEvent(EVENT_INTRO_FLIGHT, me->GetSplineDuration() + 1000);
            }

            void AttackStart(Unit* pWho) override
            {
                if (!me->HasAura(AURA_NOXIOUS_FUMES))
                    AttackStartNoMove(pWho);
                else
                    BossAI::AttackStart(pWho);
            }

            void ScheduleEvents()
            {
                events.ScheduleEvent(EVENT_CLEAVE, 6000 + rand32() % 6000);
                events.ScheduleEvent(EVENT_GAS_NOVA, 10000);
                events.ScheduleEvent(EVENT_CORROSION, 10000 + rand32() % 10000);
                events.ScheduleEvent(EVENT_PHASE_SWITCH, 60000 + rand32() % 10000);
                events.ScheduleEvent(EVENT_ENCAPSULATE, 20000 + rand32() % 5000);
            }

            void PhaseSwitch()
            {
                if (m_uiPhase == PHASE_GROUND)
                {
                    Talk(YELL_TAKEOFF);
                    me->AttackStop();
                    me->StopMoving();
                    me->SetReactState(REACT_PASSIVE);
                    me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_HOVER);
                    me->SetDisableGravity(true);
                    me->SetWalk(false);
                    me->SetCanFly(true);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_LIFTOFF);

                    m_uiPhase = PHASE_FLIGHT;

                    events.Reset();
                    events.ScheduleEvent(EVENT_ASCEND, 2500);
                }
                else
                {
                    me->GetMotionMaster()->MoveSplinePoint(aFelmystLandPos[GetLandPosition()], 16.f, false, true);

                    events.Reset();
                    events.ScheduleEvent(EVENT_INTRO_FLIGHT, me->GetSplineDuration() + 1000);

                    m_vaporCount = 0;
                    m_uiPhase = PHASE_GROUND;
                }
            }
            
            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (m_uiPhase == PHASE_FLIGHT)
                    if (damage >= me->GetHealth())
                    {
                        me->SetHealth(1);
                        damage = 0;
                    }
            }

            void Ascend()
            {
                float x = me->GetPositionX() + 6.f * cos(me->GetOrientation());
                float y = me->GetPositionY() + 6.f * sin(me->GetOrientation());

                me->GetMotionMaster()->MoveSplinePoint(x, y, 55.24434f, 20.f, true, true);
                events.ScheduleEvent(EVENT_DEMONIC_VAPOR, me->GetSplineDuration() + 800);
                events.ScheduleEvent(EVENT_INITIALIZE_BREATH, 23000 + events.GetTimeUntilEvent(EVENT_DEMONIC_VAPOR));
            }

            void SpellHitTarget(Unit*, const SpellInfo* pSpell) override
            {
                if (pSpell->Id == SPELL_CORROSION)
                    Talk(YELL_BREATH);
            }

            void DoMeleeAttackIfReady() override
            {
                if (m_uiPhase == PHASE_GROUND)
                    UnitAI::DoMeleeAttackIfReady();
            }

            void ExecuteEvent(uint32 evId) override
            {
                switch (evId)
                {
                case EVENT_CLEAVE:
                    DoCastVictim(SPELL_CLEAVE);
                    events.ScheduleEvent(EVENT_CLEAVE, 6000 + rand32() % 6000);
                    break;
                case EVENT_CORROSION:
                    DoCastVictim(SPELL_CORROSION);
                    events.ScheduleEvent(EVENT_CORROSION, 20000 + rand32() % 10000);
                    break;
                case EVENT_ENCAPSULATE:
                    if (Unit* pTarget = SelectTarget(SELECT_TARGET_RANDOM, 0, 0, true))
                        DoCast(pTarget, SPELL_ENCAPSULATE_CHANNEL);
                    events.ScheduleEvent(EVENT_ENCAPSULATE, 7000 + 15000 + rand32() % 5000);
                    break;
                case EVENT_GAS_NOVA:
                    DoCast(SPELL_GAS_NOVA);
                    events.ScheduleEvent(EVENT_GAS_NOVA, 30000);
                    break;
                case EVENT_INTRO_FLIGHT:
                    me->HandleEmoteCommand(EMOTE_ONESHOT_LAND);
                    me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, 0);
                    me->SetDisableGravity(false);
                    me->SetCanFly(false);
                    me->SetWalk(true);
                    me->SendMovementUpdate();
                    events.ScheduleEvent(EVENT_ATTACK_RAID, 3500);
                    break;
                case EVENT_ATTACK_RAID:
                    me->SetReactState(REACT_AGGRESSIVE);
                    
                    if (Unit* pUnit = me->SelectVictim())
                        DoStartMovement(pUnit);
                    else if (Unit* pUnit = SelectTarget(SELECT_TARGET_RANDOM, 0))
                        AttackStart(pUnit);
                    else
                    {
                        std::list<Player*> lPlayers;
                        GetPlayerListInGrid(lPlayers, me, 100.f);

                        if (lPlayers.empty())
                        {
                            EnterEvadeMode();
                            return;
                        }

                        for (Player* pPlayer : lPlayers)
                            AttackStart(pPlayer);
                    }

                    ScheduleEvents();
                    break;
                case EVENT_PHASE_SWITCH:
                    PhaseSwitch();
                    break;
                case EVENT_ASCEND:
                    Ascend();
                    break;
                case EVENT_DEMONIC_VAPOR:
                    if (!m_vaporCount)
                        events.ScheduleEvent(EVENT_DEMONIC_VAPOR, 11000);
                    DoCast(me, SPELL_VAPOR_SELECT, true);
                    DoCast(SPELL_VAPOR_CHANNEL);
                    ++m_vaporCount;
                    break;
                case EVENT_POSITION_BREATH:
                    MoveToBreathPos();
                    break;
                case EVENT_INITIALIZE_BREATH:
                    PrepareBreathPhase();
                    break;
                case EVENT_START_BREATH:
                    LaunchBreath();
                    break;
                }
            }
           
            void DoAction(int32 iAction) override
            {
                switch (iAction)
                {
                case ACTION_START_SPLINEFLIGHT:
                    {
                        me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_HOVER);
                        me->SetDisableGravity(true);
                        me->SetWalk(false);
                        me->SetCanFly(true);

                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC);
                        me->GetMotionMaster()->MoveSplinePath(1, true, true, 20.f, true, true, true);
                    }
                    break;
                case ACTION_START_INTRO:
                    me->SetStandState(UNIT_STAND_STATE_STAND);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_LIFT_OFF), me->m_Events.CalculateTime(2000));
                    break;
                case ACTION_LIFT_OFF:
                    me->HandleEmoteCommand(EMOTE_ONESHOT_LIFTOFF);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_FLIGHT), me->m_Events.CalculateTime(1800));
                    Talk(YELL_BIRTH);
                    break;
                case ACTION_MOVE_FLIGHT:
                    me->SetDisableGravity(true);
                    me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_HOVER);
                    me->GetMotionMaster()->MoveSplinePoint(aFelmystFlightPos[0][0], aFelmystFlightPos[0][1], aFelmystFlightPos[0][2], 25.f, false, true);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_SPLINEFLIGHT), me->m_Events.CalculateTime(me->GetSplineDuration() + 500));
                    break;
                }
            }

        private:
            uint32 m_uiPhase;
            uint8 m_vaporCount;

            bool m_bLeft;

            std::vector<FelmystLane*> m_vLaneVector;
            FelmystLane* currentLane;

            void DespawnSkellies()
            {
                std::list<Creature*> l;
                GetCreatureListWithEntryInGrid(l, me, 25268, 300.f);

                for (Creature* pCreature : l)
                    pCreature->DespawnOrUnsummon();
            }

            uint8 GetLandPosition() const
            {
                return me->GetExactDist(&aFelmystLandPos[0]) > me->GetExactDist(&aFelmystLandPos[1]) ? 1 : 0;
            }

            uint64 GetBreathTriggerTime(Creature* pTarget) const
            {
                return me->GetExactDist2d(pTarget) * 20;
            }

            void LaunchBreath()
            {
                std::list<Creature*> m_lTriggers;
                GetCreatureListWithEntryInGrid(m_lTriggers, me, 23472, 200.f);

                m_lTriggers.remove_if(FelmystBreathPredicate(currentLane->GetLaneNumber()));

                for (Creature* pCreature : m_lTriggers)
                    pCreature->m_Events.AddEvent(new CorruptionFogEvent(pCreature), pCreature->m_Events.CalculateTime(GetBreathTriggerTime(pCreature)), true, DEFAULT_BASIC_EVENT_ID);

                if (Aura* pAura = me->AddAura(SPELL_FOG_BREATH, me))
                {
                    me->GetMotionMaster()->MoveSplinePoint(currentLane->GetEndPos(m_bLeft), 44.f, true, true);
                    int32 m_splineDuration = me->GetSplineDuration();

                    pAura->SetDuration(m_splineDuration + 500);

                    if (m_vLaneVector.empty())
                    {
                        events.ScheduleEvent(EVENT_PHASE_SWITCH, m_splineDuration + 4000);
                        return;
                    }

                    m_bLeft = !m_bLeft;
                    events.ScheduleEvent(EVENT_POSITION_BREATH, m_splineDuration + 8000);
                }
            }

            void PrepareBreathPhase()
            {
                m_vLaneVector.clear();

                for (int i = 0; i < 3; ++i)
                {
                    FelmystLane* lane = new FelmystLane(aFelmystLanes[i][0], aFelmystLanes[i][1], i);
                    m_vLaneVector.push_back(lane);
                }

                m_bLeft = roll_chance_i(50);

                MoveToBreathPos();
            }

            void MoveToBreathPos()
            {
                //Problem
                ASSERT(!m_vLaneVector.empty());

                std::vector<FelmystLane*>::const_iterator itr = m_vLaneVector.cbegin();
                std::advance(itr, urand(0, m_vLaneVector.size() - 1));
                currentLane = *itr;

                me->GetMotionMaster()->MoveSplinePoint(currentLane->GetStartPos(m_bLeft), 25.f, true, true);
                int32 m_splineDuration = me->GetSplineDuration();

                events.ScheduleEvent(EVENT_START_BREATH, m_splineDuration + 5000);
                me->m_Events.AddEvent(new DeepBreathEvent(me, GetFacingOri()), me->m_Events.CalculateTime(m_splineDuration + 1000));

                for (std::vector<FelmystLane*>::iterator itr = m_vLaneVector.begin(); itr != m_vLaneVector.end();)
                {
                    if ((*itr)->GetLaneNumber() == currentLane->GetLaneNumber())
                    {
                        itr = m_vLaneVector.erase(itr);
                        break;
                    }
                    else
                        ++itr;
                }
            }

            float GetFacingOri() const { return (float)M_PI_2 + (m_bLeft ? M_PI : 0.f); };

            void ClearFog()
            {
                Map::PlayerList const& lPlayers = me->GetMap()->GetPlayers();

                for (Map::PlayerList::const_iterator itr = lPlayers.begin(); itr != lPlayers.end(); ++itr)
                {
                    if (Player* pPlayer = itr->GetSource())
                    {
                        if (pPlayer->HasAura(SPELL_FOG_CHARM))
                            me->Kill(pPlayer, false);
                    }
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetSunwellPlateauAI<ai_impl>(creature);
        }
};

class npc_felmyst_vapor : public CreatureScript
{
public:
    npc_felmyst_vapor() : CreatureScript("npc_felmyst_vapor") {}

    class ai_impl : public ScriptedAI
    {
    public:
        ai_impl(Creature* pCreature) : ScriptedAI(pCreature) {}

        void Reset() override
        {
            m_summonerGuid = GetTargetGuid();
            me->SetReactState(REACT_PASSIVE);

            events.ScheduleEvent(EVENT_ASCEND, 800);

            DoCast((Unit*)NULL, SPELL_VAPOR_FORCE, true);
        }

        void JustSummoned(Creature* pSummoned) override
        {
            if (Creature* pSummoner = ObjectAccessor::GetCreature(*me, me->ToTempSummon()->GetSummonerGUID()))
                if (pSummoner->IsAIEnabled())
                    pSummoner->AI()->JustSummoned(pSummoned);
        }

        ObjectGuid GetTargetGuid() const
        {
            ObjectGuid unitGuid = ObjectGuid::Empty;

            if (Unit* pSummoner = ObjectAccessor::GetCreature(*me, me->ToTempSummon()->GetSummonerGUID()))
            {
                ThreatContainer::StorageType const &tList = pSummoner->getThreatManager().getThreatList();
                float m_fDist = 100.f;

                for (auto pRef : tList)
                {
                    if (Player* pTarget = ObjectAccessor::GetPlayer(*me, pRef->getUnitGuid()))
                    {
                        float nD = pTarget->GetExactDist(me);
                        if (nD < m_fDist)
                        {
                            m_fDist = nD;
                            unitGuid = pRef->getUnitGuid();
                        }
                    }
                }
            }

            return unitGuid;
        }

        void Move()
        {
            if (Unit* pTarget = ObjectAccessor::GetUnit(*me, m_summonerGuid))
            {
                float m_fAngle = me->GetAngle(pTarget);
                float m_dist = me->GetExactDist(pTarget);

                float x = me->GetPositionX() + (m_dist + 3.f) * cos(m_fAngle);
                float y = me->GetPositionY() + (m_dist + 3.f) * sin(m_fAngle);
                float z = me->GetMap()->GetHeight(x, y, me->GetPositionZ());

                me->GetMotionMaster()->MoveSplinePoint(x, y, z, 6.4f);
            }
            
            events.ScheduleEvent(EVENT_ASCEND, 800);
        }

        void UpdateAI(uint32 uiDiff) override
        {
            events.Update(uiDiff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_ASCEND:
                    Move();
                    break;
                }
            }
        }

    private:
        ObjectGuid m_summonerGuid;
        EventMap events;
    };

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return GetSunwellPlateauAI<ai_impl>(pCreature);
    }
};

class spell_demonic_vapor : public SpellScriptLoader
{
public:
    spell_demonic_vapor() : SpellScriptLoader("spell_demonic_vapor") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void HandleOnCast()
        {
            if (Unit* pCaster = GetCaster())
            {
                for (int i = 0; i < (1 + roll_chance_i(25) ? 1 : 0); ++i)
                    pCaster->CastSpell((Unit*)NULL, SPELL_DEAD_SUMMON, true);
            }
        }

        void Register() override
        {
            OnCast += SpellCastFn(spell_impl::HandleOnCast);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

class spell_demonic_vapor_trail : public SpellScriptLoader
{
public:
    spell_demonic_vapor_trail() : SpellScriptLoader("spell_demonic_vapor_trail") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        bool m_bDone;

        bool Load() override
        {
            m_bDone = false;
            return true;
        }

        void HandleEffectHitTarget(SpellEffIndex)
        {
            if (m_bDone)
                return;

            if (GetHitUnit())
                if (Unit* pCaster = GetCaster())
                    pCaster->CastSpell(pCaster, SPELL_DEAD_SUMMON, true);

            m_bDone = true;
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleEffectHitTarget, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

class spell_fog_of_corruption : public SpellScriptLoader
{
public:
    spell_fog_of_corruption() : SpellScriptLoader("spell_fog_of_corruption") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void HandleEffectHitTarget(SpellEffIndex effIdx)
        {
            Unit* pCaster = GetCaster();
            Unit* pTarget = GetHitUnit();

            if (pCaster && pTarget)
            {
                pTarget->CastSpell(pCaster, SPELL_FOG_CHARM, true);
                pTarget->AddAura(SPELL_FOG_CHARM2, pCaster);
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleEffectHitTarget, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

class spell_open_brutallus_door : public SpellScriptLoader
{
public:
    spell_open_brutallus_door() : SpellScriptLoader("spell_open_brutallus_door") {}

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void SelectTargets(WorldObjectList& targets)
        {
            targets.remove_if([](WorldObject* target) -> bool
            {
                return target->GetPositionY() > 522.f;
            });
        }

        void HandleEffectHitTarget(SpellEffIndex)
        {
            if (Unit* pUnit = GetHitUnit())
            {
                if (InstanceScript* instance = pUnit->GetInstanceScript())
                    instance->HandleGameObject(instance->GetGuidData(GO_FIRE_BARRIER), true);
            }
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::SelectTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleEffectHitTarget, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

void AddSC_boss_felmyst()
{
    new boss_felmyst();

    new npc_felmyst_vapor();

    new spell_demonic_vapor_trail();
    new spell_fog_of_corruption();
    new spell_open_brutallus_door();
    new spell_demonic_vapor();
}

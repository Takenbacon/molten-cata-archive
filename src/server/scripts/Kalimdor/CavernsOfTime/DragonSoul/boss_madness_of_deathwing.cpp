#include "dragon_soul.h"
#include "CreatureTextMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "Vehicle.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "ObjectVisitors.hpp"

enum
{
    SPELL_FACE_LEFT                 = 106509,
    SPELL_FACE_MID_LEFT             = 106510,
    SPELL_FACE_MID_RIGHT            = 106511,
    SPELL_FACE_RIGHT                = 106512,

    NPC_WING_TENTACLE               = 56168,
    NPC_ARM_TENTACLE_L              = 56167,
    NPC_ARM_TENTACLE_R              = 56846,
    NPC_TAIL_TENTACLE               = 56844,
    NPC_ENCOUNTER_KALECGOS          = 56101,
    NPC_ENCOUNTER_YSERA             = 56100,
    NPC_ENCOUNTER_NOZDORMU          = 56102,
    NPC_ENCOUNTER_ALEXSTRASZA       = 56099,
    NPC_ENCOUNTER_THRALL            = 56103,
    NPC_OUTRO_KALECGOS              = 58210,
    NPC_OUTRO_YSERA                 = 58209,
    NPC_OUTRO_NOZDORMU              = 58208,
    NPC_OUTRO_ALEXSTRASZA           = 58207,
    NPC_OUTRO_THRALL                = 58232,
	NPC_OUTRO_AGGRA                 = 58211,

    TYPE_ASSAULT_PLATFORM_ID        = 100,
    TYPE_NOZDORMU_STATE             = 101,
    TYPE_LIMB_ID                    = 102,
    TYPE_SUMMON_HEMORRHAGE_ID       = 103,
    TYPE_BLOOD_STATE_ENERGY         = 104,
    TYPE_SUMMON_CORRUPTION_ID       = 105,
    TYPE_DIED_LIMB_ID               = 106,
    TYPE_TRIGGER_CONCENTRATION_ID   = 107,
    TYPE_BLISTERING_TENTACLES_ID    = 108,
    TYPE_CAUTERIZE_PHASE_TWO_ID     = 109,
    TYPE_CHROMATIC_CHAMPION_ID      = 110,
    TYPE_CONGEALING_BLOOD           = 111,
    TYPE_PLATFORM_STATE             = 200,

    TYPE_KALECGOS                   = 0,
    TYPE_YSERA                      = 1,
    TYPE_NOZDORMU                   = 2,
    TYPE_ALEXSTRASZA                = 3,
    TYPE_THRALL                     = 4,

    DATA_DISABLED                   = 0,
    DATA_ENABLED                    = 1,

    DATA_CONGEALING_BLOOD_DESPAWN   = 0,
    DATA_CONGEALING_BLOOD_SPAWN     = 1,
    DATA_CONGEALING_BLOOD_MOVE      = 2,

    ACTION_ELEMENTIUM_METEOR        = -1,
    ACTION_DESPAWN_METEOR           = -2,
    ACTION_LIMB_TENTACLE_ACTIVATED  = -3,
    ACTION_LIMB_TENTACLE_DIED       = -4,
    ACTION_DESPAWN                  = -5,
    ACTION_SECOND_PHASE             = -6,
    ACTION_FIGHT_OVER               = -7,
    ACTION_FIRE_DRAGON_SOUL         = -8,
    ACTION_PARASITIC_BACKLASH       = -9,
};

struct SummonEntry
{
    uint32 entry;
    Position pos;
};

const SummonEntry Tentacles[5]=
{
    {NPC_WING_TENTACLE,  {-12097.790f, 12067.370f, 13.489f, 2.217f}},
    {NPC_ARM_TENTACLE_L, {-12065.030f, 12127.180f, -3.295f, 2.339f}},
    {NPC_ARM_TENTACLE_R, {-12005.800f, 12190.350f, -6.594f, 2.129f}},
    {NPC_WING_TENTACLE,  {-11941.150f, 12248.890f, 12.150f, 1.990f}},
    {NPC_TAIL_TENTACLE,  {-11857.020f, 11795.570f, -73.95f, 2.234f}},
};

const SummonEntry Aspects[5]=
{
    {NPC_ENCOUNTER_KALECGOS,    {-12224.830f, 12128.530f, 68.960f, 5.847f}},
    {NPC_ENCOUNTER_YSERA,       {-12157.360f, 12212.520f, 36.015f, 5.760f}},
    {NPC_ENCOUNTER_NOZDORMU,    {-12093.810f, 12311.970f, 43.228f, 5.428f}},
    {NPC_ENCOUNTER_ALEXSTRASZA, {-11957.310f, 12338.350f, 38.936f, 5.061f}},
    {NPC_ENCOUNTER_THRALL,      {-12074.330f, 12159.480f, -2.651f, 2.845f}},
};

const SummonEntry OutroCreatures[6]=
{
    {NPC_OUTRO_ALEXSTRASZA, {-12077.350f, 12152.270f, -2.651f, 6.004f}},
    {NPC_OUTRO_NOZDORMU,    {-12078.410f, 12147.460f, -2.651f, 0.175f}},
    {NPC_OUTRO_YSERA,       {-12073.810f, 12156.580f, -2.651f, 5.550f}},
    {NPC_OUTRO_KALECGOS,    {-12069.180f, 12159.900f, -2.651f, 5.236f}},
    {NPC_OUTRO_AGGRA,       {-12066.060f, 12150.390f, -2.651f, 3.054f}},
    {NPC_OUTRO_THRALL,      {-12067.720f, 12146.380f, -2.651f, 3.054f}},
};

const Position PlatformSP[4]=
{
    {-12139.360f, 12080.590f, 2.3900f, 5.794f},
    {-12111.440f, 12169.910f, -2.651f, 5.690f},
    {-12040.330f, 12232.460f, -6.069f, 5.515f},
    {-11960.450f, 12288.480f, 1.3840f, 4.922f},
};

const float PlatformCenter[4][3] =
{
    { -12126.589f, 12078.287f, 2.3070f },
    { -12093.356f, 12157.405f, -2.735f },
    { -12036.758f, 12220.313f, -6.151f },
    { -11957.812f, 12271.143f, 1.2990f },
};

const Position CorruptionSP[4][2]=
{
    {{-12160.900f, 12057.040f, 2.3900f, 0.733f},{-12151.041f, 12114.195f, 2.3170f, 4.908f}},
    {{-12139.710f, 12165.990f, -6.673f, 6.091f},{-12107.370f, 12201.940f, -5.407f, 5.166f}},
    {{-12082.410f, 12227.600f, -7.631f, 0.332f},{-12028.850f, 12265.570f, -6.355f, 4.136f}},
    {{-11993.290f, 12286.310f, -2.664f, 5.917f},{-11929.170f, 12297.820f, -2.253f, 4.381f}},
};

const Position CongealingBloodTargetSP[5]=
{
    {-12128.510f, 12171.410f, -2.651f, 0.f},
    {-12099.080f, 12142.670f, -2.651f, 0.f},
    {-12075.180f, 12133.700f, -2.651f, 0.f},
    {-12117.790f, 12155.290f, -2.651f, 0.f},
    {-12083.200f, 12173.700f, -4.719f, 0.f},
};

const uint32 FaceSpellEntry[4]=
{
    SPELL_FACE_LEFT,
    SPELL_FACE_MID_LEFT,
    SPELL_FACE_MID_RIGHT,
    SPELL_FACE_RIGHT,
};

static const uint32 JumpAuraEntry[6]=
{
    106663,
    106668,
    106670,
    106672,
    106674,
    106676,
};

namespace MadnessOfDeathwing
{
    bool IsPlayerOnPlatform(Unit* unit, uint8 platformId)
    {
        if (unit && std::abs(unit->GetPositionZ() - PlatformCenter[platformId][2]) < 5.f &&
            unit->GetTypeId() == TYPEID_PLAYER &&
            unit->GetExactDist2dSq(PlatformCenter[platformId][0], PlatformCenter[platformId][1]) < 2500.f)
        {
            for (auto const &eff : unit->GetAuraEffectsByType(SPELL_AURA_DUMMY))
                if (std::binary_search(std::begin(JumpAuraEntry), std::end(JumpAuraEntry), eff->GetId()))
                    return false;

            return true;
        }

        return false;
    }

    Unit* GetPlatformTarget(Creature* attacker, uint8 platformId)
    {
        ThreatContainer::StorageType const& threatlist = attacker->getThreatManager().getThreatList();

        if (threatlist.empty())
        {
            if (attacker->IsAIEnabled())
                attacker->AI()->EnterEvadeMode();

            return NULL;
        }

        // First checking if we have some taunt on us
        Unit::AuraEffectList const& tauntAuras = attacker->GetAuraEffectsByType(SPELL_AURA_MOD_TAUNT);

        if (!tauntAuras.empty())
        {
            // Auras are pushed_back, last caster will be on the end
            for (auto aura = tauntAuras.rbegin(); aura != tauntAuras.rend(); ++aura)
            {
                Unit* caster = (*aura)->GetCaster();

                if (caster && caster->IsAlive() && IsPlayerOnPlatform(caster, platformId))
                    return caster;
            }
        }

        bool found = false;
        HostileReference* currentVictim = attacker->getThreatManager().getCurrentVictim();
        HostileReference* currentRef = NULL;

        if (currentVictim)
            if (Unit* target = ObjectAccessor::GetUnit((*attacker), currentVictim->getUnitGuid()))
                if (!IsPlayerOnPlatform(target, platformId))
                    currentVictim = NULL;

        for (auto itr = threatlist.begin(); itr != threatlist.end(); ++itr)
        {
            HostileReference* currentRef = *itr;

            if (currentVictim == currentRef)
                continue;

            if (Unit* target = ObjectAccessor::GetUnit((*attacker), (*itr)->getUnitGuid()))
            {
                if (IsPlayerOnPlatform(target, platformId))
                {
                    if (!found)
                    {
                        if (!currentVictim || (currentRef->getThreat() > 1.3f * currentVictim->getThreat() ||
                            (currentRef->getThreat() > 1.1f * currentVictim->getThreat() &&
                            attacker->IsWithinMeleeRange(target))))
                        {
                            found = true;
                            currentVictim = currentRef;
                        }
                    }
                    else if (currentRef->getThreat() > currentVictim->getThreat())
                        currentVictim = currentRef;
                }
            }
        }

        if (currentVictim)
            return ObjectAccessor::GetUnit((*attacker), currentVictim->getUnitGuid());

        return NULL;
    }

    bool UpdateVictim(Creature* me, uint8 platformId)
    {
        if (!me->IsInCombat() || me->IsInEvadeMode())
            return false;

        if (Unit* victim = GetPlatformTarget(me, platformId))
        {
            if (me->GetReactState() == REACT_PASSIVE)
                me->SetReactState(REACT_AGGRESSIVE);

            me->Attack(victim, true);
            return true;
        }
        else if (me->GetReactState() == REACT_AGGRESSIVE)
        {
            me->SetReactState(REACT_PASSIVE);
            me->StopMoving();
            me->SetFacingTo(me->GetOrientation());
            me->AttackStop();
        }

        return false;
    }

    class TypeFilter
    {
        public:
            TypeFilter(uint32 type, uint32 data, bool equal)
                : m_type(type)
                , m_data(data)
                , m_equal(equal)
            { }

            bool operator()(WorldObject* object)
            {
                if (Unit* target = object->ToUnit())
                    if (target->IsAIEnabled())
                        return (target->GetAI()->GetData(m_type) == m_data) == m_equal;

                return true;
            }

        private:
            uint32 m_type;
            uint32 m_data;
            bool m_equal;
    };
};

class boss_madness_of_deathwing : public CreatureScript
{
    public:
        boss_madness_of_deathwing() : CreatureScript("boss_madness_of_deathwing") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        class AspectFacingEvent : public BasicEvent
        {
            public:
                AspectFacingEvent(Creature* aspect, Creature* limb)
                    : m_aspect(aspect)
                    , m_limb(limb)
                { }

                bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
                {
                    m_aspect->SetFacingToObject(m_limb);
                    return true;
                }

            private:
                Creature* m_aspect;
                Creature* m_limb;
        };

        class AlextrazaFacingEvent : public BasicEvent
        {
            public:
                AlextrazaFacingEvent(Creature* aspect, float orientation)
                    : m_aspect(aspect)
                    , m_orientation(orientation)
                { }

                bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
                {
                    if (!m_aspect->HasUnitState(UNIT_STATE_CASTING))
                        m_aspect->SetFacingTo(m_orientation);

                    return true;
                }

            private:
                Creature* m_aspect;
                float m_orientation;
        };

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_MADNESS_OF_DEATHWING) { }

            enum
            {
                EVENT_ELEMENTIUM_METEOR     = 1,
                EVENT_REGENERATIVE_BLOOD    = 2,
                EVENT_ASSAULT_ASPECTS       = 3,
                EVENT_CATACLYSM             = 4,
                EVENT_PHASE_TWO_1           = 5,
                EVENT_PHASE_TWO_2           = 6,
                EVENT_TALK_PHASE_TWO        = 7,

                ACTION_START_INTRO          = 1,
                ACTION_START_FIGHT          = 2,
                ACTION_ASPECT_INTRO_1       = 3,
                ACTION_ASPECT_INTRO_2       = 4,
                ACTION_ASPECT_INTRO_3       = 5,
                ACTION_ASPECT_INTRO_4       = 6,
                ACTION_ASPECT_INTRO_5       = 7,
                ACTION_OUTRO_1              = 8,
                ACTION_OUTRO_2              = 9,
                ACTION_OUTRO_3              = 10,

                EMOTE_SELECT_KALECGOS       = 0,
                EMOTE_SELECT_YSERA          = 1,
                EMOTE_SELECT_NOZDORMU       = 2,
                EMOTE_SELECT_ALEXSTRASZA    = 3,
                EMOTE_ASSAULT_ASPECTS       = 4,
                YELL_ENTER_COMBAT           = 5,
                EMOTE_HEMORRHAGE            = 6,
                EMOTE_CATACLYSM             = 7,
                EMOTE_ELEMENTIUM_BOLT       = 8,
                TALK_ELEMENTIUM_BOLT        = 9,
                TALK_PHASE_TWO              = 10,
                EMOTE_PHASE_TWO             = 11,

                THRALL_TALK_INTRO           = 1,
                THRALL_TALK_PHASE_TWO       = 2,

                // same Id for all aspects
                ASPECT_TALK_ASSAULTED       = 1,
                ASPECT_TALK_CATACLYSM       = 2,
                ASPECT_TALK_PHASE_TWO       = 3,
                ASPECT_TALK_DRAGON_SOUL     = 4,

                ALEXSTRASZA_TALK_INTRO_1    = 5,
                ALEXSTRASZA_TALK_INTRO_2    = 6,

                NOZDORMU_TALK_INTRO         = 5,
                DEATHWING_EVENT_ID          = 1056173,
            };

            ObjectGuid tentacleTargetGUID[4][2];
            ObjectGuid platformGUID[4];
            ObjectGuid limbGUID[4];
            ObjectGuid tentaclesGUID[5];
            ObjectGuid aspectGUID[5];
            ObjectGuid deathwingGUID;
            ObjectGuid timeZoneGUID;
            ObjectGuid congealingBloodGUID[5];
            uint8 platformState[4];
            uint8 activePlatformId;
            uint8 deafetedPlatformCount;
            uint8 firstPlatformId;

            void InitializeAI()
            {
                Reset();
                SetCombatMovement(false);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_HIDE_NAMEPLATE);
                me->SetVisible(false);
                me->setActive(true);

                for (uint8 i = 0; i < 4; ++i)
                    if (Creature* blood = me->SummonCreature(57788, CongealingBloodTargetSP[i]))
                        congealingBloodGUID[i] = blood->GetGUID();

                if (Creature* blood = me->SummonCreature(57788, CongealingBloodTargetSP[4]))
                {
                    congealingBloodGUID[4] = blood->GetGUID();

                    if (blood->IsAIEnabled())
                        blood->GetAI()->SetData(TYPE_CONGEALING_BLOOD, DATA_CONGEALING_BLOOD_MOVE);
                }
            }

            void Reset()
            {
                _Reset();
                activePlatformId = 0;
                deafetedPlatformCount = 0;
                firstPlatformId = std::numeric_limits<uint8>::max();
                memset(&platformState, NOT_STARTED, sizeof(platformState));
                me->m_Events.DeleteEventId(DEATHWING_EVENT_ID);

                for (uint8 i = TYPE_KALECGOS; i <= TYPE_ALEXSTRASZA; ++i)
                    if (Creature* aspect = me->SummonCreature(Aspects[i].entry, Aspects[i].pos))
                        aspectGUID[i] = aspect->GetGUID();

                if (Creature* aspect = me->SummonCreature(Aspects[TYPE_THRALL].entry, Aspects[TYPE_THRALL].pos))
                {
                    aspect->setActive(true);
                    aspectGUID[TYPE_THRALL] = aspect->GetGUID();
                }

                for (uint8 i = 0; i < 4; ++i)
                    for (uint8 j = 0; j < 2; ++j)
                        if (Creature* target = me->SummonCreature(56519, CorruptionSP[i][j]))
                            tentacleTargetGUID[i][j] = target->GetGUID();
            }

            void EnterEvadeMode()
            {
                EventDespawn();
                summons.DespawnAll();
                instance->SetData(TYPE_MADNESS_OF_DEATHWING, FAIL);
                instance->SetBossState(TYPE_MADNESS_OF_DEATHWING, NOT_STARTED);
                me->DespawnOrUnsummon();
            }

            void EventDespawn()
            {
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                DespawnEventCreatures(aspectGUID, 5);
                DespawnEventCreatures(congealingBloodGUID, 5);
                DespawnEventCreatures(platformGUID, 4);
                std::list<Creature*> terrors;
                me->GetCreatureListWithEntryInGrid(terrors, 56710, 100.f);
                if (!terrors.empty())
                {
                    for (Creature* terror : terrors)
                        terror->DespawnOrUnsummon();
                }

                for (uint8 i = 0; i < 4; ++i)
                    for (uint8 j = 0; j < 2; ++j)
                        if (Creature* creature = ObjectAccessor::GetCreature(*me, tentacleTargetGUID[i][j]))
                            creature->DespawnOrUnsummon();

                for (uint8 i = 0; i < 4; ++i)
                {
                    if (Creature* tentacle = ObjectAccessor::GetCreature(*me, tentaclesGUID[i]))
                    {
                        if (tentacle->IsAIEnabled())
                            tentacle->GetAI()->DoAction(ACTION_DESPAWN);

                        tentacle->DespawnOrUnsummon();
                    }
                }

                for (uint8 i = 0; i < 4; ++i)
                {
                    if (Creature* limb = ObjectAccessor::GetCreature(*me, limbGUID[i]))
                    {
                        if (limb->IsAIEnabled())
                            limb->GetAI()->DoAction(ACTION_DESPAWN);

                        limb->DespawnOrUnsummon();
                    }
                }

                if (Creature* tentacle = ObjectAccessor::GetCreature(*me, tentaclesGUID[4]))
                    tentacle->DespawnOrUnsummon();

                if (Creature* deathwing = ObjectAccessor::GetCreature(*me, deathwingGUID))
                {
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, deathwing);
                    deathwing->DespawnOrUnsummon();
                    deathwingGUID.Clear();
                }

                if (Creature* timeZone = ObjectAccessor::GetCreature(*me, timeZoneGUID))
                {
                    timeZone->DespawnOrUnsummon();
                    timeZoneGUID.Clear();
                }
            }

            void DespawnEventCreatures(ObjectGuid * creaturesGUID, uint8 size)
            {
                for (uint8 i = 0; i < size; ++i)
                    if (Creature* creature = ObjectAccessor::GetCreature(*me, creaturesGUID[i]))
                        creature->DespawnOrUnsummon();
            }

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case TYPE_MADNESS_OF_DEATHWING:
                        {
                            switch (data)
                            {
                                case IN_PROGRESS:
                                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_INTRO), me->m_Events.CalculateTime(250), true, DEATHWING_EVENT_ID);
                                    break;
                                case SPECIAL:
                                    {
                                        if (Creature* aspect = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_THRALL]))
                                            aspect->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

                                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ASPECT_INTRO_1), me->m_Events.CalculateTime(7000), true, DEATHWING_EVENT_ID);
                                    }
                                    break;
                            }
                        }
                        break;
                    case TYPE_ASSAULT_PLATFORM_ID:
                        {
                            if (data >= TYPE_KALECGOS && data <= TYPE_ALEXSTRASZA)
                            {
                                if (firstPlatformId > TYPE_ALEXSTRASZA)
                                    firstPlatformId = data;

                                activePlatformId = data;
                                instance->SetGuidData(TYPE_ACTIVE_ASPECT_GUID, aspectGUID[activePlatformId]);
                                instance->SetGuidData(TYPE_ACTIVE_PLATFORM_GUID, platformGUID[activePlatformId]);
                                sCreatureTextMgr->SendChat(me, data, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                me->CastCustomSpell(106513, SPELLVALUE_BASE_POINT0, data, me, true);
                                events.ScheduleEvent(EVENT_ELEMENTIUM_METEOR, urand(30000, 40000));
                                events.ScheduleEvent(EVENT_CATACLYSM, 120000);

                                if (platformState[TYPE_NOZDORMU] != DONE)
                                    if (Creature* platform = ObjectAccessor::GetCreature(*me, platformGUID[activePlatformId]))
                                        if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_NOZDORMU]))
                                            nozdormu->CastSpell(platform, 106919, false, NULL, NULL, me->GetGUID());

                                if (Creature* tentacle = ObjectAccessor::GetCreature(*me, tentaclesGUID[activePlatformId]))
                                    if (tentacle->IsAIEnabled())
                                        tentacle->GetAI()->DoAction(ACTION_LIMB_TENTACLE_ACTIVATED);

                                if (Creature* aspect = ObjectAccessor::GetCreature(*me, aspectGUID[activePlatformId]))
                                    sCreatureTextMgr->SendChat(aspect, ASPECT_TALK_ASSAULTED, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            }
                        }
                        break;
                    case TYPE_SUMMON_HEMORRHAGE_ID:
                        {
                            if (Creature* platform = ObjectAccessor::GetCreature(*me, platformGUID[data]))
                                me->CastSpell(platform, 105853, true);

                            sCreatureTextMgr->SendChat(me, EMOTE_HEMORRHAGE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            events.ScheduleEvent(EVENT_REGENERATIVE_BLOOD, 3500);
                        }
                        break;
                    case TYPE_SUMMON_CORRUPTION_ID:
                        {
                            uint8 side = urand(0, 1);

                            if (Creature* tentacle = ObjectAccessor::GetCreature(*me, tentaclesGUID[data]))
                            if (Creature* target = ObjectAccessor::GetCreature(*me, tentacleTargetGUID[data][side]))
                                me->CastSpell(target, 106239, true, NULL, NULL, tentacle->GetGUID());
                        }
                        break;
                    case TYPE_DIED_LIMB_ID:
                        {
                            if (Unit* passenger = ObjectAccessor::GetCreature(*me, limbGUID[data]))
                                if (passenger->IsAIEnabled())
                                    passenger->GetAI()->DoAction(ACTION_LIMB_TENTACLE_DIED);

                            if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_ALEXSTRASZA]))
                            {
                                if (!alexstrasza->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
                                {
                                    alexstrasza->CastStop();
                                    uint32 cauterizeSpellEntry = sSpellMgr->GetSpellIdForDifficulty(105565, alexstrasza);
                                    alexstrasza->RemoveAura(cauterizeSpellEntry);
                                }
                            }

                            if (platformState[TYPE_NOZDORMU] != DONE)
                            {
                                if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_NOZDORMU]))
                                {
                                    if (!nozdormu->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
                                    {
                                        nozdormu->CastStop();
                                        nozdormu->CancelMissile(105799);
                                    }
                                }

                                if (Creature* timeZone = ObjectAccessor::GetCreature(*me, timeZoneGUID))
                                {
                                    timeZoneGUID.Clear();
                                    DragonSoul::RemoveAllAurasFromCreature(timeZone);
                                    timeZone->DespawnOrUnsummon(2000);
                                }
                            }

                            platformState[data] = DONE;
                            summons.DespawnEntry(56262);
                            events.Reset();
                            me->m_Events.AddEvent(new DelayEventSetData(me, TYPE_TRIGGER_CONCENTRATION_ID, data), me->m_Events.CalculateTime(2000), true, DEATHWING_EVENT_ID);
                        }
                        break;
                    case TYPE_TRIGGER_CONCENTRATION_ID:
                        {
                            for (uint8 i = 0; i < 4; ++i)
                                me->RemoveAura(FaceSpellEntry[i]);

                            if (Creature* aspect = ObjectAccessor::GetCreature(*me, aspectGUID[data]))
                            if (Creature* limb = ObjectAccessor::GetCreature(*me, limbGUID[data]))
                            {
                                uint64 ConcentrationSpellEntry[4]=
                                {
                                    106644,
                                    106643,
                                    106642,
                                    106641,
                                };

                                aspect->CastStop();
                                DragonSoul::RemoveAllAurasFromCreature(aspect);
                                aspect->CastSpell(aspect, ConcentrationSpellEntry[data], true);
                                aspect->GetMotionMaster()->MoveSplinePath(1, true, false, 25.f);

                                switch (data)
                                {
                                    case TYPE_KALECGOS:
                                    case TYPE_ALEXSTRASZA:
                                    case TYPE_NOZDORMU:
                                        aspect->m_Events.AddEvent(new AspectFacingEvent(aspect, limb), me->m_Events.CalculateTime(aspect->GetSplineDuration()));
                                        break;
                                }
                            }

                            if (data == activePlatformId)
                            {
                                if (Creature* tentacle = ObjectAccessor::GetCreature(*me, tentaclesGUID[data]))
                                {
                                    tentacle->CastSpell((Unit*)NULL, 106940, false);
                                    tentacle->CastSpell((Unit*)NULL, 106548 , false);
                                }
                            }
                            else
                                me->DealDamage(me, me->GetMaxHealth() * 0.2f, NULL, DIRECT_DAMAGE, SPELL_SCHOOL_MASK_NORMAL, NULL, false);

                            ++deafetedPlatformCount;

                            if (deafetedPlatformCount == 4)
                            {
                                events.Reset();
                                events.ScheduleEvent(EVENT_TALK_PHASE_TWO, 1500);
                                sCreatureTextMgr->SendChat(me, TALK_PHASE_TWO, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                me->CastSpell(me, 106708, false);
                                me->CastSpell((Unit*)NULL, 106943, false);
                                me->RemoveFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_HIDE_NAMEPLATE);
                                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);

                                if (Creature* deathwing = ObjectAccessor::GetCreature(*me, deathwingGUID))
                                {
                                    if (deathwing->IsAIEnabled())
                                        deathwing->GetAI()->DoAction(ACTION_SECOND_PHASE);

                                    if (Creature* platform = ObjectAccessor::GetCreature(*me, platformGUID[TYPE_KALECGOS]))
                                        platform->DespawnOrUnsummon();

                                    if (Creature* platform = ObjectAccessor::GetCreature(*me, platformGUID[TYPE_NOZDORMU]))
                                        platform->DespawnOrUnsummon();

                                    if (Creature* platform = ObjectAccessor::GetCreature(*me, platformGUID[TYPE_ALEXSTRASZA]))
                                        platform->DespawnOrUnsummon();

                                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                                    instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, deathwing, 0);
                                }

                                if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_ALEXSTRASZA]))
                                {
                                    alexstrasza->CastStop();
                                    alexstrasza->CastSpell(alexstrasza, 105825, false);
                                }

                                if (Creature* ysera = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_YSERA]))
                                {
                                    ysera->CastStop();
                                    ysera->CastSpell(ysera, 106456, false);
                                    ysera->CastSpell(ysera, 106463, false);
                                }

                                if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_KALECGOS]))
                                {
                                    kalecgos->CastStop();
                                    kalecgos->CastSpell(kalecgos, 106026, false);
                                    kalecgos->CastSpell(kalecgos, 106039, false);
                                }

                                if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_NOZDORMU]))
                                {
                                    nozdormu->CastStop();
                                    nozdormu->CastSpell(nozdormu, 105823, false);
                                }
                            }
                            else if (data == activePlatformId)
                            {
                                events.Reset();
                                events.ScheduleEvent(EVENT_ASSAULT_ASPECTS, 5000);
                            }
                        }
                        break;
                    case TYPE_BLISTERING_TENTACLES_ID:
                        {
                            if (data == activePlatformId && platformState[TYPE_ALEXSTRASZA] != DONE)
                            {
                                if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_ALEXSTRASZA]))
                                {
                                    if (alexstrasza->HasUnitState(UNIT_STATE_CASTING) && alexstrasza->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
                                        alexstrasza->CastStop();

                                    if (Creature* limb = ObjectAccessor::GetCreature(*me, limbGUID[data]))
                                    {
                                        if (Creature* platform = ObjectAccessor::GetCreature(*me, platformGUID[TYPE_YSERA]))
                                        {
                                            alexstrasza->m_Events.DeleteEventId(DEATHWING_EVENT_ID);
                                            alexstrasza->m_Events.AddEvent(new AlextrazaFacingEvent(alexstrasza, 5.061f), me->m_Events.CalculateTime(7000), true, DEATHWING_EVENT_ID);
                                            alexstrasza->SetFacingToObject(platform);
                                        }

                                        alexstrasza->CastSpell(alexstrasza, 105565, true);
                                    }
                                }
                            }
                        }
                        break;
                    case TYPE_CAUTERIZE_PHASE_TWO_ID:
                        {
                            if (data < 3)
                            {
                                uint32 cauterizeSpellEntry[3]=
                                {
                                    106860,
                                    106888,
                                    106889,
                                };

                                uint32 castTime[3]=
                                {
                                    7000,
                                    12000,
                                    17000,
                                };

                                if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_ALEXSTRASZA]))
                                {
                                    if (alexstrasza->HasUnitState(UNIT_STATE_CASTING))
                                        alexstrasza->CastStop();

                                    if (Creature* head = ObjectAccessor::GetCreature(*me, limbGUID[data]))
                                    {
                                        me->m_Events.AddEvent(new AlextrazaFacingEvent(alexstrasza, 5.079f), me->m_Events.CalculateTime(castTime[data]), true, DEATHWING_EVENT_ID);
                                        alexstrasza->SetFacingToObject(head);
                                        alexstrasza->CastSpell(alexstrasza, cauterizeSpellEntry[data], false);
                                    }
                                }

                                if (IsHeroic())
                                {
                                    if (data > 0)
                                        if (Creature* blood = ObjectAccessor::GetCreature(*me, congealingBloodGUID[data - 1]))
                                            if (blood->IsAIEnabled())
                                                blood->GetAI()->SetData(TYPE_CONGEALING_BLOOD, DATA_CONGEALING_BLOOD_DESPAWN);

                                    if (Creature* blood = ObjectAccessor::GetCreature(*me, congealingBloodGUID[data]))
                                        if (blood->IsAIEnabled())
                                            blood->GetAI()->SetData(TYPE_CONGEALING_BLOOD, DATA_CONGEALING_BLOOD_SPAWN);
                                }
                            }
                        }
                        break;
                }
            }

            uint32 GetData(uint32 type) const
            {
                switch (type)
                {
                    case TYPE_PLATFORM_STATE + 0:
                    case TYPE_PLATFORM_STATE + 1:
                    case TYPE_PLATFORM_STATE + 2:
                    case TYPE_PLATFORM_STATE + 3:
                        {
                            uint8 platformId = type - TYPE_PLATFORM_STATE;
                            return platformState[platformId];
                        }
                    case TYPE_CHROMATIC_CHAMPION_ID:
                        return firstPlatformId;
                }

                return 0;
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ASPECT_INTRO_1:
                        {
                            if (Creature* thrall = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_THRALL]))
                                sCreatureTextMgr->SendChat(thrall, THRALL_TALK_INTRO, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ASPECT_INTRO_2), me->m_Events.CalculateTime(10500), true, DEATHWING_EVENT_ID);
                        }
                        break;
                    case ACTION_ASPECT_INTRO_2:
                        {
                            if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_ALEXSTRASZA]))
                                sCreatureTextMgr->SendChat(alexstrasza, ALEXSTRASZA_TALK_INTRO_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ASPECT_INTRO_3), me->m_Events.CalculateTime(7500), true, DEATHWING_EVENT_ID);
                        }
                        break;
                    case ACTION_ASPECT_INTRO_3:
                        {
                            if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_ALEXSTRASZA]))
                                sCreatureTextMgr->SendChat(alexstrasza, ALEXSTRASZA_TALK_INTRO_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                            instance->SetData(TYPE_GREATER_CACHE, DONE);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ASPECT_INTRO_4), me->m_Events.CalculateTime(11000), true, DEATHWING_EVENT_ID);
                        }
                        break;
                    case ACTION_ASPECT_INTRO_4:
                        {
                            if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_NOZDORMU]))
                                sCreatureTextMgr->SendChat(nozdormu, NOZDORMU_TALK_INTRO, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ASPECT_INTRO_5), me->m_Events.CalculateTime(10000), true, DEATHWING_EVENT_ID);
                        }
                        break;
                    case ACTION_ASPECT_INTRO_5:
                        {
                            if (Creature* thrall = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_THRALL]))
                                thrall->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

                            instance->SetData(TYPE_MADNESS_OF_DEATHWING, NOT_STARTED);
                        }
                        break;
                    case ACTION_START_INTRO:
                        {
                            me->SetVisible(true);
                            sCreatureTextMgr->SendChat(me, YELL_ENTER_COMBAT, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            me->PlayOneShotAnimKit(1792);
                            me->SetInCombatWithZone();

                            if (Creature* thrall = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_THRALL]))
                                thrall->CastSpell(thrall, 108537, false);

                            for (uint8 i = 0; i < 4; ++i)
                                if (Creature* platform = me->SummonCreature(56307, PlatformSP[i]))
                                    platformGUID[i] = platform->GetGUID();

                            struct LimbEntry
                            {
                                uint8 seatId;
                                uint32 entry;
                            };

                            static const LimbEntry Limbs[4]=
                            {
                                {4, 57696},
                                {1, 57694},
                                {0, 57686},
                                {3, 57695},
                            };

                            for (uint8 i = 0; i < 4; ++i)
                            {
                                if (Creature* limb = me->SummonCreature(Limbs[i].entry, *me))
                                {
                                    limbGUID[i] = limb->GetGUID();
                                    limb->EnterVehicle(me, Limbs[i].seatId);

                                    if (limb->IsAIEnabled())
                                        limb->AI()->SetData(TYPE_LIMB_ID, i);
                                }
                            }

                            if (Creature* deathwing = me->SummonCreature(57962, *me))
                            {
                                deathwing->EnterVehicle(me, 5);
                                deathwingGUID = deathwing->GetGUID();
                            }

                            for (uint8 i = 0; i < 5; ++i)
                            {
                                if (Creature* tentacle = me->SummonCreature(Tentacles[i].entry, Tentacles[i].pos))
                                {
                                    tentaclesGUID[i] = tentacle->GetGUID();

                                    if (tentacle->IsAIEnabled())
                                        tentacle->AI()->SetData(TYPE_LIMB_ID, i);
                                }
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_FIGHT), me->m_Events.CalculateTime(7000), true, DEATHWING_EVENT_ID);
                        }
                        break;
                    case ACTION_START_FIGHT:
                        {
                            if (Creature* deathwing = ObjectAccessor::GetCreature(*me, deathwingGUID))
                            {
                                deathwing->SetInCombatWithZone();
                                me->CastSpell(deathwing, 109547, false);
                                deathwing->CastSpell(me, 109548, false);
                            }

                            if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_ALEXSTRASZA]))
                            {
                                alexstrasza->SetInCombatWith(me);
                                me->SetInCombatWith(alexstrasza);
                                alexstrasza->CastSpell(alexstrasza, 105825, false);
                            }

                            if (Creature* ysera = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_YSERA]))
                            {
                                ysera->SetInCombatWith(me);
                                me->SetInCombatWith(ysera);
                                ysera->CastSpell(ysera, 106456, false);
                                ysera->CastSpell(ysera, 106463, false);
                            }

                            if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_KALECGOS]))
                            {
                                kalecgos->SetInCombatWith(me);
                                me->SetInCombatWith(kalecgos);
                                kalecgos->CastSpell(kalecgos, 106026, false);
                                kalecgos->CastSpell(kalecgos, 106039, false);
                            }

                            if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_NOZDORMU]))
                            {
                                nozdormu->SetInCombatWith(me);
                                me->SetInCombatWith(nozdormu);
                                nozdormu->CastSpell(nozdormu, 105823, false);
                            }

                            me->CastSpell((Unit*)NULL, 106943, false);
                            instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 0);
                            events.ScheduleEvent(EVENT_ASSAULT_ASPECTS, 0);
                        }
                        break;
                    case ACTION_DESPAWN_METEOR:
                        summons.DespawnEntry(56545);
                        break;
                    case ACTION_FIGHT_OVER:
                        {
                            me->DeleteThreatList();
                            me->CombatStop();
                            events.Reset();
                            events.ScheduleEvent(ACTION_OUTRO_1, 250);
                            summons.DespawnAll();
                            me->CastSpell(me, 110062, false);
                            me->RemoveAura(106708);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO_1), me->m_Events.CalculateTime(250), true, DEATHWING_EVENT_ID);

                            if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_NOZDORMU]))
                                nozdormu->CancelMissile(107055);

                            if (Creature* deathwing = ObjectAccessor::GetCreature(*me, deathwingGUID))
                                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, deathwing);

                            if (Creature* timeZone = ObjectAccessor::GetCreature(*me, timeZoneGUID))
                            {
                                timeZoneGUID.Clear();
                                DragonSoul::RemoveAllAurasFromCreature(timeZone);
                                timeZone->DespawnOrUnsummon(2000);
                            }
                        }
                        break;
                    case ACTION_OUTRO_1:
                        {
                            if (Creature* thrall = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_THRALL]))
                            {
                                thrall->SendMovementSetSplineAnim(Movement::FlyToGround);
                                thrall->SetDisableGravity(true);
                                thrall->SendSetPlayHoverAnim(true);
                                thrall->CastSpell(thrall, 110063, false);
                                thrall->CastSpell((Unit*)NULL, 110067, false);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO_2), me->m_Events.CalculateTime(3000), true, DEATHWING_EVENT_ID);
                        }
                        break;
                    case ACTION_OUTRO_2:
                        {
                            if (Creature* thrall = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_THRALL]))
                            {
                                thrall->CastCustomSpell(109708, SPELLVALUE_BASE_POINT0, ASPECT_TALK_DRAGON_SOUL, (Unit*)NULL, false);
                                thrall->CastSpell((Unit*)NULL, 109971, false);
                                thrall->PlayMusic(26600);
                            }

                            if (Creature* tentacle = ObjectAccessor::GetCreature(*me, tentaclesGUID[4]))
                            {
                                tentacle->PlayOneShotAnimKit(1704);
                                tentacle->DespawnOrUnsummon(500);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO_3), me->m_Events.CalculateTime(30000), true, DEATHWING_EVENT_ID);
                        }
                        break;
                    case ACTION_OUTRO_3:
                        {
                            if (Creature* thrall = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_THRALL]))
                                thrall->CastSpell((Unit*)NULL, 107000, false);

                            me->CastSpell((Unit*)NULL, 111533, false);
                            instance->SetData(TYPE_MADNESS_OF_DEATHWING, DONE);
                            _JustDied();
                            EventDespawn();
                            me->DespawnOrUnsummon();
                        }
                        break;
                    case ACTION_FIRE_DRAGON_SOUL:
                        me->PlayDirectSound(26348);
                        me->CastSpell(me, 110101, false);
                        me->RemoveAura(110062);
                        break;
                    case ACTION_PARASITIC_BACKLASH:
                        {
                            if (platformState[TYPE_ALEXSTRASZA] != DONE)
                            {
                                if (Creature* alexstrasza = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_ALEXSTRASZA]))
                                {
                                    if (alexstrasza->HasUnitState(UNIT_STATE_CASTING) && alexstrasza->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
                                        alexstrasza->CastStop();

                                    if (Creature* limb = ObjectAccessor::GetCreature(*me, limbGUID[activePlatformId]))
                                    {
                                        if (Creature* platform = ObjectAccessor::GetCreature(*me, platformGUID[TYPE_YSERA]))
                                        {
                                            alexstrasza->m_Events.DeleteEventId(DEATHWING_EVENT_ID);
                                            alexstrasza->m_Events.AddEvent(new AlextrazaFacingEvent(alexstrasza, 5.061f), me->m_Events.CalculateTime(5000), true, DEATHWING_EVENT_ID);
                                            alexstrasza->SetFacingToObject(platform);
                                        }

                                        alexstrasza->CastSpell(alexstrasza, 108840, true);
                                    }
                                }
                            }
                        }
                        break;
                }
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seatId)
            {
                switch (seatId)
                {
                    case 0:
                        passenger->m_movementInfo.transport.pos.Relocate(10.1791f, -69.3736f, 63.2219f);
                        enterPos.Relocate(10.1791f, -69.3736f, 63.2219f);
                        break;
                    case 1:
                        passenger->m_movementInfo.transport.pos.Relocate(10.1791f, 69.3736f, 63.2218f);
                        enterPos.Relocate(10.1791f, 69.3736f, 63.2218f);
                        break;
                    case 2:
                        passenger->m_movementInfo.transport.pos.Relocate(101.8488f, 0.0002f, 148.662f);
                        enterPos.Relocate(101.8488f, 0.0002f, 148.662f);
                        break;
                    case 3:
                        passenger->m_movementInfo.transport.pos.Relocate(-46.4145f, -43.1733f, 52.8292f);
                        enterPos.Relocate(-46.4145f, -43.1733f, 52.8292f);
                        break;
                    case 4:
                        passenger->m_movementInfo.transport.pos.Relocate(-46.4144f, 43.1733f, 52.8291f);
                        enterPos.Relocate(-46.4144f, 43.1733f, 52.8291f);
                        break;
                    case 5:
                        passenger->m_movementInfo.transport.pos.Relocate(263.0887f, 15.0095f, 100.1493f);
                        enterPos.Relocate(263.0887f, 15.0095f, 100.1493f);
                        break;
                }
            }

            void JustSummoned(Creature* summoned)
            {
                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                switch (summoned->GetEntry())
                {
                    case 56332:
                        {
                            if (Creature* nozdormu = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_NOZDORMU]))
                            {
                                if (deafetedPlatformCount < 4)
                                    nozdormu->CastSpell(summoned, 105799, false, NULL, NULL, me->GetGUID());
                                else
                                    nozdormu->CastSpell(summoned, 107055, false, NULL, NULL, me->GetGUID());
                            }
                        }
                        break;
                    case 56262:
                        {
                            if (summoned->IsAIEnabled())
                            {
                                summoned->GetAI()->SetData(TYPE_ASSAULT_PLATFORM_ID, activePlatformId);
                                summoned->GetAI()->SetData(TYPE_NOZDORMU_STATE, platformState[TYPE_NOZDORMU]);
                            }
                        }
                        break;
                    case 56545:
                    case 56710:
                        break;
                    case 56724:
                        summoned->CastSpell(summoned, 106814, true);
                        break;
                    case 56311:
                        timeZoneGUID = summoned->GetGUID();
                        summoned->CastSpell(summoned, 105831, false);
                        return;
                    case NPC_ENCOUNTER_ALEXSTRASZA:
                        summoned->SetAnimKit(ANIM_KIT_1, 1731);
                        return;
                    case NPC_ENCOUNTER_KALECGOS:
                        summoned->SetAnimKit(ANIM_KIT_1, 1732);
                        return;
                    case NPC_ENCOUNTER_YSERA:
                        summoned->SetAnimKit(ANIM_KIT_1, 1733);
                        return;
                    default:
                        return;
                }

                summons.Summon(summoned);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealth() <= damage)
                    damage = 0;
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                me->CastSpell(me, 105451, false);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                EventDespawn();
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
                        case EVENT_ELEMENTIUM_METEOR:
                            sCreatureTextMgr->SendChat(me, EMOTE_ELEMENTIUM_BOLT, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            sCreatureTextMgr->SendChat(me, TALK_ELEMENTIUM_BOLT, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            me->CastSpell(me, 105651, false);
                            break;
                        case EVENT_REGENERATIVE_BLOOD:
                            {
                                if (!me->HasAura(105932))
                                    me->CastSpell(me, 105932, false);
                            }
                            break;
                        case EVENT_ASSAULT_ASPECTS:
                            sCreatureTextMgr->SendChat(me, EMOTE_ASSAULT_ASPECTS, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            me->CastSpell(me, 107018, false);
                            break;
                        case EVENT_CATACLYSM:
                            {
                                sCreatureTextMgr->SendChat(me, EMOTE_CATACLYSM, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                static const uint32 ExposeWeakness[4]=
                                {
                                    106624,
                                    106613,
                                    106600,
                                    106588,
                                };

                                if (Creature* aspect = ObjectAccessor::GetCreature(*me, aspectGUID[activePlatformId]))
                                {
                                    if (aspect->IsAlive())
                                    {
                                        aspect->CastStop();
                                        aspect->CastSpell((Unit*)NULL, ExposeWeakness[activePlatformId], false);
                                        sCreatureTextMgr->SendChat(aspect, ASPECT_TALK_CATACLYSM, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                    }
                                }

                                events.Reset();
                                me->CastSpell(me, 106523, false);
                            }
                            break;
                        case EVENT_TALK_PHASE_TWO:
                            sCreatureTextMgr->SendChat(me, EMOTE_PHASE_TWO, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            events.ScheduleEvent(EVENT_PHASE_TWO_1, 15000);
                            break;
                        case EVENT_PHASE_TWO_1:
                            me->CastCustomSpell(109727, SPELLVALUE_BASE_POINT0, ASPECT_TALK_PHASE_TWO, (Unit*)NULL, false);
                            events.ScheduleEvent(EVENT_PHASE_TWO_2, 14000);
                            break;
                        case EVENT_PHASE_TWO_2:
                            {
                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, aspectGUID[TYPE_THRALL]))
                                    sCreatureTextMgr->SendChat(thrall, THRALL_TALK_PHASE_TWO, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_madness_deathwing : public CreatureScript
{
    public:
        npc_madness_deathwing() : CreatureScript("npc_madness_deathwing") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_TIME_ZONE         = 1,
                EVENT_ELEMENTIUM_TERROR = 2,
                EVENT_IMPALING_TENTACLE = 3,
            };

            EventMap events;
            uint8 eventHealthPct;
            bool died;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
                SetImmuneToPullPushEffects(true);
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void Reset()
            {
                events.Reset();
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                eventHealthPct = 20;
                died = false;
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_SECOND_PHASE:
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                        me->CastSpell(me, 106843, false);
                        events.ScheduleEvent(EVENT_IMPALING_TENTACLE, 10000);
                        events.ScheduleEvent(EVENT_TIME_ZONE, 25000);
                        events.ScheduleEvent(EVENT_ELEMENTIUM_TERROR, 40000);
                        break;
                }
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                uint8 healthPctDamaged = uint8(100.f * (me->GetHealth() - damage) / me->GetMaxHealth());

                if (healthPctDamaged < eventHealthPct)
                {
                    int32 power = me->GetPower(POWER_ALTERNATE_POWER);
                    power += eventHealthPct - healthPctDamaged;

                    if (healthPctDamaged <= 15 && eventHealthPct > 15)
                    {
                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            if (summoner->IsAIEnabled())
                                summoner->GetAI()->SetData(TYPE_CAUTERIZE_PHASE_TWO_ID, 0);

                        if (IsHeroic())
                            me->CastSpell((Unit*)NULL, 109082, false);

                        power *= 2;
                    }
                    else if (healthPctDamaged <= 10 && eventHealthPct > 10)
                    {
                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            if (summoner->IsAIEnabled())
                                summoner->GetAI()->SetData(TYPE_CAUTERIZE_PHASE_TWO_ID, 1);

                        if (IsHeroic())
                            me->CastSpell((Unit*)NULL, 109082, false);

                        power *= 2;
                    }
                    else if (healthPctDamaged <= 5 && eventHealthPct > 5)
                    {
                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            if (summoner->IsAIEnabled())
                                summoner->GetAI()->SetData(TYPE_CAUTERIZE_PHASE_TWO_ID, 2);

                        if (IsHeroic())
                            me->CastSpell((Unit*)NULL, 109082, false);

                        power *= 2;
                    }

                    me->SetPower(POWER_ALTERNATE_POWER, power);
                    eventHealthPct = healthPctDamaged;
                }

                if (healthPctDamaged <= 2 || me->GetHealth() <= damage)
                {
                    uint32 maxDamage = me->GetHealth() - 1;

                    if (damage > maxDamage)
                        damage = maxDamage;

                    if (!died && attacker->GetTypeId() == TYPEID_PLAYER)
                    {
                        died = true;
                        DragonSoul::RemoveAllAurasFromCreature(me);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                        events.Reset();
                        me->CancelMissile(106776);
                        me->CancelMissile(106766);

                        if (Player* player = attacker->ToPlayer())
                            player->RewardPlayerAndGroupAtKill(me, false);

                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            if (summoner->IsAIEnabled())
                                summoner->GetAI()->DoAction(ACTION_FIGHT_OVER);
                    }
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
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
                        case EVENT_IMPALING_TENTACLE:
                            me->CastSpell(me, 106775, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                            events.ScheduleEvent(EVENT_IMPALING_TENTACLE, 90000);
                            break;
                        case EVENT_ELEMENTIUM_TERROR:
                            me->CastSpell(me, 106765, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                            events.ScheduleEvent(EVENT_ELEMENTIUM_TERROR, 90000);
                            break;
                        case EVENT_TIME_ZONE:
                            me->CastSpell((Unit*)NULL, 106761, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                            break;
                    }
                }
            }
        };
};

class npc_madness_aspect : public CreatureScript
{
    public:
        npc_madness_aspect() : CreatureScript("npc_madness_aspect") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void UpdateAI(uint32 diff) { }
        };
};

class npc_madness_limb : public CreatureScript
{
    public:
        npc_madness_limb() : CreatureScript("npc_madness_limb") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , summons(creature)
                , limbId(0)
            { }

            enum
            {
                ACTION_SET_ANIM = 1,
            };

            SummonList summons;
            uint32 limbId;

            void InitializeAI()
            {
                Reset();
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void Reset()
            {
                summons.DespawnAll();
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_LIMB_TENTACLE_DIED:
                        me->CastSpell(me, 108970, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SET_ANIM), me->m_Events.CalculateTime(2000));
                        break;
                    case ACTION_SET_ANIM:
                        me->SendMovementSetSplineAnim(Movement::FlyToGround);
                        me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                        break;
                    case ACTION_DESPAWN:
                        summons.DespawnAll();
                        break;
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_LIMB_ID)
                    limbId = data;
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seatId)
            {
                static const Position limbPos[4]=
                {
                    {-92.6332f, 58.7832f, -65.2829f, 0.f},
                    {-2.31850f, -1.3850f, 10.03170f, 0.f},
                    {-2.31850f, -1.3850f, 10.03170f, 0.f},
                    {-1.36580f, -5.1675f, 6.214600f, 0.f},
                };

                passenger->m_movementInfo.transport.pos.Relocate(limbPos[limbId]);
                enterPos.Relocate(limbPos[limbId]);
            }

            void SummonedCreatureDespawn(Creature* summon)
            {
                summons.Despawn(summon);
            }

            void JustSummoned(Creature* summoned)
            {
                if (summoned->GetEntry() == 57693)
                {
                    summoned->setActive(true);
                    summoned->EnterVehicle(me);
                }

                summons.Summon(summoned);
            }

            void JustDied(Unit* /*killer*/)
            {
                summons.DespawnAll();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_madness_tail_tentacle : public CreatureScript
{
    public:
        npc_madness_tail_tentacle() : CreatureScript("npc_madness_tail_tentacle") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_IDLE  = 1,
            };

            EventMap events;

            void InitializeAI()
            {
                Reset();
                me->SetReactState(REACT_PASSIVE);
                me->SetAnimKit(ANIM_KIT_3, 1716);
                me->setActive(true);
            }

            void Reset()
            {
                events.Reset();
            }

            void IsSummonedBy(Unit* /*summoner*/)
            {
                me->PlayOneShotAnimKit(1703);
                events.ScheduleEvent(EVENT_IDLE, 5000);
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_IDLE:
                            me->CastSpell(me, 106187, false);
                            break;
                    }
                }
            }
        };
};

class npc_madness_limb_tentacle : public CreatureScript
{
    public:
        npc_madness_limb_tentacle() : CreatureScript("npc_madness_limb_tentacle") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , summons(creature)
                , blood(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                EVENT_HEMORRHAGE                = 1,
                EVENT_ACTIVATE_BLOOD            = 2,
                EVENT_SUMMON_MUTATED_CORRUPTION = 3,
                EVENT_CORRUPTING_PARASITE       = 4,
                EVENT_SUMMON_REGENERATIVE_BLOOD = 5, // 5-10
            };

            InstanceScript* instance;
            SummonList summons;
            SummonList blood;
            EventMap events;
            uint8 limbId;
            uint8 eventHealthPct;
            ObjectGuid corruptionGUID;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
                SetImmuneToPullPushEffects(true);
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void Reset()
            {
                if (Creature* corruption = ObjectAccessor::GetCreature(*me, corruptionGUID))
                    me->Kill(corruption);

                corruptionGUID.Clear();
                eventHealthPct = 75;
                events.Reset();
                summons.DespawnAll();
                blood.DespawnAll();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void IsSummonedBy(Unit* /*summoner*/)
            {
                me->CastSpell(me, 107991, false);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_LIMB_TENTACLE_ACTIVATED:
                        me->CastSpell(me, 105401, false);
                        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 2);
                        events.ScheduleEvent(EVENT_SUMMON_MUTATED_CORRUPTION, 10000);
                        events.ScheduleEvent(EVENT_HEMORRHAGE, 90000);
                        break;
                    case ACTION_DESPAWN:
                        {
                            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                            summons.DespawnAll();
                            blood.DespawnAll();

                            if (Creature* corruption = ObjectAccessor::GetCreature(*me, corruptionGUID))
                                me->Kill(corruption);
                        }
                        break;
                }
            }

            void SummonedCreatureDespawn(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 56263:
                        blood.Despawn(summoned);
                        break;
                    default:
                        summons.Despawn(summoned);
                        break;
                }
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/)
            {
                switch (summoned->GetEntry())
                {
                    case 56263:
                        blood.Despawn(summoned);
                        summoned->DespawnOrUnsummon(2000);
                        break;
                    default:
                        summons.Despawn(summoned);
                        summoned->DespawnOrUnsummon(2000);
                        break;
                }
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (eventHealthPct && me->HealthBelowPctDamaged(eventHealthPct, damage))
                {
                    switch (eventHealthPct)
                    {
                        case 75:
                            eventHealthPct = 50;
                            break;
                        case 50:
                            eventHealthPct = 25;
                            break;
                        case 25:
                            eventHealthPct = 0;
                            break;
                    }

                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->SetData(TYPE_BLISTERING_TENTACLES_ID, limbId);

                    me->CastSpell(me, 105551, false);
                }
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seatId)
            {
                if (seatId > 5)
                    seatId = 0;

                static const Position ArmL[6]=
                {
                    {28.5690f, -11.250f, 5.890200f, 0.f},
                    {23.6436f, 10.3308f, 3.177595f, 0.f},
                    {24.8436f, 12.0708f, 4.557598f, 0.f},
                    {33.0690f, -8.3099f, 4.450201f, 0.f},
                    {31.4730f, -8.9700f, 7.312202f, 0.f},
                    {33.0690f, -8.2500f, 4.450201f, 0.f},
                };

                static const Position ArmR[6]=
                {
                    {22.5090f, -9.5100f, 6.010202f, 0.f},
                    {28.4436f, 12.1908f, 5.877600f, 0.f},
                    {31.4436f, 6.13080f, 4.077599f, 0.f},
                    {24.2490f, -11.910f, 6.130199f, 0.f},
                    {17.1090f, -7.1100f, 5.290203f, 0.f},
                    {25.4436f, 4.63080f, 4.557598f, 0.f},
                };

                static const Position Wings[6]=
                {
                    {1.2180f, -1.262f, -5.788999f, 0.f},
                    {2.1680f, 0.7380f, -6.759000f, 0.f},
                    {-1.822f, -4.362f, -6.898999f, 0.f},
                    {-3.842f, -4.262f, -6.219001f, 0.f},
                    {-1.262f, 3.7380f, -7.209001f, 0.f},
                    {0.2380f, -2.222f, -9.719000f, 0.f},
                };

                const Position* vehiclePos;

                switch (limbId)
                {
                    case 0:
                        vehiclePos = Wings;
                        break;
                    case 1:
                        vehiclePos = ArmL;
                        break;
                    case 2:
                        vehiclePos = ArmR;
                        break;
                    case 3:
                        vehiclePos = Wings;
                        break;
                    default:
                        return;
                }

                passenger->m_movementInfo.transport.pos.Relocate(vehiclePos[seatId]);
                enterPos.Relocate(vehiclePos[seatId]);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_LIMB_ID)
                    limbId = data;
            }

            void JustSummoned(Creature* summoned)
            {
                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                switch (summoned->GetEntry())
                {
                    case 56263:
                        {
                            blood.Summon(summoned);

                            if (blood.size() == 6)
                                events.ScheduleEvent(EVENT_ACTIVATE_BLOOD, 0);

                            if (summoned->IsAIEnabled())
                                summoned->GetAI()->SetData(TYPE_LIMB_ID, limbId);
                        }
                        break;
                    case 56188:
                        summons.Summon(summoned);
                        summoned->EnterVehicle(me);
                        break;
                    case 57479:
                        summons.Summon(summoned);
                        break;
                    case 56471:
                        {
                            corruptionGUID = summoned->GetGUID();

                            if (summoned->IsAIEnabled())
                                summoned->GetAI()->SetData(TYPE_LIMB_ID, limbId);
                        }
                        break;
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                events.Reset();
                summons.DespawnAll();
                blood.DespawnAll();

                if (Creature* corruption = ObjectAccessor::GetCreature(*me, corruptionGUID))
                    me->Kill(corruption);

                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->SetData(TYPE_DIED_LIMB_ID, limbId);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_HEMORRHAGE:
                            {
                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    if (summoner->IsAIEnabled())
                                        summoner->GetAI()->SetData(TYPE_SUMMON_HEMORRHAGE_ID, limbId);

                                if (IsHeroic())
                                    events.ScheduleEvent(EVENT_CORRUPTING_PARASITE, 10000);

                                events.ScheduleEvent(EVENT_SUMMON_REGENERATIVE_BLOOD + 0, 500);
                            }
                            break;
                        case EVENT_SUMMON_REGENERATIVE_BLOOD + 0:
                        case EVENT_SUMMON_REGENERATIVE_BLOOD + 1:
                        case EVENT_SUMMON_REGENERATIVE_BLOOD + 2:
                        case EVENT_SUMMON_REGENERATIVE_BLOOD + 3:
                        case EVENT_SUMMON_REGENERATIVE_BLOOD + 4:
                        case EVENT_SUMMON_REGENERATIVE_BLOOD + 5:
                            {
                                me->CastSpell((Unit*)NULL, 105863, false);
                                uint8 eventCount = eventId - EVENT_SUMMON_REGENERATIVE_BLOOD;

                                if (eventCount < 5)
                                    events.ScheduleEvent(EVENT_SUMMON_REGENERATIVE_BLOOD + eventCount + 1, 500);
                            }
                            break;
                        case EVENT_ACTIVATE_BLOOD:
                            {
                                for (SummonList::const_iterator itr = blood.begin(); itr != blood.end(); ++itr)
                                    if (Creature* creature = ObjectAccessor::GetCreature(*me, *itr))
                                        if (creature->GetEntry() == 56263 && creature->IsAIEnabled())
                                            creature->GetAI()->SetData(TYPE_BLOOD_STATE_ENERGY, DATA_ENABLED);
                            }
                            break;
                        case EVENT_SUMMON_MUTATED_CORRUPTION:
                            {
                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    if (summoner->IsAIEnabled())
                                        summoner->GetAI()->SetData(TYPE_SUMMON_CORRUPTION_ID, limbId);

                                if (IsHeroic())
                                    me->CastSpell((Unit*)NULL, 108597, false);
                            }
                            break;
                        case EVENT_CORRUPTING_PARASITE:
                            me->CastSpell((Unit*)NULL, 108597, false);
                            break;
                    }
                }
            }
        };
};

class npc_madness_mutated_corruption : public CreatureScript
{
    public:
        npc_madness_mutated_corruption() : CreatureScript("npc_madness_mutated_corruption") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                EVENT_CRUSH         = 1,
                EVENT_IMPALE        = 2,
                EVENT_IMPALE_ASPECT = 3,
            };

            InstanceScript* instance;
            EventMap events;
            uint8 limbId;
            bool impaleAllowed = false;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                Reset();
                SetCombatMovement(false);
                SetImmuneToPullPushEffects(true);
                me->setActive(true);
            }

            void Reset()
            {
                events.Reset();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_LIMB_ID)
                    limbId = data;
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_LIMB_ID)
                    return limbId;

                return 0;
            }

            void JustSummoned(Creature* summoned)
            {
                if (summoned->GetEntry() == 56581)
                {
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();
                    me->SetFacingToObject(summoned);
                    me->CastSpell(summoned, 106385, false);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
                events.ScheduleEvent(EVENT_CRUSH, urand(3500, 7000));
                events.ScheduleEvent(EVENT_IMPALE, 10000);
                events.ScheduleEvent(EVENT_IMPALE_ASPECT, 4000);
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                me->DespawnOrUnsummon(10000);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void UpdateAI(uint32 diff)
            {
                if (!MadnessOfDeathwing::UpdateVictim(me, limbId))
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                Unit* victim = me->GetVictim();
                if (impaleAllowed && (!victim || !me->IsWithinMeleeRange(victim)))
                {
                    if (Creature* aspect = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ACTIVE_ASPECT_GUID)))
                        DoCast(aspect, 107029);
                    return;
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CRUSH:
                            {
                                me->CastSpell((Unit*)NULL, 106382, false);
                                events.ScheduleEvent(EVENT_CRUSH, urand(7000, 14000));
                            }
                            break;
                        case EVENT_IMPALE:
                            {
                                if (Unit* vitim = me->GetVictim())
                                    me->CastSpell(vitim, 106400, false);  

                                events.ScheduleEvent(EVENT_IMPALE, 35000);
                            }
                            break;
                        case EVENT_IMPALE_ASPECT:
                            impaleAllowed = true;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_madness_regenerative_blood : public CreatureScript
{
    public:
        npc_madness_regenerative_blood() : CreatureScript("npc_madness_regenerative_blood") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , limbId(0)
                , bloodState(DATA_DISABLED)
            { }

            enum
            {
                EVENT_CHASE_PLAYER  = 1,
            };

            EventMap events;
            uint8 limbId;
            uint8 bloodState;

            void InitializeAI()
            {
                Reset();
                me->setPowerType(POWER_ENERGY);
                me->SetMaxPower(POWER_ENERGY, 100);
                me->SetPower(POWER_ENERGY, 0);
                SetCombatMovement(false);
                me->SetAnimKit(ANIM_KIT_1, 1731);
                me->setActive(true);
            }

            void Reset()
            {
                events.Reset();
            }

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case TYPE_LIMB_ID:
                        limbId = data;
                        break;
                    case TYPE_BLOOD_STATE_ENERGY:
                        bloodState = data;
                        break;
                }
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_BLOOD_STATE_ENERGY)
                    return bloodState;

                return 0;
            }

            void ChasePlayer()
            {
                if (Unit* target = me->GetVictim())
                {
                    if (!me->IsWithinMeleeRange(target))
                    {
                        float x, y, z;
                        target->GetNearPoint2D(x, y, 1.0f, target->GetAngle(me));
                        z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, PlatformCenter[limbId][2] + 10.f, true);
                        Movement::MoveSplineInit init(me);
                        init.MoveTo(x, y, z, false);
                        init.SetFacing(target);
                        init.Launch();
                    }
                }
                else if (me->isMoving())
                    me->StopMoving();
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_CHASE_PLAYER, 0);
            }

            void UpdateAI(uint32 diff)
            {
                if (!MadnessOfDeathwing::UpdateVictim(me, limbId))
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_CHASE_PLAYER)
                {
                    ChasePlayer();
                    events.ScheduleEvent(EVENT_CHASE_PLAYER, 250);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_madness_blistering_tentacle : public CreatureScript
{
    public:
        npc_madness_blistering_tentacle() : CreatureScript("npc_madness_blistering_tentacle") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            bool died;

            void InitializeAI()
            {
                if (roll_chance_i(75))
                {
                    static const uint16 AnimKit[3]=
                    {
                        1731,
                        1732,
                        1733,
                    };

                    me->SetReactState(REACT_PASSIVE);
                    me->SetAnimKit(ANIM_KIT_1, 1731);
                }

                Reset();
                SetCombatMovement(false);
                SetImmuneToPullPushEffects(true);
                me->setActive(true);
            }

            void Reset()
            {
                died = false;
            }

            void IsSummonedBy(Unit* summoner)
            {
                if (Vehicle* vehicle = summoner->GetVehicleKit())
                {
                    for (uint8 i = 0; i < 7; ++i)
                    {
                        if (vehicle->HasEmptySeat(i))
                        {
                            me->EnterVehicle(summoner, i);
                            return;
                        }
                    }

                    me->DespawnOrUnsummon();
                }
            }

            bool IsImmunedToSpellEffect(SpellInfo const* spellInfo, uint32 index) const
            {
                if (spellInfo->Effects[index].IsTargetingArea())
                {
                    uint32 cauterizeSpellEntry = sSpellMgr->GetSpellIdForDifficulty(105569, me);
                    return spellInfo->Id != cauterizeSpellEntry;
                }

                return CreatureAI::IsImmunedToSpellEffect(spellInfo, index);
            }

            bool IsImmunedToChainEffect(SpellInfo const* /*spellInfo*/) const
            {
                return true;
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    damage = 0;

                    if (!died)
                    {
                        died = true;
                        DragonSoul::RemoveAllAurasFromCreature(me);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                        me->SetObjectScale(0.1f);
                        me->PlayOneShotAnimKit(1704);
                        me->DespawnOrUnsummon(1000);
                    }
                }
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_madness_elementium_bolt : public CreatureScript
{
    public:
        npc_madness_elementium_bolt() : CreatureScript("npc_madness_elementium_bolt") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_ENTER_VEHICLE        = 1,
                ACTION_METEOR_MOVE          = 2,
                ACTION_MOVE_THROUGH_TIME    = 3,
                ACTION_MOVE_BOOM            = 4,
                ACTION_BOOM                 = 5,
                ACTION_DESPAWN              = 6,
            };

            uint8 platformId;
            bool nozdormu;
            bool boom;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
                SetImmuneToPullPushEffects(true);
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void Reset()
            {
                boom = false;
                nozdormu = false;
                platformId = 0;
            }

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case TYPE_ASSAULT_PLATFORM_ID:
                        platformId = data;
                        break;
                    case TYPE_NOZDORMU_STATE:
                        nozdormu = bool(data != DONE);
                        break;
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ELEMENTIUM_METEOR:
                        me->NearTeleportTo(-11929.83f, 12035.63f, 60.45797f, 2.164208f, true);
                        if (Creature* platform = ObjectAccessor::GetCreature(*me, me->GetInstanceScript()->GetGuidData(TYPE_ACTIVE_PLATFORM_GUID)))
                            platform->CastSpell(platform, 106242, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, nozdormu ? ACTION_METEOR_MOVE : ACTION_MOVE_BOOM), me->m_Events.CalculateTime(200));
                        break;
                    case ACTION_METEOR_MOVE:
                        {
                            static const Position MovePos[4]=
                            {
                                { -12110.38f, 12074.37f, 6.96521f, 0.0f },
                                { -12087.66f, 12152.32f, 2.34034f, 0.0f },
                                { -12025.88f, 12206.73f, -0.6406f, 0.0f },
                                { -11956.88f, 12258.96f, 5.36195f, 0.0f },
                            };

                            Movement::MoveSplineInit init(me);
                            init.MoveTo(MovePos[platformId].GetPositionX(), MovePos[platformId].GetPositionY(), MovePos[platformId].GetPositionZ(), false);
                            init.SetWalk(false);
                            init.SetFly();
                            init.SetVelocity(40.0f);
                            init.Launch();
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_THROUGH_TIME), me->m_Events.CalculateTime(me->GetSplineDuration() - 100));
                        }
                        break;
                    case ACTION_MOVE_THROUGH_TIME:
                        {
                            me->SetAnimKit(ANIM_KIT_1, 1730);

                            static const Position MovePos[4]=
                            {
                                { -12129.70f, 12078.52f, 5.392315f, 0.0f },
                                { -12103.51f, 12164.05f, 0.333564f, 0.0f },
                                { -12035.51f, 12223.88f, -3.06753f, 0.0f },
                                { -11959.26f, 12278.64f, 4.414875f, 0.0f },
                            };

                            Movement::MoveSplineInit init(me);
                            init.MoveTo(MovePos[platformId].GetPositionX(), MovePos[platformId].GetPositionY(), MovePos[platformId].GetPositionZ(), false);
                            init.SetWalk(false);
                            init.SetFly();
                            init.SetVelocity(2.5f);
                            init.Launch();
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_BOOM), me->m_Events.CalculateTime(me->GetSplineDuration() - 100));
                        }
                        break;
                    case ACTION_MOVE_BOOM:
                        {
                            me->SetAnimKit(ANIM_KIT_1, 0);
                            Movement::MoveSplineInit init(me);
                            init.MoveTo(PlatformSP[platformId].GetPositionX(), PlatformSP[platformId].GetPositionY(), PlatformSP[platformId].GetPositionZ(), false);
                            init.SetWalk(false);
                            init.SetFly();
                            init.SetVelocity(40.0f);
                            init.Launch();

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BOOM), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        }
                        break;
                    case ACTION_BOOM:
                        {
                            me->CastStop();
                            me->StopMoving();
                            me->CastSpell(me, 110628, false);
                            me->CastSpell((Unit*)NULL, 105723, false);
                            me->CastSpell((Unit*)NULL, 106991, false);
                            if (Creature* platform = ObjectAccessor::GetCreature(*me, me->GetInstanceScript()->GetGuidData(TYPE_ACTIVE_PLATFORM_GUID)))
                                platform->RemoveAurasDueToSpell(106242);
                        }
                        break;
                    case ACTION_DESPAWN:
                        {
                            if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                if (summoner->IsAIEnabled())
                                    summoner->GetAI()->DoAction(ACTION_DESPAWN_METEOR);

                            if (Creature* platform = ObjectAccessor::GetCreature(*me, me->GetInstanceScript()->GetGuidData(TYPE_ACTIVE_PLATFORM_GUID)))
                                platform->RemoveAurasDueToSpell(106242);

                            me->DespawnOrUnsummon();
                        }
                        break;
                }
            }

            void JustSummoned(Creature* summoned)
            {
                if (summoned->GetEntry() == 56545)
                {
                    if (Creature* summoner = me->ToTempSummon()->GetSummonerCreature())
                        if (summoner->IsAIEnabled())
                            summoner->AI()->JustSummoned(summoned);

                    summoned->CastSpell(summoned, 106273, false);
                    float x, y, z, o;
                    summoned->GetPosition(x, y, z, o);
                    me->NearTeleportTo(x, y, z, o, true);
                    me->EnterVehicle(summoned);
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    damage = 0;

                    if (!boom)
                    {
                        boom = true;
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                        me->CastSpell(me, 110263, true);
                        me->CastSpell(me, 110663, false);
                        me->RemoveAura(110628);
                        me->DespawnOrUnsummon(2000);
                        me->m_Events.KillAllEvents(false);

                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            summoner->m_Events.AddEvent(new DelayEventDoAction(summoner, ACTION_DESPAWN_METEOR), me->m_Events.CalculateTime(1000));
                    }
                }
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_madness_elementium_terror : public CreatureScript
{
    public:
        npc_madness_elementium_terror() : CreatureScript("npc_madness_elementium_terror") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , currentPlatformId(TYPE_YSERA)
            { }

            enum
            {
                EVENT_CHASE_PLAYER          = 1,
                EVENT_JUMP_TO_NEW_PLATFORM  = 2,
                EVENT_CHECK_JUMP_PLAYER     = 3,
            };

            EventMap events;
            EventMap specialEvents;
            uint8 currentPlatformId;
            bool changingPlatform;

            void InitializeAI()
            {
                Reset();
                SetCombatMovement(false);
                me->setActive(true);
            }

            void Reset()
            {
                changingPlatform = false;
                events.Reset();
                specialEvents.Reset();
            }

            void ChasePlayer()
            {
                if (Unit* target = me->GetVictim())
                {
                    if (!me->IsWithinMeleeRange(target))
                    {
                        float x, y, z;
                        target->GetNearPoint2D(x, y, 1.0f, target->GetAngle(me));
                        z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, PlatformCenter[TYPE_YSERA][2] + 10.f, true);
                        Movement::MoveSplineInit init(me);
                        init.MoveTo(x, y, z, false);
                        init.SetFacing(target);
                        init.SetWalk(false);
                        init.Launch();
                    }
                }
                else if (me->isMoving())
                    me->StopMoving();
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                specialEvents.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_CHASE_PLAYER, 0);
                specialEvents.ScheduleEvent(EVENT_CHECK_JUMP_PLAYER, 0);
            }

            void UpdateAI(uint32 diff)
            {
                if (!changingPlatform && !MadnessOfDeathwing::UpdateVictim(me, currentPlatformId))
                {
                    specialEvents.Update(diff);

                    if (specialEvents.ExecuteEvent() == EVENT_CHECK_JUMP_PLAYER)
                    {
                        uint8 platformPlayers[4];
                        memset(&platformPlayers, 0, sizeof(platformPlayers));
                        const Map::PlayerList &players = me->GetMap()->GetPlayers();

                        if (players.isEmpty())
                            return;

                        static const float platformAngles[3]=
                        {
                            1.920949f,
                            2.225058f,
                            2.564127f,
                        };

                        static const float DeathwingCoord[2]=
                        {
                            -11903.930f,
                            11989.140f,
                        };

                        for(Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                        {
                            if (Player* target = itr->GetSource())
                            {
                                if (!target->IsAlive() || target->GetAreaId() != 5893)
                                    continue;

                                uint8 index = 0;
                                float dx = target->GetPositionX() - DeathwingCoord[0];
                                float dy = target->GetPositionY() - DeathwingCoord[1];

                                float angle = atan2(dy, dx);
                                angle = (angle >= 0) ? angle : 2 * M_PI + angle;

                                if (angle > platformAngles[2])
                                    index = 0;
                                else if (angle > platformAngles[1])
                                    index = 1;
                                else if (angle > platformAngles[0])
                                    index = 2;
                                else
                                    index = 3;

                                ++platformPlayers[index];
                            }
                        }

                        uint8 selectedIndex = 0;
                        uint8 playersCount = platformPlayers[selectedIndex];

                        for (uint8 i = 1; i < 4; ++i)
                        {
                            if (platformPlayers[selectedIndex] < platformPlayers[i])
                            {
                                selectedIndex = i;
                                playersCount = platformPlayers[i];
                            }
                        }

                        if (playersCount > 0 && selectedIndex != currentPlatformId)
                        {
                            changingPlatform = true;
                            currentPlatformId = selectedIndex;
                            float x, y, z, o;
                            PlatformSP[selectedIndex].GetPosition(x, y, z, o);
                            me->NearTeleportTo(x, y, z, o);
                            me->CastSpell(me, 19484, true);
                            events.Reset();
                            events.ScheduleEvent(EVENT_JUMP_TO_NEW_PLATFORM, 1000);
                        }

                        specialEvents.ScheduleEvent(EVENT_CHECK_JUMP_PLAYER, 500);
                    }

                    return;
                }

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CHASE_PLAYER:
                            ChasePlayer();
                            events.ScheduleEvent(EVENT_CHASE_PLAYER, 250);
                            break;
                        case EVENT_JUMP_TO_NEW_PLATFORM:
                            changingPlatform = false;
                            events.ScheduleEvent(EVENT_CHASE_PLAYER, 250);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_madness_elementium_fragment : public CreatureScript
{
    public:
        npc_madness_elementium_fragment() : CreatureScript("npc_madness_elementium_fragment") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void InitializeAI()
            {
                SetCombatMovement(false);
                SetImmuneToPullPushEffects(true);
                me->setActive(true);
            }
        };
};

class npc_madness_corrupting_parasite : public CreatureScript
{
    public:
        npc_madness_corrupting_parasite() : CreatureScript("npc_madness_corrupting_parasite") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_UNSTABLE_CORRUPTION  = 1,
            };

            void InitializeAI()
            {
                me->CastSpell(me, 108628, false);
                SetImmuneToPullPushEffects(true);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_HIDE_NAMEPLATE);
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_PARASITIC_BACKLASH:
                        {
                            me->CastSpell(me, 108641, false);
                            me->CastSpell((Unit*)NULL, 108787, false);

                            if (InstanceScript* instance = me->GetInstanceScript())
                                if (Unit* deathwing = ObjectAccessor::GetUnit(*me, instance->GetGuidData(TYPE_MADNESS_OF_DEATHWING)))
                                    if (deathwing->IsAIEnabled())
                                        deathwing->GetAI()->DoAction(ACTION_PARASITIC_BACKLASH);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_UNSTABLE_CORRUPTION), me->m_Events.CalculateTime(1000));
                        }
                        break;
                    case ACTION_UNSTABLE_CORRUPTION:
                        {
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            me->RemoveFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_HIDE_NAMEPLATE);

                            for (uint8 i = 0; i < 4; ++i)
                                if (Creature* tentacle = me->SummonCreature(57480, *me))
                                    tentacle->EnterVehicle(me, i);

                            me->CastSpell(me, 108813, false);
                        }
                        break;
                }
            }
        };
};

class npc_madness_corrupting_parasite_tentacle : public CreatureScript
{
    public:
        npc_madness_corrupting_parasite_tentacle() : CreatureScript("npc_madness_corrupting_parasite_tentacle") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
            }

            void OnControlVehicle(Unit* /*base*/, int8 /*seatId*/, bool apply)
            {
                if (!apply)
                    me->DespawnOrUnsummon();
            }
        };
};

class npc_madness_thrall : public CreatureScript
{
    public:
        npc_madness_thrall() : CreatureScript("npc_madness_thrall") { }

    private:
        enum
        {
            ACTION_DEATHWING_FIGHT  = 1001,
        };

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
        {
            player->CLOSE_GOSSIP_MENU();

            if (action == ACTION_DEATHWING_FIGHT)
            {
                if (InstanceScript* instance = creature->GetInstanceScript())
                {
                    if (instance->GetData(TYPE_MADNESS_OF_DEATHWING) == NOT_STARTED)
                    {
                        instance->SetData(TYPE_MADNESS_OF_DEATHWING, IN_PROGRESS);
                        creature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    }
                }
            }

            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature)
        {
            if (player->IsInCombat())
                return false;

            if (InstanceScript* instance = creature->GetInstanceScript())
                if (instance->GetData(TYPE_MADNESS_OF_DEATHWING) == NOT_STARTED)
                    player->ADD_GOSSIP_ITEM_EXTENDED(0, "Inconceivable! He couldn't possibly be alive!", GOSSIP_SENDER_MAIN, ACTION_DEATHWING_FIGHT, "Do you want to start the encounter?", 0, false);

            player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
            return true;
        }
};

class npc_madness_congealing_blood : public CreatureScript
{
    public:
        npc_madness_congealing_blood() : CreatureScript("npc_madness_congealing_blood") { }

    private:
        class CongealingBloodCheck
        {
            public:
                CongealingBloodCheck(WorldObject const& obj, float range)
                    : i_obj(obj)
                    , i_range(range)
                { }

                bool operator()(Creature* u)
                {
                    if (u->GetEntry() == 57788 &&
                        u->IsAIEnabled() &&
                        u->GetAI()->GetData(TYPE_CONGEALING_BLOOD) == DATA_CONGEALING_BLOOD_MOVE &&
                        i_obj.IsWithinDistInMap(u, i_range))
                    {
                        i_range = i_obj.GetDistance(u); // use found unit range as new range limit for next check
                        return true;
                    }
                    return false;
                }

                float GetLastRange() const { return i_range; }

            private:
                WorldObject const& i_obj;
                float  i_range;

                // prevent clone this object
                CongealingBloodCheck(CongealingBloodCheck const&);
        };

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_HEAL_BOSS = 1,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void Reset()
            {
                events.Reset();
            }

            void IsSummonedBy(Unit* /*summoner*/)
            {
                Creature* target = NULL;
                CongealingBloodCheck checker(*me, 150.f);
                Trinity::CreatureLastSearcher<CongealingBloodCheck> searcher(me, target, checker);
                Trinity::VisitAllNearbyObjects(me, 150.f, searcher);

                if (target)
                {
                    float x, y, z;
                    target->GetPosition(x, y, z);

                    Movement::MoveSplineInit init(me);
                    init.MoveTo(x, y, z, false);
                    init.SetVelocity(2.5f);
                    init.Launch();
                    events.ScheduleEvent(EVENT_HEAL_BOSS, me->GetSplineDuration());
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_HEAL_BOSS)
                {
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                    me->SetDisplayId(11686);
                    me->DespawnOrUnsummon(2000);
                    me->CastSpell((Unit*)NULL, 109102, false);
                }
            }
        };
};

class npc_madness_congealing_blood_target : public CreatureScript
{
    public:
        npc_madness_congealing_blood_target() : CreatureScript("npc_madness_congealing_blood_target") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , congealingBloodData(0)
            { }

            uint8 congealingBloodData;

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_CONGEALING_BLOOD)
                    congealingBloodData = data;
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_CONGEALING_BLOOD)
                    return congealingBloodData;

                return 0;
            }
        };
};

class at_madness_jump_pad : public AreaTriggerScript
{
    public:
        at_madness_jump_pad() : AreaTriggerScript("at_madness_jump_pad") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* trigger)
        {
            for (auto const &eff : player->GetAuraEffectsByType(SPELL_AURA_DUMMY))
                if (std::binary_search(std::begin(JumpAuraEntry), std::end(JumpAuraEntry), eff->GetId()))
                    return false;

            if (InstanceScript* instance = player->GetInstanceScript())
            {
                uint8 triggerId;

                switch (trigger->id)
                {
                    case 7110:
                    case 7315:
                        triggerId = 0;
                        break;
                    case 7111:
                    case 7316:
                        triggerId = 1;
                        break;
                    case 7112:
                    case 7317:
                        triggerId = 2;
                        break;
                    case 7113:
                    case 7318:
                        triggerId = 3;
                        break;
                    case 7114:
                    case 7319:
                        triggerId = 4;
                        break;
                    case 7115:
                    case 7320:
                        triggerId = 5;
                        break;
                    default:
                        return false;
                }

                if (Creature* jumpPad = ObjectAccessor::GetCreature(*player, instance->GetGuidData(TYPE_JUMP_PAD + triggerId)))
                {
                    static const uint32 JumpSpellEntry[6]=
                    {
                        106666,
                        106669,
                        106671,
                        106673,
                        106675,
                        106677,
                    };

                    jumpPad->CastSpell(player, JumpSpellEntry[triggerId], false);
                }
            }

            return false;
        }
};

class spell_madness_carrying_winds : public SpellScriptLoader
{
    public:
        spell_madness_carrying_winds() : SpellScriptLoader("spell_madness_carrying_winds") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_carrying_winds_jump : public SpellScriptLoader
{
    public:
        spell_madness_carrying_winds_jump() : SpellScriptLoader("spell_madness_carrying_winds_jump") { }

    private:
        class AfterJumpEvent : public BasicEvent
        {
            public:
                AfterJumpEvent(Unit* caster, uint32 spellEntry)
                    : caster_(caster)
                    , spellEntry_(spellEntry)
                { }

                bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
                {
                    caster_->CastSpell(caster_, spellEntry_, true);
                    return true;
                }

            private:
                Unit* caster_;
                uint32 spellEntry_;
        };

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void UpdateDest(SpellEffIndex /*effIndex*/)
            {
                if (Unit* caster = GetCaster())
                {
                    Position jumpPos;
                    GetExplTargetDest()->GetPosition(&jumpPos);
                    caster->MovePosition(jumpPos, frand(0.f, 3.f), frand(-M_PI, M_PI));
                    const_cast<WorldLocation*>(GetExplTargetDest())->Relocate(jumpPos);
                    GetHitDest()->Relocate(jumpPos);
                }
            }

            void PreventDefaultTriggerEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    caster->m_Events.AddEvent(new AfterJumpEvent(caster, GetSpellInfo()->Effects[EFFECT_0].TriggerSpell), caster->m_Events.CalculateTime(caster->GetSplineDuration()));
            }

            void Register()
            {
                OnEffectHit += SpellEffectFn(spell_script_impl::PreventDefaultTriggerEffect, EFFECT_0, SPELL_EFFECT_JUMP_DEST);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_limb_emerge_visual : public SpellScriptLoader
{
    public:
        spell_madness_limb_emerge_visual() : SpellScriptLoader("spell_madness_limb_emerge_visual") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    caster->PlayOneShotAnimKit(1703);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_assault_aspects : public SpellScriptLoader
{
    public:
        spell_madness_assault_aspects() : SpellScriptLoader("spell_madness_assault_aspects") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    if (Creature* deathwing = caster->ToCreature())
                    {
                        if (!deathwing->IsAIEnabled())
                            return;

                        uint8 platformPlayers[4];
                        memset(&platformPlayers, 0, sizeof(platformPlayers));

                        static const float platformAngles[3]=
                        {
                            1.920949f,
                            2.225058f,
                            2.564127f,
                        };

                        static const float DeathwingCoord[2]=
                        {
                            -11903.930f,
                            11989.140f,
                        };

                        for (WorldObjectList::const_iterator itr = targets.begin(); itr != targets.end(); ++itr)
                        {
                            if (Unit* target = (*itr)->ToUnit())
                            {
                                if (!target->IsAlive())
                                    continue;

                                uint8 index = 0;
                                float dx = target->GetPositionX() - DeathwingCoord[0];
                                float dy = target->GetPositionY() - DeathwingCoord[1];

                                float angle = atan2(dy, dx);
                                angle = (angle >= 0) ? angle : 2 * M_PI + angle;

                                if (angle > platformAngles[2])
                                    index = 0;
                                else if (angle > platformAngles[1])
                                    index = 1;
                                else if (angle > platformAngles[0])
                                    index = 2;
                                else
                                    index = 3;

                                ++platformPlayers[index];
                            }
                        }

                        int8 index = -1;
                        int8 count = -1;

                        for (uint8 i = 0; i < 4; ++i)
                        {
                            if (deathwing->GetAI()->GetData(TYPE_PLATFORM_STATE + i) == NOT_STARTED)
                            {
                                if (count < platformPlayers[i])
                                {
                                    count = platformPlayers[i];
                                    index = i;
                                }
                            }
                        }

                        deathwing->GetAI()->SetData(TYPE_ASSAULT_PLATFORM_ID, index);
                    }
                }
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_face_trigger : public SpellScriptLoader
{
    public:
        spell_madness_face_trigger() : SpellScriptLoader("spell_madness_face_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    caster->CastSpell(caster, FaceSpellEntry[GetEffectValue()], false);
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

class spell_madness_elementium_meteor : public SpellScriptLoader
{
    public:
        spell_madness_elementium_meteor() : SpellScriptLoader("spell_madness_elementium_meteor") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_ELEMENTIUM_METEOR);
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

class spell_madness_regenerative_blood_periodic : public SpellScriptLoader
{
    public:
        spell_madness_regenerative_blood_periodic() : SpellScriptLoader("spell_madness_regenerative_blood_periodic") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandleEffectPeriodic(AuraEffect const* aurEff)
            {
                if (Unit* caster = GetTarget())
                    caster->CastSpell((Unit*)NULL, 105934, true);
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_madness_regenerative_blood : public SpellScriptLoader
{
    public:
        spell_madness_regenerative_blood() : SpellScriptLoader("spell_madness_regenerative_blood") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

        public:
            spell_script_impl()
                : scale(false)
                , heal(false)
            { }

        private:
            bool scale;
            bool heal;

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    if (Unit* caster = GetCaster())
                        caster->RemoveAura(105932);

                targets.remove_if(MadnessOfDeathwing::TypeFilter(TYPE_BLOOD_STATE_ENERGY, DATA_ENABLED, false));
            }

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Creature* target = GetHitCreature())
                {
                    target->SetPower(POWER_ENERGY, target->GetPower(POWER_ENERGY) + 10);

                    if (!scale && target->GetPower(POWER_ENERGY) >= 70)
                        scale = true;

                    if (!heal && target->GetPower(POWER_ENERGY) == 100)
                        heal = true;
                }
            }

            void HandleAfterCast()
            {
                if (Unit* caster = GetCaster())
                {
                    if (heal)
                        caster->CastSpell((Unit*)NULL, 105937, true);

                    if (scale)
                        caster->CastSpell((Unit*)NULL, 105969, true);
                }
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
                AfterCast += SpellCastFn(spell_script_impl::HandleAfterCast);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_regenerative_blood_scale : public SpellScriptLoader
{
    public:
        spell_madness_regenerative_blood_scale() : SpellScriptLoader("spell_madness_regenerative_blood_scale") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            class TypeFilter
            {
                public:
                    TypeFilter() { }

                    bool operator()(WorldObject* object)
                    {
                        if (Unit* target = object->ToUnit())
                        {
                            if (target->IsAIEnabled())
                                if (target->GetAI()->GetData(TYPE_BLOOD_STATE_ENERGY) == DATA_DISABLED)
                                    return true;

                            if (target->GetPower(POWER_ENERGY) >= 70)
                                return false;
                        }

                        return true;
                    }
            };

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove_if(TypeFilter());
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_regenerative_blood_heal : public SpellScriptLoader
{
    public:
        spell_madness_regenerative_blood_heal() : SpellScriptLoader("spell_madness_regenerative_blood_heal") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            class TypeFilter
            {
                public:
                    TypeFilter() { }

                    bool operator()(WorldObject* object)
                    {
                        if (Unit* target = object->ToUnit())
                        {
                            if (target->IsAIEnabled())
                                if (target->GetAI()->GetData(TYPE_BLOOD_STATE_ENERGY) == DATA_DISABLED)
                                    return true;

                            if (target->GetPower(POWER_ENERGY) == 100)
                                return false;
                        }

                        return true;
                    }
            };

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove_if(TypeFilter());
            }

            void ExtraEffect(SpellEffIndex effIndex)
            {
                if (Creature* target = GetHitCreature())
                    target->SetPower(POWER_ENERGY, 0);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_HEAL_PCT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_spawn_blistering_tentacles : public SpellScriptLoader
{
    public:
        spell_madness_spawn_blistering_tentacles() : SpellScriptLoader("spell_madness_spawn_blistering_tentacles") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    for (uint8 i = 0; i < 6; ++i)
                        caster->CastSpell((Unit*)NULL, 105549, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_elementium_blast : public SpellScriptLoader
{
    public:
        spell_madness_elementium_blast() : SpellScriptLoader("spell_madness_elementium_blast") {}

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void CorrectDamage(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                float dist = caster->GetDistance(target);

                if (dist > 70.f)
                    dist = 70.f;

                float reducePct = 1.0f - caster->GetDistance(target) / 100;
                SetHitDamage(int32(GetHitDamage() * reducePct));
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CorrectDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_crush : public SpellScriptLoader
{
    public:
        spell_madness_crush() : SpellScriptLoader("spell_madness_crush") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            class PlatformFilter
            {
                public:
                    PlatformFilter(uint8 platformId)
                        : _platformId(platformId)
                    { }

                    bool operator()(WorldObject* object)
                    {
                        if (Unit* target = object->ToUnit())
                            return !MadnessOfDeathwing::IsPlayerOnPlatform(target, _platformId);

                        return true;
                    }

                private:
                    uint8 _platformId;
            };

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    if (Creature* creature = caster->ToCreature())
                    {
                        if (!creature->IsAIEnabled())
                            return;

                        targets.remove_if(PlatformFilter(creature->GetAI()->GetData(TYPE_LIMB_ID)));
                    }
                }

                Trinity::Containers::RandomResizeList(targets, 1);

                if (targets.empty())
                    FinishCast(SPELL_FAILED_DONT_REPORT);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_burning_blood : public SpellScriptLoader
{
    public:
        spell_madness_burning_blood() : SpellScriptLoader("spell_madness_burning_blood") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void HandleTick(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* caster = GetTarget())
                {
                    uint32 stackAmount = 100 - caster->GetHealthPct();

                    if (GetStackAmount() != stackAmount)
                        SetStackAmount(stackAmount);

                    if (stackAmount >= 10)
                    {
                        uint32 triggerId = GetSpellInfo()->Effects[EFFECT_0].TriggerSpell;
                        const SpellInfo* spellInfo = sSpellMgr->GetSpellInfo(triggerId);

                        if (spellInfo)
                        {
                            uint32 damage = spellInfo->Effects[EFFECT_0].BasePoints;
                            caster->CastCustomSpell(triggerId, SPELLVALUE_BASE_POINT0, damage * stackAmount, (Unit*)NULL, true);
                        }
                    }
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_madness_agonizing_pain : public SpellScriptLoader
{
    public:
        spell_madness_agonizing_pain() : SpellScriptLoader("spell_madness_agonizing_pain") {}

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void CorrectDamage(SpellEffIndex /*effIndex*/)
            {
                if (Unit* target = GetHitUnit())
                    SetHitDamage(int32(target->GetMaxHealth() * 0.2f));
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CorrectDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_summon_elementium_terror : public SpellScriptLoader
{
    public:
        spell_madness_summon_elementium_terror() : SpellScriptLoader("spell_madness_summon_elementium_terror") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* originalCaster = GetOriginalCaster();

                if (caster && originalCaster)
                    for (uint8 i = 0; i < 2; ++i)
                        caster->CastSpell((Unit*)NULL, GetSpellInfo()->Effects[effIndex].BasePoints, true, NULL, NULL, originalCaster->GetGUID());
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_summon_summon_impaling_tentacle : public SpellScriptLoader
{
    public:
        spell_madness_summon_summon_impaling_tentacle() : SpellScriptLoader("spell_madness_summon_summon_impaling_tentacle") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* originalCaster = GetOriginalCaster();

                if (caster && originalCaster)
                {
                    uint8 count = caster->GetMap()->Is25ManRaid() ? 8 : 3;

                    for (uint8 i = 0; i < count; ++i)
                        caster->CastSpell((Unit*)NULL, GetSpellInfo()->Effects[effIndex].BasePoints, true, NULL, NULL, originalCaster->GetGUID());
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_corrupted_blood_trigger_damage: public SpellScriptLoader
{
    public:
        spell_madness_corrupted_blood_trigger_damage() : SpellScriptLoader("spell_madness_corrupted_blood_trigger_damage") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void HandleTick(AuraEffect const* aurEff)
            {
                PreventDefaultAction();

                if (Unit* caster = GetTarget())
                {
                    int32 amount = caster->GetPower(POWER_ALTERNATE_POWER);
                    uint32 triggerId = GetSpellInfo()->Effects[EFFECT_0].TriggerSpell;
                    triggerId = sSpellMgr->GetSpellIdForDifficulty(triggerId, caster);
                    const SpellInfo* spellInfo = sSpellMgr->GetSpellInfo(triggerId);

                    if (spellInfo && amount)
                    {
                        uint32 damage = spellInfo->Effects[EFFECT_0].BasePoints;
                        damage *= amount;
                        caster->CastCustomSpell(triggerId, SPELLVALUE_BASE_POINT0, damage, (Unit*)NULL, true);
                    }
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_madness_teleport : public SpellScriptLoader
{
    public:
        spell_madness_teleport() : SpellScriptLoader("spell_madness_teleport") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                Position offset = {0.0f, 0.0f, 35.0f, 0.0f};
                const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
                GetHitDest()->RelocateOffset(offset);

                static const float MadnessSP[2] = {-11903.930f, 11989.140f};
                float angle = GetHitDest()->GetAngle(MadnessSP[0], MadnessSP[1]);

                const_cast<WorldLocation*>(GetExplTargetDest())->SetOrientation(angle);
                GetHitDest()->SetOrientation(angle);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_1, SPELL_EFFECT_TELEPORT_UNITS);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_shrapnel_selector : public SpellScriptLoader
{
    public:
        spell_madness_shrapnel_selector() : SpellScriptLoader("spell_madness_shrapnel_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            class PlayerFilter
            {
                public:
                    PlayerFilter() { }

                    bool operator()(WorldObject* target)
                    {
                        return target->GetTypeId() != TYPEID_PLAYER;
                    }
            };

            WorldObjectList shrapnels;

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                {
                    if (Unit* caster = GetCaster())
                        caster->RemoveAura(106818);

                    FinishCast(SPELL_FAILED_DONT_REPORT);
                }

                shrapnels.swap(targets);
            }

            void FilterTargetsLast(WorldObjectList& targets)
            {
                targets.remove_if(PlayerFilter());

                while (!targets.empty() && !shrapnels.empty())
                {
                    WorldObjectList::iterator i_target = targets.begin();
                    std::advance(i_target, urand(0, targets.size() - 1));

                    WorldObjectList::iterator i_shrapnel = shrapnels.begin();
                    std::advance(i_shrapnel, urand(0, shrapnels.size() - 1));

                    if (Unit* target = (*i_target)->ToUnit())
                    if (Unit* shrapnel = (*i_shrapnel)->ToUnit())
                    {
                        shrapnel->CastSpell(target, 106794, false);
                        shrapnel->CastSpell(target, 106791, false);
                    }

                    targets.erase(i_target);
                    shrapnels.erase(i_shrapnel);
                }

                FinishCast(SPELL_FAILED_DONT_REPORT);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsLast, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_fire_dragon_soul_aspects : public SpellScriptLoader
{
    public:
        spell_madness_fire_dragon_soul_aspects() : SpellScriptLoader("spell_madness_fire_dragon_soul_aspects") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                {
                    DragonSoul::RemoveAllAurasFromCreature(target);

                    uint32 concentrationSpellEntry;

                    switch (target->GetEntry())
                    {
                        case NPC_ENCOUNTER_KALECGOS:
                            concentrationSpellEntry = 110072;
                            break;
                        case NPC_ENCOUNTER_YSERA:
                            concentrationSpellEntry = 110077;
                            break;
                        case NPC_ENCOUNTER_ALEXSTRASZA:
                            concentrationSpellEntry = 110071;
                            break;
                        case NPC_ENCOUNTER_NOZDORMU:
                            concentrationSpellEntry = 110076;
                            break;
                        default:
                            return;
                    }

                    target->CastSpell((Unit*)NULL, concentrationSpellEntry, false);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_fire_dragon_soul : public SpellScriptLoader
{
    public:
        spell_madness_fire_dragon_soul() : SpellScriptLoader("spell_madness_fire_dragon_soul") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_FIRE_DRAGON_SOUL);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class achievement_chromatic_champion : public AchievementCriteriaScript
{
    public:
        achievement_chromatic_champion() : AchievementCriteriaScript("achievement_chromatic_champion") { }

        enum
        {
            CRITERIA_ID_ALEXSTRASZA_PLATFORM    = 18658,
            CRITERIA_ID_KALECGOS_PLATFORM       = 18659,
            CRITERIA_ID_NOZDORMU_PLATFORM       = 18660,
            CRITERIA_ID_YSERA_PLATFORM          = 18661,
        };

        bool OnCheck(uint32 criteriaId, uint64 /*miscValue*/, Player* /*player*/, Unit* target)
        {
            if (target && target->IsAIEnabled())
            {
                uint8 platformId;

                switch (criteriaId)
                {
                    case CRITERIA_ID_ALEXSTRASZA_PLATFORM:
                        platformId = TYPE_ALEXSTRASZA;
                        break;
                    case CRITERIA_ID_KALECGOS_PLATFORM:
                        platformId = TYPE_KALECGOS;
                        break;
                    case CRITERIA_ID_NOZDORMU_PLATFORM:
                        platformId = TYPE_NOZDORMU;
                        break;
                    case CRITERIA_ID_YSERA_PLATFORM:
                        platformId = TYPE_YSERA;
                        break;
                    default:
                        return false;
                }

                if (target->GetAI()->GetData(TYPE_CHROMATIC_CHAMPION_ID) == platformId)
                    return true;
            }

            return false;
        }
};

class spell_madness_cataclysm : public SpellScriptLoader
{
    public:
        spell_madness_cataclysm() : SpellScriptLoader("spell_madness_cataclysm") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandleEffectPeriodic(AuraEffect const* aurEff)
            {
                if (Unit* target = GetTarget())
                    if (target->IsAlive())
                        Remove(AURA_REMOVE_BY_DEFAULT);
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_madness_spellweave : public SpellScriptLoader
{
    public:
        spell_madness_spellweave() : SpellScriptLoader("spell_madness_spellweave") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            WorldObject* mainTarget;

            void FilterSingleTarget(WorldObject*& target)
            {
                mainTarget = target;
            }

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove(mainTarget);
            }

            void Register()
            {
                OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_script_impl::FilterSingleTarget, EFFECT_0, TARGET_UNIT_TARGET_ANY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_1, TARGET_UNIT_DEST_AREA_ENEMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_crush_damage : public SpellScriptLoader
{
    public:
        spell_madness_crush_damage() : SpellScriptLoader("spell_madness_crush_damage") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            class CrushFilter
            {
                public:
                    CrushFilter(Unit* caster)
                        : m_caster(caster)
                    { }

                    bool operator()(WorldObject* target)
                    {
                        if (!m_caster->HasInArc(M_PI, target) || target->GetTypeId() != TYPEID_PLAYER)
                            return true;

                        float angle = m_caster->GetRelativeAngle(target);
                        return std::abs(sin(angle)) * m_caster->GetExactDist2d(target->GetPositionX(), target->GetPositionY()) > 4.f;
                    }

                private:
                    Unit* m_caster;
            };

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    targets.remove_if(CrushFilter(caster));

                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets.swap(sharedTargets);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_CONE_ENEMY_104);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_CONE_ENEMY_24);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_trigger_aspect_yell : public SpellScriptLoader
{
    public:
        spell_madness_trigger_aspect_yell() : SpellScriptLoader("spell_madness_trigger_aspect_yell") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void SendScriptText(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Creature* target = GetHitCreature())
                    sCreatureTextMgr->SendChat(target, GetEffectValue(), ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::SendScriptText, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_summon_corrupting_parasite : public SpellScriptLoader
{
    public:
        spell_madness_summon_corrupting_parasite() : SpellScriptLoader("spell_madness_summon_corrupting_parasite") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                if (Creature* parasite = caster->SummonCreature(57479, *target))
                {
                    parasite->CastSpell(target, 108649, false);
                    parasite->EnterVehicle(target);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_corrupting_parasite : public SpellScriptLoader
{
    public:
        spell_madness_corrupting_parasite() : SpellScriptLoader("spell_madness_corrupting_parasite") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Unit* caster = GetCaster();
                Unit* target = GetTarget();

                if (caster && target)
                    caster->CastSpell(target, GetSpellInfo()->Effects[EFFECT_0].BasePoints, true);
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* caster = GetCaster())
                    if (caster->IsAIEnabled())
                        caster->GetAI()->DoAction(ACTION_PARASITIC_BACKLASH);
            }

            void Register()
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_madness_corrupting_parasite_periodic : public SpellScriptLoader
{
    public:
        spell_madness_corrupting_parasite_periodic() : SpellScriptLoader("spell_madness_corrupting_parasite_periodic") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void UpdatePeriodic(AuraEffect* aurEff)
            {
                int32 amount = aurEff->GetAmount();
                amount += int(amount * 0.15f);
                aurEff->SetAmount(amount);
            }

            void Register()
            {
                OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(aura_script_impl::UpdatePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_madness_unstable_corruption : public SpellScriptLoader
{
    public:
        spell_madness_unstable_corruption() : SpellScriptLoader("spell_madness_unstable_corruption") {}

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void CorrectDamage(SpellEffIndex /*effIndex*/)
            {
                if (Unit* caster = GetCaster())
                    SetHitDamage(int32(caster->GetHealth() * 0.1f));
            }

            void HandleAfterCast()
            {
                if (Unit* caster = GetCaster())
                {
                    if (Creature* creature = caster->ToCreature())
                    {
                        creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                        creature->SetDisplayId(11686);
                        creature->DespawnOrUnsummon(2000);
                        creature->CastSpell(creature, 50630, true);
                    }
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CorrectDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
                AfterCast += SpellCastFn(spell_script_impl::HandleAfterCast);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_congealing_blood_trigger : public SpellScriptLoader
{
    public:
        spell_madness_congealing_blood_trigger() : SpellScriptLoader("spell_madness_congealing_blood_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove_if(MadnessOfDeathwing::TypeFilter(TYPE_CONGEALING_BLOOD, DATA_CONGEALING_BLOOD_SPAWN, false));
                Trinity::Containers::RandomResizeList(targets, 1);
            }

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_madness_spellweaving : public SpellScriptLoader
{
    public:
        spell_madness_spellweaving() : SpellScriptLoader("spell_madness_spellweaving") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                Unit* caster = eventInfo.GetActor();
                Unit* target = eventInfo.GetActionTarget();

                if (caster && target)
                    caster->CastSpell(target, GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, true);
            }

            void Register()
            {
                OnEffectProc += AuraEffectProcFn(aura_script_impl::OnProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_madness_vehicle_shrink : public SpellScriptLoader
{
    public:
        spell_madness_vehicle_shrink() : SpellScriptLoader("spell_madness_vehicle_shrink") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->RemoveAura(108628);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_impale_aspect : public SpellScriptLoader
{
public:
    spell_impale_aspect() : SpellScriptLoader("spell_impale_aspect") { }

private:
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl)

            void ChangeAmount(SpellEffIndex effIndex)
        {
            PreventHitDefaultEffect(effIndex);
            Unit* target = GetHitUnit();
            Unit* caster = GetCaster();

            if (!target || !caster)
                return;

            uint32 damage = uint32(target->GetMaxHealth() * 0.25f);

            SetHitDamage(damage);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::ChangeAmount, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_script_impl();
    }
};

void AddSC_boss_madness_of_deathwing()
{
    new boss_madness_of_deathwing();
    new npc_madness_deathwing();
    new npc_madness_aspect();
    new npc_madness_limb();
    new npc_madness_tail_tentacle();
    new npc_madness_limb_tentacle();
    new npc_madness_mutated_corruption();
    new npc_madness_regenerative_blood();
    new npc_madness_blistering_tentacle();
    new npc_madness_elementium_bolt();
    new npc_madness_elementium_terror();
    new npc_madness_elementium_fragment();
    new npc_madness_corrupting_parasite();
    new npc_madness_corrupting_parasite_tentacle();
    new npc_madness_thrall();
    new npc_madness_congealing_blood();
    new npc_madness_congealing_blood_target();

    new at_madness_jump_pad();

    new achievement_chromatic_champion();

    new spell_madness_carrying_winds();
    new spell_madness_carrying_winds_jump();
    new spell_madness_limb_emerge_visual();
    new spell_madness_assault_aspects();
    new spell_madness_face_trigger();
    new spell_madness_elementium_meteor();
    new spell_madness_regenerative_blood_periodic();
    new spell_madness_regenerative_blood();
    new spell_madness_regenerative_blood_scale();
    new spell_madness_regenerative_blood_heal();
    new spell_madness_spawn_blistering_tentacles();
    new spell_madness_elementium_blast();
    new spell_madness_crush();
    new spell_madness_burning_blood();
    new spell_madness_agonizing_pain();
    new spell_madness_summon_elementium_terror();
    new spell_madness_summon_summon_impaling_tentacle();
    new spell_madness_corrupted_blood_trigger_damage();
    new spell_madness_teleport();
    new spell_madness_shrapnel_selector();
    new spell_madness_fire_dragon_soul();
    new spell_madness_fire_dragon_soul_aspects();
    new spell_madness_cataclysm();
    new spell_madness_spellweave();
    new spell_madness_crush_damage();
    new spell_madness_trigger_aspect_yell();
    new spell_madness_summon_corrupting_parasite();
    new spell_madness_corrupting_parasite();
    new spell_madness_corrupting_parasite_periodic();
    new spell_madness_unstable_corruption();
    new spell_madness_congealing_blood_trigger();
    new spell_madness_spellweaving();
    new spell_madness_vehicle_shrink();
    new spell_impale_aspect();
}

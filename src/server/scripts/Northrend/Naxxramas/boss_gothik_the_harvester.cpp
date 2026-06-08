#include "ScriptPCH.h"
#include "naxxramas.h"

enum AddTypes : uint8
{
    ADD_TYPE_TRAINEE        = 1,
    ADD_TYPE_KNIGHT,
    ADD_TYPE_RIDER
};

enum Entities
{
    NPC_LIVING_TRAINEE    = 16124,
    NPC_LIVING_KNIGHT     = 16125,
    NPC_LIVING_RIDER      = 16126,

    NPC_GHOSTLY_TRAINEE    = 16127,
    NPC_GHOSTLY_KNIGHT     = 16148,
    NPC_GHOSTLY_RIDER      = 16150, // + hoars
    NPC_GHOSTLY_HORSE      = 16149
};

class GhostlySummonPred
{
    public:
        GhostlySummonPred() { }

        bool operator()(uint64 guid)
        {
            uint32 entry = GUID_ENPART(guid);
            switch (entry)
            {
                case NPC_GHOSTLY_TRAINEE:
                case NPC_GHOSTLY_KNIGHT:
                case NPC_GHOSTLY_RIDER:
                case NPC_GHOSTLY_HORSE:
                    return true;
                default:
                    return false;
            }
        }
};

enum Spawn_Mask
{
    SPAWN_MASK_10 = (1 << RAID_DIFFICULTY_10MAN_NORMAL),
    SPAWN_MASK_25 = (1 << RAID_DIFFICULTY_25MAN_NORMAL),
    SPAWN_MASK_ALL = SPAWN_MASK_10 | SPAWN_MASK_25
};

struct HeiganSpawns
{
    uint8 spawnMask;
    uint32 nextTimer; // in seconds
    std::vector<AddTypes> toSpawn;
};

static const HeiganSpawns heiganSpawns[] =
{
    {SPAWN_MASK_ALL,     20,    { ADD_TYPE_TRAINEE } },
    {SPAWN_MASK_ALL,     20,    { ADD_TYPE_TRAINEE } },
    {SPAWN_MASK_ALL,     10,    { ADD_TYPE_TRAINEE } },
    {SPAWN_MASK_ALL,     10,    { ADD_TYPE_KNIGHT } },
    {SPAWN_MASK_ALL,     15,    { ADD_TYPE_TRAINEE } },
    {SPAWN_MASK_ALL,     5,    { ADD_TYPE_KNIGHT } },
    {SPAWN_MASK_ALL,     20,    { ADD_TYPE_TRAINEE } },
    {SPAWN_MASK_ALL,     10,    { ADD_TYPE_KNIGHT, ADD_TYPE_TRAINEE } },
    {SPAWN_MASK_ALL,     10,    { ADD_TYPE_TRAINEE } },
    {SPAWN_MASK_ALL,     5,    { ADD_TYPE_RIDER } },

    {SPAWN_MASK_25,     10,    { ADD_TYPE_RIDER } },
    {SPAWN_MASK_25,     10,    { ADD_TYPE_KNIGHT } },
    {SPAWN_MASK_25,     10,    { ADD_TYPE_RIDER } },
    {SPAWN_MASK_25,     5,    { ADD_TYPE_RIDER, ADD_TYPE_TRAINEE } },
    {SPAWN_MASK_25,     5,    { ADD_TYPE_KNIGHT, ADD_TYPE_TRAINEE } },
    {SPAWN_MASK_25,     20,    { ADD_TYPE_RIDER, ADD_TYPE_TRAINEE } },
    {SPAWN_MASK_25,     5,    { ADD_TYPE_RIDER, ADD_TYPE_KNIGHT, ADD_TYPE_TRAINEE } },

    {SPAWN_MASK_10,     10,    { ADD_TYPE_TRAINEE, ADD_TYPE_RIDER } },
    {SPAWN_MASK_10,     10,    { ADD_TYPE_KNIGHT } },
    {SPAWN_MASK_10,     10,    { ADD_TYPE_TRAINEE } },
    {SPAWN_MASK_10,     5,    { ADD_TYPE_RIDER } },
    {SPAWN_MASK_10,     5,    { ADD_TYPE_KNIGHT } },
    {SPAWN_MASK_10,     20,    { ADD_TYPE_TRAINEE } },
    {SPAWN_MASK_25,     15,    { ADD_TYPE_RIDER, ADD_TYPE_KNIGHT, ADD_TYPE_TRAINEE } },
    {SPAWN_MASK_10,     5,    { ADD_TYPE_TRAINEE } }
};

enum Text
{
    SAY_AGGRO_1,
    SAY_AGGRO_2,
    SAY_AGGRO_3,
    SAY_AGGRO_4,
    EMOTE_GATE_OPEN,
};

enum Events
{
    EVENT_NONE,
    EVENT_NEXT_WAVE,
    EVENT_PHASE_TWO,
    EVENT_PHASE_THREE,
    EVENT_INTRO_TEXT,
    EVENT_SHADOW_BOLT,
    EVENT_HARVEST_SOUL,
    EVENT_TELEPORT
};

enum Misc
{
    POS_RIGHT,
    POS_MIDDLE,
    POS_LEFT,
    ACTION_AGGRO        = 1
};

enum Spells
{
    SPELL_SHADOW_BOLT           = 29317,
    SPELL_SHADOW_BOLT_H         = 56405,
    SPELL_HARVEST_SOUL          = 28679
};

static const Position ghostSpawnPos[5] =
{
    { 2699.604492f, -3322.614990f, 267.69f, 2.064124f },
    { 2665.123047f, -3340.798584f, 267.69f, 0.147752f },
    { 2682.862549f, -3304.434814f, 267.69f, 3.179392f },
    { 2725.957520f, -3309.709229f, 267.69f, 6.152126f },
    { 2734.107178f, -3350.006592f, 267.69f, 4.655949f }
};

static const Position livingSpawnPos[3] =
{
    { 2669.465576f, -3430.044922f, 268.563477f, 1.45179f }, // Right
    { 2692.205566f, -3430.518066f, 268.563416f, 1.57352f },
    { 2714.367920f, -3431.155273f, 268.563324f, 1.57379f }
};

enum Phases
{
    PHASE_ADDS          = 1,
    PHASE_ADDS_MERGE,
    PHASE_GOTHIK
};

static const Position livingSide = { 2691.2f, -3387.0f, 267.68f, 1.52f };
static const Position ghostlySide = {2693.5f, -3334.6f, 267.68f, 4.67f};
//float const PosPlatform[4] = {2640.5f, -3360.6f, 285.26f, 0.0f};

class boss_gothik : public CreatureScript
{
    struct boss_gothikAI : public BossAI
    {
        boss_gothikAI(Creature* creature) : BossAI(creature, BOSS_GOTHIK)
        {
            _diffMask = 1 << GetDifficulty();
            me->m_CombatDistance = 40.0f;
            me->SetReactState(REACT_DEFENSIVE);
        }

        void Reset()
        {
            _Reset();
            SetCombatMovement(false);
            waveNum = 0;
            phase = PHASE_ADDS;
            deadSummonCnt = 0;
            introStep = 0;
            instance->SetData(DATA_GOTHIK_GATE, GO_STATE_ACTIVE);
        }

        void SummonedCreatureDies(Creature * summon, Unit *)
        {
            if (AddTypes addType = (AddTypes)GetAddType(summon->GetEntry()))
            {
                SummonAdd(addType, false);
            }
        }

        void EnterCombat(Unit * who)
        {
            events.ScheduleEvent(EVENT_NEXT_WAVE, 5000);
            _EnterCombat();
            me->SetTarget(0);

            int t = 500;
            events.ScheduleEvent(EVENT_INTRO_TEXT, t);
            t += 3500;
            events.ScheduleEvent(EVENT_INTRO_TEXT, t);
            t += 3500;
            events.ScheduleEvent(EVENT_INTRO_TEXT, t);
            t += 3500;
            events.ScheduleEvent(EVENT_INTRO_TEXT, t);
            instance->SetData(DATA_GOTHIK_GATE, GO_STATE_READY);
            events.ScheduleEvent(EVENT_PHASE_THREE, 210000);
        }

        void JustSummoned(Creature * creature)
        {
            switch (creature->GetEntry())
            {
                case NPC_GHOSTLY_TRAINEE:
                case NPC_GHOSTLY_KNIGHT:
                case NPC_GHOSTLY_RIDER:
                case NPC_GHOSTLY_HORSE:
                    summons.Summon(creature);
                    break;
                case NPC_LIVING_TRAINEE:
                case NPC_LIVING_KNIGHT:
                case NPC_LIVING_RIDER:
                default:
                    BossAI::JustSummoned(creature);
                    break;
            }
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
                    case EVENT_INTRO_TEXT:
                        Talk(introStep++);
                        break;
                    case EVENT_NEXT_WAVE:
                        {
                            const HeiganSpawns * spawn = &heiganSpawns[waveNum++];

                            for (std::vector<AddTypes>::const_iterator itr = spawn->toSpawn.begin(); itr != spawn->toSpawn.end(); ++itr)
                                SummonAdd(*itr);

                            if (waveNum == 10)
                                events.ScheduleEvent(EVENT_PHASE_TWO, 1000);

                            int size = sizeof(heiganSpawns) / sizeof(HeiganSpawns);

                            bool found = false;
                            do
                            {
                                if (heiganSpawns[waveNum].spawnMask & _diffMask)
                                    found = true;
                            } while (!found && ++waveNum < size);

                            if (found)
                                events.ScheduleEvent(EVENT_NEXT_WAVE,heiganSpawns[waveNum].nextTimer * IN_MILLISECONDS);

                            break;
                                        }
                    case EVENT_PHASE_TWO:
                        ++phase;
                        instance->SetData(DATA_GOTHIK_GATE, GO_STATE_ACTIVE);
                        summons.DoAction(ACTION_AGGRO, GhostlySummonPred());
                        break;
                    case EVENT_PHASE_THREE:
                        {
                            ++phase;
                            float x, y, z, o;
                            livingSide.GetPosition(x, y, z, o);
                            me->NearTeleportTo(x, y, z, o);
                            me->StopMoving();
                            SetCombatMovement(true);
                            Unit * victim = me->GetVictim();
                            me->SetTarget(victim->GetGUID());
                            me->GetMotionMaster()->MoveChase(victim);
                            events.ScheduleEvent(EVENT_SHADOW_BOLT, urand(5000, 6000));
                            events.ScheduleEvent(EVENT_HARVEST_SOUL, 15000);
                            events.ScheduleEvent(EVENT_TELEPORT, 45000);
                        }
                        break;
                    case EVENT_SHADOW_BOLT:
                        DoCastVictim(RAID_MODE(SPELL_SHADOW_BOLT, SPELL_SHADOW_BOLT_H));
                        events.ScheduleEvent(EVENT_SHADOW_BOLT, urand(1000, 1500));
                        break;
                    case EVENT_HARVEST_SOUL:
                        DoCast(me, SPELL_HARVEST_SOUL);
                        events.ScheduleEvent(EVENT_HARVEST_SOUL, 15000);
                        break;
                    case EVENT_TELEPORT:
                        {
                            float x, y, z, o;
                            if (me->GetPositionY() < -3359.0f)
                                livingSide.GetPosition(x, y, z, o);
                            else
                                ghostlySide.GetPosition(x, y, z, o);
                            me->NearTeleportTo(x, y, z, o);

                            events.ScheduleEvent(EVENT_TELEPORT, 45000);
                        }
                    default:
                        break;
                }
            }
        }

        uint8 GetAddType(uint32 entry)
        {
            switch (entry)
            {
                case NPC_LIVING_TRAINEE:
                    return ADD_TYPE_TRAINEE;
                case NPC_LIVING_KNIGHT:
                    return ADD_TYPE_KNIGHT;
                case NPC_LIVING_RIDER:
                    return ADD_TYPE_RIDER;
                default:
                    TC_LOG_FATAL("Scripts", "Naxxramas: Gothik: Unknown add type %u requested", entry);
                    return 0;
            }
        }

        bool IsValidAddType(uint32 entry)
        {
            switch (entry)
            {
                case NPC_LIVING_TRAINEE:
                case NPC_LIVING_KNIGHT:
                case NPC_LIVING_RIDER:
                    return true;
                default:
                    TC_LOG_FATAL("Scripts", "Naxxramas: Gothik: Unknown add type %u requested", entry);
                    return false;
            }
        }

        void SummonAdd(uint32 addType, bool living = true)
        {
            if (living)
            {
                // specific spawn points for each type

                int8 summonPos = -1;

                Creature * summon = NULL;

                switch (addType)
                {
                    case ADD_TYPE_TRAINEE:
                        for (int i = 0; i < RAID_MODE(2, 3); ++i)
                        {
                            summon = me->SummonCreature(NPC_LIVING_TRAINEE, livingSpawnPos[i]);
                        }
                        break;
                    case ADD_TYPE_KNIGHT:
                        me->SummonCreature(NPC_LIVING_KNIGHT, livingSpawnPos[POS_LEFT]);
                        if (GetDifficulty() == RAID_DIFFICULTY_25MAN_NORMAL)
                            me->SummonCreature(NPC_LIVING_KNIGHT, livingSpawnPos[POS_RIGHT]);
                        break;
                    case ADD_TYPE_RIDER:
                        me->SummonCreature(NPC_LIVING_RIDER, livingSpawnPos[POS_MIDDLE]);
                        break;
                    default:
                        TC_LOG_FATAL("Scripts", "Naxxramas: Gothik: Unknown Add type to summon");
                        return;
                }
            }
            else
            {
                // pick a random bone pile to spawn adds on

                if (deadSummonCnt >= 5)
                    deadSummonCnt = 0;

                Position pos = ghostSpawnPos[deadSummonCnt++];
                me->MovePosition(pos, 15.0f * (float)rand_norm(), (float)rand_norm() * static_cast<float>(2 * M_PI));
                Creature * summon[2] = {NULL, NULL};

                switch (addType)
                {
                    case ADD_TYPE_TRAINEE:
                        summon[0] = me->SummonCreature(NPC_GHOSTLY_TRAINEE, pos);
                        break;
                    case ADD_TYPE_KNIGHT:
                        summon[0] = me->SummonCreature(NPC_GHOSTLY_KNIGHT, pos);
                        break;
                    case ADD_TYPE_RIDER:
                        summon[0] = me->SummonCreature(NPC_GHOSTLY_RIDER, pos);
                        summon[1] = me->SummonCreature(NPC_GHOSTLY_HORSE, pos);
                        break;
                }

                for (int i = 0; i < 2; ++i)
                {
                    if (summon[i] == NULL)
                        continue;

                    if (phase == PHASE_ADDS)
                    {
                        summon[i]->SetReactState(REACT_PASSIVE);
                        summon[i]->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        summon[i]->GetMotionMaster()->MoveRandom(10.0f);
                        summon[i]->AddUnitMovementFlag(MOVEMENTFLAG_WALKING);
                    }
                    else
                    {
                        summon[i]->AI()->DoZoneInCombat(NULL, 500.0f);
                    }
                }
            }
        }

    private:
        uint8 phase;
        int waveNum;
        uint8 deadSummonCnt;
        uint8 introStep;
        int _diffMask;
    };
public:
    boss_gothik() : CreatureScript("boss_gothik") { }

    CreatureAI * GetAI(Creature * creature) const
    {
        return new boss_gothikAI(creature);
    }
};

class npc_gothik_add : public CreatureScript
{
    struct gothik_add_AI : public CombatAI
    {
        gothik_add_AI(Creature * creature) : CombatAI(creature) { }

        void DoAction(int32 action)
        {
            if (action == ACTION_AGGRO)
            {
                me->SetReactState(REACT_AGGRESSIVE);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->GetMotionMaster()->MoveIdle();
                me->RemoveUnitMovementFlag(MOVEMENTFLAG_WALKING);

                DoZoneInCombat();
            }
        }
    };

public:
    npc_gothik_add() : CreatureScript("npc_gothik_minion") { }

    CreatureAI * GetAI(Creature * creature) const
    {
        return new gothik_add_AI(creature);
    }
};

void AddSC_boss_gothik()
{
    new boss_gothik();
    new npc_gothik_add();
    //new npc_gothik_minion();
    //new spell_gothik_shadow_bolt_volley();
}
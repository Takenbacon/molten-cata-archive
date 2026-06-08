#include "ScriptedCreature.h"
#include "ScriptPCH.h"
#include "Map.h"
#include "bastion_of_twilight.h"
#include "CreatureTextMgr.h"
#include "MoveSplineInit.h"
#include "MoveSpline.h"

#define AI_TALK(creature, textId) sCreatureTextMgr->SendChat(creature, textId);
typedef std::list<Creature*> CreatureList;

enum Entities
{
    NPC_EGG_COSMETIC_STALKER        = 51609,
    NPC_CALEN                       = 46277,
    NPC_SHADOW_ORB_A                = 49862,
    NPC_SHADOW_ORB_B                = 49863,
    NPC_PULSING_TWILIGHT_EGG        = 46842,
    NPC_CHANNEL_TARGET              = 46835,
    NPC_SINESTRA_CONTROLLER         = 46834,
    NPC_FLAME_STALKER               = 51629,

    NPC_WHELP_1                     = 48049,
    NPC_WHELP_2                     = 48050,
    NPC_WHELP_3                     = 48047,
    NPC_WHELP_4                     = 48048,
    NPC_WHELP_5                     = 47265,
    NPC_TWILIGHT_DRAKE              = 48436,
    NPC_TWILIGHT_SPITECALLER        = 48415,

    GO_CACHE_10                     = 208044,
    GO_CACHE_25                     = 208045
};

enum Spells
{
    SPELL_WRACK                     = 89421,
    SPELL_FLAME_BREATH              = 90125,
    SPELL_TWILIGHT_BLAST_CALEN      = 87947,
    SPELL_TWILIGHT_BLAST            = 89280,
    SPELL_TWILIGHT_ESSENCE  ,
    SPELL_TWILIGHT_POWER            = 87220,

    SPELL_TWILIGHT_EXTINCTION       = 86227, // 86226 shadow dmg
    SPELL_TWILIGHT_EXTINCTION_DMG   = 87945,
    SPELL_TWILIGHT_INFUSION         = 87655,
    SPELL_ABSORB_ESSENCE            = 95792,
    SPELL_MANA_BARRIER              = 87299,
    SPELL_CALL_FLAMES               = 95855,
    SPELL_REDUCE_PARRY              = 64651,
    SPELL_DRAINED                   = 89350,
    SPELL_FLAMES_AURA               = 95823,

    // Shadow Orb
    SPELL_TWILIGHT_SLICER           = 92851, // casted by NPC_SHADOW_ORB_B
    SPELL_TWILIGHT_PULSE            = 92957,
    SPELL_AGGRO_CREATOR             = 92902,

    // Whelps
    SPELL_FEIGN_DEATH               = 29266,

    SPELL_FIERY_BARRIER             = 87229,
};

enum Events
{
    EVENT_NONE,
    EVENT_INTRO_TALK,
    EVENT_INTRO_END,
    EVENT_WRACK,                    // P1, P3 120s
    EVENT_SUMMON_WHELPS,
    EVENT_FLAME_BREATH,             // P1, P3 120-140s
    EVENT_TWILIGHT_SLICER,          // P1, P3
    EVENT_TWILIGHT_BLAST,           // P1, P3 When out of range 2sec
    EVENT_SUMMON_CALEN,             // P2
    EVENT_START_DUEL,               // P2
    EVENT_MANA_CHECK,               // P2
    EVENT_SUMMON_SPITECALLER,
    EVENT_SUMMON_DRAKE,
    EVENT_KILL_CALEN,
    EVENT_START_P3,
    EVENT_SAY_LOSING,
    EVENT_TWILIGHT_INFUSION,
    EVENT_INFUSION_PERIODIC,
    EVENT_INFUSION_END,
    EVENT_TWILIGHT_EXTINCTION_CAST,
    EVENT_TWILIGHT_EXTINCTION,
};

enum Phases
{
    SINESTRA_PHASE_INTRO            = 1,
    SINESTRA_PHASE_ONE,
    SINESTRA_PHASE_TWO,
    SINESTRA_PHASE_THREE,
};

enum Misc
{
    ACTION_TWILIGHT_INFUSION        = 1,
    ACTION_MANA_CHANGED,
    ACTION_MANA_DEPLETED,
    ACTION_START_PHASE_TWO,
    ACTION_RESET,
    ACTION_EGGS_VISUAL,
    ACTION_INFUSION_END,
    EVENT_GROUP_NORMAL              = 1,
    POWER_DECREASE_PCT              = 1,

    DATA_GUID_SINESTRA,
    DATA_GUID_CALEN,
};

enum Texts
{
    SAY_SINESTRA_INTRO,
    SAY_SINESTRA_SUMMON,
    SAY_SINESTRA_PHASE_2,
    SAY_SINESTRA_DUEL,
    SAY_SINESTRA_WINNING,
    EMOTE_SINESTRA_INFUSION,
    SAY_SINESTRA_PHASE_3,
    SAY_SINESTRA_SLAY,
    SAY_SINESTRA_DEATH,
    SAY_SINESTRA_CALEN_DIES,

    SAY_CALEN_SPAWN                   = 0,
    SAY_CALEN_CHANNEL,
    SAY_CALEN_VICTORY,
    SAY_CALEN_FIRES_DIM,
};

struct SummonInfo
{
    uint32 entry;
    Position summonPos;
};

static const SummonInfo whelpData[5] =
{
    {NPC_WHELP_1, {-957.528f, -593.2682f, 453.9881f, 6.033759f}},
    {NPC_WHELP_2, {-836.5928f, -764.5415f, 466.419f, 5.104164f}},
    {NPC_WHELP_3, {-1138.816f, -664.649f, 456.7682f, 1.42298f}},
    {NPC_WHELP_4, {-1007.555f, -588.1744f, 455.9623f, 3.100112f}},
    {NPC_WHELP_5, {-1149.731f, -688.6561f, 460.8517f, 3.975084f}}
};

static const Position calenSummonPos = { -1010.747f, -813.0486f, 438.6769f, 0.6283185f };
static const Position drakeSummonPos = { -1201.796f, -611.1514f, 503.7043f, 0.0f };
static const Position spitecallerSummonPos = { -1110.789185f, -838.970764f, 463.526215f, 0.0f };

class boss_sinestra : public CreatureScript
{
    struct boss_sinestraAI : public BossAI
    {
        boss_sinestraAI(Creature* creature) : BossAI(creature, DATA_SINESTRA)
        {
            intro = false;
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            me->SetReactState(REACT_DEFENSIVE);
            me->setActive(true);
        }

        void Reset() override
        {
            calenGUID.Clear();
            SetFlames(false);
            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
            me->SetHealth(me->CountPctFromMaxHealth(60));
            me->SetPower(POWER_MANA, me->GetMaxPower(POWER_MANA));
            SetCombatMovement(false);
            _Reset();

            if (!intro)
            {
                events.SetPhase(SINESTRA_PHASE_INTRO);
                events.ScheduleEvent(EVENT_INTRO_TALK, 4000, 0, SINESTRA_PHASE_INTRO);
                events.ScheduleEvent(EVENT_INTRO_END, 15000, 0, SINESTRA_PHASE_INTRO);
            }
            else
                events.Reset();

            me->SummonCreature(NPC_PULSING_TWILIGHT_EGG, -896.797f, -766.221f, 442.0393f, 4.555309f);
            me->SummonCreature(NPC_PULSING_TWILIGHT_EGG, -993.602f, -665.991f, 440.4233f, 4.555309f);
            me->SummonCreature(NPC_SINESTRA_CONTROLLER, -984.271f, -776.491f, 438.6763f, 0.0f);
            me->SummonCreature(NPC_CHANNEL_TARGET, -987.826198f, -789.377419f, 443.7634685f, 0.8552113f);
            deadEgg = false;
        }

        void JustDied(Unit *)
        {
            Talk(SAY_SINESTRA_DEATH);
            if (GameObject * cache = me->FindNearestGameObject(RAID_MODE<uint32>(GO_CACHE_10, GO_CACHE_25, GO_CACHE_10, GO_CACHE_25), 100.0f))
            {
                cache->SetLootRecipient(me->GetLootRecipient());
                cache->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED | GO_FLAG_NOT_SELECTABLE | GO_FLAG_NODESPAWN);
                cache->SetRespawnTime(DAY);
            }
            _JustDied();
        }

        void SetFlames(bool on)
        {
            if (on)
            {
                DoCast(me, SPELL_CALL_FLAMES, false);
            }
            else
            {
                CreatureList cList;
                me->GetCreatureListWithEntryInGrid(cList, NPC_FLAME_STALKER, 200.0f);
                if (!cList.empty())
                    for (CreatureList::const_iterator itr = cList.begin(); itr != cList.end(); ++itr)
                        (*itr)->RemoveAllAuras();
            }
        }

        void EnterCombat(Unit* /*who*/) override
        {
            SetFlames(true);
            events.SetPhase(SINESTRA_PHASE_ONE);
            events.ScheduleEvent(EVENT_WRACK, 15000, EVENT_GROUP_NORMAL);
            events.ScheduleEvent(EVENT_FLAME_BREATH, urand(16000, 18000), EVENT_GROUP_NORMAL);
            events.ScheduleEvent(EVENT_TWILIGHT_SLICER, urand(28000, 30000), EVENT_GROUP_NORMAL);
            events.ScheduleEvent(EVENT_TWILIGHT_BLAST, 5000, EVENT_GROUP_NORMAL);
            events.ScheduleEvent(EVENT_SUMMON_WHELPS, 15000, EVENT_GROUP_NORMAL);
            _EnterCombat();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            // P2 Start
            if (events.IsInPhase(SINESTRA_PHASE_ONE) && me->HealthBelowPctDamaged(30, damage))
            {
                events.SetPhase(SINESTRA_PHASE_TWO);
                events.CancelEventGroup(EVENT_GROUP_NORMAL);
                me->InterruptNonMeleeSpells(true);
                Talk(SAY_SINESTRA_PHASE_2);
                DoCast(me, SPELL_MANA_BARRIER, false);
                SetFlames(false);

                EntryCheckPredicate pred(NPC_SINESTRA_CONTROLLER);
                summons.DoAction(ACTION_START_PHASE_TWO, pred, 1);

                events.ScheduleEvent(EVENT_SUMMON_DRAKE, 40000);
                events.ScheduleEvent(EVENT_SUMMON_SPITECALLER, 35000);
            }
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
            case ACTION_MANA_CHANGED:
                break;
            case ACTION_MANA_DEPLETED:
                events.ScheduleEvent(EVENT_SAY_LOSING, 5000);
                events.ScheduleEvent(EVENT_TWILIGHT_INFUSION, 8000);
                if (Creature* calen = me->GetCreature(*me, calenGUID))
                    calen->AI()->DoAction(ACTION_MANA_DEPLETED);
                break;
            default:
                break;
            }
        }

        void SummonedCreatureDies(Creature* creature, Unit* /*killer*/) override
        {
            if (creature->GetEntry() == NPC_PULSING_TWILIGHT_EGG)
            {
                //P3 Start
                if (!deadEgg)
                    deadEgg = true;
                else
                {
                    CreatureList cList;
                    me->GetCreatureListWithEntryInGrid(cList, NPC_EGG_COSMETIC_STALKER, 200.0f);
                    if (!cList.empty())
                        for (CreatureList::const_iterator itr = cList.begin(); itr != cList.end(); ++itr)
                            (*itr)->AI()->SetGUID(me->GetGUID(), ACTION_EGGS_VISUAL); // periodically send beams from the small eggs

                    summons.DespawnEntry(NPC_SINESTRA_CONTROLLER);
                    summons.DespawnEntry(NPC_CHANNEL_TARGET);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->RemoveAurasDueToSpell(SPELL_MANA_BARRIER);
                    Talk(SAY_SINESTRA_PHASE_3);
                    events.SetPhase(SINESTRA_PHASE_THREE);
                    events.ScheduleEvent(EVENT_KILL_CALEN, 10000, EVENT_GROUP_NORMAL, SINESTRA_PHASE_THREE);
                    events.ScheduleEvent(EVENT_START_P3, 13000, EVENT_GROUP_NORMAL, SINESTRA_PHASE_THREE);
                }
            }
            else if (creature->GetEntry() == NPC_CALEN && events.IsInPhase(SINESTRA_PHASE_TWO))
            {
                DoCast(me, SPELL_TWILIGHT_EXTINCTION, false);
                events.ScheduleEvent(EVENT_TWILIGHT_EXTINCTION, 15800);
            }
        }

        void JustSummoned(Creature* summon) override
        {
            summon->setActive(true);
            switch (summon->GetEntry())
            {
                // Don't set in combat with zone immediately
            case NPC_WHELP_1:
            case NPC_WHELP_2:
            case NPC_WHELP_3:
            case NPC_WHELP_4:
            case NPC_WHELP_5:
            case NPC_TWILIGHT_DRAKE:
            case NPC_TWILIGHT_SPITECALLER:
                summons.Summon(summon);
                return;
            case NPC_CALEN:
                calenGUID = summon->GetGUID();
                break;
            case NPC_PULSING_TWILIGHT_EGG:
                summon->SetReactState(REACT_PASSIVE);
                break;
            default:
                break;
            }
            BossAI::JustSummoned(summon);
        }

        void KilledUnit(Unit* victim)
        {
            Talk(SAY_SINESTRA_SLAY, victim->GetGUID());
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim() && !events.IsInPhase(SINESTRA_PHASE_INTRO))
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING) && !events.IsInPhase(SINESTRA_PHASE_TWO))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_INTRO_TALK:
                    Talk(SAY_SINESTRA_INTRO);
                    break;
                case EVENT_INTRO_END:
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    intro = true;
                    break;
                case EVENT_WRACK:
                    DoCast(SELECT_TARGET_RANDOM, SPELL_WRACK, false, 1);
                    events.ScheduleEvent(EVENT_WRACK, 60000, EVENT_GROUP_NORMAL);
                    break;
                case EVENT_FLAME_BREATH:
                    DoCast(me, SPELL_FLAME_BREATH, false);
                    events.ScheduleEvent(EVENT_FLAME_BREATH, urand(20000, 22000), EVENT_GROUP_NORMAL);
                    break;
                case EVENT_SUMMON_WHELPS:
                    Talk(SAY_SINESTRA_SUMMON);
                    for (int i=0; i<5; ++i)
                    {
                        if (Creature* summon = me->SummonCreature(whelpData[i].entry, whelpData[i].summonPos))
                        {
                            summon->GetMotionMaster()->MoveSplinePath(0, true, false, 20.0f);
                        }
                    }
                    events.ScheduleEvent(EVENT_SUMMON_WHELPS, 50000, EVENT_GROUP_NORMAL);
                    break;
                case EVENT_TWILIGHT_SLICER:
                    {
                        UnitList targetList;
                        SelectTargetList(targetList, 3, SELECT_TARGET_RANDOM, 0.0f, true);
                        if (targetList.size() > 2)
                        {
                            targetList.remove(me->GetVictim());
                            targetList.resize(2);
                        }
                        int i=0;
                        for (UnitList::const_iterator itr = targetList.begin(); itr != targetList.end(); ++itr, ++i)
                        {
                            Position pos;
                            (*itr)->GetRandomNearPosition(pos, 10.0f);
                            if (Creature* creature = (*itr)->SummonCreature(i ? NPC_SHADOW_ORB_B : NPC_SHADOW_ORB_A, pos, TEMPSUMMON_TIMED_DESPAWN, 18000))
                                creature->AI()->SetGUID((*itr)->GetGUID());
                        }

                        events.ScheduleEvent(EVENT_TWILIGHT_SLICER, urand(28000, 30000), EVENT_GROUP_NORMAL);
                        break;
                    }
                case EVENT_TWILIGHT_BLAST:
                    if (!me->IsWithinMeleeRange(me->GetVictim()))
                        DoCastVictim(SPELL_TWILIGHT_BLAST);
                    events.ScheduleEvent(EVENT_TWILIGHT_BLAST, 2000, EVENT_GROUP_NORMAL);
                    break;
                case EVENT_SUMMON_CALEN:
                    events.ScheduleEvent(EVENT_START_DUEL, 9000);
                    break;
                case EVENT_START_DUEL:
                    if (Creature* creature = me->FindNearestCreature(NPC_CHANNEL_TARGET, 200.0f))
                        DoCast(creature, SPELL_TWILIGHT_POWER, false);
                    break;
                case EVENT_MANA_CHECK:
                    break;
                case EVENT_TWILIGHT_EXTINCTION_CAST:
                    me->SetPower(POWER_MANA, me->GetMaxPower(POWER_MANA));
                    DoCast(me, SPELL_TWILIGHT_EXTINCTION, false);
                    break;
                case EVENT_TWILIGHT_EXTINCTION:
                    DoCast(me, SPELL_TWILIGHT_EXTINCTION_DMG, true);
                    break;
                case EVENT_SAY_LOSING:
                    Talk(SAY_SINESTRA_WINNING);
                    break;
                case EVENT_TWILIGHT_INFUSION:
                    {
                        EntryCheckPredicate pred(NPC_PULSING_TWILIGHT_EGG);
                        summons.DoAction(ACTION_TWILIGHT_INFUSION, pred);
                        Talk(EMOTE_SINESTRA_INFUSION);
                        events.ScheduleEvent(EVENT_INFUSION_END, 30000);
                        events.ScheduleEvent(EVENT_INFUSION_PERIODIC, 0);
                    }
                    break;
                case EVENT_INFUSION_PERIODIC:
                    me->ModifyPowerPct(POWER_MANA, 3.34f);
                    events.ScheduleEvent(EVENT_INFUSION_PERIODIC, 1000);
                    break;
                case EVENT_INFUSION_END:
                    {
                        events.CancelEvent(EVENT_INFUSION_PERIODIC);
                        EntryCheckPredicate pred(NPC_PULSING_TWILIGHT_EGG);
                        summons.DoAction(ACTION_INFUSION_END, pred);
                    }
                    break;
                case EVENT_KILL_CALEN:
                    if (Creature* calen = me->GetCreature(*me, calenGUID))
                        DoCast(calen, SPELL_TWILIGHT_BLAST_CALEN, true);
                    break;
                case EVENT_START_P3:
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetHealth(me->GetMaxHealth());
                    SetFlames(true);
                    events.ScheduleEvent(EVENT_WRACK, 10000, EVENT_GROUP_NORMAL);
                    events.ScheduleEvent(EVENT_FLAME_BREATH, 15000, EVENT_GROUP_NORMAL);
                    events.ScheduleEvent(EVENT_TWILIGHT_SLICER, urand(8000, 12000), EVENT_GROUP_NORMAL);
                    events.ScheduleEvent(EVENT_TWILIGHT_BLAST, 5000, EVENT_GROUP_NORMAL);
                    events.ScheduleEvent(EVENT_SUMMON_WHELPS, 18000, EVENT_GROUP_NORMAL);
                    break;
                case EVENT_SUMMON_DRAKE:
                    if (Creature* creature = me->SummonCreature(NPC_TWILIGHT_DRAKE, drakeSummonPos))
                        creature->GetMotionMaster()->MoveSplinePath(0, true, false, 20.0f);
                    events.ScheduleEvent(EVENT_SUMMON_DRAKE, 30000, EVENT_GROUP_NORMAL, SINESTRA_PHASE_TWO);
                    break;
                case EVENT_SUMMON_SPITECALLER:
                    if (Creature* creature = me->SummonCreature(NPC_TWILIGHT_SPITECALLER, spitecallerSummonPos))
                        creature->GetMotionMaster()->MoveSplinePath(0, false, false);
                    events.ScheduleEvent(EVENT_SUMMON_SPITECALLER, 30000, EVENT_GROUP_NORMAL, SINESTRA_PHASE_TWO);
                    break;
                default:
                    break;
                }
            }

            if (!events.IsInPhase(SINESTRA_PHASE_TWO))
                DoMeleeAttackIfReady();
        }
    private:
        ObjectGuid calenGUID;
        bool deadEgg;
        bool intro;
    };
public :
    boss_sinestra() : CreatureScript("boss_sinestra") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new boss_sinestraAI(creature);
    }
};

// Use controller AI to simplify Sinestra <-> Calen interaction during phase transitions
static const Position sinestraHandPos = {-964.905396f, -765.706238f, 451.850037f, M_PI};
static const Position centerPos = {-987.826198f, -789.377419f, 443.7634685f, 0.0f};

class npc_sinestra_controller : public CreatureScript
{
    enum
    {
        EVENT_NONE,
        EVENT_SINESTRA_TALK_EMOTE,
        EVENT_TWILIGHT_EXTINCTION_CAST,
        EVENT_TWILIGHT_EXTINCTION_DMG,
        EVENT_SUMMON_CALEN,
        EVENT_SINESTRA_CAST,
        EVENT_CALEN_CAST,
        EVENT_SINESTRA_RESPONSE,
        EVENT_HP_DIFF_CHECK,

        SPELL_PYRRHIC_FOCUS         = 87323,
        SPELL_FIERY_RESOLVE         = 87221,
    };

    struct npc_sinestra_controllerAI : public ScriptedAI
    {
        npc_sinestra_controllerAI(Creature* creature) : ScriptedAI(creature)
        {
            calenGUID.Clear();
            sinestraGUID.Clear();
        }

        void Reset() override
        {
        }

        void IsSummonedBy(Unit* summoner) override
        {
            sinestraGUID = summoner->GetGUID();
        }

        void DoAction(int32 action) override
        {
            if (action == ACTION_START_PHASE_TWO)
            {
                if (!sinestraGUID)
                    return;

                events.ScheduleEvent(EVENT_SINESTRA_TALK_EMOTE, 250);
                events.ScheduleEvent(EVENT_TWILIGHT_EXTINCTION_CAST, 12500);
            }
            else if (action == ACTION_RESET)
            {
                events.Reset();
                sinestraGUID.Clear();
                calenGUID.Clear();
            }
        }

        void SetGUID(ObjectGuid guid, int32 data) override
        {
            if (data == DATA_GUID_CALEN)
                calenGUID = guid;
            else if (data == DATA_GUID_SINESTRA)
                sinestraGUID = guid;
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                Creature* calen = me->GetCreature(*me, calenGUID);
                Creature* sinestra = me->GetCreature(*me, sinestraGUID);

                switch (eventId)
                {
                case EVENT_SINESTRA_TALK_EMOTE:
                    sinestra->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_TALK);
                    break;
                case EVENT_SUMMON_CALEN:
                    if (Creature* creature = sinestra->SummonCreature(NPC_CALEN, calenSummonPos))
                        calenGUID = creature->GetGUID();
                    break;
                case EVENT_TWILIGHT_EXTINCTION_CAST:
                    sinestra->RemoveAurasDueToSpell(SPELL_DRAINED);
                    sinestra->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                    sinestra->CastSpell(sinestra, SPELL_TWILIGHT_EXTINCTION, false);
                    events.ScheduleEvent(EVENT_TWILIGHT_EXTINCTION_DMG, 15000);
                    events.ScheduleEvent(EVENT_SUMMON_CALEN, 8000);
                    break;
                case EVENT_TWILIGHT_EXTINCTION_DMG:
                    sinestra->CastSpell(sinestra, SPELL_TWILIGHT_EXTINCTION_DMG, true);
                    events.ScheduleEvent(EVENT_SINESTRA_CAST, 4000);
                    events.ScheduleEvent(EVENT_CALEN_CAST, 7000);
                    break;
                case EVENT_SINESTRA_CAST: // duel
                    if (Creature* stalker = me->FindNearestCreature(NPC_CHANNEL_TARGET, 100.0f))
                        sinestra->CastSpell(stalker, SPELL_TWILIGHT_POWER, false);
                    break;
                case EVENT_CALEN_CAST:
                    calen->RemoveAurasDueToSpell(SPELL_FIERY_BARRIER);
                    AI_TALK(calen, SAY_CALEN_CHANNEL);
                    calen->CastSpell(calen, SPELL_PYRRHIC_FOCUS, true);
                    if (Creature* stalker = me->FindNearestCreature(NPC_CHANNEL_TARGET, 100.0f))
                        calen->CastSpell(stalker, SPELL_FIERY_RESOLVE, false);
                    events.ScheduleEvent(EVENT_SINESTRA_RESPONSE, 9000);
                    events.ScheduleEvent(EVENT_HP_DIFF_CHECK, 10000);
                    break;
                case EVENT_SINESTRA_RESPONSE:
                    AI_TALK(sinestra, SAY_SINESTRA_DUEL);
                    break;
                case EVENT_HP_DIFF_CHECK:
                    {
                        // This controls stalker position (depends on Calen's health and Sinestra's mana)
                        // actions on mana / hp depletion are handled in SpellScripts
                        Creature* stalker = me->FindNearestCreature(NPC_CHANNEL_TARGET, 100.0f);
                        if (!stalker)
                            return;

                        float calenVal = calen->GetHealthPct();
                        float sinestraVal = sinestra->GetPower(POWER_MANA) * 100 / sinestra->GetMaxPower(POWER_MANA);
                        int8 direction = calenVal > sinestraVal ? 0 : 1;

                        float x,y,z;
                        centerPos.GetPosition(x, y, z);
                        float progress = fabs(calenVal - sinestraVal) / 100.0f;
                        float dist = centerPos.GetExactDist(&sinestraHandPos) * progress;
                        float angle = centerPos.GetAngle(&sinestraHandPos) + M_PI * direction;

                        //TC_LOG_FATAL("misc", "HP Check: diff: %f\t direction: %s\t dist: %f", fabs(calenVal - sinestraVal), !direction ? "to Sinestra" : "to Calen", dist);

                        x += dist * std::cos(angle);
                        y += dist * std::sin(angle);
                        float tempZ = (sinestraHandPos.GetPositionZ() - z) * progress;
                        z = direction ? z - tempZ : z + tempZ;

                        Movement::MoveSplineInit init(stalker);
                        init.MoveTo(x, y, z, false, true);
                        //init.SetOrientationFixed(true);
                        init.SetWalk(true);
                        //init.SetFly();
                        //init.SetSmooth();
                        init.SetVelocity(1.0f);
                        init.Launch();

                        events.ScheduleEvent(EVENT_HP_DIFF_CHECK, 3000);
                    }
                    break;
                default:
                    break;
                }
            }
        }

    private:
        EventMap events;
        ObjectGuid calenGUID;
        ObjectGuid sinestraGUID;
    };
public:
    npc_sinestra_controller() : CreatureScript("npc_sinestra_controller") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_sinestra_controllerAI(creature);
    }
};

class npc_calen : public CreatureScript
{
    enum
    {
        SPELL_FIERY_BARRIER_2       = 95791,
        SPELL_FIERY_BARRIER_3       = 96431, // ground Effect
        SPELL_SPAWN_EFFECT          = 24240,
        SPELL_ESSENCE_OF_THE_RED    = 87946,
        SPELL_SUICIDE               = 51744,

        NPC_FIERY_BARRIER           = 51608,

        EVENT_FIERY_BARRIER         = 1,
        EVENT_SPAWN_VISUAL,
        EVENT_BARRIER_VISUAL,
        EVENT_START_CHANNEL,
        EVENT_CHANNEL_DOT,
        EVENT_SAY_VICTORY,
        EVENT_SAY_FAILURE,
        EVENT_SAY_FIRES_DIM,
        EVENT_BUFF_RAID,
        EVENT_SUICIDE,
    };

    class GrowEvent : public BasicEvent
    {
    public:
        GrowEvent(Creature& owner, ObjectGuid targetGUID) : BasicEvent(), m_owner(owner), m_targetGUID(targetGUID) { }

        bool Execute(uint64 /*eventTime*/, uint32 /*diff*/)
        {
            if (Creature* target = m_owner.GetCreature(m_owner, m_targetGUID))
                target->SetObjectScale(1.0f);
            return true;
        }

    private:
        Creature& m_owner;
        ObjectGuid m_targetGUID;
    };

    class GrowVisualEvent : public BasicEvent
    {
    public:
        GrowVisualEvent(Creature& owner, ObjectGuid targetGUID) : BasicEvent(), m_owner(owner), m_targetGUID(targetGUID) { }

        bool Execute(uint64 /*eventTime*/, uint32 /*diff*/)
        {
            if (Creature* target = m_owner.GetCreature(m_owner, m_targetGUID))
                target->CastSpell(target, SPELL_FIERY_BARRIER_3, false);
            return true;
        }

    private:
        Creature& m_owner;
        ObjectGuid m_targetGUID;
    };

    struct npc_calenAI : public ScriptedAI
    {
        npc_calenAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            events.Reset();
            me->SetReactState(REACT_PASSIVE);
            events.ScheduleEvent(EVENT_FIERY_BARRIER, 500);
            events.ScheduleEvent(EVENT_SPAWN_VISUAL, 100);
        }

        void SpellHit(Unit* /*caster*/, const SpellInfo * spell) override
        {
            if (spell->Id == SPELL_TWILIGHT_BLAST_CALEN)
            {
                events.ScheduleEvent(EVENT_SAY_FIRES_DIM, 3500);
                events.ScheduleEvent(EVENT_BUFF_RAID, 10000);
                events.ScheduleEvent(EVENT_SUICIDE, 20000);
            }
        }

        void JustSummoned(Creature* summon) override
        {
            if (summon->GetEntry() == NPC_FIERY_BARRIER)
            {
                me->m_Events.AddEvent(new GrowEvent(*me, summon->GetGUID()), me->m_Events.CalculateTime(2000));
                me->m_Events.AddEvent(new GrowVisualEvent(*me, summon->GetGUID()), me->m_Events.CalculateTime(4000));
                summon->CastSpell(summon, SPELL_FIERY_BARRIER_2, false);
                summon->DespawnOrUnsummon(20000);
            }
        }

        void DoAction(int32 action) override
        {
            if (action == ACTION_MANA_DEPLETED)
                Talk(SAY_CALEN_VICTORY);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_SPAWN_VISUAL:
                    DoCast(me, SPELL_SPAWN_EFFECT, true);
                    break;
                case EVENT_FIERY_BARRIER:
                    Talk(SAY_CALEN_SPAWN);
                    DoCast(me, SPELL_FIERY_BARRIER, false);
                    break;
                case EVENT_START_CHANNEL:
                    Talk(SAY_CALEN_CHANNEL);
                    events.ScheduleEvent(EVENT_CHANNEL_DOT, 2000);
                    break;
                case EVENT_CHANNEL_DOT:
                    events.ScheduleEvent(EVENT_CHANNEL_DOT, 2000);
                    break;
                case EVENT_SAY_VICTORY:
                    Talk(SAY_CALEN_VICTORY);
                    break;
                case EVENT_SAY_FAILURE:
                    break;
                case EVENT_SAY_FIRES_DIM:
                    Talk(SAY_CALEN_FIRES_DIM);
                    break;
                case EVENT_BUFF_RAID:
                    DoCast(me, SPELL_ESSENCE_OF_THE_RED, false);
                    break;
                case EVENT_SUICIDE:
                    DoCast(me, SPELL_SUICIDE, false);
                    break;
                default:
                    break;
                }
            }
        }
    private:
        EventMap events;
    };
public:
    npc_calen() : CreatureScript("npc_calen") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_calenAI(creature);
    }
};

class npc_pulsing_twilight_egg : public CreatureScript
{
    enum
    {
        SPELL_TWILIGHT_XPLOSION         = 95789,
        SPELL_TWILIGHT_INFUSION         = 87655,
        SPELL_TWILIGHT_CARAPACE         = 87654
    };

    struct npc_pulsing_twilight_eggAI : public ScriptedAI
    {
        npc_pulsing_twilight_eggAI(Creature* creature) : ScriptedAI(creature)
        {
            //summonerGUID.Clear();
            me->SetReactState(REACT_PASSIVE);
        }

        void Reset()
        {
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (damage > me->GetHealth())
                DoCast(me, SPELL_TWILIGHT_XPLOSION, true);
        }

        //void IsSummonedBy(Unit* summoner)
        //{
        //    summonerGUID = summoner->GetGUID();
        //}

        //void JustDied(Unit* killer)
        //{
        //    if (Creature* creature = ObjectAccessor::GetCreature(*me, summonerGUID))
        //        creature->AI()->Set
        //}

        void DoAction(int32 action) override
        {
            if (action == ACTION_TWILIGHT_INFUSION)
            {
                me->RemoveAurasDueToSpell(SPELL_TWILIGHT_CARAPACE);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_UNK_15);

                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    DoCast(summoner, SPELL_TWILIGHT_INFUSION, false);
            }
            else if (action == ACTION_INFUSION_END)
            {
                me->RemoveAllAuras();
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_UNK_15);
                DoCast(me, SPELL_TWILIGHT_CARAPACE, true);
            }
        }

        void UpdateAI(uint32) { }
    private:
        //uint64 summonerGUID;
    };
public:

    npc_pulsing_twilight_egg() : CreatureScript("npc_pulsing_twilight_egg") { }

    CreatureAI * GetAI (Creature* creature) const
    {
        return new npc_pulsing_twilight_eggAI(creature);
    }
};

class npc_sinestra_shadow_orb : public CreatureScript
{
    struct npc_sinestra_shadow_orbAI : public ScriptedAI
    {
        npc_sinestra_shadow_orbAI(Creature* creature) : ScriptedAI(creature)
        {
            targetGUID.Clear();
            aggroTimer = 0;
            castTimer = 0;
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
        }

        void SetGUID(ObjectGuid guid, int32) override
        {
            targetGUID = guid;
            SetCombatMovement(false);
            aggroTimer = 2000;
            castTimer = 3000;
        }

        void UpdateAI(uint32 diff) override
        {
            if (aggroTimer)
            {
                if (aggroTimer <= diff)
                {
                    if (Player * player = ObjectAccessor::GetPlayer(*me, targetGUID))
                        DoCast(player, SPELL_AGGRO_CREATOR, false);
                    aggroTimer = 0;
                }else aggroTimer -= diff;
            }

            if (castTimer)
            {
                if (castTimer <= diff)
                {
                    SetCombatMovement(true);

                    if (Player * player = ObjectAccessor::GetPlayer(*me, targetGUID))
                    {
                        DoCast(me, SPELL_TWILIGHT_PULSE, false);
                        me->GetMotionMaster()->MoveFollow(player, 2.0f, 0.0f);
                    }

                    if (me->GetEntry() == NPC_SHADOW_ORB_B)
                        if (Creature* creature = me->FindNearestCreature(NPC_SHADOW_ORB_A, 500.0f))
                            DoCast(creature, SPELL_TWILIGHT_SLICER, false);

                    me->ClearUnitState(UNIT_STATE_CASTING);

                    castTimer = 0;
                }else castTimer -= diff;
            }
        }

    private:
        ObjectGuid targetGUID;
        uint32 aggroTimer;
        uint32 castTimer;
    };
public:

    npc_sinestra_shadow_orb() : CreatureScript("npc_sinestra_shadow_orb") { }

    CreatureAI * GetAI (Creature* creature) const
    {
        return new npc_sinestra_shadow_orbAI(creature);
    }
};

enum
{
    SPELL_WRACK_PRIMARY         = 89421,
    SPELL_WRACK_SECONDARY       = 89435
};

class spell_wrack_periodic_dot : public SpellScriptLoader
{
    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl)

            void OnApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
        {
            aurEff->GetBase()->SetDuration(aurEff->GetAmount());
        }

        void OnRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
        {
            Unit* caster = GetCaster();
            Unit* target = GetTarget();
            if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_ENEMY_SPELL || !caster)
                return;

            int32 bp0 = aurEff->GetBaseAmount();
            int32 bp1 = aurEff->GetBase()->GetDuration();
            target->CastCustomSpell(target, SPELL_WRACK_SECONDARY, &bp0, &bp1, NULL, true, NULL, NULL, caster->GetGUID());
        }

        void HandleEffectPeriodicUpdate(AuraEffect* aurEff)
        {
            aurEff->SetAmount(aurEff->GetAmount() * 1.5);
            aurEff->GetBase()->SetNeedClientUpdateForTargets(); // tooltip update
        }

        void Register()
        {
            OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(aura_impl::HandleEffectPeriodicUpdate, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
            OnEffectApply += AuraEffectApplyFn(aura_impl::OnApply, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            OnEffectRemove += AuraEffectRemoveFn(aura_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_wrack_periodic_dot() : SpellScriptLoader("spell_wrack_periodic_dot") { }

    AuraScript* GetAuraScript() const
    {
        return new aura_impl();
    }
};

class spell_wrack_effect : public SpellScriptLoader
{
    class WrackFilter
    {
        ObjectGuid _guid;
    public:
        WrackFilter(ObjectGuid casterGUID) : _guid(casterGUID) { }

        bool operator()(WorldObject* target) const
        {
            Unit* unit = (Unit *)target;
            return unit->HasAura(SPELL_WRACK_PRIMARY) || (unit->HasAura(SPELL_WRACK_SECONDARY) && !unit->HasAura(SPELL_WRACK_SECONDARY, _guid));
        }
    };

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl)

            void FilterTargets(WorldObjectList& targets)
        {
            targets.remove(GetCaster());
            targets.remove_if (WrackFilter(GetCaster()->GetGUID()));
            if (targets.size() > 2)
                targets.resize(2);
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::FilterTargets, EFFECT_1, TARGET_UNIT_SRC_AREA_ENTRY);
        }
    };

public:
    spell_wrack_effect() : SpellScriptLoader("spell_wrack_effect") { }

    SpellScript * GetSpellScript() const
    {
        return new spell_impl();
    }
};

class spell_bot_slicer_periodic : public SpellScriptLoader
{
    class SlicerFilter
    {
        Unit* _me;
        Unit* _otherOrb;
    public:
        SlicerFilter(Unit* me, Unit* otherOrb) : _me(me), _otherOrb(otherOrb) { }

        bool operator()(WorldObject* unit) const
        {
            return !unit->IsInBetween(_me, _otherOrb, 2.0f);
        }
    };

    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl)

            void FilterTargets(WorldObjectList& targets)
        {
            if (targets.empty())
                return;

            if (Unit* caster = GetCaster())
                if (Unit* target = GetOriginalCaster())
                {
                    targets.remove_if (SlicerFilter(caster, target));
                    return;
                }
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        }
    };

public:
    spell_bot_slicer_periodic() : SpellScriptLoader("spell_bot_slicer_periodic") { }

    SpellScript * GetSpellScript() const
    {
        return new spell_impl();
    }
};

class spell_mana_barrier : public SpellScriptLoader
{
    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl)

            void HandleEffectPeriodic(AuraEffect const* /*aurEff*/)
        {
            Unit* target = GetTarget();
            uint64 hpDiff = target->GetMaxHealth() - target->GetHealth();
            if (hpDiff > 0)
            {
                int32 curMana = target->GetPower(POWER_MANA);
                if (curMana > 0)
                {
                    target->SetPower(POWER_MANA, target->GetMaxPower(POWER_MANA) - hpDiff / 2);

                    curMana = target->GetPower(POWER_MANA);
                    if (curMana > 0)
                        target->ToCreature()->AI()->DoAction(ACTION_MANA_CHANGED);
                    else
                        target->ToCreature()->AI()->DoAction(ACTION_MANA_DEPLETED);
                }
                else

                    target->SetHealth(target->GetMaxHealth());
            }
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_impl::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };
public:
    spell_mana_barrier() : SpellScriptLoader("spell_mana_barrier") { }

    AuraScript* GetAuraScript() const
    {
        return new aura_impl();
    }
};

class spell_pyrrhic_focus : public SpellScriptLoader
{
    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl)

            void HandleEffectPeriodic(AuraEffect const* /*aurEff*/)
        {
            Unit* target = GetTarget();
            //target->SetPower(POWER_MANA, target->GetMaxPower(POWER_MANA));
            //int32 manaChange = target->ModifyPowerPct(POWER_MANA, -POWER_DECREASE_PCT);
            //int32 hpChange = target->GetHealth() - manaChange;
            uint32 hpChange = target->GetHealth() - target->CountPctFromMaxHealth(POWER_DECREASE_PCT);
            if (hpChange > 0)
                target->SetHealth(hpChange);
            else
                target->Kill(target);
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_impl::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };
public:
    spell_pyrrhic_focus() : SpellScriptLoader("spell_pyrrhic_focus") { }

    AuraScript* GetAuraScript() const
    {
        return new aura_impl();
    }
};

class npc_egg_visual_stalker : public CreatureScript
{
    struct npc_egg_visual_stalkerAI : public ScriptedAI
    {
        npc_egg_visual_stalkerAI(Creature* creature) : ScriptedAI(creature)
        {
            sinestraGUID.Clear();
            visualTimer = 0;
            step = 0;
        }

        void Reset() override
        {
        }

        void SetGUID(ObjectGuid guid, int32 type) override
        {
            if (type == ACTION_EGGS_VISUAL)
            {
                sinestraGUID = guid;
                visualTimer = 500;
                step = 1;
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (step && step < 10)
            {
                if (visualTimer <= diff)
                {
                    if (Creature* sinestra = me->GetCreature(*me, sinestraGUID))
                        DoCast(sinestra, SPELL_ABSORB_ESSENCE, false);
                    visualTimer = 2000;
                    ++step;
                }else visualTimer -= diff;
            }
        }
    private:
        uint8 step;
        uint32 visualTimer;
        ObjectGuid sinestraGUID;
    };
public:
    npc_egg_visual_stalker() : CreatureScript("npc_egg_visual_stalker") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_egg_visual_stalkerAI(creature);
    }
};

class npc_sinestra_twilight_spitecaller : public CreatureScript
{
    enum
    {
        SPELL_UNLEASH_ESSENCE       = 90028,
    };

    struct npc_sinestra_twilight_spitecallerAI : public ScriptedAI
    {
        npc_sinestra_twilight_spitecallerAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
            attackTimer = 0;
        }

        void Reset()
        {
            essenceTimer = urand(8000, 10000);
        }

        void IsSummonedBy(Unit* /*summoner*/)
        {
            me->GetMotionMaster()->MoveSplinePath(0, false, false, 30.0f);
            attackTimer = me->GetSplineDuration() + 2000;
        }

        void UpdateAI(uint32 diff)
        {
            if (attackTimer)
            {
                if (attackTimer <= diff)
                {
                    me->SetHomePosition(*me);
                    DoZoneInCombat();
                    me->SetReactState(REACT_AGGRESSIVE);
                    attackTimer = 0;
                }else attackTimer -= diff;
            }

            if (!UpdateVictim())
                return;

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (essenceTimer <= diff)
            {
                DoCast(me, SPELL_UNLEASH_ESSENCE, false);
                essenceTimer = urand(25000, 30000);
            }else essenceTimer -= diff;

            DoMeleeAttackIfReady();
        }

    private:
        uint32 essenceTimer;
        uint32 attackTimer;
    };
public:
    npc_sinestra_twilight_spitecaller() : CreatureScript("npc_sinestra_twilight_spitecaller") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_sinestra_twilight_spitecallerAI(creature);
    }
};

class spell_sinestra_indomitable : public SpellScriptLoader
{
    enum
    {
        SPELL_INDOMITABLE   = 90044
    };

    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl)

            void HandleEffectPeriodic(AuraEffect const* /*aurEff*/)
        {
            Unit* target = GetTarget();
            if (target->HasUnitState(UNIT_STATE_ROOT | UNIT_STATE_STUNNED | UNIT_STATE_DISTRACTED | UNIT_STATE_FLEEING | UNIT_STATE_CONFUSED))
            {
                target->RemoveMovementImpairingAuras();
                target->CastSpell(target, SPELL_INDOMITABLE, true);
            }
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_impl::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        }
    };
public:
    spell_sinestra_indomitable() : SpellScriptLoader("spell_sinestra_indomitable") { }

    AuraScript* GetAuraScript() const
    {
        return new aura_impl();
    }
};

enum
{
    SPELL_TWILIGHT_ESSENCE_EFF      = 88146,
    SPELL_TWILIGHT_ESSENCE_EFF_25   = 92950,
    SPELL_TWILIGHT_ESSENCE_STACK    = 89288
};

class npc_sinestra_twilight_whelp : public CreatureScript
{
    enum
    {
        EMOTE_ESSENCE,
        EMOTE_REVIVED,
        EMOTE_DESINTEGRATE,

        NPC_TWILIGHT_ESSENCE            = 48018,
        SPELL_TWILIGHT_SPIT             = 89299
    };

    struct npc_sinestra_twilight_whelpAI : public ScriptedAI
    {
        npc_sinestra_twilight_whelpAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetCanFly(true);
            revived = false;
            summonerGUID.Clear();
            attackTimer = 0;
            died = false;
            poolTimer = 0;
        }

        void Reset()
        {
            spitTimer = urand(5000, 8000);
        }

        void SpellHit(Unit* caster, const SpellInfo * spell)
        {
            if (me->IsAlive() || revived)
                return;

            if (spell->Id == SPELL_TWILIGHT_ESSENCE_EFF || spell->Id == SPELL_TWILIGHT_ESSENCE_EFF_25)
            {
                if (caster->GetGUID() == essenceGUID)
                    return;

                revived = true;
                died = false;
                me->SetReactState(REACT_AGGRESSIVE);
                me->SetHomePosition(*me);
                me->Respawn(true);
                Talk(EMOTE_REVIVED);
            }
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if(died)
            {
                damage = 0;
                return;
            }

            if(damage > me->GetHealth())
            {
                died = true;
                damage = 0;
                me->SetReactState(REACT_PASSIVE);
                me->RemoveAllAuras();
                me->SetHealth(0);
                AttackStop();
                poolTimer = 3000;
            }
        }

        void IsSummonedBy(Unit* summoner)
        {
            summonerGUID = summoner->GetGUID();
            me->GetMotionMaster()->MoveSplinePath(0, true, false, 20.0f);
            attackTimer = me->GetSplineDuration() + 500;
        }

        void UpdateAI(uint32 diff)
        {
            if (died)
            {
                if (poolTimer)
                {
                    if (poolTimer <= diff)
                    {
                        if (Creature* owner = me->GetCreature(*me, summonerGUID))
                            if (Creature* essence = owner->SummonCreature(NPC_TWILIGHT_ESSENCE, *me))
                            {
                                essenceGUID = essence->GetGUID();

                                if (revived)
                                {
                                    Talk(EMOTE_DESINTEGRATE);
                                    me->DespawnOrUnsummon();
                                }
                                else
                                    Talk(EMOTE_ESSENCE);
                                me->setDeathState(JUST_DIED);
                                me->DealDamage(me, me->GetMaxHealth());
                            }
                        poolTimer = 0;
                    }else poolTimer -= diff;
                }
                return;
            }

            if (attackTimer)
            {
                if (attackTimer <= diff)
                {
                    me->SetHomePosition(*me);
                    DoZoneInCombat();
                    me->SetReactState(REACT_AGGRESSIVE);
                    attackTimer = 0;
                }else attackTimer -= diff;
            }

            if (!UpdateVictim())
                return;

            if (spitTimer <= diff)
            {
                DoCastVictim(SPELL_TWILIGHT_SPIT, false);
                spitTimer = urand(8000, 10000);
            }else spitTimer -= diff;

            DoMeleeAttackIfReady();
        }

    private:
        bool revived;
        bool died;
        uint32 poolTimer;
        ObjectGuid essenceGUID;
        ObjectGuid summonerGUID;
        uint32 attackTimer;
        uint32 spitTimer;
    };
public:
    npc_sinestra_twilight_whelp() : CreatureScript("npc_sinestra_twilight_whelp") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_sinestra_twilight_whelpAI(creature);
    }
};

class npc_sinestra_twilight_drake : public CreatureScript
{
    enum
    {
        SPELL_TWILIGHT_BREATH           = 90083,
        SPELL_ABSORB_ESSENCE            = 90107,
    };

    struct npc_sinestra_twilight_drakeAI : public ScriptedAI
    {
        npc_sinestra_twilight_drakeAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
            attackTimer = 0;
        }

        void Reset()
        {
            breathTimer = 8000;
        }

        void IsSummonedBy(Unit* /*summoner*/)
        {
            me->GetMotionMaster()->MoveSplinePath(0, true, false, 20.0f);
            attackTimer = me->GetSplineDuration() + 500;
        }

        void SpellHit(Unit* caster, const SpellInfo * spell)
        {
            if (!me->IsAlive())
                return;

            if (spell->Id == SPELL_TWILIGHT_ESSENCE_EFF || spell->Id == SPELL_TWILIGHT_ESSENCE_EFF_25)
            {
                DoCast(me, SPELL_ABSORB_ESSENCE, true);
                if (Aura * aur = caster->GetAura(RAID_MODE<uint32>(SPELL_TWILIGHT_ESSENCE_STACK, 92952)))
                {
                    if (aur->GetStackAmount() > 1)
                        aur->ModStackAmount(-1);
                    else
                    {
                        caster->RemoveAllAuras();
                        caster->ToCreature()->DespawnOrUnsummon(1000);
                    }
                }
            }
        }

        void UpdateAI(uint32 diff)
        {
            if (attackTimer)
            {
                if (attackTimer <= diff)
                {
                    me->SetHomePosition(*me);
                    DoZoneInCombat();
                    me->SetReactState(REACT_AGGRESSIVE);
                    attackTimer = 0;
                }else attackTimer -= diff;
            }

            if (!UpdateVictim())
                return;

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (breathTimer <= diff)
            {
                DoCast(me, SPELL_TWILIGHT_BREATH, false);
                breathTimer = urand(12000, 15000);
            }else breathTimer -= diff;

            DoMeleeAttackIfReady();
        }

    public:
        uint32 breathTimer;
        uint32 attackTimer;
    };
public:
    npc_sinestra_twilight_drake() : CreatureScript("npc_sinestra_twilight_drake") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_sinestra_twilight_drakeAI(creature);
    }
};

class spell_sinestra_twilight_essence_periodic : public SpellScriptLoader
{
    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl)

        void FilterTargets(WorldObjectList& targets)
        {
            if (targets.empty())
                return;

            Unit* caster = GetCaster();
            if (!caster)
                return;

            float dist = 5.0f;
            if (Aura * aur = caster->GetAura(SPELL_TWILIGHT_ESSENCE_STACK))
            {
                dist *= 1.0f + float(aur->GetEffect(EFFECT_0)->GetAmount()) / 100.0f;
            }
            else
                return;

            for (WorldObjectList::iterator itr = targets.begin(); itr != targets.end();)
            {
                if ((*itr)->GetExactDist2d(caster) > dist)
                    itr = targets.erase(itr);
                else
                    ++itr;
            }
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::FilterTargets, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
        }
    };

public:
    spell_sinestra_twilight_essence_periodic() : SpellScriptLoader("spell_sinestra_twilight_essence_periodic") { }

    SpellScript * GetSpellScript() const
    {
        return new spell_impl();
    }
};

class spell_sinestra_twilight_essence : public SpellScriptLoader
{
    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl)

            void HandleEffectPeriodic(AuraEffect const* aurEff)
        {
            Unit* target = GetTarget();
            if (aurEff->GetTickNumber() % 4 == 0) // every 8 secs
                target->CastSpell(target, SPELL_TWILIGHT_ESSENCE_STACK, true);
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_impl::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };
public:
    spell_sinestra_twilight_essence() : SpellScriptLoader("spell_sinestra_twilight_essence") { }

    AuraScript* GetAuraScript() const
    {
        return new aura_impl();
    }
};

class at_sinestra_spawn : public AreaTriggerScript
{
public:
    at_sinestra_spawn() : AreaTriggerScript("at_sinestra_spawn") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/)
    {
        if (InstanceScript* instance = player->GetInstanceScript())
            if (instance->instance->IsHeroic())
                instance->SetData(DATA_SUMMON_SINESTRA, 1);
        return true;
    }
};

void AddSC_boss_sinestra()
{
    new boss_sinestra();
    new npc_pulsing_twilight_egg();
    new npc_calen();
    new npc_sinestra_controller();
    new npc_sinestra_shadow_orb();
    new spell_wrack_periodic_dot();
    new spell_wrack_effect();
    new spell_mana_barrier();
    new spell_pyrrhic_focus();
    new npc_egg_visual_stalker();
    new spell_bot_slicer_periodic();
    new npc_sinestra_twilight_spitecaller();
    new spell_sinestra_indomitable();
    new npc_sinestra_twilight_whelp();
    new npc_sinestra_twilight_drake();
    new spell_sinestra_twilight_essence_periodic();
    new spell_sinestra_twilight_essence();
    new at_sinestra_spawn();
};
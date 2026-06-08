#include "blackwing_descent.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"

enum Entities
{
    NPC_INTRO_NEFARIUS_THRONE             = 43401,
    NPC_INTRO_DWARVEN_BRAZIER             = 43402,
    NPC_INTRO_MEMORY_FOG                  = 43400,
    NPC_INTRO_MALORIAK                    = 43404,
    NPC_INTRO_ATRAMEDES                   = 43407,
    NPC_LARGE_SPOTLIGHT                   = 15897
    //NPC_INTRO_NEFARIAN                    = 43396
};

enum Spells
{
    SPELL_BLIND_WHELP               = 81214,
    SPELL_POTION_IN_HAND            = 81217,
    SPELL_APPLY_MIXTURE             = 81221,
    SPELL_COWER                     = 49775,
    SPELL_SPOTLIGHT                 = 46975
};

struct spawn
{
    uint32 entry;
    Position pos;
};

static const spawn introSpawn[7] =
{
    {NPC_INTRO_NEFARIUS_THRONE, {146.355988f, -245.029099f, 74.929497f, 2.260429f}},
    //{NPC_INTRO_NEFARIAN, {143.501663f, -241.307678f, 74.920464f, 2.260429f}},
    {NPC_INTRO_DWARVEN_BRAZIER, {137.310654f, -255.867554f, 74.922279f, 0.0f}},
    {NPC_INTRO_DWARVEN_BRAZIER, {159.494232f, -238.714050f, 74.963463f, 0.0f}},
    {NPC_INTRO_MALORIAK, {142.082611f, -208.269547f, 74.907280f, 4.443843f}},
    {NPC_INTRO_ATRAMEDES, {133.746094f, -195.026901f, 74.907272f, 4.589140f}},
    {NPC_INTRO_MEMORY_FOG, {157.851318f, -225.106094f, 75.453415f, 6.203718f}},
    //{NPC_INTRO_MEMORY_FOG, {178.018478f, -226.712082f, 75.453415f, 6.203718}},
};

static const Position centerPos = {139.053238f, -225.190063f, 75.453407f, 0.0f};

enum Events
{
    EVENT_N_TALK_1          = 1,
    EVENT_M_TALK_1,
    EVENT_N_TALK_2,
    EVENT_M_TALK_2,
    EVENT_M_TALK_3,
    EVENT_M_TALK_4,
    EVENT_M_TALK_5,
    EVENT_A_MOVE,
    EVENT_M_TALK_6,
    EVENT_M_THROW,
    EVENT_N_TALK_3,
    EVENT_A_AURA,
    EVENT_N_TALK_4,
    EVENT_M_TALK_7,
    EVENT_N_TALK_5,
    EVENT_N_TALK_6,
    EVENT_N_TALK_7,
    EVENT_M_TALK_8,
    EVENT_DESPAWN,
    EVENT_SPOTLIGHT
};

class npc_nefarian_atramedes_intro : public CreatureScript
{
    struct npc_nefarian_atramedes_introAI : public ScriptedAI
    {
        npc_nefarian_atramedes_introAI(Creature* creature) : ScriptedAI(creature), summons(me) { }

        void Reset()
        {
            timerNext = 0;
            atramedesGUID.Clear();
            maloriakAI = NULL;
            maloriak = NULL;
            events.Reset();

            for(int i=0; i<6; ++i)
                me->SummonCreature(introSpawn[i].entry, introSpawn[i].pos);

            events.ScheduleEvent(EVENT_N_TALK_1, 5000);
        }

        void JustSummoned(Creature* summon)
        {
            if(summon->GetEntry() == NPC_INTRO_MALORIAK)
            {
                maloriakAI = summon->AI();
                maloriak = summon;
            }
            else if (summon->GetEntry() == NPC_INTRO_ATRAMEDES)
                atramedesGUID = summon->GetGUID();
            summons.Summon(summon);
        }

        void UpdateAI(uint32 diff)
        {
            events.Update(diff);

            if(uint32 eventId = events.ExecuteEvent())
            {
                if(!maloriakAI)
                    return;

                switch(eventId)
                {
                case EVENT_N_TALK_1:
                    Talk(0);
                    timerNext = 11000;
                    break;
                case EVENT_M_TALK_1:
                    maloriakAI->Talk(0);
                    timerNext = 10000;
                    break;
                case EVENT_N_TALK_2:
                    Talk(1);
                    timerNext = 4500;
                    break;
                case EVENT_M_TALK_2:
                    maloriakAI->Talk(1);
                    timerNext = 2000;
                    break;
                case EVENT_M_TALK_3:
                    maloriakAI->Talk(2);
                    timerNext = 10000;
                    break;
                case EVENT_M_TALK_4:
                    maloriakAI->Talk(3);
                    timerNext = 4500;
                    break;
                case EVENT_M_TALK_5:
                    maloriakAI->Talk(4);
                    timerNext = 2000;
                    break;
                case EVENT_A_MOVE:
                    if(Creature* atramedes = me->GetCreature(*me, atramedesGUID))
                        atramedes->GetMotionMaster()->MovePoint(0, centerPos);
                    timerNext = 4000;
                    break;
                case EVENT_M_TALK_6:
                    maloriakAI->DoCast(maloriak, SPELL_POTION_IN_HAND);
                    maloriakAI->Talk(5);
                    timerNext = 8000;
                    break;
                case EVENT_M_THROW:
                    maloriakAI->DoCast(maloriak, SPELL_APPLY_MIXTURE);
                    timerNext = 12000;
                    break;
                case EVENT_N_TALK_3:
                    Talk(2);
                    timerNext = 3000;
                    break;
                case EVENT_A_AURA:
                    if(Creature* atramedes = me->GetCreature(*me, atramedesGUID))
                        atramedes->CastSpell(atramedes, SPELL_BLIND_WHELP, true);
                    timerNext = 6000;
                    break;
                case EVENT_N_TALK_4:
                    maloriakAI->DoCast(maloriak, SPELL_COWER);
                    Talk(3);
                    timerNext = 4000;
                    break;
                case EVENT_M_TALK_7:
                    maloriakAI->Talk(6);
                    timerNext = 5000;
                    break;
                case EVENT_N_TALK_5:
                    Talk(4);
                    timerNext = 3000;
                    break;
                case EVENT_N_TALK_6:
                    Talk(5);
                    timerNext = 7000;
                    break;
                case EVENT_N_TALK_7:
                    Talk(6);
                    timerNext = 7000;
                    break;
                case EVENT_M_TALK_8:
                    maloriakAI->Talk(7);
                    timerNext = 8000;
                    break;
                case EVENT_DESPAWN:
                    summons.DespawnAll();
                    me->SetVisible(false);
                    me->DespawnOrUnsummon(15000);
                    timerNext = 3000;
                    break;
                case EVENT_SPOTLIGHT:
                    if(InstanceScript * instance = me->GetInstanceScript())
                        instance->SetData(DATA_ATRAMEDES_INTRO, 1);
                    if(Creature* spotlight = me->SummonCreature(NPC_LARGE_SPOTLIGHT, 226.463699f, -224.728439f, 74.841087f, 0.0f, TEMPSUMMON_TIMED_DESPAWN, 10000))
                    {
                        //spotlight->SetFloatValue(OBJECT_FIELD_SCALE_X, 4.0f);
                        spotlight->CastSpell(spotlight, SPELL_SPOTLIGHT, true);
                    }
                    return;
                default:
                    return;
                };

                if(timerNext)
                    events.ScheduleEvent(++eventId, timerNext);
            }
        }

    private:
        SummonList summons;
        EventMap events;
        CreatureAI * maloriakAI;
        Creature * maloriak;
        ObjectGuid atramedesGUID;
        uint32 timerNext;
    };
public:
    npc_nefarian_atramedes_intro() : CreatureScript("npc_nefarian_atramedes_intro") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_nefarian_atramedes_introAI(creature);
    };
};

enum SpiritSpells
{

    SPELL_AVATAR                        = 80645,
    SPELL_WHIRLWIND                     = 80652,
    SPELL_CHAIN_LIGHTNING               = 80646,
    SPELL_STORMBOLT                     = 80648,
    SPELL_EXECUTION_SENTENCE            = 80727,
    SPELL_THUNDERCLAP                   = 80649,
    SPELL_BURDEN_OF_THE_CROWN           = 80718,
    SPELL_STONEBLOOD                    = 80655,
    SPELL_SHIELD_OF_LIGHT               = 80747,

    SPELL_SPIRIT_OF_THAURISSAN          = 80766,
    SPELL_SPIRIT_OF_BURNINGEYE          = 80770,
    SPELL_SPIRIT_OF_SHADOWFORGE         = 80769,
    SPELL_SPIRIT_OF_ANVILRAGE           = 80768,
    SPELL_SPIRIT_OF_IRONSTAR            = 80767,
    SPELL_SPIRIT_OF_MOLTENFIST          = 80764,
    SPELL_SPIRIT_OF_COREHAMMER          = 80763,
    SPELL_SPIRIT_OF_ANGERFORGE          = 80762,

    SPELL_BESTOWAL_OF_THAURISSAN        = 80871,
    SPELL_BESTOWAL_OF_BURNINGEYE        = 80872,
    SPELL_BESTOWAL_OF_SHADOWFORGE       = 80873,
    SPELL_BESTOWAL_OF_ANVILRAGE         = 80874,
    SPELL_BESTOWAL_OF_IRONSTAR          = 80875,
    SPELL_BESTOWAL_OF_MOLTENFIST        = 80876,
    SPELL_BESTOWAL_OF_COREHAMMER        = 80877,
    SPELL_BESTOWAL_OF_ANGERFORGE        = 80878,

    EVENT_AVATAR                        = 1,
    EVENT_WHIRLWIND                     = 2,
    EVENT_CHAIN_LIGHTNING               = 3,
    EVENT_STORMBOLT                     = 4,
    EVENT_EXECUTION_SENTENCE            = 5,
    EVENT_THUNDERCLAP                   = 6,
    EVENT_BURDEN_OF_THE_CROWN           = 7,
    EVENT_STONEBLOOD                    = 8,

    MAX_SPIRITS                         = 9
};

struct SpiritData
{
    uint32 auraId;
    uint32 spreadId;
    uint32 eventId;
};

static const SpiritData spiritData[MAX_SPIRITS] =
{
    {SPELL_SPIRIT_OF_THAURISSAN  , SPELL_BESTOWAL_OF_THAURISSAN    , EVENT_AVATAR},
    {SPELL_SPIRIT_OF_BURNINGEYE  , SPELL_BESTOWAL_OF_BURNINGEYE    , EVENT_WHIRLWIND},
    {SPELL_SPIRIT_OF_SHADOWFORGE , SPELL_BESTOWAL_OF_SHADOWFORGE   , EVENT_CHAIN_LIGHTNING},
    {SPELL_SPIRIT_OF_ANVILRAGE   , SPELL_BESTOWAL_OF_ANVILRAGE     , EVENT_STORMBOLT},
    {SPELL_SPIRIT_OF_IRONSTAR    , SPELL_BESTOWAL_OF_IRONSTAR      , EVENT_EXECUTION_SENTENCE},
    {SPELL_SPIRIT_OF_MOLTENFIST  , SPELL_BESTOWAL_OF_MOLTENFIST    , EVENT_THUNDERCLAP},
    {SPELL_SPIRIT_OF_COREHAMMER  , SPELL_BESTOWAL_OF_COREHAMMER    , EVENT_BURDEN_OF_THE_CROWN},
    {SPELL_SPIRIT_OF_ANGERFORGE  , SPELL_BESTOWAL_OF_ANGERFORGE    , EVENT_STONEBLOOD}
};

class npc_atramedes_spirit : public CreatureScript
{
    struct npc_atramedes_spiritAI : public ScriptedAI
    {
        npc_atramedes_spiritAI(Creature* creature) : ScriptedAI(creature)
        {
            auraSpellId = me->m_spells[0];
            spreadSpellId = me->m_spells[1];

            if (!auraSpellId || !spreadSpellId)
                TC_LOG_ERROR("misc", "Scripts/Blackwing Descent: Creature %u (%s) missing spells: auraSpellId = %u, spreadSpellId = %u",
                me->GetEntry(), me->GetName().c_str(), auraSpellId, spreadSpellId);

            for (int i=0; i<MAX_SPIRITS; ++i)
                auraData[i] = (spiritData[i].auraId == auraSpellId) ? true : false;
        }

        void Reset()
        {
            done = false;
            events.Reset();

            //DoCast(me, auraSpellId, true);

            for (int i=0; i<MAX_SPIRITS; ++i)
                if (auraData[i])
                    DoCast(me, spiritData[i].auraId, true);
        }

        void EnterCombat(Unit* who)
        {
            me->CallForHelp(50.0f);
            ScriptedAI::EnterCombat(who);
            ScheduleEvents();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (!done && damage >= me->GetHealth())
            {
                done = true;
                DoCast(me, spreadSpellId, true);
            }
        }

        void SpellHit(Unit* caster, const SpellInfo * spell)
        {
            if (caster == me)
                return;

            for (int i=0; i < MAX_SPIRITS; ++i)
            {
                if (spiritData[i].spreadId == spell->Id)
                {
                    auraData[i] = true;
                    DoCast(me, spiritData[i].auraId, true);
                    events.ScheduleEvent(spiritData[i].eventId, urand(5000, 8000));
                }
            }
        }

        void ScheduleEvents()
        {
            for (int i=0; i < MAX_SPIRITS; ++i)
            {
                if (auraData[i])
                    events.ScheduleEvent(spiritData[i].eventId, urand(5000, 8000));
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
                case EVENT_AVATAR:
                    DoCast(me, SPELL_AVATAR, false);
                    events.ScheduleEvent(EVENT_AVATAR, 30000);
                    break;
                case EVENT_WHIRLWIND:
                    DoCast(me, SPELL_WHIRLWIND, false);
                    events.ScheduleEvent(EVENT_WHIRLWIND, urand(20000, 25000));
                    break;
                case EVENT_CHAIN_LIGHTNING:
                    DoCastVictim(SPELL_CHAIN_LIGHTNING);
                    events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(13000, 13500));
                    break;
                case EVENT_STORMBOLT:
                    DoCast(SELECT_TARGET_RANDOM, SPELL_STORMBOLT);
                    events.ScheduleEvent(EVENT_STORMBOLT, urand(15000, 17000));
                    break;
                case EVENT_EXECUTION_SENTENCE:
                    DoCast(me, SPELL_SHIELD_OF_LIGHT, true);
                    DoCast(SELECT_TARGET_RANDOM, SPELL_EXECUTION_SENTENCE);
                    events.ScheduleEvent(EVENT_EXECUTION_SENTENCE, urand(60000, 90000));
                    break;
                case EVENT_THUNDERCLAP:
                    DoCast(me, SPELL_THUNDERCLAP);
                    events.ScheduleEvent(EVENT_THUNDERCLAP, urand(15000, 17000));
                    break;
                case EVENT_BURDEN_OF_THE_CROWN:
                    DoCast(SELECT_TARGET_RANDOM, SPELL_BURDEN_OF_THE_CROWN);
                    events.ScheduleEvent(EVENT_BURDEN_OF_THE_CROWN, urand(25000, 30000));
                    break;
                case EVENT_STONEBLOOD:
                    DoCast(me, SPELL_STONEBLOOD);
                    events.ScheduleEvent(EVENT_STONEBLOOD, urand(25000, 28000));
                    break;
                }
            }

            DoMeleeAttackIfReady();
        }

    private:
        uint32 auraSpellId;
        uint32 spreadSpellId;
        bool auraData[MAX_SPIRITS];
        EventMap events;
        bool done;
    };
public:
    npc_atramedes_spirit() : CreatureScript("npc_atramedes_spirit") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_atramedes_spiritAI(creature);
    }
};

namespace golem
{
    enum
    {
        SPELL_LASER_STRIKE_DMG      = 81066,
        SPELL_FLASH_BOMB_DMG        = 81060
    };
}

class npc_golem_sentry_bwd : public CreatureScript
{
    enum
    {
        SPELL_ELECTRICAL_DISCHARGE      = 81055,
        SPELL_FLASH_BOMB                = 81056,
        SPELL_LASER_STRIKE              = 81063,

        EVENT_DISCHARGE                 = 1,
        EVENT_FLASH_BOMB,
        EVENT_LASER_STRIKE
    };

    struct npc_ai : public ScriptedAI
    {
        npc_ai(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            events.Reset();
        }

        void EnterCombat(Unit* )
        {
            events.ScheduleEvent(EVENT_DISCHARGE, urand(5000, 7000));
            events.ScheduleEvent(EVENT_FLASH_BOMB, urand(10000, 12000));
            events.ScheduleEvent(EVENT_LASER_STRIKE, urand(15000, 17000));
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
                    case EVENT_DISCHARGE:
                        DoCast(SELECT_TARGET_RANDOM, SPELL_ELECTRICAL_DISCHARGE, false, 1);
                        events.ScheduleEvent(EVENT_DISCHARGE, urand(8000, 10000));
                        break;
                    case EVENT_FLASH_BOMB:
                        DoCast(SELECT_TARGET_RANDOM, SPELL_FLASH_BOMB);
                        events.ScheduleEvent(EVENT_FLASH_BOMB, 15000);
                        break;
                    case EVENT_LASER_STRIKE:
                        DoCast(SELECT_TARGET_RANDOM, SPELL_LASER_STRIKE);
                        events.ScheduleEvent(EVENT_LASER_STRIKE, urand(17000, 20000));
                        break;
                    default:
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

    private:
        EventMap events;
    };
public:
    npc_golem_sentry_bwd() : CreatureScript("npc_golem_sentry_bwd") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_ai(creature);
    }
};

class npc_golem_sentry_bomb : public CreatureScript
{

    struct npc_ai : public ScriptedAI
    {
        npc_ai(Creature* creature, uint32 spellId, uint32 timer)
            : ScriptedAI(creature)
            , _spellId(spellId)
            , _timer(timer)
        { }

        void Reset()
        {
            SetCombatMovement(false);
            damageTimer = _timer;
        }

        void MoveInLineOfSight(Unit* ) { }

        void UpdateAI(uint32 diff)
        {
            if (!damageTimer)
                return;

            if (damageTimer <= diff)
            {
                DoCast(me, _spellId, true);
                damageTimer = 0;
            } else damageTimer -= diff;
        }

    private:
        uint32 damageTimer;
        uint32 _spellId;
        uint32 _timer;
    };

public:

    uint32 _spellId;
    uint32 _timer;

    npc_golem_sentry_bomb(const char* name, uint32 spellId, uint32 timer)
        : CreatureScript(name)
        , _spellId(spellId)
        , _timer(timer)
    { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_ai(creature, _spellId, _timer);
    }
};

void AddSC_blackwing_descent()
{
    new npc_nefarian_atramedes_intro();
    new npc_atramedes_spirit();
    new npc_golem_sentry_bwd();
    new npc_golem_sentry_bomb("npc_laser_strike", golem::SPELL_LASER_STRIKE_DMG, 1000);
    new npc_golem_sentry_bomb("npc_flash_bomb", golem::SPELL_FLASH_BOMB_DMG, 5000);
}

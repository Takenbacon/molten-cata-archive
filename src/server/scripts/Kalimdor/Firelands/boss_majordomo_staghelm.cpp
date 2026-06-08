#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "firelands.h"

enum eEvents
{
    // Majordomo Staghelm
    EVENT_STAGHELM_LEAPING_FLAMES               = 1,
    EVENT_STAGHELM_FLAME_SCYTHE                 = 2,
    EVENT_STAGHELM_TO_CAT                       = 3,
    EVENT_STAGHELM_TO_SCORPION                  = 4,
    EVENT_STAGHELM_CHECK_PLAYERS_AREA           = 5,
    // Druid of the Flame
    EVENT_DRUID_RECKLESS_LEAP                   = 1,
    EVENT_DRUID_SUNFIRE                         = 2,
    EVENT_DRUID_KNEEL_TO_THE_FLAME              = 3,
};

enum eSpells
{
    // Majordomo Staghelm
    SPELL_STAGHELM_ZERO_ENERGY_ZERO_REGEN       = 72242,
    SPELL_STAGHELM_SEARING_SEEDS                = 98450,
    SPELL_STAGHELM_ADRENALINE                   = 97238,
    SPELL_STAGHELM_FURY                         = 97235,
    SPELL_STAGHELM_FIERY_CYCLONE                = 98443,
    SPELL_STAGHELM_BURNING_ORBS_TRIGGER         = 98451,
    SPELL_STAGHELM_CLUMP_CHECK                  = 98399,
    SPELL_STAGHELM_FORM_CONTROLLER              = 98386,
    SPELL_STAGHELM_LEAPING_FLAMES_SELECTOR      = 101165,
    SPELL_STAGHELM_FLAME_SCYTHE                 = 98474,
    SPELL_STAGHELM_SCORPION_FORM                = 98379,
    SPELL_STAGHELM_CAT_FORM                     = 98374,
    SPELL_STAGHELM_SEARING_SEED_DAMAGE          = 98620,
    SPELL_STAGHELM_BURNING_ORBS_SUMMON          = 98565,
    SPELL_STAGHELM_CHEATER_BURNING              = 98950,
    SPELL_STAGHELM_CONCENTRATION_BOSS_AURA      = 98256,
    SPELL_STAGHELM_CONCENTRATION_PLAYER_AURA    = 98229,
    SPELL_STAGHELM_UNCOMMON_CONCENTRATION       = 98254,
    SPELL_STAGHELM_RARE_CONCENTRATION           = 98253,
    SPELL_STAGHELM_EPIC_CONCENTRATION           = 98252,
    SPELL_STAGHELM_LEGENDARY_CONCENTRATION      = 98245,
    SPELL_STAGHELM_LEAPING_FLAMES_N_10          = 98535,
    SPELL_STAGHELM_LEAPING_FLAMES_N_25          = 100206,
    SPELL_STAGHELM_LEAPING_FLAMES_H_10          = 100207,
    SPELL_STAGHELM_LEAPING_FLAMES_H_25          = 100208,
    SPELL_STAGHELM_BERSERK                      = 64238,
    SPELL_STAGHELM_ACHIEVEMENT_CHECK            = 99763,
    // Druid of the Flame
    SPELL_DRUID_CAT_FORM                        = 99574,
    SPELL_DRUID_KNEEL_TO_THE_FLAME              = 99705,
    SPELL_DRUID_RECKLESS_LEAP                   = 99633,
    SPELL_DRUID_SUNFIRE                         = 99626,
};

enum eCreatures
{
    NPC_DRUID_OF_THE_FLAME                      = 53619,
    NPC_BURNING_ORB                             = 53216,
    NPC_FANDRALS_FLAME                          = 53696,
};

enum eTexts
{
    STAGHELM_YELL_DRUIDS_SLAIN                  = 4,
    STAGHELM_YELL_TO_SCORP                      = 5,
    STAGHELM_EMOTE_TO_SCORP                     = 6,
    STAGHELM_YELL_TO_CAT                        = 7,
    STAGHELM_EMOTE_TO_CAT                       = 8,
    STAGHELM_YELL_SEARING_SEEDS                 = 9,
    STAGHELM_EMOTE_SEARING_SEEDS                = 10,
    STAGHELM_YELL_BURNING_ORBS                  = 11,
    STAGHELM_EMOTE_BURNING_ORBS                 = 12,
    STAGHELM_YELL_DIED                          = 13,
    STAGHELM_YELL_KILL_PLAYER                   = 14,
    STAGHELM_EMOTE_KILL_CHEATER                 = 15,
};

enum eMisc
{
    TYPE_STAGHELM_FORM                          = 10,
    TYPE_DRUID_ID                               = 11,

    DATA_SCORPION_FORM                          = 1,
    DATA_CAT_FORM                               = 2,
    DATA_STAGHELM_FORM                          = 3,
    DATA_DRUID_CASTER                           = 4,
    DATA_DRUID_CAT                              = 5,

    ACTION_FORM_CONTROLLER                      = -1,
    ACTION_DRUID_START_CAST                     = -2,
    ACTION_DRUID_DIED                           = -3,
    ACITON_STAGHELM_BERSERK                     = -4,
    ACITON_FANDRALS_FLAME_START                 = -5,
    ACITON_FANDRALS_FLAME_ACTIVATED             = -6,
    ACITON_FANDRALS_FLAME_FAIL                  = -7,

    SPELL_VISUAL_SEARING_SEEDS                  = 20315,

    STAGHELM_BASIC_EVENT_ID                     = 1052571,
};

const Position DruidSP[3]=
{
    {523.1285f, -61.98785f, 84.03033f, 3.159046f},
    {521.6805f, -54.99653f, 84.03033f, 3.176499f},
    {521.9514f, -68.67014f, 84.03033f, 3.106686f},
};

const Position HomePos = {523.4965f, -61.98785f, 83.94701f, 3.141593f};

const Position FlamesSP[2]=
{
    {509.840f, -97.590f, 83.949f, 3.21f},
    {509.798f, -26.715f, 83.949f, 3.21f}
};

#define POSITION_GOUND_Z    100.f

class boss_majordomo_staghelm : public CreatureScript
{
    public:
        boss_majordomo_staghelm() : CreatureScript("boss_majordomo_staghelm") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new boss_majordomo_staghelmAI (creature);
        }

        struct boss_majordomo_staghelmAI : public BossAI
        {
            boss_majordomo_staghelmAI(Creature* creature)
                : BossAI(creature, DATA_MAJORDOMO_STAGHELM)
                , druidsCount(0)
                , flamesEvent(FAIL)
                , activatedOrbCount(0)
            { }

            std::map<ObjectGuid, uint8> exploiters;
            ObjectGuid druidGUID[3];
            uint8 currentFormId;
            uint8 transformsCount;
            uint8 druidsCount;
            uint8 flamesEvent;
            uint8 activatedOrbCount;

            void InitializeAI()
            {
                if (me->IsAlive())
                {
                    for (int i = 1; i < 3; ++i)
                    {
                        if (Creature* druid = me->SummonCreature(NPC_DRUID_OF_THE_FLAME, DruidSP[i]))
                        {
                            if (druid->IsAIEnabled())
                                druid->GetAI()->SetData(TYPE_DRUID_ID, DATA_DRUID_CAT);

                            druidGUID[i] = druid->GetGUID();
                            druid->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            druid->SetReactState(REACT_PASSIVE);
                            druid->setActive(true);
                        }
                    }

                    if (Creature* druid = me->SummonCreature(NPC_DRUID_OF_THE_FLAME, DruidSP[0]))
                    {
                        if (druid->IsAIEnabled())
                            druid->GetAI()->SetData(TYPE_DRUID_ID, DATA_DRUID_CASTER);

                        druidGUID[0] = druid->GetGUID();
                        druid->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        druid->SetReactState(REACT_PASSIVE);
                        druid->setActive(true);
                    }

                    druidsCount = 3;
                }

                me->setPowerType(POWER_ENERGY);
                me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_POWER_COST_SCHOOL_PCT, true);
                me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_POWER_COST_SCHOOL, true);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                Reset();

                for (int i = 0; i < 2; ++i)
                    me->SummonCreature(NPC_FANDRALS_FLAME, FlamesSP[i]);

                me->setActive(true);
            }

            void Reset()
            {
                _Reset();
                exploiters.clear();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_STAGHELM_CONCENTRATION_PLAYER_AURA);
                currentFormId = 0;
                transformsCount = 0;
                me->SetPower(POWER_ENERGY, 0);
                me->CastSpell(me, SPELL_STAGHELM_ZERO_ENERGY_ZERO_REGEN, false);
                me->RemoveDynObject(RAID_MODE(SPELL_STAGHELM_LEAPING_FLAMES_N_10, SPELL_STAGHELM_LEAPING_FLAMES_N_25,
                    SPELL_STAGHELM_LEAPING_FLAMES_H_10, SPELL_STAGHELM_LEAPING_FLAMES_H_25));
                me->m_Events.DeleteEventId(STAGHELM_BASIC_EVENT_ID);
                me->m_Events.DeleteEventId(STAGHELM_BASIC_EVENT_ID + 1);

                if (instance->GetData(TYPE_STAGHELM_INTRO_EVENT) == DONE)
                {
                    for (int i = 1; i < 3; ++i)
                    {
                        if (Creature* druid = ObjectAccessor::GetCreature(*me, druidGUID[i]))
                        {
                            druid->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            druid->SetReactState(REACT_AGGRESSIVE);
                        }
                    }

                    if (Creature* druid = ObjectAccessor::GetCreature(*me, druidGUID[0]))
                    {
                        flamesEvent = NOT_STARTED;

                        if (druid->IsAIEnabled())
                            druid->GetAI()->DoAction(ACTION_DRUID_START_CAST);

                        druid->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        druid->SetReactState(REACT_AGGRESSIVE);
                    }
                }
            }

            void EnterEvadeMode()
            {
                me->SetHomePosition(HomePos);
                BossAI::EnterEvadeMode();
            }

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case TYPE_STAGHELM_FORM:
                        {
                            switch (data)
                            {
                                case DATA_SCORPION_FORM:
                                    {
                                        if (currentFormId != data)
                                        {
                                            me->RemoveAura(SPELL_STAGHELM_CAT_FORM);
                                            me->RemoveAura(SPELL_STAGHELM_ADRENALINE);
                                            ++transformsCount;

                                            if (currentFormId)
                                                me->CastSpell(me, SPELL_STAGHELM_FURY, false);

                                            if (transformsCount == 3)
                                            {
                                                Talk(STAGHELM_YELL_SEARING_SEEDS);
                                                Talk(STAGHELM_EMOTE_SEARING_SEEDS);
                                                transformsCount = 0;
                                                currentFormId = DATA_STAGHELM_FORM;
                                                me->CastSpell((Unit*)NULL, SPELL_STAGHELM_FIERY_CYCLONE, false);
                                                me->CastSpell((Unit*)NULL, SPELL_STAGHELM_SEARING_SEEDS, false);
                                                events.Reset();
                                                events.ScheduleEvent(EVENT_STAGHELM_TO_SCORPION, 4000);
                                                events.ScheduleEvent(EVENT_STAGHELM_CHECK_PLAYERS_AREA, 1000);
                                            }
                                            else
                                            {
                                                events.Reset();
                                                events.ScheduleEvent(EVENT_STAGHELM_TO_SCORPION, 100);
                                                events.ScheduleEvent(EVENT_STAGHELM_CHECK_PLAYERS_AREA, 1000);
                                            }
                                        }
                                    }
                                    break;
                                case DATA_CAT_FORM:
                                    {
                                        if (currentFormId != data)
                                        {
                                            me->RemoveAura(SPELL_STAGHELM_SCORPION_FORM);
                                            me->RemoveAura(SPELL_STAGHELM_ADRENALINE);
                                            ++transformsCount;

                                            if (currentFormId)
                                                me->CastSpell(me, SPELL_STAGHELM_FURY, false);

                                            if (transformsCount == 3)
                                            {
                                                Talk(STAGHELM_YELL_BURNING_ORBS);
                                                Talk(STAGHELM_EMOTE_BURNING_ORBS);
                                                transformsCount = 0;
                                                currentFormId = DATA_STAGHELM_FORM;
                                                me->CastSpell((Unit*)NULL, SPELL_STAGHELM_FIERY_CYCLONE, false);
                                                me->CastSpell(me, SPELL_STAGHELM_BURNING_ORBS_TRIGGER, false);
                                                events.Reset();
                                                events.ScheduleEvent(EVENT_STAGHELM_TO_CAT, 4000);
                                                events.ScheduleEvent(EVENT_STAGHELM_CHECK_PLAYERS_AREA, 1000);
                                            }
                                            else
                                            {
                                                events.Reset();
                                                events.ScheduleEvent(EVENT_STAGHELM_TO_CAT, 100);
                                                events.ScheduleEvent(EVENT_STAGHELM_CHECK_PLAYERS_AREA, 1000);
                                            }
                                        }
                                    }
                                    break;
                            }
                        }
                        break;
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_FORM_CONTROLLER:
                        {
                            if (currentFormId != DATA_STAGHELM_FORM)
                                me->CastSpell((Unit*)NULL, SPELL_STAGHELM_CLUMP_CHECK, false);
                        }
                        break;
                    case ACTION_DRUID_DIED:
                        {
                            --druidsCount;

                            if (!druidsCount)
                            {
                                Talk(STAGHELM_YELL_DRUIDS_SLAIN);
                                me->GetMotionMaster()->MoveSplinePath(0, false, true);
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                            }
                        }
                        break;
                    case ACITON_STAGHELM_BERSERK:
                        me->CastSpell(me, SPELL_STAGHELM_BERSERK, false);
                        break;
                    case ACITON_FANDRALS_FLAME_START:
                        {
                            if (flamesEvent == NOT_STARTED)
                            {
                                flamesEvent = IN_PROGRESS;
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACITON_FANDRALS_FLAME_FAIL), me->m_Events.CalculateTime(3000), true, STAGHELM_BASIC_EVENT_ID + 1);
                            }
                        }
                        break;
                    case ACITON_FANDRALS_FLAME_ACTIVATED:
                        {
                            ++activatedOrbCount;

                            if (activatedOrbCount == 2 && flamesEvent != FAIL)
                            {
                                flamesEvent = DONE;
                                me->m_Events.DeleteEventId(STAGHELM_BASIC_EVENT_ID + 1);
                                me->CastSpell((Unit*)NULL, SPELL_STAGHELM_ACHIEVEMENT_CHECK, false);
                                summons.DespawnEntry(NPC_FANDRALS_FLAME);
                            }
                        }
                        break;
                    case ACITON_FANDRALS_FLAME_FAIL:
                        flamesEvent = FAIL;
                        summons.DespawnEntry(NPC_FANDRALS_FLAME);
                        break;
                }
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case NPC_BURNING_ORB:
                        summoned->SetReactState(REACT_PASSIVE);
                        break;
                    case NPC_DRUID_OF_THE_FLAME:
                        return;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                me->CastSpell(me, SPELL_STAGHELM_FORM_CONTROLLER, false);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACITON_STAGHELM_BERSERK), me->m_Events.CalculateTime(600000), true, STAGHELM_BASIC_EVENT_ID);

                if (IsHeroic())
                    me->CastSpell(me, SPELL_STAGHELM_CONCENTRATION_BOSS_AURA, false);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(STAGHELM_YELL_KILL_PLAYER);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(STAGHELM_YELL_DIED);
                exploiters.clear();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_STAGHELM_CONCENTRATION_PLAYER_AURA);
                me->RemoveDynObject(RAID_MODE(SPELL_STAGHELM_LEAPING_FLAMES_N_10, SPELL_STAGHELM_LEAPING_FLAMES_N_25,
                    SPELL_STAGHELM_LEAPING_FLAMES_H_10, SPELL_STAGHELM_LEAPING_FLAMES_H_25));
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
                        case EVENT_STAGHELM_LEAPING_FLAMES:
                            {
                                if (me->GetPower(POWER_ENERGY) == 100)
                                    me->CastSpell((Unit*)NULL, SPELL_STAGHELM_LEAPING_FLAMES_SELECTOR, false);

                                events.ScheduleEvent(EVENT_STAGHELM_LEAPING_FLAMES, 250);
                            }
                            break;
                        case EVENT_STAGHELM_FLAME_SCYTHE:
                            {
                                if (me->GetPower(POWER_ENERGY) == 100)
                                    me->CastSpell((Unit*)NULL, SPELL_STAGHELM_FLAME_SCYTHE, false);

                                events.ScheduleEvent(EVENT_STAGHELM_FLAME_SCYTHE, 250);
                            }
                            break;
                        case EVENT_STAGHELM_TO_SCORPION:
                            Talk(STAGHELM_YELL_TO_SCORP);
                            Talk(STAGHELM_EMOTE_TO_SCORP);
                            me->CastSpell(me, SPELL_STAGHELM_SCORPION_FORM, false);
                            currentFormId = DATA_SCORPION_FORM;
                            events.Reset();
                            events.ScheduleEvent(EVENT_STAGHELM_FLAME_SCYTHE, 500);
                            events.ScheduleEvent(EVENT_STAGHELM_CHECK_PLAYERS_AREA, 1000);
                            break;
                        case EVENT_STAGHELM_TO_CAT:
                            Talk(STAGHELM_YELL_TO_CAT);
                            Talk(STAGHELM_EMOTE_TO_CAT);
                            me->CastSpell(me, SPELL_STAGHELM_CAT_FORM, false);
                            currentFormId = DATA_CAT_FORM;
                            events.Reset();
                            events.ScheduleEvent(EVENT_STAGHELM_LEAPING_FLAMES, 500);
                            events.ScheduleEvent(EVENT_STAGHELM_CHECK_PLAYERS_AREA, 1000);
                            break;
                        case EVENT_STAGHELM_CHECK_PLAYERS_AREA:
                            {
                                typedef std::map<ObjectGuid, uint8> ExploitersContainer;
                                Map* map = me->GetMap();
                                ASSERT(map);

                                for (ExploitersContainer::iterator itr = exploiters.begin(); itr != exploiters.end();)
                                {
                                    if (Player* target = ObjectAccessor::GetPlayer(*me, itr->first))
                                    {
                                        float groundZ = map->GetHeight(me->GetPhaseMask(), target->GetPositionX(), target->GetPositionY(), POSITION_GOUND_Z);

                                        if ((target->GetPositionZ() - groundZ >= 2.5f || target->GetAreaId() != 5769) && !target->HasAuraType(SPELL_AURA_FEATHER_FALL))
                                        {
                                            if (itr->second > 0)
                                            {
                                                --itr->second;
                                                ++itr;
                                                continue;
                                            }

                                            Talk(STAGHELM_EMOTE_KILL_CHEATER, target->GetGUID(), true);
                                            target->CastSpell(target, SPELL_STAGHELM_CHEATER_BURNING, false);

                                            if (Aura* aura = target->GetAura(SPELL_STAGHELM_CHEATER_BURNING))
                                                aura->SetDuration(5000);
                                        }
                                    }

                                    itr = exploiters.erase(itr);
                                }

                                ThreatContainer::StorageType const & threatlist = me->getThreatManager().getThreatList();

                                for (ThreatContainer::StorageType::const_iterator i = threatlist.begin(); i != threatlist.end(); ++i)
                                {
                                    if (Player* target = ObjectAccessor::GetPlayer((*me), (*i)->getUnitGuid()))
                                    {
                                        float groundZ = map->GetHeight(me->GetPhaseMask(), target->GetPositionX(), target->GetPositionY(), POSITION_GOUND_Z);

                                        if ((target->GetPositionZ() - groundZ >= 2.5f || target->GetAreaId() != 5769) && !target->HasAuraType(SPELL_AURA_FEATHER_FALL))
                                            if (exploiters.find(target->GetGUID()) == exploiters.end())
                                                exploiters.insert(std::make_pair(target->GetGUID(), 1));
                                    }
                                }

                                events.ScheduleEvent(EVENT_STAGHELM_CHECK_PLAYERS_AREA, 2500);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_staghelm_druid_of_the_flame : public CreatureScript
{
    public:
        npc_staghelm_druid_of_the_flame() : CreatureScript("npc_staghelm_druid_of_the_flame") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_staghelm_druid_of_the_flameAI (creature);
        }

        struct npc_staghelm_druid_of_the_flameAI : public ScriptedAI
        {
            npc_staghelm_druid_of_the_flameAI(Creature* creature)
                : ScriptedAI(creature)
                , druidId(0)
            { }

            EventMap intro_events;
            EventMap events;
            uint8 druidId;

            void Reset()
            {
                events.Reset();
                intro_events.Reset();

                if (druidId == DATA_DRUID_CAT)
                    me->CastSpell(me, SPELL_DRUID_CAT_FORM, false);
            }

            void JustReachedHome()
            {
                if (druidId == DATA_DRUID_CASTER)
                    intro_events.RescheduleEvent(EVENT_DRUID_KNEEL_TO_THE_FLAME, urand(2500, 5000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_DRUID_START_CAST)
                    intro_events.RescheduleEvent(EVENT_DRUID_KNEEL_TO_THE_FLAME, urand(2500, 5000));
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_DRUID_ID)
                {
                    druidId = data;
                    Reset();
                }
            }

            void SpellHitTarget(Unit* /*target*/, SpellInfo const* spell)
            {
                if (spell->Id == SPELL_DRUID_KNEEL_TO_THE_FLAME)
                    if (me->IsSummon())
                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            if (summoner->IsAIEnabled())
                                summoner->GetAI()->DoAction(ACITON_FANDRALS_FLAME_FAIL);
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (druidId == DATA_DRUID_CASTER)
                {
                    intro_events.Reset();
                    events.ScheduleEvent(EVENT_DRUID_SUNFIRE, urand(3000, 7000));

                    if (me->IsSummon())
                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            if (summoner->IsAIEnabled())
                                summoner->GetAI()->DoAction(ACITON_FANDRALS_FLAME_FAIL);
                }

                if (druidId == DATA_DRUID_CAT)
                    events.ScheduleEvent(EVENT_DRUID_RECKLESS_LEAP, urand(7000, 14000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                intro_events.Reset();

                if (me->IsSummon())
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACTION_DRUID_DIED);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                {
                    intro_events.Update(diff);

                    if (intro_events.ExecuteEvent() == EVENT_DRUID_KNEEL_TO_THE_FLAME)
                    {
                        Talk(1);
                        me->CastSpell((Unit*)NULL, SPELL_DRUID_KNEEL_TO_THE_FLAME, false);
                        intro_events.ScheduleEvent(EVENT_DRUID_KNEEL_TO_THE_FLAME, urand(5000, 10000));
                    }

                    return;
                }

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_DRUID_RECKLESS_LEAP:
                            me->CastSpell((Unit*)NULL, SPELL_DRUID_RECKLESS_LEAP, false);
                            events.ScheduleEvent(EVENT_DRUID_RECKLESS_LEAP, urand(7000, 21000));
                            break;
                        case EVENT_DRUID_SUNFIRE:
                            me->CastSpell((Unit*)NULL, SPELL_DRUID_SUNFIRE, false);
                            events.ScheduleEvent(EVENT_DRUID_SUNFIRE, urand(5000, 10000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_staghelm_fandrals_flame : public CreatureScript
{
    public:
        npc_staghelm_fandrals_flame() : CreatureScript("npc_staghelm_fandrals_flame") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_staghelm_fandrals_flameAI (creature);
        }

        struct npc_staghelm_fandrals_flameAI : public ScriptedAI
        {
            npc_staghelm_fandrals_flameAI(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_FAIL_ACHIEVEMENT_CRITERIA        = 1,

                SPELL_FANDRALS_FLAME_BURNING_ORB        = 98583,
                SPELL_FANDRALS_FLAME_VISUAL_1           = 99795,
                SPELL_FANDRALS_FLAME_VISUAL_2           = 99796,
            };

            GuidSet playersGUID;
            bool clicked;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset()
            {
                if (Aura* aura = me->AddAura(SPELL_FANDRALS_FLAME_BURNING_ORB, me))
                    if (AuraEffect* effect = aura->GetEffect(EFFECT_0))
                        effect->SetPeriodic(false);

                me->CastSpell(me, SPELL_FANDRALS_FLAME_VISUAL_1, false);
                me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                clicked = false;
            }

            void OnSpellClick(Unit* player, bool& /*result*/)
            {
                if (!clicked)
                {
                    clicked = true;
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FAIL_ACHIEVEMENT_CRITERIA), me->m_Events.CalculateTime(3000), true, DEFAULT_BASIC_EVENT_ID);

                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACITON_FANDRALS_FLAME_START);
                }

                playersGUID.insert(player->GetGUID());

                if (playersGUID.size() == 3)
                {
                    playersGUID.clear();
                    me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                    me->CastSpell(me, SPELL_FANDRALS_FLAME_VISUAL_2, false);

                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACITON_FANDRALS_FLAME_ACTIVATED);
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_FAIL_ACHIEVEMENT_CRITERIA)
                {
                    playersGUID.clear();
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                }
            }
        };
};

class spell_staghelm_kneel_to_the_flame : public SpellScriptLoader
{
    class EmoteFilter
    {
        public:
            EmoteFilter() { }

            bool operator()(WorldObject* target)
            {
                if (Unit* unit = target->ToUnit())
                {
                    uint32 state = unit->getStandState();
                    return (state == UNIT_STAND_STATE_SLEEP || state == UNIT_STAND_STATE_SIT || state == UNIT_STAND_STATE_KNEEL);
                }

                return false;
            }
    };

    public:
        spell_staghelm_kneel_to_the_flame() : SpellScriptLoader("spell_staghelm_kneel_to_the_flame") { }

    private:
        class spell_staghelm_kneel_to_the_flame_SpellScript: public SpellScript
        {
            PrepareSpellScript(spell_staghelm_kneel_to_the_flame_SpellScript);

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove_if(EmoteFilter());
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_staghelm_kneel_to_the_flame_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_staghelm_kneel_to_the_flame_SpellScript();
        }
};

class spell_staghelm_clump_check : public SpellScriptLoader
{
    public:
        spell_staghelm_clump_check() : SpellScriptLoader("spell_staghelm_clump_check") { }

    private:
        class spell_script_impl: public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl()
                : formId(0)
            { }

        private:
            uint8 formId;

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    uint8 groupSize = caster->GetMap()->Is25ManRaid() ? 18 : 7;
                    formId = targets.size() >= groupSize ? DATA_SCORPION_FORM : DATA_CAT_FORM;
                    targets.clear();
                    targets.push_back(caster);
                }
            }

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    if (caster->IsAIEnabled())
                        caster->GetAI()->SetData(TYPE_STAGHELM_FORM, formId);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY_GROUP);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_staghelm_form_controller : public SpellScriptLoader
{
    public:
        spell_staghelm_form_controller() : SpellScriptLoader("spell_staghelm_form_controller") { }

    private:
        class spell_staghelm_form_controller_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_staghelm_form_controller_AuraScript);

            void HandleEffectPeriodic(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* caster = GetTarget())
                    if (caster->IsAIEnabled())
                        caster->GetAI()->DoAction(ACTION_FORM_CONTROLLER);
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_staghelm_form_controller_AuraScript::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_staghelm_form_controller_AuraScript();
        }
};

class spell_staghelm_leaping_flames_jump: public SpellScriptLoader
{
    public:
        spell_staghelm_leaping_flames_jump() : SpellScriptLoader("spell_staghelm_leaping_flames_jump") { }

    private:
        class spell_staghelm_leaping_flames_jump_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_staghelm_leaping_flames_jump_SpellScript)

            void OnLaunch(SpellEffIndex effIndex)
            {
                if (Unit* caster = GetCaster())
                    caster->CastSpell(caster, GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnEffectLaunch += SpellEffectFn(spell_staghelm_leaping_flames_jump_SpellScript::OnLaunch, EFFECT_0, SPELL_EFFECT_JUMP_DEST);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_staghelm_leaping_flames_jump_SpellScript();
        }
};

class spell_staghelm_reckless_leap_selector : public SpellScriptLoader
{
    public:
        spell_staghelm_reckless_leap_selector() : SpellScriptLoader("spell_staghelm_reckless_leap_selector") { }

    private:
        class spell_staghelm_reckless_leap_selector_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_staghelm_reckless_leap_selector_SpellScript)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_staghelm_reckless_leap_selector_SpellScript::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_staghelm_reckless_leap_selector_SpellScript();
        }
};

class spell_staghelm_flame_scythe : public SpellScriptLoader
{
    public:
        spell_staghelm_flame_scythe() : SpellScriptLoader("spell_staghelm_flame_scythe") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

        public:
            spell_script_impl()
                : targetsCount(1)
            { }

        private:
            uint8 targetsCount;

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.size() > 1)
                    targetsCount = targets.size();
            }

            void CorrectDamage(SpellEffIndex /*effIndex*/)
            {
                SetHitDamage(GetHitDamage() / targetsCount);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_CONE_ENEMY_54);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CorrectDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_staghelm_searing_seeds : public SpellScriptLoader
{
    public:
        spell_staghelm_searing_seeds() : SpellScriptLoader("spell_staghelm_searing_seeds") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

        public:
            aura_script_impl()
                : tickToBoom(urand(10, 50))
            { }

        private:
            uint8 tickToBoom;

            void HandleEffectApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                if (Aura* aura = aurEff->GetBase())
                    aura->SetDuration((tickToBoom + 7u) * IN_MILLISECONDS);
            }

            void HandleEffectPeriodic(AuraEffect const* aurEff)
            {
                PreventDefaultAction();

                if (aurEff->GetTickNumber() >= tickToBoom)
                {
                    if (Unit* caster = GetTarget())
                    {
                        caster->SendPlaySpellVisualKit(SPELL_VISUAL_SEARING_SEEDS, 0);

                        if (aurEff->GetTickNumber() == tickToBoom + 7u)
                        {
                            caster->CastSpell((Unit*)NULL, SPELL_STAGHELM_SEARING_SEED_DAMAGE, false);
                            Remove(AURA_REMOVE_BY_DEFAULT);
                        }
                    }
                }
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::HandleEffectApply, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_staghelm_burning_orbs : public SpellScriptLoader
{
    public:
        spell_staghelm_burning_orbs() : SpellScriptLoader("spell_staghelm_burning_orbs") { }

    private:
        class spell_staghelm_burning_orbs_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_staghelm_burning_orbs_SpellScript)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                {
                    for (int i = 0; i < 2; ++i)
                        caster->CastSpell((Unit*)NULL, SPELL_STAGHELM_BURNING_ORBS_SUMMON, true);

                    if (caster->GetMap()->Is25ManRaid())
                        caster->CastSpell((Unit*)NULL, SPELL_STAGHELM_BURNING_ORBS_SUMMON, true);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_staghelm_burning_orbs_SpellScript::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_staghelm_burning_orbs_SpellScript();
        }
};

class spell_staghelm_leaping_flames_selector : public SpellScriptLoader
{
    class FlamesFilter
    {
        public:
            FlamesFilter(Unit* boss) : _boss(boss) { }

            bool operator()(WorldObject* target)
            {
                if (_boss->GetVictim() == target)
                    return true;

                if (Player* player = target->ToPlayer())
                {
                    switch (player->GetActiveTalentTree())
                    {
                        case TALENT_TREE_PALADIN_HOLY:
                        case TALENT_TREE_HUNTER_BEAST_MASTERY:
                        case TALENT_TREE_HUNTER_MARKSMANSHIP:
                        case TALENT_TREE_HUNTER_SURVIVAL:
                        case TALENT_TREE_PRIEST_DISCIPLINE:
                        case TALENT_TREE_PRIEST_HOLY:
                        case TALENT_TREE_PRIEST_SHADOW:
                        case TALENT_TREE_SHAMAN_ELEMENTAL:
                        case TALENT_TREE_SHAMAN_RESTORATION:
                        case TALENT_TREE_MAGE_ARCANE:
                        case TALENT_TREE_MAGE_FIRE:
                        case TALENT_TREE_MAGE_FROST:
                        case TALENT_TREE_WARLOCK_AFFLICTION:
                        case TALENT_TREE_WARLOCK_DEMONOLOGY:
                        case TALENT_TREE_WARLOCK_DESTRUCTION:
                        case TALENT_TREE_DRUID_BALANCE:
                        case TALENT_TREE_DRUID_RESTORATION:
                            return true;
                        default:
                            return false;
                    }
                }

                return true;
            }

        private:
            Unit* _boss;
    };

    public:
        spell_staghelm_leaping_flames_selector() : SpellScriptLoader("spell_staghelm_leaping_flames_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    if (targets.size() > 1)
                    {
                        WorldObject* target = targets.front();
                        targets.remove_if(FlamesFilter(caster));

                        Trinity::Containers::RandomResizeList(targets, 1);

                        if (targets.empty())
                            targets.push_back(target);
                    }
                }
            }

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, false, NULL, NULL, GetOriginalCaster()->GetGUID());
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_staghelm_concentration : public SpellScriptLoader
{
    public:
        spell_staghelm_concentration() : SpellScriptLoader("spell_staghelm_concentration") { }

    private:
        class spell_staghelm_concentration_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_staghelm_concentration_AuraScript);

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();

                if (Unit* target = eventInfo.GetActionTarget())
                {
                    uint32 amount = aurEff->GetAmount();

                    if (amount >= 25 && amount < 50)
                        target->RemoveAura(SPELL_STAGHELM_UNCOMMON_CONCENTRATION);
                    else if (amount >= 50 && amount < 75)
                        target->RemoveAura(SPELL_STAGHELM_RARE_CONCENTRATION);
                    else if ((amount >= 75 && amount < 100))
                        target->RemoveAura(SPELL_STAGHELM_EPIC_CONCENTRATION);
                    else if (amount == 100)
                        target->RemoveAura(SPELL_STAGHELM_LEGENDARY_CONCENTRATION);

                    const_cast<AuraEffect*>(aurEff)->SetAmount(0);
                    target->SetPower(POWER_ALTERNATE_POWER, 0);
                }
            }

            void HandleEffectPeriodic(AuraEffect const* aurEff)
            {
                if (Unit* target = GetTarget())
                {
                    uint32 amount = aurEff->GetAmount();

                    if (amount >= 95)
                        amount = 100;
                    else
                        amount += 5;

                    if (amount >= 25 && amount < 50)
                        target->CastSpell(target, SPELL_STAGHELM_UNCOMMON_CONCENTRATION, false);
                    else if (amount >= 50 && amount < 75)
                    {
                        target->RemoveAura(SPELL_STAGHELM_UNCOMMON_CONCENTRATION);
                        target->CastSpell(target, SPELL_STAGHELM_RARE_CONCENTRATION, false);
                    }
                    else if ((amount >= 75 && amount < 100))
                    {
                        target->RemoveAura(SPELL_STAGHELM_RARE_CONCENTRATION);
                        target->CastSpell(target, SPELL_STAGHELM_EPIC_CONCENTRATION, false);
                    }
                    else if (amount == 100)
                    {
                        target->RemoveAura(SPELL_STAGHELM_EPIC_CONCENTRATION);
                        target->CastSpell(target, SPELL_STAGHELM_LEGENDARY_CONCENTRATION, false);
                    }

                    const_cast<AuraEffect*>(aurEff)->SetAmount(amount);
                    target->SetPower(POWER_ALTERNATE_POWER, amount);
                }
            }

            void OnRemove(AuraEffect const* aurEff, AuraEffectHandleModes)
            {
                if (Unit* target = GetTarget())
                {
                    uint32 amount = aurEff->GetAmount();

                    if (amount >= 25 && amount < 50)
                        target->RemoveAura(SPELL_STAGHELM_UNCOMMON_CONCENTRATION);
                    else if (amount >= 50 && amount < 75)
                        target->RemoveAura(SPELL_STAGHELM_RARE_CONCENTRATION);
                    else if ((amount >= 75 && amount < 100))
                        target->RemoveAura(SPELL_STAGHELM_EPIC_CONCENTRATION);
                    else if (amount == 100)
                        target->RemoveAura(SPELL_STAGHELM_LEGENDARY_CONCENTRATION);

                    target->SetPower(POWER_ALTERNATE_POWER, 0);
                }
            }

            void Register()
            {
                OnEffectProc += AuraEffectProcFn(spell_staghelm_concentration_AuraScript::OnProc, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_staghelm_concentration_AuraScript::HandleEffectPeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
                OnEffectRemove += AuraEffectRemoveFn(spell_staghelm_concentration_AuraScript::OnRemove, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_staghelm_concentration_AuraScript();
        }
};

void AddSC_boss_majordomo_staghelm()
{
    new boss_majordomo_staghelm();
    new npc_staghelm_druid_of_the_flame();
    new npc_staghelm_fandrals_flame();

    new spell_staghelm_kneel_to_the_flame();
    new spell_staghelm_clump_check();
    new spell_staghelm_form_controller();
    new spell_staghelm_leaping_flames_jump();
    new spell_staghelm_reckless_leap_selector();
    new spell_staghelm_flame_scythe();
    new spell_staghelm_searing_seeds();
    new spell_staghelm_burning_orbs();
    new spell_staghelm_leaping_flames_selector();
    new spell_staghelm_concentration();
}
